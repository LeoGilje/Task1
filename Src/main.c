#include "main.h"
#include "gpio.h"
#include "adc.h"
#include "usart.h"
#include "system_clock.h"
#include <string.h>  // for strlen()

ADC_HandleTypeDef hadc1;
UART_HandleTypeDef huart3;

char uartBuf[100];

void SystemClock_Config(void);
void MX_GPIO_Init(void);
void MX_ADC1_Init(void);
void MX_USART3_UART_Init(void);

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_USART3_UART_Init();

  HAL_ADC_Start(&hadc1);

  while (1)
  {
    HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
    uint32_t adcVal = HAL_ADC_GetValue(&hadc1);

    float voltage = (adcVal / 4095.0) * 3.3;
    float temperature = (voltage - 0.5) * 100;

    snprintf(uartBuf, sizeof(uartBuf),
             "sensorVal: %lu, sensorVolt: %.2fV, temperature: %.1f grader\r\n",
             adcVal, voltage, temperature);

    HAL_UART_Transmit(&huart3, (uint8_t*)uartBuf, strlen(uartBuf), HAL_MAX_DELAY);

    HAL_Delay(1000); // 1Hz
  }
}
