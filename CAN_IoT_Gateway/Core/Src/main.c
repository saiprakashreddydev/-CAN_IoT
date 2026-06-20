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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "CANSPI.h"
#include "st7735.h"
#include "fonts.h"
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
SPI_HandleTypeDef hspi1;
SPI_HandleTypeDef hspi2;

/* USER CODE BEGIN PV */
uCAN_MSG rxMessage;
unsigned char str[10];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI2_Init(void);
static void MX_SPI1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void Request_Node(unsigned int id)
{
	uCAN_MSG txMessage;
	txMessage.frame.idType = dSTANDARD_CAN_MSG_ID_2_0B;
	txMessage.frame.id = id;
	txMessage.frame.dlc = 8;
	txMessage.frame.data0 = 0;
	txMessage.frame.data1 = 0;
	txMessage.frame.data2 = 0;
	txMessage.frame.data3 = 0;
	txMessage.frame.data4 = 0;
	txMessage.frame.data5 = 0;
	txMessage.frame.data6 = 0;
	txMessage.frame.data7 = 0;
	CANSPI_Transmit(&txMessage);
	HAL_Delay(200);
}
void clear_buff(void)
{
	memset(&rxMessage,'\0', sizeof(rxMessage));
	rxMessage.frame.id = 555;
}
void Collect_Data(uCAN_MSG *tempMessage)
  {
  	  		   if(tempMessage->frame.id == NODE1_ID)
  	  			{
  	  			sprintf(str,"%d",tempMessage->frame.data0);
  	  			ST7735_WriteString(95,33,str,Font_11x18,ST7735_WHITE,ST7735_BLACK);
  	  			}
  	  			if(tempMessage->frame.id == NODE2_ID)
  	  			{
  	  			sprintf(str,"%d",tempMessage->frame.data0);
  	  			ST7735_WriteString(95,48,str,Font_11x18,ST7735_WHITE,ST7735_BLACK);
  	  			}
  	  			if(tempMessage->frame.id == NODE3_ID)
  	  			{
  	  			sprintf(str,"%d",tempMessage->frame.data0);
  	  			ST7735_WriteString(95,64,str,Font_11x18,ST7735_WHITE,ST7735_BLACK);
  	  			}
  	  			if(tempMessage->frame.id == NODE4_ID)
  	  			{
  	  			sprintf(str,"%d",tempMessage->frame.data0);
  	  	  		ST7735_WriteString(95,79,str,Font_11x18,ST7735_WHITE,ST7735_BLACK);
  	  			}
  	  			if(tempMessage->frame.id == NODE5_ID)
  	   			{
   		  		sprintf(str,"%d",tempMessage->frame.data0);
  	  			ST7735_WriteString(95,94,str,Font_11x18,ST7735_WHITE,ST7735_BLACK);
  	   			}
  	  			if(tempMessage->frame.id == NODE6_ID)
   	  			{
   				sprintf(str,"%d",tempMessage->frame.data0);
  	  	 		ST7735_WriteString(95,109,str,Font_11x18,ST7735_WHITE,ST7735_BLACK);
   		  		}
  	}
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
  MX_SPI2_Init();
  MX_SPI1_Init();
  /* USER CODE BEGIN 2 */
  CANSPI_Initialize();
  clear_buff();
  ST7735_Init();
  ST7735_FillScreen(ST7735_BLACK);
  ST7735_WriteString(17,5,"IOT GATEWAY",Font_11x18,ST7735_WHITE,ST7735_BLACK);
  ST7735_WriteString(20,33,"NODE-1:",Font_11x18,ST7735_WHITE,ST7735_BLACK);
  ST7735_WriteString(20,48,"NODE-2:",Font_11x18,ST7735_WHITE,ST7735_BLACK);
  ST7735_WriteString(20,64,"NODE-3:",Font_11x18,ST7735_WHITE,ST7735_BLACK);
  ST7735_WriteString(20,79,"NODE-4:",Font_11x18,ST7735_WHITE,ST7735_BLACK);
  ST7735_WriteString(20,94,"NODE-5:",Font_11x18,ST7735_WHITE,ST7735_BLACK);
  ST7735_WriteString(20,109,"NODE-6:",Font_11x18,ST7735_WHITE,ST7735_BLACK);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	  	  	Request_Node(NODE1_ID);
	  		if(CANSPI_Receive(&rxMessage)==0)
	  		{
	  		  ST7735_WriteString(95,33,"OFF",Font_11x18,ST7735_WHITE,ST7735_BLACK);
	  		}
	  		else
	  		{
				Collect_Data(&rxMessage);
		  		HAL_Delay(500);
	  			clear_buff();
	  		}
	  		Request_Node(NODE2_ID);
	  		if(CANSPI_Receive(&rxMessage)==0)
	   		{
	  		   ST7735_WriteString(95,48,"OFF",Font_11x18,ST7735_WHITE,ST7735_BLACK);
	   		}
	  		else
	   		{
			Collect_Data(&rxMessage);
	  		HAL_Delay(500);
	  		clear_buff();
	  		}
	  		Request_Node(NODE3_ID);
	  		if(CANSPI_Receive(&rxMessage)==0)
	  		{
	  		ST7735_WriteString(95,64,"OFF",Font_11x18,ST7735_WHITE,ST7735_BLACK);
	  		}
	   		else
	   		{
			Collect_Data(&rxMessage);
	  		HAL_Delay(500);
	  		clear_buff();
	   		}
	  		Request_Node(NODE4_ID);
	  		if(CANSPI_Receive(&rxMessage)==0)
	  		{
	  		ST7735_WriteString(95,79,"OFF",Font_11x18,ST7735_WHITE,ST7735_BLACK);
	  		}
	  		else
	  		{
			Collect_Data(&rxMessage);
	  		HAL_Delay(500);
	  		clear_buff();
	  		}
	  		Request_Node(NODE5_ID);
	  		if(CANSPI_Receive(&rxMessage)==0)
	  		{
	  		 ST7735_WriteString(95,94,"OFF",Font_11x18,ST7735_WHITE,ST7735_BLACK);
	  		}
	  		else
	  		{
			Collect_Data(&rxMessage);
	  		HAL_Delay(500);
	  		clear_buff();
	   		}
	  		Request_Node(NODE6_ID);
	   		if(CANSPI_Receive(&rxMessage)==0)
	  		{
	   		ST7735_WriteString(95,109,"OFF",Font_11x18,ST7735_WHITE,ST7735_BLACK);
	  		}
	  		else
	  		{
			Collect_Data(&rxMessage);
	  		HAL_Delay(500);
	  		clear_buff();
			}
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief SPI2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI2_Init(void)
{

  /* USER CODE BEGIN SPI2_Init 0 */

  /* USER CODE END SPI2_Init 0 */

  /* USER CODE BEGIN SPI2_Init 1 */

  /* USER CODE END SPI2_Init 1 */
  /* SPI2 parameter configuration*/
  hspi2.Instance = SPI2;
  hspi2.Init.Mode = SPI_MODE_MASTER;
  hspi2.Init.Direction = SPI_DIRECTION_2LINES;
  hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi2.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi2.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi2.Init.NSS = SPI_NSS_SOFT;
  hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;
  hspi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi2.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi2.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI2_Init 2 */

  /* USER CODE END SPI2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_4, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(CAN_CS_GPIO_Port, CAN_CS_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, LCD_D0_Pin|LCD_D1_Pin|LCD_D2_Pin|LCD_D3_Pin
                          |RS_Pin|RW_Pin|EN_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : PA0 PA1 PA4 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_4;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : CAN_CS_Pin */
  GPIO_InitStruct.Pin = CAN_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(CAN_CS_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LCD_D0_Pin LCD_D1_Pin LCD_D2_Pin LCD_D3_Pin
                           RS_Pin RW_Pin EN_Pin */
  GPIO_InitStruct.Pin = LCD_D0_Pin|LCD_D1_Pin|LCD_D2_Pin|LCD_D3_Pin
                          |RS_Pin|RW_Pin|EN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : PC6 PC7 */
  GPIO_InitStruct.Pin = GPIO_PIN_6|GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF8_USART6;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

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
