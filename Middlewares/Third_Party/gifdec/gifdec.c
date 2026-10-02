#include "gifdec.h"
#include <task_helpers.h>
#include <projport.h>
#include <stdio.h>
#include <string.h>
#include <core_assert.h>

#define MIN(A, B) ((A) < (B) ? (A) : (B))
#define MAX(A, B) ((A) > (B) ? (A) : (B))

typedef struct Entry
{
    uint16_t length;
    uint16_t prefix;
    uint8_t suffix;
} Entry;

typedef struct Table
{
    int bulk;
    int nentries;
    Entry *entries;
} Table;

static int gif_read(gif_file *const fd, void *buf, size_t len)
{
    if ((fd->fstart + fd->fsize) >= (fd->fptr + len))
    {
        memcpy(buf, fd->fptr, len);
        fd->fptr += len;
        return 0;
    }
    assert(0);
    return -1;
}

static off_t gif_lseek(gif_file *const fd, off_t offset, int whence)
{
    const char *limit = fd->fstart + fd->fsize;

    switch (whence)
    {
    case SEEK_CUR:
        if (fd->fptr + offset <= limit)
            fd->fptr += offset;
        else
            return 0;
        goto success;
    case SEEK_SET:
        if (fd->fstart + offset < limit)
            fd->fptr = fd->fstart + offset;
        else
            return 0;
        goto success;
    case SEEK_END:
        fd->fptr = fd->fstart + fd->fsize + offset;
        goto success;

    default:
        return 0;
    }
    assert(0);
    return -1;
success:
    return fd->fptr - fd->fstart;
}

static uint16_t
read_num(gif_file *fd)
{
    uint8_t bytes[2];

    gif_read(fd, bytes, 2);
    return bytes[0] + (((uint16_t)bytes[1]) << 8);
}

gd_GIF *
gd_open_gif(const char *const fstart, const size_t fsize)
{
    gif_file fd = {.fstart = (char *)fstart, .fptr = (char *)fstart, .fsize = fsize};
    uint16_t width, height, depth;
    uint8_t fdsz, bgidx, aspect;
    int i;
    uint8_t *bgcolor;
    uint8_t sigver[3];
    int gct_sz;
    gd_GIF *gif;

    /* Header */
    gif_read(&fd, sigver, 3);
    if (memcmp(sigver, "GIF", 3) != 0)
    {
        goto fail;
    }
    /* Version */
    gif_read(&fd, sigver, 3);
    if (memcmp(sigver, "89a", 3) != 0)
    {
        goto fail;
    }
    /* Width x Height */
    width = read_num(&fd);
    height = read_num(&fd);
    /* FDSZ */
    gif_read(&fd, &fdsz, 1);
    /* Presence of GCT */
    if (!(fdsz & 0x80))
    {
        goto fail;
    }
    /* Color Space's Depth */
    depth = ((fdsz >> 4) & 7) + 1;
    /* Ignore Sort Flag. */
    /* GCT Size */
    gct_sz = 1 << ((fdsz & 0x07) + 1);
    /* Background Color Index */
    gif_read(&fd, &bgidx, 1);
    /* Aspect Ratio */
    gif_read(&fd, &aspect, 1);
    /* Create gd_GIF Structure. */
    gif = calloc(1, sizeof(*gif));

    if (!gif)
        goto fail;

    gif->width = width;
    gif->height = height;
    gif->depth = depth;
    /* Read GCT */
    gif->gct.size = gct_sz;
    gif_read(&fd, gif->gct.colors, 3 * gif->gct.size);
    gif->palette = &gif->gct;
    gif->bgindex = bgidx;
    gif->frame = calloc(4, width * height);
    if (!gif->frame)
    {
        free(gif);
        goto fail;
    }
    gif->canvas = &gif->frame[width * height];
    if (gif->bgindex)
        memset(gif->frame, gif->bgindex, gif->width * gif->height);
    bgcolor = &gif->palette->colors[gif->bgindex * 3];
    if (bgcolor[0] || bgcolor[1] || bgcolor[2])
        for (i = 0; i < gif->width * gif->height; i++)
            memcpy(&gif->canvas[i * 3], bgcolor, 3);
    gif->fd = fd;
    gif->anim_start = gif_lseek(&fd, 0, SEEK_CUR);

    gif->frmcol = 0;
    gif->frmlin = 0;
    gif->pixind = 0;

    goto ok;
fail:
    return 0;
ok:
    return gif;
}

static void
discard_sub_blocks(gd_GIF *gif)
{
    uint8_t size;

    do
    {
        gif_read(&gif->fd, &size, 1);
        gif_lseek(&gif->fd, size, SEEK_CUR);
    } while (size);
}

