#ifndef UART_H
#define	UART_H
/*******************************************************************************
 *                      INCLUDE
*******************************************************************************/
#include <xc.h>
/*******************************************************************************
 *                      FUNCTION DECLARATIONS
*******************************************************************************/
// Functions
void SendData_UART1_24Series(unsigned char *Ptr, unsigned int DataLength);
void SendText_UART1_24Series(unsigned char *Ptr);
void SendData_UART2_24Series(unsigned char *Ptr, unsigned int DataLength);
void SendText_UART2_24Series(unsigned char *Ptr);
void SendData_UART3_24Series(unsigned char *Ptr, unsigned int DataLength);
void SendText_UART3_24Series(unsigned char *Ptr);

#endif