/*******************************************************************************
                                INCLUDE FILES
 ******************************************************************************/
#include "Utility.h"
/*******************************************************************************
                            FUNCTION DECLARATION
 ******************************************************************************/
/* Function MakeDate32() - Makes the 32 bit date/Time variable */
UINT32 MakeDate32(DateTimeStruct *DT)
{	
    UINT32 T32;
    
	T32 = DT->Year + 10 ;													// Year (6 Bits) Starts from 1990
	T32 <<= 4;
	T32 |= DT->Month;														// Month (4 bits)
	T32 <<= 5;
	T32 |= DT->Date;														// Date (5 Bits)
	T32 <<= 5;
	T32 |= DT->Hours;														// Hours (5 Bits)
	T32 <<= 6;
	T32 |= DT->Minutes;														// Minutes (6 Bits)
	T32 <<= 6;
	T32 |= DT->Seconds;														// Seconds (6 Bits)	
    return T32;
}
/* End Function MakeDate32() */

/* Function ReturnDate32() - Returns a date into a structure pointed by Ptr */
void ReturnDate32(UINT32 DATE32, DateTimeStruct *DT)
{	
    BYTE T8;
	UINT32_VAL D32;
	
	D32.Val = DATE32;
	T8 = D32.byte.LB;
	T8 &= 0x3f;                                                                 // Seconds (6 Bits)
	DT->Seconds = T8;
	D32.Val >>= 6;
	T8 = D32.byte.LB;
	T8 &= 0x3f;                                                                 // Minutes (6 Bits)
	DT->Minutes = T8;
	D32.Val >>= 6;
	T8 = D32.byte.LB;
	T8 &= 0x1f;                                                                 // Hours (5 Bits)
	DT->Hours = T8;
	D32.Val >>= 5;
	T8 = D32.byte.LB;
	T8 &= 0x1f;                                                                 // Date (5 Bits)
	DT->Date = T8;
	D32.Val >>= 5;
	T8 = D32.byte.LB;
	T8 &= 0x0f;                                                                 // Month (4 Bits)
	DT->Month = T8;
	D32.Val >>= 4;
	T8 = D32.byte.LB;
	T8 &= 0x3f;                                                                 // Year (6 Bits)
	T8 -= 10;                                                                   // Year Starts from 1990
	DT->Year = T8;
}
/* End Function ReturnDate32() */