static void
read_plain_text_ext(gd_GIF *gif)
{
    if (gif->plain_text)
    {
        uint16_t tx, ty, tw, th;
        uint8_t cw, ch, fg, bg;
        off_t sub_block;
        gif_lseek(&gif->fd, 1, SEEK_CUR); /* block size = 12 */
        tx = read_num(&gif->fd);
        ty = read_num(&gif->fd);
        tw = read_num(&gif->fd);
        th = read_num(&gif->fd);
        gif_read(&gif->fd, &cw, 1);
        gif_read(&gif->fd, &ch, 1);
        gif_read(&gif->fd, &fg, 1);
        gif_read(&gif->fd, &bg, 1);
        sub_block = gif_lseek(&gif->fd, 0, SEEK_CUR);
        gif->plain_text(gif, tx, ty, tw, th, cw, ch, fg, bg);
        gif_lseek(&gif->fd, sub_block, SEEK_SET);
    }
    else
    {
        /* Discard plain text metadata. */
        gif_lseek(&gif->fd, 13, SEEK_CUR);
    }
    /* Discard plain text sub-blocks. */
    discard_sub_blocks(gif);
}

static void
read_graphic_control_ext(gd_GIF *gif)
{
    uint8_t rdit;

    /* Discard block size (always 0x04). */
    gif_lseek(&gif->fd, 1, SEEK_CUR);
    gif_read(&gif->fd, &rdit, 1);
    gif->gce.disposal = (rdit >> 2) & 3;
    gif->gce.input = rdit & 2;
    gif->gce.transparency = rdit & 1;
    gif->gce.delay = read_num(&gif->fd);
    gif_read(&gif->fd, &gif->gce.tindex, 1);
    /* Skip block terminator. */
    gif_lseek(&gif->fd, 1, SEEK_CUR);
}

static void
read_comment_ext(gd_GIF *gif)
{
    if (gif->comment)
    {
        off_t sub_block = gif_lseek(&gif->fd, 0, SEEK_CUR);
        gif->comment(gif);
        gif_lseek(&gif->fd, sub_block, SEEK_SET);
    }
    /* Discard comment sub-blocks. */
    discard_sub_blocks(gif);
}

static void
read_application_ext(gd_GIF *gif)
{
    char app_id[8];
    char app_auth_code[3];

    /* Discard block size (always 0x0B). */
    gif_lseek(&gif->fd, 1, SEEK_CUR);
    /* Application Identifier. */
    gif_read(&gif->fd, app_id, 8);
    /* Application Authentication Code. */
    gif_read(&gif->fd, app_auth_code, 3);
    if (!strncmp(app_id, "NETSCAPE", sizeof(app_id)))
    {
        /* Discard block size (0x03) and constant byte (0x01). */
        gif_lseek(&gif->fd, 2, SEEK_CUR);
        gif->loop_count = read_num(&gif->fd);
        /* Skip block terminator. */
        gif_lseek(&gif->fd, 1, SEEK_CUR);
    }
    else if (gif->application)
    {
        off_t sub_block = gif_lseek(&gif->fd, 0, SEEK_CUR);
        gif->application(gif, app_id, app_auth_code);
        gif_lseek(&gif->fd, sub_block, SEEK_SET);
        discard_sub_blocks(gif);
    }
    else
    {
        discard_sub_blocks(gif);
    }
}

static void
read_ext(gd_GIF *gif)
{
    uint8_t label;

    gif_read(&gif->fd, &label, 1);
    switch (label)
    {
    case 0x01:
        read_plain_text_ext(gif);
        break;
    case 0xF9:
        read_graphic_control_ext(gif);
        break;
    case 0xFE:
        read_comment_ext(gif);
        break;
    case 0xFF:
        read_application_ext(gif);
        break;
    default:
        assert(0);
        return;
    }
}

static Table *
new_table(int key_size)
{
    int key;
    int init_bulk = MAX(1 << (key_size + 1), 0x100);
    Table *table = malloc(sizeof(*table) + sizeof(Entry) * init_bulk);
    if (table)
    {
        table->bulk = init_bulk;
        table->nentries = (1 << key_size) + 2;
        table->entries = (Entry *)&table[1];
        for (key = 0; key < (1 << key_size); key++)
            table->entries[key] = (Entry){1, 0xFFF, key};
    }
    return table;
}

/* Add table entry. Return value:
 *  0 on success
 *  +1 if key size must be incremented after this addition
 *  -1 if could not realloc table */
static int
add_entry(Table **tablep, uint16_t length, uint16_t prefix, uint8_t suffix)
{
    Table *table = *tablep;
    if (table->nentries == table->bulk)
    {
        table->bulk *= 2;
        table = realloc(table, sizeof(*table) + sizeof(Entry) * table->bulk);
        if (!table)
            return -1;
        table->entries = (Entry *)&table[1];
        *tablep = table;
    }
    table->entries[table->nentries] = (Entry){length, prefix, suffix};
    table->nentries++;
    if ((table->nentries & (table->nentries - 1)) == 0)
        return 1;
    return 0;
}

