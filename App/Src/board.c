

#include <board.h>
#include "main.h"
#include "iwdg.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "spi.h"
#include "log.h"

BeaconType Beacon;


uint8_t recUART1;
uint8_t recUART2;

ButtonInfType ButtonInf[BUTTON_MAX];
ButtonType Button[BUTTON_MAX];
AddressType Address;

OutputType Output[OUTPUT_MAX];

uint16_t Detect_u16Timeout = 0;


/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSI|RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL6;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

void Button_Init(void)
{
    memset(&Button, 0 , sizeof(Button));
    memset(&ButtonInf, 0 , sizeof(ButtonInf));

    ButtonInf[0].GPIO = BTN_0_GPIO_Port;
    ButtonInf[0].GPIO_Pin = BTN_0_Pin;

    ButtonInf[1].GPIO = BTN_1_GPIO_Port;
    ButtonInf[1].GPIO_Pin = BTN_1_Pin;

    ButtonInf[2].GPIO = BTN_2_GPIO_Port;
    ButtonInf[2].GPIO_Pin = BTN_2_Pin;

    ButtonInf[3].GPIO = BTN_3_GPIO_Port;
    ButtonInf[3].GPIO_Pin = BTN_3_Pin;

    ButtonInf[4].GPIO = BTN_4_GPIO_Port;
    ButtonInf[4].GPIO_Pin = BTN_4_Pin;

    ButtonInf[5].GPIO = BTN_5_GPIO_Port;
    ButtonInf[5].GPIO_Pin = BTN_5_Pin;

    ButtonInf[6].GPIO = BTN_6_GPIO_Port;
    ButtonInf[6].GPIO_Pin = BTN_6_Pin;

    ButtonInf[7].GPIO = BTN_7_GPIO_Port;
    ButtonInf[7].GPIO_Pin = BTN_7_Pin;

    ButtonInf[8].GPIO = BTN_8_GPIO_Port;
    ButtonInf[8].GPIO_Pin = BTN_8_Pin;

    ButtonInf[9].GPIO = BTN_9_GPIO_Port;
    ButtonInf[9].GPIO_Pin = BTN_9_Pin;

    ButtonInf[10].GPIO = BTN_10_GPIO_Port;
    ButtonInf[10].GPIO_Pin = BTN_10_Pin;

    ButtonInf[11].GPIO = BTN_11_GPIO_Port;
    ButtonInf[11].GPIO_Pin = BTN_11_Pin;

}

void Output_Init(void)
{
    memset(&Output, 0 , sizeof(Output));

    Output[0].GPIO = RE_0_GPIO_Port;
    Output[0].GPIO_Pin = RE_0_Pin;

    Output[1].GPIO = RE_1_GPIO_Port;
    Output[1].GPIO_Pin = RE_1_Pin;

}
void SetupInit(void)
{

    Address.u8Full = ((uint8_t)((~HAL_GPIO_ReadPin(S1_GPIO_Port, S1_Pin)) & 0x01) << 2) | \
		              ((uint8_t)((~HAL_GPIO_ReadPin(S2_GPIO_Port, S2_Pin)) & 0x01) << 1) | \
                       (uint8_t)((~HAL_GPIO_ReadPin(S3_GPIO_Port, S3_Pin)) & 0x01);
	Address.u8Master = Address.u8Full;
    Address.u8Slave = Address.u8Full;
//    Beacon.u32TimeWait = (((uint32_t)Address.u8Slave) << 9) + 200;
//    Beacon.u8TimeWaitToSendLora = Address.u8Slave << 4;
	Button_Init();
	Output_Init();
}

void StartUp(void)
{
    /* USER CODE BEGIN 1 */

    /* USER CODE END 1 */

    /* MCU Configuration--------------------------------------------------------*/

    /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
    HAL_Init();

    /* USER CODE BEGIN Init */

    /* USER CODE END Init */

    /* Configure the system clock */
    SystemClock_Config();

    /* USER CODE BEGIN SysInit */

    /* USER CODE END SysInit */

    /* Initialize all configured peripherals */
	MX_GPIO_Init();
	MX_IWDG_Init();
	MX_SPI2_Init();
	MX_TIM2_Init();
	MX_TIM3_Init();
	MX_USART1_UART_Init();
	MX_USART2_UART_Init();
    /* USER CODE BEGIN 2 */

    /* USER CODE END 2 */

    HAL_UART_Receive_IT(&huart1, &recUART1, 1);
    HAL_UART_Receive_IT(&huart2, &recUART2, 1);
	//HAL_UART_Receive_IT(&huart3, &recUART3, 1);
    /* USER CODE BEGIN 2 */
    HAL_TIM_Base_Start_IT(&htim2);
    HAL_TIM_Base_Start_IT(&htim3);
    //HAL_TIM_Base_Start_IT(&htim4);
    /* USER CODE END 2 */
}

void delay_us(uint32_t t)
{
    uint32_t i = 0;
    for ( i = 0; i < (6 * t); i++)
    {
        ;;

    }

}

void delay_ms(uint32_t t)
{
    uint32_t i = 0;
    for ( i = 0; i < (6600 * t); i++)
    {
        ;;

    }

}


void WDT_Clear(void)
{
	HAL_IWDG_Refresh(&hiwdg);
}


