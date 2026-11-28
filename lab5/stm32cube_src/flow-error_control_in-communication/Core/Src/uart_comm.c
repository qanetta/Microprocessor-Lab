/*
 * uart_comm.c
 *
 *  FSM 2: uart communication.
 */

#include "uart_comm.h"
#include "command_parser.h"
#include "software_timer.h"
#include "main.h"
#include <stdio.h>

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;

typedef enum{
	COMM_WAIT_RST = 0,		// cho yeu cau
	COMM_WAIT_OK			// da gui goi, cho xac nhan
} CommState;

static CommState state = COMM_WAIT_RST;
static char packet[20];					// goi dang cho xac nhan, giu nguyen khi gui lai
static int packet_len = 0;
static uint16_t retry = 0;

static void send_packet(void){
	HAL_UART_Transmit(&huart2, (uint8_t *)packet, packet_len, 100);
}

// Doc ADC 1 lan va dong goi. Goi nay duoc giu lai de gui lai khi timeout
static void build_packet(void){
	uint32_t adc_value = HAL_ADC_GetValue(&hadc1);		// continuous mode: chi doc thanh ghi DR
	packet_len = snprintf(packet, sizeof(packet), "!ADC=%lu#\r\n", (unsigned long)adc_value);
}

// Yeu cau moi: doc ADC moi, gui, bat dau cho !OK#
static void start_transaction(void){
	build_packet();
	send_packet();
	retry = 0;
	setTimer(TIMER_COMM, COMM_TIMEOUT_MS);
	state = COMM_WAIT_OK;
}

void uart_communication_fsm(void){
	// Lay lenh (neu co) va xoa co: uart_comm la ben dung lenh
	Command cmd = CMD_NONE;
	if (command_flag){
		cmd = command_data;
		command_flag = 0;
	}

	switch (state){
	case COMM_WAIT_RST:
		if (cmd == CMD_RST) start_transaction();
		break;									// !OK# luc nay: khong co goi nao dang cho -> bo qua

	case COMM_WAIT_OK:
		if (cmd == CMD_OK){
			setTimer(TIMER_COMM, 0);			// tat timer
			state = COMM_WAIT_RST;
		} else if (cmd == CMD_RST){
			start_transaction();				// nguoi dung hoi lai: bo giao dich cu, doc gia tri moi
		} else if (isTimerExpired(TIMER_COMM)){
#if COMM_MAX_RETRY > 0
			if (retry >= COMM_MAX_RETRY){
				state = COMM_WAIT_RST;			// qua so lan gui lai: bo cuoc
				break;
			}
#endif
			retry++;
			send_packet();						// gui LAI dung goi cu
			setTimer(TIMER_COMM, COMM_TIMEOUT_MS);
		}
		break;

	default:
		state = COMM_WAIT_RST;
		break;
	}
}
