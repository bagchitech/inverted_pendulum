/*
 * uart.h
 *
 *  Created on: 13-Dec-2026
 *      Author: bagch
 */

#ifndef INC_UART_H_
#define INC_UART_H_

#include <stdint.h>
#include <stddef.h>
#include "global.h"
#include "pin.h"
#include "stm32h7xx.h"

/* All U(S)ARTs run from a 64 MHz kernel clock after reset */
#define UART_CLOCK_HZ   64000000UL

typedef enum{
	USART1_num = 1,
	USART2_num,
	USART3_num,
}usart_num;


/*****USART3****/
//TX PD8 RX PD9  (ST-LINK virtual COM port)

typedef struct{
	pin_t pin_usart;
	usart_num num;
}usart_pin;


void enable_uart_clock(usart_pin pin);
void usart_pin_init(usart_pin pin);

void usart_config(usart_num num, uint32_t baud);
void usart_send_char(usart_num num, char c);
void usart_send_string(usart_num num, const char *s);


#endif /* INC_UART_H_ */
