#ifndef S_POINT_H
#define S_POINT_H
#include <stdint.h> 

typedef struct
{
    short sX;
    short sY;
} sPos;

sPos sPointNew(short x, short y);

int iPointAdjustX(sPos *point, short pix);
int iPointAdjustY(sPos *point, short pix);

int iPointCheckSumX(sPos *point, short pix);
int iPointCheckSumY(sPos *point, short pix);

int iPointSetX(sPos *point, short pix);
int iPointSetY(sPos *point, short pix);

#endif