/*******************************************************************************
 * MQTT - Message Queuing Telemetry Transport Protocol Transferring Data to Server
 * Implemented By: Anusudhan K
 * Date Created: 1/10/2017
 * Version - 1.0
 *******************************************************************************
                        INCLUDE FILES
 ******************************************************************************/
 #include "MQTT.h"
/*******************************************************************************
                        VARIABLE DECLARATIONS
 ******************************************************************************/
#define C_ServerRespTimeout    720000                                           //In Milli Seconds

// Variables used by MQTT routines - not exposed to the application
static BYTE     MQTTTxState, MQTTRxState, MqttErrCode;
static BYTE     LastSubTopic[BYTE_SIZE_12 + 1];
static MQTTStatus MQTTFlag;
static UINT16   PubTxPacketID, SubTxPacketID, LastSubPacketID;
static UINT16     SendAckTimCnt, SendAckTimOut, ServerRespTmCnt, ServerRespTimeout, PingRespTimCnt, PingRespTimOut;

// Variables needed by MQTT routines - exposed to application
static UINT16   *RcvCount, *ProcessedRxCnt, MaxRxbufflen, MaxTxbuflen;			//Location of Number of bytes received in Application program
static BYTE     *Rxbuf, *Rxpayloadbuffer, flag, *WaitForRecTimeout;

static Send_UART_Text Fun_UART_Text;
static Send_UART_Data Fun_UART_Data;
/*******************************************************************************
                        FUNCTION DECLARATIONS
 ******************************************************************************/
static BYTE     MQTT_Message_Handling(BYTE BlockRcvPkt, MQTT_RETURNABLES *Returnables);
static BYTE     MQTT_ReadPacket(BYTE  *ControlPacketType, BYTE *PtrIndex, UINT16 *PrevRxcnt, MQTT_RETURNABLES *Returnables);
static void     UpdateRxErrorFlags(BYTE MqttResponse, MQTT_RETURNABLES *Returnables);
static void     UpdateTxErrorFlags(MQTT_RETURNABLES *PubReturnables, BYTE MqttResponse);

static BYTE     MQTT_CONNECT(BYTE *Txbuff, MQTT_CONNECT_CREDENTIALS *ConnectData);
static UINT16   MQTT_SerializeConnect(BYTE *TxBuff, MQTT_CONNECT_CREDENTIALS *ConnectData);
static BYTE     ConvertClientIdToString(UINT32 Id, BYTE *buf, UINT16 Position);
static BYTE     MQTT_Deserialize_Connack(UINT16 StOfPkt);
static UINT16   MQTT_FindConnectlength(MQTT_CONNECT_CREDENTIALS *ConnectData);

static BYTE     MQTT_PUBLISH(MQTT_PUBLISH_CREDENTIALS *PublishCredentials);
static UINT16   MQTT_SerializePUBLISH(MQTT_PUBLISH_CREDENTIALS *PublishCredentials);
static BYTE     MQTT_Deserialize_PubAck(UINT16 StOfPkt);
static UINT16   MQTT_Deserialize_Publish(BYTE PtrIndex, UINT16 PrevRxcnt, MQTT_RETURNABLES *Returnables);
static void     MQTTSerializePublishAck(UINT16 RPktID);

static BYTE     MQTT_SUBSCRIBE(BYTE *TxBuff, BYTE *TopicToSubscribe);
static UINT16   MQTT_SerializeSubscribe(BYTE *TxBuff, BYTE *TopicToSubscribe);
static BYTE     MQTT_Deserialize_SubAck(UINT16 StOfPkt);

//static BYTE     MQTT_UNSUBSCRIBE(BYTE *TxBuff, BYTE *TopicToUnsubscribe);
//static UINT16   MQTT_SerializeUnSubscribe(BYTE *TxBuff, BYTE *TopicToUnsubscribe);
static BYTE     MQTT_Deserialize_UnSubAck(UINT16 StOfPkt);
//static void     UpdateUnsubErrorFlags(MQTT_UNSUBSCRIBE_RETURNABLES *UnsubReturnables, BYTE Resp);

static UINT16  writeMQTTString(BYTE *string, BYTE *buf, UINT16 Position);
static UINT32  MQTT_FindPacketLength(UINT32 rem_len);
static UINT16  MQTTPacket_encode(BYTE* buf, UINT32 length);
static BYTE    MQTTPacket_Decode(BYTE *Rxbuff, UINT16 *value, UINT16 Len);

static BYTE    CheckConnectionPakt(BYTE *ControlPaktType);
static BYTE    IsMqttConnectionClosed();
static void    MQTT_PingRequest();
/*******************************************************************************
                        FUNCTION DEFINITIONS
 ******************************************************************************/
/* Function Init_MQTT() - Initializes MQTT Variables and defines the UART to use */
void Init_MQTT_Stack(Send_UART_Text fTxtPtr, Send_UART_Data fDatPtr, MQTT_STACK_CREDENTIALS *LMqttcreds)
{
    MQTTTxState = MQTTRxState = Connecting;
	MQTTFlag.Status.IsConnected = CLEAR;
	Fun_UART_Text = fTxtPtr;													// Function Pointer to Send UART Data - Text
	Fun_UART_Data = fDatPtr;													// Function pointer to send UART binary data
    RcvCount = LMqttcreds->RcvCount;
    Rxbuf = LMqttcreds->Rxbuf;
    Rxpayloadbuffer = LMqttcreds->RxPayloadbuffer;
    SendAckTimOut = LMqttcreds->TransmitTimeOut / LMqttcreds->FuncCallTim;
    ServerRespTimeout = (UINT32)((UINT32)C_ServerRespTimeout / (UINT32)LMqttcreds->FuncCallTim);                      // 10 Seconds
    MaxRxbufflen = LMqttcreds->LRxbufferlen;
    MaxTxbuflen = LMqttcreds->LMaxTxbuflen;
    PingRespTimOut = ((UINT32)keepAliveInterval * (UINT32)1000) / (UINT32)LMqttcreds->FuncCallTim;
    if(PingRespTimOut < 10)PingRespTimOut = 10;                                 //Min 10 Seconds Ping TimeOut
    PubTxPacketID = SubTxPacketID = CLEAR;
 
    ProcessedRxCnt    = LMqttcreds->HEAD;
	WaitForRecTimeout = LMqttcreds->WaitForGsmRecTimeout;
    
}
/* End Function Init_MQTT() */

