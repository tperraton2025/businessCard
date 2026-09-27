
#ifndef S_TIME_H
#define S_TIME_H

#define TIME_STAM_DEF " 00:00:00.000000 "
#define TIME_STAM_FMT " %.2u:%.2u:%.2u.%.6u "

#define DATE_STAM_DEF " 0000/00/00 "
#define DATE_STAM_FMT " %.4u/%.2u/%2.2u "

typedef struct sTime
{
    unsigned char Hours;
    unsigned char Minutes;
    unsigned char Seconds;
    unsigned char TimeFormat;
    unsigned int SubSeconds;
    unsigned int SecondFraction;
    unsigned int DayLightSaving;

    unsigned int StoreOperation;
} sTime;

typedef struct sDate
{
    unsigned char WeekDay;
    unsigned char Month;
    unsigned char Date;
    unsigned char Year;
} sDate;

unsigned int uiTimeStampLen(void);
unsigned int uiDateStampLen(void);

unsigned int uiTimeStamp(sTime *, char *);
unsigned int uiDateStamp(sDate *, char *);

#endif