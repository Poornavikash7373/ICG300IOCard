/*******************************************************************************
 * FIle Name: GPRS-GSM Library Module                     
 * Date     : 2-Feb-18
 * Author   : Anusudhan K
 * 
 ******************************************************************************/
#include "GPRS-GSM.h"
/*******************************************************************************
 *                          Declarations
 ******************************************************************************/
#define Three_Seconds           3000
#define Five_Seconds            5000
#define Ninety_seconds          90000
#define Thirty_Five_Seconds     35000

static BYTE                     GSMMainState, GPRSMainState, SMSMainState, GSMSubstate, GPRSSubstate;
static BYTE                     SMSSubstate, ShutDownState, GsmTxState, CmdRetries, CmdRespTimer, CmdRespTimeOut, TimeTaken;

static MODEM_STACK_CREDENTIALS  *MdmStackcredentials;

static GPRS_GSM_SETTINGS        CommSettings;
static GPRS_GSM_STATUS          MdmStatus;

static Send_GUART_Text          Fun_UART_Text;
static Send_GUART_Data          Fun_UART_Data;
/*******************************************************************************
 *                          Function Declaration
 ******************************************************************************/
static void     HandleGPRSConnection(BYTE *Processingbuf, MODEM_RETURNABLES *MdmReturnables, OPEN_GPRS_CREDENTIALS *OpenGprscredentials);
static void     InitModem(MODEM_RETURNABLES *Returnables, MODEM_INIT_CREDENTIALS *MdmInitcredentials);
static BYTE     *SendQueryStatusCmd();
static BYTE     *SendTerminateCmd();
static void     UpdateCmdTimeOut(UINT32 CmdTimout);
static void     UpdateMdmInitErrFlag(MODEM_RETURNABLES *Ret);
static void     UpdateGPRSError(MODEM_RETURNABLES *ret);
static void     ClearReceiveBuffer();
static void     CheckUnconditionalError();
static BYTE     CheckSimCard();
static BYTE     CheckNWRegistrationStatus(BYTE NwStatus, MODEM_INIT_CREDENTIALS *MdmInitcredentials);
static BYTE     CheckQueryStatus();
static BYTE     ParseCSQ(MODEM_INIT_CREDENTIALS *MdmInitcredentials);
static BYTE     ParseClock(MODEM_INIT_CREDENTIALS *MdmInitcredentials);
static BYTE     GetTimePtrFromServer();
static BYTE     CheckConnectionClosed(BYTE ConnClose);
static BYTE     IsReadytoSend();
static BYTE     CheckMsgSent();
static BYTE     CheckSubscriberResponse(READ_MSG *ReadMsg);
static BYTE     CheckCallerID(BYTE *CallingNumbr, BYTE *Ptr);
/*******************************************************************************
 *                          Function Definitions
 ******************************************************************************/
void InitGPRS_GSM_Stack(Send_GUART_Text fTxPtr, Send_GUART_Data fDatPtr, MODEM_STACK_CREDENTIALS *Stckcredentials)
{
    Fun_UART_Text = fTxPtr;
    Fun_UART_Data = fDatPtr;
    MdmStackcredentials = Stckcredentials;
    if(!MdmStackcredentials->ModemCallTime)MdmStackcredentials->ModemCallTime = 500;     //Minimum cAll TIme
    CommSettings.Set.ModemInitialization = CLEAR; ShutDownState = TxHandler;
}

void ModemInitialization(MODEM_RETURNABLES *Returnables, MODEM_INIT_CREDENTIALS *MdmInitcredentials)
{
    MdmStackcredentials->RcvDataBuffer[C_GsmRxbuffersize-1] = 0;	
    if(!CommSettings.Set.ModemInitialization){
        CommSettings.Set.ModemInitialization = SET;
        CommSettings.Set.AutomaticSIMReg = CommSettings.Set.CloseGprsComm = CommSettings.Set.OpenGprsComm = CLEAR;
        CommSettings.Set.CheckConnAlive = CLEAR;
        SMSSubstate  = GSMSubstate  = TxHandler;
        GSMMainState = SMSMainState = InitHandler; 
    }
    InitModem(Returnables, MdmInitcredentials);
}

void SwitchToCmdMode()
{
    BYTE *Ptr1;
    
    ClearReceiveBuffer();
    Ptr1 = SendTerminateCmd();
    (*Fun_UART_Text)(Ptr1);
}
/*
BYTE IsConnectionAlive()
{
    char *Ptr1, returnval;
    BYTE *Ptr2;
    
    returnval = 0;
    if(!CommSettings.Set.CheckConnAlive){
        CmdRespTimer = CLEAR; 
        UpdateCmdTimeOut(Three_Seconds);                                                 
        ClearReceiveBuffer();   
        Ptr2 = SendQueryStatusCmd(); (*Fun_UART_Text)(Ptr2);
        CommSettings.Set.CheckConnAlive = 1;
    }
    else{
        MdmStackcredentials->RcvDataBuffer[C_GsmRxbuffersize-1] = 0;        // Safety for strstr function
        if((Ptr1 = strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"STATE:"))){
            if(strstr((C_Ch)Ptr1, (C_Ch)"CONNECT OK")){
                ClearReceiveBuffer();
                (*Fun_UART_Text)((BYTE*)"ATO0\r\n");
                CmdRespTimer = CLEAR;
            }else if(strstr((C_Ch)Ptr1, (C_Ch)"IP INIT")){CommSettings.Set.CheckConnAlive = 0; returnval = C_StateIPInitial;}
            else {CommSettings.Set.CheckConnAlive = 0; returnval = C_ServerDisconnect;}
            
        }
        else if((Ptr1 = strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"CONNECT"))){ 
            CommSettings.Set.CheckConnAlive = 0;
            returnval = C_TCPAlreadyOpened;
        }
        else if((Ptr1 = strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"NO CARR"))){
            CommSettings.Set.CheckConnAlive = 0;
            returnval = C_ServerDisconnect;
        }
    }
    if(CmdRespTimer++ > CmdRespTimeOut){
        CmdRespTimer = CLEAR; CommSettings.Set.CheckConnAlive = 0; returnval = C_ServerDisconnect;
    }
    return returnval;
}
*/
void OpenGPRSConnection(BYTE *Processingbuf, MODEM_RETURNABLES *MdmReturnables, OPEN_GPRS_CREDENTIALS *OpenGprscredentials)
{
    MdmStackcredentials->RcvDataBuffer[C_GsmRxbuffersize-1] = 0;                  // Safety for strstr function
    if(!CommSettings.Set.OpenGprsComm){
        CommSettings.Set.OpenGprsComm = SET;
        GPRSMainState = InitHandler; GPRSSubstate = TxHandler; GsmTxState = ATQIsendcmd;
        CommSettings.Set.CloseGprsComm = CLEAR; 
    }
    HandleGPRSConnection(Processingbuf, MdmReturnables, OpenGprscredentials);
}

