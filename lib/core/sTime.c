#include <sTime.h>
#include <stdio.h>


unsigned int uiTimeStampLen(void)
{
    return sizeof(TIME_STAM_DEF);
}

unsigned int uiTimeStamp(sTime *psTime, char *str)
{
    return snprintf(str,
                    uiTimeStampLen(),
                    TIME_STAM_FMT,
                    psTime->Hours,
                    psTime->Minutes,
                    psTime->Seconds,
                    psTime->SubSeconds);
}

unsigned int uiDateStampLen(void)
{
    return sizeof(DATE_STAM_DEF);
}

unsigned int uiDateStamp(sDate *psDate, char *str)
{
    return snprintf(str,
                   uiDateStampLen(),
                   DATE_STAM_FMT,
                   psDate->Year,
                   psDate->Month,
                   psDate->Date);
}
