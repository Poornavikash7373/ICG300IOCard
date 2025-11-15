/*******************************************************************************
 *                         INCLUDE
 ******************************************************************************/
#include "Utility.h"
/*******************************************************************************
 *                         FUNCTION DEFINITIONS
 ******************************************************************************/

UINT16 CalcCRC(BYTE *Logbuffer, BYTE MsgLen)
{	
    UINT16 CRC, i;
	BYTE j, *Ptr8, Val, CRCLSB;
	
	i = 0;
	CRC = 0xffff;
	Ptr8 = Logbuffer;																	// Preload with ffff
	do{
		Val = *Ptr8;
		CRC = CRC ^ Val;
		Ptr8++;	
		j = 0;
		do{
			if(Bit_test(CRC, 0))CRCLSB = 1;
			else CRCLSB = 0;
			CRC >>= 1;																// Shift one bit to the right
			if(CRCLSB) CRC = CRC ^ 0xa001;
		}while(++j < 8);
		i++;
	}while(--MsgLen);																// For all message bytes
	return CRC;
}