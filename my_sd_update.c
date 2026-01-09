#include "my_sd_update.h"
#include "fatfs.h"

UINT bytesRead;

static void Flash_Erase(uint32_t startAddr, uint32_t size);
static void Flash_Write(uint32_t address, uint8_t *data, uint32_t len);


static void Flash_Erase(uint32_t startAddr, uint32_t size)
{
    HAL_FLASH_Unlock();

    FLASH_EraseInitTypeDef erase;
    uint32_t pageError;

    uint32_t startPage = (startAddr - 0x08000000) / FLASH_PAGE_SIZE;
    uint32_t numPages  = (size + FLASH_PAGE_SIZE - 1) / FLASH_PAGE_SIZE;

    erase.TypeErase   = FLASH_TYPEERASE_PAGES;
    erase.PageAddress = 0x08000000 + startPage * FLASH_PAGE_SIZE;
    erase.NbPages     = numPages;

    HAL_FLASHEx_Erase(&erase, &pageError);

    HAL_FLASH_Lock();
}




static void Flash_Write(uint32_t address, uint8_t *data, uint32_t len)
{
    HAL_FLASH_Unlock();

    for (uint32_t i = 0; i < len; i += 2)
    {
        uint16_t halfWord = data[i] | (data[i + 1] << 8);
        HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, address + i, halfWord);
    }

    HAL_FLASH_Lock();
}



void SD_JumpToApp(void)
{
  // HAL_RCC_DeInit();
  // HAL_DeInit();

  // Tắt các ngắt lỗi
  SCB->SHCSR &= ~(SCB_SHCSR_USGFAULTENA_Msk |
                  SCB_SHCSR_BUSFAULTENA_Msk |
                  SCB_SHCSR_MEMFAULTENA_Msk);

  // Set lại MSP
  __set_MSP(*(__IO uint32_t*) APP_ADDRESS);

  // Nhảy tới địa chỉ Reset Handler
  pFunction app_entry = (pFunction) (*(__IO uint32_t*) (APP_ADDRESS+4));
  app_entry();
}



void SD_FirmwareUpdate(void)
{
    uint8_t buffer[512];
    uint32_t flashAddr = APP_ADDRESS;
    uint32_t totalBytes = 0;
    uint32_t written = 0;
    uint8_t lastPercent = 0;

    // printf("Mounting SD card...\r\n");
    if (f_mount(&USERFatFS, "", 1) != FR_OK)
    {
        // printf("SD mount failed!\r\n");
        return;
    }

    // printf("Opening firmware USERFile...\r\n");
    if (f_open(&USERFile, FW_FILE_NAME, FA_READ) != FR_OK)
    {
        // printf("File not found!\r\n");
        return;
    }

    totalBytes = f_size(&USERFile);
    // printf("Firmware size: %lu bytes\r\n", totalBytes);

    // printf("Erasing flash...\r\n");
    Flash_Erase(APP_ADDRESS, totalBytes);

    // printf("Start programming...\r\n");

    while (1)
    {
        if (f_read(&USERFile, buffer, sizeof(buffer), &bytesRead) != FR_OK)
            break;

        if (bytesRead == 0)
            break;

        Flash_Write(flashAddr, buffer, bytesRead);

        flashAddr += bytesRead;
        written   += bytesRead;

        uint8_t percent = (written * 100) / totalBytes;
        if (percent != lastPercent)
        {
            lastPercent = percent;
            // printf("Update: %d%%\r\n", percent);

            HAL_GPIO_TogglePin(LED_PORT, LED_PIN);
        }
    }

    f_close(&USERFile);

    // printf("Update DONE!\r\n");
    HAL_GPIO_WritePin(LED_PORT, LED_PIN, GPIO_PIN_SET);
}