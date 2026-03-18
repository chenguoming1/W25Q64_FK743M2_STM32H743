#include "Loader_Src.h"
#include "stm32h7xx_hal.h"
#include <string.h>

#define W25Qxx_CMD_EnableReset           0x66
#define W25Qxx_CMD_ResetDevice           0x99
#define W25Qxx_CMD_JedecID               0x9F
#define W25Qxx_CMD_WriteEnable           0x06
#define W25Qxx_CMD_SectorErase           0x20
#define W25Qxx_CMD_BlockErase_64K       0xD8
#define W25Qxx_CMD_ChipErase             0xC7
#define W25Qxx_CMD_PageProgram           0x02
#define W25Qxx_CMD_QuadInputPageProgram  0x32
#define W25Qxx_CMD_FastReadQuad_IO       0xEB
#define W25Qxx_CMD_ReadStatus_REG1       0x05
#define W25Qxx_Status_REG1_BUSY         0x01
#define W25Qxx_Status_REG1_WEL           0x02

QSPI_HandleTypeDef hqspi;

static int8_t QSPI_W25Qxx_AutoPollingMemReady(QSPI_HandleTypeDef *hqspi);
static int8_t QSPI_W25Qxx_WriteEnable(QSPI_HandleTypeDef *hqspi);

HAL_StatusTypeDef HAL_InitTick(uint32_t TickPriority)
{ 
  return HAL_OK;
}
 
uint32_t HAL_GetTick(void)
{
  return 1;
}

void HAL_Delay(uint32_t Delay)
{
  volatile uint32_t i;
  for (i = 0; i < Delay * 1000; i++);
}

static void QSPI_MspInit(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

  PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_QSPI;
  PeriphClkInitStruct.QspiClockSelection = RCC_QSPICLKSOURCE_D1HCLK;
  HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct);

  __HAL_RCC_QSPI_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  GPIO_InitStruct.Pin = GPIO_PIN_2;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF9_QUADSPI;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = GPIO_PIN_2;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF9_QUADSPI;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF9_QUADSPI;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = GPIO_PIN_6;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF10_QUADSPI;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

static int8_t QSPI_W25Qxx_AutoPollingMemReady(QSPI_HandleTypeDef *hqspi)
{
  QSPI_CommandTypeDef s_command;
  QSPI_AutoPollingTypeDef s_config;

  s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
  s_command.AddressMode       = QSPI_ADDRESS_NONE;
  s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
  s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
  s_command.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
  s_command.SIOOMode         = QSPI_SIOO_INST_EVERY_CMD;
  s_command.DataMode         = QSPI_DATA_1_LINE;
  s_command.DummyCycles      = 0;
  s_command.Instruction       = W25Qxx_CMD_ReadStatus_REG1;

  s_config.Match           = 0;
  s_config.MatchMode       = QSPI_MATCH_MODE_AND;
  s_config.Interval       = 0x10;
  s_config.AutomaticStop  = QSPI_AUTOMATIC_STOP_ENABLE;
  s_config.StatusBytesSize = 1;
  s_config.Mask           = W25Qxx_Status_REG1_BUSY;

  if (HAL_QSPI_AutoPolling(hqspi, &s_command, &s_config, 5000) != HAL_OK)
  {
    return -1;
  }
  return 0;
}

static int8_t QSPI_W25Qxx_WriteEnable(QSPI_HandleTypeDef *hqspi)
{
  QSPI_CommandTypeDef s_command;

  s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
  s_command.AddressMode       = QSPI_ADDRESS_NONE;
  s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
  s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
  s_command.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
  s_command.SIOOMode         = QSPI_SIOO_INST_EVERY_CMD;
  s_command.DataMode          = QSPI_DATA_NONE;
  s_command.DummyCycles      = 0;
  s_command.Instruction       = W25Qxx_CMD_WriteEnable;

  if (HAL_QSPI_Command(hqspi, &s_command, 1000) != HAL_OK)
  {
    return -1;
  }

  s_command.Instruction = W25Qxx_CMD_ReadStatus_REG1;
  s_command.DataMode   = QSPI_DATA_1_LINE;
  
  if (HAL_QSPI_AutoPolling(hqspi, &s_command, &(QSPI_AutoPollingTypeDef){.Match = W25Qxx_Status_REG1_WEL, .Mask = W25Qxx_Status_REG1_WEL, .Interval = 0x10, .StatusBytesSize = 1, .MatchMode = QSPI_MATCH_MODE_AND, .AutomaticStop = QSPI_AUTOMATIC_STOP_ENABLE}, 1000) != HAL_OK)
  {
    return -1;
  }

  return 0;
}

