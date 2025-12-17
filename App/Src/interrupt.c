
#include "interrupt.h"
#include "board.h"
#include "si4432.h"
#include "rf_func.h"
#include "log.h"
#include "inc_def.h"

#define TIME_WAIT_SEND_LORA (uint16_t)(50)

volatile uint16_t LED_Blink = 0;
volatile uint16_t u16TimeWaitSendLora = 0;
volatile uint32_t u32TimeSendRf = 0;

volatile uint32_t u32TimeConfigRf;


volatile uint16_t Out_Blink = 0;

//void Button_Detect(void)
//{
//	for (uint8_t i = 0; i < BUTTON_MAX; i++)
//	{
//		if (GPIO_PIN_RESET == HAL_GPIO_ReadPin(ButtonInf[i].GPIO, ButtonInf[i].GPIO_Pin))
//		{
//			Button[i].bIsPress = true;
//		}
//		else
//		{
//			Button[i].bIsPress = false;
//		}
//	}
//}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim)
{
	if (htim->Instance == htim2.Instance)
	{
#ifdef DBG_SEND
        logTime++;
#endif
		u32TimeConfigRf++;
        if (false == State.bits.S_STARTUP)
        {
            if (900 <= (LED_Blink++))
            {
                HAL_GPIO_WritePin(LED_RUN_GPIO_Port, LED_RUN_Pin, GPIO_PIN_RESET);
			}
            if (1000 <= LED_Blink)
            {
                HAL_GPIO_WritePin(LED_RUN_GPIO_Port, LED_RUN_Pin, GPIO_PIN_SET);
                LED_Blink = 0;
            }
            if (10000 <= (Out_Blink++))
            {
                HAL_GPIO_WritePin(RE_0_GPIO_Port, RE_0_Pin, GPIO_PIN_RESET);
				HAL_GPIO_WritePin(RE_1_GPIO_Port, RE_1_Pin, GPIO_PIN_SET);
			}
            if (15000 <= Out_Blink)
            {
                HAL_GPIO_WritePin(RE_0_GPIO_Port, RE_0_Pin, GPIO_PIN_SET);
				HAL_GPIO_WritePin(RE_1_GPIO_Port, RE_1_Pin, GPIO_PIN_RESET);
                Out_Blink = 0;
            }
		}
		if (BOARD_CONTROL_TARGET == Board)
		{
			if ((true == Lora_Rec.bFlagRec) && (false == State.bits.S_PROCESS_CONTROL_TARGET))
			{
				if (30 <= Lora_Rec.u16Timeout++)
				{
					Lora_Rec.bFlagRec = false;
					State.bits.S_PROCESS_CONTROL_TARGET = true;
				}
			}		
		}
		
	}
	else if (htim->Instance == htim3.Instance) // button, 50ms
	{
		if (BOARD_BTN_SHIP_LIGHT == Board)
		{
			if (20 <= u32TimeSendRf++)
			{
				State.bits.S_PROCESS_BTN_SHIP_LIGHT = true;
				u32TimeSendRf = 0;
			}
		}
		else if (BOARD_BTN_TARGET == Board)
		{
			if (40 <= u32TimeSendRf++)
			{
				State.bits.S_PROCESS_BTN_TARGET = true;
				u32TimeSendRf = 0;
			}
		}
	}
}


void HAL_UART_RxCpltCallback(UART_HandleTypeDef* huart)
{
    if (huart->Instance == USART2) //RS485
	{
		//uint8_t rec2 = recUART2;
		HAL_UART_Receive_IT(&huart2, &recUART2, 1);
	}
    else if (huart->Instance == USART1) //Lora, DBG
	{
		if (BOARD_CONTROL_TARGET == Board)
		{
			if (false == State.bits.S_PROCESS_CONTROL_TARGET)
			{
				Lora_Rec.au8Buf[Lora_Rec.u8Len++] = recUART1;
				Lora_Rec.u16Timeout = 0;
				Lora_Rec.bFlagRec = true;
				if (UART_MAX_LEN <= Lora_Rec.u8Len)
				{
					memset(&Lora_Rec.au8Buf, 0, sizeof(Lora_Rec.au8Buf));
					Lora_Rec.u8Len = 0;
				}
			}
		}
		HAL_UART_Receive_IT(&huart1, &recUART1, 1);
	}
}


