#include <sTime.h>
#include <stdint.h>
#include <stdio.h>

uint32_t uiTimeStampLen(void)
{
    return sizeof(TIME_STAM_DEF);
}

uint32_t uiTimeStamp(sTime *psTime, char *str)
{
    return snprintf(str,
                    uiTimeStampLen(),
                    TIME_STAM_FMT,
                    psTime->Hours,
                    psTime->Minutes,
                    psTime->Seconds,
                    psTime->SubSeconds);
}

uint32_t uiDateStampLen(void)
{
    return sizeof(DATE_STAM_DEF);
}

uint32_t uiDateStamp(sDate *psDate, char *str)
{
    return snprintf(str,
                    uiDateStampLen(),
                    DATE_STAM_FMT,
                    psDate->Year,
                    psDate->Month,
                    psDate->Date);
}