/* Function ReInItMQTTStack(void) - Reinitializes the entire MQTT Stack */
void ReInItMQTTStack(void)
{
    MQTTTxState = MQTTRxState = Connecting;
	MQTTFlag.Status.IsConnected = CLEAR;
	SendAckTimCnt = CLEAR;
    ServerRespTmCnt = CLEAR;
    *ProcessedRxCnt = *RcvCount = 0;LastSubTopic[0] = 0;
}
/* END Function ReInItMQTTStack() */

/* Function SendDataToServer() - Sends a data packet to the queue on a given Topic */
// Txbuff: where the data will be stored before sending it via UART to modem/server
// Rxbuff: bytes received from the modem
// RcvCount: No of bytes received on the UART
// ConnectOptions: UnitID, Username, Password
// PublishParam: Topic(publish), Payload Pointer, Payload Length
// Return Parameters: ReturnCode, ErrorFlags
void SendDataToServer(MQTT_PUBLISH_CREDENTIALS *PublishCredentials, MQTT_RETURNABLES *Returnables)
{	BYTE MqttResponse;
	
	MqttResponse = 0;
    if(MQTTTxState == Connecting){
		if(!MQTTFlag.Status.IsConnected){
			*RcvCount = MQTTFlag.All = SendAckTimCnt = *ProcessedRxCnt = CLEAR;
            memset(Rxbuf, 0, MaxRxbufflen);
			MqttResponse = MQTT_CONNECT(PublishCredentials->Txbuff, PublishCredentials->ConnectData);
            if(MqttResponse == SUCCESS){ MQTTTxState = MessageHandling; MqttResponse = CLEAR; }
		}
		else MQTTTxState = Publishing;
	}
	if(MQTTTxState == Publishing){
		if(MQTTFlag.Status.IsConnected){
            *RcvCount = *ProcessedRxCnt = CLEAR;
            MqttResponse = MQTT_PUBLISH(PublishCredentials);
            if(MqttResponse == SUCCESS){ MQTTTxState = MessageHandling; MqttResponse = CLEAR; }
		}
		else{ MQTTTxState = Connecting;}
	}
	else if(MQTTTxState == MessageHandling){
		MqttResponse = MQTT_Message_Handling(PublishCredentials->BlockSubScrb, Returnables);
		if(MqttResponse){														// Some Valid Response
			if(MqttResponse < 200){												// Packets Received
                SendAckTimCnt = ServerRespTmCnt = CLEAR;
				if(MqttResponse == ConnectSuccessfully){MQTTTxState = Publishing; MqttResponse = 0;}
				else if(MqttResponse == PublishSuccessfully){
					MQTTTxState = Connecting; MqttResponse = SUCCESS;PubTxPacketID++; 
				}
                else if((MqttResponse == SubscribedMessage) || (MqttResponse == DuplicateMessage)){
                    MQTTTxState = Connecting; MqttResponse = C_DataReceived;
                    Returnables->RxPayloadbuffer = Rxpayloadbuffer;
                }
			}																	// else MOdem received an Error
            else{                                                               // also for network closed
               MQTTFlag.Status.IsConnected = CLEAR; 
               MQTTTxState = Connecting; MqttResponse = MqttError;
            }
        }																		// Still packets are not received
	}
	else{ MqttResponse = C_InvalidState; MQTTFlag.Status.InvalidStateError = SET; }	// Set internal error flag
	if(++SendAckTimCnt >= SendAckTimOut){
        MQTTFlag.Status.IsConnected = CLEAR; 
        SendAckTimCnt = CLEAR; MQTTFlag.Status.TimeOutOccured = SET;
        MqttResponse = C_TimeOutOccured; MQTTTxState = Connecting; 
    }
    UpdateTxErrorFlags(Returnables, MqttResponse);							// Check and set error flags if any
}
/* End Function SendDataToServer() */

static void UpdateTxErrorFlags(MQTT_RETURNABLES *PubReturnables, BYTE MqttResponse)
{
	PubReturnables->ErrorFlags.bits.b0 = MQTTFlag.Status.ConnectionRefused;
	PubReturnables->ErrorFlags.bits.b1 = MQTTFlag.Status.ConnectPktLenFail;
	PubReturnables->ErrorFlags.bits.b2 = MQTTFlag.Status.PublishPktLenFail;
	PubReturnables->ErrorFlags.bits.b3 = MQTTFlag.Status.InvalidStateError;
	PubReturnables->ErrorFlags.bits.b4 = MQTTFlag.Status.TimeOutOccured;
    PubReturnables->ErrorFlags.bits.b5 = MQTTFlag.Status.ConnectionClosed;        //Server Automatically Closed
    PubReturnables->ErrorFlags.bits.b6 = MQTTFlag.Status.BufferFull;
	PubReturnables->Response = MqttResponse;
}

