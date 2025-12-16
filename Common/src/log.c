
#include "log.h"
#include "usart.h"
#include <string.h>
#include "app.h"
char log1[LOG_MAX_SIZE];
uint8_t logLen;
uint16_t logTime;
void DBG_SendStr(const char* str)
{
//    if (BOARD_BTN_SHIP_LIGHT == Board)
//    {
//		HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), strlen(str));
//    }
//	else
//	{
		HAL_GPIO_WritePin(RS485_ENB_GPIO_Port, RS485_ENB_Pin, GPIO_PIN_SET);
		HAL_Delay(1);
		HAL_UART_Transmit(&huart2, (uint8_t*)str, strlen(str), strlen(str) + 10);
		HAL_Delay(2);
		HAL_GPIO_WritePin(RS485_ENB_GPIO_Port, RS485_ENB_Pin, GPIO_PIN_RESET);
//	}

}

void DBG_SendBuffer(uint8_t *buf, const uint16_t len)
{
//    if (BOARD_BTN_SHIP_LIGHT == Board)
//    {
//    	HAL_UART_Transmit(&huart1, buf, len, len);
//    }
//	else
//	{
		HAL_GPIO_WritePin(RS485_ENB_GPIO_Port, RS485_ENB_Pin, GPIO_PIN_SET);
		HAL_Delay(1);
		HAL_UART_Transmit(&huart2, buf, len, len + 10);
		HAL_Delay(2);
		HAL_GPIO_WritePin(RS485_ENB_GPIO_Port, RS485_ENB_Pin, GPIO_PIN_RESET);
//	}
}

