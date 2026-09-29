
#ifndef STRUCT_TIME_H
#define STRUCT_TIME_H

#include <stdint.h>

#define TIME_STAM_DEF " 00:00:00.000000 "
#define TIME_STAM_FMT " %.2u:%.2u:%.2u.%.6lu "

#define DATE_STAM_DEF " 0000/00/00 "
#define DATE_STAM_FMT " %.4u/%.2u/%2.2u "

typedef struct sTime
{
    uint8_t Hours;
    uint8_t Minutes;
    uint8_t Seconds;
    uint8_t TimeFormat;
    uint32_t SubSeconds;
    uint32_t SecondFraction;
    uint32_t DayLightSaving;

    uint32_t StoreOperation;
} sTime;

typedef struct sDate
{
    uint8_t WeekDay;
    uint8_t Month;
    uint8_t Date;
    uint8_t Year;
} sDate;

uint32_t uiTimeStampLen(void);
uint32_t uiDateStampLen(void);

uint32_t uiTimeStamp(sTime *, char *);
uint32_t uiDateStamp(sDate *, char *);

#endif