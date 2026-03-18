#ifndef __STM32H7xx_HAL_CONF_H
#define __STM32H7xx_HAL_CONF_H

#define STM32H743xx
#define USE_HAL_DRIVER

#ifdef __cplusplus
 extern "C" {
#endif

#define HAL_MODULE_ENABLED
#define HAL_GPIO_MODULE_ENABLED
#define HAL_RCC_MODULE_ENABLED
#define HAL_PWR_MODULE_ENABLED
#define HAL_CORTEX_MODULE_ENABLED
#define HAL_QSPI_MODULE_ENABLED
#define HAL_MDMA_MODULE_ENABLED

#include "stm32h7xx_hal.h"

#ifdef __cplusplus
}
#endif

#endif