/* Function GetDataFromServer() - Gets a data from the given topic from server */
// Txbuff: where the data will be stored before sending it via UART to modem/server
// Rxbuff: bytes received from the modem
// RcvCount: No of bytes received on the UART
// ConnectOptions: UnitID, Username, Password
// SubscribeParam: Topic(Subscribe)
// Return Parameters: ReturnCode, ErrorFlags, Payload Pointer, Payload Length, Received Topic
void GetDataFromServer(MQTT_SUBSCRIBE_CREDENTIALS *Subcredentials, MQTT_RETURNABLES *Returnables)
{	BYTE MqttResponse,BlockReceivingPub;
    MqttResponse = 0;
    if(Subcredentials->NeedForSubscription){
        BlockReceivingPub = 2;
    }
    else{BlockReceivingPub = 0;}
	if(MQTTRxState == Connecting){
        flag = 0;
		if(!MQTTFlag.Status.IsConnected){
			PingRespTimCnt = ServerRespTmCnt = *RcvCount = MQTTFlag.All = *ProcessedRxCnt = CLEAR; 
            LastSubPacketID = CLEAR;
            memset(Rxbuf, 0, MaxRxbufflen);
            MqttResponse = MQTT_CONNECT(Subcredentials->Txbuff, Subcredentials->ConnectData);
            if(MqttResponse == SUCCESS){ MQTTRxState = MessageHandling; MqttResponse = CLEAR; }
        }
		else MQTTRxState = Subscribing;       
	}
	else if(MQTTRxState == Subscribing){
        if(MQTTFlag.Status.IsConnected){
            if(strcmp((C_Ch)LastSubTopic, (C_Ch)Subcredentials->SubscribeTopic)){                           memcpy(LastSubTopic, Subcredentials->SubscribeTopic, BYTE_SIZE_12);
                SubTxPacketID++; 
                MqttResponse = MQTT_SUBSCRIBE(Subcredentials->Txbuff, Subcredentials->SubscribeTopic);
                if(MqttResponse == SUCCESS){ MQTTRxState = MessageHandling; MqttResponse = ServerRespTmCnt = CLEAR;}
            }
            else {MQTTRxState = MessageHandling; } 
        }
		else{ MQTTRxState = Connecting;}
	}
	else if(MQTTRxState == MessageHandling){
        MqttResponse = MQTT_Message_Handling(BlockReceivingPub, Returnables);
		if(MqttResponse){														// Some Valid Response
			if(MqttResponse < 200){												// Packets Received
                PingRespTimCnt = ServerRespTmCnt = CLEAR;
				if(MqttResponse == ConnectSuccessfully){MQTTRxState = Subscribing; MqttResponse = CLEAR; }    
                else if((MqttResponse == SubscribedMessage) || (MqttResponse == DuplicateMessage)){
                    MQTTRxState = Connecting; 
                    Returnables->RxPayloadbuffer = Rxpayloadbuffer;
                    MqttResponse = C_DataReceived;
                }
                else if(MqttResponse == SubscriptionSuccessfully){ flag = 1; /*MQTTRxState = Connecting;*/}
                else if(MqttResponse == PINGRESP)MqttResponse = CLEAR;          
            }																	// else MOdem received an Error
            else{                                                               // also for network closed
               MQTTFlag.Status.IsConnected = CLEAR; MqttResponse = MqttError; 
               MQTTRxState = Connecting;
            }
        }																		// Still packets are not received
        else {
            if(flag == 1){
               MQTTRxState = Connecting;
            }
        }
	}
    else{MqttResponse = C_InvalidState; MQTTFlag.Status.InvalidStateError = SET; }
    if(++PingRespTimCnt >= PingRespTimOut){
        PingRespTimCnt = 0; MQTT_PingRequest(); 
        MQTTRxState = MessageHandling;
    }
    if(++ServerRespTmCnt >= ServerRespTimeout){
        ServerRespTmCnt = CLEAR; *ProcessedRxCnt = *RcvCount = 0;
        MqttResponse = C_TimeOutOccured; MQTTRxState = Connecting;
        MQTTFlag.Status.IsConnected = CLEAR;
    }
    
	UpdateRxErrorFlags(MqttResponse, Returnables);

}
/* End Function GetDataFromServer() */

static void UpdateRxErrorFlags(BYTE MqttResponse, MQTT_RETURNABLES *Returnables)
{
	Returnables->ErrorFlags.bits.b0 = MQTTFlag.Status.ConnectionRefused;
	Returnables->ErrorFlags.bits.b1 = MQTTFlag.Status.ConnectPktLenFail;
	Returnables->ErrorFlags.bits.b2 = MQTTFlag.Status.SubscribePktLenFail;
	Returnables->ErrorFlags.bits.b3 = MQTTFlag.Status.InvalidStateError;
	Returnables->Response = MqttResponse;
}
/*
void StopGettingData(MQTT_UNSUBSCRIBE_CREDENTIALS *UnsubCredentials, MQTT_UNSUBSCRIBE_RETURNABLES *UnsubReturnables)
{
    BYTE MqttResponse;
    
    if(MQTTRxState == Connecting){
		if(!MQTTFlag.Status.IsConnected){
			*RcvCount = MQTTFlag.All = SendAckTimCnt = *ProcessedRxCnt = CLEAR;
            memset(Rxbuf, 0, MaxRxbufflen);
			MqttResponse = MQTT_CONNECT(UnsubCredentials->Txbuff, UnsubCredentials->ConnectData);
            if(MqttResponse == SUCCESS){ MQTTRxState = MessageHandling; MqttResponse = CLEAR; }
		}
		else MQTTRxState = Unsubscribing;
	}
    if(MQTTRxState == Unsubscribing){
        if(MQTTFlag.Status.IsConnected){
            memset(LastSubTopic, 0, BYTE_SIZE_12); SubTxPacketID++;
            MqttResponse = MQTT_UNSUBSCRIBE(UnsubCredentials->Txbuff, UnsubCredentials->UnSubscribeTopic);
            if(MqttResponse == SUCCESS){MQTTRxState = MessageHandling; MqttResponse = CLEAR;}
        }else{MQTTRxState = Connecting; MqttResponse = CLEAR;}
    }
    else if(MQTTRxState == MessageHandling){
		MqttResponse = MQTT_Message_Handling(0, 0);
		if(MqttResponse){														// Some Valid Response
			if(MqttResponse < 200){												// Packets Received
                SendAckTimCnt = CLEAR;
				if(MqttResponse == ConnectSuccessfully){MQTTRxState = Unsubscribing; MqttResponse = CLEAR; }
                else if(MqttResponse == UnSubscriptionSuccessfully){
                    MQTTRxState = Connecting;  
                    MqttResponse = SUCCESS;
                }
            }else{
                MqttResponse = MqttError; MQTTRxState = Connecting; 
                MQTTFlag.Status.IsConnected = CLEAR;
            }																	// else MOdem received an Error
		}																		// Still packets are not received
	}
    else{ MqttResponse = C_InvalidState; MQTTFlag.Status.InvalidStateError = SET; }
    
    if(++SendAckTimCnt >= SendAckTimOut){
        SendAckTimCnt = CLEAR; MQTTRxState = Connecting; MQTTFlag.Status.IsConnected = CLEAR;
        MqttResponse = C_TimeOutOccured; MQTTFlag.Status.TimeOutOccured = SET;
    }
    UpdateUnsubErrorFlags(UnsubReturnables, MqttResponse);
    
}
*
static void UpdateUnsubErrorFlags(MQTT_UNSUBSCRIBE_RETURNABLES *UnsubReturnables, BYTE Resp)
{
    UnsubReturnables->ErrorFlags.bits.b0 = MQTTFlag.Status.ConnectionRefused;
    UnsubReturnables->ErrorFlags.bits.b1 = MQTTFlag.Status.ConnectPktLenFail;
    UnsubReturnables->ErrorFlags.bits.b2 = MQTTFlag.Status.PublishPktLenFail;
    UnsubReturnables->ErrorFlags.bits.b3 = MQTTFlag.Status.InvalidStateError;
    UnsubReturnables->ErrorFlags.bits.b4 = MQTTFlag.Status.TimeOutOccured;
    UnsubReturnables->Response = Resp;
            
}
*/
/*******************************************************************************
 *                      MQTT CONNECT ROUTINE
 ******************************************************************************/
