/*
 * global.h
 *
 *  Created on: 12-Dec-2026
 *      Author: bagchi
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#define WRITE(x,n) x|=(1U<<n) //set or reset the pin
#define CLEAR(x,n) x&=~(1U<<n)
#define TOGGLE(x,n) x^=(1U<<n)
#define READ(x,y) (x>>n)&1U




#endif /* INC_GLOBAL_H_ */
