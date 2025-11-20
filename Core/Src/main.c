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
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "uart_control.h"
#include <string.h>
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

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
uint8_t UART_Recv_IT[5];
uint16_t tim3_arr = 49;//最开始的arr值  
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
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);

  HAL_TIM_Base_Init(&htim3);
  HAL_TIM_Base_Start_IT(&htim3);  // 启动TIM3定时器中断

  HAL_UART_Receive_IT(&huart1, UART_Recv_IT, 5);
  debug_print("start OK ");
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
    // debug_print("%d\r\n", &tim3_toggle_flag);

    TIM3_HandlePendingToggle();
    if(cmd_ready != 0) {
      if (cmd_ready == 20) {
        tim3_arr = 249; // 对应 20Hz
        __HAL_TIM_SET_AUTORELOAD(&htim3, tim3_arr);
        debug_print("set 20hz OK ");
      } 
      else if (cmd_ready == 10) {
        tim3_arr = 499;  // 对应 10Hz
        __HAL_TIM_SET_AUTORELOAD(&htim3, tim3_arr);
        debug_print("set 10hz OK ");
      }
      else if (cmd_ready == 50) {
        tim3_arr = 99;  // 对应 50Hz
        __HAL_TIM_SET_AUTORELOAD(&htim3, tim3_arr);
        debug_print("set 50hz OK ");
      }else if (cmd_ready == 200) {
        tim3_arr = 24;  // 对应 200Hz
        __HAL_TIM_SET_AUTORELOAD(&htim3, tim3_arr);
        debug_print("set 200hz OK ");
      } else if (cmd_ready == 100) {
        tim3_arr = 49;  // 对应 100Hz
        __HAL_TIM_SET_AUTORELOAD(&htim3, tim3_arr);
        debug_print("set 100hz OK ");
      }
      cmd_ready = 0;
    }
    // tim3_arr = 49;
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
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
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
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
  if (htim->Instance == TIM3) {
    tim3_toggle_flag = 1;  /* TIM3_HandlePendingToggle处理 */
  }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if(huart ==&huart1) {
    /* 在此处添加接收完成后的处理代码 *///若两个字符串完全相同，返回 0；+

    	if(strcmp("00f10", (char *)UART_Recv_IT)==0)
		  {
			 cmd_ready = 10;
       debug_print("cmd 10 OK ");
		  }
		  if(!strcmp("00f20", (char *)UART_Recv_IT))
		  {
			  cmd_ready = 20;
        debug_print("cmd 20 OK ");
		  }
		  if(!strcmp("00f50", (char *)UART_Recv_IT))
		  {
			  cmd_ready = 50;
        debug_print("cmd 50 OK ");
		  }
		  if(!strcmp("0f100", (char *)UART_Recv_IT))
		  {
			  cmd_ready = 100;
        debug_print("cmd 100 OK ");
		  }
		  if(!strcmp("0f200", (char *)UART_Recv_IT))
		  {
			  cmd_ready = 200;
        debug_print("cmd 200 OK ");
		  }
		  HAL_UART_Receive_IT(&huart1, UART_Recv_IT, 5);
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
#ifdef USE_FULL_ASSERT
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
