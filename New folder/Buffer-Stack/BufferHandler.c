/*******************************************************************************
 *                         INCLUDE 
 ******************************************************************************/
#include "BufferHandler.h"
/*******************************************************************************
 *                         GLOBAL CONSTANTS 
 ******************************************************************************/
#define RecordsNotNavigated         101

//static UINT32                       RecNavigated;

static WritePageMem                 PageWrite_Ptr;
static ReadPageMem                  PageRead_Ptr;
static WriteBytMemory               ByteWritePtr;
static ReadBytMemory                ByteReadPtr;
static BUFFER_STATUS                *BufferStatus;
/*******************************************************************************
 *                         FUNCTION DECLARATION 
 ******************************************************************************/
static void FindRecordLastAddress(RECORD_VARIABLES *RecPtrs, BYTE *Logbuffer);
static BYTE FindTFRecAddress(TF_RECORD_VARIABLES *TfRec, BYTE *Logbuffer);
static BYTE IsRecordOK(BYTE *Logbuffer, RECORD_VARIABLES *CurrRec);

/*******************************************************************************
 *                         USER FUNCTION DEFINITION
 ******************************************************************************/
void Init_BufferStack(BUFFER_CREDENTIALS *BufCredentials)
{
    PageWrite_Ptr   = BufCredentials->WritePage_Ptr;
    PageRead_Ptr    = BufCredentials->ReadPage_Ptr;
    ByteWritePtr    = BufCredentials->WriteByte_Ptr;
    ByteReadPtr     = BufCredentials->ReadByte_Ptr;
    BufferStatus    = BufCredentials->Status;
}

BYTE InitRecPointers(BYTE TypeOfRec, RECORD_VARIABLES *RecPtrs, TF_RECORD_VARIABLES *TfRecPtr, BYTE *Logbuffer)
{	
    BYTE ret;
    
    ret = 0;
    switch(TypeOfRec){
        case C_PeriodicRecord:
        case C_DayRecord:
        case C_AlarmRecord:
            FindRecordLastAddress(RecPtrs, Logbuffer);	// Periodic Records
            ret = 1;
            break;
            
        case C_TfRecord:
            ret = FindTFRecAddress(TfRecPtr, Logbuffer);
            break;
        
        default:
            break;
    }
    return ret;
}

BYTE SaveRecord(BYTE TypeOfRec, RECORD_VARIABLES *RecPtrs, TF_RECORD_VARIABLES *TfRec, BYTE *Logbuffer)
{
    UINT16 T16;
    BYTE Status;
	
    if(TypeOfRec == C_TfRecord){
        T16 = CalcCRC(Logbuffer, (TfRec->RecSize - 2));                             // Calculate the CRC
        Serialize16Bit(Logbuffer + (TfRec->RecSize - 2), T16);
        Status = (*PageWrite_Ptr)(TfRec->SaveAddr, TfRec->RecSize, Logbuffer);
        if(Status == SUCCESS){
            TfRec->SaveAddr += TfRec->RecSize;
        }
        if(TfRec->SaveAddr >= TfRec->EndAddr )TfRec->SaveAddr = TfRec->StartAddr;	// Wrap around
    }
    else{
        Bit_Clear(&Logbuffer[RecPtrs->ReadbyteLoc], RecPtrs->Readbit);
        T16 = CalcCRC(Logbuffer, (RecPtrs->RecSize - 2));                             // Calculate the CRC
        Serialize16Bit(Logbuffer + (RecPtrs->RecSize - 2), T16);
        Bit_Set(&Logbuffer[RecPtrs->ReadbyteLoc], RecPtrs->Readbit);
        Status = (*PageWrite_Ptr)(RecPtrs->SaveAddr, RecPtrs->RecSize, Logbuffer);
        if(Status == SUCCESS){
            RecPtrs->SaveAddr += RecPtrs->RecSize;
        }
        if(RecPtrs->SaveAddr >= RecPtrs->EndAddr )RecPtrs->SaveAddr = RecPtrs->StartAddr;	// Wrap around
	}
    return Status;	
}