static uint16_t
get_key(gd_GIF *gif, int key_size, uint8_t *sub_len, uint8_t *shift, uint8_t *byte)
{
    int bits_read;
    int rpad;
    int frag_size;
    uint16_t key;

    key = 0;
    for (bits_read = 0; bits_read < key_size; bits_read += frag_size)
    {
        rpad = (*shift + bits_read) % 8;
        if (rpad == 0)
        {
            /* Update byte. */
            if (*sub_len == 0)
            {
                gif_read(&gif->fd, sub_len, 1); /* Must be nonzero! */
                if (*sub_len == 0)
                    return 0x1000;
            }
            gif_read(&gif->fd, byte, 1);
            (*sub_len)--;
        }
        frag_size = MIN(key_size - bits_read, 8 - rpad);
        key |= ((uint16_t)((*byte) >> rpad)) << bits_read;
    }
    /* Clear extra bits to the left. */
    key &= (1 << key_size) - 1;
    *shift = (*shift + key_size) % 8;
    return key;
}

/* Compute output index of y-th input line, in frame of height h. */
static int
interlaced_line_index(int h, int y)
{
    int p; /* number of lines in current pass */

    p = (h - 1) / 8 + 1;
    if (y < p) /* pass 1 */
        return y * 8;
    y -= p;
    p = (h - 5) / 8 + 1;
    if (y < p) /* pass 2 */
        return y * 8 + 4;
    y -= p;
    p = (h - 3) / 4 + 1;
    if (y < p) /* pass 3 */
        return y * 4 + 2;
    y -= p;
    /* pass 4 */
    return y * 2 + 1;
}

/* Decompress image pixels.
 * Return 0 on success or -1 on out-of-memory (w.r.t. LZW code table). */
static int
read_image_data(gd_GIF *gif, int interlace)
{
    uint8_t sub_len, shift, byte;
    int init_key_size, key_size, table_is_full = 0;
    int frm_off, frm_size, str_len = 0, i, p, x, y;
    uint16_t key, clear, stop;
    int ret;
    Table *table;
    Entry entry = {0};
    off_t start, end;

    gif_read(&gif->fd, &byte, 1);
    key_size = (int)byte;
    if (key_size < 2 || key_size > 8)
        return -1;

    start = gif_lseek(&gif->fd, 0, SEEK_CUR);
    discard_sub_blocks(gif);
    end = gif_lseek(&gif->fd, 0, SEEK_CUR);
    gif_lseek(&gif->fd, start, SEEK_SET);
    clear = 1 << key_size;
    stop = clear + 1;
    table = new_table(key_size);
    key_size++;
    init_key_size = key_size;
    sub_len = shift = 0;
    key = get_key(gif, key_size, &sub_len, &shift, &byte); /* clear code */
    frm_off = 0;
    ret = 0;
    frm_size = gif->fw * gif->fh;
    while (frm_off < frm_size)
    {
        if (key == clear)
        {
            key_size = init_key_size;
            table->nentries = (1 << (key_size - 1)) + 2;
            table_is_full = 0;
        }
        else if (!table_is_full)
        {
            ret = add_entry(&table, str_len + 1, key, entry.suffix);
            if (ret == -1)
            {
                free(table);
                return -1;
            }
            if (table->nentries == 0x1000)
            {
                ret = 0;
                table_is_full = 1;
            }
        }
        key = get_key(gif, key_size, &sub_len, &shift, &byte);
        if (key == clear)
            continue;
        if (key == stop || key == 0x1000)
            break;
        if (ret == 1)
            key_size++;
        entry = table->entries[key];
        str_len = entry.length;
        for (i = 0; i < str_len; i++)
        {
            p = frm_off + entry.length - 1;
            x = p % gif->fw;
            y = p / gif->fw;
            if (interlace)
                y = interlaced_line_index((int)gif->fh, y);
            gif->frame[(gif->fy + y) * gif->width + gif->fx + x] = entry.suffix;
            if (entry.prefix == 0xFFF)
                break;
            else
                entry = table->entries[entry.prefix];
        }
        frm_off += str_len;
        if (key < table->nentries - 1 && !table_is_full)
            table->entries[table->nentries - 1].suffix = entry.suffix;
    }
    free(table);
    if (key == stop)
        gif_read(&gif->fd, &sub_len, 1); /* Must be zero! */
    gif_lseek(&gif->fd, end, SEEK_SET);
    return 0;
}

/* Read image.
 * Return 0 on success or -1 on out-of-memory (w.r.t. LZW code table). */
