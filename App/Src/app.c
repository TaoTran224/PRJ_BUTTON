
#include "app.h"
#include "interrupt.h"
#include "calculator.h"
#include "log.h"
#include "rf_func.h"
#include "board.h"

Int_FlagInType State = {.au32Value = 0};
Int_FlagInType MaskState = {.au32Value = 0};

UARTDataType Lora_Rec;
UARTDataType DBG_Rec;

uint8_t Lora_u8Seq;
BoardType Board;

bool Flag_Broken = false;
bool Flag_BilletJamp = false;

void RS485_SendBuffer(uint8_t* buf, uint16_t len)
{
    HAL_GPIO_WritePin(RS485_ENB_GPIO_Port, RS485_ENB_Pin, GPIO_PIN_RESET);
    HAL_Delay(1);
    HAL_UART_Transmit(&huart2, buf, len, len + 10);
    HAL_Delay(4);
    HAL_GPIO_WritePin(RS485_ENB_GPIO_Port, RS485_ENB_Pin, GPIO_PIN_SET);
}

void RS485_SendStr(char* str)
{
    HAL_GPIO_WritePin(RS485_ENB_GPIO_Port, RS485_ENB_Pin, GPIO_PIN_RESET);
    HAL_Delay(1);
    HAL_UART_Transmit(&huart2, (uint8_t*)str, strlen(str), strlen(str) + 10);
    HAL_Delay(4);
    HAL_GPIO_WritePin(RS485_ENB_GPIO_Port, RS485_ENB_Pin, GPIO_PIN_SET);
}

void Lora_SendBuffer(uint8_t* buf, uint16_t len)
{
#ifdef DBG_SEND
	DBG_SendStr("Lora_SendBuffer\n");
	DBG_SendBuffer(buf, len);
#endif
    HAL_UART_Transmit(&huart1, buf, len, len + 10);
}


void ButtonShipLight_GetState(uint32_t* out)
{
	uint32_t temp = 0;
	for (uint8_t i = 0; i < BUTTON_MAX; i++)
	{
		if (GPIO_PIN_RESET == HAL_GPIO_ReadPin(ButtonInf[i].GPIO, ButtonInf[i].GPIO_Pin))
		{
			Button[i].bIsPress = true;
			temp |= (uint32_t)1<<(30 - (i << 1));
		}
	}
	*out = temp;
}
void ButtonShipLight_Process(void)
{

    if (true == State.bits.S_PROCESS_BTN_SHIP_LIGHT)
    {
		uint8_t buf[10] = {STX, 0, 0, CMD_READ_BUTTON, 0, 0, 0, 0, 0, 0};
		uint8_t buf_len = 0;
		uint32_t btn= 0;
#ifdef DBG_SEND
        DBG_SendStr("ButtonShipLight_Process\n");
#endif
        HAL_GPIO_WritePin(LED_STT_GPIO_Port, LED_STT_Pin, GPIO_PIN_RESET);
        ButtonShipLight_GetState(&btn);
#ifdef DBG_SEND
		logLen = sprintf(log1, "Btn = %lu\n", btn);
        DBG_SendStr(log1);
#endif
		buf_len = 10;
        buf[1] = buf_len;
        buf[2] = Lora_u8Seq++;
		buf[4] = Address.u8Full;

		buf[5] = (uint8_t)((btn>>24) & 0xFF);
		buf[6] = (uint8_t)((btn>>16) & 0xFF);
		buf[7] = (uint8_t)((btn>>8) & 0xFF);
#ifdef DBG_SEND
        DBG_SendBuffer(buf + 5, 3);
#endif
        buf[buf_len - 1] = ETX;
        buf[buf_len - 2] = XOR_Cal(buf, 1, buf_len - 3);

        Rf_SendData(buf, buf_len);
        HAL_GPIO_WritePin(LED_STT_GPIO_Port, LED_STT_Pin, GPIO_PIN_SET);
        State.bits.S_PROCESS_BTN_SHIP_LIGHT = false;
    }

}

void ButtonTarget_Process(void)
{
    if (true == State.bits.S_PROCESS_BTN_TARGET)
    {
		uint8_t buf[10] = {STX, 0, 0, CMD_READ_BUTTON, 0, 0, 0, 0, 0, 0};
		uint8_t buf_len = 0;
		uint32_t btn= 0;
#ifdef DBG_SEND
        DBG_SendStr("ButtonTarget_Process\n");
#endif
        HAL_GPIO_WritePin(LED_STT_GPIO_Port, LED_STT_Pin, GPIO_PIN_RESET);
        ButtonShipLight_GetState(&btn);
#ifdef DBG_SEND
		logLen = sprintf(log1, "Btn = %lu\n", btn);
        DBG_SendStr(log1);
#endif
		buf_len = 10;
        buf[1] = buf_len;
        buf[2] = Lora_u8Seq++;
		buf[4] = Address.u8Full;

		buf[5] = (uint8_t)((btn>>24) & 0xFF);
		buf[6] = (uint8_t)((btn>>16) & 0xFF);
		buf[7] = (uint8_t)((btn>>8) & 0xFF);
#ifdef DBG_SEND
        DBG_SendBuffer(buf + 5, 3);
#endif
        buf[buf_len - 1] = ETX;
        buf[buf_len - 2] = XOR_Cal(buf, 1, buf_len - 3);

        Lora_SendBuffer(buf, buf_len);
        HAL_GPIO_WritePin(LED_STT_GPIO_Port, LED_STT_Pin, GPIO_PIN_SET);
        State.bits.S_PROCESS_BTN_TARGET = false;
    }
}

