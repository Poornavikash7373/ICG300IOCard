/*******************************************************************************
 *                         INCLUDE
 ******************************************************************************/
#include "Utility.h"
/*******************************************************************************
 *                         Bit Manipulation Routines
 ******************************************************************************/

BYTE CheckStringasBinarySearch(BYTE *RcvDataBuffer, UINT16 RcvBufferlen, C_Ch StrngSearch, BYTE **StrPtr)
{
    UINT16 i;
    BYTE j, k;
    
    k = strlen(StrngSearch);
    i = j = 0;
    while(i < RcvBufferlen){
        if(RcvDataBuffer[i] == StrngSearch[j]){
            j++; i++; 
            if(j == k){ 
                *StrPtr = &RcvDataBuffer[i-k];
                return SUCCESS; 
            }
        }else { i++;  j = 0; }
    }
    return CLEAR;
}
