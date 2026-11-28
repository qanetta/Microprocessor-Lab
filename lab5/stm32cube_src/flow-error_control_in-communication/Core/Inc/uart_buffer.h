/*
 * uart_buffer.h
 *
 *  Nhan UART bang ngat vao ring buffer.
 *  - ISR (HAL_UART_RxCpltCallback) chi cat byte vao buffer roi hen nhan byte tiep: vai us
 *  - Vong while doc dan bang uart_buffer_available() / uart_buffer_read()
 *  Moi chi so chi co 1 ben ghi (head: ISR, tail: while) -> khong can tat ngat.
 */

#ifndef INC_UART_BUFFER_H_
#define INC_UART_BUFFER_H_
#include <stdint.h>

#define UART_BUFFER_SIZE	32		// chua duoc SIZE - 1 byte (1 o trong de phan biet day/rong)

void uart_buffer_init(void);			// hen nhan byte dau tien, goi 1 lan sau MX_USART2_UART_Init
uint8_t uart_buffer_available(void);	// 1 = con byte chua doc
uint8_t uart_buffer_read(void);			// lay 1 byte (chi goi khi available)
uint32_t uart_buffer_dropped(void);		// so byte bi bo vi buffer day hoac loi UART (de debug)

#endif /* INC_UART_BUFFER_H_ */
