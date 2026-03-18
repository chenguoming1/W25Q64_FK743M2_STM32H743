#include "Dev_Inf.h"

#ifdef __ICCARM__
#define __root
#endif

#ifdef __GNUC__
#define __root __attribute__((used, section(".dev_inf")))
#endif

__root struct StorageInfo const StorageInfo  =  {
   "W25Q64_STM32H743_FK743M2",
   NOR_FLASH,
   0x90000000,
   0x00800000,
   0x100,
   0xFF,
   0x00000080, 0x00010000,
   0x00000000, 0x00000000,
};
