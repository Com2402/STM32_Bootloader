#include "my_printf.h"


#define TIMEOUT_UART        1000U   // 1 second

static UART_HandleTypeDef *g_huart = NULL;


/* Public Function --------------------------------------------------------------------------------*/\
/**
 * @name UART_Printf_Init.
 * @brief This function used to initialize for for UART printf.
 * @param huart Pointer to a UART_HandleTypeDef structure.
 * @retval None.
*/
void MY_Printf_Init(UART_HandleTypeDef *huart)
{
    g_huart = huart;
}


/**
 * @name UART_Print.
 * @brief This function used to print a simple string.
 * @param str The string that you want to print.
 * @retval None.
*/
void MY_Print(const char *str)
{
    if (g_huart == NULL) return;
    HAL_UART_Transmit(g_huart, (uint8_t *)str, strlen(str), TIMEOUT_UART);
}


/**
 * @name Write.
 * @brief This function used to redirect printf() to UART port.
 * @param ptr The data that you want to print.
 * @param len The length of data.
 * @retval None.
*/
int _write(int file, char *ptr, int len)
{
    if (g_huart == NULL) return 0;
    HAL_UART_Transmit(g_huart, (uint8_t *)ptr, len, TIMEOUT_UART);
    return len;
}

