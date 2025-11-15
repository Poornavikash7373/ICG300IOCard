#ifndef RTC_H
#define	RTC_H
/*******************************************************************************
 *                              INCLUDE
*******************************************************************************/
#include <xc.h>
#include "../Utilities-Driver/Utility.h"
/*******************************************************************************
 *                              FUNCTION DECLARATION
*******************************************************************************/
typedef BYTE (*EWriteI2C)(BYTE DeviceAddress, UINT16 Addr, BYTE db);
typedef BYTE (*EReadI2C)(BYTE DeviceAddress, UINT16 Addr);

// Functions
void Init_RTC_Stack(EWriteI2C fwptr, EReadI2C frptr);
void InitRTC_ISL1208(void);
void ReadRTC_ISL1208(DateTimeStruct *DT);
BYTE UpdateRTC(DateTimeStruct *DT);

#endif