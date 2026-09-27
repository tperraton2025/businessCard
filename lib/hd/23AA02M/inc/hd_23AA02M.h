
#ifndef QSPI_EXT_RAM_23AA02M
#define QSPI_EXT_RAM_23AA02M

/** SPI/QSPI mode */
#define EXTRAM_23AA02M_READ (0x03)   /** up to 40 MHz */
#define EXTRAM_23AA02M_HSREAD (0x0B) /** up to 143 MHz */
#define EXTRAM_23AA02M_WRITE (0x02)  /** up to 143 MHz */
#define EXTRAM_23AA02M_RSTIO (0xFF)  /** up to 143 MHz */
#define EXTRAM_23AA02M_RDSR (0x05)   /** up to 143 MHz */
#define EXTRAM_23AA02M_WRSR (0x01)   /** up to 143 MHz */

/** SPI mode */
#define EXTRAM_23AA02M_EDIO (0x3B) /** up to 143 MHz */
#define EXTRAM_23AA02M_EQIO (0x38) /** up to 143 MHz */

#define EXTRAM_23AA02M_PAGE_BITS (8)  /** 23AA02M features 2048kB SRAM (24 bit wide address space) */
#define EXTRAM_23AA02M_DATA_BITS (10) /** intention is to create 255 pages of 1kB  */
#define EXTRAM_23AA02M_PAGE_CNT (1 << EXTRAM_23AA02M_PAGE_BITS)
#define EXTRAM_23AA02M_PAGE_SIZE (1 << EXTRAM_23AA02M_DATA_BITS)

#include <main.h>
#include <stddef.h>
#include <stdint.h>

#include <quadspi.h>
#include <stm32g4xx_hal_qspi.h>

extern QSPI_HandleTypeDef hqspi1;
typedef struct extRamManager *const extRamManager_h;
extern extRamManager_h extRamManagerObj;

int HD_ExtRamCmd(unsigned int, void *, unsigned int);
int qspiExtRamCmdWrite(unsigned int, void *, unsigned int);
int qspiExtRamCmdWrite(unsigned int, void *, unsigned int);

int HD_ExtRamData(unsigned int, void *, unsigned int);
int qspiExtRamLoad(unsigned int, void *, unsigned int);
void HD_ExtRamTxCpltCallBack(void);

#endif