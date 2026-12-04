#include "main.h"
#include "uart_communication.h"
#include "command_parser.h"
#include <stdio.h>

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;

typedef enum {
	COMM_IDLE = 0,
	COMM_WAIT_OK
} CommState_t;

static CommState_t comm_state = COMM_IDLE;
static uint32_t last_adc_value = 0;
static uint32_t resend_timer = 0;
static char tx_buf[32];

static void send_adc_packet(uint32_t adc_val) {
	int len = snprintf(tx_buf, sizeof(tx_buf), "!ADC=%lu#\r\n", (unsigned long)adc_val);
	if (len > 0) {
		HAL_UART_Transmit(&huart2, (uint8_t *)tx_buf, (uint16_t)len, 100);
	}
}

void uart_communiation_fsm(void) {
	switch (comm_state) {
	case COMM_IDLE:
		HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);
		if (command_flag == 1 && command_data == CMD_RST) {
			command_flag = 0;
			command_data = CMD_NONE;

			last_adc_value = HAL_ADC_GetValue(&hadc1);
			send_adc_packet(last_adc_value);
			resend_timer = HAL_GetTick();
			HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);
			comm_state = COMM_WAIT_OK;
		}
		break;

	case COMM_WAIT_OK:
		if (command_flag == 1 && command_data == CMD_OK) {
			command_flag = 0;
			command_data = CMD_NONE;
			HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);
			comm_state = COMM_IDLE;
		} else if (command_flag == 1 && command_data == CMD_RST) {
			command_flag = 0;
			command_data = CMD_NONE;

			last_adc_value = HAL_ADC_GetValue(&hadc1);
			send_adc_packet(last_adc_value);
			resend_timer = HAL_GetTick();
			HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);
		} else if ((HAL_GetTick() - resend_timer) >= 3000U) {
			send_adc_packet(last_adc_value);
			resend_timer = HAL_GetTick();
		}
		break;

	default:
		comm_state = COMM_IDLE;
		break;
	}
}
