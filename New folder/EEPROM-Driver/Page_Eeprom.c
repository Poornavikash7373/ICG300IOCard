/*******************************************************************************
 *                          INCLUDE
*******************************************************************************/
#include "EEPROM.h"
/*******************************************************************************
 * 
*******************************************************************************/
extern WriteI2C WPtr;
extern ReadI2C RPtr;
extern PageWriteI2C PWPtr;
extern PageReadI2C PRPtr;

/*******************************************************************************
 *                          FUNCTION DEFINITIONS
*******************************************************************************/
BYTE Eeprom_Page_read(UINT32 Dst, UINT16 no_bytes, BYTE *read_data)
{
//    BYTE T8;
	/*T8 = GetDeviceID(Dst);												// According to hardware selected
    #if EEPROM_512
	T8 = (*PRPtr)(T8, (UINT16)(Dst & 0xFfff),read_data);
    #else
	T8 = (*PRPtr)(T8, (UINT16)(Dst & 0x7fff),read_data);
    #endif
    return T8;*/
    while(no_bytes--){
        *read_data++ = Read_Ext_EEPB(Dst++);
    }
    return 1;
}

BYTE Eeprom_Page_write(UINT32 Dst, UINT16 no_bytes, BYTE *write_data)
{
    BYTE DeviceID, Sucess;
	DeviceID = GetDeviceID(Dst);
    #if EEPROM_512
	Sucess = (*PWPtr)(DeviceID, (UINT16)(Dst & 0xFfff), write_data);
    #else
	Sucess = (*PWPtr)(DeviceID, (UINT16)(Dst & 0x7fff), write_data);
    #endif
    if(Sucess)Delay_ms(20);
	return Sucess;
    /*while(no_bytes--){
        Write_Ext_EEPB(Dst++, *write_data++);
    }*/
	return 1;
}


BYTE EepromPageWrite(UINT32 Addr, UINT16 No_Bytes, BYTE *Write_Data)
{
    UINT32 BlockStartAddr, BlockEndAddr, NextBlockStartAddr, NextBlockEndAddr;
    UINT32 IndexToSave, Index, RemainingLength = 0, i, Length, PhysicalAddress;
    BYTE Buf[128];
    BYTE T8, RemainingDataSatus, LoopCount;
	
    LoopCount = 0;
    do{
    
        BlockStartAddr  = Addr / C_EEPBlockSize;        
        BlockStartAddr *= C_EEPBlockSize;       
        BlockEndAddr    = BlockStartAddr +  C_EEPBlockSize;
        IndexToSave     = Addr - BlockStartAddr;
        Length          = BlockEndAddr - Addr;
        if(Length >= No_Bytes){                                                 // single page write is handled here
            Length = No_Bytes;
            RemainingDataSatus = 1;
        }
        else{                                                                   // multi page write is handled here
            RemainingLength = No_Bytes - Length; 
            if(RemainingLength > C_EEPBlockSize){                               // more than two page
                Addr               = BlockEndAddr;
                No_Bytes           = RemainingLength;
                RemainingDataSatus = 0;
            }
            else{                                                               // 
                RemainingDataSatus = 2;
            }
        }

        T8 = GetDeviceID(BlockStartAddr);										// According to hardware selected
        #if EEPROM_512
        PhysicalAddress = (BlockStartAddr & 0xFfff);
        #else
        PhysicalAddress = (BlockStartAddr & 0x7fff));
        #endif
        
        Eeprom_Page_read(PhysicalAddress,C_EEPBlockSize,Buf);

        Index = IndexToSave;
        i = 0;
        do{
            Buf[Index++] = *Write_Data++;
        }while(++i < Length);


        (*PWPtr)(T8,PhysicalAddress,Buf);
        Delay_ms(20);

        if(RemainingDataSatus == 2){                                            // Remaining data handled here
            NextBlockStartAddr = BlockEndAddr;
            NextBlockEndAddr   = NextBlockStartAddr + C_EEPBlockSize;

            T8 = GetDeviceID(NextBlockStartAddr);								// According to hardware selected
            #if EEPROM_512
            PhysicalAddress = (NextBlockStartAddr & 0xFfff);
            #else
            PhysicalAddress = (NextBlockStartAddr & 0x7fff));
            #endif
            Eeprom_Page_read(PhysicalAddress,C_EEPBlockSize,Buf);

            Index = 0;
            do{
                Buf[Index] = *Write_Data++;
            }while(++Index < RemainingLength);
            (*PWPtr)(T8,PhysicalAddress,Buf);
            Delay_ms(20);
            break;
        }
        else if(RemainingDataSatus == 1){                                       // success in writing ( exact end of page )                                                 
            break;
        }
        else{                                                                   // Do nothing
            
        }
    }while(++LoopCount < 5);
    
    return 1;
}