void CloseGPRSConnection(BYTE *Processingbuf, MODEM_RETURNABLES *MdmReturnables)
{
    MdmStackcredentials->RcvDataBuffer[C_GsmRxbuffersize-1] = 0;					// Safety for strstr function
    if(!CommSettings.Set.CloseGprsComm){
        CommSettings.Set.OpenGprsComm = CLEAR;
        GPRSMainState = ATTerminateCmd; GPRSSubstate = TxHandler;
        TimeTaken = CmdRespTimer = CLEAR;
        CommSettings.Set.CloseGprsComm = SET;
    }
    HandleGPRSConnection(Processingbuf, MdmReturnables, 0);
}
/*******************************************************************************
                                COMMON ROUTINE
 ******************************************************************************/
static void ClearReceiveBuffer()
{
    memset(MdmStackcredentials->RcvDataBuffer, 0, C_GsmRxbuffersize-1); MdmStackcredentials->RcvCount = CLEAR;
}

static void UpdateCmdTimeOut(UINT32 CmTimout)
{
    CmdRespTimeOut = (BYTE)((UINT32)CmTimout / (UINT32)MdmStackcredentials->ModemCallTime);
}

static BYTE *SendTerminateCmd()
{
    return (BYTE*)"+++";
}

static BYTE *SendQueryStatusCmd()
{
    return (BYTE*)"AT+QISTAT\r\n";
}
/*******************************************************************************
                                PARSING ROUTINE
 ******************************************************************************/
/* Function CheckOkResponse() */
static BYTE CheckOkResponse()
{
	if(strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"OK\r\n"))return SUCCESS;
	return CLEAR;
}
/* End Function CheckOkResponse() */

static BYTE CheckSimCard()
{
    char *DPtr;
    
    if((DPtr = strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"+CPIN: READY"))){
        if(strstr((C_Ch)DPtr, (C_Ch)"OK\r\n"))return SUCCESS;
    }else if(strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"CME ERR"))return C_CME_ERROR;
	return CLEAR;
}

static BYTE CheckNWRegistrationStatus(BYTE NwStatus, MODEM_INIT_CREDENTIALS *MdmInitcredentials)
{
    char *Ptr;
    BYTE *QPtr, DataPos, T8, Buff[5];
    UINT32 T32;
    
    if(CommSettings.Set.AutomaticSIMReg){
        if(!NwStatus) DataPos = 9;
        else DataPos = 10; 
    }
    else return CheckOkResponse();
    
    if(!NwStatus) QPtr = (BYTE*)"+CREG:"; 
    else QPtr = (BYTE*)"+CGREG:";
    
    if((Ptr = strstr((C_Ch) MdmStackcredentials->RcvDataBuffer, (C_Ch)QPtr ))){
        if(strstr((C_Ch)Ptr, (C_Ch)"OK")){
            Ptr += DataPos;
            T8 = *Ptr;
            if((0x31 == T8) || (0x35 == T8)){       //1 and 5
                if(!NwStatus){
                    Ptr += 3;
                    Buff[0] = *Ptr++;
                    Buff[1] = *Ptr++;
                    Buff[2] = *Ptr++;
                    Buff[3] = *Ptr;
                    Buff[4] = '\0';
                    T32 = atol((C_Ch)Buff);
                    MdmInitcredentials->LocationAreaCode = atoi((C_Ch)Buff);

                    Ptr += 4;
                    Buff[0] = *Ptr++;
                    Buff[1] = *Ptr++;
                    Buff[2] = *Ptr++;
                    Buff[3] = *Ptr;
                    Buff[4] = '\0';
                    MdmInitcredentials->CellID = atoi((C_Ch)Buff);
                }
                return C_NetworkFound;
            }
            else if(T8 == 0x32){ MdmStatus.bits.NwNotRegButSearching = SET; return C_NetworkNotFound; }
            else if(T8 == 0x33) return C_NetworkRegdenied;
        }
    }else if(strstr((C_Ch) MdmStackcredentials->RcvDataBuffer, (C_Ch)"CME ERR" ))return C_CME_ERROR;
    return CLEAR;
}

static BYTE CheckQueryStatus()
{
    char *RPtr;
    BYTE i, *SPtr[4], TPtr[4];
    
    if((RPtr = strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"STATE:"))){
        SPtr[0] = (BYTE*)"INITIAL";         TPtr[0] = ATRegAPPCmd;
        SPtr[1] = (BYTE*)"START";           TPtr[1] = ATActivateGPRSCmd;
        SPtr[2] = (BYTE*)"GPRSACT";         TPtr[2] = ATGetLocIPCmd;     //ATGetLocIPCmd
        SPtr[3] = (BYTE*)"STATUS";          TPtr[3] = ATOpenTcpConnCmd;
        
        i = 0; 
        while(i <= 3){
            if(strstr((C_Ch)RPtr, (C_Ch)SPtr[i])){
                return TPtr[i];
            }
            i++;
        } 
        GPRSSubstate = TxHandler; MdmStatus.bits.UnknwnConnState = SET;
        return ATDeactGPRSCmd;                                                  //Unknown Error //So Restart the Module
    }
    return CLEAR;
}

static BYTE ParseCSQ(MODEM_INIT_CREDENTIALS *MdmInitcredentials)
{
    char *RPtr, Buf[3];
    
    if((RPtr = strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"CSQ:"))){
        if(strstr((C_Ch)RPtr, (C_Ch)"OK")){
            RPtr += 5;
            Buf[0] = *RPtr++;
            Buf[1] = *RPtr++;
            Buf[2] = '\0';
            MdmInitcredentials->CSQ = atol((C_Ch)Buf);                                    //Signal Strength
            return SUCCESS;
        }
    }
    return CLEAR;
}

static BYTE ParseClock(MODEM_INIT_CREDENTIALS *MdmInitcredentials)
{
    char *RPtr; 
    BYTE Buff[3], i, *DBuf;
    DATE_TIME_REVERSED Date_Time_Reversed;
    
    if((RPtr = strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"+CCLK:"))){
        if(strstr((C_Ch)RPtr, (C_Ch)"OK")){
            RPtr += 8;
            DBuf = &Date_Time_Reversed.Year;
            
            i = 0;
            while(i < 6){
                Buff[0] = *RPtr++;
                Buff[1] = *RPtr;
                Buff[2] = '\0';
                DBuf[i++] = atol((C_Ch)Buff);
                RPtr += 2;
            }
            MdmInitcredentials->DateTime.Year   = Date_Time_Reversed.Year;
            MdmInitcredentials->DateTime.Month  = Date_Time_Reversed.Month;
            MdmInitcredentials->DateTime.Date   = Date_Time_Reversed.Date;
            MdmInitcredentials->DateTime.Hours  = Date_Time_Reversed.Hour;
            MdmInitcredentials->DateTime.Minutes = Date_Time_Reversed.Minute;
            MdmInitcredentials->DateTime.Seconds = Date_Time_Reversed.Second;
            
            
            return C_TimeReceived;
        }
    }
    return CLEAR;
}

