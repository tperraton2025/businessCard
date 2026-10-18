#include <stdint.h>

void assert_failed(uint8_t *file, uint32_t line);

void coreAssert(int32_t expr,char *file, uint32_t line)
{
    /*
    iGuiClearScreen();
    sprintf(pcGuiMessageBuffer, "assert failed %s:%.3u", file, line);
    iGuiPrintf(pcGuiMessageBuffer);
    */

    if (!expr)
    {
        assert_failed((uint8_t *)file, line);
    }
}