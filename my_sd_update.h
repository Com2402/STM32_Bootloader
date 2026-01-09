#ifndef SD_UPDATE_H
#define SD_UPDATE_H

#include "stm32f1xx_hal.h"

#define APP_ADDRESS        0x08005000
#define FLASH_PAGE_SIZE    1024
#define LED_PORT           GPIOC
#define LED_PIN            GPIO_PIN_13
#define FW_FILE_NAME       "app.bin"

typedef void (*pFunction)(void);

void SD_JumpToApp(void);
void SD_FirmwareUpdate(void);


#endif