static void QSPI_W25Qxx_Reset(QSPI_HandleTypeDef *hqspi)
{
  QSPI_CommandTypeDef s_command;

  s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
  s_command.AddressMode       = QSPI_ADDRESS_NONE;
  s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
  s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
  s_command.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
  s_command.SIOOMode         = QSPI_SIOO_INST_EVERY_CMD;
  s_command.DataMode          = QSPI_DATA_NONE;
  s_command.DummyCycles      = 0;
  s_command.Instruction       = W25Qxx_CMD_EnableReset;

  HAL_QSPI_Command(hqspi, &s_command, 1000);
  HAL_Delay(1);

  s_command.Instruction = W25Qxx_CMD_ResetDevice;
  HAL_QSPI_Command(hqspi, &s_command, 1000);
  HAL_Delay(1);
}

static int8_t QSPI_W25Qxx_Init(QSPI_HandleTypeDef *hqspi)
{
  hqspi->Instance = QUADSPI;
  hqspi->Init.ClockPrescaler = 1;
  hqspi->Init.FifoThreshold = 32;
  hqspi->Init.SampleShifting = QSPI_SAMPLE_SHIFTING_HALFCYCLE;
  hqspi->Init.ChipSelectHighTime = QSPI_CS_HIGH_TIME_1_CYCLE;
  hqspi->Init.ClockMode = QSPI_CLOCK_MODE_3;
  hqspi->Init.FlashSize = 23;
  hqspi->Init.FlashID = QSPI_FLASH_ID_1;
  hqspi->Init.DualFlash = QSPI_DUALFLASH_DISABLE;

  QSPI_MspInit();

  if (HAL_QSPI_Init(hqspi) != HAL_OK)
  {
    return -1;
  }

  QSPI_W25Qxx_Reset(hqspi);
  return 0;
}

static int8_t QSPI_W25Qxx_MemoryMappedMode(QSPI_HandleTypeDef *hqspi)
{
  QSPI_CommandTypeDef s_command;
  QSPI_MemoryMappedTypeDef s_mem_mapped_cfg;

  s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
  s_command.AddressSize       = QSPI_ADDRESS_24_BITS;
  s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
  s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
  s_command.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
  s_command.SIOOMode         = QSPI_SIOO_INST_EVERY_CMD;
  s_command.AddressMode      = QSPI_ADDRESS_4_LINES;
  s_command.DataMode         = QSPI_DATA_4_LINES;
  s_command.DummyCycles      = 6;
  s_command.Instruction       = W25Qxx_CMD_FastReadQuad_IO;

  s_mem_mapped_cfg.TimeOutActivation = QSPI_TIMEOUT_COUNTER_DISABLE;
  s_mem_mapped_cfg.TimeOutPeriod     = 0;

  QSPI_W25Qxx_Reset(hqspi);

  if (HAL_QSPI_MemoryMapped(hqspi, &s_command, &s_mem_mapped_cfg) != HAL_OK)
  {
    return -1;
  }

  return 0;
}

