#ifndef GIFDEC_H
#define GIFDEC_H

#include <stdint.h>
#include <sys/types.h>

#ifdef __cplusplus
extern "C"
{
#endif

    typedef struct gif_hdr
    {
        char header[6];
        char width[2];
        char heigth[2];
        char gct;
        char background;
        char aspect;
    } gif_hdr;

    typedef struct gif_file
    {
        char *fptr;
        char *fstart;
        size_t fsize;

    } gif_file;

    typedef struct gd_Palette
    {
        int size;
        uint8_t colors[0x100 * 3];
    } gd_Palette;

    typedef struct gd_GCE
    {
        uint16_t delay;
        uint8_t tindex;
        uint8_t disposal;
        int input;
        int transparency;
    } gd_GCE;

    typedef struct gd_GIF
    {
        gif_file fd;
        size_t fsize;
        off_t anim_start;
        uint16_t width, height;
        uint16_t depth;
        uint16_t loop_count;
        uint16_t fx, fy, fw, fh;
        
        /** partial frame indexes */
        uint16_t frmlin, frmcol, pixind;
        
        gd_GCE gce;
        gd_Palette *palette;
        gd_Palette lct, gct;
        void (*plain_text)(
            struct gd_GIF *gif, uint16_t tx, uint16_t ty,
            uint16_t tw, uint16_t th, uint8_t cw, uint8_t ch,
            uint8_t fg, uint8_t bg);
        void (*comment)(struct gd_GIF *gif);
        void (*application)(struct gd_GIF *gif, char id[8], char auth[3]);
        uint8_t bgindex;
        uint8_t *canvas, *frame, *fref;
    } gd_GIF;

    gd_GIF *gd_open_gif(const char *fname, const size_t fsize);

    int gd_get_frame(gd_GIF *gif);
    int gd_is_bgcolor(gd_GIF *gif, uint8_t color[3]);

    void gd_render_frame(gd_GIF *gif, uint8_t *buffer);
    uint16_t gd_render_line(gd_GIF *gif, uint8_t *buffer);

    void gd_rewind(gd_GIF *gif);
    void gd_close_gif(gd_GIF *gif);

    gd_GIF *
    gd_parse_gif(const uint8_t *fstart, size_t fsize);

#ifdef __cplusplus
}
#endif

#endif /* GIFDEC_H */