BYTE GetStoredData(RECORD_VARIABLES *CurrRec, BYTE *TempBuff)
{
    BYTE i, Success, NumberofRecordsRead, ValidRecords, SavePtrCrossed, EndOfBuffer;
    UINT32 Recaddr;
    
    NumberofRecordsRead = SavePtrCrossed = ValidRecords = CLEAR;   

    CurrRec->TotRecProcessed = 0;
    Recaddr = CurrRec->ReadAddr;
    while(!ValidRecords){
        // Try to send BlockLength Records this time
        i = 0;
        CurrRec->RecNavigated = 0;
        while(i < CurrRec->BlockToSend){
            Success = CheckRecordisValid(Recaddr, TempBuff, CurrRec);     // Check if Current record is ok for CRC - Also loads LogRecord[]
            if(++CurrRec->TotRecProcessed >= CurrRec->TotNumOfRecords){                 
                EndOfBuffer = 1;                                                
                break;
            }
            else{
                if(Success){                                                    // Record has valid CRC
                    if(C_ReadbitCondn == Bit_test(TempBuff[CurrRec->ReadbyteLoc], CurrRec->Readbit)){       // Record Unread
                        //len = 0;
                        //while(len < CurrRec->RecSize){ *Readrecord++ = *TempBuff++; len++; }
                        Bit_Clear(&TempBuff[CurrRec->ReadbyteLoc], CurrRec->Readbit);    //Test                        
                        TempBuff += CurrRec->RecSize;
						NumberofRecordsRead++;                                  // No of records read
                    }
                    else break;                                                 // Record read
                }
                else{                                                           // Record has invalid CRC
                    if(Recaddr == CurrRec->SaveAddr)break;                      // Record not valid and SavePointer reached
                }
            }
            Recaddr += CurrRec->RecSize;                                        // Move to next record
            CurrRec->RecNavigated++;                                                     // Used to ack records 
            if(Recaddr >= CurrRec->EndAddr)Recaddr = CurrRec->StartAddr;        // Wrap Around
            if(Recaddr == CurrRec->SaveAddr)SavePtrCrossed = SET;               // Read buffer crossed SavePointer
            i++;                                                                //Block of rec loaded
        }
        if(!NumberofRecordsRead){                                               //If Number of records read is zero
            if(SUCCESS == AckBlock(CurrRec))ValidRecords = 0;                   //If records not Navigated
            else ValidRecords = 1;                                              //If records Navigated
        }
        else ValidRecords = 1;                                                  //Valid records found
        if(EndOfBuffer)ValidRecords = 1;                                        //After searching full buffer 
        if(SavePtrCrossed){
            BufferStatus->bits.RecSavePtrCrossed = SET;
        }
    }//ValidRecords found or not
    return NumberofRecordsRead;
}


BYTE AckBlock(RECORD_VARIABLES *CurrRec)
{
    UINT32 T32;
	BYTE i, db;
    
    if(CurrRec->RecNavigated){
        T32 = CurrRec->ReadAddr;
        i = CurrRec->RecNavigated;
        while(i--){
            db = (*ByteReadPtr)(T32 + CurrRec->ReadbyteLoc);
            Bit_Clear(&db, CurrRec->Readbit);                                      // Status.0 bit not included in CRC
            (*ByteWritePtr)(T32 + CurrRec->ReadbyteLoc, db);
            T32 += CurrRec->RecSize;
            if(T32 >= CurrRec->EndAddr)T32 = CurrRec->StartAddr;
        }
        CurrRec->ReadAddr = T32;
        CurrRec->RecNavigated = CLEAR;
        return SUCCESS;
    }
    else return RecordsNotNavigated;                                          //Records Not Found
}


