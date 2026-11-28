/*
 * command_parser.h
 *
 *  FSM 1: tach lenh dang !<lenh># tu cac byte trong uart_buffer.
 *    PARSER_IDLE      : bo qua moi ky tu cho den '!'
 *    PARSER_RECEIVING : gom ky tu vao cmd[]; '!' -> bat dau lai; '#' -> so sanh lenh;
 *                       qua CMD_MAX_LEN ky tu -> bo goi
 *  Dau ra: command_flag = 1 va command_data = lenh. Ben dung lenh (uart_comm) xoa co.
 */

#ifndef INC_COMMAND_PARSER_H_
#define INC_COMMAND_PARSER_H_
#include <stdint.h>

#define CMD_MAX_LEN		10		// do dai toi da phan giua '!' va '#'

typedef enum{
	CMD_NONE = 0,
	CMD_RST,		// !RST# : yeu cau gui gia tri ADC
	CMD_OK			// !OK#  : xac nhan da nhan goi
} Command;

extern uint8_t command_flag;		// 1 = co lenh moi chua xu ly
extern Command command_data;		// lenh vua nhan

void command_parser_fsm(void);		// xu ly cac byte dang co trong buffer, dung lai khi ra 1 lenh

#endif /* INC_COMMAND_PARSER_H_ */
