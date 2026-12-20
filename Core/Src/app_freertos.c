/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * File Name          : app_freertos.c
 * Description        : FreeRTOS applicative file
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 STMicroelectronics.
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
#include "app_freertos.h"
#include "i2c.h"
#include "spi.h"
#include "stm32u5xx_hal_i2c.h"
#include "stm32u5xx_hal_spi.h"
#include <stdint.h>
#include <stdio.h>

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define DATA_LENGTH 11
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
    .name = "defaultTask",
    .priority = (osPriority_t)osPriorityNormal,
    .stack_size = 128 * 4};
/* Definitions for spiSend */
osThreadId_t spiSendHandle;
const osThreadAttr_t spiSend_attributes = {.name = "spiSend",
                                           .priority =
                                               (osPriority_t)osPriorityLow,
                                           .stack_size = 128 * 4};
/* Definitions for spiReceive */
osThreadId_t spiReceiveHandle;
const osThreadAttr_t spiReceive_attributes = {.name = "spiReceive",
                                              .priority =
                                                  (osPriority_t)osPriorityLow,
                                              .stack_size = 128 * 4};
/* Definitions for i2cSend */
osThreadId_t i2cSendHandle;
const osThreadAttr_t i2cSend_attributes = {.name = "i2cSend",
                                           .priority =
                                               (osPriority_t)osPriorityLow,
                                           .stack_size = 128 * 4};
/* Definitions for i2cReceive */
osThreadId_t i2cReceiveHandle;
const osThreadAttr_t i2cReceive_attributes = {.name = "i2cReceive",
                                              .priority =
                                                  (osPriority_t)osPriorityLow,
                                              .stack_size = 128 * 4};
/* Definitions for i2cReceiveMutex */
osMutexId_t i2cReceiveMutexHandle;
const osMutexAttr_t i2cReceiveMutex_attributes = {.name = "i2cReceiveMutex"};
/* Definitions for spiReceiveMutex */
osMutexId_t spiReceiveMutexHandle;
const osMutexAttr_t spiReceiveMutex_attributes = {.name = "spiReceiveMutex"};
/* Definitions for spiReceiveQueue */
osMessageQueueId_t spiReceiveQueueHandle;
const osMessageQueueAttr_t spiReceiveQueue_attributes = {.name =
                                                             "spiReceiveQueue"};
/* Definitions for i2cReceiveQueue */
osMessageQueueId_t i2cReceiveQueueHandle;
const osMessageQueueAttr_t i2cReceiveQueue_attributes = {.name =
                                                             "i2cReceiveQueue"};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

/**
 * @brief  FreeRTOS initialization
 * @param  None
 * @retval None
 */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */
  /* creation of i2cReceiveMutex */
  i2cReceiveMutexHandle = osMutexNew(&i2cReceiveMutex_attributes);

  /* creation of spiReceiveMutex */
  spiReceiveMutexHandle = osMutexNew(&spiReceiveMutex_attributes);

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */
  /* creation of spiReceiveQueue */
  spiReceiveQueueHandle =
      osMessageQueueNew(11, sizeof(uint8_t), &spiReceiveQueue_attributes);
  /* creation of i2cReceiveQueue */
  i2cReceiveQueueHandle =
      osMessageQueueNew(11, sizeof(uint8_t), &i2cReceiveQueue_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */
  /* creation of defaultTask */
  defaultTaskHandle =
      osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of spiSend */
  spiSendHandle = osThreadNew(spiSendEntry, NULL, &spiSend_attributes);

  /* creation of spiReceive */
  spiReceiveHandle = osThreadNew(spiReceiveEntry, NULL, &spiReceive_attributes);

  /* creation of i2cSend */
  i2cSendHandle = osThreadNew(i2cSendEntry, NULL, &i2cSend_attributes);

  /* creation of i2cReceive */
  i2cReceiveHandle = osThreadNew(i2cReceiveEntry, NULL, &i2cReceive_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */
}
/* USER CODE BEGIN Header_StartDefaultTask */
/**
 * @brief Function implementing the defaultTask thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument) {
  /* USER CODE BEGIN defaultTask */
  uint8_t spiQueueData[DATA_LENGTH] = {0};
  uint8_t i2cQueueData[DATA_LENGTH] = {0};
  uint8_t spiDataIndex = 0;
  uint8_t i2cDataIndex = 0;
  /* Infinite loop */
  for (;;) {
    if(uxQueueMessagesWaiting(spiReceiveQueueHandle)){
      xQueueReceive(spiReceiveQueueHandle, &spiQueueData[spiDataIndex], 0);
      spiDataIndex = (spiDataIndex + 1) % DATA_LENGTH;
      if(spiDataIndex == 0){
        printf("Received from SPI: %s\n",spiQueueData);
      }
    }
    if(uxQueueMessagesWaiting(i2cReceiveQueueHandle)){
      xQueueReceive(i2cReceiveQueueHandle, &i2cQueueData[i2cDataIndex], 0);
      i2cDataIndex = (i2cDataIndex + 1) % DATA_LENGTH;
      if(i2cDataIndex == 0){
        printf("Received from I2C: %s\n",i2cQueueData);
      }
    }
    osDelay(1);
  }
  /* USER CODE END defaultTask */
}

/* USER CODE BEGIN Header_spiSendEntry */
/**
 * @brief Function implementing the spiSend thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_spiSendEntry */
void spiSendEntry(void *argument) {
  /* USER CODE BEGIN spiSend */
  uint8_t byteIndex = 0;
  const uint8_t dataToSend[DATA_LENGTH] = "Hello SPI!";
  /* Infinite loop */
  for (;;) {
    HAL_SPI_Transmit_IT(&hspi1, &dataToSend[byteIndex], 1);
    byteIndex = (byteIndex + 1) % DATA_LENGTH;
  }
  /* USER CODE END spiSend */
}

/* USER CODE BEGIN Header_spiReceiveEntry */
/**
 * @brief Function implementing the spiReceive thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_spiReceiveEntry */
void spiReceiveEntry(void *argument) {
  /* USER CODE BEGIN spiReceive */
  uint8_t receiveByte = 0;
  /* Infinite loop */
  for (;;) {
    HAL_SPI_Receive_IT(&hspi3, &receiveByte, 1);
    xQueueSend(spiReceiveQueueHandle, &receiveByte, 0);
    receiveByte = 0;
  }
  /* USER CODE END spiReceive */
}

/* USER CODE BEGIN Header_i2cSendEntry */
/**
 * @brief Function implementing the i2cSend thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_i2cSendEntry */
void i2cSendEntry(void *argument) {
  /* USER CODE BEGIN i2cSend */
  const uint8_t dataToSend[DATA_LENGTH] = "Hello I2C!";
  uint8_t byteIndex = 0;
  /* Infinite loop */
  for (;;) {
    HAL_I2C_Master_Transmit_IT(&hi2c1, 0x20, &dataToSend[byteIndex], 1);
    byteIndex = (byteIndex + 1) % DATA_LENGTH;
  }
  /* USER CODE END i2cSend */
}

/* USER CODE BEGIN Header_i2cReceiveEntry */
/**
 * @brief Function implementing the i2cReceive thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_i2cReceiveEntry */
void i2cReceiveEntry(void *argument) {
  /* USER CODE BEGIN i2cReceive */
  uint8_t receiveByte = 0;
  /* Infinite loop */
  for (;;) {
    HAL_I2C_Slave_Receive_IT(&hi2c2, &receiveByte, 1);
    xQueueSend(i2cReceiveQueueHandle,&receiveByte,0);
    receiveByte = 0;
  }
  /* USER CODE END i2cReceive */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */
