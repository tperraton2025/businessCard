#include <logger.h>

#if ((1) == RTT_LOGGING)

volatile int _Cnt;
volatile int _Delay;

static char r;

void RTT_test(void)
{

    SEGGER_RTT_WriteString(0, "SEGGER Real-Time-Terminal Sample\r\n");
    SEGGER_RTT_ConfigUpBuffer(0, NULL, NULL, 0, SEGGER_RTT_MODE_NO_BLOCK_SKIP);
    do
    {
        r = SEGGER_RTT_WaitKey();
        SEGGER_RTT_Write(0, &r, 1);
        r++;
    } while (1);
}
#endif

#if ((1) == CDC_LOGGING)

#include <usbd_cdc_if.h>
#include <stdint.h>
#include <string.h>

void CDC_test(const char *const str)
{
    CDC_Transmit_FS((uint8_t*)str, strlen(str));
}
#endif
