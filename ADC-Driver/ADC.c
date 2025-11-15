// Version: 1.0
// Created Date: 1/12/2017
// Last Updated: 7/7/2017
// Updated By: Ganesh
// Limitations: Routine implemented for 24 series devices for now
// List of changes: --
/*******************************************************************************
 *                          INCLUDE FILES
 ******************************************************************************/
#include "ADC.h"
/*******************************************************************************
 *                          FUNCTION DEFINITION
 ******************************************************************************/
// Functions
/* Function ADC() - Reads selected ADC Channel */
// Input: Channel to convert
// Returns: 12 bit converted value
UINT16 ADC(BYTE i)
{	
    UINT16 ADCTmp;
	i &= 0b00001111;															// 16 Channels Max for this product
	ADCTmp = i;																	// 16 bit registers for channel selection
	AD1CHS &= 0xfff0;															// Keep other bits alive
	AD1CHS |= ADCTmp;															// Select Channel
	AD1CON1 |= 0x0002;															// SAMP = 1
	IFS0 &= ~0x2000;
	while(!AD1CON1bits.DONE);													// Wait until conversion is complete
	IFS0 &= ~0x2000;
	return *(&ADC1BUF0+i);
}
/* End Function ADC() */
