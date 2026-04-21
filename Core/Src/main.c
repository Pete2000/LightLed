/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : 主程序体
  ******************************************************************************
  * @attention
  *
  * 版权所有 (c) 2026 STMicroelectronics。
  * 保留所有权利。
  *
  * 本软件根据随本软件组件根目录下的 LICENSE 文件中的条款进行许可。
  * 如果本软件没有附带 LICENSE 文件，则按“原样”提供。
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* 包含文件 ------------------------------------------------------------------*/
#include "main.h"

/* 私有包含文件 --------------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* 私有类型定义 --------------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* 私有宏定义 ----------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* 私有宏 --------------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* 私有变量 ------------------------------------------------------------------*/
/* LED1 的当前状态。
   在这个板子上，GPIO_PIN_RESET 表示 LED 亮，GPIO_PIN_SET 表示 LED 灭。 */
static GPIO_PinState led1State = GPIO_PIN_SET;

/* 保存之前的 KEY1 状态，以便我们可以检测到新的按键按下动作。 */
static GPIO_PinState lastKey1State = GPIO_PIN_SET;
/* USER CODE END PV */

/* 私有函数原型 --------------------------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */
/* 根据 KEY1 和 KEY2 的状态更新 LED 输出。 */
static void UpdateLedsFromKeys(void);

/* USER CODE END PFP */

/* 私有用户代码 --------------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  应用程序入口点。
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU 配置-----------------------------------------------------------------*/

  /* 重置所有外设，初始化 Flash 接口和 Systick。 */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* 配置系统时钟 */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* 初始化所有已配置的外设 */
  MX_GPIO_Init();
  /* USER CODE BEGIN 2 */
  /* 启动时两个 LED 均处于关闭状态。 */
  HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, led1State);
  HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET);
  /* USER CODE END 2 */

  /* 无限循环 */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    /* 持续扫描按键并刷新 LED。 */
    UpdateLedsFromKeys();
  }
  /* USER CODE END 3 */
}

/**
  * @brief 系统时钟配置
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** 根据 RCC_OscInitTypeDef 结构体中指定的参数初始化 RCC 振荡器。
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** 初始化 CPU、AHB 和 APB 总线时钟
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
  * @brief GPIO 初始化函数
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* 启用 GPIO 端口时钟 */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* 配置 GPIO 引脚输出电平 */
  HAL_GPIO_WritePin(GPIOA, LED1_Pin|LED2_Pin, GPIO_PIN_RESET);

  /* 配置 GPIO 引脚 : LED1_Pin LED2_Pin */
  /* PA0 和 PA1 是推挽输出，用于驱动 LED。 */
  GPIO_InitStruct.Pin = LED1_Pin|LED2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* 配置 GPIO 引脚 : KEY1_Pin KEY2_Pin */
  /* PB1 和 PB11 使用上拉输入。
     释放 = GPIO_PIN_SET，按下 = GPIO_PIN_RESET。 */
  GPIO_InitStruct.Pin = KEY1_Pin|KEY2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
static void UpdateLedsFromKeys(void)
{
  GPIO_PinState currentKey1State;
  static GPIO_PinState lastFlickerState = GPIO_PIN_SET;
  static uint32_t lastKey1DebounceTime = 0;
  const uint32_t debounceDelay = 20;

  /* 读取 PB1 上的 KEY1 状态。 */
  currentKey1State = HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin);

  /* 如果开关状态发生变化（由于噪声或按下按键）： */
  if (currentKey1State != lastFlickerState)
  {
    /* 重置消抖计时器 */
    lastKey1DebounceTime = HAL_GetTick();
  }

  /* 等待状态稳定（消抖） */
  if ((HAL_GetTick() - lastKey1DebounceTime) > debounceDelay)
  {
    /* 如果状态已稳定在一个新状态 */
    if (currentKey1State != lastKey1State)
    {
       /* 如果是按下动作（下降沿） */
       if (currentKey1State == GPIO_PIN_RESET)
       {
         led1State = (led1State == GPIO_PIN_SET) ? GPIO_PIN_RESET : GPIO_PIN_SET;
         /* 将存储的 LED1 状态输出到 PA0。 */
         HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, led1State);
       }
       
       /* 保存稳定的 KEY1 状态 */
       lastKey1State = currentKey1State;
    }
  }

  /* 为下一次扫描保存闪烁状态 */
  lastFlickerState = currentKey1State;

  /* PB11 上的 KEY2 使用简单的按住点亮行为。 */
  if (HAL_GPIO_ReadPin(KEY2_GPIO_Port, KEY2_Pin) == GPIO_PIN_RESET)
  {
    HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET);
  }
  else
  {
    HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET);
  }
}
/* USER CODE END 4 */

/**
  * @brief  发生错误时执行此函数。
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* 用户可以添加自己的实现来报告 HAL 错误返回状态 */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  报告发生 assert_param 错误的源文件名和源文件行号。
  * @param  file: 指向源文件名的指针
  * @param  line: 发生 assert_param 错误的行号
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* 用户可以添加自己的实现来报告文件名和行号，
     例如: printf("参数值错误: 文件 %s 位于第 %d 行\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
