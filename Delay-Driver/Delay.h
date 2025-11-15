/* 
 * File:   Delay.h
 * Author: Deuma -03
 *
 * Created on October 3, 2017, 4:15 PM
 */

#ifndef DELAY_H
#define	DELAY_H

#include <xc.h>

/*******************************************************************************
 *                      FREQUENCY DEFINE
 ******************************************************************************/

#define FCY 16000000UL
#include <libpic30.h>

void Delay_us(unsigned long int);
void Delay_ms(unsigned long int);
void DelayCycles(unsigned long int);
/*******************************************************************************
 *                      Function Declaration
 ******************************************************************************/


#endif	/* DELAY_H */

