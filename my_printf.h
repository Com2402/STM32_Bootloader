#ifndef MY_PRINTF_H
#define MY_PRINTF_H

#include "stm32f1xx_hal.h"
#include <stdio.h>
#include <string.h>


/* Public Function Prototype ----------------------------------------------------------------------*/\
void MY_Printf_Init(UART_HandleTypeDef *huart);
void MY_Print(const char *str);

#endif
