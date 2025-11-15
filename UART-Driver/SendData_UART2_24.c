/*******************************************************************************
 *                      INCLUDE
*******************************************************************************/
#include "UART.h"
/*******************************************************************************
 *                      FUNCTION DEFINITION
*******************************************************************************/
/* Function SendData_UART2_24Series() - Sends Data using UART#2 */
void SendData_UART2_24Series(unsigned char *Ptr, unsigned int DataLength)
{	unsigned char T8;
	IEC1bits.U2RXIE = 0;        												// No receive interrupt while sending
	IFS1bits.U2TXIF = 0;    													// Clear TxInt2
	do{
		T8 = U2RXREG;															// Clear receive flags
		U2TXREG = *Ptr++;														// TXIF bit cleared when TXREG is written into - Cannot
		while(!(IFS1bits.U2TXIF));												// TXIF2
		IFS1bits.U2TXIF = 0;
	}while(--DataLength);														// be cleared in software
	while(!(U2STAbits.TRMT));													// TRMT bit - Wait till all bits shifted out
	IFS1bits.U2RXIF = 0;														// Clear any pending interrupts
	IEC1bits.U2RXIE = 1;														// OK for receive interrupts now
}
/* End Function SendData_UART2_24Series() */