/*******************************************************************************
 *                         INCLUDE
 ******************************************************************************/
#include "Utility.h"
/*******************************************************************************
 *                         Bit Manipulation Routines
 ******************************************************************************/

//UINT32 Bit_Set(UINT32 var, BYTE offset)
//{
//    return (var | ((UINT32)0x01 << offset));
//}
void Bit_Set(BYTE *var, BYTE offset)
{
    BYTE ByteLocation, BitLocation;
    ByteLocation = offset / 8;
    BitLocation  = offset % 8;
    var[ByteLocation] |= (0x01 << BitLocation);
    
}

BYTE Bit_test(UINT32 var, BYTE var_bit)
{
    if((var & ((UINT32)1 << var_bit)))
        return 1;
    return 0;
}

void Bit_Clear(BYTE *var, BYTE offset)
{
    BYTE ByteLocation, BitLocation;
    ByteLocation = offset / 8;
    BitLocation  = offset % 8;
    var[ByteLocation] &= ~(0x01 << BitLocation);
}

//UINT32 Bit_Clear(UINT32 var, BYTE var_bit){
//    var &= ~((UINT32)1 << var_bit);
//    return var;
//}