/* Function MQTT_CONNECT() - Connects to the MQTT server 
    Txbuff: Transmit buffer
    ConnectOptions: UnitID, Username, Password
 */ 
static BYTE MQTT_CONNECT(BYTE *Txbuff, MQTT_CONNECT_CREDENTIALS *ConnectData)
{	UINT16 Totallen;
	if(MQTTFlag.Status.IsConnected) return AlreadyConnected;					// Already it is Connected
	if((Totallen = MQTT_SerializeConnect(Txbuff, ConnectData)) == FAIL){
		MQTTFlag.Status.ConnectPktLenFail = 1;
		return ConnectPktLenError;												// Buff length Error
	}
	MQTTFlag.Status.ConnectPktLenFail = 0;
	(*Fun_UART_Data)(Txbuff, Totallen);
    return SUCCESS;
}
/* End Function MQTT_CONNECT() */

/* Function MQTT_SerializeConnect() - Form the packet */
static UINT16 MQTT_SerializeConnect(BYTE *TxBuff, MQTT_CONNECT_CREDENTIALS *ConnectData)
{	UINT16 DataIndex, MQTT_packetLength;
	MQTTHeader header;
	MQTTConnectFlags flags;
	DataIndex = 0;
	if(MQTT_FindPacketLength(DataIndex = MQTT_FindConnectlength(ConnectData)) > MaxTxbuflen)return FAIL;
	header.All =  flags.All = CLEAR;
	header.bits.type = CONNECT;
	TxBuff[0] = header.All;														// Write Header
	DataIndex = MQTTPacket_encode(&TxBuff[1], DataIndex);						// write remaining length
	TxBuff = &TxBuff[1] + DataIndex;                                        
	MQTT_packetLength = DataIndex + 1;											// Remaining length + Header length
	DataIndex = 0;																// Remaining length + Header len                                                       
    
	DataIndex = writeMQTTString((BYTE*)MQTT_PROTOCOL_NAME, TxBuff, DataIndex);	// Write Protocol Name
	TxBuff[DataIndex++] = MQTT_VERSION;											// Protocol version
    
	flags.All = CLEAR;															// Connect Flag - Bit 0
	flags.bits.cleansession = Cleansession;										// Connect Flag - Bit 1
	flags.bits.will = willFlag ? 1 : 0;											// Connect Flag - Bit 2
	if (flags.bits.will){                                           
		flags.bits.willQoS = WillQos;											// Connect Flag - Bit 3 and 4
		flags.bits.willRetain = WillRetained;									// Connect Flag - Bit 5
	}
	if (ConnectData->Password)flags.bits.password = 1;						// Connect Flag - Bit 6
    if (ConnectData->Username)flags.bits.username = 1;						// Connect Flag - Bit 7

	TxBuff[DataIndex++] =  flags.All;											// Connect Flags
	TxBuff[DataIndex++] =  HIBYTE(keepAliveInterval);							// Keep Alive Interval
	TxBuff[DataIndex++] =  LOBYTE(keepAliveInterval);
	if(ConnectData->ClientID){												// Client Identifier
		DataIndex = ConvertClientIdToString(ConnectData->ClientID, TxBuff, DataIndex);
	}else return CLEAR;
	if (willFlag){
		DataIndex = writeMQTTString((BYTE*)WillTopicName, TxBuff, DataIndex);	// Will Topic
		DataIndex = writeMQTTString((BYTE*)WillMessage, TxBuff, DataIndex);		// Will Message
	}
	if (flags.bits.username)DataIndex = writeMQTTString((BYTE*)ConnectData->Username, TxBuff, DataIndex);	//Username
	if (flags.bits.password)DataIndex = writeMQTTString((BYTE*)ConnectData->Password, TxBuff, DataIndex);	//Password
    return DataIndex + MQTT_packetLength;
}
/* End Function MQTT_SerializeConnect() */

/* Function ConvertClientIdToString() - Converts ID to a string */
static BYTE ConvertClientIdToString(UINT32 Id, BYTE *buf, UINT16 Position)
{	BYTE len;
	Position += 2;
	sprintf((char*)&buf[Position], (C_Ch)"%ld", Id);
	len = strlen((C_Ch)&buf[Position]);
	Position += len; 
	buf[Position-len-2] = HIBYTE(len);
	buf[Position-len-1] = LOBYTE(len);
	return Position;
}
/* End Function ConvertClientIdToString() */

/* Function MQTT_Deserialize_Connack() - Parse ConAck */
static BYTE MQTT_Deserialize_Connack(UINT16 StOfPkt)
{
    if(!Rxbuf[(StOfPkt + 3) % MaxRxbufflen]){
		if(Rxbuf[(StOfPkt + 2) % MaxRxbufflen] == 1)MQTTFlag.Status.SessionPresent = SET;
		else MQTTFlag.Status.SessionPresent = CLEAR;
		MQTTFlag.Status.IsConnected = SET; MQTTFlag.Status.ConnectionRefused = CLEAR;                                   
		return ConnectSuccessfully;												// Connect Successfully
	}
	else{
		MQTTFlag.Status.SessionPresent = MQTTFlag.Status.IsConnected = CLEAR; MQTTFlag.Status.ConnectionRefused = SET;
		MqttErrCode = Rxbuf[(StOfPkt + 3) % MaxRxbufflen];											// Connect Return Codes
		return ConnectingError;													// Connecting Error
	}
}
/* End Function MQTT_Deserialize_Connack() */


static UINT16 MQTT_FindConnectlength(MQTT_CONNECT_CREDENTIALS *ConnectData)
{	UINT16 len;
	BYTE Tempbuff[12];
	len = 10;   // Version 4 -> Protocol Name + Protocol Level + Connect flag + Keep alive
	memset(Tempbuff, 0, sizeof(Tempbuff));
	sprintf((char*)Tempbuff,(C_Ch)"%ld", ConnectData->ClientID);
	len += strlen((C_Ch)Tempbuff) + 2;											//Client ID length + length of the string
	if(willFlag)len += strlen((C_Ch)(WillTopicName) + 2 + strlen(WillMessage)) + 2;
	if(ConnectData->Username)len += strlen((C_Ch)ConnectData->Username) + 2;
	if(ConnectData->Password)len += strlen((C_Ch)ConnectData->Password) + 2;
	return len;
}

