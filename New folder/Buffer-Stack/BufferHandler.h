/* 
 * File:   BufferHandler.h
 * Author: Anusudhan K
 *
 * Created on March 7, 2018, 3:28 PM
 */

#ifndef BUFFERHANDLER_H
#define	BUFFERHANDLER_H
/*******************************************************************************
 *                         INCLUDE 
 ******************************************************************************/
#include <xc.h>
#include "../Utilities-Driver/Utility.h"
/*******************************************************************************
 *                         FUNCTION POINTER DECLARATION
 ******************************************************************************/
typedef void (*ReadPageMem)(UINT32 Dst, UINT16 no_bytes, BYTE *read_data);		// Ends with 0
typedef BYTE (*WritePageMem)(UINT32 WriteAddr, UINT16 len, BYTE *DataToStore);	// Length has to be specified
typedef void (*WriteBytMemory)(UINT32 WriteAddr, BYTE Data);					// Length has to be specified
typedef BYTE (*ReadBytMemory)(UINT32 WriteAddr);                                // Length has to be specified
/*******************************************************************************
 *                         CONSTANTS 
 ******************************************************************************/
enum{C_PeriodicRecord = 0, C_DayRecord, C_TfRecord, C_AlarmRecord, C_HealthStatus, C_OutputStatus, C_ResponseFrmServer, C_OperationalStatus};

#define C_ReadbitCondn    1

typedef struct{
    UINT32 SaveAddr, ReadAddr, StartAddr, EndAddr, TotNumOfRecords, TotRecProcessed;
    UINT16 RecSize;
    BYTE ReadbyteLoc, Readbit, BlockToSend, RecNavigated;
}RECORD_VARIABLES;

typedef struct{
    UINT32 SaveAddr, StartAddr, EndAddr;
    UINT16 RecSize;
}TF_RECORD_VARIABLES;

typedef union{
    BYTE Val;
    struct{
        BYTE RecSavePtrCrossed   :   1;
    }bits;
}BUFFER_STATUS;

typedef struct{
    WritePageMem        WritePage_Ptr;
    ReadPageMem         ReadPage_Ptr;
    WriteBytMemory      WriteByte_Ptr;
    ReadBytMemory       ReadByte_Ptr;
    BUFFER_STATUS       *Status;
}BUFFER_CREDENTIALS;

/*******************************************************************************
 *                         FUNCTION DECLARATION 
 ******************************************************************************/
void Init_BufferStack(BUFFER_CREDENTIALS *BufCredentials);
BYTE InitRecPointers(BYTE TypeOfRec, RECORD_VARIABLES *RecPtrs, TF_RECORD_VARIABLES *TfRecPtr, BYTE *Logbuffer);
BYTE SaveRecord(BYTE TypeOfRec, RECORD_VARIABLES *RecPtrs, TF_RECORD_VARIABLES *TfRec, BYTE *Logbuffer);
BYTE GetStoredData(RECORD_VARIABLES *CurrRec, BYTE *TempBuff);
BYTE AckBlock(RECORD_VARIABLES *CurrRec);
BYTE CheckRecordisValid(UINT32 Address, BYTE *LoadrecBuff, RECORD_VARIABLES *CurrRec);
#endif	/* BUFFERHANDLER_H */

