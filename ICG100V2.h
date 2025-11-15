/* 
 * File:   ICG100V2.h
 * Author: Ganesh Raja & Dinesh
 *
 * Created on January 2, 2020, 2:24 PM
 */

#ifndef ICG100V2_H
#define	ICG100V2_H


#include <xc.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "GenericTypeDefs.h"
#include "ADC-Driver/ADC.h"
#include "UART-Driver/UART.h"
#include "Utilities-Driver/Utility.h"


/* Declared Constants */

#define C_IOCard                                1                              // 0 : Analog Inputs, 1 : Digital Inputs , 2 : Digital Outputs
#define C_DIType                                1                               // 0 : DC input , 1 : AC input 
#define C_Rcv35Time                             6
#define C_SlaveID                               12 

#define RS485_Enable                            LATDbits.LATD2
#define C_MsgRcved                              2

typedef struct __attribute__((__packed__)){
    float Analog[16];
    UINT16 DI;
    UINT32 Outputs;
    UINT16 ADCVal[16];
    UINT16 Inputs;
}RS485SlaveVariables;
#endif	/* ICG100V2_H */
      