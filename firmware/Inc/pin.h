/*
 * pin.h
 *
 *  Created on: 12-Dec-2026
 *      Author: bagch
 */

#ifndef INC_PIN_H_
#define INC_PIN_H_

#include<stdbool.h>
#include "global.h"
#include "stm32h753xx.h"

/*Defining pull up or pull down for the pin*/

typedef enum{
	PULL_NO=0,
	PULL_UP,
	PULL_DOWN
}pin_pull_t;


typedef enum
{
	MODE_IN     = 0,   /* MODER 00 */
	MODE_OUT    = 1,   /* MODER 01 */
	MODE_AF     = 2,   /* MODER 10 */
	MODE_ANALOG = 3    /* MODER 11 */
} mode_t;


typedef enum
{
	PUSH_PULL  = 0,    /* OTYPER 0 */
	OPEN_DRAIN = 1     /* OTYPER 1 */
} otype_t;


typedef struct
{
	mode_t  mode;
	pin_pull_t  pull;
	otype_t otype;          /* used for OUT and AF */
	uint8_t      af;             /* used for AF only (0..15) */
	bool         initial_level;  /* used for OUT only */
}  config_t;

/*Defining the structure of the pin*/
typedef struct{
	GPIO_TypeDef *port;
	uint8_t pin;
	config_t cfg;
}pin_t;
/*Set of functions for initialization and functionality*/
void pin_init(pin_t pin);
void pin_write(pin_t pin, uint8_t value);
void enable_port_clock(pin_t pin);
uint8_t pin_read(pin_t pin);
void pin_alternate_function(pin_t pin, uint8_t af_num);
void test_pin_toggle(pin_t pin);


#endif /* INC_ PIN_H_ */
