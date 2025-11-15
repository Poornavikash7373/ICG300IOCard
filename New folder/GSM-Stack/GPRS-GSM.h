/* 
 * File:   GPRS-GSM.h
 * Author: Anusudhan K
 *
 * Created on February 5, 2018, 10:30 AM
 */

#ifndef GPRS_GSM_H
#define	GPRS_GSM_H
/*******************************************************************************
 *                          INCLUDE FILES
 ******************************************************************************/
#include "../Utilities-Driver/Utility.h"

/*******************************************************************************
 *                          Structure Declaration
 ******************************************************************************/
//Credentials Memory Allocation 
#define C_GsmRxbuffersize           700
#define C_ServerAddrsize            25
#define C_Accespointnamesize        25

//Return Codes
#define C_NetworkFound              8
#define C_ModemInitSuccess          9
#define C_TimeReceived              10
#define C_TCPConnectionCopened      11
#define C_TCPAlreadyOpened          12
#define C_GPRSClosedSuccessfully    13
#define C_PowerDownSuccessfully     14
#define C_MesgSentSuccessfully      15
#define C_NoUsrMsg                  16
#define C_MesgReadSuccessfully      17
#define C_DataSentSuccessfully      18 
#define C_DataReceivedFrmServer     19


//Not FOr Users
#define C_SearchingSIMNetwork       50
#define C_SearchingGPRSNetwork      51
#define C_StateIPInitial            52

//Error Codes
#define C_NetworkNotFound           100
#define C_ImproperShutDown          101
#define C_ModemFault                102
#define C_MgsSendingError           103
#define C_CMS_ERROR                 104
#define C_CME_ERROR                 105
#define C_ServerDisconnect          106
#define C_TCPConnectionFail         107
//#define C_DatasendingFail           108
//#define C_InsufficientBufferspace   109
#define C_NetworkRegdenied          110


enum{ 
    
ATCmd = 0, ATEchoCmd, ATCPINCmd, ATCREGCmd, ATClockCommand, ATCSQCmd, AtClipCmd,                    /*Modem Initialize Command*/
ATCGREGCmd = 0, ATFGCnTCmd, ATDnsIPCmd, ATCSGPCmd, ATSessionModeCmd, ATConfigTranspModeCmd,         /*Open GPRS Command*/             
ATOpenTcpConnCmd, ATMuxSelectionCmd, ATQueryStatusCmd, ATRegAPPCmd, ATActivateGPRSCmd,              /*Open GPRS Command*/
ATGetLocIPCmd, ATTerminateCmd, ATCloseCmd, ATDeactGPRSCmd,                                          /*Open GPRS Command*/
InitHandler, ModemFaulty,                                                                           /*General Command*/
ATCMGFCmd = 0, ATCMGSCmd, ATCMGRCmd, ATCMGDCmd,                                                     /*SMS COmmands*/
ATQIsendcmd = 0, CheckDataSent                                                                      /*Send Data Via Tcp Command*/
};
enum{TxHandler = 0, RxHandler, TimeOutHandler, WaitingTime};
/*******************************************************************************
 *                          STRUCTURE DECLARATION
 ******************************************************************************/
typedef struct
{
    BYTE Year, Month, Date, Hour, Minute, Second;
}DATE_TIME_REVERSED;

typedef union{
    BYTE Val;
    struct{
        BYTE DomainNameServer   :   1;
        BYTE ServerTimeRequest  :   1;
    }bits;
}USR_CONFIG;

typedef struct{
    BYTE RcvDataBuffer[C_GsmRxbuffersize], *TimeUpdateData;     
    USR_CONFIG UsrConfig;            //Bit 0-IP/DNS, 1-ServerTimeRequest
    UINT16 RcvCount, ModemCallTime;
}MODEM_STACK_CREDENTIALS;
    
typedef struct{
    BYTE ServerAddr[C_ServerAddrsize], AccessPointName[C_Accespointnamesize];
    UINT16 ServerPort;
}OPEN_GPRS_CREDENTIALS;

typedef struct{
    DateTimeStruct DateTime;
    BYTE CSQ;
    UINT16 LocationAreaCode, CellID;
}MODEM_INIT_CREDENTIALS;

typedef struct{
 BYTE Response, State;
 UINT8_VAL StatusFlags;
 UINT32 TimeTaken;
}MODEM_RETURNABLES;

typedef struct{
    BYTE *RxPhoneNumber, *RxSMS, Response;
    UINT32 TimeTaken; 
}READ_MSG;

typedef union
{
    UINT16 Val;
    struct{
        BYTE ModemFault                 :   1;
        BYTE SIMCardNotFound            :   1;
        BYTE SIMNwFail                  :   1;
        BYTE GPRSNwFail                 :   1;
        BYTE UnknwnConnState            :   1;
        BYTE ConnectionFailed           :   1;
        BYTE UnConditionalErr           :   1;
        BYTE IncorrectUsrCredentials    :   1;
        BYTE TimeResponseRecvd          :   1;
        BYTE RegAppSuccess              :   1;
        BYTE GPRSActivated              :   1;
        BYTE CME_Error                  :   1;
        BYTE NwRegDenied                :   1;
        BYTE NwNotRegButSearching       :   1;
    }bits;
}GPRS_GSM_STATUS;

typedef union
{
    UINT8 Val;
    struct{
        BYTE IsDomainNameServer     :   1;
        BYTE OpenGprsComm           :   1;
        BYTE CloseGprsComm          :   1;
        BYTE IsModemError           :   1;
        BYTE AutomaticSIMReg        :   1;
        BYTE ModemInitialization    :   1;
        BYTE CheckConnAlive         :   1;
    }Set;
}GPRS_GSM_SETTINGS;
/*******************************************************************************
 *                          Function Declaration
 ******************************************************************************/
typedef void (*Send_GUART_Text)(BYTE *Ptr);										// Ends with 0
typedef void (*Send_GUART_Data)(BYTE *Ptr, UINT16 Length);						// Length has to be specified++

void    InitGPRS_GSM_Stack(Send_GUART_Text fTxPtr, Send_GUART_Data fDatPtr, MODEM_STACK_CREDENTIALS *Stckcredentials);
void    ModemInitialization(MODEM_RETURNABLES   *Returnables, MODEM_INIT_CREDENTIALS *MdmInitcredentials);
BYTE    IsConnectionAlive();
void    SwitchToCmdMode();
void    OpenGPRSConnection(BYTE *Processingbuf, MODEM_RETURNABLES    *MdmReturnables, OPEN_GPRS_CREDENTIALS *OpenGprscredentials);
void    CloseGPRSConnection(BYTE *Processingbuf, MODEM_RETURNABLES   *MdmReturnables);
void    ReadSubscriberMsg(BYTE Index, READ_MSG *ReadMsg);
BYTE    SendSubscriberMSg(BYTE *UsrPhneNumber, BYTE *UsrData, UINT32 *TimTaken);
BYTE    MonitorModemResponse(BYTE *IncmngCall, BYTE *SMSIndex);
BYTE    ShutDownModem(BYTE UrgentShut);
BYTE    TransferDataToServer(BYTE *Txbuffer, UINT16 Txlen);
UINT16  RetrieveDataFromServer(BYTE *Retrievebuf);

#endif	/* GPRS_GSM_H */

