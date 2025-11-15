#ifndef MQTT_H
#define	MQTT_H
/*******************************************************************************
                                INCLUDE FILES
 ******************************************************************************/
#include <xc.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../Utilities-Driver/Utility.h"
#include "../Delay-Driver/Delay.h"
/*******************************************************************************
                            CONSTANTS
 ******************************************************************************/

#define TRUE                    1
#define FALSE                   0

#define SUCCESS                 1
#define FAIL                    0

#define SET                     1
#define CLEAR                   0

//typedef const char * C_Ch;

#define BYTE_SIZE_12            (BYTE)12      //MAX_TOPIC_LEN, MAX_MQTT_USERNAME

#define HIBYTE(w)   ((BYTE) ((((WORD) (w)) >> 8) /* & 0xFF*/)) 
#define LOBYTE(w)   ((BYTE) (w)) 

#define MQTT_PROTOCOL_NAME      "MQTT"          //ShouldNot Change
#define MQTT_VERSION            4               //Shoudl not Change //Version of MQTT to be used.  3 = 3.1 4 = 3.1.1
#define keepAliveInterval       32767
#define Cleansession            1


#define willFlag                0
#define WillTopicName           "Will TOpic"                        //The LWT topic to which the LWT message will be published
#define WillMessage             "OFFLINE"                              //The LWT payload. 
#define WillRetained            0                //The retained flag for the LWT message 
#define WillQos                 0   

#define Publish_Qos             1
#define Publish_Retained        1   
#define Publish_DUP             0

#define Subscribe_Qos           1



//MQTT Control Packet type - Fixed header
enum{ CONNECT = 1, CONNACK, PUBLISH, PUBACK, PUBREC, PUBREL, PUBCOMP, SUBSCRIBE, SUBACK, UNSUBSCRIBE,
      UNSUBACK, PINGREQ, PINGRESP, DISCONNECT, NETWORK_CLOSED, WAITFORPUBACK 
};

enum{ Connecting = 0, Publishing, Subscribing, Unsubscribing, MessageHandling };

/*******************************************************************************
                            STRUCTURE DECLARATION
 ******************************************************************************/
// Variable Definitions
typedef union
{
	BYTE All;	                /**< the whole byte */
	struct
	{
		BYTE retain : 1;		/**< retained flag bit */
		BYTE qos    : 2;		/**< QoS value, 0, 1 or 2 */
		BYTE dup    : 1;		/**< DUP flag bit */
		BYTE type   : 4;		/**< message type nibble */
	}bits;
}MQTTHeader;

typedef union
{
	UINT16 All;
	struct
	{
		BYTE IsConnected            :   1;
        BYTE ConnectionRefused      :   1;
        BYTE SessionPresent         :   1;
        BYTE ConnectionClosed       :   1;
        BYTE ConnectPktLenFail      :   1;
		BYTE PublishPktLenFail      :   1;
		BYTE SubscribePktLenFail    :   1;
		BYTE UnSubscribePktLenFail  :   1;
		BYTE PacketIDNotMatched     :   1;
		BYTE ResponseTimeOut        :   1;
		BYTE InvalidStateError      :   1;
        BYTE TimeOutOccured         :   1;   
        BYTE BufferFull             :   1;
		BYTE InvalidResponse        :   1;
    }Status;
}MQTTStatus;

typedef union
{
	BYTE All;                               /**< all connect flags */
	struct
	{
		BYTE Reserved       : 1;	/**< unused */
		BYTE cleansession   : 1;	/**< cleansession flag */
		BYTE will           : 1;	/**< will flag */
		BYTE willQoS        : 2;	/**< will QoS value */
		BYTE willRetain     : 1;	/**< will retain setting */
		BYTE password       : 1; 	/**< 3.1 password */
		BYTE username       : 1;    /**< 3.1 user name */
	}bits;
}MQTTConnectFlags;                         /**< connect flags byte */

/******************************************************************************/
// Data required to connect to the server - user given
typedef struct
{	UINT32  ClientID;
	BYTE    Username[BYTE_SIZE_12];
	BYTE    Password[BYTE_SIZE_12];
}MQTT_CONNECT_CREDENTIALS;

