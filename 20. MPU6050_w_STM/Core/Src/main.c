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

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

#define MPU_ADDR 0x68		// if AD0 is not high then default address is 0x60. See Description -> WHO_AM_I

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

/* USER CODE BEGIN PV */
float Ax;
float Ay;
float Az;

float Gx;
float Gy;
float Gz;

float TempC;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
/* USER CODE BEGIN PFP */

void MPU_Init(void);
void Read_Accel(void);
void Read_Gyro(void);
void Read_Temps(void);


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

  MPU_Init();

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

	  // read the accelerometer and gyro value.
	  //Read_Accel();
	  //Read_Temps();

	  Read_Gyro();

	  if(Ax >= 100) {
		  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, 1);
		  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14 | GPIO_PIN_13 | GPIO_PIN_12, 0);
	  }

	  if(Ax <= -100){
		  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_13, 1);
		  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15 | GPIO_PIN_14 | GPIO_PIN_12, 0);
	  }

	  if(Ay >= 100){
		  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, 1);
		  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15 | GPIO_PIN_13 | GPIO_PIN_12, 0);
	  }
	  if(Ax <= -100){
		  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12, 1);
		  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15 | GPIO_PIN_14 | GPIO_PIN_13, 0);
	  }

	  HAL_Delay(3000);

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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 7;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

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
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15, GPIO_PIN_RESET);

  /*Configure GPIO pins : PD12 PD13 PD14 PD15 */
  GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

// check if MPU is responding or not then initialize the senor
void MPU_Init(void){

	uint8_t response;
	uint8_t Data;

	//1. READ WHO AM I REGISTER ( 0X75 )
	HAL_I2C_Mem_Read(&hi2c1, MPU_ADDR, 0x75, 1, &response, 1, 1000);	// mem read is good option command compare to writing i2c write 2 times
	if (response == 0x68){	// 0x68 will be returned by the sensor if everything is okay

		//2. WAKE UP SENSOR BY SENDING all 0, POWER MANAGEMENT_1 REGISTER (0X6B). select internal clock.
		Data = 0x00;
		HAL_I2C_Mem_Write(&hi2c1, MPU_ADDR, 0x6B, 1, &Data, 1, 1000);

		//3. Set Default value to CONFIGURATION register (0x1A). that will set Gyroscope output rate to 8 KHz.
		Data = 0x00;
		HAL_I2C_Mem_Write(&hi2c1, MPU_ADDR, 0x1A, 1, &Data, 1, 1000);

		//4. Set Sampling Rate of 1 KHZ by writing  SMPLRT_DIV register. (0x19)
		// according formula : sample rate = gyroscope output rate / (1 + SMPLRT_DIV). where Gyroscope Output Rate = 8KHz. when Digital Low Pass Filter (DLPF) is disabled .
		// to acheive 1 KHz, set value of 7
		Data = 0x07;
		HAL_I2C_Mem_Write(&hi2c1, MPU_ADDR, 0X19, 1, &Data, 1, 1000);

		//5. Configure the ACCELEROMETER AND GYROSCOPE resgiter -> (0x1B) and (0x1C).
		Data = 0x00;	// set FULL scale range of ± 2g and ± 250 ̐/s

		// XA_ST=0,YA_ST=0,ZA_ST=0, FS_SEL=0 -> ± 2g (for accelerometer) -> DEFAULT
		HAL_I2C_Mem_Write(&hi2c1, MPU_ADDR, 0x1B, 1, &Data, 1, 1000);

		// XG_ST=0,YG_ST=0,ZG_ST=0, FS_SEL=0 -> ± 250 ̐/s (for gyroscope) -> DEFAULT
		HAL_I2C_Mem_Write(&hi2c1, MPU_ADDR, 0x1C, 1, &Data, 1, 1000);

	}
}

void Read_Accel(void) {

	uint8_t Read_Data[6];

	// READ ALL 6 BYTES of THE DATA STARTING FROM ACCEL_XOUT_H (0X3B) UPTO (0x40).
	HAL_I2C_Mem_Read(&hi2c1, MPU_ADDR, 0x3B, 1, Read_Data, 6, 1000);

	// typecast uint8_t array data into signed 16_bit data.
	int16_t ACCEL_X_OUT = (int16_t)(Read_Data[0] << 8 | Read_Data[1]);
	int16_t ACCEL_Y_OUT = (int16_t)(Read_Data[2] << 8 | Read_Data[3]);
	int16_t ACCEL_Z_OUT = (int16_t)(Read_Data[4] << 8 | Read_Data[5]);

	/* this above value are raw data , convert it to proper value g value by using this formula
	 * *** See -> register 59 to 64 accel measurement then see below table of LSB/g
	 * here set calculation according to your full range value.
	 * For ± 2g, value is 16384 LSB/g
	 */

	Ax = (float)ACCEL_X_OUT / 16384.0;
	Ay = (float)ACCEL_Y_OUT / 16384.0;
	Az = (float)ACCEL_Z_OUT / 16384.0;

}

void Read_Gyro(void) {

	uint8_t Read_Data[6];

	// READ ALL 6 BYTES of THE DATA STARTING FROM GYRO_X_OUT (0X43) UPTO (0x48).
	HAL_I2C_Mem_Read(&hi2c1, MPU_ADDR, 0x43, 1, Read_Data, 6, 1000);

	// typecast uint8_t array data into signed 16_bit data.
	int16_t GYRO_X_OUT = (int16_t)(Read_Data[0] << 8 | Read_Data[1]);
	int16_t GYRO_Y_OUT = (int16_t)(Read_Data[2] << 8 | Read_Data[3]);
	int16_t GYRO_Z_OUT = (int16_t)(Read_Data[4] << 8 | Read_Data[5]);

	/* this above value are raw data , convert it to proper value DPS (degree per scale) value by using this formula
	 * *** See -> register 67 to 72 Gyro measurement then see below table of LSB dps.
	 * here set calculation according to your full range value.
	 * For ± 250 dps, value is 131 LSB dps
	 */

	Gx = (float)GYRO_X_OUT / 131.0;
	Gy = (float)GYRO_Y_OUT / 131.0;
	Gz = (float)GYRO_Z_OUT / 131.0;

}

void Read_Temps(void) {

	uint8_t Read_Data[2];

	// READ ALL 2 BYTES OF TEMP_OUT_H (0x41) AND TEMP_OUT_L (0x42). continous.
	HAL_I2C_Mem_Read(&hi2c1, MPU_ADDR, 0x41, 1, Read_Data, 2, 1000);

	// typecast uint8_t array data into signed 16_bit data.
	int8_t TEMP_OUT = (int16_t)(Read_Data[0] << 8 | Read_Data[1]);

	/**** Formula for Temperature Raw value to Temperature in Degree.
	 * See Register -> 65 and 66 section 4.18
	 * temp degree = (temp_out register value signed quantity)/340 + 36.53;
	 */
	TempC = (float)(TEMP_OUT) / 340 + 36.53;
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
