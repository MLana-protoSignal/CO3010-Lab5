/*
 * fsm_parser.h
 *
 *  Created on: Nov 5, 2026
 *      Author: tnlua
 */

#ifndef INC_FSM_PARSER_H_
#define INC_FSM_PARSER_H_

#include <stdint.h>
#include "main.h"

#define CMD_NONE 0
#define CMD_RST  1
#define CMD_OK   2

extern uint8_t command_flag;
extern uint8_t command_data;

void command_parser_fsm(void);

#endif /* INC_FSM_PARSER_H_ */