/*******************************************************************************
 *                      MQTT PUBLISH ROUTINE
 ******************************************************************************/
/* Function MQTT_PUBLISH() - Published data on a topic */
static BYTE MQTT_PUBLISH(MQTT_PUBLISH_CREDENTIALS *PublishCredentials)
{	UINT16 Totallen;
    if (!MQTTFlag.Status.IsConnected)return NotConnected;
	if((Totallen = MQTT_SerializePUBLISH(PublishCredentials))== FAIL){
		MQTTFlag.Status.PublishPktLenFail = SET;
		return PublishPktLenError;
	}
	MQTTFlag.Status.PublishPktLenFail = CLEAR;
	(*Fun_UART_Data)(PublishCredentials->Txbuff, Totallen);											// Send Connect Packet
    
    return SUCCESS;
}
/* End Function MQTT_PUBLISH() */

/* Function MQTT_SerializePUBLISH() - ?? */
static UINT16 MQTT_SerializePUBLISH(MQTT_PUBLISH_CREDENTIALS *PublishCredentials)
{	UINT16 DataIndex, MQTT_packetLength;
	MQTTHeader header;
    BYTE *StPtr;
	header.All = DataIndex = CLEAR;
	if(Publish_Qos > 0)DataIndex = 2;											// Packet Id length
	if (MQTT_FindPacketLength(DataIndex += 2 + strlen((C_Ch)PublishCredentials->TopicTOPublish) + PublishCredentials->ActualPayloadlen) > MaxTxbuflen){
		return FAIL;
	}
    StPtr = PublishCredentials->Txbuff;
	header.bits.type = PUBLISH;
	header.bits.dup = Publish_DUP;
	header.bits.qos = Publish_Qos;
    if(PublishCredentials->Settings & 0x01) header.bits.retain = SET;
	PublishCredentials->Txbuff[0] = header.All;														// Write Header
	DataIndex = MQTTPacket_encode(&PublishCredentials->Txbuff[1], DataIndex);						// write remaining length
	PublishCredentials->Txbuff = &PublishCredentials->Txbuff[1] + DataIndex;                                        
	MQTT_packetLength = DataIndex + 1;											// Remaining length + Header length
	DataIndex = 0;
	DataIndex = writeMQTTString((BYTE*)PublishCredentials->TopicTOPublish, PublishCredentials->Txbuff, DataIndex);	// Write Topic Name
	if(Publish_Qos > 0){														// Packet Identifier
		PublishCredentials->Txbuff[DataIndex++] = HIBYTE(PubTxPacketID);
		PublishCredentials->Txbuff[DataIndex++] = LOBYTE(PubTxPacketID);
	}
	if(PublishCredentials->ActualPayloadlen){
		PublishCredentials->Txbuff += DataIndex;  
		memcpy(PublishCredentials->Txbuff, PublishCredentials->TxPayload, PublishCredentials->ActualPayloadlen);	// Load App payload in the Buffer
		DataIndex += PublishCredentials->ActualPayloadlen;								// Total length to send
	}
    PublishCredentials->Txbuff = StPtr;
	return MQTT_packetLength + DataIndex;
}
/* End Function MQTT_SerializePUBLISH() */

/* Function MQTT_Deserialize_PubAck() - ?? */
static BYTE MQTT_Deserialize_PubAck(UINT16 StOfPkt)
{	UINT16_VAL Tmp16;
	Tmp16.byte.LB = Rxbuf[(StOfPkt + 3) % MaxRxbufflen];                                            //LSB
	Tmp16.byte.HB = Rxbuf[(StOfPkt + 2) % MaxRxbufflen];                                            //MSB
	if(Tmp16.Val == PubTxPacketID)return PublishSuccessfully;                   //Published Packet Successfully
    MQTTFlag.Status.PacketIDNotMatched = SET;
    return PacketIDMisMatch;
	
}
/* End Function MQTT_Deserialize_PubAck() */

/* Function MQTT_Deserialize_Publish() - ?? */
static UINT16 MQTT_Deserialize_Publish(BYTE PtrIndex, UINT16 StOfPkt, MQTT_RETURNABLES *Returnables)
{	UINT16_VAL Strnglen, Tmp16;
	UINT16  PayloadPos, ReturnValue, i;
//    BYTE *RxMsgPtr = 0;
    MQTTHeader Header;
    UINT16 Index;
    
    Index = StOfPkt;
    
    //RxMsgPtr = Rxbuf + StOfPkt;
    
    Header.All = Rxbuf[Index];                                                   // Header 
	//RxMsgPtr = &RxMsgPtr[1] + PtrIndex;                                         // Skip remaining length Field
	
    Index  += (PtrIndex + 1);
    Index   = (Index % MaxRxbufflen); 
    StOfPkt = Index;
    
    Strnglen.byte.HB = Rxbuf[Index];                                             // Topic length
	Index = (Index + 1) % MaxRxbufflen;
    Strnglen.byte.LB = Rxbuf[Index];
	//RxMsgPtr += 2;                                                              // Topic Start Address
    Index = (Index + 1) % MaxRxbufflen;
    
    //Strnglen.byte.HB = RxMsgPtr[0];                                             // Topic length
	//Strnglen.byte.LB = RxMsgPtr[1];
	//RxMsgPtr += 2;                                                              // Topic Start Address
	i = 0;
	if(Strnglen.Val > BYTE_SIZE_12){
        if(Header.bits.qos > 0){
            //Tmp16.byte.HB = RxMsgPtr[0]; Tmp16.byte.LB = RxMsgPtr[1];
            //RxMsgPtr += 2; PayloadPos += 2;
            Tmp16.byte.HB = Rxbuf[Index];
            Index = (Index + 1) % MaxRxbufflen;
            Tmp16.byte.LB = Rxbuf[Index];
            Index = (Index + 1) % MaxRxbufflen;
            //RxMsgPtr += 2; PayloadPos += 2;
            PayloadPos += 2;
            PayloadPos = PayloadPos % MaxRxbufflen;
        }
        MQTTSerializePublishAck(Tmp16.Val);					// Sending Acknowledge
        return C_INVALID_TOPIC_LEN;					// Max Topic length
    }
	while(i < Strnglen.Val){ Returnables->RcvdTopic[i] = Rxbuf[Index]; Index = (Index + 1) % MaxRxbufflen; ++i;}				// Copy the Received Topic Name
	Returnables->RcvdTopic[i] = '\0';									// Adding null at the end
	PayloadPos = Index;
    //PayloadPos = Strnglen.Val + 2;												// Topic len field, Packet Id
	//RxMsgPtr += Strnglen.Val;
	if(Header.bits.qos > 0){
		//Tmp16.byte.HB = RxMsgPtr[0]; Tmp16.byte.LB = RxMsgPtr[1];
		//RxMsgPtr += 2; PayloadPos += 2;
        Tmp16.byte.HB = Rxbuf[Index];
        Index = (Index + 1) % MaxRxbufflen;
        Tmp16.byte.LB = Rxbuf[Index];
        Index = (Index + 1) % MaxRxbufflen;
		//RxMsgPtr += 2; PayloadPos += 2;
        PayloadPos += 2;
        PayloadPos = PayloadPos % MaxRxbufflen;
    }
	//Returnables->PayloadLen -= PayloadPos;								// Payload length
    Returnables->PayloadLen -= (PayloadPos - StOfPkt);								// Payload length
    //memcpy(Rxpayloadbuffer, RxMsgPtr, Returnables->PayloadLen);
    //if(SubscribeReturnParam.PayloadLen > 100)SubscribeReturnParam.PayloadLen = 100;
    
	i = 0;
    do{
        Rxpayloadbuffer[i] = Rxbuf[Index];
        Index = (Index + 1) % MaxRxbufflen;
    }while(++i < Returnables->PayloadLen);
    
    ReturnValue = SubscribedMessage;											// Received Message Successfully
	if(Header.bits.qos > 0) MQTTSerializePublishAck(Tmp16.Val);					// Sending Acknowledge
	if(Header.bits.dup) ReturnValue = DuplicateMessage;							// Received Message is Duplicate                            
	return ReturnValue;
}
/* Function MQTT_Deserialize_Publish() */