static BYTE CheckTCPConnection()
{
    BYTE *SPtr[3], i, RPtr[3];
    
    SPtr[0] = (BYTE*)"CONNECT\r\n";                 RPtr[0] = C_TCPConnectionCopened;
    SPtr[1] = (BYTE*)"ALREADY CONNECT";             RPtr[1] = C_TCPAlreadyOpened;
    SPtr[2] = (BYTE*)"CONNECT FAIL";                RPtr[2] = C_TCPConnectionFail;
    
    i = 0;
    while(i <= 2){
        if(strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)SPtr[i])){
            return RPtr[i];
        }
        i++;
    }
    return CLEAR;
}

static BYTE CheckConnectionClosed(BYTE ConnClose)
{
    BYTE *Ptr;
    
    if(!ConnClose)  Ptr = (BYTE*)"DEACT OK";
    else if(ConnClose == 1) Ptr = (BYTE*)"CLOSE OK";
    else Ptr = (BYTE*)"POWER DOWN";
    
    if(strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)Ptr)){
        return SUCCESS;
    }
    return CLEAR;
}

static void CheckUnconditionalError()
{
    if(strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"ERROR")){
        MdmStatus.bits.UnConditionalErr = SET;
        if(GPRSMainState == ATOpenTcpConnCmd) MdmStatus.bits.IncorrectUsrCredentials = SET; 
        GPRSSubstate = GSMSubstate = ModemFaulty;
    }
    else MdmStatus.bits.UnConditionalErr = CLEAR;
}
/*******************************************************************************
                            MODEM INITIALIZATION
 ******************************************************************************/
static void InitModem(MODEM_RETURNABLES *Returnables, MODEM_INIT_CREDENTIALS *MdmInitcredentials)
{
    BYTE MResp, ReturnVal, *SendPtr, SendCmd;
    
    CheckUnconditionalError();                                                  //Error - Unknown
    ReturnVal = MResp = SendCmd = 0;
    switch(GSMMainState){
        
        case InitHandler:
            MdmStatus.Val = CmdRespTimer = TimeTaken = CmdRetries = CLEAR;
            UpdateCmdTimeOut(Three_Seconds); GSMMainState = ATCmd; GSMSubstate = TxHandler;
        
        case ATCmd: 
            if(GSMSubstate == TxHandler){ SendPtr = (BYTE*)"AT\r\n"; SendCmd = SET; break;}
            else if(GSMSubstate == RxHandler){                                  //Rx Handler
                if(CheckOkResponse()){
                    GSMMainState = ATEchoCmd; GSMSubstate = TxHandler;
                    CmdRespTimer = CmdRetries  = CLEAR;
                }
                else break;
            }
            else{                                                               //TimeOut Handler
                if(++CmdRetries > 5){ GSMSubstate = ModemFaulty; MdmStatus.bits.ModemFault = SET;}
                else { GSMSubstate = TxHandler; CmdRespTimer = CLEAR; }
                break;
            }
            
        case ATEchoCmd:
            if(GSMSubstate == TxHandler){ SendPtr = (BYTE*)"ATE0\r\n"; SendCmd = SET; break; }
            else if(GSMSubstate == RxHandler){
                if(CheckOkResponse()){
                    GSMMainState = ATCPINCmd; GSMSubstate = TxHandler;
                    CmdRespTimer = CmdRetries =  CLEAR;
                }else break; 
            }
            else{
                if(++CmdRetries > 1) GSMSubstate = ModemFaulty; 
                else { GSMSubstate = TxHandler; CmdRespTimer = CLEAR; }
                break; 
            }
            
        case ATCPINCmd:
            if(GSMSubstate == TxHandler){ SendPtr = (BYTE*)"AT+CPIN?\r\n"; SendCmd = SET; UpdateCmdTimeOut(Five_Seconds); break; }
            else if(GSMSubstate == RxHandler){
                MResp = CheckSimCard();
                if(MResp == SUCCESS){
                    GSMMainState = ATCREGCmd; GSMSubstate = TxHandler;
                    CmdRespTimer = CmdRetries = CLEAR; 
                }else if(MResp == C_CME_ERROR){MdmStatus.bits.SIMCardNotFound = SET; GSMSubstate = ModemFaulty; break;}
                else break; 
            }
            else{
                if(++CmdRetries > 1){ MdmStatus.bits.SIMCardNotFound = SET; GSMSubstate = ModemFaulty; }
                else { GSMSubstate = TxHandler; CmdRespTimer = CLEAR; }
                break; 
            }
            
        case ATCREGCmd:
            if(GSMSubstate == TxHandler){ 
                if(CommSettings.Set.AutomaticSIMReg){ SendPtr = (BYTE*)"AT+CREG?\r\n"; UpdateCmdTimeOut(Five_Seconds);}
                else { SendPtr = (BYTE*)"AT+CREG=1\r\n"; UpdateCmdTimeOut(Five_Seconds);}
                 SendCmd = SET; break; 
            }
            else if(GSMSubstate == RxHandler){
                MResp = CheckNWRegistrationStatus(0, MdmInitcredentials);
                if(MResp == C_NetworkFound){
                    GSMMainState = ATClockCommand; GSMSubstate = TxHandler; ReturnVal = C_NetworkFound;
                    CmdRespTimer = CmdRetries = CLEAR;  CommSettings.Set.AutomaticSIMReg = 0;
                }
                else if(MResp == C_CME_ERROR){
                    GSMSubstate = ModemFaulty; MdmStatus.bits.CME_Error = SET;
                }
                else if(MResp == SUCCESS){
                    CommSettings.Set.AutomaticSIMReg = 1; CmdRespTimer = 0; GSMSubstate = TxHandler; break; 
                }
                else if(MResp == C_NetworkRegdenied){
                    GSMSubstate = ModemFaulty; MdmStatus.bits.NwRegDenied = SET;
                }
                
                else break; 
            }   
            else{
                if(++CmdRetries >= 20){ MdmStatus.bits.SIMNwFail = SET; GSMSubstate = ModemFaulty; }
                else{
                    //CommSettings.Set.AutomaticSIMReg = SET;
                    GSMSubstate = TxHandler; ReturnVal = C_SearchingSIMNetwork; CmdRespTimer = CLEAR;
                }
                break; 
            }
            
        case ATClockCommand:
            if(GSMSubstate == TxHandler){ 
                SendPtr = (BYTE*)"AT+CCLK?\r\n"; SendCmd = SET; UpdateCmdTimeOut(Three_Seconds); break; 
            }
            else if(GSMSubstate == RxHandler){
                if(ParseClock(MdmInitcredentials)){
                    GSMMainState = ATCSQCmd; GSMSubstate = TxHandler;
                    CmdRespTimer = CmdRetries = CLEAR; ReturnVal = C_TimeReceived;
                }else break; 
            }   
            else{
                if(++CmdRetries > 2){GSMSubstate = ModemFaulty; }
                else { GSMSubstate = TxHandler;  CmdRespTimer = CLEAR; }
                break; 
            }
            
            
        case ATCSQCmd:
            if(GSMSubstate == TxHandler){ SendPtr = (BYTE*)"AT+CSQ\r\n"; SendCmd = SET; break; } 
            else if(GSMSubstate == RxHandler){
                if(ParseCSQ(MdmInitcredentials)){
                    GSMMainState = AtClipCmd; GSMSubstate = TxHandler;                              
                    CmdRespTimer = CmdRetries = CLEAR; 
                }else break;                    
            }   
            else{
                if(++CmdRetries > 1){GSMSubstate = ModemFaulty; }
                else { GSMSubstate = TxHandler; CmdRespTimer = CLEAR; }
                break; 
            }
            
        case AtClipCmd:
            if(GSMSubstate == TxHandler){ SendPtr = (BYTE*)"AT+CLIP=1\r\n"; SendCmd = SET; break; } 
            else if(GSMSubstate == RxHandler){
                if(CheckOkResponse()){
                    CmdRespTimer = CmdRetries = CLEAR; ReturnVal = C_ModemInitSuccess;
                    CommSettings.Set.ModemInitialization = CLEAR;
                }
                else break;                    
            }   
            else{
                if(++CmdRetries > 1){GSMSubstate = ModemFaulty; }
                else { GSMSubstate = TxHandler; CmdRespTimer = CLEAR; }
                break; 
            }
            
        default:
            GSMMainState = GPRSMainState = InitHandler;
            break;
    }
    
    if(SendCmd){ 
        ClearReceiveBuffer(); (*Fun_UART_Text)((BYTE*)SendPtr); GSMSubstate = RxHandler; CmdRespTimer = CLEAR;
    }
    Returnables->State = GSMMainState;
    if(GSMSubstate == ModemFaulty){
        GSMMainState = InitHandler; ReturnVal = C_ModemFault; CommSettings.Set.ModemInitialization = CLEAR;
    }
    if(CmdRespTimer++ > CmdRespTimeOut){
        CmdRespTimer = CLEAR; GSMSubstate = TimeOutHandler;
    }
    
    UpdateMdmInitErrFlag(Returnables);
    Returnables->Response = ReturnVal;
}