static BYTE FindTFRecAddress(TF_RECORD_VARIABLES *TfRec, BYTE *Logbuffer)
{
    UINT16_VAL Crc;
    BYTE T8, Success;
    UINT32 RecDate, RecDateMax;
    UINT16 RecAddr, T16, RecAddrMax;
    
    // TF Record Pointer
	RecDateMax = Success = 0;                                                   // To Find Max valid date in records stored
	RecAddr = RecAddrMax = TfRec->StartAddr;
	do{                                                                         // Search entire circular buffer
		(*PageRead_Ptr)(RecAddr, TfRec->RecSize, Logbuffer);                    // Read the record into a local buffer
        RecAddr += TfRec->RecSize;
        DeSerialize32Bit(Logbuffer, &RecDate);                                  //Load Record Date from Logbuffer
        T16 = CalcCRC(Logbuffer, (TfRec->RecSize - 2));                         // Check if CRC is ok?
        Crc.byte.LB = Logbuffer[TfRec->RecSize - 2];
        Crc.byte.HB = Logbuffer[TfRec->RecSize - 1];
        if(T16 == Crc.Val)T8 = 1;
        else T8 = 0;
        
		if((RecDate != 0xffffffff) && T8){                                      // Not a blank Record and Record is OK
			if(RecDate > RecDateMax){
				Success = 1;                                                    //At least one record is valid
                RecDateMax = RecDate;                                           // Highest date
				RecAddrMax = RecAddr - TfRec->RecSize;                          // Start Address of Highest date containing Record
			}
		}
	}while(RecAddr < TfRec->EndAddr);
	TfRec->SaveAddr = RecAddr = RecAddrMax;                                     // Has last written good record
    return Success;
}

 static void FindRecordLastAddress(RECORD_VARIABLES *RecPtrs, BYTE *Logbuffer)
{
    BYTE T8;
    UINT32 RecDate, RecDateMax, RecAddr, RecAddrMax;
    UINT16 LoopCount;
    
    // Periodic Record Pointer
	RecDateMax = 0;                                                             // To Find Max valid date in records stored
	RecAddr = RecAddrMax = RecPtrs->StartAddr;
	do{                                                                         // Search entire circular buffer
		(*PageRead_Ptr)(RecAddr, RecPtrs->RecSize, Logbuffer);                  // Read the record into a local buffer
        RecAddr += RecPtrs->RecSize;
        DeSerialize32Bit(Logbuffer, &RecDate);                           //Load Record Date from Log buffer
        T8 = IsRecordOK(Logbuffer, RecPtrs);                                    // Check if CRC is ok?
        if((RecDate != 0xffffffff) && T8){                                      // Not a blank Record and Record is OK
			if(RecDate > RecDateMax){
				RecDateMax = RecDate;                                           // Highest date
				RecAddrMax = RecAddr - RecPtrs->RecSize;                        // Start Address of Highest date containing Record
			}
		}
	}while(RecAddr < RecPtrs->EndAddr);
	RecPtrs->SaveAddr = RecAddr = RecAddrMax;                                   // Has last written good record
	// Now Ram.PerRecSavePtr & RecAddr has the start address of the highest date record
	// Now go back and find the best unsent record
    
    LoopCount = 0;
	do{
        (*PageRead_Ptr)(RecAddr, RecPtrs->RecSize, Logbuffer);                  //Read Records from Flash into LogBuffer
//		RecAddr += RecPtrs->RecSize;
        T8 = IsRecordOK(Logbuffer, RecPtrs);                                    // Record OK?
		if(T8){
			if(C_ReadbitCondn != Bit_test(Logbuffer[RecPtrs->ReadbyteLoc], RecPtrs->Readbit)){                                     // Record Sent
				RecAddr += RecPtrs->RecSize;                                    // Point to next record
				if(RecAddr >= RecPtrs->EndAddr)RecAddr = RecPtrs->StartAddr;
				break;
			}
			else{                                                               // Record Not sent
				RecAddr -= RecPtrs->RecSize;                                    // Go back further
				if((RecAddr < RecPtrs->StartAddr) || (RecAddr > RecPtrs->EndAddr))RecAddr = RecPtrs->EndAddr - RecPtrs->RecSize;
			}
		}
		else{                                                                   // Record Failed
			if(RecAddr == RecPtrs->SaveAddr) break;                              // Conditions: 1
			else{
				RecAddr += RecPtrs->RecSize;                                    // Conditions: 2,4
				if(RecAddr >= RecPtrs->EndAddr)RecAddr = RecPtrs->StartAddr;
				break;
			}
		}
	}while(++LoopCount < RecPtrs->TotNumOfRecords);                             // Do until you reach Ram.PerRecSavePtr back ways
	RecPtrs->ReadAddr = RecAddr;
    
    // Save pointer should point to next record
	RecAddr = RecPtrs->SaveAddr;
    (*PageRead_Ptr)(RecAddr, RecPtrs->RecSize, Logbuffer); 
	RecAddr += RecPtrs->RecSize;
	if(IsRecordOK(Logbuffer, RecPtrs)){                                        // Current record valid?
		RecPtrs->SaveAddr += RecPtrs->RecSize;                                  // Can Point to next record
		if(RecPtrs->SaveAddr >= RecPtrs->EndAddr)RecPtrs->SaveAddr = RecPtrs->StartAddr;
	}

}

 BYTE CheckRecordisValid(UINT32 Address, BYTE *LoadrecBuff, RECORD_VARIABLES *CurrRec)
{
    BYTE i;
	UINT16 CRC;
    UINT16_VAL CCRC;
	
    (*PageRead_Ptr)(Address, CurrRec->RecSize, LoadrecBuff);
    i = LoadrecBuff[CurrRec->ReadbyteLoc];
	Bit_Clear(&LoadrecBuff[CurrRec->ReadbyteLoc], CurrRec->Readbit);      // Mask Read Bit
	CRC = CalcCRC(LoadrecBuff, (CurrRec->RecSize - 2));
    CCRC.byte.LB = LoadrecBuff[CurrRec->RecSize-2];
    CCRC.byte.HB = LoadrecBuff[CurrRec->RecSize-1];
    LoadrecBuff[CurrRec->ReadbyteLoc] = i;
	if(CRC == CCRC.Val)return SUCCESS;
	else return FAIL;
}

static BYTE IsRecordOK(BYTE *Logbuffer, RECORD_VARIABLES *CurrRec)
{
    UINT16 CRC;
    UINT16_VAL T16;
    BYTE T8;
    
    if(Bit_test(Logbuffer[CurrRec->ReadbyteLoc], CurrRec->Readbit))T8 = 1;                                  // Not included in CRC
	else T8 = 0;
	Bit_Clear(&Logbuffer[CurrRec->ReadbyteLoc], CurrRec->Readbit);                      // Read Bit not included in CRC
	CRC = CalcCRC(Logbuffer, CurrRec->RecSize - 2);                              // Calculated CRC
    T16.byte.LB = Logbuffer[CurrRec->RecSize - 2];                               //Save CRC
	T16.byte.HB = Logbuffer[CurrRec->RecSize - 1];
    if(T8)Bit_Set(&Logbuffer[CurrRec->ReadbyteLoc], CurrRec->Readbit);                  // Bit is used in logic
	if(CRC == T16.Val)return 1;
	else return 0;
}