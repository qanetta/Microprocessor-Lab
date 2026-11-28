/*
 * command_parser.c
 *
 *  FSM 1: command parser.
 */

#include "command_parser.h"
#include "uart_buffer.h"
#include <string.h>

typedef enum{
	PARSER_IDLE = 0,		// cho ky tu mo goi '!'
	PARSER_RECEIVING		// dang gom ky tu cho den '#'
} ParserState;

uint8_t command_flag = 0;
Command command_data = CMD_NONE;

static ParserState state = PARSER_IDLE;
static char cmd[CMD_MAX_LEN + 1];			// +1 cho '\0'
static uint8_t len = 0;

// Gap '#': so sanh chuoi da gom voi cac lenh hop le
static void finish_command(void){
	cmd[len] = '\0';
	if (strcmp(cmd, "RST") == 0){
		command_data = CMD_RST;
		command_flag = 1;
	} else if (strcmp(cmd, "OK") == 0){
		command_data = CMD_OK;
		command_flag = 1;
	}
	// lenh khac (vd !ABC#): bo qua
}

// Xu ly 1 ky tu theo trang thai hien tai
static void parse_char(char c){
	switch (state){
	case PARSER_IDLE:
		if (c == '!'){
			len = 0;
			state = PARSER_RECEIVING;
		}
		break;									// ky tu khac: rac, '\r', '\n'... bo qua

	case PARSER_RECEIVING:
		if (c == '!'){
			len = 0;							// '!' moi giua chung: goi truoc hong, bat dau lai
		} else if (c == '#'){
			finish_command();
			state = PARSER_IDLE;
		} else if (len < CMD_MAX_LEN){
			cmd[len++] = c;
		} else {
			state = PARSER_IDLE;				// qua dai ma chua gap '#': bo goi
		}
		break;

	default:
		state = PARSER_IDLE;
		break;
	}
}

void command_parser_fsm(void){
	// Dung lai ngay khi ra 1 lenh: lenh chua duoc uart_comm xu ly thi khong doc tiep,
	// cac byte sau van nam an toan trong buffer (vd "!RST#!OK#" toi cung luc khong bi mat RST)
	while (!command_flag && uart_buffer_available()){
		parse_char((char)uart_buffer_read());
	}
}
