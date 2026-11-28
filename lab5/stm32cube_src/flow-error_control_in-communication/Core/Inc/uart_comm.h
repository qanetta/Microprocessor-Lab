/*
 * uart_comm.h
 *
 *  FSM 2: giao thuc stop-and-wait.
 *    COMM_WAIT_RST : cho !RST#  -> doc ADC, gui "!ADC=xxxx#\r\n", hen 3 s -> COMM_WAIT_OK
 *    COMM_WAIT_OK  : cho !OK#   -> ket thuc, ve COMM_WAIT_RST
 *                    het 3 s    -> gui LAI dung goi cu (khong doc ADC moi)
 *                    !RST# moi  -> doc ADC moi, gui goi moi, hen lai 3 s
 */

#ifndef INC_UART_COMM_H_
#define INC_UART_COMM_H_

#define COMM_TIMEOUT_MS		3000	// thoi gian cho !OK# truoc khi gui lai
#define COMM_MAX_RETRY		0		// so lan gui lai toi da, 0 = khong gioi han (theo de)

void uart_communication_fsm(void);	// goi moi vong while

#endif /* INC_UART_COMM_H_ */
