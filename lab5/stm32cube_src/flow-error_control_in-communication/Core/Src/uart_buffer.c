/*
 * uart_buffer.c
 *
 *  Ring buffer 1 nguoi ghi (ISR) - 1 nguoi doc (vong while).
 */

#include "uart_buffer.h"
#include "main.h"

extern UART_HandleTypeDef huart2;

static uint8_t rx_byte;							// HAL ghi byte vua nhan vao day
static uint8_t buffer[UART_BUFFER_SIZE];
static volatile uint8_t head = 0;				// vi tri ghi tiep theo, CHI ISR ghi
static volatile uint8_t tail = 0;				// vi tri doc tiep theo, CHI vong while ghi
static volatile uint32_t dropped = 0;

void uart_buffer_init(void){
	head = 0;
	tail = 0;
	HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
}

uint8_t uart_buffer_available(void){
	return head != tail;
}

uint8_t uart_buffer_read(void){
	uint8_t c = buffer[tail];
	tail = (tail + 1) % UART_BUFFER_SIZE;		// doc du lieu XONG roi moi nha o nho cho ISR
	return c;
}

uint32_t uart_buffer_dropped(void){
	return dropped;
}

// ISR: chi cat byte va hen nhan tiep, khong xu ly, khong gui
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){
	if (huart->Instance == USART2){
		uint8_t next = (head + 1) % UART_BUFFER_SIZE;
		if (next != tail){						// con cho: ghi du lieu TRUOC, tang head SAU
			buffer[head] = rx_byte;
			head = next;
		} else {
			dropped++;							// day: bo byte moi (vd go don qua nhanh)
		}
		HAL_UART_Receive_IT(&huart2, &rx_byte, 1);	// BAT BUOC hen lai
	}
}

// Loi UART (overrun, framing...): HAL da huy nhan ngat -> hen lai, neu khong UART "diec" vinh vien
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart){
	if (huart->Instance == USART2){
		dropped++;
		HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
	}
}
