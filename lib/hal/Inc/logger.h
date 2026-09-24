#ifndef LOGGER_H
#define LOGGER_H

#define RTT_LOGGING (0)
#define CDC_LOGGING (1)

#if ((1) == RTT_LOGGING)
#include "SEGGER_RTT.h"
void RTT_test(void);
#endif

#if ((1) == CDC_LOGGING)
void CDC_test(const char *const str);
#endif

#endif