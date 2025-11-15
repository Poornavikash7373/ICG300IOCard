/*******************************************************************************
 *                              INCLUDE
*******************************************************************************/
#include "EEPROM.h"
/*******************************************************************************
*					VARIABLE DECLARATIONS
*******************************************************************************/
WriteI2C WPtr;
ReadI2C RPtr;
PageWriteI2C PWPtr;
PageReadI2C PRPtr;

static BYTE Eprom1, Eprom2, Eprom3, Eprom4;
/*******************************************************************************
*					FUNCTION DEFINITIONS
*******************************************************************************/
/* Function Init_Ext_EEPROM_Source() - Initializes the source of external EEPROM */
void Init_Ext_EEPROM_Source(WriteI2C fwptr, ReadI2C frptr,PageWriteI2C fpwptr, PageReadI2C fprptr, BYTE Epm1, BYTE Epm2, BYTE Epm3, BYTE Epm4)
{
	WPtr = fwptr;																// WPtr points to function initialized by application to write using I2C
	RPtr = frptr;																// RPtr points to function initialized by application to read using I2C
	PWPtr = fpwptr;																// WPtr points to function initialized by application to write using I2C
	PRPtr = fprptr;																// RPtr points to function initialized by application to read using I2C
	
    Eprom1 = Epm1; Eprom2 = Epm2; Eprom3 = Epm3; Eprom4 = Epm4;
	
}
/* End Function Init_Ext_EEPROM_Source() */


/* Function GetDeviceID() - Gets Device ID of the EEPROM as per address selected */
BYTE GetDeviceID(UINT32 Addr)
{	
    BYTE T8;
#if EEPROM_512  
	if(Addr < 0x10000)T8 = Eprom1;
	else T8 = Eprom2;
#else
	if(Addr < 0x8000)T8 = Eprom1;								
	else if(Addr < 0x10000)T8 = Eprom2;
	else if(Addr < 0x18000)T8 = Eprom3;
	else T8 = Eprom4;
#endif
	return T8;
}
/* End Function GetDeviceID() */