static int8_t QSPI_W25Qxx_EraseSector(uint32_t Address)
{
  QSPI_CommandTypeDef s_command;

  if (QSPI_W25Qxx_WriteEnable(&hqspi) != 0)
  {
    return -1;
  }

  s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
  s_command.AddressSize       = QSPI_ADDRESS_24_BITS;
  s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
  s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
  s_command.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
  s_command.SIOOMode         = QSPI_SIOO_INST_EVERY_CMD;
  s_command.AddressMode       = QSPI_ADDRESS_1_LINE;
  s_command.DataMode          = QSPI_DATA_NONE;
  s_command.DummyCycles      = 0;
  s_command.Instruction       = W25Qxx_CMD_SectorErase;
  s_command.Address           = Address;

  if (HAL_QSPI_Command(&hqspi, &s_command, 1000) != HAL_OK)
  {
    return -1;
  }

  if (QSPI_W25Qxx_AutoPollingMemReady(&hqspi) != 0)
  {
    return -1;
  }

  return 0;
}

static int8_t QSPI_W25Qxx_WritePage(uint8_t* pData, uint32_t WriteAddr, uint32_t PageSize)
{
  QSPI_CommandTypeDef s_command;

  if (QSPI_W25Qxx_WriteEnable(&hqspi) != 0)
  {
    return -1;
  }

  s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
  s_command.AddressSize       = QSPI_ADDRESS_24_BITS;
  s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
  s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
  s_command.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
  s_command.SIOOMode         = QSPI_SIOO_INST_EVERY_CMD;
  s_command.AddressMode       = QSPI_ADDRESS_1_LINE;
  s_command.DataMode         = QSPI_DATA_1_LINE;
  s_command.DummyCycles      = 0;
  s_command.Instruction       = W25Qxx_CMD_PageProgram;
  s_command.Address           = WriteAddr;
  s_command.NbData           = PageSize;

  if (HAL_QSPI_Command(&hqspi, &s_command, 1000) != HAL_OK)
  {
    return -1;
  }

  if (HAL_QSPI_Transmit(&hqspi, pData, 1000) != HAL_OK)
  {
    return -1;
  }

  if (QSPI_W25Qxx_AutoPollingMemReady(&hqspi) != 0)
  {
    return -1;
  }

  return 0;
}

int Init(void)
{
  SystemInit();
  HAL_Init();
  SystemClock_Config();

  if (QSPI_W25Qxx_Init(&hqspi) != 0)
  {
    return 0;
  }

  if (QSPI_W25Qxx_MemoryMappedMode(&hqspi) != 0)
  {
    return 0;
  }

  return 1;
}

int Write(uint32_t Address, uint32_t Size, uint8_t* buffer)
{
  uint32_t endAddr;
  uint32_t currentAddr;
  uint32_t pageSize = 256;
  uint32_t chunk;
  
  Address = Address & 0x0FFFFFFF;
  
  HAL_QSPI_DeInit(&hqspi);
  QSPI_W25Qxx_Init(&hqspi);

  endAddr = Address + Size;
  currentAddr = Address;

  while (currentAddr < endAddr)
  {
    if ((currentAddr % 0x10000) == 0)
    {
      QSPI_W25Qxx_EraseSector(currentAddr);
    }

    chunk = pageSize - (currentAddr % pageSize);
    if (chunk > (endAddr - currentAddr))
    {
      chunk = endAddr - currentAddr;
    }

    if (chunk > 256)
    {
      chunk = 256;
    }

    if (QSPI_W25Qxx_WritePage(buffer, currentAddr, chunk) != 0)
    {
      return 0;
    }
    
    currentAddr += chunk;
    buffer += chunk;
  }

  QSPI_W25Qxx_MemoryMappedMode(&hqspi);
  return 1;
}

int SectorErase(uint32_t EraseStartAddress, uint32_t EraseEndAddress)
{
  EraseStartAddress = EraseStartAddress & 0x0FFFFFFF;
  EraseEndAddress = EraseEndAddress & 0x0FFFFFFF;
  EraseStartAddress = EraseStartAddress - (EraseStartAddress % 0x10000);

  HAL_QSPI_DeInit(&hqspi);
  QSPI_W25Qxx_Init(&hqspi);

  while (EraseEndAddress >= EraseStartAddress)
  {
    QSPI_W25Qxx_EraseSector(EraseStartAddress);
    EraseStartAddress += 0x10000;
  }

  QSPI_W25Qxx_MemoryMappedMode(&hqspi);
  return 1;
}