typedef struct{
    UINT16 *RcvCount;
    BYTE *Rxbuf, *RxPayloadbuffer;
    UINT16 TransmitTimeOut, FuncCallTim, LRxbufferlen, LMaxTxbuflen;
    BYTE *WaitForGsmRecTimeout;
    UINT16 *HEAD;
}MQTT_STACK_CREDENTIALS;

/**
 * PUBLISH
 */
// Structure returned by SendDataToServer - User processes this information to take the next step
typedef struct{
    BYTE *Txbuff, *TopicTOPublish, *TxPayload, BlockSubScrb;
    BYTE Settings;                                                              /*Bit 0 - Retained*/
    UINT16  ActualPayloadlen;
    MQTT_CONNECT_CREDENTIALS *ConnectData;
}MQTT_PUBLISH_CREDENTIALS;

/**
 * SUBSCRIBE 
 */
typedef struct{
    BYTE *Txbuff, *SubscribeTopic, NeedForSubscription;
    MQTT_CONNECT_CREDENTIALS *ConnectData;
}MQTT_SUBSCRIBE_CREDENTIALS;

typedef struct{
	//For Receive Msg From Server
    UINT8_VAL   ErrorFlags;                                                     // Connection Refused, Internal Error
    UINT16      PayloadLen;
	BYTE        Response, *RxPayloadbuffer;
    BYTE        RcvdTopic[BYTE_SIZE_12];
}MQTT_RETURNABLES;

/**
 * UNSUBSCRIBE 
 */
typedef struct{
    MQTT_CONNECT_CREDENTIALS *ConnectData;
    BYTE *Txbuff, *UnSubscribeTopic;
}MQTT_UNSUBSCRIBE_CREDENTIALS;

typedef struct
{
    BYTE        Response;                       // See Response Codes and definitions
	UINT8_VAL   ErrorFlags;						// Connection Refused, Internal Error, TimeOutOccured, ConnectionClosed
}MQTT_UNSUBSCRIBE_RETURNABLES;

/*******************************************************************************
                            FUNCTION DECLARATION
 ******************************************************************************/
typedef void (*Send_UART_Text)(BYTE *Ptr);										// Ends with 0
typedef void (*Send_UART_Data)(BYTE *Ptr, UINT16 Length);						// Length has to be specified

void    Init_MQTT_Stack(Send_UART_Text fTxtPtr, Send_UART_Data fDatPtr, MQTT_STACK_CREDENTIALS *LMqttcreds);
void    ReInItMQTTStack(void);
void    MQTT_Disconnect();
void    StopGettingData(MQTT_UNSUBSCRIBE_CREDENTIALS *UnsubCredentials, MQTT_UNSUBSCRIBE_RETURNABLES *UnsubReturnables);
void    SendDataToServer(MQTT_PUBLISH_CREDENTIALS *PublishCredentials, MQTT_RETURNABLES *PubReturnables);
void    GetDataFromServer(MQTT_SUBSCRIBE_CREDENTIALS *Subcredentials, MQTT_RETURNABLES *SubscribeReturnables);
//BYTE CheckStringasBinarySearch(BYTE *RcvDataBuffer, UINT16 RcvBufferlen, C_Ch StrngSearch, BYTE **StrPtr);
/*******************************************************************************
                            ERROR CODES
 ******************************************************************************/
//Error Codes
#define MqttError                   199
#define ConnectPktLenError          200
#define ConnectingError             201
#define PublishPktLenError          202
#define SubscribePktLrnError        203
#define UnSubscribePktLrnError      204
#define INVALID_COMMAND_RESPONSE    205     //Unknown Response from Server
#define CONNECTION_CLOSED           206     //Server Closed Autoamtically
#define C_INVALID_TOPIC_LEN         207     
#define PacketIDMisMatch            208     //
#define C_InvalidState              250

//Not For Users
#define AlreadyConnected            0
#define NotConnected                0
#define ConnectSuccessfully         20
#define PublishSuccessfully         21
#define SubscribedMessage           22

#define SubscriptionSuccessfully    23
#define UnSubscriptionSuccessfully  24
#define DuplicateMessage            25
#define C_ServerRespTimeOut         26
#define NoRxMessage                 30
#define ServerTimeOut               31

#define C_TimeOutOccured            32
#define C_DataReceived              33

#endif	/* MQTT_H */

