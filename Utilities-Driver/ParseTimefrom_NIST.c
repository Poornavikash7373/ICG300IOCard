#include "Utility.h"


BYTE ParseTimeFromServer(BYTE *ReadPtr, DateTimeStruct *date_time)
{
//    char BUff[4];
    BYTE Hour = 0, Minute = 0, Second = 0, Year = 0, Month = 0, Date = 0, Temp = 0, i, k;
    BYTE Arr[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    i = 0;
    while(i < 6){
        if((i != 3) && (i != 4)){
            ReadPtr[2] = '\0';
            Temp = atoi((C_Ch)ReadPtr); k = 0;
        }
        else{
            ReadPtr[2] = '\0';
            Hour = atoi((C_Ch)ReadPtr);
            ReadPtr += 3; ReadPtr[2] = '\0';
            Minute = atoi((C_Ch)ReadPtr);
            k = 1;
        }
        ReadPtr += 3;
        if(!i) Year = Temp;
        else if(i == 1)Month = Temp;
        else if(i == 2)Date = Temp;
        else if(i == 5)Second = Temp;
        if(!k)i++;
        else i = i+2;
    }
    Minute += 30; Hour += 5; 
    if(Minute > 59)Hour++; Minute %= 60;
    if(Hour > 23)Date++; Hour %= 24;
    if(Date > Arr[Month]){ Month++; Date = 1; }
    if(Month > 12){ Year++; Month = 1; }
    i = 0;
    while(i < 6){
        if(i == 0)Temp = Year;
        else if(i == 1)Temp = Month;
        else if(i == 2)Temp = Date;
        else if(i == 3)Temp = Hour;
        else if(i == 4)Temp = Minute;
        else if(i == 5)Temp = Second;
//        BUff[0] = Temp / 10;
 //       BUff[1] = Temp % 10;
 //       Temp = BUff[0] << 4;
//        Temp |= BUff[1];
        if(i == 0)date_time->Year = Temp;
        else if(i == 1)date_time->Month = Temp;
        else if(i == 2)date_time->Date = Temp;
        else if(i == 3)date_time->Hours = Temp;
        else if(i == 4)date_time->Minutes = Temp;
        else if(i == 5)date_time->Seconds = Temp;
        i++;
    }
    
    return SUCCESS;
}
