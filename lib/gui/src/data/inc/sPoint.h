#ifndef S_POINT_H
#define S_POINT_H

typedef struct
{
    short sX;
    short sY;
} sPoint;

sPoint sPointNew(short x, short y);

int iPointAdjustX(sPoint *point, short pix);
int iPointAdjustY(sPoint *point, short pix);

int iPointCheckSumX(sPoint *point, short pix);
int iPointCheckSumY(sPoint *point, short pix);

int iPointSetX(sPoint *point, short pix);
int iPointSetY(sPoint *point, short pix);

#endif