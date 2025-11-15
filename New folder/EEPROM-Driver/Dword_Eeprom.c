/*******************************************************************************
 *                              INCLUDE
*******************************************************************************/
#include "EEPROM.h"
/*******************************************************************************
 *                              FUNCTION DECLARATION
*******************************************************************************/
extern WriteI2C WPtr;
extern ReadI2C RPtr;
/*******************************************************************************
 *                              FUNCTION DEFINITIONS
*******************************************************************************/
/* Function UINT32 Read_Ext_EEPDW() - Reads a double word from external EEPROM via I2C */
UINT32 Read_Ext_EEPDW(UINT32 EEPAddress)
{	UINT32 T32;
	BYTE *T8, i, DeviceID;
	T8 = (BYTE*)&T32;
	i = 0;
	do{
		DeviceID = GetDeviceID(EEPAddress);
#if EEPROM_512
		*T8 = (*RPtr)(DeviceID, (UINT16)(EEPAddress & 0xFfff));
#else
		*T8 = (*RPtr)(DeviceID, (UINT16)(EEPAddress & 0x7fff));
#endif
		EEPAddress++;
		T8++;
	}while(++i < 4);
	return T32;	
}
/* End Function UINT32 Read_Ext_EEPDW() */

/* Function Write_Ext_EEPDW(UINT32 EEPAddress, UINT32 ddw) - Writes a double word into external EEPROM via I2C */
BYTE Write_Ext_EEPDW(UINT32 EEPAddress, UINT32 ddw)
{	BYTE DeviceID, i, Sucess, *T8;
	T8 = (BYTE*)&ddw;
	i = 0;
	do{
		DeviceID = GetDeviceID(EEPAddress);
#if EEPROM_512
		Sucess = (*WPtr)(DeviceID, (UINT16)(EEPAddress & 0xFfff), *T8);
#else
		Sucess = (*WPtr)(DeviceID, (UINT16)(EEPAddress & 0x7fff), *T8);
#endif
		if(!Sucess)return 0;
		else Delay_ms(20);
		T8++;
		EEPAddress++;
	}while(++i < 4);
	return 1;
}
/* End Function Write_Ext_EEPDW() */
