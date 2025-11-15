
/* 
 * File:   Eprom.h
 * Author: Deuma -03
 *
 * Created on December 20, 2017, 6:24 PM
 */

#ifndef EPROM_H
#define	EPROM_H
/*******************************************************************************
 *                              INCLUDE
*******************************************************************************/
#include <xc.h>
#include "../ICG100V2.h"
#include "../Utilities-Driver/Utility.h"
#include "../Delay-Driver/Delay.h"


#define C_EEPBlockSize 64
/*******************************************************************************
 *                              FUNCTION DECLARATIONS
*******************************************************************************/
typedef BYTE (*WriteI2C)(BYTE DeviceAddress, UINT16 Addr, BYTE db);
typedef BYTE (*PageWriteI2C)(BYTE DeviceAddress, UINT16 Addr, BYTE *db);
typedef BYTE (*ReadI2C)(BYTE DeviceAddress, UINT16 Addr);
typedef BYTE (*PageReadI2C)(BYTE DeviceAddress, UINT16 Addr, BYTE *Buffer);


void    Init_Ext_EEPROM_Source(WriteI2C fwptr, ReadI2C frptr, PageWriteI2C fpwptr, PageReadI2C fprptr,  BYTE Epm1, BYTE Epm2, BYTE Epm3, BYTE Epm4);
BYTE    Read_Ext_EEPB(UINT32 EEPAddress); 
UINT16  Read_Ext_EEPW(UINT32 EEPAddress);
UINT32  Read_Ext_EEPDW(UINT32 EEPAddress);
BYTE    Write_Ext_EEPB(UINT32 EEPAddress, BYTE db);
BYTE    Write_Ext_EEPW(UINT32 EEPAddress, UINT16 dw);
BYTE    Write_Ext_EEPDW(UINT32 EEPAddress, UINT32 ddw);
BYTE    Eeprom_Page_read(UINT32 Dst, UINT16 no_bytes, BYTE *read_data);
BYTE    Eeprom_Page_write(UINT32 Dst, UINT16 no_bytes, BYTE *write_data);
BYTE    GetDeviceID(UINT32 Addr);
BYTE    EepromPageWrite(UINT32 Addr, UINT16 No_Bytes, BYTE *Write_Data);


#endif	/* EPROM_H */