static void UpdateMdmInitErrFlag(MODEM_RETURNABLES *Ret)
{
    Ret->StatusFlags.bits.b0 =  MdmStatus.bits.ModemFault;
    Ret->StatusFlags.bits.b1 =  MdmStatus.bits.SIMCardNotFound;
    Ret->StatusFlags.bits.b2 =  MdmStatus.bits.SIMNwFail;
    Ret->StatusFlags.bits.b3 =  MdmStatus.bits.CME_Error;
    Ret->StatusFlags.bits.b4 =  MdmStatus.bits.UnConditionalErr;
    Ret->StatusFlags.bits.b5 =  MdmStatus.bits.NwRegDenied;
    Ret->StatusFlags.bits.b6 =  MdmStatus.bits.NwNotRegButSearching;
    Ret->TimeTaken = ++TimeTaken;
}
/*******************************************************************************
                            GPRS ROUTINE
 ******************************************************************************/
static void HandleGPRSConnection(BYTE *Processingbuf, MODEM_RETURNABLES *MdmReturnables, OPEN_GPRS_CREDENTIALS *OpenGprscredentials)
{
    BYTE MResp, ReturnVal, *SendPtr = 0, Temp8, SendCmd;
    
    MResp = SendCmd = ReturnVal = CLEAR; 
    CheckUnconditionalError();              //Error - Unknown
    switch(GPRSMainState){
        case InitHandler:
            MdmStatus.Val = CLEAR; CmdRespTimer = CLEAR; TimeTaken = 0;
            CmdRetries = CLEAR; 
            UpdateCmdTimeOut(Three_Seconds); GPRSMainState = ATCGREGCmd; GPRSSubstate = TxHandler;
            
        case ATCGREGCmd:
            if(GPRSSubstate == TxHandler){ 
                if(CommSettings.Set.AutomaticSIMReg){
                    SendPtr = (BYTE*)"AT+CGREG?\r\n";
                }else SendPtr = (BYTE*)"AT+CGREG=2\r\n";
                SendCmd = SET; 
                break;
            }
            else if(GPRSSubstate == RxHandler){
                MResp = CheckNWRegistrationStatus(1, 0);
                if(MResp == C_NetworkFound){        //Check whether Registration is Successful
                    GPRSMainState = ATFGCnTCmd; GPRSSubstate = TxHandler;
                    CmdRespTimer = CLEAR; CmdRetries = CLEAR; 
                }
                else if(MResp == SUCCESS){          //FOrce Registration Successfully
                    CmdRespTimer = 0; CommSettings.Set.AutomaticSIMReg = 1; GPRSSubstate = TxHandler;
                    break;
                }else break;
            }
            else{
                if(++CmdRetries >= 2){ MdmStatus.bits.GPRSNwFail = SET; GPRSSubstate = ModemFaulty; }
                else{
                    //CommSettings.Set.AutomaticSIMReg = SET;
                    GPRSSubstate = TxHandler; ReturnVal = C_SearchingGPRSNetwork; CmdRespTimer = CLEAR;
                }
                break;
            }
            
        case ATFGCnTCmd:
            if(GPRSSubstate == TxHandler){ SendPtr = (BYTE*)"AT+QIFGCNT=0\r\n"; SendCmd = SET; break; }
            else if(GPRSSubstate == RxHandler){
                if(CheckOkResponse()){
                    GPRSMainState = ATDnsIPCmd; GPRSSubstate = TxHandler;
                    CmdRespTimer = CLEAR; CmdRetries = CLEAR; 
                }else break;
            }
            else{
                if(++CmdRetries > 2){ GPRSSubstate = ModemFaulty; }
                else { GPRSSubstate = TxHandler; CmdRespTimer = CLEAR; }
                break;
            }
            
            
        case ATDnsIPCmd:
            if(GPRSSubstate == TxHandler){
                if(!MdmStackcredentials->UsrConfig.bits.DomainNameServer)Temp8 = 0;
                else Temp8 = 1;
                sprintf((char*)Processingbuf, (C_Ch)"AT+QIDNSIP=%d\r\n", Temp8); SendPtr = Processingbuf; SendCmd = SET; 
                break;
            }
            else if(GPRSSubstate == RxHandler){
                if(CheckOkResponse()){
                    GPRSMainState = ATCSGPCmd; GPRSSubstate = TxHandler;
                    CmdRespTimer = CLEAR; CmdRetries = CLEAR; 
                }else break;
            }
            else{
                if(++CmdRetries > 2){ GPRSSubstate = ModemFaulty; }
                else { GPRSSubstate = TxHandler; CmdRespTimer = CLEAR; }
                break;
            }
            
        case ATCSGPCmd:
            if(GPRSSubstate == TxHandler){
                sprintf((char*)Processingbuf, (C_Ch)"AT+QICSGP=1,\"%s\"\r\n", OpenGprscredentials->AccessPointName); 
                SendPtr = Processingbuf; SendCmd = SET;
                break;
            }
            else if(GPRSSubstate == RxHandler){
                if(CheckOkResponse()){
                    GPRSMainState = ATSessionModeCmd; GPRSSubstate = TxHandler;
                    CmdRespTimer = CLEAR; CmdRetries = CLEAR; 
                }else break;
            }
            else{
                if(++CmdRetries > 2){ GPRSSubstate = ModemFaulty; }
                else { GPRSSubstate = TxHandler; CmdRespTimer = CLEAR; }
                break;
            }
            
        case ATSessionModeCmd:
            if(GPRSSubstate == TxHandler){ SendPtr = (BYTE*)"AT+QIMODE=1\r\n"; SendCmd = SET; break;}
            else if(GPRSSubstate == RxHandler){
                if(CheckOkResponse()){
                    GPRSMainState = ATConfigTranspModeCmd; GPRSSubstate = TxHandler;
                    CmdRespTimer = CmdRetries = CLEAR; 
                }else break;
            }
            else{
                if(++CmdRetries > 2){ GPRSSubstate = ModemFaulty; }
                else { GPRSSubstate = TxHandler; CmdRespTimer = CLEAR; }
                break;
            }
            break;
            
        case ATConfigTranspModeCmd:
            if(GPRSSubstate == TxHandler){ SendPtr = (BYTE*)"AT+QITCFG=3,5,1024,1\r\n"; SendCmd = SET; break; }
            else if(GPRSSubstate == RxHandler){
                if(CheckOkResponse()){
                    GPRSMainState = ATMuxSelectionCmd; GPRSSubstate = TxHandler;
                    CmdRespTimer = CmdRetries = CLEAR; 
                }else break;
            }
            else{
                if(++CmdRetries > 2){ GPRSSubstate = ModemFaulty; }
                else { GPRSSubstate = TxHandler; CmdRespTimer = CLEAR; }
                break;
            }
            
        case ATMuxSelectionCmd:
            if(GPRSSubstate == TxHandler){ SendPtr = (BYTE*)"AT+QIMUX=0\r\n"; SendCmd = SET; break; }
            else if(GPRSSubstate == RxHandler){
                if(CheckOkResponse()){
                    GPRSMainState = ATQueryStatusCmd; GPRSSubstate = TxHandler;
                    CmdRespTimer = CmdRetries = CLEAR; 
                }else break;
            }
            else{
                if(++CmdRetries > 2){ GPRSSubstate = ModemFaulty; }
                else { GPRSSubstate = TxHandler; CmdRespTimer = CLEAR; }
                break;
            }
        
        case ATQueryStatusCmd:
            if(GPRSSubstate == TxHandler){ SendPtr = SendQueryStatusCmd(); SendCmd = SET; }
            else if(GPRSSubstate == RxHandler){
                if(CheckOkResponse()){
                    MResp = CheckQueryStatus();
                    if(MResp){
                        GPRSMainState = MResp; GPRSSubstate = TxHandler;
                        CmdRespTimer = CmdRetries = CLEAR; 
                    }
                }
            }
            else{
                if(++CmdRetries > 2){  GPRSSubstate = ModemFaulty; }
                else { GPRSSubstate = TxHandler; CmdRespTimer = CLEAR; }
                
            }
            break;
            
        case ATRegAPPCmd:
            if(GPRSSubstate == TxHandler){ SendPtr = (BYTE*)"AT+QIREGAPP\r\n"; SendCmd = SET; }
            else if(GPRSSubstate == RxHandler){
                if(CheckOkResponse()){
                    GPRSMainState = ATQueryStatusCmd; GPRSSubstate = TxHandler;
                    CmdRespTimer = CmdRetries = CLEAR; MdmStatus.bits.RegAppSuccess = SET;
                }
            }
            else{
                if(++CmdRetries > 2){ GPRSSubstate = ModemFaulty; }
                else { GPRSSubstate = TxHandler; CmdRespTimer = CLEAR; }
            }
            break;
            
        case ATActivateGPRSCmd:
            if(GPRSSubstate == TxHandler){ 
                SendPtr = (BYTE*)"AT+QIACT\r\n"; SendCmd = SET; 
                UpdateCmdTimeOut(Ninety_seconds); 
            }
            else if(GPRSSubstate == RxHandler){
                if(CheckOkResponse()){
                    GPRSMainState = ATQueryStatusCmd; GPRSSubstate = TxHandler;
                    CmdRespTimer = CmdRetries = CLEAR; MdmStatus.bits.GPRSActivated = SET;
                }
            }
            else{
                if(++CmdRetries > 2){ GPRSSubstate = ModemFaulty; }
                else { GPRSSubstate = TxHandler; CmdRespTimer = CLEAR; }
            }
            break;
            
        case ATGetLocIPCmd:
            if(GPRSSubstate == TxHandler){
                SendPtr = (BYTE*)"AT+QILOCIP\r\n"; SendCmd = SET; UpdateCmdTimeOut(Three_Seconds);
            }
            else if(GPRSSubstate == RxHandler){
                if(MdmStackcredentials->RcvCount >= 14) MResp = 1;
                else if(CmdRespTimer++ > CmdRespTimeOut) MResp = 1; 
                if(MResp){
                    GPRSMainState = ATQueryStatusCmd; GPRSSubstate = TxHandler;
                    CmdRespTimer = CmdRetries = CLEAR; 
                }
            }
            else{
                if(++CmdRetries > 2){ GPRSSubstate = ModemFaulty; }
                else { GPRSSubstate = TxHandler; CmdRespTimer = CLEAR; }
            }
            break;
            
        case ATOpenTcpConnCmd:
            if(GPRSSubstate == TxHandler){
                sprintf((char*)Processingbuf, (C_Ch)"AT+QIOPEN=\"TCP\",\"%s\",%u\r\n", OpenGprscredentials->ServerAddr, OpenGprscredentials->ServerPort);
                SendCmd = SET; SendPtr = Processingbuf;
                UpdateCmdTimeOut(Ninety_seconds); 
            }
            else if(GPRSSubstate == RxHandler){
                MResp = CheckTCPConnection();                                   
                if(MResp){
                    if(MResp == C_TCPConnectionCopened){
                        if(MdmStackcredentials->UsrConfig.bits.ServerTimeRequest){
                            GPRSSubstate = WaitingTime; UpdateCmdTimeOut(Five_Seconds);
                        }else MResp = SUCCESS; 
                    }
                    else if(MResp == C_TCPConnectionFail){
                        GPRSSubstate = ModemFaulty;  MdmStatus.bits.ConnectionFailed = SET; 
                    }
                    else if(MResp == C_TCPAlreadyOpened){ReturnVal = C_TCPAlreadyOpened; }
                    CmdRespTimer = CLEAR;
                }
            }
            else if(GPRSSubstate == WaitingTime){
                if(GetTimePtrFromServer())MResp = SUCCESS;
                else if(++CmdRespTimer >= CmdRespTimeOut) MResp = SUCCESS; 
            }
            else{
                if(++CmdRetries > 1){ GPRSSubstate = ModemFaulty; }
                else { GPRSSubstate = TxHandler; CmdRespTimer = 0; }
            }
            if(MResp == SUCCESS){
                ReturnVal = C_TCPConnectionCopened; CmdRespTimer = 0; CmdRetries = CLEAR;
                GPRSMainState = ATTerminateCmd; GPRSSubstate = TxHandler; CommSettings.Set.OpenGprsComm = CLEAR;
            }
            break;
            
        case ATTerminateCmd:
            if(GPRSSubstate == TxHandler){
                CmdRetries = CLEAR; 
                SendPtr = SendTerminateCmd();
                SendCmd = SET; UpdateCmdTimeOut(Three_Seconds);
                break;
            }
            else if(GPRSSubstate == RxHandler){
                MResp = CheckOkResponse();                               //TEST
                if(!MResp)break;
            }
            else MResp = 1; 
            if(MResp){
                GPRSMainState = ATCloseCmd; GPRSSubstate = TxHandler; CmdRespTimer = CLEAR; 
            }else break;
            
        case ATCloseCmd:
            if(GPRSSubstate == TxHandler){ 
                SendPtr = (BYTE*)"AT+QICLOSE\r\n"; SendCmd = SET; break;
            }
            else if(GPRSSubstate == RxHandler){
                if(CheckConnectionClosed(1)){
                    GPRSMainState = ATDeactGPRSCmd; GPRSSubstate = TxHandler; CmdRespTimer = CmdRetries = CLEAR; 
                }else break;
            }
            else{
                if(++CmdRetries > 2){ GPRSSubstate = ModemFaulty; }
                else { GPRSSubstate = TxHandler; CmdRespTimer = 0; }
                break;
            }
            
            
        case ATDeactGPRSCmd:
            if(GPRSSubstate == TxHandler){
                SendPtr = (BYTE*)"AT+QIDEACT\r\n"; SendCmd = SET; UpdateCmdTimeOut(Thirty_Five_Seconds); 
                break;
            }
            else if(GPRSSubstate == RxHandler){
                if(CheckConnectionClosed(0)){
                    GPRSMainState = InitHandler; GPRSSubstate = TxHandler;
                    CmdRespTimer = CmdRetries = CLEAR;
                    ReturnVal = C_GPRSClosedSuccessfully; CommSettings.Set.CloseGprsComm = CLEAR;
                }else break;
            }
            else{
                if(++CmdRetries > 2){ GPRSSubstate = ModemFaulty; }
                else { GPRSSubstate = TxHandler; CmdRespTimer = 0; }
                break;
            }
            
        default:
            break;
    }
    if(SendCmd){ 
        CmdRespTimer = CLEAR; ClearReceiveBuffer(); (*Fun_UART_Text)((BYTE*)SendPtr);  GPRSSubstate = RxHandler;
    }
    MdmReturnables->State = GPRSMainState;
    if(GPRSSubstate == ModemFaulty){
        GPRSMainState = InitHandler;  ReturnVal = C_ModemFault; MdmStatus.bits.ModemFault = SET;
        CommSettings.Set.OpenGprsComm = CLEAR;
    }
    if(CmdRespTimer++ > CmdRespTimeOut){
        CmdRespTimer = CLEAR; GPRSSubstate = TimeOutHandler;
    }
    
    UpdateGPRSError(MdmReturnables);
    MdmReturnables->Response = ReturnVal;
}

