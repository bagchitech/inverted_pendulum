/*
 * uart.c
 *
 *  Created on: 13-Dec-2026
 *      Author: bagch
 */

#include "uart.h"


static USART_TypeDef *usart_instance(usart_num num)
{
	switch (num)
	{
		case USART1_num: return USART1;
		case USART2_num: return USART2;
		case USART3_num: return USART3;
		default:         return NULL;
	}
}

void enable_uart_clock(usart_pin pin)
{
	switch (pin.num)
	{
		case USART1_num:
			RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
			(void)RCC->APB2ENR;
			break;

		case USART2_num:
			RCC->APB1LENR |= RCC_APB1LENR_USART2EN;
			(void)RCC->APB1LENR;
			break;

		case USART3_num:
			RCC->APB1LENR |= RCC_APB1LENR_USART3EN;
			(void)RCC->APB1LENR;
			break;
	}
}

void usart_pin_init(usart_pin pin)
{
	enable_uart_clock(pin);        /* USART clock */
	pin_init(pin.pin_usart);       /* GPIO clock + AF mode */
}

void usart_config(usart_num num, uint32_t baud)
{
	USART_TypeDef *usart = usart_instance(num);
	if (usart == NULL) return;

	/* Settings while disabled: baud rate, 8N1 */
	usart->CR1 = 0;
	usart->BRR = UART_CLOCK_HZ / baud;
	usart->CR1 = USART_CR1_TE | USART_CR1_RE;

	/* Enable last */
	usart->CR1 |= USART_CR1_UE;
}

void usart_send_char(usart_num num, char c)
{
	USART_TypeDef *usart = usart_instance(num);
	if (usart == NULL) return;

	while (!(usart->ISR & USART_ISR_TXE_TXFNF)) { }   /* wait for room */
	usart->TDR = (uint8_t)c;
}

void usart_send_string(usart_num num, const char *s)
{
	while (*s) usart_send_char(num, *s++);
}