int MassErase(uint32_t Parallelism)
{
  uint32_t sector;
  uint32_t numSectors = 128;
  
  HAL_QSPI_DeInit(&hqspi);
  QSPI_W25Qxx_Init(&hqspi);

  for (sector = 0; sector < numSectors; sector++)
  {
    QSPI_W25Qxx_EraseSector(sector * 0x10000);
  }

  QSPI_W25Qxx_MemoryMappedMode(&hqspi);
  return 1;
}

uint32_t CheckSum(uint32_t StartAddress, uint32_t Size, uint32_t InitVal)
{
  uint8_t missalignementAddress = StartAddress % 4;
  uint8_t missalignementSize = Size;
  int cnt;
  uint32_t Val;

  StartAddress -= StartAddress % 4;
  Size += (Size % 4 == 0) ? 0 : 4 - (Size % 4);

  for (cnt = 0; cnt < Size; cnt += 4)
  {
    Val = *(uint32_t*)StartAddress;
    if (missalignementAddress)
    {
      switch (missalignementAddress)
      {
        case 1:
          InitVal += (uint8_t)(Val >> 8 & 0xff);
          InitVal += (uint8_t)(Val >> 16 & 0xff);
          InitVal += (uint8_t)(Val >> 24 & 0xff);
          missalignementAddress -= 1;
          break;
        case 2:
          InitVal += (uint8_t)(Val >> 16 & 0xff);
          InitVal += (uint8_t)(Val >> 24 & 0xff);
          missalignementAddress -= 2;
          break;
        case 3:
          InitVal += (uint8_t)(Val >> 24 & 0xff);
          missalignementAddress -= 3;
          break;
      }
    }
    else if ((Size - missalignementSize) % 4 && (Size - cnt) <= 4)
    {
      switch (Size - missalignementSize)
      {
        case 1:
          InitVal += (uint8_t)Val;
          InitVal += (uint8_t)(Val >> 8 & 0xff);
          InitVal += (uint8_t)(Val >> 16 & 0xff);
          missalignementSize -= 1;
          break;
        case 2:
          InitVal += (uint8_t)Val;
          InitVal += (uint8_t)(Val >> 8 & 0xff);
          missalignementSize -= 2;
          break;
        case 3:
          InitVal += (uint8_t)Val;
          missalignementSize -= 3;
          break;
      }
    }
    else
    {
      InitVal += (uint8_t)Val;
      InitVal += (uint8_t)(Val >> 8 & 0xff);
      InitVal += (uint8_t)(Val >> 16 & 0xff);
      InitVal += (uint8_t)(Val >> 24 & 0xff);
    }
    StartAddress += 4;
  }

  return InitVal;
}

uint64_t Verify(uint32_t MemoryAddr, uint32_t RAMBufferAddr, uint32_t Size, uint32_t missalignement)
{
  uint32_t VerifiedData = 0, InitVal = 0;
  uint64_t checksum;
  Size *= 4;
  checksum = CheckSum((uint32_t)MemoryAddr + (missalignement & 0xf), Size - ((missalignement >> 16) & 0xF), InitVal);
  while (Size > VerifiedData)
  {
    if (*(uint8_t*)MemoryAddr++ != *((uint8_t*)RAMBufferAddr + VerifiedData))
      return ((checksum << 32) + (MemoryAddr + VerifiedData));

    VerifiedData++;
  }

  return (checksum << 32);
}

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  HAL_PWREx_ConfigSupply(PWR_LDO_SUPPLY);
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  __HAL_RCC_SYSCFG_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSIState = RCC_HSI_OFF;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 5;
  RCC_OscInitStruct.PLL.PLLN = 160;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;

  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    while (1);
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2 | RCC_CLOCKTYPE_D3PCLK1 | RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    while (1);
  }
}

void HAL_MspInit(void)
{
}