/* Function MQTTSerializePublishAck() - ?? */
static void MQTTSerializePublishAck(UINT16 RPktID)
{	
    MQTTHeader header;
	BYTE TxBuff[4];
	UINT16_VAL Tmp16;
    
	header.All = 0;
	header.bits.type = PUBACK;
	TxBuff[0] = header.All;														// Control Packet
	TxBuff[1] = 2;																// Remaining length
	Tmp16.Val = RPktID;
	TxBuff[2] = Tmp16.byte.HB; TxBuff[3] = Tmp16.byte.LB;
	(*Fun_UART_Data)(TxBuff, 4);												// Send Packet
    
}
/* End Function MQTTSerializePublishAck()*/

/*******************************************************************************
 *                      MQTT SUBSCRIBE ROUTINE
 ******************************************************************************/
/* Function MQTT_SUBSCRIBE() - Subscribes to a topic and checks for data */
static BYTE MQTT_SUBSCRIBE(BYTE *TxBuff, BYTE *TopicToSubscribe)
{	UINT16 Totallen;
	if (!MQTTFlag.Status.IsConnected) return NotConnected;
	if((Totallen = MQTT_SerializeSubscribe(TxBuff, TopicToSubscribe)) == FAIL){
		MQTTFlag.Status.SubscribePktLenFail = SET;
		return SubscribePktLrnError;
	}
	MQTTFlag.Status.SubscribePktLenFail = CLEAR;
    (*Fun_UART_Data)(TxBuff, Totallen);											// Send Connect Packet
    return SUCCESS;
}
/* End Function MQTT_SUBSCRIBE() */

/* Function MQTT_SerializeSubscribe() - ?? */
static UINT16 MQTT_SerializeSubscribe(BYTE *TxBuff, BYTE *TopicToSubscribe)
{	UINT16 DataIndex, MQTT_packetLength;
	MQTTHeader header;
	header.All = 0x02;															// Reserved
	if(MQTT_FindPacketLength(DataIndex = 2 + (strlen((C_Ch)TopicToSubscribe) + 1 + 2)) > MaxTxbuflen)  //Topic length + 2 (length) + 1 (Qos length) +2 Pkt id
		return FAIL;
	header.bits.type = SUBSCRIBE;
	TxBuff[0] = header.All;                                  
	DataIndex = MQTTPacket_encode(&TxBuff[1], DataIndex);     
	TxBuff = &TxBuff[1] + DataIndex;                                        
	MQTT_packetLength = DataIndex + 1;											// Remaining length + Header length
	DataIndex = 0;
	TxBuff[DataIndex++] = HIBYTE(SubTxPacketID);
	TxBuff[DataIndex++] = LOBYTE(SubTxPacketID);
	DataIndex = writeMQTTString((BYTE*)TopicToSubscribe, TxBuff, DataIndex);
	TxBuff[DataIndex++] = Subscribe_Qos;
	return DataIndex + MQTT_packetLength;
}
/* End Function MQTT_SerializeSubscribe()*/

/* Function MQTT_Deserialize_SubAck() - ?? */
static BYTE MQTT_Deserialize_SubAck(UINT16 StOfPkt)
{	UINT16_VAL Tmp16;
	Tmp16.byte.LB = Rxbuf[(StOfPkt + 3)  % MaxRxbufflen];									// LSB
	Tmp16.byte.HB = Rxbuf[(StOfPkt + 2)  % MaxRxbufflen];									// MSB
	if(Tmp16.Val == SubTxPacketID)return SubscriptionSuccessfully;              // Subscribe Successfully
    MQTTFlag.Status.PacketIDNotMatched = SET;
    return PacketIDMisMatch;
	
}
/* End Function MQTT_Deserialize_SubAck() */

/*******************************************************************************
 *                      MQTT UNSUBSCRIBE ROUTINE
 ******************************************************************************/
/* Function MQTT_UNSUBSCRIBE() - Unsubscribes to a topic *
static BYTE MQTT_UNSUBSCRIBE(BYTE *TxBuff, BYTE *TopicToUnsubscribe)
{	UINT16 Totallen;
	if (!MQTTFlag.Status.IsConnected)return NotConnected;
	if((Totallen = MQTT_SerializeUnSubscribe(TxBuff, TopicToUnsubscribe)) == FAIL){
		MQTTFlag.Status.UnSubscribePktLenFail = SET;
		return UnSubscribePktLrnError;
	}
	MQTTFlag.Status.UnSubscribePktLenFail = CLEAR;
	(*Fun_UART_Data)(TxBuff, Totallen);											// Send UnSubscribe Packet
	return SUCCESS;
}
 Function MQTT_UNSUBSCRIBE() */