static int
read_image(gd_GIF *gif)
{
    uint8_t fisrz;
    int interlace;

    /* Image Descriptor. */
    gif->fx = read_num(&gif->fd);
    gif->fy = read_num(&gif->fd);

    if (gif->fx >= gif->width || gif->fy >= gif->height)
        return -1;

    gif->fw = read_num(&gif->fd);
    gif->fh = read_num(&gif->fd);

    gif->fw = MIN(gif->fw, gif->width - gif->fx);
    gif->fh = MIN(gif->fh, gif->height - gif->fy);

    gif_read(&gif->fd, &fisrz, 1);
    interlace = fisrz & 0x40;
    /* Ignore Sort Flag. */
    /* Local Color Table? */
    if (fisrz & 0x80)
    {
        /* Read LCT */
        gif->lct.size = 1 << ((fisrz & 0x07) + 1);
        gif_read(&gif->fd, gif->lct.colors, 3 * gif->lct.size);
        gif->palette = &gif->lct;
    }
    else
        gif->palette = &gif->gct;
    /* Image Data. */
    return read_image_data(gif, interlace);
}

static uint16_t
render_line(gd_GIF *gif, uint8_t *buffer)
{
    uint8_t *color;
    for (gif->frmcol = 0; gif->frmcol < gif->fw; gif->frmcol++)
    {
        size_t start = gif->frame[(gif->fy + gif->frmlin) * gif->width + gif->fx + gif->frmcol];
        color = &gif->palette->colors[start * 3];
        if (!gif->gce.transparency || start != gif->gce.tindex)
            memcpy(&buffer[gif->frmcol * 3], color, 3);
    }
    gif->pixind += gif->width;
    gif->frmlin++;
    return gif->frmcol * 3;
}

static void
render_frame_rect(gd_GIF *gif, uint8_t *buffer)
{
    uint8_t *color;
    gif->pixind = gif->fy * gif->width + gif->fx;
    for (gif->frmlin = 0; gif->frmlin < gif->fh; gif->frmlin++)
    {
        for (gif->frmcol = 0; gif->frmcol < gif->fw; gif->frmcol++)
        {
            size_t start = gif->frame[(gif->fy + gif->frmlin) * gif->width + gif->fx + gif->frmcol];
            color = &gif->palette->colors[start * 3];
            if (!gif->gce.transparency || start != gif->gce.tindex)
                memcpy(&buffer[(gif->pixind + gif->frmcol) * 3], color, 3);
        }
        gif->pixind += gif->width;
    }

    gif->pixind = 0;
    gif->frmcol = 0;
    gif->frmlin = 0;
}

static void
dispose(gd_GIF *gif)
{
    int i, j, k;
    uint8_t *bgcolor;
    switch (gif->gce.disposal)
    {
    case 2: /* Restore to background color. */
        bgcolor = &gif->palette->colors[gif->bgindex * 3];
        i = gif->fy * gif->width + gif->fx;
        for (j = 0; j < gif->fh; j++)
        {
            for (k = 0; k < gif->fw; k++)
                memcpy(&gif->canvas[(i + k) * 3], bgcolor, 3);
            i += gif->width;
        }
        break;
    case 3: /* Restore to previous, i.e., don't update canvas.*/
        break;
    default:
        /* Add frame non-transparent pixels to canvas. */
        render_frame_rect(gif, gif->canvas);
    }
}

/* Return 1 if got a frame; 0 if got GIF trailer; -1 if error. */
int gd_get_frame(gd_GIF *gif)
{
    char sep;

    gif->frmlin = 0;
    gif->frmcol = 0;
    gif->pixind = 0;

    dispose(gif);
    gif_read(&gif->fd, &sep, 1);

    while (sep != ',')
    {
        if (sep == ';')
            return 0;
        if (sep == '!')
            read_ext(gif);
        else
            return -1;
        gif_read(&gif->fd, &sep, 1);
    }
    if (read_image(gif) == -1)
        return -1;
    return 1;
}

void gd_render_frame(gd_GIF *gif, uint8_t *buffer)
{
    memcpy(buffer, gif->canvas, gif->width * gif->height * 3);
    render_frame_rect(gif, buffer);
}

/**
 * Using the display ram as the interchange buffer
 * */

uint16_t gd_render_line(gd_GIF *gif, uint8_t *buffer)
{
    if (gif->frmlin >= gif->fh)
    {
        gif->frmcol = 0;
        gif->frmlin = 0;
        gif->pixind = 0;
        return 0;
    }
    return render_line(gif, buffer);
}

int gd_is_bgcolor(gd_GIF *gif, uint8_t color[3])
{
    return !memcmp(&gif->palette->colors[gif->bgindex * 3], color, 3);
}

void gd_rewind(gd_GIF *gif)
{
    gif->fd.fptr = gif->fd.fstart + gif->anim_start;
}

void gd_close_gif(gd_GIF *gif)
{
    free(gif->frame);
    free(gif);
}