static void UpdateGPRSError(MODEM_RETURNABLES *ret)
{
    ret->StatusFlags.bits.b0 = MdmStatus.bits.ModemFault;
    ret->StatusFlags.bits.b1 = MdmStatus.bits.ConnectionFailed;
    ret->StatusFlags.bits.b2 = MdmStatus.bits.GPRSNwFail;
    ret->StatusFlags.bits.b3 = MdmStatus.bits.TimeResponseRecvd;
    ret->StatusFlags.bits.b4 = MdmStatus.bits.GPRSActivated;
    ret->StatusFlags.bits.b5 = MdmStatus.bits.RegAppSuccess;
    
    ret->TimeTaken = ++TimeTaken;
}
/*******************************************************************************
 *                          SHUT DOWN MODEM
 ******************************************************************************/
BYTE ShutDownModem(BYTE UrgentShut)
{
    BYTE ReturnVal, strbuf[20];
    
    ReturnVal = 0;
    MdmStackcredentials->RcvDataBuffer[C_GsmRxbuffersize-1] = 0;                  // Safety for strstr function
    if(ShutDownState == TxHandler){
        ClearReceiveBuffer(); 
        sprintf((char*)strbuf, (C_Ch)"AT+QPOWD=%d\r\n", UrgentShut);
        (*Fun_UART_Text)((BYTE*)strbuf); 
        CmdRespTimer = 0; UpdateCmdTimeOut(Three_Seconds);
        ShutDownState = RxHandler;
    }
    else if(ShutDownState == RxHandler){
        if(!UrgentShut) ReturnVal = CheckOkResponse();
        else ReturnVal = CheckConnectionClosed(2);
        if(ReturnVal){
            GSMMainState = InitHandler; GSMSubstate = TxHandler; 
            ReturnVal = C_PowerDownSuccessfully;
            ShutDownState = TxHandler;
        }
    }
    
    if(CmdRespTimer++ > CmdRespTimeOut){
        ShutDownState = TxHandler; CmdRespTimer = CLEAR; ReturnVal = C_ImproperShutDown; 
    }
    return ReturnVal;
}
/*******************************************************************************
                            MOnitoring MOdem Response
 ******************************************************************************/