/* Function MQTT_SerializeUnSubscribe - ?? *
static UINT16 MQTT_SerializeUnSubscribe(BYTE *TxBuff, BYTE *TopicToUnsubscribe)
{	UINT16 DataIndex, MQTT_packetLength;
	MQTTHeader header;
	header.All = 0x02;															// Reserved
	if (MQTT_FindPacketLength(DataIndex = 2 + (strlen((C_Ch)TopicToUnsubscribe) + 2)) > MaxTxbuflen)	// 2 (length) + Topic length +  1 (Qos length) +2 Pkt id
		return FAIL;
	header.bits.type = UNSUBSCRIBE;
	TxBuff[0] = header.All;
	DataIndex = MQTTPacket_encode(&TxBuff[1], DataIndex);
	TxBuff = &TxBuff[1] + DataIndex;
	MQTT_packetLength = DataIndex + 1;											// Remaining length + Header length
	DataIndex = 0;
	TxBuff[DataIndex++] = HIBYTE(SubTxPacketID);
	TxBuff[DataIndex++] = LOBYTE(SubTxPacketID);
	DataIndex = writeMQTTString((BYTE*)TopicToUnsubscribe, TxBuff, DataIndex);
	return DataIndex + MQTT_packetLength;
}
* End Function MQTT_SerializeUnSubscribe */

/* Function MQTT_Deserialize_UnSubAck() - ?? */
static BYTE MQTT_Deserialize_UnSubAck(UINT16 StOfPkt)
{	UINT16_VAL Temp16;
	Temp16.byte.LB = Rxbuf[(StOfPkt+3) % MaxRxbufflen];											// Packet ID LSB
	Temp16.byte.HB = Rxbuf[(StOfPkt+2) % MaxRxbufflen];											// Packet ID MSB
	if(Temp16.Val == SubTxPacketID){
        return UnSubscriptionSuccessfully;											// UnSubscribe Successfully
    }
    return PacketIDMisMatch;
	
}
/* End Function MQTT_Deserialize_UnSubAck() */

/* Function MQTT_Disconnect() - Disconnects */
void MQTT_Disconnect()
{	BYTE TxBuff[2];
	TxBuff[0] = DISCONNECT << 4;												// Control Packet
	TxBuff[1] = 0;																// Remaining length
    MQTTFlag.Status.IsConnected = CLEAR;
	(*Fun_UART_Data)(TxBuff, 2);												// Send Disconnect Packet
}
/* End Function MQTT_Disconnect() */

/* Function MQTT_PingRequest() - Pings Server */
static void MQTT_PingRequest()
{	BYTE TxBuff[2];
	TxBuff[0] = PINGREQ << 4;													// Control Packet
	TxBuff[1] = 0;																// Remaining length
	(*Fun_UART_Data)(TxBuff, 2);												// Send Ping Req Packet
}
/* End Function MQTT_PingRequest() */

/*******************************************************************************
 *                      MQTT GENERAL ROUTINE
 ******************************************************************************/
/* Function MQTT_FindPacketLength() - ?? */
static UINT32 MQTT_FindPacketLength(UINT32 rem_len)
{
	rem_len += 1;																// Header byte
	/* now remaining_length field */
	if (rem_len < 128)
		rem_len += 1;
	else if (rem_len < 16384)
		rem_len += 2;
	else if (rem_len < 2097151)
		rem_len += 3;
	else
		rem_len += 4;
	return rem_len;
}
/* End Function MQTT_FindPacketLength() */

/* Function MQTTPacket_encode() - ?? */
static UINT16 MQTTPacket_encode(BYTE* buf, UINT32 length)
{	UINT16 rc = 0;
	char d;
	do{
		d = length % 128;
		length /= 128;
		/* if there are more digits to encode, set the top bit of this digit */
		if (length > 0)d |= 0x80;
		buf[rc++] = d;
	} while (length > 0);
	return rc;
}
/* End Function MQTTPacket_encode() */

/* Function writeMQTTString() - ?? */
static UINT16 writeMQTTString(BYTE *string, BYTE *buf, UINT16 Position) 
{	BYTE *idp = string;
	UINT16 Count;
	Count = 0;
	Position += 2;																// Skip first two Byte for length of the string
	while (*idp){
		buf[Position++] = *idp++;												// Load string in the supplied buffer
		Count++;
	}
	buf[Position-Count-2] = HIBYTE(Count);										// Load length of the string 
	buf[Position-Count-1] = LOBYTE(Count);
	return Position;															// Length of the String + String
}
/* End Function writeMQTTString() */

/* Function MQTTPacket_Decode() - ?? */
static BYTE MQTTPacket_Decode(BYTE *Rxbuff, UINT16 *value, UINT16 Len)
{	BYTE c;
	UINT16 Multiplier, len;
	Multiplier = 1;
	*value = len = 0;
	do{
		if (len > 4) return 100;												// Error
		c = Rxbuff[Len];
        Len = (Len + 1) % MaxRxbufflen;
        len++;
		*value += (c & 127) * Multiplier;
		Multiplier *= 128;
	}while ((c & 128) != 0);
	return len;
}
/* End Function MQTTPacket_Decode() */

/*******************************************************************************
 *                      MQTT SEND ROUTINE
 ******************************************************************************/

/*******************************************************************************
 *                      MQTT Receiving ROUTINE
 ******************************************************************************/
