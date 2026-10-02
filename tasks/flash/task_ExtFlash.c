#include <task_helpers.h>
#include <main.h>
#include <stdio.h>
#include <string.h>

#include <HD_ExtFlash.h>
#include <quadspi.h>
#include <task_ExtFlash.h>

/*             task commands          */
int iExtFlashTask_IdentifyChip(void);
int iExtFlashTask_EnableWrite(void);
int iExtFlashTask_DisableWrite(void);
int iExtFlashTask_Wdata(uint32_t u32Addr,
                        uint8_t *data,
                        uint16_t len);
int iExtFlashTask_Rdata(uint32_t u32Addr,
                        uint8_t *u8Data,
                        uint16_t u16Len);
int iExtFlashTask_Test(void);

static void vExtFlashTask_Loop(void const *argument);

const osThreadDef_t psDefFlash = {.name = "taskflash",
                                  .pthread = vExtFlashTask_Loop,
                                  .tpriority = osPriorityIdle,
                                  .instances = 0,
                                  .stacksize = 192};
static psRun runner;

typedef struct sAttrFlash
{
    osMessageQId sFsMessages;
} sAttrFlash;

/**
 * @brief initialises and runs
 *
 */
void flhTask_Init(void)
{
    MX_QUADSPI1_Init();

    runner = psRunNew(&psDefFlash, sizeof(sAttrFlash));

    sAttrFlash *attr = (sAttrFlash *)pv_attr(runner);
    iTaskMsgQueue(&attr->sFsMessages, 8, sizeof(void *));
}

/**
 * @brief Function implementing the flashTask thread.
 * @param argument: Not used
 * @retval None
 */

void vExtFlashTask_Loop(void const *argument)
{
    /* Infinite loop */
    osDelay(1000);

    if (!iExtFlashTask_IdentifyChip())
    {
        iExtFlashTask_Test();
    }
    for (;;)
    {
        osDelay(1000);
    }

    osDelay(5000);
}

void HD_QSPI_TxCpltCallBack()
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    vTaskNotifyGiveFromISR(ps_thread(runner),
                           &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void HD_QSPI_RxCpltCallBack()
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    vTaskNotifyGiveFromISR(ps_thread(runner),
                           &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}
