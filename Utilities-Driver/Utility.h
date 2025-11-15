/* 
 * File:   Utility.h
 * Author: Anusudhan K
 *
 * Created on March 5, 2018, 2:17 PM
 */

#ifndef UTILITY_H
#define	UTILITY_H
/*******************************************************************************
 *                         INCLUDE
 ******************************************************************************/
#include <xc.h>
#include "../GenericTypeDefs.h"
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "../UART-Driver/UART.h"
/*******************************************************************************
 *                   Global CONSTANTS 
 ******************************************************************************/
typedef const char* C_Ch;

#define CLEAR       0
#define SET         1
#define OUTPUT      0
#define INPUT       1
#define LOW         0
#define HIGH        1
#define OFF         0
#define ON          1
#define SUCCESS     1
#define FAIL        0

typedef struct{
    BYTE Seconds, Minutes, Hours, Date, Month, Year;
}DateTimeStruct;
/*******************************************************************************
 *                         Binary string search 
 ******************************************************************************/
BYTE    CheckStringasBinarySearch(BYTE *RcvDataBuffer, UINT16 RcvBufferlen, C_Ch StrngSearch, BYTE **StrPtr);
/*******************************************************************************
 *                         Packetization Routines
 ******************************************************************************/
void    Serialize16Bit(BYTE *Ptr, UINT16 Value);
void    Serialize16BitMSB(BYTE *Ptr, UINT16 Value);
void    Serialize32Bit(BYTE *Ptr, UINT32 Value);
void    Serialize32BitMSB(BYTE *Ptr, UINT32 Value);
void    Serialize32BitFloatMSB(BYTE *Ptr, BYTE *Value);
void    DeSerialize16Bit(BYTE *Ptr, UINT16 *Value);
void    DeSerialize32Bit(BYTE *Ptr, UINT32 *Value);
void    Serialize32BitFloat(BYTE *Ptr, BYTE *Value);
void    Deserialize32bitFloat(BYTE *Ptr, BYTE *value);
void Serialize64BitDouble(BYTE *SourcePtr, BYTE *DestPtr);
void Serialize64BitDoubleMSB(BYTE *SourcePtr, BYTE *DestPtr);
/*******************************************************************************
 *                         Bit Manipulation ROUTINES
 ******************************************************************************/
void Bit_Set(BYTE *var, BYTE offset);
BYTE    Bit_test(UINT32 var, BYTE var_bit);
void Bit_Clear(BYTE *var, BYTE offset);
/*******************************************************************************
 *                         CRC ROUTINE
 ******************************************************************************/
UINT16  CalcCRC(BYTE *Logbuffer, BYTE MsgLen);
UINT32 CalcCRC32(BYTE *buf, UINT16 len);
/*******************************************************************************
 *                          Serial Flash Configuration
 ******************************************************************************/
void CE_High();
void CE_Low();

UINT32 MakeDate32(DateTimeStruct *DT);
void ReturnDate32(UINT32 DATE32, DateTimeStruct *DT);

BYTE ParseTimeFromServer(BYTE *ReadPtr, DateTimeStruct *date_time);

#endif	/* UTILITY_H */

