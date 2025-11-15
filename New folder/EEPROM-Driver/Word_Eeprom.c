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
/* Function Read_Ext_EEPW() - Reads a Word from EEPROM via I2C */
UINT16 Read_Ext_EEPW(UINT32 EEPAddress)
{	UINT16 T16;
	BYTE *T8, i, DeviceID;
	T8 = (BYTE*)&T16;
	i = 0;
	do{
		DeviceID = GetDeviceID(EEPAddress);
		#if EEPROM_512
            *T8 = (*RPtr)(DeviceID, (UINT16)(EEPAddress & 0xffff));
        #else
            *T8 = (*RPtr)(DeviceID, (UINT16)(EEPAddress & 0x7fff));
        #endif
        
		EEPAddress++;
		T8++;
	}while(++i < 2);
	return T16;
}
/* End Function Read_Ext_EEPW() */

/* Function Write_Ext_EEPW() - Writes a word into external EEPROM via I2C */
BYTE Write_Ext_EEPW(UINT32 EEPAddress, UINT16 dw)
{	BYTE DeviceID, i, Sucess, *T8;
	T8 = (BYTE*)&dw;
	i = 0;
	do{
		DeviceID = GetDeviceID(EEPAddress);
        #if EEPROM_512
            Sucess = (*WPtr)(DeviceID, (UINT16)(EEPAddress & 0xffff), *T8);
        #else
            Sucess = (*WPtr)(DeviceID, (UINT16)(EEPAddress & 0x7fff), *T8);
        #endif
		if(!Sucess)return 0;
		else Delay_ms(20);
		T8++;
		EEPAddress++;
	}while(++i < 2);
	return 1;
}
/* End Function Write_Ext_EEPW() */
