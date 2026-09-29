#ifndef S_POINT_H
#define S_POINT_H
#include <stdint.h> 

typedef struct
{
    short sX;
    short sY;
} sPos;

sPos sPointNew(short x, short y);

int32_t iPointAdjustX(sPos *point, short pix);
int32_t iPointAdjustY(sPos *point, short pix);

int32_t iPointCheckSumX(sPos *point, short pix);
int32_t iPointCheckSumY(sPos *point, short pix);

int32_t iPointSetX(sPos *point, short pix);
int32_t iPointSetY(sPos *point, short pix);

#endif