BYTE MonitorModemResponse(BYTE *IncmngCall, BYTE *SMSIndex)
{
    BYTE Returnval, *MsgPtr, Buf[3];
    
    Returnval = 0;
    if(CheckStringasBinarySearch(MdmStackcredentials->RcvDataBuffer, C_GsmRxbuffersize, (C_Ch)"CLOSED", &MsgPtr)){
        if(!MdmStackcredentials->UsrConfig.bits.ServerTimeRequest)
            Returnval |= 0x01 << 2;                                                 //Call Received
    }
    if(CheckStringasBinarySearch(MdmStackcredentials->RcvDataBuffer, C_GsmRxbuffersize, (C_Ch)"+CMTI: \"SM\",", &MsgPtr)){
        MsgPtr += 12; *SMSIndex =  Buf[0] = *MsgPtr++; Buf[1] = *MsgPtr;
        if(Buf[1] != '\r'){
            Buf[2] = '\0';
            *SMSIndex =  atoi((C_Ch)Buf);
        }else *SMSIndex -= 0x30;
        Returnval |= 0x01 << 1;                                                 //Call Received
    }
    if(CheckStringasBinarySearch(MdmStackcredentials->RcvDataBuffer, C_GsmRxbuffersize, (C_Ch)"RING", &MsgPtr)){
        if(SUCCESS == CheckCallerID(IncmngCall, MsgPtr)){
            (*Fun_UART_Text)((BYTE*)"ATH0\r\n");
            Returnval |= 0x01 << 0;                                             //Call Received
        }
    }
    if(Returnval)ClearReceiveBuffer();
    return Returnval;
}

static BYTE CheckCallerID(BYTE *CallingNumbr, BYTE *Ptr)
{
    char *SPtr;
    BYTE Maxlen;
    
    if((SPtr = strstr((C_Ch)Ptr, (C_Ch)"+CLIP: "))){
        if((strstr((C_Ch)SPtr, (C_Ch)"\","))){
            SPtr += 8; Maxlen = 15;
            while(Maxlen--){
                while(*SPtr != '"'){*CallingNumbr++ = *SPtr++;}
                *CallingNumbr = '\0';
                return SUCCESS;
            }
        }
    }
    else if(strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"+CME ERR")) return C_CME_ERROR;
    return CLEAR;
}

