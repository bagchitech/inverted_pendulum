/*
 * pin.c
 *
 *  Created on: 12-Dec-2026
 *      Author: bagch
 */

#include "../Inc/pin.h"

/*****************Enable the clock***********/
void enable_port_clock(pin_t p){
	if (p.port == GPIOA) RCC->AHB4ENR |= (1 << 0);
	if (p.port == GPIOB) RCC->AHB4ENR |= (1 << 1);
	if (p.port == GPIOC) RCC->AHB4ENR |= (1 << 2);
	if (p.port == GPIOD) RCC->AHB4ENR |= (1 << 3);
	if (p.port == GPIOE) RCC->AHB4ENR |= (1 << 4);
	if (p.port == GPIOF) RCC->AHB4ENR |= (1 << 5);
	if (p.port == GPIOG) RCC->AHB4ENR |= (1 << 6);
	if (p.port == GPIOH) RCC->AHB4ENR |= (1 << 7);
}



/*****************************Pin Initialization************/
void pin_init(pin_t p)
{
	uint32_t pos2 = p.pin * 2U;
    /* Output type (ignored by hardware in input/analog mode) */
    p.port->OTYPER &= ~(1UL << p.pin); //clear the bit position
    p.port->OTYPER |=  ((uint32_t)p.cfg.otype << p.pin); //SET the bit position

    /* Speed: low */
    p.port->OSPEEDR &= ~(3UL << pos2);

    /* Pull-up / pull-down */
    p.port->PUPDR &= ~(3UL << pos2);
    p.port->PUPDR |=  ((uint32_t)p.cfg.pull << pos2);

    /* Alternate function  */
    if (p.cfg.mode == MODE_AF)
    {
        uint32_t idx  = p.pin >> 3;          /* 0 or 1 */
        uint32_t pos4 = (p.pin & 7U) * 4U;   // 4bits per pin. crosscheck data sheet data sheet
        p.port->AFR[idx] &= ~(0xFUL << pos4); //clear bit
        p.port->AFR[idx] |=  ((uint32_t)(p.cfg.af & 0xFU) << pos4); //Set the biit
    }

    /* Initial level before the output is switched on, so it doesn't glitch */
    if (p.cfg.mode == MODE_OUT)
    {
        p.port->BSRR = p.cfg.initial_level ? (1UL << p.pin)
                                         : (1UL << (p.pin + 16U));
    }

    /* Mode last */
    p.port->MODER &= ~(3UL << pos2);
    p.port->MODER |=  ((uint32_t)p.cfg.mode << pos2);
}

void test_pin_toggle(pin_t p){
	 p.port->ODR ^= (1 << p.pin);
}