static bool AnalyzeRfRec(uint8_t *buf, uint8_t len)
{
#ifdef DBG_SEND
	DBG_SendStr("AnalyzeRfRec\n");
	DBG_SendBuffer(buf, len);
#endif
	if ((len == buf[1]) && (true == XOR_Check(buf, 1, len - 3, buf[len - 2])) &&
	(STX == buf[0]) && (ETX == buf[len - 1]) && (Address.u8Master == (buf[4] & ADDR_MASTER)))
	{
#ifdef DBG_SEND
		DBG_SendStr("AnalyzeRfRec\n");
#endif
		return true;
	}
	return false;
}

void ControlTarget_Process(void)
{
	if (true == State.bits.S_PROCESS_CONTROL_TARGET)
	{
#ifdef DBG_SEND
        DBG_SendStr("Rf_RecProcess\n");
#endif
		if ((true == AnalyzeRfRec(Lora_Rec.au8Buf, Lora_Rec.u8Len)) && (10 == Lora_Rec.u8Len))
		{
			uint32_t out = ((uint32_t)Lora_Rec.au8Buf[5] << 24) + ((uint32_t)Lora_Rec.au8Buf[6] << 16) + ((uint32_t)Lora_Rec.au8Buf[7] << 8);
#ifdef DBG_SEND
			logLen = sprintf(log1, "Out = %lu\n", out);
			DBG_SendStr(log1);
#endif
			for (uint8_t i = 0; i < OUTPUT_MAX; i++)
			{
				if (0x01 == ((uint8_t)(out>>(30 - (i << 1))) & 0x03))
				{
					Output[i].eu8Mode = M_ON;
				}
				else
				{
					Output[i].eu8Mode = M_OFF;
				}
			}
		}
		Lora_Rec.u8Len = 0;
		memset(&Lora_Rec, 0, sizeof(Lora_Rec));
		HAL_GPIO_WritePin(LED_STT_GPIO_Port, LED_STT_Pin, GPIO_PIN_SET);
		State.bits.S_PROCESS_CONTROL_TARGET = false;
	}
}


void Output_Process(void)
{
    for (uint8_t i = 0; i < OUTPUT_MAX; i++)
    {
        if (M_ON == Output[i].eu8Mode)
        {
            HAL_GPIO_WritePin(Output[i].GPIO, Output[i].GPIO_Pin, GPIO_PIN_RESET);
        }
        else if (M_OFF == Output[i].eu8Mode)
        {
            HAL_GPIO_WritePin(Output[i].GPIO, Output[i].GPIO_Pin, GPIO_PIN_SET);
        }
    }
}

void Config_Module(void)
{
    State.bits.S_STARTUP = true;
	SetupInit();

#ifdef DBG_SEND
    logLen = sprintf(log1, "Address.u8Master = %d\n", (uint16_t)Address.u8Master);
    DBG_SendStr(log1);
    DBG_SendBuffer(&Address.u8Master, 1);
    logLen = sprintf(log1, "Address.u8Slave = %d\n", (uint16_t)Address.u8Slave);
    DBG_SendStr(log1);
    DBG_SendBuffer(&Address.u8Slave, 1);
    logLen = sprintf(log1, "Address.u8Full = %d\n", (uint16_t)Address.u8Full);
    DBG_SendStr(log1);
    DBG_SendBuffer(&Address.u8Full, 1);
    logLen = sprintf(log1, "Beacon.u32TimeWait = %d\n", Beacon.u32TimeWait);
    DBG_SendStr(log1);
	//Battery_Measurement();
	//DebugOut();
#endif
    State.bits.S_STARTUP = false;
}


void Led_StartUp(BoardType type)
{
	for (uint8_t i = 0; i < 5; i++)
	{
		WDT_Clear();
		HAL_GPIO_WritePin(LED_RUN_GPIO_Port, LED_RUN_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(LED_STT_GPIO_Port, LED_STT_Pin, GPIO_PIN_RESET);
		HAL_Delay(200);
		HAL_GPIO_WritePin(LED_RUN_GPIO_Port, LED_RUN_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(LED_STT_GPIO_Port, LED_STT_Pin, GPIO_PIN_SET);
		HAL_Delay(200);
	}
}



void Rf_RecProcess(void)
{
	if (true == Rf.bFlagRec)
	{
#ifdef DBG_SEND
        DBG_SendStr("Rf_RecProcess\n");
#endif
		Rf_ReceiveData(Rf.au8Buf, &Rf.u16BufRealLen);
		Rf_OldDataLen = Rf.u16BufRealLen;
		memcpy(Rf_OldData, Rf.au8Buf, Rf_OldDataLen);
		if (true == AnalyzeRfRec(Rf_OldData, Rf_OldDataLen))
		{
#ifdef DBG_SEND
			logLen = sprintf(log1, "INPUT=%d\n",Rf.au8Buf[5]>>4);
        	DBG_SendStr(log1);
#endif

		}
		Rf_SendData((uint8_t*)"V1 TRANSFER RETURN\n", 19);
		Rf_ModeRx();
		Rf.bFlagRec = false;
		u32TimeConfigRf = 0;
	}
}

void Rf_Config(void)
{
	 if (20000 <=u32TimeConfigRf)
	 {
		 //Battery_Measurement();
		 Rf_Init();
		 Rf_ModeRx();
		 u32TimeConfigRf = 0;
	 }
}