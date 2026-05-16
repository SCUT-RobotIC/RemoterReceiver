/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
int cnt[5]={0};
uint8_t uart_index=0;
uint8_t buffer[25];
uint8_t USART1_RX_BUF[32];
uint8_t isConnected=0;
uint8_t dataSend[23];
uint8_t wrongState=0;
uint16_t connectCnt=0;
uint8_t rstCnt=0,emergencyCnt=0;
uint8_t totalFault=0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)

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
  MX_I2C1_Init();
  MX_SPI2_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_USART3_UART_Init();
  /* USER CODE BEGIN 2 */
	HAL_TIM_Base_Start_IT(&htim2);
	HAL_TIM_Base_Start_IT(&htim3);
	HAL_UART_Receive_IT(&huart1, buffer, 1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV2;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
			
			isConnected=3;
			if(uart_index== 0 && buffer[0]!=0xF7){
				HAL_UART_Receive_IT(&huart1, buffer, 1);
					
			}
			else{
        USART1_RX_BUF[uart_index++] = buffer[0];

        if (uart_index ==23)
        {
            if (USART1_RX_BUF[0] == 0xF7 && USART1_RX_BUF[1] == 0x7F && USART1_RX_BUF[21] == 0xF9 &&USART1_RX_BUF[22] == 0x9F) {
							connectCnt=100;
							uart_index= 0;
							for(uint8_t i = 0; i<=22;i++){
								dataSend[i]=USART1_RX_BUF[i];
								if(totalFault>0) totalFault--;
							}
            }
						else{
							__set_FAULTMASK(1);
							NVIC_SystemReset();
							wrongState=3;
							totalFault++;
						}
        }
				

        HAL_UART_Receive_IT(&huart1, buffer, 1);
				
			}
		}
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == htim3.Instance) 
	{
		if(connectCnt>1) connectCnt--;
		else if(connectCnt==1) {
			__set_FAULTMASK(1);
			NVIC_SystemReset();
		}
		if(cnt[0]<=99) cnt[0]++;
		else {cnt[0]=0;HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_4);}
		if(isConnected>0) HAL_GPIO_WritePin(GPIOB,GPIO_PIN_5,1);
		else HAL_GPIO_WritePin(GPIOB,GPIO_PIN_5,0);
		if(wrongState>0) HAL_GPIO_WritePin(GPIOB,GPIO_PIN_3,1);
		else HAL_GPIO_WritePin(GPIOB,GPIO_PIN_3,0);
		
		//emergency
		if(dataSend[2]==0x0F||dataSend[2]==0xFF) emergencyCnt=100;
		if(emergencyCnt>0){
			emergencyCnt--;
			HAL_GPIO_WritePin(GPIOB,GPIO_PIN_8,1);
			HAL_GPIO_WritePin(GPIOA,GPIO_PIN_5,1);
		}
		else 
		{
			HAL_GPIO_WritePin(GPIOB,GPIO_PIN_8,0);
			HAL_GPIO_WritePin(GPIOA,GPIO_PIN_5,0);
		}
		//rst
		if(dataSend[2]==0xF0||dataSend[2]==0xFF) rstCnt=100;
		if(rstCnt>0){
			rstCnt--;
			HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,1);
			HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,0);
		}
		else 
		{
			HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,0);
			HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,1);
		}	
	}
	if(htim->Instance == htim2.Instance){
		if(isConnected>0){
			 HAL_UART_Transmit_IT(&huart2,dataSend,23);
			}
		}
	
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
