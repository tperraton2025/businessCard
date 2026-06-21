#pragma once

#include <stdint.h>
#include <stddef.h>
#include <projdefs.h>
#include <FreeRTOSConfig.h>
#include <portable.h>
#include <ff.h>

#define assert() assert_failed((uint8_t *)__FILE__, (uint32_t)__LINE__)
#define malloc(_uls) pvPortMalloc(_uls)
#define calloc(_cnt, _uls) pvPortCalloc(_cnt, _uls);
#define free(_pv)       \
    {                   \
        vPortFree(_pv); \
        if (_pv)        \
            _pv = NULL; \
    }
#define realloc(_ptr, _uls) pvPortRealloc(_ptr, _uls);

void *pvPortCalloc(size_t xBlockCount, size_t xWantedSize);
void *pvPortRealloc(void *ptr, size_t xWantedSize);

typedef struct CFSR
{
    size_t res0 : 6;
    size_t divb0 : 1;
    size_t unaligned : 1;
    size_t res1 : 4;
    size_t nocp : 1;
    size_t invpc : 1;
    size_t invstate : 1;
    size_t undinstr : 1;
    size_t bfarvalid : 1;
    size_t res2 : 1;
    size_t lsperr : 1;
    size_t stkerr : 1;
} CFSR;

/* The tag name of this struct is _IO_FILE to preserve historic
   C++ mangled names for functions taking FILE* arguments.
   That name should not be used in new code.  */
struct _IO_FILE
{
    int _flags; /* High-order word is _IO_MAGIC; rest is flags. */

    /* The following pointers correspond to the C++ streambuf protocol. */
    char *_IO_read_ptr;   /* Current read pointer */
    char *_IO_read_end;   /* End of get area. */
    char *_IO_read_base;  /* Start of putback+get area. */
    char *_IO_write_base; /* Start of put area. */
    char *_IO_write_ptr;  /* Current put pointer. */
    char *_IO_write_end;  /* End of put area. */
    char *_IO_buf_base;   /* Start of reserve area. */
    char *_IO_buf_end;    /* End of reserve area. */

    /* The following fields are used to support backing up and undo. */
    char *_IO_save_base;   /* Pointer to start of non-current get area. */
    char *_IO_backup_base; /* Pointer to first valid character of backup area */
    char *_IO_save_end;    /* Pointer to end of non-current get area. */

    struct _IO_marker *_markers;

    struct _IO_FILE *_chain;

    int _fileno;
    int _flags2;
    long int _old_offset; /* This used to be _offset but it's too small.  */

    /* 1+column number of pbase(); 0 is unknown. */
    unsigned short _cur_column;
    signed char _vtable_offset;
    char _shortbuf[1];

    void *_lock;
};