static BYTE GetTimePtrFromServer()
{
    char *Ptr, *TimePtr;
    BYTE len, i, Returnval;
            
    Returnval = 0;
    Ptr = strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"CONNECT");
    if(Ptr){
        Ptr = strstr((C_Ch)Ptr, (C_Ch)" ");
        if(Ptr){
            TimePtr = Ptr;
			Ptr = strstr((C_Ch)Ptr, (C_Ch)"UTC(NIST)");
			if(Ptr){
                TimePtr++; len = Ptr - TimePtr;
                if(len > 60)return 0;
                i = 0;
                while(i < len){ MdmStackcredentials->TimeUpdateData[i] = TimePtr[i]; i++; }
                Returnval = SUCCESS; MdmStatus.bits.TimeResponseRecvd = SET;
                MdmStackcredentials->UsrConfig.bits.ServerTimeRequest = CLEAR;
            }
        }
    }
    else if(strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"CLOSED")) Returnval = CLEAR; 
    return Returnval;

}
/* End Function GetTimePtr() */

/*******************************************************************************
 *                          SEND SMS TO USER
 ******************************************************************************/
BYTE SendSubscriberMSg(BYTE *UsrPhneNumber, BYTE *UsrData, UINT32 *TimTaken)
{
    BYTE ReturnVal, SendCmd, *SendPtr;
    BYTE StrngBuff[35], Ctrlz[2];
    
    ReturnVal = SendCmd = 0;
    MdmStackcredentials->RcvDataBuffer[C_GsmRxbuffersize-1] = 0;                  // Safety for strstr function
    switch(SMSMainState){
        
        case InitHandler:
            SMSMainState = ATCMGFCmd; SMSSubstate = TxHandler; CmdRetries = CLEAR;
            CmdRespTimer = CLEAR;  UpdateCmdTimeOut(Three_Seconds);
            MdmStatus.Val = 0; TimeTaken = 0;
            
        case ATCMGFCmd:
            if(SMSSubstate == TxHandler){
                SendCmd = 1; SendPtr = (BYTE*)"AT+CMGF=1\r\n"; break;
            }
            else if(SMSSubstate == RxHandler){
                if(CheckOkResponse()){
                    SMSMainState = ATCMGSCmd; CmdRetries = CLEAR; 
                    CmdRespTimer = CLEAR; SMSSubstate = TxHandler;
                }else break;
            }
            else{
                if(++CmdRetries > 1){ SMSSubstate = ModemFaulty; }
                else{ SMSSubstate = TxHandler; CmdRespTimer = CLEAR; }
                break;
            }
            
        case ATCMGSCmd:
            if(SMSSubstate == TxHandler){
                sprintf((char*)StrngBuff, (C_Ch)"AT+CMGS=\"%s\"\r\n", UsrPhneNumber);
                SendPtr = StrngBuff; UpdateCmdTimeOut(Thirty_Five_Seconds); SendCmd = 1;
            }
            else if(SMSSubstate == RxHandler){
                if(IsReadytoSend()){
                    Ctrlz[0] = 0x1a; Ctrlz[1] = '\0';                              //Send Ctrl+Z
                    (*Fun_UART_Text)((BYTE*)UsrData);
                    (*Fun_UART_Text)((BYTE*)Ctrlz);
                    SMSSubstate = WaitingTime; CmdRespTimer = CLEAR;
                }
            }
            else if(SMSSubstate == WaitingTime){
                ReturnVal = CheckMsgSent();
                if(ReturnVal == C_MesgSentSuccessfully){
                    CmdRespTimer = CLEAR; SMSMainState = InitHandler; CmdRetries = CLEAR;
                }
            }
            else {
                if(++CmdRetries > 1){ SMSSubstate = ModemFaulty; }
                else{ SMSSubstate = TxHandler; CmdRespTimer = CLEAR; }
            }
            break;
            
        default:
            break;
    }
    if(SendCmd){
        ClearReceiveBuffer(); (*Fun_UART_Text)((BYTE*)SendPtr); SMSSubstate = RxHandler; CmdRespTimer = CLEAR; 
    }
    if(SMSSubstate == ModemFaulty){
        SMSMainState = InitHandler;  ReturnVal = C_ModemFault; 
    }
    *TimTaken = ++TimeTaken;
    if(CmdRespTimer++ > CmdRespTimeOut){
        CmdRespTimer = CLEAR; SMSSubstate = TimeOutHandler;
    }
            
    return ReturnVal;
}

static BYTE IsReadytoSend()
{
    char ch;
    
    ch = '>';
    if(strchr((C_Ch)MdmStackcredentials->RcvDataBuffer, ch))return SUCCESS;
    return CLEAR;
}

static BYTE CheckMsgSent()
{
    if(strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"+CMGS: "))return C_MesgSentSuccessfully;
    else if(strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"+CMS ERR"))return C_MgsSendingError;
	return CLEAR;
}

/*******************************************************************************
 *                          READ SMS FROM MODEM
 ******************************************************************************/
