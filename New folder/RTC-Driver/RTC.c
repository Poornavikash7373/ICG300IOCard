/*******************************************************************************
 *                              INCLUDE
*******************************************************************************/
#include "RTC.h"
/*******************************************************************************
 *                              VARIABLE DECLARATION
*******************************************************************************/
static EWriteI2C WPtr;
static EReadI2C RPtr;
/*******************************************************************************
 *                              FUNCTION DEFINITION
*******************************************************************************/
/* Function Init_RTC_Source() - Initializes I2C Channel for RTC */
void Init_RTC_Stack(EWriteI2C fwptr, EReadI2C frptr)
{
	WPtr = fwptr;																// WPtr points to function initialized by application to write using I2C
	RPtr = frptr;																// RPtr points to function initialized by application to read using I2C	
}
/* End Function Init_RTC_Source() */

/* Function InitRTC_ISL1208 - Initializes the RTC(ISL1208) */
void InitRTC_ISL1208(void)
{	
	(*WPtr)(0xde, 0x07, 0x10);													// Enable RTC
	(*WPtr)(0xde, 0x06, 0x01);													// Write some thing in day register to start the clock running
}
/* End Function InitRTC_ISL1208 */

/* Function ReadRTC_ISL1208 - Reads time and populates a date/time structure  from ISL1208 */
void ReadRTC_ISL1208(DateTimeStruct *DT)
{	BYTE i, j, *T8;
	
	T8 = &DT->Seconds;																	// Byte Pointer to date/time structure
	i = 0;
	do{
		j = (*RPtr)(0xde, i);													// Read From RTC
		if(i == 2)j &= 0x7f;
		j = (j>>4)*10 + (j & 0x0f);												// Convert to binary
		*T8 = j;																// Write to RAM variables
		T8++;
	}while(++i < 6);
}
/* End Function ReadRTC_ISL1208() */

/* Function UpdateRTC() - Updates date/time based on the structure passed on ISL1208 */
BYTE UpdateRTC(DateTimeStruct *DT)
{	BYTE Val, i, *T8;
	T8 = (BYTE*)DT;
	i = 0;
	do{
		Val = *T8 / 10;
		Val *= 16;
		Val = Val + (*T8 % 10);
		if(i == 2)Val |= 0x80;
		Val = (*WPtr)(0xde, i, Val);
		if(!Val)return 0;													// Write Failed
		T8++;
		
	}while(++i < 6);
	return 1;
}
/* End Function UpdateRTC() */