/* Function MQTT_Message_Handling() - State machine */
static BYTE MQTT_Message_Handling(BYTE BlockRcvPkt, MQTT_RETURNABLES *Returnables)
{	BYTE Response, PtrIndex;
    UINT16 StartOfPkt;
	BYTE  ControlPacketType;
    
    ControlPacketType = StartOfPkt = PtrIndex = 0;
    Response = MQTT_ReadPacket(&ControlPacketType, &PtrIndex, &StartOfPkt, Returnables);
	if(Response){
        if(BlockRcvPkt == 1){
            if(ControlPacketType        == PUBLISH){MQTTFlag.Status.BufferFull = 1;    ControlPacketType = WAITFORPUBACK;}
            else if(ControlPacketType   == SUBACK){     ControlPacketType = WAITFORPUBACK;}
            else if(ControlPacketType   == UNSUBACK){   ControlPacketType = WAITFORPUBACK;}
            else MQTTFlag.Status.BufferFull = 0;
        }
        else if(BlockRcvPkt == 2){
            if(ControlPacketType        == PUBLISH){MQTTFlag.Status.BufferFull = 1;    ControlPacketType = WAITFORPUBACK;}
        }
		switch(ControlPacketType){
			case CONNACK:
				Response = MQTT_Deserialize_Connack(StartOfPkt);
				break;
			case PUBACK:
				Response = MQTT_Deserialize_PubAck(StartOfPkt);
				break;
			case SUBACK:
				Response = MQTT_Deserialize_SubAck(StartOfPkt);
				break;
			case PUBLISH:
                Response = MQTT_Deserialize_Publish(PtrIndex, StartOfPkt, Returnables);					
				break;
			case UNSUBACK:
				Response = MQTT_Deserialize_UnSubAck(StartOfPkt);
				break;
			case NETWORK_CLOSED:
				Response = CONNECTION_CLOSED; MQTTFlag.Status.ConnectionClosed = SET;
				break;
			case PINGRESP:
				Response = PINGRESP;
				break;
            case WAITFORPUBACK:
                Response = CLEAR;
                break;
			default:
				Response = INVALID_COMMAND_RESPONSE; MQTTFlag.Status.InvalidResponse = SET;
				break;
		}
	}
	return Response;
}
/* End Function MQTT_Message_Handling() */

/* Function MQTT_ReadPacket() */
static BYTE MQTT_ReadPacket(BYTE  *ControlPacketType, BYTE *PtrIndex, UINT16 *PrevRxcnt, MQTT_RETURNABLES *Returnables)
{	
    UINT16 Len, ReturnValue, HeadIndex, TailIndex, ValidForParsing = 0, ResetPtr, Paylen;
    
    ReturnValue = Paylen = CLEAR;
    
    
    HeadIndex = *ProcessedRxCnt;
    TailIndex = *RcvCount;
        
	//if(!(*RcvCount >= 2 + ProcessedRxCnt)) return 0;                            // Packet Not yet Received
    
    if(*WaitForRecTimeout)ResetPtr  = 1;
    else ResetPtr  = 0;
    
    if(IsMqttConnectionClosed()){
        ValidForParsing = 0;
        ReturnValue     =  NETWORK_CLOSED;
    }   
    else if(TailIndex < HeadIndex){
        Len  = MaxRxbufflen - HeadIndex;
        Len += TailIndex;
        if(Len >= 2){
            ValidForParsing = 1;
        }
    }
    else if(TailIndex > HeadIndex){
        Len  = TailIndex - HeadIndex;
        if(Len >= 2){
            ValidForParsing = 1;
        }
    }
    else ValidForParsing = 0;
    
    if(ValidForParsing){
        *ControlPacketType = ((Rxbuf[HeadIndex] & 0xF0) >> 4);                 // Received Control Packet Type
        HeadIndex  = (HeadIndex + 1) % MaxRxbufflen;
        if(CheckConnectionPakt(ControlPacketType)){
            *PtrIndex = MQTTPacket_Decode(Rxbuf, &Paylen, HeadIndex);
            if(*PtrIndex == 100){
                ReturnValue = INVALID_COMMAND_RESPONSE;
                *RcvCount = *ProcessedRxCnt = CLEAR;
                
            }
            else{
                if(!Paylen){
                    if(*ControlPacketType == (PINGRESP << 4)){
                        *ProcessedRxCnt += 2;
                        ReturnValue = SUCCESS; 
                    }
                    else{
                        // Wait
                    }
                }
                else{
                    if(Len >= Paylen){
                        *PrevRxcnt = *ProcessedRxCnt;
                        if(*ControlPacketType == PUBLISH){
                            *ProcessedRxCnt += *PtrIndex + Paylen + 1;
                            Returnables->PayloadLen = Paylen;
                        }
                        else{
                            *ProcessedRxCnt += 2 + Paylen;
                        }
                        *ProcessedRxCnt = *ProcessedRxCnt % MaxRxbufflen;
                        ReturnValue = SUCCESS;	//Complete Packet Received
                        if(ResetPtr){
                            *RcvCount = *ProcessedRxCnt = CLEAR;
                        }
                    }
                    else{
                        // Wait
                    }
                }
            }
        }
        else{
            *RcvCount = *ProcessedRxCnt = CLEAR;
            ReturnValue = 1;
        }
        
    }
    else{
        
    }
    
    return ReturnValue;
/*
            if(!Paylen){ if(*ControlPacketType == (PINGRESP << 4)) return SUCCESS; }
            if(Paylen <= (MaxRxbufflen - ProcessedRxCnt)){
                if((*RcvCount - (ProcessedRxCnt + 1 + *PtrIndex)) >= Paylen){
                    *PrevRxcnt = ProcessedRxCnt;
                    ProcessedRxCnt += 1 + *PtrIndex + Paylen;
                    if((*RcvCount == MaxRxbufflen) && (ProcessedRxCnt == MaxRxbufflen)){
                        *RcvCount = ProcessedRxCnt = CLEAR;
                    }
                    if(Returnables)Returnables->PayloadLen = Paylen;
                    return SUCCESS;	//Complete Packet Received
                }
            }else{*RcvCount = ProcessedRxCnt = CLEAR;} 
        }else{*RcvCount = ProcessedRxCnt = CLEAR;} 
    }
    return ReturnValue;
*/
}
/* End Function MQTT_ReadPacket() */


static BYTE IsMqttConnectionClosed()
{
    BYTE *Ptr1;

    if(CheckStringasBinarySearch(Rxbuf, MaxRxbufflen, (C_Ch)"CLOSED",&Ptr1)){
        return SUCCESS;
    }
    else return CLEAR;
}

static BYTE CheckConnectionPakt(BYTE *ControlPaktType)
{
    BYTE ret;
    
    if(*ControlPaktType == CONNACK)ret = SUCCESS;
    else if(*ControlPaktType == PUBACK)ret = SUCCESS;
    else if(*ControlPaktType == SUBACK)ret = SUCCESS;
    else if(*ControlPaktType == PUBLISH)ret = SUCCESS;
    else if(*ControlPaktType == UNSUBACK)ret = SUCCESS;
    else if(*ControlPaktType == NETWORK_CLOSED)ret = SUCCESS;
    else if(*ControlPaktType == PINGRESP)ret = SUCCESS;
    else ret = CLEAR;
    return ret;
}


