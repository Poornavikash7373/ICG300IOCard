/*******************************************************************************
 *                      INCLUDE
*******************************************************************************/
#include "UART.h"
/*******************************************************************************
 *                      FUNCTION DEFINITION
*******************************************************************************/
/* Function SendData_UART2_24Series() - Sends Data using UART#2 */
void SendData_UART3_24Series(unsigned char *Ptr, unsigned int DataLength)
{	unsigned char T8;
    IEC5bits.U3RXIE = 0;                                                        // No receive interrupt while sending	
    IFS5bits.U3TXIF = 0;                                                        // Clear TxInt2
	do{
		T8 = U3RXREG;															// Clear receive flags
		U3TXREG = *Ptr++;														// TXIF bit cleared when TXREG is written into - Cannot
		while(!(IFS5bits.U3TXIF));												// TXIF2
		IFS5bits.U3TXIF = 0;
	}while(--DataLength);														// be cleared in software
	while(!(U3STAbits.TRMT));													// TRMT bit - Wait till all bits shifted out
	IFS5bits.U3RXIF = 0;														// Clear any pending interrupts
	IEC5bits.U3RXIE = 1;														// OK for receive interrupts now
}
/* End Function SendData_UART2_24Series() */