void ReadSubscriberMsg(BYTE Index, READ_MSG *ReadMsg)
{
    BYTE MResp, SendCmd, *SendPtr;
    char StrngBuff[15];
    
    ReadMsg->Response = MResp = SendCmd = CLEAR;
    MdmStackcredentials->RcvDataBuffer[C_GsmRxbuffersize-1] = 0;                  // Safety for strstr function
    switch(SMSMainState){
        
        case InitHandler:
            SMSMainState = ATCMGFCmd; SMSSubstate = TxHandler; TimeTaken = CLEAR;
            CmdRespTimer = CLEAR;  UpdateCmdTimeOut(Three_Seconds);
            CmdRetries = CLEAR;
            
        case ATCMGFCmd:
            if(SMSSubstate == TxHandler){
                SendCmd = 1; SendPtr = (BYTE*)"AT+CMGF=1\r\n"; break;
            }
            else if(SMSSubstate == RxHandler){
                if(CheckOkResponse()){
                    SMSMainState = ATCMGRCmd; CmdRetries = CLEAR; 
                    CmdRespTimer = CLEAR; SMSSubstate = TxHandler;
                }else break;
            }
            else{
                if(++CmdRetries > 1){ SMSSubstate = ModemFaulty;  }
                else{ SMSSubstate = TxHandler; CmdRespTimer = CLEAR; }
                break;
            }
            
        case ATCMGRCmd:
            if(SMSSubstate == TxHandler){
                sprintf(StrngBuff, (C_Ch)"AT+CMGR=%d\r\n", Index);
                SendCmd = 1; SendPtr = (BYTE*)StrngBuff;
            }
            else if(SMSSubstate == RxHandler){
                MResp = CheckSubscriberResponse(ReadMsg);
                if(MResp == SUCCESS){
                    SMSMainState = ATCMGDCmd; SMSSubstate = TxHandler; 
                    CmdRetries = CmdRespTimer = CLEAR; 
                }
                else if(MResp == C_NoUsrMsg){
                    CmdRespTimer = CLEAR; ReadMsg->Response = C_NoUsrMsg;
                }
                else if(MResp == C_CMS_ERROR){ SMSSubstate = TimeOutHandler; ReadMsg->Response = C_CMS_ERROR; }
            }
            else{
                if(++CmdRetries > 1){ SMSSubstate = ModemFaulty; }
                else{ SMSSubstate = TxHandler; CmdRespTimer = CLEAR; }
            }
            break;
            
        case ATCMGDCmd:
            if(SMSSubstate == TxHandler){
                sprintf((char*)StrngBuff, (C_Ch)"AT+CMGD=%d\r\n", Index);
                SendCmd = 1; SendPtr = (BYTE*)StrngBuff;
            }
            else if(SMSSubstate == RxHandler){
                if(CheckOkResponse()){
                    SMSMainState = ATCMGRCmd; CmdRetries = CLEAR;  SMSSubstate = TxHandler;
                    CmdRespTimer = CLEAR; ReadMsg->Response = C_MesgReadSuccessfully;
                }
            }
            else{
                if(++CmdRetries > 1){ SMSSubstate = ModemFaulty; }
                else{ SMSSubstate = TxHandler; CmdRespTimer = CLEAR; }
            }
            break;
            
        default:
            break;
    }
    if(SendCmd){
        ClearReceiveBuffer();  (*Fun_UART_Text)((BYTE*)SendPtr);        
        SMSSubstate = RxHandler; CmdRespTimer = CLEAR;
    }
    if(SMSSubstate == ModemFaulty){
        SMSMainState = InitHandler;  ReadMsg->Response = C_ModemFault;
    }
    if(CmdRespTimer++ > CmdRespTimeOut){
        CmdRespTimer = CLEAR; SMSSubstate = TimeOutHandler;
    }
    
    ReadMsg->TimeTaken = ++TimeTaken;
}

static BYTE CheckSubscriberResponse(READ_MSG *ReadMsg)
{
    char *Ptr, *SPtr, *NPtr, *TPtr;
    BYTE Numlen;
    UINT16 Rxlen;
    
    if((Ptr = strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"+CMGR: "))){
        SPtr = Ptr;
        
        TPtr = (char*)&MdmStackcredentials->RcvDataBuffer[C_GsmRxbuffersize-1];
        Rxlen = TPtr - Ptr;
        while(Rxlen--){
            while(*Ptr == '\0'){
                if((NPtr = strstr((C_Ch)SPtr, (C_Ch)",\""))){
                    Numlen = 15; NPtr += 2;
                    while(*NPtr != '"'){ 
                        *ReadMsg->RxPhoneNumber++ = *NPtr++;
                        Numlen--; 
                        if(!Numlen)break;
                    }
                    *ReadMsg->RxPhoneNumber = '\0';
                }
                if((SPtr = strstr((C_Ch)NPtr, (C_Ch)"\"\r\n"))){
                    SPtr += 3;                                                  //Start of the User Text
                    Ptr -= 7;                                                   //End of the User Text
                    Rxlen = Ptr-SPtr;                                           //Length of the User Message
                    if(Rxlen > 99)Rxlen = 99;
                    while(Rxlen--){ *ReadMsg->RxSMS++ = *SPtr++; }              //Copy the User Message
                    *ReadMsg->RxSMS = '\0';
                    return SUCCESS;
                }else return CLEAR;
            }
            Ptr++;
        }
    }
    else if(strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"OK\r\n")){
        return C_NoUsrMsg;
    }
    else if(strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"+CMS ERR")){
        return C_CMS_ERROR;
    }
	return CLEAR;
}
/*
#if 0
BYTE TransferDataToServer(BYTE *Txbuffer, UINT16 Txlen)
{
    BYTE StrngBuff[20], returnval, Txflag, Txsubstate;
    
    MdmStackcredentials->RcvDataBuffer[C_GsmRxbuffersize-1] = 0;                  // Safety for strstr function
    Txflag = 1; returnval = 0; Txsubstate = TxHandler;
    while(Txflag){
        switch(GsmTxState){
            case ATQIsendcmd:
                if(Txsubstate == TxHandler){
                    CmdRespTimer = CLEAR;
                    UpdateCmdTimeOut(Three_Seconds); 
                    ClearReceiveBuffer(); Txsubstate = RxHandler;
                    sprintf((char*)StrngBuff, (C_Ch)"AT+QISEND=%d\r\n", Txlen);
                    (*Fun_UART_Text)((BYTE*)StrngBuff); 
                }
                else if(Txsubstate == RxHandler){
                    if(IsReadytoSend()){
                        (*Fun_UART_Data)(Txbuffer, Txlen);  
                        GsmTxState = CheckDataSent; Txflag = CLEAR; CmdRespTimer = CLEAR;
                    }
                }else {returnval = C_ModemFault;}
                break;
            case CheckDataSent:
                returnval = CheckServerDataSent();
                Txflag = CLEAR;
                break;
            default:
                break;
        }
        if(CmdRespTimer++ > CmdRespTimeOut){
            CmdRespTimer = CLEAR; Txsubstate = TimeOutHandler; GsmTxState = ATQIsendcmd; Txflag = CLEAR;
        }
    }
    return returnval;
}

static BYTE CheckServerDataSent()
{
    if(strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"SEND OK"))return C_DataSentSuccessfully;
    else if(strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"SEND FAIL"))return C_DatasendingFail;
    else if(strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"ERROR"))return C_ServerDisconnect;
	return CLEAR;
}

UINT16 RetrieveDataFromServer(BYTE *Retrievebuf)
{
    BYTE Buff[5], i, returnval;
    char *Ptr1, *Endptr;
    UINT16 Actuallen, remlen, Datalen;
    
    MdmStackcredentials->RcvDataBuffer[C_GsmRxbuffersize-1] = 0;            // Safety for strstr function
    returnval = 0;
    if((Ptr1 = strstr((C_Ch)MdmStackcredentials->RcvDataBuffer, (C_Ch)"IPD"))){
        if(strstr((C_Ch)Ptr1, (C_Ch)":")){
            Ptr1 += 3;
            i = 0;
            while(*Ptr1 != ':'){
                Buff[i++] = *Ptr1++;
            }
            Ptr1++;         //Start of data
            Buff[i] = 0;
            Actuallen = atoi((C_Ch)Buff);
            Endptr = (char*)&MdmStackcredentials->RcvDataBuffer[C_GsmRxbuffersize-1];
            remlen = Endptr - Ptr1;
            if(remlen < Actuallen){
                *MdmStackcredentials->RcvCount = CLEAR;
                returnval = C_InsufficientBufferspace;
                
            }else{
                Datalen = Actuallen;
                while(Actuallen--){
                    *Retrievebuf++ = *Ptr1++;
                }
                returnval = C_DataReceivedFrmServer;
            }
            
        }
    }
    return returnval;
}

#endif*/