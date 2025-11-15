/*******************************************************************************
 *                         INCLUDE
 ******************************************************************************/
#include "Utility.h"
/*******************************************************************************
 *                         FUNCTION DEFINITIONS
 ******************************************************************************/
void Serialize16Bit(BYTE *Ptr, UINT16 Value)
{
    memcpy(Ptr, &Value, 2);
}

void Serialize16BitMSB(BYTE *Ptr, UINT16 Value)
{
     UINT16_VAL Temp;
    
    Temp.Val = Value;
    Ptr[0] = Temp.byte.HB;
    Ptr[1] = Temp.byte.LB;
}

void Serialize32Bit(BYTE *Ptr, UINT32 Value)
{
    memcpy(Ptr, &Value, 4);
}

void DeSerialize16Bit(BYTE *Ptr, UINT16 *Value)
{
    memcpy(Value, Ptr, 2);
}

void DeSerialize32Bit(BYTE *Ptr, UINT32 *Value)
{
    memcpy(Value, Ptr, 4);
}

void Serialize32BitMSB(BYTE *Ptr, UINT32 Value)
{
    UINT32_VAL Temp;
    
    Temp.Val = Value;
    
    Ptr[0] = Temp.byte.MB;
    Ptr[1] = Temp.byte.UB;
    Ptr[2] = Temp.byte.HB;
    Ptr[3] = Temp.byte.LB;
}

void Serialize32BitFloatMSB(BYTE *Ptr, BYTE *Value)
{
    Ptr[3] = Value[0];
    Ptr[2] = Value[1];
    Ptr[1] = Value[2];
    Ptr[0] = Value[3];
}

void Serialize32BitFloat(BYTE *Ptr, BYTE *Value)
{
    memcpy(Ptr, Value, 4);
}

void Deserialize32bitFloat(BYTE *Ptr, BYTE *value)
{
    memcpy(value, Ptr, 4);
}

void Serialize64BitDouble(BYTE *SourcePtr, BYTE *DestPtr)
{
    memcpy(SourcePtr, DestPtr, 8);
}

void Serialize64BitDoubleMSB(BYTE *SourcePtr, BYTE *DestPtr)
{
    DestPtr[0] = SourcePtr[7];
    DestPtr[1] = SourcePtr[6];
    DestPtr[2] = SourcePtr[5];
    DestPtr[3] = SourcePtr[4];
    
    DestPtr[4] = SourcePtr[3];
    DestPtr[5] = SourcePtr[2];
    DestPtr[6] = SourcePtr[1];
    DestPtr[7] = SourcePtr[0];

}
