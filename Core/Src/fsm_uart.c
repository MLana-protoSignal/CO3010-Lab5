/*
 * fsm_uart.c
 *
 *  Created on: Nov 5, 2026
 *      Author: tnlua
 */

#include "fsm_uart.h"
#include "fsm_parser.h"
#include <stdio.h>
#include <string.h>

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;

typedef enum {
    UART_IDLE,      /* cho lenh !RST# */
    UART_WAIT_OK    /* da gui goi tin, cho !OK# (timeout 3s) */
} UartState;

static UartState state = UART_IDLE;
static char packet[24];
static uint16_t packet_len = 0;
static uint32_t last_send_tick = 0;

static void send_packet(void)
{
    HAL_UART_Transmit(&huart2, (uint8_t *)packet, packet_len, 1000);
    last_send_tick = HAL_GetTick();
}

void uart_communiation_fsm(void)
{
    switch (state) {
    case UART_IDLE:
        if (command_flag && command_data == CMD_RST) {
            command_flag = 0;

            uint32_t adc = HAL_ADC_GetValue(&hadc1);
            packet_len = (uint16_t)sprintf(packet, "!ADC=%lu#\r\n", adc);
            send_packet();
            state = UART_WAIT_OK;
        } else {
            command_flag = 0;   /* bo lenh khong dung thoi diem (vd OK khi dang IDLE) */
        }
        break;

    case UART_WAIT_OK:
        if (command_flag) {
            command_flag = 0;
            if (command_data == CMD_OK) {
                state = UART_IDLE;
                break;
            }
            /* nhan RST khi dang cho OK: bo qua */
        }
        if (HAL_GetTick() - last_send_tick >= UART_TIMEOUT_MS) {
            send_packet();      /* gui lai dung goi tin cu, khong doc ADC moi */
        }
        break;
    }
}
