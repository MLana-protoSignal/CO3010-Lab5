/*
 * fsm_parser.c
 *
 *  Created on: Nov 5, 2026
 *      Author: tnlua
 */
#include "fsm_parser.h"
#include <string.h>

#define MAX_BUFFER_SIZE 30
#define CMD_MAX_LEN     8

extern uint8_t buffer[MAX_BUFFER_SIZE];
extern uint8_t index_buffer;

uint8_t command_flag = 0;
uint8_t command_data = CMD_NONE;

typedef enum {
    PARSE_WAIT_START,   /* cho ky tu '!' */
    PARSE_IN_CMD        /* dang doc noi dung lenh, cho '#' */
} ParserState;

static ParserState state = PARSE_WAIT_START;
static uint8_t read_idx = 0;                 /* vi tri da doc toi trong buffer */
static char cmd[CMD_MAX_LEN + 1];
static uint8_t cmd_len = 0;

static void parse_char(uint8_t c)
{
    switch (state) {
    case PARSE_WAIT_START:
        if (c == '!') {
            cmd_len = 0;
            state = PARSE_IN_CMD;
        }
        break;

    case PARSE_IN_CMD:
        if (c == '!') {                      /* gap '!' moi -> bat dau lai */
            cmd_len = 0;
        } else if (c == '#') {               /* ket thuc goi tin */
            cmd[cmd_len] = '\0';
            if (strcmp(cmd, "RST") == 0) {
                command_data = CMD_RST;
                command_flag = 1;
            } else if (strcmp(cmd, "OK") == 0) {
                command_data = CMD_OK;
                command_flag = 1;
            }
            /* lenh khong hop le thi bo qua */
            state = PARSE_WAIT_START;
        } else {
            if (cmd_len < CMD_MAX_LEN) {
                cmd[cmd_len++] = (char)c;
            } else {                         /* qua dai -> bo goi tin */
                state = PARSE_WAIT_START;
            }
        }
        break;
    }
}

void command_parser_fsm(void)
{
    /* Xu ly tat ca ky tu moi nhan, phong khi co nhieu ky tu den cung luc */
    while (read_idx != index_buffer) {
        parse_char(buffer[read_idx]);
        read_idx++;
        if (read_idx >= MAX_BUFFER_SIZE) read_idx = 0;
    }
}

