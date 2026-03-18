#ifndef __LOADER_SRC_H
#define __LOADER_SRC_H

#include <stdint.h>

#define TIMEOUT 5000U

int Init(void);
int Write(uint32_t Address, uint32_t Size, uint8_t* buffer);
int SectorErase(uint32_t EraseStartAddress, uint32_t EraseEndAddress);
uint64_t Verify(uint32_t MemoryAddr, uint32_t RAMBufferAddr, uint32_t Size, uint32_t missalignement);
int MassErase(uint32_t Parallelism);

#endif
