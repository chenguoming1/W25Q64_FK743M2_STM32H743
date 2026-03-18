# W25Q64 External Flash Loader for STM32H743

Custom external flash loader for STMicroelectronics STM32CubeProgrammer to program the W25Q64 QSPI flash memory on the FK743M2 development board (反客 STM32H743IIT6).

## Overview

This project creates a `.stldr` file that allows STM32CubeProgrammer to flash UI assets and other data to the external W25Q64 8MB QSPI flash memory connected to the STM32H743.

## Hardware Configuration

- **MCU**: STM32H743IIT6
- **Flash**: W25Q64 (64Mbit / 8MB)
- **QSPI Interface**: QUADSPI peripheral
- **Flash Address**: 0x90000000
- **QSPI Pins**:
  - PB2 (CLK)
  - PB6 (CS)
  - PD11 (IO0)
  - PD12 (IO1)
  - PE2 (IO2)
  - PD13 (IO3)

## Project Structure

```
W25Q64_FK743M2_STM32H743/
├── README.md
├── Makefile                    # Build configuration
├── STM32H743IITX_RAM.ld       # Linker script for RAM execution
├── Sources/
│   └── Loader/
│       ├── Loader_Src.c        # QSPI driver + loader functions
│       └── Dev_Inf.c          # Flash memory info structure
└── Includes/
    └── Loader/
        ├── Loader_Src.h       # Function declarations
        └── Dev_Inf.h          # Structure definitions
```

## Loader Functions

| Function | Description |
|----------|-------------|
| `Init()` | Initialize QSPI peripheral and configure flash in memory-mapped mode |
| `Write()` | Write data to flash (auto-erases 64KB sectors as needed) |
| `SectorErase()` | Erase specified address range |
| `MassErase()` | Erase entire flash chip |
| `Verify()` | Verify written data by checksum comparison |
| `CheckSum()` | Calculate checksum of memory region |

## Flash Memory Specifications

- **Device Name**: W25Q64_STM32H743_FK743M2
- **Type**: NOR FLASH
- **Size**: 8MB (0x00800000)
- **Page Size**: 256 bytes (0x100)
- **Erase Value**: 0xFF
- **Sector Size**: 64KB (for block erase)
- **Number of Sectors**: 128

## Building

```bash
cd ~/Downloads/W25Q64_FK743M2_STM32H743
make clean
make
```

Output: `build/W25Q64_STM32H743_FK743M2.stldr`

## Installation

Copy the `.stldr` file to the STM32CubeProgrammer external loader directory:

**macOS:**
```bash
cp build/W25Q64_STM32H743_FK743M2.stldr "/Applications/STMicroelectronics/STM32Cube/STM32CubeProgrammer/STM32CubeProgrammer.app/Contents/MacOs/bin/ExternalLoader/"
```

**Windows:**
```
C:\Program Files\STMicroelectronics\STM32Cube\STM32CubeProgrammer\bin\ExternalLoader\
```

## Usage in STM32CubeProgrammer

1. Connect to your board
2. Go to **External Loader** tab
3. Select **W25Q64_STM32H743_FK743M2**
4. Use Read/Erase/Program operations on the external flash

## Development Notes

### Key QSPI Configuration

```c
// Clock: QSPI sourced from D1HCLK
RCC_QSPICLKSOURCE_D1HCLK

// QSPI Initialization
ClockPrescaler = 1         // 1:1 divider
FifoThreshold = 32         // 32 bytes
FlashSize = 23             // 2^23 = 8MB
ChipSelectHighTime = 1     // 1 cycle
ClockMode = 3              // CPOL=1, CPHA=1

// Read: Standard SPI (0x03)
// Write: Page Program (0x02)
// Erase: Sector (4KB) = 0x20, Block (64KB) = 0xD8
```

### W25Q64 Command Set

| Command | Opcode | Description |
|---------|--------|-------------|
| Write Enable | 0x06 | Enable write operations |
| Read Status Reg | 0x05 | Read status register |
| Read Data | 0x03 | Standard SPI read |
| Page Program | 0x02 | Write page (up to 256 bytes) |
| Sector Erase (4KB) | 0x20 | Erase 4KB sector |
| Block Erase (64KB) | 0xD8 | Erase 64KB block |
| Chip Erase | 0xC7 | Erase entire chip |
| Reset Enable | 0x66 | Enable reset |
| Reset Device | 0x99 | Reset the flash |
| Fast Read Quad IO | 0xEB | Quad-line read (memory mapped) |

## Adapting for Other Flash Chips

### 1. Modify `Dev_Inf.c`

```c
struct StorageInfo const StorageInfo = {
   "YOUR_CHIP_NAME",
   NOR_FLASH,
   0x90000000,                    // Start address
   YOUR_FLASH_SIZE,              // Size in bytes
   YOUR_PAGE_SIZE,               // Page size
   0xFF,                         // Erase value
   {NUM_SECTORS, SECTOR_SIZE, ...}
};
```

### 2. Modify Flash Commands in `Loader_Src.c`

Adjust these commands if your flash uses different opcodes:

```c
#define W25Qxx_CMD_WriteEnable      0x06
#define W25Qxx_CMD_SectorErase     0x20
#define W25Qxx_CMD_BlockErase_64K 0xD8
#define W25Qxx_CMD_PageProgram     0x02
#define W25Qxx_CMD_ReadStatus_REG1 0x05
```

### 3. Adjust QSPI Settings

For different flash sizes:
- `FlashSize = log2(size) - 1`
- W25Q64 (8MB): FlashSize = 23
- W25Q128 (16MB): FlashSize = 24
- W25Q256 (32MB): FlashSize = 25

## Troubleshooting

### Loader not appearing in STM32CubeProgrammer
- Ensure `.stldr` file is in the correct ExternalLoader directory
- Restart STM32CubeProgrammer after copying

### Write operation fails
- Check QSPI pin connections
- Verify flash chip is powered
- Try erasing before writing

### Device becomes unresponsive after programming
- The loader runs from RAM and shouldn't affect internal flash
- Try power cycling the board
- Use ST-Link recovery if needed

## References

- [ST External Loader Guide](https://community.st.com/t5/stm32-mcus/how-to-implement-and-use-your-own-external-flash-loader-an/ta-p/597752)
- [W25Q64 Datasheet](https://www.winbond.com/resource-files/W25Q64JV%20SPI%20ReG%2008-22-2018%20plus%20Security%20DN.pdf)
- [STM32H743 Reference Manual](https://www.st.com/resource/en/reference_manual/dm00174088-stm32h742xbi-and-stm32h743xi-advanced-arm-based-32-bit-mcus-stmicroelectronics.pdf)

## License

This project is for educational purposes. Based on STMicroelectronics external loader templates and Winbond W25Q64 specifications.
