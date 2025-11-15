/*******************************************************************************
 *                      INCLUDE
*******************************************************************************/
#include "UART.h"
/*******************************************************************************
 *                      FUNCTION DEFINITION
*******************************************************************************/
/* Function SendText_UART1_24Series() - Sends Text using UART#1 */
void SendText_UART1_24Series(unsigned char *Ptr)
{	unsigned char T8;
	IEC0bits.U1RXIE = 0;															// No receive interrupt while sending
	IFS0bits.U1TXIF = 0;														// Clear TxInt1
	while(*Ptr){
		T8 = U1RXREG;															// Clear receive flags
		U1TXREG = *Ptr++;														// TXIF bit cleared when TXREG is written into - Cannot
		while(!(IFS0bits.U1TXIF));												// TXIF1
		IFS0bits.U1TXIF = 0;
	}
	while(!(U1STAbits.TRMT));													// TRMT bit - Wait till all bits shifted out
	IFS0bits.U1RXIF = 0;														// Clear any pending interrupts
    IEC0bits.U1RXIE = 1;														// OK for receive interrupts now
}
/* End Function SendData_UART1() */
