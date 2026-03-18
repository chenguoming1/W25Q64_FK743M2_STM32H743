# Makefile for W25Q64 External Loader
# Compatible with ARM GCC (included in STM32CubeIDE)

PREFIX = "/Applications/STM32CubeIDE.app/Contents/Eclipse/plugins/com.st.stm32cube.ide.mcu.externaltools.gnu-tools-for-stm32.13.3.rel1.macos64_1.0.0.202411102158/tools/bin/arm-none-eabi-"
CC = $(PREFIX)gcc
LD = $(PREFIX)ld
OBJCOPY = $(PREFIX)objcopy
SIZE = $(PREFIX)size

# Paths
PROJECT_ROOT = $(shell pwd)
INC_DIR = $(PROJECT_ROOT)/Includes
SRC_DIR = $(PROJECT_ROOT)/Sources
VENDOR_ROOT = /Users/aungbonaing/Downloads/vendor_project

# MCU settings
TARGET = STM32H743II
FPU = -mfpu=fpv5-d16
FLOAT_ABI = -mfloat-abi=hard
MCU_FLAGS = -mcpu=cortex-m7 $(FPU) $(FLOAT_ABI)

# Directories
BUILD_DIR = build

# Defines
DEFINES = -DUSE_HAL_DRIVER -DSTM32H743xx

# Includes - Use only vendor's HAL to avoid conflicts
INCLUDES = -I$(INC_DIR)/Loader \
           -I$(VENDOR_ROOT)/Core/Inc \
           -I$(VENDOR_ROOT)/Drivers/CMSIS/Device/ST/STM32H7xx/Include \
           -I$(VENDOR_ROOT)/Drivers/CMSIS/Core/Include \
           -I$(VENDOR_ROOT)/Drivers/STM32H7xx_HAL_Driver/Inc

# Flags
CFLAGS = $(MCU_FLAGS) -mthumb $(DEFINES) $(INCLUDES) \
         -Wall -fdata-sections -ffunction-sections \
         -O0 -g3 -fno-strict-aliasing

LDSCRIPT = $(PROJECT_ROOT)/STM32H743IITX_RAM.ld

LDFLAGS = $(MCU_FLAGS) -mthumb -T$(LDSCRIPT) \
          -Wl,--gc-sections \
          -Wl,--undefined=Init -Wl,--undefined=Write -Wl,--undefined=SectorErase \
          -Wl,--undefined=MassErase -Wl,--undefined=CheckSum -Wl,--undefined=Verify \
          -Wl,--undefined=StorageInfo \
          -u Reset_Handler \
          --specs=nosys.specs --specs=nano.specs \
          -Wl,-Map=$(BUILD_DIR)/loader.map

# Targets
TARGET_NAME = W25Q64_STM32H743_FK743M2
OUTPUT = $(BUILD_DIR)/$(TARGET_NAME).stldr
ELF = $(BUILD_DIR)/$(TARGET_NAME).elf

# Source files - Loader
LOADER_OBJ = $(BUILD_DIR)/Loader_Src.o $(BUILD_DIR)/Dev_Inf.o

# Source files - HAL
HAL_OBJ = $(BUILD_DIR)/stm32h7xx_hal.o \
          $(BUILD_DIR)/stm32h7xx_hal_qspi.o \
          $(BUILD_DIR)/stm32h7xx_hal_gpio.o \
          $(BUILD_DIR)/stm32h7xx_hal_rcc.o \
          $(BUILD_DIR)/stm32h7xx_hal_rcc_ex.o \
          $(BUILD_DIR)/stm32h7xx_hal_pwr.o \
          $(BUILD_DIR)/stm32h7xx_hal_pwr_ex.o \
          $(BUILD_DIR)/stm32h7xx_hal_cortex.o \
          $(BUILD_DIR)/system_stm32h7xx.o

OBJECTS = $(LOADER_OBJ) $(HAL_OBJ)

.PHONY: all clean

all: $(OUTPUT)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/Loader_Src.o: $(SRC_DIR)/Loader/Loader_Src.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/Dev_Inf.o: $(SRC_DIR)/Loader/Dev_Inf.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/stm32h7xx_hal.o: $(VENDOR_ROOT)/Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/stm32h7xx_hal_qspi.o: $(VENDOR_ROOT)/Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_qspi.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/stm32h7xx_hal_gpio.o: $(VENDOR_ROOT)/Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_gpio.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/stm32h7xx_hal_rcc.o: $(VENDOR_ROOT)/Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_rcc.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/stm32h7xx_hal_rcc_ex.o: $(VENDOR_ROOT)/Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_rcc_ex.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/stm32h7xx_hal_pwr.o: $(VENDOR_ROOT)/Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_pwr.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/stm32h7xx_hal_pwr_ex.o: $(VENDOR_ROOT)/Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_pwr_ex.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/stm32h7xx_hal_cortex.o: $(VENDOR_ROOT)/Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_cortex.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/system_stm32h7xx.o: $(VENDOR_ROOT)/Core/Src/system_stm32h7xx.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(ELF): $(OBJECTS)
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@
	$(SIZE) $@

$(OUTPUT): $(ELF)
	cp $(ELF) $@
	@echo "Built: $@"

clean:
	rm -rf $(BUILD_DIR)
