/*******************************************************************************
 *                          INCLUDE
*******************************************************************************/
#include "EEPROM.h"

/*******************************************************************************
 *                          FUNCTION DECLARATION
*******************************************************************************/
extern WriteI2C WPtr;
extern ReadI2C RPtr;
/*******************************************************************************
 *                          FUNCTION DEFINITIONS
*******************************************************************************/
/* Function BYTE Read_Ext_EEPB() - Reads a Byte from EEPROM via I2C */
BYTE Read_Ext_EEPB(UINT32 EEPAddress)
{	BYTE T8;
	T8 = GetDeviceID(EEPAddress);												// According to hardware selected
#if EEPROM_512
	T8 = (*RPtr)(T8, (UINT16)(EEPAddress & 0xFfff));
#else
	T8 = (*RPtr)(T8, (UINT16)(EEPAddress & 0x7fff));
#endif
    return T8;
}
/* End Function Read_Ext_EEPB() */

/* Functio BYTE Write_Ext_EEPB() - Writes a byte to external EEPROM via I2C */
BYTE Write_Ext_EEPB(UINT32 EEPAddress, BYTE db)
{	BYTE DeviceID, Sucess;
	DeviceID = GetDeviceID(EEPAddress);
#if EEPROM_512
	Sucess = (*WPtr)(DeviceID, (UINT16)(EEPAddress & 0xFfff), db);
#else
	Sucess = (*WPtr)(DeviceID, (UINT16)(EEPAddress & 0x7fff), db);
#endif
    if(Sucess)Delay_ms(20);
	return Sucess;
}
/* End Function Write_Ext_EEPB() */
