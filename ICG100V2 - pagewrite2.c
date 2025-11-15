
/****************************************************************************************************************************************/
/* General Purpose PLC																													*/
/* Designed by - A.Ganesh Raja & Dinesh																									*/
/* Hardware - 24FJ64GA308                                                                                                               */
/* Display - 2 Line LCD Display, 16 LED's          																						*/
/* Version - 2.0																														*/
/* Date Created - 29/6/2018																												*/
/* Last Updated - 22/4/2019		        		   																						*/
/* Features			 			  																										*/
/*	1. Analog: 4-20mA input 4 nos																										*/
/*	2. Digital Inputs/Outputs: 8 nos each																								*/
/*	3. RTC, EEPROM, Additional flash																									*/
/*  4. Isolated RS485/MODBUS for interfacing additional devices - 100 Words Maximum														*/
/*  5. 2 Line 16 Chr LCD display																										*/
/*  6. GSM/GPRS Modem for communication to server and cell phones																		*/
/*  7. Remote monitoring of Analog and Digital Inputs/Outputs - Outputs can be remotely turned ON										*/
/****************************************************************************************************************************************/

// CONFIG4
#pragma config DSWDTPS = DSWDTPS1F      // Deep Sleep Watchdog Timer Postscale Select bits (1:68719476736 (25.7 Days))
#pragma config DSWDTOSC = LPRC          // DSWDT Reference Clock Select (DSWDT uses LPRC as reference clock)
#pragma config DSBOREN = OFF            // Deep Sleep BOR Enable bit (DSBOR Disabled)
#pragma config DSWDTEN = OFF            // Deep Sleep Watchdog Timer Enable (DSWDT Disabled)
#pragma config DSSWEN = OFF             // DSEN Bit Enable (Deep Sleep operation is always disabled)

// CONFIG3
#pragma config WPFP = WPFP63            // Write Protection Flash Page Segment Boundary (Page 52 (0xFC00))
#pragma config VBTBOR = OFF             // VBAT BOR enable bit (VBAT BOR disabled)
#pragma config SOSCSEL = ON             // SOSC Selection bits (SOSC circuit selected)
#pragma config WDTWIN = PS25_0          // Watch Dog Timer Window Width (Watch Dog Timer Window Width is 25 percent)
#pragma config BOREN = OFF              // Brown-out Reset Enable (Brown-out Reset Disabled)
#pragma config WPDIS = WPDIS            // Segment Write Protection Disable (Disabled)
#pragma config WPCFG = WPCFGDIS         // Write Protect Configuration Page Select (Disabled)
#pragma config WPEND = WPENDMEM         // Segment Write Protection End Page Select (Write Protect from WPFP to the last page of memory)

// CONFIG2
#pragma config POSCMD = NONE            // Primary Oscillator Select (Primary Oscillator Disabled)
#pragma config BOREN1 = DIS             // BOR Override bit (BOR Disabled [When BOREN=0])
#pragma config IOL1WAY = OFF            // IOLOCK One-Way Set Enable bit (The IOLOCK bit can be set and cleared using the unlock sequence)
#pragma config OSCIOFCN = ON            // OSCO Pin Configuration (OSCO/CLKO/RC15 functions as port I/O (RC15))
#pragma config FCKSM = CSDCMD           // Clock Switching and Fail-Safe Clock Monitor Configuration bits (Clock switching and Fail-Safe Clock Monitor are disabled)
#pragma config FNOSC = FRCPLL           // Initial Oscillator Select (Fast RC Oscillator with PLL module (FRCPLL))
#pragma config ALTVREF = DLT_AV_DLT_CV  // Alternate VREF/CVREF Pins Selection bit (Voltage reference input, ADC =RA9/RA10 Comparator =RA9,RA10)
#pragma config IESO = OFF               // Internal External Switchover (Disabled)

// CONFIG1
#pragma config WDTPS = PS16384          // Watchdog Timer Postscaler Select (1:16,384)
#pragma config FWPSA = PR128            // WDT Prescaler Ratio Select (1:128)
#pragma config FWDTEN = WDT_SW          // Watchdog Timer Enable (WDT controlled with the SWDTEN bit)
#pragma config WINDIS = OFF             // Windowed WDT Disable (Standard Watchdog Timer)
#pragma config ICS = PGx1               // Emulator Pin Placement Select bits (Emulator functions are shared with PGEC1/PGED1)
#pragma config LPCFG = OFF              // Low power regulator control (Disabled)
#pragma config GWRP = OFF               // General Segment Write Protect (Disabled)
#pragma config GCP = OFF                // General Segment Code Protect (Code protection is disabled)
#pragma config JTAGEN = OFF             // JTAG Port Enable (Disabled)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.


#include "ICG100V2.h"


/* EEPROM data layout */
// Timers / Setpoints
// (0)0x00:Analog0 SPL, 			(1)0x02:Analog0 SPH,			(2)0x04:Analog0 SPLL,			(3)0x06:Analog0 SPHH,
// (4)0x08:Analog1 SPL,	 			(5)0x0a:Analog1 SPH 			(6)0x0c:Analog1 SPLL	 		(7)0x0e:Analog1 SPHH,
// (8)0x10:Analog2 SPL, 			(9)0x12:Analog2 SPH,			(10)0x14:Analog2 SPLL, 			(11)0x16:Analog2 SPHH,
// (12)0x18:Analog3 SPL,	 		(13)0x1a:Analog3 SPH, 			(14)0x1c:Analog3 SPLL, 			(15)0x1e:Analog3 SPHH,
// (16)0x20:Analog4 SPL,	 		(17)0x22:Analog4 SPH, 			(18)0x24:Analog4 SPLL, 			(19)0x26:Analog4 SPHH,
// (20)0x28:Analog5 SPL,	 		(21)0x2a:Analog5 SPH, 			(22)0x2c:Analog5 SPLL, 			(23)0x2e:Analog5 SPHH,
// (24)0x30:Analog6 SPL,	 		(25)0x32:Analog6 SPH, 			(26)0x34:Analog6 SPLL, 			(27)0x36:Analog6 SPHH,
// (28)0x38:Analog7 SPL,	 		(29)0x3a:Analog7 SPH, 			(30)0x3c:Analog7 SPLL, 			(31)0x3e:Analog7 SPHH,
// (32)0x40:An#0 SPOut/Mode,		(33)0x42:An#1 SPOut/Mode,		(34)0x44:An#2 SPOut/Mode,		(35)0x46:An#3 SPOut/Mode
// (36)0x48:An#4 SPOut/Mode,		(37)0x4a:An#5 SPOut/Mode,		(38)0x4c:An#6 SPOut/Mode,		(39)0x4e:An#7 SPOut/Mode
// (40)0x50:An#0 AlmOut/Mode,		(41)0x52:An#1 AlmOut/Mode, 		(42)0x54:An#2 AlmOut/Mode,		(43)0x56:An#3 AlmOut/Mode,
// (44)0x58:An#4 AlmOut/Mode,		(45)0x5a:An#5 AlmOut/Mode, 		(46)0x5c:An#6 AlmOut/Mode,		(47)0x5e:An#7 AlmOut/Mode,
// (48)0x60:RF#0 SPL, 				(49)0x62:RF#0 SPH,		 		(50)0x64:RF#1 SPL,				(51)0x66:RF#1 SPH,
// (52)0x68:RF#2 SPL,				(53)0x6a:RF#2 SPH,				(54)0x6c:RF#3 SPL,				(55)0x6e:RF#3 SPH,
// (56)0x70:RF#4 SPL,				(57)0x72:RF#4 SPH,		 		(58)0x74:RF#5 SPL,				(59)0x76:RF#5 SPH,
// (60)0x78:RF#6 SPL,				(61)0x7a:RF#6 SPH,				(62)0x7c:RF#7 SPL,				(63)0x7e:RF#7 SPH,
// (64)0x80:RFSPMode#0/Relay		(65)0x82:RFSPMode#1/Relay		(66)0x84:RFSPMode#2/Relay		(67)0x86:RFSPMode#3/Relay
// (68)0x88:RFSPMode#4/Relay		(69)0x8a:RFSPMode#5/Relay		(70)0x8c:RFSPMode#6/Relay		(71)0x8e:RFSPMode#7/Relay
// (72)0x90:AnalogChannels          (73)0x92:ConfFlowChan(DigMSB/An)(74)0x94:SystemSettings			(75)0x96:Log Interval
// (76)0x98:Comm.Interval			(77)0x9a:SMS Interval	    	(78)0x9c:RS485 SlaveID	        (79)0x9e:Brightness

// System Settings: .0:Send SMS For Alarms, .1:RS485 Master, .2:Time Sync, .3: TimeUpdateFrmServer, .4: TimeUpdateFrmModem,
//					.5-AlternateGPRSSetting, .6:Enable the diagnostic screen,  .7-15:Reserved

// User Parameters Setting
// (80)0xa0:AN#0 4mA Value			(81)0xa2:AN#0 20mA Value		(82)0xa4:AN#1 4mA Value			(83)0xa6:AN#1 20mA Value
// (84)0xa8:AN#2 4mA Value			(85)0xaa:AN#2 20mA Value		(86)0xac:AN#3 4mA Value			(87)0xae:AN#3 20mA Value
// (88)0xb0:AN#4 4mA Value			(89)0xb2:AN#4 20mA Value		(90)0xb4:AN#5 4mA Value			(91)0xb6:AN#5 20mA Value
// (92)0xb8:AN#6 4mA Value			(93)0xba:AN#6 20mA Value		(94)0xbc:AN#7 4mA Value			(95)0xbe:AN#7 20mA Value
// (96)0xc0:Fl.K#0					(97)0xc2:Fl.K#1					(98)0xc4:Fl.K#2					(99)0xc6:Fl.K#3
// (100)0xc8:Fl.K#4					(101)0xca:Fl.K#5				(102)0xcc:Fl.K#6				(103)0xce:Fl.K#7
// (104)0xd0:Dig.Fl.KUnits(l/p or p/Lt) 2bits per channel (00:P/m3, 01:P/Lt, 10:L/p, 11:m3/p)
// (105)0xd2:AnalogDP(2bits each)	(106)0xd4:RFDP(2 bits each)	    (107)0xd6:TFDP(2 bits each)
// (108)0xd8:AnalogFlowKUnits 2 bits per channel (00:/Hr, 01:/min, 1X:/sec)
// (109)0xda:SerialCommParam(Mas./Slave Baud Rate, parity etc)		(110)0xdc:RemoteRelayControl	(111)0xde:Reserved

// Analog Calibration
// (112)0xe0:AN#0 Clb 4mA			(113)0xe2:AN#0 Clb 20mA			(114)0xe4:AN#1 Clb 4mA			(115)0xe6:AN#1 Clb 20mA
// (116)0xe8:AN#2 Clb 4mA			(117)0xea:AN#2 Clb 20mA			(118)0xec:AN#3 Clb 4mA			(119)0xee:AN#3 Clb 20mA
// (120)0xf0:AN#4 Clb 4mA			(121)0xf2:AN#4 Clb 20mA			(122)0xf4:AN#5 Clb 4mA			(123)0xf6:AN#5 Clb 20mA
// (124)0xf8:AN#6 Clb 4mA			(125)0xfa:AN#6 Clb 20mA			(126)0xfc:AN#7 Clb 4mA			(127)0xfe:AN#7 Clb 20mA

// User Title and Units Settings
// (128)0x100-103:Title#0			(129)0x104-107:Units#0			(130)0x108-10b:Title#1			(131)0x10c-10f:Units#1
// (132)0x110-113:Title#2			(133)0x114-117:Units#2			(134)0x118-11b:Title#3			(135)0x11c-11f:Units#3
// (136)0x120-123:Title#4			(137)0x124-127:Units#4			(138)0x128-12b:Title#5			(139)0x12c-12f:Units#5
// (140)0x130-133:Title#6			(141)0x134-137:Units#6			(142)0x138-13b:Title#7			(143)0x13c-13f:Units#7
// (144)0x140-143:Fl.Title#0		(145)0x144-147:Fl.Units#0		(146)0x148-14b:Fl.Title#1		(147)0x14c-14f:Fl.Units#1
// (148)0x150-153:Fl.Title#2		(149)0x154-157:Fl.Units#2		(150)0x158-15b:Fl.Title#3		(151)0x15c-15f:Fl.Units#3
// (152)0x160-163:Fl.Title#4		(153)0x164-167:Fl.Units#4		(154)0x168-16b:Fl.Title#5		(155)0x16c-16f:Fl.Units#5
// (156)0x170-173:Fl.Title#6		(157)0x174-177:Fl.Units#6		(158)0x178-17b:Fl.Title#7		(159)0x17c-17f:Fl.Units#7
// (160)0x180-183:RS485.Title#0		(161)0x184-187:RS485.Units#0	(162)0x188-18b:RS485.Title#1	(163)0x18c-18f:RS485.Units#1
//	...
// (356)0x490-493:RS485.Title#98	(357)0x494-497:RS485.Units#98	(358)0x498-49b:RS485.Title#99	(359)0x49c-49f:RS485.Units#99

// Analog Sensor ID's
// (360)0x4a0-4a3:An#0 SID			(361)0x4a4-4a7:An#1 SID			(362)0x4a8-4ab:An#2 SID			(363)0x4ac-4af:An#3 SID
// (364)0x4b0-4b3:An#4 SID			(365)0x4b4-4b7:An#5 SID			(366)0x4b8-4bb:An#6 SID			(367)0x4bc-4bf:An#7 SID
// Flow Sensor ID's
// (368)0x4c0-4c3:Fl#0 SID			(369)0x4c4-4c7:Fl#1 SID			(370)0x4c8-4cb:Fl#2 SID			(371)0x4cc-4cf:Fl#3 SID
// (372)0x4d0-4d3:Fl#4 SID			(373)0x4d4-4d7:Fl#5 SID			(374)0x4d8-4db:Fl#6 SID			(375)0x4dc-4df:Fl#7 SID
// RS 485 Sensor ID's (100 Parameters Max)
// (376)0x4e0-4e3:RS.#0 SID			(377)0x4e4-4e7:RS.#1 SID		(378)0x4e8-4eb:RS.#2 SID		(379)0x4ec-4ef:RS.#3 SID
// ...
// (472)0x660-663:RS.#96 SID		(473)0x664-667:RS.#97 SID		(474)0x668-66b:RS.#98 SID		(475)0x66e-66f:RS.#99 SID

// Metrics
// Analog// 35.167.187.17 1883
// (476)0x670-671:An#0 Metric		(477)0x672-673:An#1 Metric		(478)0x674-675:An#2 Metric		(479)0x676-677:An#3 Metric
// (480)0x678-679:An#4 Metric		(481)0x67a-67b:An#5 Metric		(482)0x67c-67d:An#6 Metric		(483)0x67e-67f:An#7 Metric
// Flow
// (484)0x680-681:Fl#0 Metric		(485)0x682-683:Fl#1 Metric		(486)0x684-685:Fl#2 Metric		(487)0x686-687:Fl#3 Metric
// (488)0x688-689:Fl#4 Metric		(489)0x68a-68b:Fl#5 Metric		(490)0x68c-68d:Fl#6 Metric		(491)0x68e-68f:Fl#7 Metric
// RS485
// (492)0x690-691:RS#0 Metric		(493)0x692-693:RS#1 Metric		(494)0x694-695:RS#2 Metric		(495)0x696-697:RS#3 Metric
// ...
// (588)0x750-751:RS#96 Metric		(589)0x752-753:RS#97 Metric		(590)0x754-755:RS#98 Metric		(591)0x756-757:RS#99 Metric


// RS 485 Queries - 20 Max
// (592)0x758-75b: Query#0:	SlaveID#0(1byte) St.Address#0(2Bytes), Length#0(1 Byte)
// (593)0x75c-75f: Query#1:	SlaveID#1(1byte) St.Address#1(2Bytes), Length#1(1 Byte)
// ...
// (611)0x7a4-7a7: Query#19:SlaveID#19(1Byte) St.Address#19(2Bytes), Length#19(1 Byte)

// RS485 Input Datatype/DP: .0-.1:DP(2bits), .2-.7:Input Data Type (6bits)
// Input Data Type: 0:UINT16(MSB LSB), 1:SINT16(MSB LSB), 2:UINT32(MSB LSB), 3:SINT32(MSB LSB), 4:float(MSB LSB,
//					5:UINT16(LSB MSB), 6:SINT16(LSB MSB), 7:UINT32(LSB MSB), 8:SINT32(LSB MSB), 9:float(LSB MSB)
//					10:Double float(MSB LSB), 11:Double float(LSB MSB)
// (612)0x7a8-7a9:InDataType/DP#0(LSB),#1(MSB), (613)0x7aa-7ab:InDataType/DP#2(LSB),#3(MSB)
// ...
// (660)0x808-809:InDataType/DP#96,#97			(661)0x80a-80b:InDataType/DP#98,#99
// 662 - 711: 0x80c-0x86f: Reserved...

// Communication Parameters
// (712)0x870-873:UnitID			(713)0x874-877:IPAddr#0			(714)0x878-87b:IPAddr#1			(715)0x87c-87f:Port#0
// (716)0x880-883:Port#1			(717)0x884-887:SIM#1,SIM#0		(718)0x888-88b:PeriodicSMSConfig(719)0x88c-88f:RTU Mode
// Phone
// (720)0x890-89F:Phone#0			(721)0x8a0-8aF:Phone#1			(722)0x8b0-8bF:Phone#2			(723)0x8c0-8cF:Phone#3
// (724)0x8d0-8dF:Phone#4			(725)0x8e0-8eF:Phone#5			(726)0x8f0-8fF:Phone#6			(727)0x900-90F:Phone#7
// (728)0x910-91F:Phone#8			(729)0x920-92F:Phone#9
// APN
// (730)930-93F:APN#0
// (731)940-94F:APN#1
//Domain
// (732)950-95F: Domain#1
// (733)960-96F: Domain#2
// Site Details
// (734)970-97F:Site Details
//// MQTT Topic
// (735)980-98F: Topic#1
// (736)990-99F: Topic#2
// (737)9a0-9aF: Topic#3
// (738)9b0-9bF: Topic#4
// (739)9c0-9cF: Topic#5
// (740)9d0-9dF: Mqtt Username
// (741)9e0-9eF: Mqtt Password
// Alarm messages Configuration
// (742)9f0-9f3: Alarm Enabled for SMS. To compare Alarms[0] to Alarms[3]
// (743)9f4-9f7: Alarm Enabled for SMS. To compare Alarms[4] to Alarms[7]
// (744)9f8-9fb: Periodic Snap shot metric activation config 1     
// (745)9fc-9fF: Periodic Snap shot metric activation config 2
// (746)9a0-9aF: Alarm Msg#1
// (747)9b0-9bF: Alarm Msg#2
// (748)9c0-9cF: Alarm Msg#3
// .
// .
// .
// (809)d90-d9F: Alarm Msg#64
// (810)Da0-Da3: Alarm that need to be sent to server Alarms[0] to Alarms[3]
// (811)Da4-DaF: Alarm that need to be sent to server Alarms[4] to Alarms[7]
// (812) SetRTC
// (813) EraseRecord
// (814) Set TF#1
// (815) Set TF#2
// (816) Set TF#3
// (817) Set TF#4
// (818) Set TF#5
// (819) Set TF#6
// (820) Set TF#7
// (821) Set TF#8
// (822) Enter Modem Cmds
// Power Fail
// 0xE00:Power
/* End EEPROM layout */

/* Analog Inputs */
// AN0:Reserved...,			AN1:Reserved...             AN2:Reserved...,			AN3:Reserved...,
// AN4:Reserved...,			AN5:Not Available,			AN6:Reserved...,			AN7:Analog#7,
// AN8:Analog#6,			AN9:Analog#5...,			AN10:Analog#4..,			AN11:Analog#3...,
// AN12:Analog#2...,		AN13:Analog#1...,			AN14:Analog#0,

/* LED Positions */
// Switched by RE4
// 0:Relay8, 		1:Relay7,		2:Relay6, 		3:Relay5
// 4:Relay4,		5:Relay3,		6:Relay2,		7:Relay1
// Switched by RE5
// 0:Timer,			1:Warning,		2:Alarm,		3:Power ON
// 4:Modem Error,	5:ModemOn,		6:Network,		7:Signal

/* Input and Output Definitions */
// Inputs	 Function
//  0: RD15 - I/p#0
//  1: RD14 - I/p#1
//  2. RD13 - I/p#2
//  3. RD12 - I/p#3
//  4. RD8 - I/p#4
//  5. RD9 - I/p#5
//  6. RD10 - I/p#6
//  7. RD11 - I/p#7

/* PeriodicSMSConfig */
// 16 bit variable each bit is corresponding to the each channel. LSB Analog Channel and MSB Digital Channel

/* DefinedSMSAlarms - 64 bit number stored as 2 32 bit numbers. Each bit corresponds to a alarm that will trigger a SMS */
// 64 bit variable stored as 8 byte array each bit is corresponding to an alarm

/* DefinedServerAlarms - 64 bit number stored as 2 32 bit numbers. Each bit corresponds to a alarm that will be sent to the server */
// 64 bit variable stored as 8 byte array each bit is corresponding to an alarm

// Local Outputs (8 Nos)
//  0. RE8 - O/p#0
//  1. RE7 - O/p#1
//  2. RE6 - O/p#2
//  3. RE5 - O/p#3
//  4. RE4 - O/p#4
//  5. RE3 - O/p#5
//  6. RE2 - O/p#6
//  7. RE1 - O/p#7

/* Alarm Flags Position

// General Alarms / Messages
// 0 - AN0 Alarm	(0.0)
// 1 - AN1 Alarm	(0.1)
// 2 - AN2 Alarm	(0.2)
// 3 - AN3 Alarm	(0.3)
// 4 - AN4 Alarm	(0.4)
// 5 - AN5 Alarm	(0.5)
// 6 - AN6 Alarm	(0.6)
// 7 - AN7 Alarm	(0.7)

// 8 -  Fl#0 Alarm	(1.0)
// 9 -  Fl#1 Alarm 	(1.1)
// 10 - Fl#2 Alarm 	(1.2)
// 11 - Fl#3 Alarm 	(1.3)
// 12 - Fl#4 Alarm	(1.4)
// 13 - Fl#5 Alarm 	(1.5)
// 14 - Fl#6 Alarm	(1.6)
// 15 - Fl#7 Alarm	(1.7)
// 16 - 32:Reserved . . . 
 
  
// Errors
// 0 - Slave#0 Fail	(0.0)
// 1 - Slave#1 Fail	(0.1)
// 2 - Slave#2 Fail	(0.2)
// 3 - Slave#3 Fail	(0.3)
// 4 - Slave#4 Fail	(0.4)
// 5 - Slave#5 Fail	(0.5)
// 6 - Slave#6 Fail	(0.6)
// 7 - Slave#7 Fail	(0.7)

// 8  - Slave#8 Fail	(1.0)
// 9  - Slave#9 Fail	(1.1)
// 10 - Slave#10 Fail	(1.2)
// 11 - Slave#11 Fail	(1.3)
// 12 - Slave#12 Fail	(1.4)
// 13 - Slave#13 Fail	(1.5)
// 14 - Slave#14 Fail	(1.6)
// 15 - Slave#15 Fail	(1.7)

// 16 - Slave#16 Fail	(2.0)
// 17 - Slave#17 Fail	(2.1)
// 18 - Slave#18 Fail	(2.2)
// 19 - Slave#19 Fail	(2.3)
// 20 - RS485BufLenExced(2.4)
//// 21 -	CRC Error in Read/Write Command(2.5)
// 22 - Invalid On/Off Status          (2.6)
// 23 - Invalid Parameter              (2.7)
// 24 - Invalid Relay Operation        (3.0)
// 25 - Invalid Server Cmd             (3.1)
// 26 - Could not execute due to mode  (3.2)
// 27 - 32:Reserved . . . 

 * Record Configured (Configured According To the User Settings)
 * (Max. User input)
 * TF Record Storage
 * ------------------------
 * Start Address: 0x1000
 * No.Of Record Stored: 60 record 
 * Date Time ( 4 Bytes ) , TF (8 Bytes )( x no of Channel Set by user) , CRC (2 Bytes)
 * 
 * Day Record Storage
 * ------------------------
 * No.Of Record Stored: 6 record
 * Date Time ( 4 Bytes ) , TF (8 Bytes )( x no of Channel Set by user) , CRC (2 Bytes)
 * 
 * Alarms Record Storage
 * ----------------------- 
 * No.Of Record Stored: 100
 * Date Time ( 4 Bytes ) ,  Event Nature (1 Byte), Event ID (2 Bytes),  DATA (4 Bytes) DATA Metric number(1 Bytes), CRC (2 Bytes)
 * 
 * Periodic Record Storage
 * ------------------------
 * No.Of Record Stored: xxxx
 * Date Time( 4 Bytes), Analog(selected Selected by the user)(4 bytes), RF and TF (Flow Meters)(Channel Set by user)(4+8 bytes), CRC(2 Bytes) 
 * 
 * 
/* End Definitions*/

/* Variables in RAM */

/* Variables that can be read by a RS485 master*/
float Analog[8], RF[8];
UINT32 TF[8],TFDec[8];                                                  // 48 words
DateTimeStruct DateTime;                                                        // 3 words
BYTE Alarms[8], Outputs, Inputs;
UINT16 TFAdp[8];                                                // 4 words
/* End Variables read by external RS485 master */

/* Variables for input parameters (Analog) and (Digital) */
BYTE NoOfAnalogChannelEnabled, NoOfDigitalChannelEnabled, NoOfDigFlow, NoOfAnFlow, ADCTimer, ADCCounter,ANDP[8], RFDP[16], TFDP[8];
BYTE RFTFInLt, ConfiguredANChannels, SMSAlarms[6], SENDAlmSMS[6];
UINT16 FBufCounter[8], FlowPulseBuff[8][C_FlowBufferCount], PrevFlowIp, FlowChannels, ConfiguredFlowChannels;
INT32 Norm4mA[8], Norm20mA[8], ADCVal[8], PREVADCVal[8];
float UserAnalog4mA[8], UserAnalog20mA[8];
UINT32 TFCount[8], RFCount[8], FlowK[8], AnKfactor[8];  
/* End Variables of input parameters */

/* Variables For Display and Key Parameters*/
BYTE KState, ScanVal, Screen, BCDValue[16], Sign, ScreenTmp, LCDData, Index, MaxScrn;
UINT16 KeyPressCounter, KeyPressed, Menu;
BYTE RS485DisplayIndex[100], RS485DisplayType[100];
/* End of the Display and Key Parameters*/

/* Variables For Alarm Parameters*/
BYTE  AlarmChangeByte[6], PrevAlarms[6], AlarmsON[6], AlarmsOFF[6], PrevAlAlarm[6], PrevMinutes, TimeTempBuffer[50], HealthCounter, Errors[4] ,PrevErrors[32],ErrorsONSMSFlag[4],ErrorsOFFSMSFlag[4], PrevSMSErrors[4];
BYTE Alm1, AlmFlag1, AlmFlag2, AlmFlag3, CurAlarm;
BYTE AlAlarmON, AlAlarmOFF, OutputsON, OutputsOFF;
BYTE DefinedSMSAlarms[8], AlarmsONSMSFlag[8], AlarmsOFFSMSFlag[8], PrevSMSAlarms[8];
BYTE DefinedServerAlarms[8], AlarmsONServerFlag[8], AlarmsOFFServerFlag[8], PrevServerAlarms[8];
float ALANVal, OPANVal ;
UINT32 ALDate, OPDate;
/* End of the Alarm Parameters*/

/* Variables For SetPoint and Output Parameters */
BYTE PrevOutputs, ChangeByte, OutputsON, OutputsOFF, TotalSetPointRelay, SnapshotDef[8];
BYTE ANSPMode[8], ANAlmMode[8], ANWarningFlags, RFSPMode[8], ANSPRelay[8], ANAlmRelay[8], RFSPRelay[8];
float ANSPL[8], ANSPH[8], ANSPLL[8], ANSPHH[8], RFSPL[8], RFSPH[8], ANCapturedValue[8], FLCapturedValue[8];
/* End of the Setpoint and Output Parameters */

/* Variables For RTC Parameters */
BYTE PrevDate, PrevHour, PrevSMSMin, PreSMSHr, PrevLogMin, PreSMSDay, PrevLogMin, PrevLogHr, PrevComMin, PrevComHr, DateIncrement;
UINT16 SMS_Log_Min, SMS_Log_StHr, SMSLogIntervalCounter, SMS_DAY, SMS_MIN;
/* End of the RTC Parameters */

/* Variables For Record Parameters */
UINT16 LogInterval, LogIntervalCounter;
/* End of the Record Parameters */

/* Variables For GPRS Parameters*/
BYTE GSMEntryState, GPRSTimeOutFlag, HandlerState, SMSTimeOutFlag, PhoneNo[10][16], RstCntr, MaxPhNos, PhNo, GSMResetCounter;
BYTE GsmTxBuff[C_TransmitingBufferLength], PowerWaitingState;                                                            
UINT16 TimeTakenForLastCom, GPRSConnTime, GSMCommunicateCounter, GSMConnTime, CommunicationInterval, SMSCommInterval, ComTime;
UINT32 GSMStatusFlags;
BYTE WaitForGsmRecTimeout, GSMRecTimer;
UINT16 HEADcnt;
/* End of the GPRS Parameters */

/* Variables For MQTT Parameters */
BYTE SubscriptionDone, SubscriptionIndex, SubscriptionFlag[C_MaxNumOfSubTopics], SubTimeout;
BYTE HeaderByte, MqttRcvBuff[800], PublishTopic[12], SubTopic[12], NoOfRecords;
UINT32 Read_SeqNo;
UINT16 ServerModeSeqNum; 
UINT32 RecordSequenceNumber; 
/* End of the MQTT Parameters */

/* Variables For RS485 Parameters */
BYTE RS485Param[400], RS485InputDataType[100], R485MsgStatus;                   // Maximum 100 Parameters - worst case float format
volatile BYTE RS485RawDataBuf[C_RS485DataBufLength], RS485RcvCount, RS485RcvCounter;   // To Store value read from slaves
BYTE RS485LenIndex[20], RS485QueryCount, RS485TxBuf[8], RS485MsgReceived, RS485RcvBuf[C_RS485DataBufLength], MaxQueryCount,RS485RecErrorCounter[C_RS485DataBufLength];
BYTE MaxRS485Metrics, RS485SlaveID ;   
UINT16 RSMetric[100];
UINT16 RS485WordsExpected, RS485BufPos, RS485MetricDataLength; 
UINT32 UnitID, RTUStatusChangeDateTime;
UINT16 RTUStatusChangeSeqId;
BYTE PrevOperationalStatus;

BYTE AnFlowINDEX[8], DigFlowINDEX[8], AnCount, DigCount, PulseNature[8];
/* End of the RS485 Parameters */

/* Variables For Application Parameters */
BYTE  RunSlot, Anode, LEDBuf[2], CurStat, MQTTCurStat, ModemStatus1, CommRetryCounter, GsmPowerONOFFTimer, SystemMode;
UINT16 SystemSettings, InterruptCounter, HalfASecondCounter, PeriodicSMSConfig, EventSMSConfig, SnapShotMetricCount;
/* End of the Application Parameters */

UINT16 AnalogMetrics[8], AnFlowCount, DigFlowCount;
UINT32 AnalogFlowK[8], DigitalFlowK[8],OutputChangeDate;

// scan
UINT16 SingleKeyCounter, MultipleKeyCounter;
BYTE MutiKeyDebouncer, SingleKeyPressed, MultipleKeyPressed;

// Check timings
UINT16 LogCounter, GPRSCounter, SMSCounter, RemoteRelayCtrl,RemoteRelayStatus;

BYTE CODETYPE;

//SMS 
BYTE PrevState;
UINT32 AlarmSMSSetting[2], AlarmSMSFlag[2];


/* Variables Allocating For Bool */
volatile bool SendOutputStatusFlag, SendAlarmStatusFlag, SendAllParamToServer, SendHealthStatusToServerFlag, SendDayRecToServerFlag, SendPerRecToServerFlag;
volatile bool NewSubscription, PerfectInterval, FlowCalcFlag, ModeChg, SuccessFullSub, UpdateTimefromModem, HalfASecondFlag;
volatile bool UpdateTimefromServer, GSMCommunicateFlag, ConnectionFlag, SMSFlag, ModemNetwork, AlwaysConnection, PrevSMSState;
volatile bool DayRecFlag, PerRecFlag, TFRecFlag, AlrmRecFlag, Refresh_1sFlag, AlarmStatus, OutputStat;
volatile bool ExtendedKey, KeyIn, LCDAccess,LCDCmd, BCDCarry, RFZ, ChannelDisp, LCDCommand;
volatile bool UpdateTimeServerParam, PeriodicSMSFlag, SendModeOfOperationFlag, SendSMSAlertsFlag, SendServerAlertsFlag;
/* End of the Bool variables */

/* Structure Declaration */
// RS485
RS485ParamStruct                RS485Query[20];
// Record Handling
RECORD_VARIABLES                PerRecStruct, DayRecStruct, AlarmErrorServerfailRespRecStruct;
TF_RECORD_VARIABLES             TFRecStruct;
BUFFER_STATUS                   BuffStatus;
// Modem Structure
MODEM_INIT_CREDENTIALS          ModemIntVar;
MODEM_RETURNABLES               ModemReturn;
MODEM_STACK_CREDENTIALS         GPRS_Credentials;
OPEN_GPRS_CREDENTIALS           OpenGprsCredential;
//MQTT Structure
MQTT_STACK_CREDENTIALS          MqttStackcredentials;
MQTT_CONNECT_CREDENTIALS        MQTTConnect;
MQTT_PUBLISH_CREDENTIALS        MQTT_TxParameters;
MQTT_SUBSCRIBE_CREDENTIALS      MQTT_SubParameters;
MQTT_RETURNABLES                Mqtt_Returns;


#if (C_ApplicationSpecific == 1)

BYTE PumpON,PrevPumpON , CheckPumpFeedback, CanRunPump, PumpBypass;
UINT16 EEPVal[60], PumpCheckTimer[4];
UINT16 V[3], Current[3], ETimer[5], PF, PumpRunHours[10], TFDaily[10];

BYTE PumpRunMethod;

BYTE CheckPumpTiming(UINT16 PumpStartTime, UINT16 PumpEndTime);
#endif

/* End of the Structure Declaration */

/* End of the RAM Variables */

/* Variables in ROM */

// Messages					****** 00 ******    ****** 01 ******    ****** 02 ******    ****** 03 ******
BYTE const Msg0[28][17] =   {" GSV MicroTech  ", "PLC100V1.1 00011", "V1.0 MemChk Pass", "V1.0 MemChk Fail",    // 0-3
                            "D-Cnfrm P-Cancel", "Program Options ", "All Sys. Normal ", "Reset CPU?      ",     // 4-7
                            "Reading Inputs..", "Ack. Alarms?    ", "   Disabled     ", "     Enabled    ",     // 8-11
                            "Adj. Brightness ", "Time:  xx:xx:xx ", "Date:  xx:xx:xx ", "Event#:         ",     // 12-15
                            "Modem Status    ", "Please wait...  ", "Ent. Value below", "UPLOADING...    ",     // 16-19
                            "Invalid WORD!   ", "D-Canl   P-Cnfrm", "Enter Password! ", "Factory Reset?  ",     // 20-23				
                            "Invalid Password", "Resetting Memory", "Ch# XX?         ", "Parameter#      "};    // 24-27

// Screens				    ****** 00 ******    ****** 01 ******    ****** 02 ******    ****** 03 ******
BYTE const Msg1[16][17] =  {"AN# :           ", "FR# :           ", "TF#             ", "I/p:            ",      // 0-3
                            "O/p:            ", "Alarms...       ", "Date/Time:      ", "Modem:          ",     // 4-7
                            "Ent.ParamVal:   ", "Saving...       ", "ParamNo#        ", "xxxxx"           ,     // 8-11					   
                            "State:          ", "Status          ", "    .   .   .   ", "                "};    // 12-16

BYTE const LineAddr[2] = {0x80, 0xc0};
BYTE const ADCChannel[8] = {14,13,12,11,10,9,8,7};
UINT16 const Pow10[4] = {1, 10, 100, 1000};

/* End of the Variables in ROM */

/* Function Declaration */
void Initialize_Processor();
void ConfigureGlobalVariables();
void EnableADC();
void EnableI2C();
void EnableUART();
void EnableRS485();
void WelcomeMessage();
void ReadConstants();
void Init_Buffer_handling();
void InitGPRS();
void CheckTimings(BYTE Mode ,UINT16 TimeInterval);
void CalculateValues();
void CheckSP();
void LogRecords();
void DisplayLCD(void);
void SetLED();
void EnableInterrupts();
void SetOutputs();
void LogDayRecord(BYTE *LogBuffPtr);
void CreatePeriodicRecSnap(BYTE *LogBuffPtr);
void LogTFRecord(BYTE *LogBuffPtr);
void PrtSMsg(BYTE LineNo, UINT16 EEPROMAddr);
void ClearLine(BYTE LineNo);
void PrtChr(BYTE db);
void PrtCmd(BYTE Cmd);
void Init_LCD(void);
void DMsg(BYTE LineNo, BYTE MsgID, UINT16 MsgNo);
unsigned char PowerOnModem();
unsigned char PowerOFFModem();
void DisplayValue(BYTE InputType, BYTE LineNo, float Value, BYTE dp);
void Bin2BCD(UINT32 BinVal);
void DspVal(BYTE i, BYTE j);
void DspSMSVal(BYTE i, BYTE j, BYTE *BuffPtr);
void SendRS485Query(void);                                                      
void ParseRS485Msg(void);
void CalcRecPointers();
void ConvertRS485Data(void);
void DisplayUnsigned(BYTE LineNo, UINT32 Value, BYTE dp);
void DisplaySigned(BYTE LineNo, INT32 Value, BYTE dp);
void SBin2BCD(INT32 BinVal);
void UpdateFlow(void);
//void DisplayFloat(BYTE LineNo, float Value, BYTE dp);
BYTE Make8(UINT32 Data, BYTE Offset);
BYTE ConvertToPower(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr);
BYTE ConvertToFloat(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr);
BYTE ConvertToUINT16(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr);
BYTE ConvertToUINT32(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr);
void HandleKeyPress(void);
void HandleModemCommunication(void);
BYTE HandleMQTTCommunication(void);
BYTE LoadPeriodicHeader(unsigned char *BufPtr, UINT32 SeqNo);
UINT16 LoadPerData(BYTE *BuffPtr , BYTE *TempCopyBuff, BYTE NoOfRecords);
void LoadParamTitle();                                                          
void DispDateTime(unsigned char Line, DateTimeStruct *Dt);
void Load_MQTTParam();
BYTE CreateAlarmMessage(AlarmCredit AlmCdts);
BYTE CreateHealthReport(BYTE *LogBuf);
BYTE CreateOutputMessage(OutPutCredits OUTPutsCrdts);
BYTE CreateCriticalParamSnap(BYTE *LogTempBuff, BYTE MetricNumber);
void UpdateAnalog(void);
BYTE HardwarePulseAlignment(UINT16 Val);
void CalibrateMenu(UINT16 ParamID);
void SetRTC(void);
void GetIPAddress(UINT16 ParamID);
AppDataStruct GetAddressDataType(UINT16 ParamNo);
UINT16 AnalyseTheData(MQTT_RETURNABLES *Returnables);
UINT16 ReplyToRead(BYTE *RawPtrBuf, BYTE *PayloadPtr);
UINT16 ReplyToWrite(BYTE *RawPtrBuf, BYTE *PayloadPtr, UINT16 TotalPayLen);
BYTE CheckMessageCount(void);
void ShowIO(void);
void UpdateDigital(void);
void FindNextAlarm(void);
void DispAlarms(BYTE LineNo);
void PgmMode(void);
void PgmCx(BYTE DataTyp, UINT16 ParamAddr, BYTE MinVal, BYTE MaxVal);
BYTE GetPassword(void);
void GetMeATopic(BYTE TopicFun);
void SetDefaultComParam();
void ProgramIP(UINT16 MenuNo);
void CreateSMSToSend(BYTE *UserSmsBuff);
void EraseRecord(void);
void HandleRS485Msg(void);
UINT16 PreparePacketise(BYTE HB, BYTE *DestinationBuffer, BYTE *SourceBuffer);
UINT16 PocketiseEventSnapshot(BYTE *SourcePtr,BYTE *DestPtr);
BYTE PrepareResponseForCommand(BYTE *RawPtrBuf);
void DisplayModemResText();
void DisplayMQTTResText();
void GetText(UINT16 ParamID);
void GetUserNum32(UINT16 ParamID, BYTE DP);
BYTE SetDigitVal(BYTE FunType, BYTE MaxVal, BYTE MinVal, BYTE CurVal);
void GetUserNum16(UINT16 ParamID, BYTE DP);
BYTE GetDPFrmParamID(UINT16 Menu);
void Load_GPRSParam();
void HandleCommunication(void);
void LoadNISTServerParam(void);
void UpdateTotalFlow(BYTE RecordRtrn);
void ModemDiag();
BYTE ConvertToFlow(BYTE *Ptr8, BYTE *InputDataTypePtr, BYTE *ResultPtr, BYTE Type);
BYTE ConvertInputDTtoMetricT(BYTE *RawDataPtr, BYTE *ConvertedDataPtr, BYTE InputDataType, BYTE DataType, BYTE DecimalPoint);
void DisplayTF(BYTE LineNo, BYTE ChannelIndex);
void DisplayDouble(BYTE Line, BYTE *DataPtr);
void DisplayUnsigned32(BYTE Line, BYTE *DataPtr);
void DisplayUnsigned16(BYTE Line, BYTE *DataPtr);
void DisplayFloat(BYTE Line, BYTE *DataPtr);
void LogAsyncData(unsigned char Type, UINT16 EventNumber);
void CreateEventSnapshot(BYTE *Ptr);
void EepromPageWrite(UINT32 Addr, UINT16 No_Bytes, BYTE *Write_Data);
BYTE Buf[192], Buf1[192], i;
int main(void) {
    
    Initialize_Processor();
    i = 0;
    do{
        Buf[i] = i + 1;
        Write_Ext_EEPB((i),0xff);
        Write_Ext_EEPB(((UINT32)i+(UINT32)0x0fff0),0xfa);
    }while(++i < 192);
    EepromPageWrite(0x0fff0,20,Buf);
    i = 0;
    do{
        Buf1[i] = Read_Ext_EEPB(i);
    }while(++i < 192);
    i = 0;
    do{
        Buf1[i] = Read_Ext_EEPB((UINT32)i+(UINT32)0x0000fff0);
    }while(++i < 192);
    while (1){
       if(Refresh_1sFlag){
            Refresh_1sFlag = CLEAR;
            ReadRTC_ISL1208(&DateTime);                                         // Update Time
            CheckTimings(0,LogInterval);                                        // Check the time for Log Records
            CheckTimings(1,CommunicationInterval);                              // Check the time for GPRS Comm Interval
            CheckTimings(2,SMSCommInterval);                                    // Check the time for SMS Interval
            CalculateValues();                                                  // Calculates the various analog and digital values 
            UpdateFlow();                                                       // Update RF
            LogRecords();
            CheckSP(); 
            SetLED();                                                           // Set/Clear LED's
            SetOutputs();                                                       // Relay outputs
            DisplayLCD();
            if(Bit_test(SystemSettings,1)){                                     // RS485 Master Mode
                ParseRS485Msg();                                                // Parse any existing response 
                SendRS485Query();                                               // Send next RS485 Query
            }
            else{ HandleRS485Msg();}                                            // RS485 Slave Mode
        }GSMCommunicateFlag = 1;
        if(GSMCommunicateFlag || SMSFlag){                                      // Flag according to the User time interval
            if(HalfASecondFlag){
                HalfASecondFlag = 0;
                HandleCommunication();
            }
        }
        HandleKeyPress();
    }
    return 0;
}

/* Function SetOutputs() - Sets output relays and triggers a change response to server */
void SetOutputs() {
//    BYTE ChangeByte;
    unsigned char i, RelayOutputs;
	i = RelayOutputs = 0;
    // Application Logic here
    // code here to output relays
    if (Bit_test(Outputs, 0))PORTE |= 0x080;
    else PORTE &= ~0x080;
    if (Bit_test(Outputs, 1))PORTE |= 0x040;
    else PORTE &= ~0x040;
    if (Bit_test(Outputs, 2))PORTE |= 0x020;
    else PORTE &= ~0x020;
    if (Bit_test(Outputs, 3))PORTE |= 0x010;
    else PORTE &= ~0x010;
    if (Bit_test(Outputs, 4))PORTE |= 0x08;
    else PORTE &= ~0x08;
    if (Bit_test(Outputs, 5))PORTE |= 0x04;
    else PORTE &= ~0x04;
    if (Bit_test(Outputs, 6))PORTE |= 0x02;
    else PORTE &= ~0x02;
    if (Bit_test(Outputs, 7))PORTE |= 0x01;
    else PORTE &= ~0x01;
}
/* End Function SetOutputs() */

/* Initialize_Processor() - Config the Controller */
//BYTE Buf[200], i;
void Initialize_Processor() {

    // Clock Configurations
    CLKDIV = 0b0000000000000000;                                                // Setting Fosc = 8*4(PLL)	- 32MHz
    // 
//    NVMKey = 0x55;
//	NVMKey = 0xaa;
    // Analog Channels
    ANSA = 0b0000000000000000;
    ANSB = 0b1111111111000000;
    ANSD = 0b0000000000000000;                                                  // All Digital
    ANSE = 0b0000000000000000;                                                  // All Digital
    ANSG = 0b0000000000000000;                                                  // All Digital
    // Configure Input Output Ports		
    TRISA = 0b1000000000000000;
    TRISB = 0b1111111111110011;                                                 // Analog i/p and PGEC and PGED
    TRISC = 0b0000000000000000;
    TRISD = 0b1111111100000000;                                                 // Digital i/p
    TRISE = 0b0000000000000000;                                                 // Relay output
    TRISF = 0b0000000000000000;
    TRISG = 0b0000000101000000;                                                 //Rx pin for UART and RS485
    PORTA = PORTB = PORTC = PORTD = PORTE = PORTF = PORTG = 0X0000;
    LATA = LATB = LATC = LATD = LATE = LATF = LATG = 0X0000;

    // Port Change Interrupt Pins Configure For Pulse Input
    CNPU2 = 0x003E;                                                             // RF4 ,RF5 (keys): RD15, RD14, RD13, RD12 (Pulse Input) are pulled up
    CNPU4 = 0x03E0;                                                             // Pulse Input RD8, RD9, RD10, RD11, RD12
    CNPU5 = 0x00C0;                                                             // RF3,RF2 are pulled up
    CNPU6 = 0x0018;                                                             // RF7, RF6 are pulled up
    // UART pins Set-up
    RPINR18 = 0x0015;                                                           // UART 1 - GSM and GPRS
    RPOR5 = 0x0300;
    RPINR19 = 0x0023;                                                           // UART 2 - RS485
    RPOR13 = 0x0005;
    RPOR6 = 0x1200;                                                             // Backlight PWM
    FlowCalcFlag = 0;                                                           // Flag to calculate TF in Interrrupt
   
    
    RS485_Enable = 0;
    // Configure Timers
    TMR1 = CLEAR;                                                               // 1ms once interrupt @ 2
    T1CONbits.TON = SET;
    T1CONbits.TCKPS = SET;                                                      //Prescalar 1:8
    PR1 = 2000;
    // Configure PWM
    T2CON = 0b1000000000010000;                                                 // Timer2 free running FOSC/8 for PWM
    PR2 = 1000;                                                                 // ~1Khz
    OC1CON1 =  0b0000000000001110;                                              // Timer2, Single PWM, TRIGMODE=1
    OC1CON2 =  0b0000000000001100;                                              // No sync, FLTOUT=1
    // Enable Modem
    ConfigureGlobalVariables();
    EnableADC();                                                                // Configure ADC
    EnableI2C();                                                                // Configure I2C 
    EnableUART();                                                               // Configure UART
    EnableRS485();
    EnableInterrupts();
    Init_Ext_EEPROM_Source((WriteI2C)WriteI2C1, (ReadI2C)ReadI2C1,(PageWriteI2C)PageWrite1 , (PageReadI2C)PageRead1 , 0xa0, 0xaa, 0xa4, 0xae);
    //Init_Ext_EEPROM_Source((WriteI2C)WriteI2C1, (ReadI2C)ReadI2C1, 0xae, 0xa0, 0xa4, 0xaa);
    Init_LCD();
    Init_RTC_Stack((EWriteI2C)WriteI2C1, (EReadI2C)ReadI2C1);                                        // Configure RTC
    InitRTC_ISL1208();
    // Welcome message and first time power up
    WelcomeMessage();                                                           // First time power up and other startup variable init
    OC1R = Read_Ext_EEPW(0x9e);
    // Read all settings into memory
    ReadConstants();                                                            // Indicate configuration as well as system setup
    FlowCalcFlag = 1;                                                           // Flag to calculate TF in interrupt
    // Initialize Buffer - Above settings is required to calculate periodic and other buffer record length.
//    Init_Buffer_handling();
    InitGPRS();
}
/* End Function Initialize_Processor() */

/* Function CheckSP()- Checks Analog, Flow setpoints and sets alarm bits */
// Inputs: ANSPMode[8] - Setpoint analog warning, ANAlmMode[8] - Setpoint Analog Alarms, RFSPMode[8] - Flow Alarms
// SP: ANSPL[8]-Low Level Warning, ANSPH[8]-High level Warning, ANSPLL[8]-Low Level Alarm, ANSPHH[8]- High Level Alarm
// SP: RFSPL[8] - Low level FR Alarm, RFSPH[8] - High Level FR Alarm
// Outputs: ANWarningFlags for ANalog warnings (8 bits), Alarms[0] for Analog Alarms, Alarms[1] for Flow Alarms

void CheckSP(void) {
	BYTE i, j , k,TotRelayUsedForSetPt, RelaysON, tmp8, T8;
    float Val;
    UINT16 MetNum;
    // SPMode: 0-Nop, 1-O/P Below SPL, 2-O/P Above SPH, 3-O/P Below SPH or above SPH, 4-O/p When between SPL and SPH
    // 5-O/p below SPL and OFF when above SPH, 6-O/p above SPH and OFF below SPL
    i = RelaysON = 0;															// 8 Analog Channels
    do {
        // Analog Warning Setpoints
		if(!ANSPMode[i])Bit_Clear(&ANWarningFlags, i);							// No Checks
		else if(ANSPMode[i] < 4){												// Condition 1,2,3
			Alm1 = 0;
			if(Bit_test(ANSPMode[i], 0)){										// Below SPL
				if (Analog[i] < ANSPL[i])Alm1 = 1;
			}
			if(Bit_test(ANSPMode[i], 1)){										// Above SPH
                    if (Analog[i] > ANSPH[i])Alm1 = 1;
			}
			if(Alm1)Bit_Set(&ANWarningFlags, i);									// <SPL or >SPH
			else Bit_Clear(&ANWarningFlags, i);
		}
		else if(ANSPMode[i] == 4){												// >SPL and <SPH
			if((Analog[i] > ANSPL[i]) && (Analog[i] < ANSPH[i]))Bit_Set(&ANWarningFlags, i);
			else Bit_Clear(&ANWarningFlags, i);
		}
		else if (ANSPMode[i] == 5){												// Normal Pump Action
			if(Bit_test(ANWarningFlags, i)){									// Pump Already ON - Make it OFF
				if(Analog[i] > ANSPH[i])Bit_Clear(&ANWarningFlags, i);
			}                                                               
			else{																// Pump Already OFF - Make it ON
				if(Analog[i] < ANSPL[i])Bit_Set(&ANWarningFlags, i);
			}                                                               
		}
		else if(ANSPMode[i] == 6){												// Inverse Pump Action
			if(Bit_test(ANWarningFlags, i)){									// Pump Already ON - Make it OFF
				if(Analog[i] < ANSPL[i])Bit_Clear(&ANWarningFlags, i);
			}
			else{																// Pump Already OFF - Make it ON
				if(Analog[i] > ANSPH[i])Bit_Set(&ANWarningFlags, i);
			}
		}
		else{																	// No Checks
			Bit_Clear(&ANWarningFlags, i);
		}
        // Relay Operation based on warnings
		if(ANSPRelay[i]){
			if(Bit_test(ANWarningFlags, i)){
                Bit_Set(&RelaysON, (ANSPRelay[i]-1));	// Relay ON
//                RF_ANMet[i] = 0;
            }
		}
        
        // Analog Alarm Setpoints
		if(!ANAlmMode[i])Bit_Clear(&Alarms[0], i);								// No Checks		
		else if(ANAlmMode[i] < 4){												// Condition 1,2,3
			Alm1 = 0;
			if(Bit_test(ANAlmMode[i], 0)){										// Below SPLL
				if (Analog[i] < ANSPLL[i])Alm1 = 1;
			}
			if(Bit_test(ANAlmMode[i], 1)){										// Above SPHH
				if (Analog[i] > ANSPHH[i])Alm1 = 1;
			}
			if(Alm1)Bit_Set(&Alarms[0], i);										// <SPLL or >SPHH
			else Bit_Clear(&Alarms[0], i);
		}
		else if(ANAlmMode[i] == 4){												// >SPLL and <SPHH
			if((Analog[i] > ANSPLL[i]) && (Analog[i] < ANSPHH[i]))Bit_Set(&Alarms[0], i);
			else Bit_Clear(&Alarms[0], i);
		}
		else if(ANAlmMode[i] == 5){												// Normal Pump Action
			if(Bit_test(Alarms[0], i)){											// Pump Already ON - Make it OFF
				if(Analog[i] > ANSPHH[i])Bit_Clear(&Alarms[0], i);
			}
			else{																// Pump Already OFF - Make it ON
				if(Analog[i] < ANSPLL[i])Bit_Set(&Alarms[0], i);
			}
		}
		else if(ANAlmMode[i] == 6){												// Inverse Pump Action
			if(Bit_test(Alarms[0], i)){											// Pump Already ON - Make it OFF
				if (Analog[i] < ANSPLL[i])Bit_Clear(&Alarms[0], i);
			}
			else{																// Pump Already OFF - Make it ON
				if (Analog[i] > ANSPHH[i])Bit_Set(&Alarms[0], i);
			}
        } 
		else{																	// No Checks - Safety code
            Bit_Clear(&Alarms[0], i);
		}
		// Relay Operation based on Alarms
		if(ANAlmRelay[i]){
			if(Bit_test(Alarms[0], i))Bit_Set(&RelaysON, (ANAlmRelay[i]-1));		// Relay ON
//            RF_ANMet[i] = 0;
		}

        // Flow Setpoints
		if(!RFSPMode[i])Bit_Clear(&Alarms[1], i);								// No Checks
		else if (RFSPMode[i] < 4){												// Condition 1,2,3
			Alm1 = 0;
			if(Bit_test(RFSPMode[i], 0)){										// Below RFL
				if(RF[i] < RFSPL[i])Alm1 = 1;
			}
			if(Bit_test(RFSPMode[i], 1)){										// Above SPH
				if(RF[i] > RFSPH[i])Alm1 = 1;
			}
			if(Alm1)Bit_Set(&Alarms[1], i);										// <RFL or >RFH
			else Bit_Clear(&Alarms[1], i);
		}
		else if(RFSPMode[i] == 4){												// >RFL and <RFH
			if((RF[i] > RFSPL[i]) && (RF[i] < RFSPH[i]))Bit_Set(&Alarms[1], i);
			else Bit_Clear(&Alarms[1], i);
		}
		else if(RFSPMode[i] == 5){												// Normal Pump Action
			if(Bit_test(Alarms[1], i)){											// Pump Already ON - Make it OFF
				if(RF[i] > RFSPH[i])Bit_Clear(&Alarms[1], i);
			}
			else{																// Pump Already OFF - Make it ON
				if (RF[i] < RFSPL[i])Bit_Set(&Alarms[1], i);
			}
		} else if(RFSPMode[i] == 6){											// Inverse Pump Action
			if(Bit_test(Alarms[1], i)){											// Pump Already ON - Make it OFF
				if (RF[i] < RFSPL[i])Bit_Clear(&Alarms[1], i);
			}
			else{																// Pump Already OFF - Make it ON
				if(RF[i] > RFSPH[i])Bit_Set(&Alarms[1], i);
			}
		}
        else{																	// Safety
            Bit_Clear(&Alarms[1], i);
        }
		// Relay Operation based on Flow Alarms
		if(RFSPRelay[i]){
			if(Bit_test(Alarms[1], i))Bit_Set(&RelaysON, (RFSPRelay[i]-1));		// Relay ON
//            RF_ANMet[i] = 1;
		}
	}while(++i < 8);

	// Set Output Flags
	i = 0;																		// Relays not configured for local can be used for remote ON/OFF
	do{																			// Set or clear only relays that are configured for local operation
		if(!Bit_test(RemoteRelayCtrl,i)){										// Relays Allocated for local operation
			if(Bit_test(RelaysON, i))Bit_Set(&Outputs, i);
			else Bit_Clear(&Outputs, i);
        }
		else{																	// Relays allocated for Remote operation
//			if(Bit_test(RemoteRelayStatus, i))Bit_Set(&Outputs, i);             // NOTE: Server relay operation handled in Command routine
//			else Bit_Clear(&Outputs, i);                                        //       due to sequence number mismatch 
		}
	}while(++i < 8);
	
    // Send ON/OFF changes to server: All changes are saved in memory
    
    T8 = Outputs ^ PrevOutputs;													// Find Changes
    if(T8){
        PrevOutputs = Outputs;
		OutputsON   = (T8 & Outputs) & (~RemoteRelayCtrl);						// All outputs that just turned ON
		OutputsOFF  = (T8 & (~Outputs)) & (~RemoteRelayCtrl);					// All outputs that just turned OFF
//		OutputsON  = (T8 & Outputs) & (RemoteRelayCtrl);						// All outputs that were forced ON
//		OutputsFOFF = (T8 & (~Outputs)) & (RemoteRelayCtrl);					// All outputs that were forced OFF
		i = 0;
		do{
			if(Bit_test(OutputsON, i))LogAsyncData(OutPutSet, (i + 1));				// Output turned ON - Device control
			if(Bit_test(OutputsOFF, i))LogAsyncData(OutPutReSet, (i + 1));			// Output turned OFF - Device control
//			if(Bit_Test(OutputsFON, i))LogAsyncData(OutPutForcedSet, i);		// Output Forced ON - Server control
//			if(Bit_Test(OutputsFOFF, i))LogAsyncData(OutPutForcedReset, i);	    // Output forced OFF - Server control ccmcamr user123
		}while(++i < 8);
	}

	// Save messages for Alarms
	i = 0;
	do{
//        PrevAlarms[i] = 255;
        T8 = Alarms[i] ^ PrevAlarms[i];											// Change in Alarm
		if(T8){
			PrevAlarms[i] = Alarms[i];
			j = 0;
			do{
                if(Bit_test(T8,j)){
                    if(Bit_test(Alarms[i], j)){										// Alarm found
                        LogAsyncData(AlarmSet, ((i*8+j) + 1));
                    }
                    else{
                        LogAsyncData(AlarmReSet, ((i*8+j) + 1));
                    }
                }
			}while(++j < 8);
		}
	}while(++i < 4);

	// Save messages for Errors
	i = 0;
	do{
        T8 = Errors[i] ^ PrevErrors[i];											// Change in Alarm
		if(T8){
			PrevErrors[i] = Errors[i];
			j = 0;
			do{
                if(Bit_test(T8,j)){
                    if(Bit_test(Errors[i], j)){										// Error found
                        LogAsyncData(AlarmSet, ((UINT16)((i*8) + j + 1) + 50000));
                    }
                    else{
                        LogAsyncData(AlarmReSet, ((UINT16)((i*8) + j + 1) + 50000));
                    }
                }
			}while(++j < 8);
		}
	}while(++i < 4);
	
/*    // SMS Alerts for alarms
	if((!SMSFlag) && (!SendSMSAlertsFlag)){														// Previous SMS sent - currently nothing to send
		i = 0;
		do{																		// Check Alarms[0] - Alarms[7]
			T8 = Alarms[i] & DefinedSMSAlarms[i];								// Check Alarms only that have been marked to send SMS
			AlarmsONSMSFlag[i] = T8 & (~PrevSMSAlarms[i]);						// Alarms that turned ON now
			AlarmsOFFSMSFlag[i] = (~T8) & PrevSMSAlarms[i];						// Alarms that turned OFF now
			if(AlarmsONSMSFlag[i] || AlarmsOFFSMSFlag[i])
            {
                SendSMSAlertsFlag = 1;                                          // Atleast one transition present - need to send SMS
                SMSFlag = 1;
            }
            PrevSMSAlarms[i] = Alarms[i];											// For next cycle
		}while(++i < 4);
	}
    
    
    // SMS Alerts for errors
    if((!SMSFlag) && (!SendSMSAlertsFlag)){														// Previous SMS sent - currently nothing to send
		i = 0;
		do{																		// Check Alarms[0] - Alarms[7]
			T8 = Errors[i] & DefinedSMSAlarms[i + 4];								// Check Alarms only that have been marked to send SMS
			ErrorsONSMSFlag[i] = T8 & (~PrevSMSErrors[i]);						// Alarms that turned ON now
			ErrorsOFFSMSFlag[i] = (~T8) & PrevSMSErrors[i];						// Alarms that turned OFF now
			if(ErrorsONSMSFlag[i] || ErrorsOFFSMSFlag[i])
            {
                SendSMSAlertsFlag = 1;                                          // Atleast one transition present - need to send SMS
                SMSFlag = 1;
            }
            PrevSMSErrors[i] = Errors[i];											// For next cycle
		}while(++i < 4);
	}
    */
    // Modes of Operation
    if(!SendModeOfOperationFlag){
        if(SystemMode != PrevOperationalStatus){
            PrevOperationalStatus   = SystemMode;
            RTUStatusChangeDateTime = MakeDate32(&DateTime);
            RTUStatusChangeSeqId    = ServerModeSeqNum;
            SendModeOfOperationFlag = SET;
        }
    }
}
/* End Function CheckSP() */

/* Function LogAsyncData() - Stores Output change data */
void LogAsyncData(unsigned char Type, UINT16 EventNumber)
{	// IOType: 0:O/PSet, 1:O/pReset, 2:O/p ForcedSet, 3:O/p ForcedReset, 4:Error/Alarm Set, 5:Error/Alarm Reset, 6:Error/Alarm ForcedSet, 7:Error/Alarm ForcedReset
	UINT16 T16;
	BYTE Tmp[528];																// Analog 8*4, Digital 12*8, MaxRS485 converted buffer 100 * 12
	Serialize32Bit(&Tmp[0], MakeDate32(&DateTime));							// Date/Time LSB first
	if((Type == AlarmSet)||(Type == AlarmReSet)||(Type == OutPutSet)||(Type == OutPutReSet))T16 = 0;														// Device Set, Reset
	else T16 = Read_SeqNo;														// Forced Set, Reset
	Serialize16BitMSB(&Tmp[4], T16);											// Sequence #
	Tmp[6] = Type;
    Serialize16BitMSB(&Tmp[7], EventNumber);                                    //  										
	CreateEventSnapshot(&Tmp[9]);												// Create defined snapshot
	// Buffer ready to store, T16 has total length
	SaveRecord(C_AlarmRecord, &AlarmErrorServerfailRespRecStruct, &TFRecStruct, &Tmp[0]);        //Save the record in EEPROM
}
/* End Function LogAsyncData() */

/* Function CreateEventSnapshot() - Creates the user defined snapshot of variables to be captured */
void CreateEventSnapshot(BYTE *Ptr)
{	BYTE i, j, *Ptr8, RS485DataType;
    SnapShotMetricCount = 0;
	if(SnapshotDef[0]){															// Analog Parameters
		i = 0;
		do{
			if(Bit_test(SnapshotDef[0], i)){									// Analog Channel was included
				Serialize32BitFloatMSB(Ptr, &Analog[i]);
				Ptr += 4;SnapShotMetricCount += 4;
			}
		}while(++i < 8);
	}
	if(SnapshotDef[1]){															// Flow Parameters
		i = 0;
		do{
			if(Bit_test(SnapshotDef[1], i)){									// Analog Channel was included
				Serialize32BitFloatMSB(Ptr, &RF[i]);
				Ptr += 4;
				Serialize64BitDoubleMSB(&TF[i],Ptr);
				Ptr += 8;
                SnapShotMetricCount += 12;
			}
		}while(++i < 8);
	}
	i = 2;																		// RS485 Parameters
	do{
		j = 0;
		do{
			if(Bit_test(SnapshotDef[i], j)){									// Selected RS485 Parameter
                if(RS485DisplayIndex[(i * 8) + j] < 255){                       // 
                    Ptr8          = &RS485Param[RS485DisplayIndex[(i * 8) + j]];
                    RS485DataType = RS485DisplayType[(i * 8) + j];
                    if(RS485DataType == C_Uint16){
                        memcpy(Ptr,Ptr8,2);
                        Ptr += 2;SnapShotMetricCount += 2;
                    }
                    else if(RS485DataType == C_Uint32){
                        memcpy(Ptr,Ptr8,4);
                        Ptr += 4;SnapShotMetricCount += 4;
                    }
                    else if(RS485DataType == C_Float){
                        memcpy(Ptr,Ptr8,4);
                        Ptr += 4;SnapShotMetricCount += 4;
                    }
                    else{
                        memcpy(Ptr,Ptr8,8);
                        Ptr += 8;SnapShotMetricCount += 8;
                    }
                }
                else{
                    break;
                }
			}			
		}while(++j < 8);
	}while(++i < 8);
}
/* End Function CreateEventSnapshot() */
/* Function WelcomeMessage() - Loads all defaults into EEPROM for first time power up and displays initial messages */

void WelcomeMessage(void) {
    BYTE i;
    UINT16 T16;
    UINT32 T32;
    ClearLine(0);
    ClearLine(1);
    DMsg(0, 0, 0);                                                              // GSV MicroTech
    DMsg(1, 0, 1);                                                              // ICG100V5.2 01043
    Delay_ms(1000);
    //Write_Ext_EEPW(0xfffff, 0);
    i = Read_Ext_EEPB(0xE00);                                                   // Dummy read to clear I2C Channel
    Delay_ms(1000);
    i = Read_Ext_EEPB(0xE00);
    if (i == 0xac)DMsg(1, 0, 2);                                                // OK
    else {
        DMsg(1, 0, 3);                                                          // Memory Check Failed
        // code here to Load Defaults, Zero out or maximize the rest
        T16 = 0;                                                                // Load Default values
        do {
            Write_Ext_EEPW(T16, 0);
            T16 += 2;
            Write_Ext_EEPW(T16,0xFF);
            T16 += 2;
        } while (T16 < 0x40);
        
        T16 = 0x40;
        do{
            Write_Ext_EEPW(T16,0);                                                // Relay output
            T16 += 2;
        }while(T16 < 0x90);
        
        Write_Ext_EEPW(0x90,31);
        Write_Ext_EEPW(0x92,256);
        Write_Ext_EEPW(0x94,472);
        Write_Ext_EEPW(0x96,5);
        Write_Ext_EEPW(0x98,5);
        Write_Ext_EEPW(0x9a,0);
        
        Write_Ext_EEPW(0xd0,0);                                                 // Flow in litre or m3
        
        T16 = 0xa0;                                                             // Next Starting address
        do {
            ClrWdt();
            Write_Ext_EEPW(T16, 400);                                             // Process Min
            T16 += 2;
            Write_Ext_EEPW(T16, 2000);                                           // Process Min
            T16 += 2;
        } while (T16 < 0xC0);
        
        T16 = 0xc0;
        do {
            Write_Ext_EEPW(T16,1000);                                             // Flow Parameters
            T16 += 2;
        } while (T16 < 0xd0);
        
       // T16 = 0xe0;
        Write_Ext_EEPW(0xe0, 1143);
        Write_Ext_EEPW(0xe2, 4043);
        Write_Ext_EEPW(0xe4, 752);
        Write_Ext_EEPW(0xe6, 3679);
        Write_Ext_EEPW(0xe8, 739);
        Write_Ext_EEPW(0xea, 3671);
        Write_Ext_EEPW(0xec, 720);
        Write_Ext_EEPW(0xee, 3636);
        Write_Ext_EEPW(0xf0, 772);
        Write_Ext_EEPW(0xf2, 3715);
        Write_Ext_EEPW(0xf4, 780);
        Write_Ext_EEPW(0xf6, 3735);
        Write_Ext_EEPW(0xf8, 780);
        Write_Ext_EEPW(0xfa, 3735);
        Write_Ext_EEPW(0xfc, 780);
        Write_Ext_EEPW(0xfe, 3735);
        
        

        Write_Ext_EEPW(0xd0, 0);
        Write_Ext_EEPW(0xd2, 43690);                                            // Analog DP
        Write_Ext_EEPW(0xd4, 43690);                                            // Flow DP
        Write_Ext_EEPW(0xd6, 43690);
        Write_Ext_EEPW(0xd8, 0);
        
        Write_Ext_EEPW(0x888,65535);
	    Write_Ext_EEPW(0xda0,0);
        
        SetDefaultComParam();                                                   // Write the default string value
        
        T32 = C_UnitID * 10;
        T16 = 0x4a0;
        do{
            Write_Ext_EEPDW(T16, T32++);
            T16 += 4;
        }while(T16 < 0x670);
        
        T16 = 0x670;
        do{
            Write_Ext_EEPDW(T16, 14);
            T16 += 2;
        }while(T16 < 0x680);
        
        do{
            Write_Ext_EEPDW(T16, 2);
            T16 += 2;
        }while(T16 < 0x690);
        
        do{
            Write_Ext_EEPDW(T16, 0);
            T16 += 2;
        }while(T16 < 0x758);
        
        Write_Ext_EEPDW(0x09f0,0);
        Write_Ext_EEPDW(0x09f4,0);
        Write_Ext_EEPDW(0x09f8,0);
        Write_Ext_EEPDW(0x09fc,0);
        
        
//        T16 = 0x750;
//        do{
//            Write_Ext_EEPDW(T16, 0);
//            T16 += 4;
//        }while(T16 < 0x79f);
//        
//        T16 = 0x668;
//        do{
//            Write_Ext_EEPW(T16,3);
//            T16 += 2;
//        }while(T16 < 0x677);
//        
//        T16 = 0x678;
//        do{
//            Write_Ext_EEPW(T16,2);
//            T16 += 2;
//        }while(T16 < 0x687);
//        
//        T16 = 0x498; T8 = 123;
//        do{
//            Write_Ext_EEPDW(T16,T8++);
//            T16 += 4;
//        }while(T16 < 0x4b7);
//        
//        T16 = 0x4b8; T8 = 250;
//        do{
//            Write_Ext_EEPDW(T16,T8++);
//            T16 += 4;
//        }while(T16 < 0x4d7);
        
        //Write_Ext_EEPW(0x9c,1);                                                 // max.rs485 metrics
        //Write_Ext_EEPB(0xd04,C_AutoMode);
        //SendAllParamToServer = 1;                                               // Sends all application related constants to server using MQTT-ReadParam structure
        SendText_UART1_24Series((BYTE*)"AT+CTZU=3\r\n");                        //AutoUpdate Date/Time From server
        Delay_ms(1000);
        
       /*SMs Settings*/
        //Write_Ext_EEPW(0x812,0);
        //Write_Ext_EEPDW(0xD00,0);
        SetDefaultComParam();
        Write_Ext_EEPDW(0x870,C_UnitID);
        Write_Ext_EEPB(0xE00, 0xac);
        
    }
    Delay_ms(500);   
    //SetDefaultComParam();

}
/* End Function WelcomeMessage() */

/* Function Init_Buffer_handling() - To Store the record and initialize the record pointers*/
void Init_Buffer_handling() {

    BYTE RecordVal = 0;
    BUFFER_CREDENTIALS Buffer_Credential;

    CalcRecPointers();                                                          //Calculate the recored pointers i.e., calculate the start and end address of the record

    Buffer_Credential.WriteByte_Ptr = (WriteBytMemory)Write_Ext_EEPB;
    Buffer_Credential.WritePage_Ptr = (WritePageMem)Eeprom_Page_write;
    Buffer_Credential.ReadByte_Ptr = (ReadBytMemory)Read_Ext_EEPB;
    Buffer_Credential.ReadPage_Ptr = (ReadPageMem)Eeprom_Page_read;
    Buffer_Credential.Status = &BuffStatus;

    Init_BufferStack(&Buffer_Credential);                                       // Init Buffer Handling Stack
    // Initialize objects for TFRec, Periodic, Day, Alarm records
    if(TFRecStruct.StartAddr != TFRecStruct.EndAddr){
        RecordVal = InitRecPointers(C_TfRecord, &PerRecStruct, &TFRecStruct, GsmTxBuff);
        UpdateTotalFlow(RecordVal);
    }
    
    if(AlarmErrorServerfailRespRecStruct.StartAddr != AlarmErrorServerfailRespRecStruct.EndAddr){
        InitRecPointers(C_AlarmRecord, &AlarmErrorServerfailRespRecStruct, &TFRecStruct, GsmTxBuff);
    }
    
    if(PerRecStruct.StartAddr != PerRecStruct.EndAddr){
        InitRecPointers(C_PeriodicRecord, &PerRecStruct, &TFRecStruct, GsmTxBuff);
    }
//    if(DayRecStruct.StartAddr != DayRecStruct.EndAddr){
//        InitRecPointers(C_DayRecord, &DayRecStruct, &TFRecStruct, GsmTxBuff);
//    }
    
    

}
/* End Function Init_Buffer_handling() */

/* Function CalcRecPointer() - To calculate the TF/Periodic/Day/Alarm record pointer*/
void CalcRecPointers() {
    UINT16 T8, i;
    UINT16 T16;
    UINT32 T32; 

    /**
     * TF Record Storage for Power Fail
     */
    
    TFRecStruct.StartAddr = C_TFPFStorageStartAddress;
    
    T8 = AnFlowCount + DigFlowCount;
    if (T8){
        TFRecStruct.RecSize = (T8 * 8) /* TF(4)*/ + 4 /*Date & Time*/ + 2 /*CRC*/;
        T16 = TFRecStruct.RecSize * C_TFBufferRecSize;                          // 60 Records - Withstand upto 11.4 years
        TFRecStruct.EndAddr = T16 + TFRecStruct.StartAddr;                      // 61st record Start address
    
    } 
    else{
        TFRecStruct.EndAddr = TFRecStruct.StartAddr;
    }                                                                          //Start address of the Day Record
    /**
     * Day Record
     */
//    DayRecStruct.StartAddr = TFRecStruct.EndAddr;                               // Add this with TFStorage Last Address
//    if(T8){
//        DayRecStruct.RecSize = (T8 * 8) + 4 /*DD MM YY */ + 2 /* CRC */;
//    } 
//    else DayRecStruct.RecSize = 0;
//    T16 = DayRecStruct.RecSize * C_DAYBufferRecSize;                                            // 60 Records
//    DayRecStruct.EndAddr = T16 + DayRecStruct.StartAddr;                        // 61st record address
//    DayRecStruct.ReadbyteLoc = 3;//(T8 * 4) - 1;
//    /* CRC */
//    DayRecStruct.TotNumOfRecords = C_DAYBufferRecSize;
//    DayRecStruct.Readbit = 7;
//    DayRecStruct.BlockToSend = 1;
    
    // Alarms 
    AlarmErrorServerfailRespRecStruct.StartAddr       = C_AlarmRecStartAddress;
    AlarmErrorServerfailRespRecStruct.RecSize         = 4 /*DD MM YY */ +  SnapShotMetricCount /* Snap shot metrics */+ 9  + 2 /* CRC */;
//    T16 = AlarmErrorServerfailRespRecStruct.RecSize * C_AlarmErrorServerfailRespBufferRecSize;
    T32 = C_AlarmRecEndAddress - C_AlarmRecStartAddress;
    AlarmErrorServerfailRespRecStruct.TotNumOfRecords = (T32) / AlarmErrorServerfailRespRecStruct.RecSize;
    AlarmErrorServerfailRespRecStruct.EndAddr = C_AlarmRecEndAddress - (T32 % AlarmErrorServerfailRespRecStruct.RecSize);
    AlarmErrorServerfailRespRecStruct.Readbit     = 7;
    AlarmErrorServerfailRespRecStruct.ReadbyteLoc = 3;
    AlarmErrorServerfailRespRecStruct.BlockToSend = 1;
    
    /**
     * Periodic Record
     */
    // Calculate the No of channels selected for analog
    //Calculate PeriodicStorageStartaddress
    PerRecStruct.StartAddr = C_AlarmRecEndAddress;
    //Calculate PerRecord size
    // Flow Channels in Bytes(RF(4),TF(4))
    // Analog Channel Bytes(float variable))
    T8 *= 8;
    i = 0;
    do{
        if(Bit_test(ConfiguredANChannels, i)){
            T8 += 4;
        }
    }while(++i < 8);
    
    PerRecStruct.RecSize = 4/* Datetime*/ + T8 + RS485MetricDataLength  + 2 /*CRC*/; // Calculate the No of bytes to be stored during periodic record storage
    //calculate ToatlPeriodirecords
    T32 = C_EEPROMLastAddress - PerRecStruct.StartAddr;                         // First Calculate the No of bytes allocated in EEPROM
    PerRecStruct.TotNumOfRecords = T32 / PerRecStruct.RecSize;                  // Now the Records That can be accommodated in that space
    //Calculate PerRecEndAddress
    PerRecStruct.EndAddr = C_EEPROMLastAddress - (T32 % PerRecStruct.RecSize);
//    T32 = PerRecStruct.TotNumOfRecords * PerRecStruct.RecSize;
//    PerRecStruct.EndAddr = T32 + PerRecStruct.StartAddr;
    //ReadByte Location of Periodic Record
    PerRecStruct.ReadbyteLoc = 3;

    PerRecStruct.Readbit = 7;
    PerRecStruct.BlockToSend = 1;                                               //Block length is need to discuss


}
/* End Function CalcRecPointers() */

/* Function SendRS485Query() - Sends Cyclic 20 queries 1 per call */
void SendRS485Query(void) {
    UINT16 CRC;

    if (Bit_test(Errors[2], 4)){												// RS485 Buffer length exceeded
        RS485QueryCount = RS485WordsExpected = RS485BufPos = 0;					// Buffer position initialized for length error        
    }
    if (++RS485QueryCount >= MaxQueryCount){
        RS485QueryCount = RS485BufPos = RS485WordsExpected = 0;
    }                                                                           // Buffer position initialized
    RS485TxBuf[0] = RS485Query[RS485QueryCount].SlaveID;                        // Slave ID
    RS485TxBuf[1] = RS485Query[RS485QueryCount].ReadWriteCmd;                   // Read / Write Function
    RS485TxBuf[2] = Make8(RS485Query[RS485QueryCount].StartAddress, 1);         // MSB of Address
    RS485TxBuf[3] = Make8(RS485Query[RS485QueryCount].StartAddress, 0);         // LSB of Address
    RS485TxBuf[4] = 0;                                                          // MSB of length
    RS485TxBuf[5] = RS485Query[RS485QueryCount].Length;                         // LSB of Length
    CRC = CalcCRC((BYTE *)&RS485TxBuf, 6);                                      // CRC
    RS485TxBuf[6] = Make8(CRC, 0);                                              // LSB of CRC
    RS485TxBuf[7] = Make8(CRC, 1);                                              // MSB of CRC
    RS485WordsExpected = RS485Query[RS485QueryCount].Length;                    // No of words expected to receive for this query
    RS485BufPos = RS485LenIndex[RS485QueryCount];                               // Set the RS485BufPos
    // code to Send the buffer
    RS485_Enable = 1;
    SendData_UART2_24Series(RS485TxBuf,8);                                      // RS485 Data Send
    RS485_Enable = 0;
}
/* End Function SendRS485Query() */

/* Function ParseRS485Msg() - Parses the RS485 message and stores it in the RS485DataBuf buffer */
void ParseRS485Msg(void) {
    UINT16 CRC, i;
    UINT16_VAL ST16;
    BYTE RS485ResponseLength, DataBytesExpected = 0;

    if (RS485QueryCount != 0xff) {
        RS485MsgReceived = RS485ResponseLength = 0;
        DataBytesExpected = RS485WordsExpected * 2;                             // No of words expected * 2
        RS485ResponseLength = 1 + 1 + 1 + DataBytesExpected + 2;                // Length of response expected from slave
        if (RS485RcvCount >= RS485ResponseLength) {                             // May be a valid message
            if(RS485Query[RS485QueryCount].SlaveID != 0) {                                 // Slave ID Check
                if (RS485RcvBuf[0] == RS485Query[RS485QueryCount].SlaveID) {               // Slave ID Match
                    if (RS485RcvBuf[1] == 3) {                                  // Function Match
                        CRC = CalcCRC((BYTE *)&RS485RcvBuf, (RS485ResponseLength - 2));
                        ST16.byte.LB =  RS485RcvBuf[RS485ResponseLength - 2]; 
                        ST16.byte.HB =  RS485RcvBuf[RS485ResponseLength - 1]; 
                        if (CRC == ST16.Val)RS485MsgReceived = 1;                    // Valid Message received
                    }
                }
            }
        }
        else{
            if(++RS485RecErrorCounter[RS485QueryCount] > 60){
                Bit_Set(&Errors[RS485QueryCount / 8], (RS485QueryCount % 8));
            }
        }
    }
    // Parse Words and put in buffer
    if (RS485MsgReceived) {                                                     // Parse now
        i = 0;
        do {
            if (RS485BufPos < C_RS485DataBufLength) {                           // To prevent overflow
                RS485RawDataBuf[RS485BufPos++] = RS485RcvBuf[i + 3];
            } 
            else {
                Bit_Set(&Errors[2], 4);                                         // Buffer Length Exceeded - Should be cleared by user
                break;
            }
        } while (++i < DataBytesExpected);
        ConvertRS485Data();
    }
}

/* Function ConvertRS485Data() - Converts raw words received to metric data */
void ConvertRS485Data(void) {
    BYTE i, *ResultPtr, *Ptr8, Offset = 0, WriteIndex, *InputDataTypePtr;
    BYTE InputDP, InputType;
    ResultPtr = (BYTE *)RS485Param;                                                     // Start of result register
    Ptr8 = (BYTE *)RS485RawDataBuf;                                                     // Start Position of RS485 Raw buffer
    InputDataTypePtr = RS485InputDataType;
    i = WriteIndex = 0;
    do {
        InputType   = InputDataTypePtr[1];
        InputDP     = InputDataTypePtr[0];
        // Convert data as per metric selected
        if ((RSMetric[i] == 1) || (RSMetric[i] == 9)) {                         // Date/Time and all 32 bit numbers
            //Offset = ConvertToUINT32(Ptr8, InputDataTypePtr, ResultPtr);        // Take Data from Ptr8, convert as per input type and save it to ResultPtr. This function know how many words to take depending on RS485RcvMetric
            Offset = ConvertInputDTtoMetricT(Ptr8,ResultPtr,InputType,C_Uint32,InputDP);
            WriteIndex = 4;                                                     // Result is 4 bytes
            InputDataTypePtr += 2;
        }else if(RSMetric[i] == 2){
            Offset = ConvertToFlow(Ptr8, InputDataTypePtr, ResultPtr,0);
            WriteIndex = 8; 
            InputDataTypePtr += 4;
        }else if (RSMetric[i] == 13) {                                         // Power structure
            Offset = ConvertToPower(Ptr8, InputDataTypePtr, ResultPtr);
            WriteIndex = 48;                                                    // 60 bytes after conversion
            InputDataTypePtr += 22;
        } else if ((RSMetric[i] < 8) || ((RSMetric[i] > 9) && (RSMetric[i] < 16))) { // RF - Level: All Float
            //Offset = ConvertToFloat(Ptr8, InputDataTypePtr, ResultPtr);
            Offset = ConvertInputDTtoMetricT(Ptr8,ResultPtr,InputType,C_Float,InputDP);
            WriteIndex = 4;                                                     // Result is 4 bytes
            InputDataTypePtr += 2;
        } else if ((RSMetric[i] == 8) || ((RSMetric[i] > 15) && (RSMetric[i] < 21))) { // Flags, IntNumbers 16 bit
            //Offset = ConvertToUINT16(Ptr8, InputDataTypePtr, ResultPtr);
            Offset = ConvertInputDTtoMetricT(Ptr8,ResultPtr,InputType,C_Uint16,InputDP);
            WriteIndex = 2;                                                     // 2 bytes
            InputDataTypePtr += 2;
        } else if((RSMetric[i] == 23)){                                         // New RF TF added
            Offset = ConvertToFlow(Ptr8, InputDataTypePtr, ResultPtr,1);
            WriteIndex = 12; 
            InputDataTypePtr += 4;
            
        }
        if (((ResultPtr + WriteIndex) >= ((BYTE *) RS485Param + 400)) || ((Ptr8 + Offset) >= ((BYTE *) RS485RawDataBuf + 200))) { //Check Point For both ResultPtr and Ptr8
            Bit_Set(&Errors[2], 4);
            break;
        } else {
            ResultPtr += WriteIndex;
            Ptr8 += Offset;
        }
    } while (++i < MaxRS485Metrics);                                            // 100 Parameters possible - But user configured MaxRS485Metrics
}
/* End Function ConvertRS485Data() */

/* Function ConvertToPower() - Converts input stream to Power type metric */
BYTE ConvertToPower(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr) {
    BYTE i, Offset = 0, InputType, InputDP,Retval;
    Retval = 0;
    i = 0;                                                                      // Convert Voltage, Current, KW, KVA - 3 phases each
    do {
        InputType   = *DataType++;
        InputDP     = *DataType++;
        Offset      = ConvertInputDTtoMetricT(Ptr8,ResultPtr,InputType,C_Float, InputDP);
        Ptr8       += Offset;
        Retval     += Offset;
        ResultPtr  += 4;
    }while(++i < 10);
    
    InputType   = *DataType++;
    InputDP     = *DataType++;
    Offset      = ConvertInputDTtoMetricT(Ptr8,ResultPtr,InputType,C_Double, InputDP);
    Ptr8       += Offset;
    Retval     += Offset;
    ResultPtr  += 8;
    //Offset      = ; 
    
/*
    // Convert Voltage[3], Current[3], KW[3], KVA[3], PF, Frequency, Energy
    i = 0;                                                                      // Convert Voltage, Current, KW, KVA - 3 phases each
    do {
        DP = *DataType & 0x03;                                                  // LSB h
        InputType = *DataType;
        InputType >>= 2;                                                        // Bit2-4 has input data type		
        if(InputType == C_UINT16){                                              // Input in 16 bit
            DeSerialize16Bit(Ptr8, &T16);
            f = (float) T16;
            f /= Pow10[DP];
            TmpPtr = (BYTE *)&f;
            Serialize32BitFloatMSB(ResultPtr, TmpPtr);                          //Results are in stored in the buffer
            Offset += 2;
            Ptr8 += 2;
        }
		else if(InputType == C_UINT16LF){										// LSB First
            DeSerialize16Bit(Ptr8, &T16);
            f = (float) T16;
            f /= Pow10[DP];
            TmpPtr = (BYTE *)&f;
            Serialize32BitFloat(ResultPtr, TmpPtr);                             //Results are in stored in the buffer
            Offset += 2;
            Ptr8 += 2;			
		}
		else if(InputType == C_SINT16){                                         // Input in signed 16 bit
            TmpPtr = (BYTE *)&ST16;
            j = 0;
            do {
                *TmpPtr++ = *Ptr8++;
            } while (++j < 2);
            f = (float) ST16;
            f /= Pow10[DP];
            TmpPtr = (BYTE *)&f;
            Serialize32BitFloatMSB(ResultPtr, TmpPtr);                          //Results are in stored in the buffer
            Offset += 2;
        }
		else if(InputType == C_SINT16LF){
            TmpPtr = (BYTE *)&ST16;
			TmpPtr += 2;
            j = 0;
            do {
                *TmpPtr-- = *Ptr8++;
            }while (++j < 2);
            f = (float) ST16;
            f /= Pow10[DP];
            TmpPtr = (BYTE *)&f;
            Serialize32BitFloatMSB(ResultPtr, TmpPtr);                          //Results are in stored in the buffer
            Offset += 2;			
		}
        else if(InputType == C_UINT32){                                         // Input in 32 bit
            DeSerialize32Bit(Ptr8, (UINT32 *)&T32);
            f = (float) T32;
            f /= Pow10[DP];
            TmpPtr =(BYTE *) &f;
            Serialize32BitFloatMSB(ResultPtr, TmpPtr);                          //Results are in stored in the buffer
            Offset += 4;
            Ptr8 += 4;
        }
        else if(InputType == C_UINT32LF){                                       // Input in 32 bit for PowerMeter(ACEM Formate)
            TempBuf[1] = *Ptr8++;
            TempBuf[0] = *Ptr8++;
            TempBuf[3] = *Ptr8++;
            TempBuf[2] = *Ptr8++;
            DeSerialize32Bit((BYTE *)&TempBuf[0],(UINT32 *)&T32);
            f = (float) T32;
            f /= Pow10[DP];
            TmpPtr = (BYTE *)&f;
            Serialize32BitFloatMSB(ResultPtr, TmpPtr);                          //Results are in stored in the buffer
            Offset += 4;
            Ptr8 += 4;
        }
        else if(InputType == C_SINT32){                                         // Input in signed 32 bit
            TmpPtr = (BYTE *)&ST32;
            j = 0;
            do {
                *TmpPtr++ = *Ptr8++;
            } while (++j < 4);
            f = (float) ST32;
            f /= Pow10[DP];
            TmpPtr = (BYTE *)&f;
            Serialize32BitFloatMSB(ResultPtr, TmpPtr);                          //Results are in stored in the buffer
            Offset += 4;
        }
		else if(InputType == C_SINT32LF){
            TmpPtr = (BYTE *)&ST32;
            TmpPtr[1] = *Ptr8++;
            TmpPtr[0] = *Ptr8++;
            TmpPtr[3] = *Ptr8++;
            TmpPtr[2] = *Ptr8++;
            f = (float) ST32;
            f /= Pow10[DP];
            TmpPtr = (BYTE *)&f;
            Serialize32BitFloatMSB(ResultPtr, TmpPtr);                          //Results are in stored in the buffer
            Offset += 4;
            
			* Write code *
		}
        else if(InputType == C_Float){                                          // Input in float
            j = 4;
            while(j--){
                ResultPtr[j] = *Ptr8++;                                         // Store MSB in the ResultPtr
            }
            Offset += 4;
        }
		else if(InputType == C_floatLF){
			* Write code *
            ResultPtr[1] = *Ptr8++;
            ResultPtr[0] = *Ptr8++;
            ResultPtr[3] = *Ptr8++;
            ResultPtr[2] = *Ptr8++;
            Offset += 4;
		}
        DataType++;                                                             //Increment the pointer for next step
        if (((ResultPtr + 4) >= ((BYTE *) RS485Param + 400)) || (Ptr8 >= ((BYTE *) RS485RawDataBuf + 200))) { //Check Point For the both the ResultPtr and Ptr8
            Alarms[4] = Bit_Set(Alarms[4], 4);
            break;
        } else {
            ResultPtr += 4;
        }
    } while (++i < 11);*/
    return Retval;
}
/* End Function ConvertToPower() */
/**/
BYTE ConvertToFlow(BYTE *Ptr8, BYTE *InputDataTypePtr, BYTE *ResultPtr, BYTE Type)
{
    BYTE Offset;
    BYTE InputType, InputDP;
    InputDP   = *InputDataTypePtr++;
    InputType = *InputDataTypePtr++;
    Offset      = ConvertInputDTtoMetricT(Ptr8,ResultPtr,InputType,C_Float, InputDP);
    Ptr8       += Offset;
    ResultPtr  += 4;
    InputDP     = *InputDataTypePtr++;
    InputType   = *InputDataTypePtr++;
    if(Type){
        Offset      += ConvertInputDTtoMetricT(Ptr8,ResultPtr,InputType,C_Double, InputDP);
        //Offset      = 12;
    }
    else{
        Offset      += ConvertInputDTtoMetricT(Ptr8,ResultPtr,InputType,C_Float, InputDP);
        //Offset      = 8;
    }
        //ResultPtr  += 8;
    
    
    return Offset;
}
/**/
/* Function ConvertToFloat() - Converts a datatype given into the metric define and stores in buffer pointed by input pointer *
BYTE ConvertToFloat(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr) {
    BYTE i, *TmpPtr, DP, InputType;
    UINT16 T16;
    INT16 ST16;
    UINT32 T32;
    INT32 ST32;
    float f;

    DP = *DataType & 0x03;                                                      // LSB has DP
    InputType = *DataType;
    InputType >>= 2;                                                            // Bit2-4 has input data type	
    if(InputType == C_Float){                                                   // Already in float
        i = 4;
        while(i--){
            ResultPtr[i] = *Ptr8++;                                             // Store MSB in the ResultPtr
        }
        return 4;                                                               // Only 1 Receive data type considered
    }
	else if(InputType == C_floatLF){
		* Write code *
        ResultPtr[1] = *Ptr8++;
        ResultPtr[0] = *Ptr8++;
        ResultPtr[3] = *Ptr8++;
        ResultPtr[2] = *Ptr8++;
        return 4;
	}
	else if(InputType == C_UINT32){                                             // In unsigned 32 bit format
        DeSerialize32Bit(Ptr8, &T32);
        f = (float) T32;
        f /= Pow10[DP];
        TmpPtr = (BYTE *)&f;
        Serialize32BitFloatMSB(ResultPtr, TmpPtr);                              //Results are in stored in the buffer
        return 4;
    }
	else if(InputType == C_UINT32LF){
		* Write code *
	}
	else if(InputType == C_SINT32){                                             // In signed 32 bit format
        TmpPtr =(BYTE *) &ST32;
        i = 0;
        do {
            *TmpPtr++ = *Ptr8++;
        } while (++i < 4);
        f = (float) ST32;
        f /= Pow10[DP];
        TmpPtr = (BYTE *)&f;
        Serialize32BitFloatMSB(ResultPtr, TmpPtr);                              //Results are in stored in the buffer
        return 4;
    }
	else if(InputType == C_SINT32LF){
		* Write code *
	}
	else if(InputType == C_UINT16){                                             // Data in unsigned 16 bit form
        DeSerialize16Bit(Ptr8, &T16);
        f = (float) T16;
        f /= Pow10[DP];
        TmpPtr = (BYTE *)&f;
        Serialize32BitFloatMSB(ResultPtr, TmpPtr);                              //Results are in stored in the buffer
        return 2;                                                               // Only 1 considered
    }
	else if(InputType == C_UINT16LF){
		 Write code *
	}
	else if(InputType == C_SINT16){                                             // Data in signed 16 bit form
        TmpPtr = (BYTE *)&ST16;
        i = 0;
        do {
            *TmpPtr++ = *Ptr8++;
        } while (++i < 2);
        f = (float) ST16;
        f /= Pow10[DP];
        TmpPtr = (BYTE *)&f;
        Serialize32BitFloatMSB(ResultPtr, TmpPtr);                              //Results are in stored in the buffer
        return 2;                                                               // Only 1 considered
    }
	else if(InputType == C_SINT16LF){
		* Write code *
	}
    return 0;
}
* End Function ConvertToFloat() */

/* Function ConvertToUINT16() - Converts a datatype given into the metric define and stores in buffer pointed by input pointer *
BYTE ConvertToUINT16(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr) {
    BYTE InputType;

    InputType = *DataType;
    InputType >>= 2;

    if(InputType == C_UINT16){                                                  // Data in unsigned 16 bit format
        ResultPtr[1] = *Ptr8++;
        ResultPtr[0] = *Ptr8++;
        return 2;                                                               // Only 1 considered
    }
	else if(InputType == C_UINT16LF){
        ResultPtr[0] = *Ptr8++;
        ResultPtr[1] = *Ptr8++;
        return 2;                                                               // Only 1 considered
	}
    // All other conditions not handled now 
    return 0;                                                                   // Not handled
}

/* End Function ConvertToUINT16() */

BYTE Make8(UINT32 Data, BYTE Offset) {
    BYTE return_Val = 0;
    UINT32_VAL Temp;

    Temp.Val = Data;
    if (!Offset)
        return_Val = Temp.byte.LB;
    else if (Offset == 1)
        return_Val = Temp.byte.HB;
    else if (Offset == 2)
        return_Val = Temp.byte.UB;
    else if (Offset == 3)
        return_Val = Temp.byte.MB;

    return return_Val;
}

/* Function ConvertToUINT32() - Converts a datatype given into the metric define and stores in buffer pointed by input pointer *
BYTE ConvertToUINT32(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr)	* AG - Have to test *
{
    BYTE i, *TmpPtr, InputType;
    UINT16 T16 = 0;
    UINT32 T32 = 0;

    InputType = *DataType;
    InputType >>= 2;

    if(InputType == C_UINT32LF){			                                        // Received data type is 32 bit
        i = 4;
        while(i--){
            ResultPtr[i] = *Ptr8++;                                             // Store MSB First in ResultPtr
        }
        return 4;                                                               // Only 1 receive data type taken
    }
	else if(InputType == C_UINT32){											// LSB First
		i = 4;
		while(i--){
			ResultPtr[4-i] = *Ptr8++;
		}
		return 4;
	}
	else if(InputType == C_UINT16){                                             // Data in unsigned 16 bit format
        DeSerialize16Bit(Ptr8, &T16);
        T32 = (UINT32) T16;
        TmpPtr = (BYTE *)&T32;
        Serialize32Bit(ResultPtr, T32);			                            //Results are in stored in the buffer
        return 2;                                                               // Only 1 word considered
    }
	else if(InputType == C_UINT16LF){											// LSB First
		//DeSerialize16BitMSB(Ptr8, &T16);
        T32 = (UINT32) T16;
        TmpPtr = (BYTE *)&T32;
        Serialize32BitMSB(ResultPtr, T32);			                        //Results are in stored in the buffer
        return 2;                                                               // Only 1 word considered		
	}
    // All other conditions not handled now
    return 0;                                                                   // Not handled
}
/* End Function ConvertTo32bit() */


/* Function ConvertInputDTtoMetricT() */
BYTE ConvertInputDTtoMetricT(BYTE *RawDataPtr, BYTE *ConvertedDataPtr, BYTE InputDataType, BYTE DataType, BYTE DecimalPoint)
{
    BYTE ResultBuffer[5], Index0, Index1, Index2, Index3, Index4, Index5, Index6, Index7,Sign, Retval, *Ptr, Flag;
    float F;
    double D;
    UINT16 UT16;
    UINT32 UT32;
    INT16 ST16;
    INT32 ST32;
    
    Index0 = Index1 = Index2 = Index3 = 4;                                      // default index is 4 to avoid junk  
    Index4 = Index5 = Index6 = Index7 = 4;
    Sign   = 0;                                                                 // default is unsigned type
    Retval = 0;       
    switch(InputDataType){
        
        case C_SINT16MF:     
            Sign   = 1;
            
        case C_UINT16MF:     
            Index0 = 1;
            Index1 = 0;
            Retval = 2;
            break;
            
        case C_SINT32MF:   
            Sign   = 1;
            
        case C_UINT32MF:  
//            Index0 = 3;
//            Index1 = 2;
//            Index2 = 1;
//            Index3 = 0;
//            Retval = 4;
//            break;
            
        case C_FloatMF:    
            Index0 = 3;
            Index1 = 2;
            Index2 = 1;
            Index3 = 0;
            Retval = 4;
            break;
            
        case C_SINT16LF:  
            Sign   = 1;
            
        case C_UINT16LF:   
            Index0 = 0;
            Index1 = 1;
            Retval = 2;
            break;
            
        case C_SINT32LF:  
            Sign   = 1;
            
        case C_UINT32LF:      
//            Index0 = 0;
//            Index1 = 1;
//            Index2 = 2;
//            Index3 = 3;
//            Retval = 4;
//            break;
            
        case C_FloatLF:     
            Index0 = 0;
            Index1 = 1;
            Index2 = 2;
            Index3 = 3;
            Retval = 4;
            break;
            
        case C_SINT32WAMF:   
            Sign   = 1;
            
        case C_UINT32WAMF:  
//            Index0 = 1;
//            Index1 = 0;
//            Index2 = 3;
//            Index3 = 2;
//            Retval = 4;
//            break;
            
        case C_FloatWAMF:     
            Index0 = 1;
            Index1 = 0;
            Index2 = 3;
            Index3 = 2;
            Retval = 4;
            break;
            
        case C_SINT32WALF:   
            Sign   = 1;
            
        case C_UINT32WALF:
//            Index0 = 0;
//            Index1 = 1;
//            Index2 = 2;
//            Index3 = 3;
//            Retval = 4;
//            break;
            
            
        case C_FloatWALF:
            Index0 = 0;
            Index1 = 1;
            Index2 = 2;
            Index3 = 3;
            Retval = 4;
            break;
            
        case C_DoubleMF:
            Index0 = 7;
            Index1 = 6;
            Index2 = 5;
            Index3 = 4;
            Index4 = 3;
            Index5 = 2;
            Index6 = 1;
            Index7 = 0;
            Retval = 8;
            break;
        
        case C_DoubleLWF:
        case C_DoubleLF:
            Index0 = 0;
            Index1 = 1;
            Index2 = 2;
            Index3 = 3;
            Index4 = 4;
            Index5 = 5;
            Index6 = 6;
            Index7 = 7;
            Retval = 8;
            break;
        
//        case C_DoubleLWF:
//            Index0 = 6;
//            Index1 = 7;
//            Index2 = 4;
//            Index3 = 5;
//            Index4 = 2;
//            Index5 = 3;
//            Index6 = 0;
//            Index7 = 1;
//            Retval = 8;
//            break;
        
        case C_DoubleMWF:
            Index0 = 1;
            Index1 = 0;
            Index2 = 3;
            Index3 = 2;
            Index4 = 5;
            Index5 = 4;
            Index6 = 7;
            Index7 = 6;
            Retval = 8;
            break;
        
            
        default:
        
            break;
             
    }
    
    
    if(DataType == C_Uint16){
        ConvertedDataPtr[1] = RawDataPtr[Index0];
        ConvertedDataPtr[0] = RawDataPtr[Index1];
        //Retval = 2;
    }
    else if(DataType == C_Uint32){
        if(InputDataType < C_UINT32MF){
            ConvertedDataPtr[3] = RawDataPtr[Index0];
            ConvertedDataPtr[2] = RawDataPtr[Index1];
            ConvertedDataPtr[1] = 0;
            ConvertedDataPtr[0] = 0;
        }
        else if(InputDataType < C_FloatWAMF){
            ConvertedDataPtr[3] = RawDataPtr[Index0];
            ConvertedDataPtr[2] = RawDataPtr[Index1];
            ConvertedDataPtr[1] = RawDataPtr[Index2];
            ConvertedDataPtr[0] = RawDataPtr[Index3];
        }
//        else{
//            Ptr = &F; 
//            Ptr[0] = RawDataPtr[Index0];
//            Ptr[1] = RawDataPtr[Index1];
//            Ptr[2] = RawDataPtr[Index2];
//            Ptr[3] = RawDataPtr[Index3];
//            
//            UT32   = (float)F;
//            Ptr    = &UT32; 
//            
//            ConvertedDataPtr[0] = Ptr[0];
//            ConvertedDataPtr[1] = Ptr[1];
//            ConvertedDataPtr[2] = Ptr[2];
//            ConvertedDataPtr[3] = Ptr[3];
//        }
        //Retval = 4;
    }
    else if(DataType == C_Float){
        Flag = 0;
        if(InputDataType < C_UINT32MF){
            if(Sign){
                Ptr = &ST16;
                Ptr[0] = RawDataPtr[Index0];
                Ptr[1] = RawDataPtr[Index1];
                F = (float)ST16;
                F /= Pow10[DecimalPoint]; 
            }
            else{
                Ptr = &UT16;
                Ptr[0] = RawDataPtr[Index0];
                Ptr[1] = RawDataPtr[Index1];
                F = (float)UT16;
                F /= Pow10[DecimalPoint]; 
            }
        }
        else if(InputDataType < C_FloatWAMF){
            if(Sign){
                Ptr = &ST32;
                Ptr[0] = RawDataPtr[Index0];
                Ptr[1] = RawDataPtr[Index1];
                Ptr[2] = RawDataPtr[Index2];
                Ptr[3] = RawDataPtr[Index3];
                F = (float)ST32;
                F /= Pow10[DecimalPoint]; 
            }
            else{
                Ptr = &UT32; 
                Ptr[0] = RawDataPtr[Index0];
                Ptr[1] = RawDataPtr[Index1];
                Ptr[2] = RawDataPtr[Index2];
                Ptr[3] = RawDataPtr[Index3];
                F = (float)UT32; 
                F /= Pow10[DecimalPoint]; 
            }
        }
        else if(InputDataType < C_DoubleMF){
            Ptr = &F;
            Ptr[0] = RawDataPtr[Index0];
            Ptr[1] = RawDataPtr[Index1];
            Ptr[2] = RawDataPtr[Index2];
            Ptr[3] = RawDataPtr[Index3];                                                                            
        }
        else{
            Ptr = &D;
            Ptr[0] = RawDataPtr[Index0];
            Ptr[1] = RawDataPtr[Index1];
            Ptr[2] = RawDataPtr[Index2];
            Ptr[3] = RawDataPtr[Index3]; 
            Ptr[4] = RawDataPtr[Index4];
            Ptr[5] = RawDataPtr[Index5];
            Ptr[6] = RawDataPtr[Index6];
            Ptr[7] = RawDataPtr[Index7]; 
            F = D;
        }
        Ptr = &F;
        ConvertedDataPtr[3] = Ptr[0];
        ConvertedDataPtr[2] = Ptr[1];
        ConvertedDataPtr[1] = Ptr[2];
        ConvertedDataPtr[0] = Ptr[3];                                                                                
        //Retval = 4;
    }
    else{
        Flag = 0;
        if(InputDataType < C_UINT32MF){
            if(Sign){
                Ptr = &ST16;
                Ptr[0] = RawDataPtr[Index0];
                Ptr[1] = RawDataPtr[Index1];
                D = (double)ST16;
                D /= Pow10[DecimalPoint]; 
            }
            else{
                Ptr = &UT16;
                Ptr[0] = RawDataPtr[Index0];
                Ptr[1] = RawDataPtr[Index1];
                D = (double)UT16;
                D /= Pow10[DecimalPoint]; 
            }
        }
        else if(InputDataType < C_FloatWAMF){
            if(Sign){
                Ptr = &ST32;
                Ptr[0] = RawDataPtr[Index0];
                Ptr[1] = RawDataPtr[Index1];
                Ptr[2] = RawDataPtr[Index2];
                Ptr[3] = RawDataPtr[Index3];
                D = (double)ST32;
                D /= Pow10[DecimalPoint]; 
            }
            else{
                Ptr = &UT32; 
                Ptr[0] = RawDataPtr[Index0];
                Ptr[1] = RawDataPtr[Index1];
                Ptr[2] = RawDataPtr[Index2];
                Ptr[3] = RawDataPtr[Index3];
                D = (double)UT32; 
                D /= Pow10[DecimalPoint]; 
            }
        }
        else if(InputDataType < C_DoubleMF){
            Ptr = &F;
            Ptr[0] = RawDataPtr[Index0];
            Ptr[1] = RawDataPtr[Index1];
            Ptr[2] = RawDataPtr[Index2];
            Ptr[3] = RawDataPtr[Index3];   
            D = (double)F;
        }
        else{
            Ptr = &D;
            Ptr[0] = RawDataPtr[Index0];
            Ptr[1] = RawDataPtr[Index1];
            Ptr[2] = RawDataPtr[Index2];
            Ptr[3] = RawDataPtr[Index3]; 
            Ptr[4] = RawDataPtr[Index4];
            Ptr[5] = RawDataPtr[Index5];
            Ptr[6] = RawDataPtr[Index6];
            Ptr[7] = RawDataPtr[Index7]; 
            //F = D;
        }
        Ptr = &D;
        ConvertedDataPtr[7] = Ptr[0];
        ConvertedDataPtr[6] = Ptr[1];
        ConvertedDataPtr[5] = Ptr[2];
        ConvertedDataPtr[4] = Ptr[3]; 
        ConvertedDataPtr[3] = Ptr[4];
        ConvertedDataPtr[2] = Ptr[5];
        ConvertedDataPtr[1] = Ptr[6];
        ConvertedDataPtr[0] = Ptr[7]; 
    }
    return Retval;
}
/*END Function ConvertInputDTtoMetricT*/






/* Function DisplayLCD() - Displays Analog, Flow and RS485 Parameters */
void DisplayLCD(void) {
    BYTE i, *Ptr8, RS485DP[2], RS485DataType, RS485index, RS485DataIndex, Val, TemBuf[4];
    UINT16 T16, ScrLine;
    INT16 ST16;
    UINT32 T32;
    INT32 ST32;
    float f;

    if (ModeChg == 1) {                                                         // Display Title / Units
        ClearLine(0);                                                           // Clear First line
        ClearLine(1);                                                           // Clear Second line
        if(Screen == 0){
            
        }
        //Code here to display title and unit
        else if (Screen < 5) {                                                  // Analog Values
            ScrLine = (((Screen-1) *2) * 8) + 0x100;
            PrtSMsg(0, ScrLine);                                                // Line#1 Title and Units
            PrtSMsg(1, ScrLine + 8);                                            // Line#2 Title and units
        } 
        else if (Screen < 13) {                                                 // Flow Screens
            ScrLine = ((Screen - 5) * 8) + 0x140;
            PrtSMsg(0, ScrLine);                                                // Line#1 Title RF and unit
            PrtCmd(LineAddr[1]);                                                // Line#2 TF 
            PrtChr('T');
            PrtChr('F');
            PrtChr('#');
        }
        else if(Screen == 13)
        {
            
        }
        else if(Screen < 65)
        {                                                                       // RS485
            RS485index = Screen - 14;                                           // To find the index of the RS485RawDataBuff
            RS485DataIndex = (RS485index) * 2;
            ScrLine = ((Screen - 14) * 16) + 0x180;
            PrtSMsg(0, ScrLine);                                                // Line#1 Title: Print 4 characters from start location
            PrtSMsg(1, ScrLine + 8);                                            // Line#2 Title
           /* if(!RS485index){ Index = 0;}
            else {
                i = 0; Index = 0;
                do{
                    RS485DataType[i] = (RS485InputDataType[i] & 0xff) >> 2;
                    if(RS485DataType[i] < 2){
                        Index += 2;
                    }
                    else Index += 4;
                }while(++i < RS485DataIndex); 
            }*/
            // Calculate the start address of RS485 data, data type and DP
        } 
        if(Bit_test(SystemSettings,6)){
            if (Screen == 65){                                                 // ModemDiag Screen
                PrtCmd(LineAddr[0]);
                PrtChr('S');
                PrtChr('t');
                PrtChr('a');
                PrtChr(':');
                PrtCmd(LineAddr[0]+8);
                PrtChr('R');
                PrtChr('e');
                PrtChr('s');
                PrtChr(':');
                PrtCmd(LineAddr[1]);
                PrtChr('C');
                PrtChr('S');
                PrtChr('Q');
                PrtChr(':');
                PrtCmd(LineAddr[1]+8);
                PrtChr('T');
                PrtChr('i');
                PrtChr('m');
                PrtChr(':');
            }
            else if(Screen == 66){                                                  // Mqtt Diag Screen
                DMsg(0,1,12);                                                       // Mqtt State
                DMsg(1,1,13);                                                       // Mqtt Status
            }
            else if(Screen == 67){                                                  // Gprs rcv buf screen

            } 
        }
         ModeChg = 0;                                                            // Done updating display for screen selected
    }

    // Display Values now
    
    if(Screen == 0){                                                            // To Display the Date and Time & Alarms
        DispDateTime(0,&DateTime);
        DispAlarms(1);                                                  
    }
    else if (Screen < 5) {                                                      // Analog Values / Flow Values
        ScrLine = (Screen-1) * 2;                                               // 2 Analog values per screen
        i = 0;
        do {
            if (Bit_test(ConfiguredANChannels, ScrLine)) {                        // Channel is configured as analog
                DisplayValue(0, i, Analog[ScrLine], ANDP[ScrLine]);                  // Display in line#1/2, Analog, with DP
            } 
            else {
                PrtCmd(LineAddr[i]+6);
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x');
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x');
            }
            ScrLine++;
        } while (++i < 2);
    } 
    else if (Screen < 13) {                                                     // Flow Values 2 line per Flow
        ScreenTmp = Screen - 5;
        if(ScreenTmp < (AnFlowCount + DigFlowCount)){
           DisplayValue(1,0, RF[ScreenTmp], RFDP[ScreenTmp]);                   // Flow Rate
           DisplayTF(1, ScreenTmp);                                             // Total Flow
        }
        else{
            i = 0;
            do{
                PrtCmd(LineAddr[i]+6);
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x');
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x'); 
            }while(++i < 2);
        }
    }
    else if(Screen == 13)                                                       // User modem screen
    {
        //DisplayModemResText();
        if(GSMEntryState > C_SendData){
            //DisplayMQTTResText();
        }
        else{
            DMsg(1,1,16);                                                       // Show the blank line
        }
    }
    else if(Screen < 65)
    {                                                                       // RS485 Screens (2 Param per screen)
        ScreenTmp = Screen - 14 ;
        ScrLine = ScreenTmp * 2;
        Val = Index;
        
        
        /*i = 0;
        do {
            RS485DP[ScrLine] = RS485InputDataType[ScrLine] & 0x03;
            RS485DataType[ScrLine] = (RS485InputDataType[ScrLine] & 0xff) >> 2;
            if (RS485DataType[ScrLine] == C_UINT16MF) {                           // Unsigned int16
                Ptr8 =(BYTE *) &T16;
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                DisplayUnsigned(i, (UINT16) T16, RS485DP[ScrLine]);
            }
			else if(RS485DataType[ScrLine] == C_UINT16LF){
				/* Write code *
			}
            else if (RS485DataType[ScrLine] == C_SINT16MF) {                      // Signed int16
                Ptr8 = (BYTE *)&ST16;
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8 = RS485RawDataBuf[Val++];
                DisplaySigned(i, ST16, RS485DP[ScrLine]);
            }
			else if(RS485DataType[ScrLine] == C_SINT16LF){
				/* Write code *
			}
            else if (RS485DataType[ScrLine] == C_UINT32LF) {                      // Unsigned int32
                Ptr8 = (BYTE *)&T32;
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8 = RS485RawDataBuf[Val++];
                DisplayUnsigned(i, T32, RS485DP[ScrLine]);
            } 
            else if(RS485DataType[ScrLine] == C_UINT32LF){
                TemBuf[1] = RS485RawDataBuf[Val++];
                TemBuf[0] = RS485RawDataBuf[Val++];
                TemBuf[3] = RS485RawDataBuf[Val++];
                TemBuf[2] = RS485RawDataBuf[Val++];
                DeSerialize32Bit((BYTE *)&TemBuf[0], &T32);
                DisplayUnsigned(i, T32, RS485DP[ScrLine]);
            }
            else if(RS485DataType[ScrLine] == C_SINT32){                        // Signed int32
                Ptr8 = (BYTE *)&ST32;
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8 = RS485RawDataBuf[Val++];
                DisplaySigned(i, ST32, RS485DP[ScrLine]);
            }
			else if(RS485DataType[ScrLine] == C_SINT32LF){
				/* Write code *
			}
            else if(RS485DataType[ScrLine] == C_FloatMSB){                                               // Float
                Ptr8 = (BYTE *)&f;
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8 = RS485RawDataBuf[Val++];
                DisplayFloat(i, f, RS485DP[ScrLine]);
            }
			else if(RS485DataType[ScrLine] == C_floatLF){
				/* Write code *
			}
            ScrLine++;
        } while (++i < 2);*/
        
        i = 0;
        do{
            if(RS485DisplayIndex[ScrLine + i] < 255){
                Ptr8          = &RS485Param[RS485DisplayIndex[ScrLine + i]];
                RS485DataType = RS485DisplayType[ScrLine + i];
                if(RS485DataType == C_Uint16){
                    DisplayUnsigned16(i, Ptr8);
                }
                else if(RS485DataType == C_Uint32){
                    DisplayUnsigned32(i, Ptr8);
                }
                else if(RS485DataType == C_Float){
                    DisplayFloat(i, Ptr8);
                }
                else{
                    DisplayDouble(i, Ptr8);
                }
            }
            else{
                PrtCmd(LineAddr[i]+2);
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x');
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x'); 
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x');
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x'); 
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x');
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x'); 
                PrtChr('x');
            }
            
        }while(++i < 2);
    }    
    if(Bit_test(SystemSettings,6)){
        if(Screen == 65){                                                      // ModemDiag Screen
            PrtCmd(LineAddr[0]+4);
            Bin2BCD(ModemReturn.State);
            DspVal(0, 2);
            PrtCmd(LineAddr[0]+12);
            Bin2BCD(ModemReturn.StatusFlags.Val);
            DspVal(0, 3);
            PrtCmd(LineAddr[1]+4);
            Bin2BCD(ModemIntVar.CSQ);
            DspVal(0, 2);
            PrtCmd(LineAddr[1]+12);
            Bin2BCD(ModemReturn.TimeTaken);
            DspVal(0, 3);
        }
        else if(Screen == 66){                                                      // Mqtt Diag Screen
            PrtCmd(LineAddr[0]+8);
            Bin2BCD(Mqtt_Returns.Response);
            DspVal(0, 2);
            PrtCmd(LineAddr[1]+8);
            Bin2BCD(Mqtt_Returns.ErrorFlags.Val);
            DspVal(0, 2);

        }
        else if(Screen == 67){
            PrtCmd(0x80);
            i = 0;
            do{
                PrtChr(GPRS_Credentials.RcvDataBuffer[i]);
                if(i == 15)PrtCmd(0xc0);
            }while(++i < 32);
        }
    }
}
/* End Function DisplayLCD() */

/**/
void DisplayUnsigned16(BYTE Line, BYTE *DataPtr)
{
    UINT16_VAL T16;
    T16.byte.HB = DataPtr[0];
    T16.byte.LB = DataPtr[1];
    
    PrtCmd(LineAddr[Line]+3);
    ChannelDisp = 0;
    Bin2BCD(T16.Val);
    DspVal(0, 4);                                                              // To display the TF
    ChannelDisp = 1;
}
/**/

/**/
void DisplayUnsigned32(BYTE Line, BYTE *DataPtr)
{
    UINT32_VAL T32;
    T32.byte.LB = DataPtr[3];
    T32.byte.HB = DataPtr[2];
    T32.byte.UB = DataPtr[1];
    T32.byte.MB = DataPtr[0];
    
    PrtCmd(LineAddr[Line]+3);
    ChannelDisp = 0;
    Bin2BCD(T32.Val);
    DspVal(0, 9);                                                              // To display the TF
    ChannelDisp = 1;
}
/**/

/**/
void DisplayFloat(BYTE Line, BYTE *DataPtr)
{
    UINT32 T32;
    UINT16 T16;
    BYTE *Ptr;
    float F;
    Ptr = &F;
    Ptr[0] = DataPtr[3];
    Ptr[1] = DataPtr[2];
    Ptr[2] = DataPtr[1];
    Ptr[3] = DataPtr[0];
    PrtCmd(LineAddr[Line]+1);
    //ChannelDisp = 0;
    if(Bit_test(Ptr[3],7)){
        Bit_Clear(&Ptr[3],7);
        //Sign = 1;
        PrtChr('-');
    }
    else{
        //Sign = 0;
        PrtChr(' ');
    }
    T32 = (UINT32)F;
    F   = F - (float)T32;
    F = (F * (float)100);
    T16 = (UINT16)F;
    Bin2BCD(T32);
    DspVal(16, 9);                                                              // To display the TF
    PrtChr('.');
    Bin2BCD(T16);
    DspVal(16, 1);                                                              // To display the TF 
    //Sign = 0;
    //ChannelDisp = 0;
}
/**/
void DisplayDouble(BYTE Line, BYTE *DataPtr)
{
    UINT32 T32;
    UINT16 T16;
    BYTE *Ptr;
    double D;
    Ptr = &D;
    Ptr[0] = DataPtr[7];
    Ptr[1] = DataPtr[6];
    Ptr[2] = DataPtr[5];
    Ptr[3] = DataPtr[4];
    Ptr[4] = DataPtr[3];
    Ptr[5] = DataPtr[2];
    Ptr[6] = DataPtr[1];
    Ptr[7] = DataPtr[0];
    
    ChannelDisp = 0;
    PrtCmd(LineAddr[Line]+1);
    if(Bit_test(Ptr[7],7)){
        Bit_Clear(&Ptr[7],7);
        PrtChr('-');
       // Sign = 1;
    }
    else{
       // Sign = 0;
        PrtChr(' ');
    }
    T32 = (UINT32)D;
    D   = D - (double)T32;
    D = (D * (double)1000);
    T16 = (UINT16)D;
    //ChannelDisp = 0;
    Bin2BCD(T32);
    DspVal(16, 9);                                                              // To display the TF
    PrtChr('.');
    Bin2BCD(T16);
    DspVal(16, 2);                                                              // To display the TF 
    //ChannelDisp = 1;
    //Sign = 0;
   // ChannelDisp = 0;
}



void DisplayTF(BYTE LineNo, BYTE ChannelIndex)
{
    BYTE T8, Tmp;
    UINT16 T16;
    PrtCmd(LineAddr[LineNo]+3);
    Bin2BCD(TF[ChannelIndex]);
    DspVal(16, 9);                                                              // To display the TF
    if(TFDP[ChannelIndex]){
        PrtChr('.');
        T8  = TFDP[ChannelIndex];
        if(T8 > 2)T8 = 2;
        T16 = TFAdp[ChannelIndex];
        Bin2BCD(T16);
        PrtChr(BCDValue[2]);
        if(T8 == 2){
            PrtChr(BCDValue[1]);
        }
    }  
}
/**/
/*PrtSMsg() - To print the character which is stored in the EEPROM*/
void PrtSMsg(BYTE LineNo, UINT16 EEPROMAddr) {
    BYTE i = 0, T8;
    PrtCmd(LineAddr[LineNo]);
    do {
        T8 = Read_Ext_EEPB(EEPROMAddr++);
        if(T8 == 0)T8 = ' ';
        PrtChr(T8);                                    // Title
    } while (++i < 4);
    PrtCmd(LineAddr[LineNo] + 0x0c);
    i = 0;
    do {
        T8 = Read_Ext_EEPB(EEPROMAddr++);
        if(T8 == 0)T8 = ' ';
        PrtChr(T8);
    } while (++i < 4);
}

/* Function ClearLine() - Clears Line selected */
void ClearLine(BYTE LineNo) {
    BYTE i;
    PrtCmd(LineAddr[LineNo]);
    i = 0;
    do {
        PrtChr(' ');
    } while (++i < 16);
}
/* End Function ClearLine() */

/* Function PrtCmd() - Prints a command to the display */
void PrtCmd(BYTE Cmd) {
	LCDData = Cmd;
	LCDCommand = 1;
	LCDAccess = 1;
	ClrWdt();
	while(LCDAccess);
}
/* End Function PrtChr() */

/* Function PrtChr() - Prints a character to the display */
void PrtChr(unsigned char db)
{
	LCDData = db;
	LCDCommand = 0;
	LCDAccess = 1;
	ClrWdt();
	while(LCDAccess);
}
/* End Function PrtChr() */

/* Function CheckTimings() - Checks if time to save periodic record, day record, communicate to server */
void CheckTimings(BYTE Mode ,UINT16 TimeInterval) {
    BYTE Tmp8 = 0, Temp, ST8 = 0;
    UINT16 T16 = 0, TMP1, TMP16;
    
    if(PrevMinutes != DateTime.Minutes){
//    if(PrevMinutes != DateTime.Seconds){
        if(Mode == 0){                                                              // MODE 0 - Periodic Record: 1 - GPRS Interval: 2 - SMS Interval
            Tmp8 = PrevLogMin;
            T16 = PrevLogHr;
            TMP16 = LogCounter;
            TFRecFlag = SET;
        }
        else if(Mode == 1){
            Tmp8 = PrevComMin;
            T16 = PrevComHr;
            TMP16 = GPRSCounter;
            if(++HealthCounter >= 4){
                HealthCounter = CLEAR;
                SendHealthStatusToServerFlag = SET;
            }
        }
        else if(Mode == 2){
            Tmp8 = PrevSMSMin;
            T16 = PreSMSHr;
            ST8 = PreSMSDay;
            TMP16 = SMSCounter;
            PrevMinutes = DateTime.Minutes;            
        }
        //DayRecordCheck                                                            
        if(DateTime.Date ^ PrevDate){
            PrevDate = DateTime.Date;
            if(Bit_test(SystemSettings,3)){
                UpdateTimeServerParam = 1;
            }
            if(Bit_test(SystemSettings,4)){
                 UpdateTimefromModem = 1;
            }
            //DayRecFlag = SET;
        }
        //Record Saving, Communication and SMS Interval Checking
        if((TimeInterval < 1441) && (TimeInterval > 0)){                              // Min based
            //if(Tmp8 != DateTime.Minutes){	
                if((TimeInterval == 5) || (TimeInterval == 15) || (TimeInterval == 30) || (TimeInterval == 0)){
                    if((DateTime.Minutes % TimeInterval) == 0) {
                        if(Mode == 0) PerRecFlag = SET;
                        else if(Mode == 1) GSMCommunicateFlag = SET;
                        else { SMSFlag = SET; PeriodicSMSFlag = SET;}
                    }
                }
                else {
                    if(++TMP16 >= TimeInterval){
                        TMP16 = 0;
                        if(Mode == 0) PerRecFlag = SET;
                        else if(Mode == 1) GSMCommunicateFlag = SET;
                        else { SMSFlag = SET; PeriodicSMSFlag = SET;}
                    }
                }
             //   Tmp8 = DateTime.Minutes;
            //}
        }
        else{
            
        }
//        else if((TimeInterval >= 60)&&(TimeInterval < 10080)){                                 // Hour based Calculation
//            if(Tmp8 != DateTime.Minutes){
//                if(TimeInterval % 60) PerfectInterval = CLEAR;
//                else PerfectInterval = SET;
//                if(PerfectInterval){
//                    if(DateTime.Hours ==  (TimeInterval/60)){
//                        if((TimeInterval % 60) == DateTime.Minutes){
//                            if(Mode == 0) PerRecFlag = SET;
//                            else if(Mode == 1) GSMCommunicateFlag = SET;
//                            T16 = DateTime.Hours;
//                        }
//                    }
//                }
//                else{
//                    if(++T16 >= TimeInterval){
//                        if(Mode == 0) PerRecFlag = SET;
//                        else if(Mode == 1) GSMCommunicateFlag = SET;
//                        T16 = CLEAR;
//                    }
//                }
//                Tmp8 = DateTime.Minutes;
//            }
//        }
//        else if((TimeInterval >= 60)&&(TimeInterval <= 1440)&&(Mode == 2)){         // Hour Calculation
//            if(T16 != DateTime.Hours){
//                if(TimeInterval % 60) PerfectInterval = CLEAR;
//                else PerfectInterval = SET;
//                if(PerfectInterval){
//                    Temp = (SMS_Log_StHr+(TimeInterval/60)) % 24;
//                    if(DateTime.Hours == Temp){
//                        SMS_Log_StHr = DateTime.Hours;
//                        SMSFlag = SET; PeriodicSMSFlag = SET;
//                    }
//                    T16 =  DateTime.Hours;
//                }
//                else{
//                    if(++T16 >= TimeInterval){
//                        SMSFlag = SET; PeriodicSMSFlag = SET;
//                        T16     = 0;
//                    }
//                }
//            }
//        }
//        else if((TimeInterval > 1440)&& (Mode == 2)){                               //Day Calculation
//            if(ST8 != DateTime.Date){
//                TMP1 = TimeInterval / 1440;
//                if(++DateIncrement >= TMP1){
//                    DateIncrement = 0;
//                    SMS_DAY = 1;
//                    SMS_MIN = 0;
//                } 
//                ST8 = DateTime.Date;
//            }
//
////            if(SMS_DAY){
////                TMP1 = TimeInterval % 1440;
////                if(++SMS_MIN >= TMP1){
////                    SMS_MIN = 0;
////                    SMS_DAY = 0;
////                    SMSFlag = SET; PeriodicSMSFlag = SET;
////                }
////            }
//        }
//        if((TimeInterval > 10080)&&(Mode == 1)){                                // If GPRS Interval is greater than a week
//            GSMCommunicateFlag = SET;
//        }
        if(Mode == 0){                                                          // MODE 0 - Periodic Record: 1 - GPRS Interval: 2 - SMS Interval
            PrevLogMin = Tmp8;
            PrevLogHr = T16;
            LogCounter = TMP16;
        }
        else if(Mode == 1){
            PrevComMin = Tmp8;
            PrevComHr = T16;
            GPRSCounter = TMP16;
            if(!CommunicationInterval){
                GSMCommunicateFlag = CLEAR;
            }
        }
        else if(Mode == 2){
            PrevSMSMin = Tmp8;
            PreSMSHr = T16;
            PreSMSDay = ST8;
            SMSCounter = TMP16;
            if(!SMSCommInterval){
                PeriodicSMSFlag = CLEAR;
            }
        }  
    }
}
/* End Function CheckTimings() */

/* Function LogDayRecord() - Logs all total flow information */
void LogDayRecord(BYTE *LogBuffPtr) {
    BYTE i, *StartPtr, Limit, *PTR;
    float F32;
    double D32;
    StartPtr = LogBuffPtr;
    Serialize32Bit(LogBuffPtr, MakeDate32(&DateTime));
    LogBuffPtr += 4;
    // Log TF
    Limit = AnFlowCount + DigFlowCount;
    i = 0;
    while(i < Limit){
        if(!CODETYPE){
            F32  = (float)TF[i];
            F32 *= (float)Pow10[TFDP[i]];
            F32 += (float)TFAdp[i];
            F32 /= (float)Pow10[TFDP[i]];
            PTR  = (BYTE *)&F32;
            Serialize32BitFloatMSB(LogBuffPtr, PTR);                                // Total Flow
            LogBuffPtr += 4;
        }
        else{
            
            D32  = (double)TF[i];
            D32 *= (double)Pow10[TFDP[i]];
            D32 += (double)TFAdp[i];
            D32 /= (double)Pow10[TFDP[i]];
            PTR  = (BYTE *)&D32;
            memcpy(LogBuffPtr,PTR,8);
            LogBuffPtr += 8;
        }
        i++;
    } 
    SaveRecord(C_DayRecord, &DayRecStruct, &TFRecStruct, StartPtr);             //Save the record in EEPROM
}
/* End Function LogDayRecord() */

/* Function LogTFRecord() - Log all the RF and TF information*/
void LogTFRecord(BYTE *LogBuffPtr) {
    BYTE i, *StartPtr, Limit;

    StartPtr = LogBuffPtr;
    Serialize32Bit(LogBuffPtr, MakeDate32(&DateTime));
    LogBuffPtr += 4;
    // Log TF
    Limit = AnFlowCount + DigFlowCount;
    i = 0;
    while(i < Limit){
        Serialize32Bit(LogBuffPtr, TF[i]);                                   // Total Flow
        LogBuffPtr += 4;
        Serialize32Bit(LogBuffPtr, TFDec[i]);                                // Total Flow
        LogBuffPtr += 4;
        i++;
    } 
    SaveRecord(C_TfRecord, &PerRecStruct, &TFRecStruct, StartPtr);              //Save the record in EEPROM
}
/* End Function LogTFRecord() */

/* Function CreatePeriodicRecSnap() - Creates a snapshot of variables when called */
void CreatePeriodicRecSnap(BYTE *LogBuffPtr) {
    BYTE i, *StartPtr, *PTR, Limit;
    float F32;
    float D32;
    StartPtr = LogBuffPtr;
    
  /*  Analog[0] = 12.23;                                                          // Test
    Analog[1] = 45.6;
    
    RF[0] = 36.2;
    RF[1] = 78.0;
    
    TF[0] = 321.1;
    TF[1] = 85.3;*/

    
    // Date/Time                                                      
    Serialize32Bit(LogBuffPtr, MakeDate32(&DateTime));
    LogBuffPtr += 4;                                                            //Copy the Data&Time 
    
    // Analog Values
    i = 0;
    do {                                                                        // Check Analog
        if (Bit_test(ConfiguredANChannels, i)) {
            F32  = Analog[i];
            //F32 /= (float)Pow10[ANDP[i]];
            PTR  = (BYTE *)&F32;
            Serialize32BitFloatMSB(LogBuffPtr, PTR);
            LogBuffPtr += 4;
        }
    } while (++i < 8);
    
    // Check RF/TF
    Limit = AnFlowCount + DigFlowCount;
    i = 0;
    while(i < Limit){
//        F32  = (float)PORTD;//Inputs;
        F32 /= (float)Pow10[RFDP[i]];
        PTR  = (BYTE *)&F32;
        Serialize32BitFloatMSB(LogBuffPtr, PTR);
        LogBuffPtr += 4;
      
//        if(!CODETYPE){
//            F32  = (float)TF[i];
//            //F32 *= (float)Pow10[TFDP[i]];
//            F32 += (float)((float)TFAdp[i]/ (float)1000);
//            //F32 /= (float)Pow10[TFDP[i]];
//            PTR  = (BYTE *)&F32;
//            Serialize32BitFloatMSB(LogBuffPtr, PTR);
//            LogBuffPtr += 4;
//        }
//        else{
        D32  = (double)TF[i];
        D32 += (double)((double)TFAdp[i]/ (double)1000);
        PTR  = (BYTE *)&D32;
        F32  = (float)TF[i];
        //memcpy(LogBuffPtr,PTR,4);
        memcpy(LogBuffPtr,&F32,4);
        LogBuffPtr += 4;
//        }
        i++;
    }
    
    
    // RS485 Param
    i = 0;                                                                      // Length to be calculated in ReadConstants(Need To Add)
    while(i < RS485MetricDataLength){
        *LogBuffPtr++ = RS485Param[i];
        i++;
    }
    

    // Buffer ready to store, T16 has total length
    SaveRecord(C_PeriodicRecord, &PerRecStruct, &TFRecStruct, StartPtr);        //Save the record in EEPROM
}
/* End Function CreatePeriodicRecSnap() */

/* Fuction AlarmErrorServerfailLogs() - logs the Alarm errors and server failure responses */
void AlarmErrorServerfailLogs(void)
{
    
    
    
}
/* End Function AlarmErrorServerfailLogs() */

/* Function DMsg() - Displays selected message on selected line */
void DMsg(BYTE LineNo, BYTE MsgID, UINT16 MsgNo) {
    BYTE i, db;
    PrtCmd(LineAddr[LineNo]);                                                   // Start on selected line
    i = 0;
    do {
        if (!MsgID)db = Msg0[MsgNo][i];                                         // General
        else db = Msg1[MsgNo][i];                                               // Screens
        PrtChr(db);
    } while (++i < 16);
}
/* End Function DMsg() */

/* Function DisplayValue() - Display the value of Analog/RF and TF */
void DisplayValue(BYTE InputType, BYTE LineNo, float Value, BYTE dp) {
    UINT32 T32;
    INT32 Bin32;
    
    PrtCmd(LineAddr[LineNo]+5);                                                 // Start on selected line
    if (dp > 3)dp = 3;
    Value *= (float)Pow10[dp];
    
    if(InputType == 0){    
        ChannelDisp = 1;
        Bin32 = (INT32)Value;
        SBin2BCD(Bin32);
        DspVal(dp, 4);
        ChannelDisp = 0;
    }
    else if(InputType == 1){
        T32 = (UINT32)Value;
        Bin2BCD(T32);
        DspVal(dp, 4);
    }
    else{
        PrtCmd(LineAddr[LineNo]+3);
        T32 = (UINT32)Value;
        Bin2BCD(T32);
        DspVal(dp, 9);                                                          // To display the TF
    }
}

/* Function SBin2BCD - Converts a 32 bit Signed value to a 5 byte BCD Number */
void SBin2BCD(INT32 BinVal) {
    BYTE * BCDPtr;
    BYTE i, j, LNibble;

    j = 0;
    do {
        BCDValue[j] = 0;
    } while (++j < 10);
    if (Bit_test(BinVal, 31)) {
        BinVal = 0 - BinVal;
        Sign = 1;
    } else Sign = 0;
    BCDCarry = 0;
    i = 32;                                                                     // Loop for all bits in the 32 bit number
    do {
        if (Bit_test(BinVal, 31)) BCDCarry = 1;                                 // if(BinVal & 0x80000000)
        else BCDCarry = 0;                                                      // Check condition of the topmost flag
        BCDPtr = &BCDValue[0];
        j = 10;                                                                 // For all 5 bytes
        do {
            LNibble = *BCDPtr & 0x0f;
            LNibble = (LNibble << 1);
            if (BCDCarry)LNibble += 1;
            if (LNibble > 9) LNibble = LNibble + 6;                             // DAA
            if (LNibble > 15) BCDCarry = 1;                                     // Half carry
            else BCDCarry = 0;
            *BCDPtr = LNibble & 0x0f;
            BCDPtr++;                                                           // Next byte in the 10 byte BCD Output
        } while (--j);
        BinVal <<= 1;                                                           // Check Next bit
    } while (--i);
    // Convert to ASCII
    j = 0;
    do {
        BCDValue[j] += 0x30;
    } while (++j < 10);
}
/* End Function SBin2BCD */

/* Function Bin2BCD - Converts a Unsigned 32 bit value to a 5 byte BCD Number */
void Bin2BCD(UINT32 BinVal) {
    BYTE * BCDPtr;
    BYTE i, j, LNibble;

	Sign = 0;
	j = 0;
	do{
		BCDValue[j] = 0;
	}
	while(++j<10);
	BCDCarry = 0;
	i = 32;																			// Loop for all bits in the 32 bit number
	do{
		if(Bit_test(BinVal, 31)) BCDCarry = 1;										// if(BinVal & 0x80000000)
		else BCDCarry = 0;															// Check condition of the topmost flag
		BCDPtr = &BCDValue[0];
		j = 10;																		// For all 5 bytes
		do{
			LNibble = *BCDPtr & 0x0f;
			LNibble = (LNibble << 1);
			if(BCDCarry)LNibble += 1;
			if (LNibble > 9) LNibble = LNibble + 6;									// DAA
			if (LNibble > 15) BCDCarry = 1;											// Half carry
			else BCDCarry = 0;
			*BCDPtr = LNibble & 0x0f;
			BCDPtr++;																// Next byte in the 10 byte BCD Output
		}while(--j);
		BinVal<<=1;																	// Check Next bit
	}while(--i);
	// Convert to ASCII
	j = 0;
	do{
		BCDValue[j] += 0x30;
	}
	while(++j<10);
}
/* End Function SBin2BCD */

/* Function DspVal() - Displays Value with specified # of decimal points */
void DspVal(BYTE i, BYTE j) {
    RFZ = 0;
    if (i > 15) {
        RFZ = 1;
        i = i & 0x0f;                                                           // Get DP alone
    }
    do {
        if (!RFZ) {
            if (BCDValue[j] != 0x30)RFZ = 1;                                    // If not zero then display the character
            if ((j == 0) || (i == j))RFZ = 1;                                   // If decimal point reached
            if (RFZ) {
                if (ChannelDisp) {
                    if (Sign)PrtChr('-');                                       // To Display sign
                    else PrtChr(' ');
                } else {
                    if (Sign)PrtChr('-');                                       // To Display sign
                }
            }
        }
        if (RFZ)PrtChr(BCDValue[j]);
        else PrtChr(' ');
        if (i) {
            if (i == j)PrtChr('.');                                             // Decimal point
        }
    } while (--j < 254);
}
/* End Function DspVal */

/* Function DspVal() - Displays Value with specified # of decimal points */
void DspSMSVal(BYTE i, BYTE j, BYTE *BuffPtr) {
//    BYTE NoOfSMSTxt;
    
    RFZ = 0;
    do {
        if (!RFZ) {
//            if(BCDValue[j] == 0x30) *BuffPtr++ = 0x30;
            if (BCDValue[j] != 0x30)RFZ = 1;                                    // If not zero then display the character
            if ((j == 0) || (i == j))RFZ = 1;                                   // If decimal point reached
            if (RFZ) {
                if (ChannelDisp) {
                    if (Sign)PrtChr('-');                                       // To Display sign
                    else PrtChr(' ');
                } else {
                    if (Sign)PrtChr('-');                                       // To Display sign
                }
            }
        }        
        if (RFZ) *BuffPtr++ = BCDValue[j];
        else *BuffPtr++ = 0x30;
        if (i) {
            if (i == j) *BuffPtr++ = '.';                                        // Decimal point
        }
    } while (--j < 254);
}
/* End Function DspSMSVal */




/* Function ReadConstants() - Reads programmed constants into RAM from EEPROM */
void ReadConstants(void) {
    BYTE i, j, T8, DisplayIndex, DisplayCount;
    UINT16 T16;
    UINT32 T32;
    UINT16_VAL TEMP16;
	UINT32_VAL Temp32;

#if (C_ApplicationSpecific == 1)
    
     ApplicationSpecificReadConstants();
#else
    i = 0;                                                                      // Analog/Flow Setpoint constants
    do {
		// Analog setpoints
        j = i * 8;
        ANSPL[i] = Read_Ext_EEPW(j);                                            // SPL WORD
        ANSPH[i] = Read_Ext_EEPW(j + 2);                                        // SPH WORD
        ANSPLL[i] = Read_Ext_EEPW(j + 4);                                       // SPLL WORD
        ANSPHH[i] = Read_Ext_EEPW(j + 6);                                       // SPHH WORD
        j = i * 2;
        T16 = Read_Ext_EEPW(j + 0x40);                                          // SPMode(LSB), SPRelay(MSB)
        ANSPMode[i] = *((BYTE *)&T16);                                          // LSB BYTE
        ANSPRelay[i] = *((BYTE *)&T16 + 1);                                     // MSB BYTE
        T16 = Read_Ext_EEPW(j + 0x50);                                          // AlmMode(LSB), AlmRelay(MSB)
        ANAlmMode[i] = *((BYTE *) & T16);                                       // LSB BYTE
        ANAlmRelay[i] = *((BYTE *) & T16 + 1);                                  // MSB BYTE
        // Flow Setpoints
        j = i * 4;
        RFSPL[i] = Read_Ext_EEPW(j + 0x60);                                     // RFSPL
        RFSPH[i] = Read_Ext_EEPW(j + 0x62);                                     // RFSPH
        j = i * 2;
        T16 = Read_Ext_EEPW(j + 0x80);                                          // RFSPMode (LSB), RFSPRelay(MSB)
        RFSPMode[i] = *((BYTE *)&T16);                                          // LSB BYTE
        RFSPRelay[i] = *((BYTE *)&T16 + 1);                                     // MSB BYTE
        // Analog Calibration Values
        j = i * 4;
        UserAnalog4mA[i] = Read_Ext_EEPW(j + 0xa0);                             // User set 4mA value
        UserAnalog20mA[i] = Read_Ext_EEPW(j + 0xa2);                            // User set 20mA value
        // Analog normalization values
        Norm4mA[i] = Read_Ext_EEPW(j + 0xe0);                                   // Normalized 4mA value
        Norm20mA[i] = Read_Ext_EEPW(j + 0xe2);                                  // Normalized 20mA value
		// Analog Metrics
		T16 = i * 2;
		T16 += 0x670;
		AnalogMetrics[i] = Read_Ext_EEPW(T16);
    } while (++i < 8);

#endif
    // Channels Configured, Settings, Log/SMS/Comm Intervals, UnitID, FlowKUnits
    ConfiguredANChannels = Read_Ext_EEPW(0x90);                                 // Analog (LSB)
    ConfiguredFlowChannels = Read_Ext_EEPW(0x92);                               // Pulse(MSB), AnalogFlow(LSB)
    SystemSettings = Read_Ext_EEPW(0x94);                                       // System Settings
    LogInterval = Read_Ext_EEPW(0x96);                                          // Periodic Record Log Interval
    CommunicationInterval = Read_Ext_EEPW(0x98);                                // Communicate to server interval
	SMSCommInterval = Read_Ext_EEPW(0x9a);										// SMS Communication to users
    UnitID = Read_Ext_EEPDW(0x870);												// UnitID of this PLC
    
    // Analog DP
    T16 = Read_Ext_EEPW(0xd2);					 								// 2 bits per channel (8x2 = 16 bits)
    i = 0;
    do{
        ANDP[i] = (BYTE)(0x0003 & T16);
        T16 >>= 2;
    }while(++i < 8);
    // Flow DP
    T16 = Read_Ext_EEPW(0xd4);													// RFDP 2 bits per channel
    i = 0;
    do{
        RFDP[i] = (BYTE)(0x0003 & T16);
        T16 >>= 2;
    }while(++i < 8);
    T16 = Read_Ext_EEPW(0xd6);													// TFDP 2 bits per channel
    i = 0;
    do{
        TFDP[i] = (BYTE)(0x0003 & T16);
        T16 >>= 2;
    }while(++i < 8);
    
	// Analog and Flow Channels
    //NoOfAnalogChannelEnabled = NoOfDigitalChannelEnabled = 0;
    AnFlowCount = DigFlowCount = 0;												// No. of flow channels in Analog and Digital
    i = 0;
    do {
        if (Bit_test(ConfiguredANChannels, i)){									// Analog Channel must be chosen first
            //NoOfAnalogChannelEnabled++;
            if(Bit_test(ConfiguredFlowChannels, i)){							// Also chosen as Flow Channel
                AnFlowINDEX[AnFlowCount] = i;									// Array has actual Physical Channel #
				AnFlowCount++;
            }
        }
    } while (++i < 8);
    // Digital Pulse Channels
    i = 0;
    do{
        if((DigFlowCount + AnFlowCount) > 8) break;											// 8 Channels exceeded (Analog + Pulse)
        if(Bit_test(ConfiguredFlowChannels, (i + 8))){
            DigFlowINDEX[DigFlowCount] = i;										// Actual Physical channel
			DigFlowCount++;
        }
    }while(++i < 8);
	// Analog Flow K
	i = 0;																		// Analog Flow K values
	T16 = Read_Ext_EEPW(0xd8);													// 2 bits per channel 00:/hr, 01:/min, 1X:/sec
	do{
		T8 = (BYTE)(0x0003 & T16);
		T16 >>= 2;
		if(T8 == 0)AnalogFlowK[i] = 3600;										// /hr
		else if(T8 == 1)AnalogFlowK[i] = 60;									// /min
		else AnalogFlowK[i] = 1;												// /sec
	}while(++i < 8);
	// Digital Flow K
//	i = 0;																		// Digital Flow K values
//	T16 = Read_Ext_EEPW(0xd0);													// 2 bits per channel (00:P/m3, 01:P/Lt, 10:L/p, 11:m3/p)
//	do{
//		T8 = (BYTE)(0x0003 & T16);
//		T16 >>= 2;
//		T32 = Read_Ext_EEPW(0xc0 + i*2);										// Programmed Flow K
//		if(T8 == 0)DigitalFlowK[i] = T32;										// Pulses/m3
//		else if(T8 == 1)DigitalFlowK[i] = T32 * 1000;							// Pulses/Lit
//		else if(T8 == 2)DigitalFlowK[i] = T32;									// Litre/Pulse - Has to check during calculation
//		else DigitalFlowK[i] = T32;												// m3/Pulse - Has to check during calculation
//	}while(++i < 8);
    
    T16 = Read_Ext_EEPW(0xd0);													// 2 bits per channel (00:P/m3, 01:P/Lt, 10:L/p, 11:m3/p)
    i   = 0;
    do{
        T8              = (BYTE)(0x0003 & T16);
		T16           >>= 2;
		T32             = Read_Ext_EEPW(0xc0 + i*2);     						// Programmed Flow K
        if(T8 == 1){                                                            // Pulses/Lit                                                                                                
           T32  *= 1000; 
        }
        PulseNature[i]  = T8;                                                   // Mode used in calculation
        DigitalFlowK[i] = T32;                                                  // K-Factor
    }while(++i < 8);
    
	// RS485 Parameters
	// RS485 Metric
    DisplayIndex = DisplayCount = 0;
	T16 = 0x690; i = 0;															// RS485 Metric
	do{
		RSMetric[i] = Read_Ext_EEPW(T16);                                       // Metric only a byte for now (RS485 Param)
        
         RS485DisplayIndex[DisplayIndex] = 255;
         RS485DisplayType[DisplayIndex++] = 255;
        
		T16 += 2;
	}while(++i < 100);
	// RS485 Input Data Type / DP
	i = j = 0;																	// Input Data Type(6bits)/DP(2bits)
	do{
		T16 = i;
		T16 *= 2;
		T16 += 0x7a8;															// Start address
		TEMP16.Val = Read_Ext_EEPW(T16);
		RS485InputDataType[j++] = TEMP16.byte.LB;								// LSB
		RS485InputDataType[j++] = TEMP16.byte.HB;						    	// MSB
	}while(++i < 50);
	// RS485 Metric buffer length calculation
    DisplayIndex = DisplayCount = 0;
    i = 0; RS485MetricDataLength = MaxRS485Metrics = 0;
    do{
		if ((RSMetric[i] == 0)||(RSMetric[i] == 0xFFFF))break;												// End of metrics
		else{
			if(RSMetric[i] == 2){
                RS485MetricDataLength += 8;                                     // Flow RF(float), TF(float)
                RS485DisplayIndex[DisplayIndex] = DisplayCount;
                RS485DisplayType[DisplayIndex++] = C_Float;
                DisplayCount += 4;
                RS485DisplayIndex[DisplayIndex] = DisplayCount;
                RS485DisplayType[DisplayIndex++] = C_Float;
                DisplayCount += 4;
            }
			else if(RSMetric[i] == 13){
                RS485MetricDataLength += 48;                                    // Power
                j = 0;
                do{
                    RS485DisplayIndex[DisplayIndex] = DisplayCount;
                    RS485DisplayType[DisplayIndex++] = C_Float;
                    DisplayCount += 4;    
                }while(++j < 10);
                RS485DisplayIndex[DisplayIndex] = DisplayCount;
                RS485DisplayType[DisplayIndex++] = C_Double;
                DisplayCount += 8;
            }
			else if((RSMetric[i] == 8) || (RSMetric[i] == 16)){
                RS485MetricDataLength += 2;                                     // 16 bit flag
                RS485DisplayIndex[DisplayIndex] = DisplayCount;
                RS485DisplayType[DisplayIndex++] = C_Uint16;
                DisplayCount += 2;
            }
			else if((RSMetric[i] == 9) || (RSMetric[i] == 1)){                                          // 32 bit flag
                RS485MetricDataLength += 4;
                RS485DisplayIndex[DisplayIndex] = DisplayCount;
                RS485DisplayType[DisplayIndex++] = C_Uint32;
                DisplayCount += 4;
            }				
			else if((RSMetric[i] > 15) && (RSMetric[i] < 21)){                  // 16 bit flag
                RS485MetricDataLength += 2;
                RS485DisplayIndex[DisplayIndex] = DisplayCount;
                RS485DisplayType[DisplayIndex++] = C_Uint16;
                DisplayCount += 2;
            }
			else if(RSMetric[i] == 22){                                         // 10 byte card id
                RS485MetricDataLength += 10;				
            }
            else if(RSMetric[i] == 23){
                RS485MetricDataLength += 12;
                RS485DisplayIndex[DisplayIndex] = DisplayCount;
                RS485DisplayType[DisplayIndex++] = C_Float;
                DisplayCount += 4;
                RS485DisplayIndex[DisplayIndex] = DisplayCount;
                RS485DisplayType[DisplayIndex++] = C_Double;
                DisplayCount += 8;
            }
			else{
                RS485MetricDataLength += 4;         							// 32 bit binary, float
                RS485DisplayIndex[DisplayIndex] = DisplayCount;
                RS485DisplayType[DisplayIndex++] = C_Float;
                DisplayCount += 4;
            }
			MaxRS485Metrics++;
		}
    }while(++i < 100);
    // Query RS485
    i = 0; T16 = 0x758; T32 = MaxQueryCount = 0;
    do {
        T32 = Read_Ext_EEPDW(T16); T16 += 4;
        RS485Query[i].Length = T32 & 0x000000FF;
        RS485Query[i].StartAddress = (T32 & 0x00FFFF00) >> 8;
        RS485Query[i].ReadWriteCmd = 0X03;											// Always Read 0x03 command
        RS485Query[i].SlaveID = (T32 & 0xFF000000) >> 24;
		if((RS485Query[i].Length == 0) || (RS485Query[i].SlaveID == 0))break;
		else MaxQueryCount++;
    }while(++i < 20);
	// Where each parameter is in the RS485 Raw buffer
    RS485LenIndex[0] = 0;                                                       // Where each parameter starts
    i = 1;                                                                      
    do{
        RS485LenIndex[i] = (RS485Query[i-1].Length * 2) + RS485LenIndex[i-1];	//To calculate the buffer position
    }while(++i < 20);
	
	// Communication to server
	Load_GPRSParam();
	PeriodicSMSConfig = Read_Ext_EEPW(0x888);									// Analog/Flow Channels to send during Periodic SMS
	// Load Alarms that will trigger a SMS
	Temp32.Val = Read_Ext_EEPDW(0x9f0);											// First 4 bytes of Defined SMS Alarms
	DefinedSMSAlarms[0] = Temp32.byte.LB;
	DefinedSMSAlarms[1] = Temp32.byte.HB;
	DefinedSMSAlarms[2] = Temp32.byte.UB;
	DefinedSMSAlarms[3] = Temp32.byte.MB;
	Temp32.Val = Read_Ext_EEPDW(0x9f4);											// Last 4 bytes of Defined SMS Alarms
	DefinedSMSAlarms[4] = Temp32.byte.LB;
	DefinedSMSAlarms[5] = Temp32.byte.HB;
	DefinedSMSAlarms[6] = Temp32.byte.UB;
	DefinedSMSAlarms[7] = Temp32.byte.MB;
	// Load Alarms that will trigger a server alarm message
	Temp32.Val = Read_Ext_EEPDW(0xda0);											// First 4 bytes of Defined Server Alarms
	DefinedServerAlarms[0] = Temp32.byte.LB;
	DefinedServerAlarms[1] = Temp32.byte.HB;
	DefinedServerAlarms[2] = Temp32.byte.UB;
	DefinedServerAlarms[3] = Temp32.byte.MB;
	Temp32.Val = Read_Ext_EEPDW(0xda4);											// Last 4 bytes of Defined Server Alarms
	DefinedServerAlarms[4] = Temp32.byte.LB;
	DefinedServerAlarms[5] = Temp32.byte.HB;
	DefinedServerAlarms[6] = Temp32.byte.UB;
	DefinedServerAlarms[7] = Temp32.byte.MB;
	
	// Misc
	SystemMode = Read_Ext_EEPB(0x88c);                                          // system mode
    RemoteRelayCtrl = Read_Ext_EEPW(0x00dc);									// Relays defined for remote server side control. These relays will not be used for local relay outputs
//	if(Bit_test(SystemSettings,2)){												// Update Time For RTU
	
//		if(Bit_test(SystemSettings,3))UpdateTimefromServer = SET;
//		if(Bit_test(SystemSettings,4))UpdateTimefromModem = SET;
//		if((!UpdateTimefromServer) && (!UpdateTimefromModem))UpdateTimefromModem = SET;	// Both not set then this is the default
//    }
//    else{
//        UpdateTimefromModem = UpdateTimefromServer = CLEAR;
//    }

	// Diagnostic screens
	if(Bit_test(SystemSettings,6))MaxScrn = 67;
	else MaxScrn = 64;

	// Blocks to send
    if(Bit_test(SystemSettings,7))PerRecStruct.BlockToSend = 3;
    else PerRecStruct.BlockToSend = 1;
    
    if(Bit_test(SystemSettings,8))DayRecStruct.BlockToSend = 3;
	else DayRecStruct.BlockToSend = 1;
    
    if(Bit_test(SystemSettings,9))CODETYPE = 1;
    else CODETYPE = 0;

	// Old Code - to be reviewed
       
    // RS485 Baud Rate Selection
/*    T8 = (SystemSettings & 0x0018) >> 3;
    if(T8 == 0){                                                                // For 9600
        U2BRG = 103;
    }
    else if(T8 == 1){                                                           // For 19200
        U2BRG = 51;
    }
    else if(T8 == 2){                                                           // For 38400
        U2BRG = 25;
    }
    else{                                                                       // For 57600
        U2BRG = 16;
    }
    
    T8 = (SystemSettings & 0x0060) >> 5;
    if(T8 == 1){
        U2MODEbits.PDSEL = 0x02;                                                // Odd Parity
    }
    else if(T8 == 2){
        U2MODEbits.PDSEL = 0x01;                                                // Even Parity
    }
    else{
        U2MODEbits.PDSEL = 0x00;                                                // No parity
    }
    */
    // RS485 SlaveID for Slave Mode
    if(!(Bit_test(SystemSettings,1))){
        RS485SlaveID = Read_Ext_EEPW(0x9c);
    }

// For Programming Menu including Decimal Point
    i = 0;
    do{
        ANSPL[i] /= (float) Pow10[ANDP[i]];
        ANSPH[i] /= (float) Pow10[ANDP[i]];                                      
        ANSPLL[i] /= (float) Pow10[ANDP[i]];  
        UserAnalog4mA[i] /= (float) Pow10[ANDP[i]];
        UserAnalog20mA[i] /= (float) Pow10[ANDP[i]]; 
        ANSPHH[i] /= (float) Pow10[ANDP[i]];   
        RFSPL[i] /= (float) Pow10[RFDP[i]];                                      
        RFSPH[i] /= (float) Pow10[RFDP[i]];                                          
    }while(++i < 8);
    
   
    i = 0;
    do{
        SnapshotDef[i] = Read_Ext_EEPB(0x9f8 + i);
    }while(++i < 8);
    // RS485 Display Parameters
//    RS485DisplayIndex[0] = 0;
//    i = 1;
//    do{
//        RS485DisplayIndex[i] = (RS485MetricLength[RSMetric[i - 1]] / 2) + RS485DisplayIndex[i - 1]; 
//    }while(++i < MaxRS485Metrics);
//     
    CreateEventSnapshot(GsmTxBuff);
    //Update = 1;
   // Code here to calculate the various values that we planned on calculating in ReadConstants - Refer to program for details
}
/* End Function ReadConstant*/

/* Function DisplayUnsigned() - To Display unsigned RS485 Data in the display */
void DisplayUnsigned(BYTE LineNo, UINT32 Value, BYTE dp) {
    PrtCmd(LineAddr[LineNo] + 4);                                               // Start on selected line
    Bin2BCD(Value);
    if (dp > 3)dp = 3;
    DspVal(dp, 6);
}
/*End Function DisplayUnsigned*/

/* Function DisplayFloat() - To Display the float RS485 Data in the display *
void DisplayFloat(BYTE LineNo, float Value, BYTE dp) {
    UINT32 T32;

    PrtCmd(LineAddr[LineNo] + 4);                                               // Start on selected line
    Value *= (float) Pow10[dp];
    T32 = (UINT32)Value; 
    Bin2BCD(T32);
    if (dp > 3)dp = 3;
    DspVal(dp, 6);
}
/* End Function DisplayFloat */

/* Function DisplaySigned() - To Display the Signed RS485 Data in the display */
void DisplaySigned(BYTE LineNo, INT32 Value, BYTE dp) {
    PrtCmd(LineAddr[LineNo] + 4);                                               // Start on selected line
    SBin2BCD(Value);
    if (dp > 3)dp = 3;
    DspVal(dp, 6);
}
/* End Function DisplaySigned */

/* Function LogRecords() - To Log the Periodic/Day/ TF Record record*/
void LogRecords(void) {
//    if (DayRecFlag) {
//        DayRecFlag = CLEAR;
//        if(DayRecStruct.StartAddr != DayRecStruct.EndAddr){
//            LogDayRecord(GsmTxBuff);
//            //SendDayRecToServerFlag = 1;                                             // Flag to Send Day Records to server
//        }
//    }
    if (PerRecFlag) {
        PerRecFlag = CLEAR;
        if(PerRecStruct.StartAddr != PerRecStruct.EndAddr){
            CreatePeriodicRecSnap(GsmTxBuff);
            //SendPerRecToServerFlag = 1;                                             // Flag to send Periodic record to server
        }
    }
    if (TFRecFlag) {
        TFRecFlag = CLEAR;
        if(TFRecStruct.StartAddr != TFRecStruct.EndAddr){
            LogTFRecord(GsmTxBuff);
        }
    }
}
/* End Function LogRecord() */

/* Function CalculateValues() - Calculates the various analog values */
void CalculateValues() {
    BYTE i, j, T8;
    float ST32, f;
    i = 0; 
    j = 0;// For all channels
    do {
        if (Bit_test(ConfiguredANChannels, i)) {                                // Have to convert channel
            if(ADCVal[i] < Norm4mA[i])ADCVal[i] = (float)Norm4mA[i]; 
            ST32 = (float) ADCVal[i] - (float) Norm4mA[i];                      // x-clb4ma
            ST32 *= 8192;                                                       // Normalized to 8192
            ST32 /= ((float) Norm20mA[i] - (float) Norm4mA[i]);
            ST32 *= (UserAnalog20mA[i] -  UserAnalog4mA[i]);     // User settings
            ST32 /= 8192;
            ST32 += UserAnalog4mA[i];
            Analog[i] =  ST32;                                           // Converted value in float
            
            // Calculating TF After DP
            f             = (float)TFDec[j] / (float) AnalogFlowK[i];
            f            *= (float)1000; 
            TFAdp[j++]    = (UINT16)f;
        } else Analog[i] = 0;
    } while (++i < 8);
}
/* End Function CalculateValues() */

/* Function EnableADC() - Enable the ADC Function*/
void EnableADC() {
    AD1CON1 = 0b1000010001110000;                                               // A/D enabled, Manual Sampling
    AD1CON2 = 0b0000100000000000;                                               // Straight Samples
    AD1CON3 = 0b0000111100011111;                                               // Sampling and Conversion speeds
    AD1CON4 = 0x0000;                                                           // One word buffer
    AD1CON5 = 0b0000000000000000;                                               // Legacy Mode - Enough for us in this product
    AD1CHS = 0x0000;                                                            // Points to AN0
    ANCFG = 0x0000;                                                             // Bandgap not selected
}
/* End Function EnableADC() */

/* Function EnableI2C() - Enable i2c Function*/
void EnableI2C(void) {
    BYTE i;

    SCLDir = OUTPUT;
    SDADir = OUTPUT;
    SDA = SET;
    __delay_us(1);
    SCL = SET;
    __delay_us(1);
    SDA = CLEAR;
    __delay_us(1);
    SCL = CLEAR;
    __delay_us(1);
    SDA = SET;
    __delay_us(1);
    SCL = SET;
    i = 0;
    do {
        SCL = SET;
        __delay_us(1);
        SCL = CLEAR;
        __delay_us(1);
    } while (++i < 9);
    SCL = SET;
    __delay_us(1);
    SDA = CLEAR;
    __delay_us(1);
    SCL = CLEAR;
    __delay_us(1);
    SCL = SET;
    __delay_us(1);
    SDA = SET;
    __delay_us(1);
    SCL = CLEAR;
    __delay_us(1);

    // I2C
    SCLDir = INPUT;
    SDADir = INPUT;
    I2C1BRG = 40;                                                               //40 - 375hz 32 Mhz, 80khz - 199   //16Mhz, 80khz - 78		// 80KHZ
    I2C1STAT = 0x0000;
    I2C1CON = 0b1000000000000000;
    
    
}
/* End Function EnableI2C() */

/* Function EnableUART - Initializes the port bits and UART For Modem Communication */
void EnableUART(void) {
    // Serial Port 1
    GSM_TX_Dir = INPUT;
    GSM_RX_Dir = INPUT;
    U1MODE = 0b1000100000000000;                                                // BRGH=0,No Parity
    U1STA = 0b0000010000000000;                                                 // Normal Receive - TX Enable
    U1BRG = 103;                                                                // FOsc=32Mhz, FCY=FOSC / 2, 9600 baud
    PowerOnModem();
    GsmPowerONOFFTimer = CLEAR; 
    Nop();
}
/* End Function EnableUART(); */

/* Function EnableRS485() - Initializes the port bits and uart for rs485 communication */
void EnableRS485(){
    //Serial Communication
    U2MODE = 0b1000100000000000;                                                // BRGH=0,No Parity
    U2STA = 0b0000010000000000;                                                 // Normal Receive - TX Enable
    U2BRG = 103;                                                                //FOsc=32Mhz, FCY=FOSC / 2, 9600 baud    
//    U2BRG = 51;                                                                 //FOsc=32Mhz, FCY=FOSC / 2, 19200 baud (Filling point)   
}
/* End function EnableRS485()*/

/* Function DisableUART - DeInitializes the port bits and UART */
void DisableUART(void) {
    // Serial Port 1
    GSM_TX_Pin = CLEAR;
    GSM_RX_Pin = CLEAR;
    GSM_TX_Dir = OUTPUT;
    GSM_RX_Dir = OUTPUT;
    U1MODE = 0b0000000000000000;                                                // BRGH=0, 9600/4800 Baud No Parity
    U1STA = 0b0000000000000000;                                                 // Normal Receive
    U1BRG = 00;                                                                 // 32M/2/16/9600-1 = 103
    PowerOFFModem();
    GsmPowerONOFFTimer = CLEAR; 
    Nop();
}
/* End Function DisableUART(); */

/* Function PowerOnModem() - PowerOn the modem in Software*/
unsigned char PowerOnModem() 
{    
    if(++GsmPowerONOFFTimer > 6){
        GSM_PWR_KEY        = SET;
        GsmPowerONOFFTimer = CLEAR; 
        return 1;
    }
    else{
        GSM_PWR_KEY     = CLEAR;
        return 0;
    }
}
/* End Function PowerOnModem() */

/* Function PowerOFFModem() - PowerOFF the modem in software */
unsigned char PowerOFFModem() 
{
    if(++GsmPowerONOFFTimer > 2){
        GSM_PWR_KEY        = CLEAR;
        GsmPowerONOFFTimer = CLEAR; 
        return 1;
    }
    else{
        GSM_PWR_KEY     = SET;
        return 0;
    }
}
/* END Function PowerOFFModem() */

/* Function EnableInterrupt() - Enable Interrupt */
void EnableInterrupts() {
    IEC0bits.U1RXIE = SET;                                                      // UART 1 RX Interrupt Enable
    IEC1bits.U2RXIE = SET;                                                      // UART 2 RX Interrupt Enable
    IEC0bits.T1IE = SET;                                                        // Timer 1 Interrupt Enable
    INTCON1 = 0x0000;                                                           // PEIE
}
/* End Function EnableInterrupt() */

/* Function InitGPRS() -  Init the GPRS stack*/
void InitGPRS() {
    GPRS_Credentials.ModemCallTime = 500;
    //    GprsGsmCredentials.UsrConfig.bits.DomainNameServer = 1;                   //nist time testing variable
    //    GprsGsmCredentials.UsrConfig.bits.ServerTimeRequest = SET;
    //    GprsGsmCredentials.TimeUpdateData = TimeTempBuffer;
    InitGPRS_GSM_Stack((Send_GUART_Text)SendText_UART1_24Series, (Send_GUART_Data)SendData_UART1_24Series, &GPRS_Credentials);
    Load_MQTTParam();
}
/* End Function InitGPRS() */

/* Function ConfigureGlobalVariables() - Initialized the global variables for this applicarion */
void ConfigureGlobalVariables() {
    
    Screen = 0; ModeChg = 1;
    Menu = 0; SMSFlag = 0;
    MaxQueryCount = 20;
    CurStat = MQTTCurStat = 0;
    RS485QueryCount = 0xff;
    ModemStatus1 = 0;
    WaitForGsmRecTimeout = 0;
    HEADcnt = 0;
    ModemStatus1 = InitModemState;
    PrevDate     = 238;
    HealthCounter = CLEAR;
//    SendModeOfOperationFlag = SET;
    Read_SeqNo = CLEAR;
    PrevOperationalStatus = 255;
    ServerModeSeqNum = 0;
}

/* Function Handlekeypress() - Handle the key function *///1269766272
void HandleKeyPress(void) 
{
    BYTE PwdFlag;
    
    if(KeyIn) {
        KeyIn = 0;
        if (KeyPressed == DKey) {                                               // Mode change / Manual start stop
            Screen = 0; 
//            PrevAlarms[0] = 7;
//            PrevOutputs = 7;
//            SendPerRecToServerFlag = 1;
            
            //DayRecFlag = SET;
            //PerRecFlag = SET;
            //SendHealthStatusToServerFlag = 1;
        } 
        else if (KeyPressed == PKey) {
            PwdFlag = GetPassword();
            if(PwdFlag == 1){
                PgmMode();                                                      // Test
                ReadConstants();
            }
            else {
                DMsg(0,0,24);
                Delay_ms(500);
                Screen = 0;
            }
        } 
        else if (KeyPressed == UpKey) {
            //PerRecFlag = 1;
            if (++Screen > MaxScrn)Screen = 0;                                       // LCD Screens
        }
        else if (KeyPressed == DwnKey) {
//            PrevOutputs = 7;
            if (--Screen == 0xff)Screen = MaxScrn;
        }
        ModeChg = 1;
    }
    
}
/* End function HandleKeyPress() */

/*Function SetLED() - Glow the led as per the indication in the panel*/
void SetLED() {
	
	// Power On
	Bit_Clear(&LEDBuf[1], 3);
    if (Bit_test(Outputs, 0)){
        Bit_Clear(&LEDBuf[0],0);
    }
    else Bit_Set(&LEDBuf[0],0);
    if (Bit_test(Outputs, 1)){
        Bit_Clear(&LEDBuf[0],1);
    }
    else Bit_Set(&LEDBuf[0],1);
    if (Bit_test(Outputs, 2)){
        Bit_Clear(&LEDBuf[0],2);
    }
    else Bit_Set(&LEDBuf[0],2);
    if (Bit_test(Outputs, 3)){
        Bit_Clear(&LEDBuf[0],3);
    }
    else Bit_Set(&LEDBuf[0],3);
    if (Bit_test(Outputs, 4)){
        Bit_Clear(&LEDBuf[0],4);
    }
    else Bit_Set(&LEDBuf[0],4);
    if (Bit_test(Outputs, 5)){
        Bit_Clear(&LEDBuf[0],5);
    }
    else Bit_Set(&LEDBuf[0],5);
    if (Bit_test(Outputs, 6)){
        Bit_Clear(&LEDBuf[0],6);
    }
    else Bit_Set(&LEDBuf[0],6);
    if (Bit_test(Outputs, 7)){
        Bit_Clear(&LEDBuf[0],7);
    }
    else Bit_Set(&LEDBuf[0],7);

	// Alarm
	/*if(Alarms[1])LEDBuf[1] = Bit_Clear(LEDBuf[1], 2);
	else LEDBuf[1] = Bit_Set(LEDBuf[1], 2);
	// Warning
	if((Alarms[0]) || (Alarms[2]))LEDBuf[1] = Bit_Clear(LEDBuf[1], 1);
	else LEDBuf[1] = Bit_Set(LEDBuf[1], 1);
	// Timer
	if(RunSlot)LEDBuf[1] = Bit_Clear(LEDBuf[1], 0);
	else LEDBuf[1] = Bit_Set(LEDBuf[1], 0);
	// Relay 1
	if(Outputs & 0x01)LEDBuf[0] = Bit_Clear(LEDBuf[0], 7);
	else LEDBuf[0] = Bit_Set(LEDBuf[0], 7);
	// Relay 2
	if(Outputs & 0x02)LEDBuf[0] = Bit_Clear(LEDBuf[0], 6);
	else LEDBuf[0] =  Bit_Set(LEDBuf[0], 6);
	// Relay 3
	if(Outputs & 0x04)LEDBuf[0] = Bit_Clear(LEDBuf[0], 5);
	else LEDBuf[0] = Bit_Set(LEDBuf[0], 5);
	// Relay 4
	if(Outputs & 0x08)LEDBuf[0] = Bit_Clear(LEDBuf[0], 4);
	else LEDBuf[0] = Bit_Set(LEDBuf[0], 4);
	// Relay 5
	if(Outputs & 0x10)LEDBuf[0] = Bit_Clear(LEDBuf[0], 3);
	else LEDBuf[0] = Bit_Set(LEDBuf[0], 3);
	// Relay 6
	if(Outputs & 0x20)LEDBuf[0] = Bit_Clear(LEDBuf[0], 2);
	else LEDBuf[0] = Bit_Set(LEDBuf[0], 2);
	// Relay 7
	if(Outputs & 0x40)LEDBuf[0] = Bit_Clear(LEDBuf[0], 1);
	else Bit_Set(LEDBuf[0], 1);
	// Relay 8
	if(Outputs & 0x80)LEDBuf[0] = Bit_Clear(LEDBuf[0], 0);
	else LEDBuf[0] = Bit_Set(LEDBuf[0], 0);
	// Signal
	
	// Network
	if(ModemNetwork)LEDBuf[1] = Bit_Clear(LEDBuf[1], 6);
	else LEDBuf[1] = Bit_Set(LEDBuf[1], 6);
	// Modem ON
	if(!(PORTG & 0x08))LEDBuf[1] = Bit_Clear(LEDBuf[1], 5);
	else LEDBuf[1] = Bit_Set(LEDBuf[1], 5);
	
	// Modem Error
	if((ModemReturn.StatusFlags.Val > 99) && (ModemReturn.StatusFlags.Val < 112))LEDBuf[1] = Bit_Clear(LEDBuf[1], 4);
	else LEDBuf[1] = Bit_Set(LEDBuf[1], 4); */
}


/* Function _T1Interrupt() - Handles Timer Interrupt */
void _ISR _T1Interrupt(void)                                                    // 16M/2/1/8000 = 1000 Interrupts per second
{
	BYTE i, j, k, TmpPulse, IndexCount, Channel, DataIndex, Mode;
    UINT16 FlowIp, T16;
    UINT32 T32;
    float f;
    BYTE NoOfKeysPressed;
    
    IFS0bits.T1IF = CLEAR;
	// Find Flow from pulse inputs
	FlowIp = PORTD & 0xFF00;													// Pulse input channels RD15,RD14,RD13,RD12,RD8,RD9,RD10,RD11
	T16 = (~FlowIp) & PrevFlowIp;                                               // 1 to 0 transition
	PrevFlowIp = FlowIp;  
//    TmpPulse = HardwarePulseAlignment(T16);                                     // Arrange the pulse according to the hardware
//    i = 0; j = 0;
//    do{
//        if(Bit_test(ConfiguredFlowChannels, (i + 8))){                                          // Configured for Flow and active channel (LSB Pulse, MSB Analog)
//            if(Bit_test(TmpPulse,i)){
//                TFCount[i]++;
//                RFCount[i]++;
//            }
//            j++;
//        }                                                                       // Only 8 Analog and Digital Flows - Should be checked in ReadConstants()            
//    }while(++i < 8);
    
    
    
    
    
    TmpPulse = HardwarePulseAlignment(T16);                                     // Arrange the pulse according to the hardware
    // Pulse collection
    j = 0;
    while(j < DigFlowCount){
        Index         = DigFlowINDEX[j++];
        if(Bit_test(TmpPulse,Index)){
            TFCount[Index]++;
            RFCount[Index]++;
        }
    
    }
    
	// Scan Keys
	PORTD |= 0x0060;                                                             // Blank LED's 
    TRISF = 0x0FC;                                                              // Turn Them to inputs to read status
    Delay_us(1);                                                                // Need to discuss
    //Scan();
    
     
   
    NoOfKeysPressed = 0;
    ScanVal = 0xf0;
    if(Key1)Bit_Set(&ScanVal, 0);
    else ++NoOfKeysPressed;
    if(Key2)Bit_Set(&ScanVal, 1);
    else ++NoOfKeysPressed;
    if(Key3)Bit_Set(&ScanVal, 2);
    else ++NoOfKeysPressed;
    if(Key4)Bit_Set(&ScanVal, 3);
    else ++NoOfKeysPressed;
    
    TRISF = 0x000;
    
    if(ScanVal == 0xff){                                       // No Key Pressed
//       if(SingleKeyCounter == 500){
//           KeyPressed = (SingleKeyPressed << 4);                // Testing
//           KeyIn = 1;
//       }
       if(SingleKeyCounter > 40){                             // Action when released
          KeyPressed = SingleKeyPressed;
          KeyIn = 1;
       }
       else if(MultipleKeyCounter > 40){                      // Multiple key pressed and released
          KeyPressed = MultipleKeyPressed;
          KeyIn = 1;
       }
       SingleKeyCounter = MultipleKeyCounter = 0;
       MutiKeyDebouncer = 0;
    }
    else{                                                       // Some key pressed
       if(NoOfKeysPressed == 1){
          SingleKeyCounter++;
          SingleKeyPressed = ~ScanVal;
          if(MutiKeyDebouncer){
             KeyIn = 1;
             KeyPressed = MultipleKeyPressed;            
             SingleKeyCounter = MultipleKeyCounter = MutiKeyDebouncer = 0;
          }
          else if(SingleKeyCounter > 240){                       // Single Long Press
             //SingleKeyCounter = 500;
             KeyPressed = (SingleKeyPressed << 4);                // Testing
             KeyIn = 1;
             SingleKeyCounter = 0;
          }
       }
       else{
          MultipleKeyCounter++;
          MultipleKeyPressed = ~ScanVal;
          SingleKeyCounter = 0;                                     // Remove this possibility
          if(MultipleKeyCounter > 200)MutiKeyDebouncer = 1;
          else if(MultipleKeyCounter > 5000){                       // Multiple Long Key Pressed
             //MultipleKeyCounter = 5000;
             KeyPressed = (MultipleKeyPressed << 4);
             KeyIn = 1;
             MultipleKeyCounter = 0;
          }
       }
    }
    
    /*	ScanVal = PORTF & 0xFC;                                                     // Form Key Input byte
	TRISF = 0x000;                                                              // Back to output for LED/Display
	// Scan Keyboard
	if(!KState){                                                                // Key Not pressed
		if(ScanVal != 0xFC){
			KState = 1;
			KeyPressCounter = ExtendedKey = 0;
		}
	}
	else if(KState){                                                            // Some key(s) pressed
		if(++KeyPressCounter > 65000)KState = 0;
		else{
			if(KeyPressCounter == 10){
                KeyPressed = ~ScanVal & 0xFC;                                       // Key Pressed
                KeyIn = 1;  }                           // Consistently pressed for 25 Interrupts
			else if(KeyPressCounter > 1000){
                KeyPressed = ~ScanVal & 0xFC;                                       // Key Pressed
                KeyIn = 1;                                                      // Extended Press
                KeyPressed = (KeyPressed << 8);                              
            }
			if(ScanVal == 0xFC)KState = 0;
		}
	}
*/
	// Write to LCD
	if(LCDAccess){                                                              // LCD Access bit
		if(LCDCommand)PORTF &= ~0x100;                                          // RS = 1, E = 0
		else PORTF |= 0x100;
        LATF &= ~0x0FF;
		LATF |= LCDData;
		PORTA |= 0x4000;                                                        // E = 1
		PORTA &= ~0x4000;                                                       // E = 0
		LCDAccess = 0;                                                          // Finished with LCD communication
	}

    // Display LED Multiplex
	Anode = ~Anode;
	if(!Anode){
		PORTF = LEDBuf[0];
		PORTD &= ~0x40;                                                         // RE6
	}
	else{
		PORTF = LEDBuf[1];
		PORTD &= ~0x20;                                                         // RE5
	}
	if(++ADCTimer > 19){
		UpdateAnalog();                                                         // All analog parameters
		ADCTimer = 0;
	}
    if(++HalfASecondCounter > 499){
        HalfASecondCounter = 0;
        HalfASecondFlag = SET;
    }
	// Display Refresh
	if(++InterruptCounter > 999){
        InterruptCounter = 0;
        Inputs = *((BYTE *)&T16+1);                                             // For Display purpose
		Refresh_1sFlag = SET;
   
        // Flow Calculations
    
        // Analog Flow Calculations
        j = 0;
        while(j < AnFlowCount){
            Channel       = AnFlowINDEX[j];
            RF[j]         = Analog[Channel];                                        // xx/yy
            f             = Analog[Channel];// * (float)Pow10[TFDP[Channel]];
            T32           = (UINT32)f;
            TFDec[j]     += T32;
            TF[j]        += (TFDec[j] / AnalogFlowK[Channel]);                      // xx
            TFDec[j]     %= AnalogFlowK[Channel];                                   //.yy
//            f             = (float)TFDec[j] / (float) AnalogFlowK[Channel];
//            f            *= (float)1000; 
//            TFAdp[j]      = (UINT16)f;
            j++;
        }

        
        
        // Digital Flow Calculation
        DataIndex = AnFlowCount;                                                    
        j         = 0;
        while(j < DigFlowCount){
            Channel        = DigFlowINDEX[j];                                       // Hardware dependent channel number
            Mode           = PulseNature[Channel];
            
            
            // RF calculation
            FlowPulseBuff[Channel][FBufCounter[Channel]] = RFCount[Channel];
            if(++FBufCounter[Channel] >= C_FlowBufferCount)FBufCounter[Channel] = 0;     // Circular buffer
            RFCount[Channel] = 0; 
            
            
            // TF calculation
            
            T32            = TFCount[Channel];
            if(Mode == 2){
                T32              *= DigitalFlowK[Channel];
                T32              += TFDec[DataIndex];
                TF[DataIndex]    += (T32 / 1000);
                TFDec[DataIndex]  = T32 % 1000; 
//                TFAdp[DataIndex]  = TFDec[DataIndex];
            }
            else if(Mode == 3){
                T32              *= DigitalFlowK[Channel];
                TF[DataIndex]    += T32; 
//                TFAdp[DataIndex]  = 0;
            }
            else{
                TFDec[DataIndex] += T32;
                TF[DataIndex]    += (TFDec[DataIndex]/DigitalFlowK[Channel]);
                TFDec[DataIndex] %= DigitalFlowK[Channel];
//                f                 = (float)TFDec[DataIndex] / (float) DigitalFlowK[Channel];
//                f                *= (float)1000; 
//                TFAdp[DataIndex]  = (UINT16)f;
            }

            
            /*
             
             */
//            if(Bit_test(RFTFInLt,Channel)){                                       
//                T32            = TFCount[Channel];
//                T32           *= DigitalFlowK[Channel];
//                TF[DataIndex] += T32;                                        
//            }
//            else{                                                           
//                T32               = TFCount[Index];
//                TFDec[DataIndex] += T32;
//                TF[DataIndex]    += (TFDec[DataIndex]/DigitalFlowK[Channel]);
//                TFDec[DataIndex] %= DigitalFlowK[Channel];
//            }
            TFCount[Channel] = 0;
            j++;
            DataIndex++;
        }
    
    }
    
    if(++RS485RcvCounter > C_Rcv35Time) RS485RcvCounter = C_Rcv35Time+1;
    
    if(WaitForGsmRecTimeout){
        if(++GSMRecTimer >= 5){
            if((GPRS_Credentials.RcvCount == 0)&&(HEADcnt == 0)){
                WaitForGsmRecTimeout = 0;
            }
            else GSMRecTimer          = 5;
        }
    }
}
/* END Function _T1Interrupt() */

/* Function _U1RXInterrupt() - Handles UART1 Interrupt( GSM modem ) */
void _ISR _U1RXInterrupt(void)
{
    UINT16 T16;
    
    IFS0bits.U1RXIF = CLEAR;                                                    //Interrupt Cleared
    T16 = U1STA;                                                                // Read Status bits
	if(T16 & 0x0006){ T16 = U1RXREG; U1STA &= ~0x0002; }                        // If FERR bit or OERR bit is set
	else{
		T16 = U1RXREG;                                                          // Have to read to clear flags
        if(GSMEntryState != C_SendData){
            GPRS_Credentials.RcvDataBuffer[GPRS_Credentials.RcvCount++] = T16;      // Store byte in message array
            if(GPRS_Credentials.RcvCount > (C_GsmRxbuffersize - 1))GPRS_Credentials.RcvCount =(C_GsmRxbuffersize - 1);
            WaitForGsmRecTimeout = 0;
            GSMRecTimer          = 0;
        }
        else{
            if(!WaitForGsmRecTimeout){
                    if(((GPRS_Credentials.RcvCount + 2) % C_GsmRxbuffersize) != HEADcnt){																		// Message can be accomodated in buffer
                            GPRS_Credentials.RcvDataBuffer[GPRS_Credentials.RcvCount] = T16;															// Store byte in message array
                            GPRS_Credentials.RcvCount++;
                            GPRS_Credentials.RcvCount = GPRS_Credentials.RcvCount % C_GsmRxbuffersize;
                    }
                    else{
                        WaitForGsmRecTimeout = 1;
                        GSMRecTimer          = 0;
                    }
            }
            else{
                GSMRecTimer          = 0;
            }
        }
    }
}
/* END Function _U1RXInterrupt() */

/* Function _U2RXInterrupt() - Handles UART1 Interrupt( GSM modem ) */
void _ISR _U2RXInterrupt(void)
{
    UINT16 T16;    
    IFS1bits.U2RXIF = CLEAR;                                                    // Interrupt Cleared
    T16 = U2STA;                                                                // Read Status bits                                                          // Have to read to clear flags
	if(T16 & 0x0006){
        T16 = U2RXREG;
        U2STA &= ~0x0002; 
    }                         // If FERR bit or OERR bit is set
	else{
        T16 = U2RXREG;
        if(RS485RcvCounter > C_Rcv35Time){                                      // 3.5 char message space present
            R485MsgStatus = SET;                                                // Receive message
            RS485RcvCount = CLEAR;                                              // Initialize buffer pointer
        }
        if(R485MsgStatus == SET){                                               // Message receive in progress
			if(RS485RcvCount < 200){                                            // Message can be accomodated in buffer
				RS485RcvBuf[RS485RcvCount++] = T16;                             // Store byte in message array
			}
			else R485MsgStatus = CLEAR;                                         // Message overflow
		}
        RS485RcvCounter = CLEAR;
    }
}
/* END Function _U2RXInterrupt() */





/* Function Scan() - Scans the keyboard and finds the pressed key */
void Scan(void)
{   // Possible Key Press Detection
   // Individual Key Press detected when key is released
   // Individual Key Press for long time
   // 2 Key Pressed short time
   // 2 Key pressed long time
   unsigned char NoOfKeysPressed;
   
   NoOfKeysPressed = 0;
   ScanVal = 0xf0;
   if(Key1)Bit_Set(&ScanVal, 0);
   else ++NoOfKeysPressed;
   if(Key2)Bit_Set(&ScanVal, 1);
   else ++NoOfKeysPressed;
   if(Key3)Bit_Set(&ScanVal, 2);
   else ++NoOfKeysPressed;
   if(Key4)Bit_Set(&ScanVal, 3);
   else ++NoOfKeysPressed;
   if(ScanVal == 0xff){                                       // No Key Pressed
      if(SingleKeyCounter == 500){
          KeyPressed = (SingleKeyPressed << 4);                // Testing
          KeyIn = 1;
      }
      else if(SingleKeyCounter > 40){                             // Action when released
         KeyPressed = SingleKeyPressed;
         KeyIn = 1;
      }
      else if(MultipleKeyCounter > 40){                      // Multiple key pressed and released
         KeyPressed = MultipleKeyPressed;
         KeyIn = 1;
      }
      SingleKeyCounter = MultipleKeyCounter = 0;
      MutiKeyDebouncer = 0;
   }
   else{                                                       // Some key pressed
      if(NoOfKeysPressed == 1){
         SingleKeyCounter++;
         SingleKeyPressed = ~ScanVal;
         if(MutiKeyDebouncer){
            KeyIn = 1;
            KeyPressed = MultipleKeyPressed;            
            SingleKeyCounter = MultipleKeyCounter = MutiKeyDebouncer = 0;
         }
         else if(SingleKeyCounter > 500){                       // Single Long Press
            SingleKeyCounter = 500;
         }
      }
      else{
         MultipleKeyCounter++;
         MultipleKeyPressed = ~ScanVal;
         SingleKeyCounter = 0;                                     // Remove this possibility
         if(MultipleKeyCounter > 200)MutiKeyDebouncer = 1;
         else if(MultipleKeyCounter > 5000){                       // Multiple Long Key Pressed
            //MultipleKeyCounter = 5000;
            KeyPressed = (MultipleKeyPressed << 4);
            KeyIn = 1;
            MultipleKeyCounter = 0;
         }
      }
   }
}

/* End Function Scan() */

/* Function UpdateFlow() - Updates Rate/Total flow for each channel */
void UpdateFlow(void)
{	
    BYTE i, j, Index, Channel, DataIndex, Mode;
    UINT16 T16;
	float f;
	
    DataIndex = AnFlowCount;
    i = 0;
    while(i < DigFlowCount){
        Index         = DigFlowINDEX[i];
        Mode          = PulseNature[Index];
        T16 = 0;
        j   = 0;
        do{
            T16 += FlowPulseBuff[Index][j];
        }while(++j < C_FlowBufferCount);
    
        if(Mode == 2){
            f    = (float)T16;
            f   *= (float)DigitalFlowK[Index];
            f   *= (float)((float)3600.00/(float)C_FlowBufferCount);                                     // litre/hr
            f   /= (float)1000;
            RF[DataIndex] = f;
            
            // Calculating TF After DP
            TFAdp[DataIndex]  = TFDec[DataIndex];
        }
        else if(Mode == 3){
            f    = (float)T16;
            f   *= (float)DigitalFlowK[Index];
            f   *= (float)((float)3600.00/(float)C_FlowBufferCount);                                     // litre/hr
            RF[DataIndex] = f;
            
            // Calculating TF After DP
            TFAdp[DataIndex]  = 0;
        }
        else{
            // Pulses per liter
            f    = (float)T16;
            f   /= (float)DigitalFlowK[Index];
            f   *= (float)((float)3600.00/(float)C_FlowBufferCount);                                   // m3/hr
            RF[DataIndex] = f;
            
            // Calculating TF After DP
            f                 = (float)TFDec[DataIndex] / (float) DigitalFlowK[Index];
            f                *= (float)1000; 
            TFAdp[DataIndex]  = (UINT16)f;
        }
        
        DataIndex++;
        i++;
    }
    
}
/* End Function UpdateFlow() */

/* Function Init_LCD() - Initializes 2 line LCD display */
void Init_LCD(void){
    BYTE i;
    i = 4;
    while (--i)
    {
        ClrWdt();
        PrtCmd(0x38);
        Delay_ms(10);
        ClrWdt();
    }
    PrtCmd(0x06);
    Delay_ms(30);
    PrtCmd(0x0c);
    Delay_ms(30);
}

/* End Function Init_LCD() */


/* Function HandleModemCommunication() - To Handle the modem communication */
void HandleModemCommunication()
{
    BYTE GSMRes;
    UINT32 TimeTaken;
    DateTimeStruct RTCClone;
    
    GSMRes = CLEAR;
    TimeTakenForLastCom++;
    if(GSMEntryState == C_Open_Modem){                                          // Modem Init
        ModemInitialization(&ModemReturn, &ModemIntVar);
        if(ModemReturn.Response == C_ModemInitSuccess){
            if(SMSFlag){
                GSMEntryState = C_LoadSMS;
                PrevState = 1;
            }
            else{
                GSMEntryState = InitSucess; 
                PrevState = 0;
            }
            if(UpdateTimeServerParam){
                LoadNISTServerParam();
            }
        }
        else if(ModemReturn.Response == C_TimeReceived){
            if(UpdateTimefromModem){
                if(ModemIntVar.DateTime.Year > 17){
                    if(ModemIntVar.DateTime.Hours < 24){
                        ReadRTC_ISL1208(&RTCClone);
                        if(RTCClone.Year < 19)UpdateRTC(&ModemIntVar.DateTime);
                        else{
                            if(RTCClone.Hours > ModemIntVar.DateTime.Hours){
                                if((RTCClone.Hours - ModemIntVar.DateTime.Hours) < 2)UpdateRTC(&ModemIntVar.DateTime);
                                else if(RTCClone.Hours == 23){
                                    if(ModemIntVar.DateTime.Hours == 0)UpdateRTC(&ModemIntVar.DateTime);
                                }
                            }
                            else{
                                if((ModemIntVar.DateTime.Hours - RTCClone.Hours) < 2)UpdateRTC(&ModemIntVar.DateTime);
                                else if(ModemIntVar.DateTime.Hours == 23){
                                    if(RTCClone.Hours == 0)UpdateRTC(&ModemIntVar.DateTime);
                                    if(RTCClone.Hours == 23)UpdateRTC(&ModemIntVar.DateTime);
                                }
                            }
                        }
                        //UpdateRTC(&ModemIntVar.DateTime);
                    }
                }
                UpdateTimefromModem = CLEAR;      
            }
//            if(UpdateTimefromModem){
//                UpdateRTC(&ModemIntVar.DateTime);
//                UpdateTimefromModem = CLEAR;      
//            }
        }
        else if(ModemReturn.Response == C_ModemFault){ 
            GSMEntryState = RstModemState;        }
            GSMConnTime++;
    }
    else if(GSMEntryState == RstModemState){
        if(++GSMResetCounter < 3){
            DisableUART();
            EnableUART();
            GSMEntryState = C_Open_Modem;
        }
        else{
            GSMEntryState = C_Shutdownmodem;
        } 
    }
    else if(GSMEntryState == InitSucess){
        OpenGPRSConnection(GsmTxBuff, &ModemReturn, &OpenGprsCredential);       // Open TCP state
        if((ModemReturn.Response == C_TCPAlreadyOpened)||(ModemReturn.Response == C_TCPConnectionCopened)){
//            if(UpdateTimefromServer){
//                if(!GPRS_Credentials.UsrConfig.bits.ServerTimeRequest){
//                    ParseTimeFromServer(TimeTempBuffer,&DateTime);
//                    UpdateRTC(&DateTime);
//                    GSMEntryState = C_Shutdownmodem;
//                    GSMResetCounter = 0;
//                    ReadRTC_ISL1208(&DateTime); 
//                }
//                UpdateTimefromServer = CLEAR;
//                Load_GPRSParam();
//            }
            if(UpdateTimeServerParam){
                if(!GPRS_Credentials.UsrConfig.bits.ServerTimeRequest){
                    ParseTimeFromServer(TimeTempBuffer,&DateTime);
                    if(DateTime.Year > 18){
                        if(ModemIntVar.DateTime.Hours < 24){
                            ReadRTC_ISL1208(&RTCClone);
                            if(RTCClone.Year < 19)UpdateRTC(&DateTime);
                            else{
                                if(RTCClone.Hours > DateTime.Hours){
                                    if((RTCClone.Hours - DateTime.Hours) < 2)UpdateRTC(&DateTime);
                                    else if(RTCClone.Hours == 23){
                                        if(DateTime.Hours == 0)UpdateRTC(&DateTime);
                                    }
                                }
                                else{
                                    if((DateTime.Hours - RTCClone.Hours) < 2)UpdateRTC(&DateTime);
                                    else if(DateTime.Hours == 23){
                                        if(RTCClone.Hours == 0)UpdateRTC(&DateTime);
                                        if(RTCClone.Hours == 23)UpdateRTC(&DateTime);
                                    }
                                }
                            }
                        }
                    }
                    GSMEntryState = RstModemState;
                    GSMResetCounter = 0;
                    ReadRTC_ISL1208(&DateTime); 
                }
                UpdateTimeServerParam = CLEAR;
                Load_GPRSParam();
            }
            else{
                GSMRes = C_TCPConnectionCopened;
                GSMEntryState = C_SendData;
                HandlerState = LoadConnectionCredits;
                GPRS_Credentials.RcvCount = 0;
                HEADcnt                   = 0;
                GSMRecTimer               = 0;
            }
        }
        else if(ModemReturn.Response == C_TCPConnectionFail){
            GSMEntryState = C_CloseConnection;
        }
        else if (ModemReturn.Response == C_ModemFault){
            GSMEntryState = C_Shutdownmodem;
        }
        GPRSConnTime++;
    }
    else if(GSMEntryState == C_SendData){                                       
        GSMRes = HandleMQTTCommunication();                                              // Handle mqtt communication and send all the data to the server
        if(GSMRes == 100){
            GSMEntryState = C_CloseConnection;
            RstCntr      = CLEAR;
            GPRSConnTime = CLEAR;
        }
        else if(GSMRes){
            GSMEntryState = C_CloseConnection;
            GPRSConnTime = CLEAR;
        }
        else{}        
    }
    else if(GSMEntryState == C_CloseConnection){
        CloseGPRSConnection(GsmTxBuff, &ModemReturn);
        if(ModemReturn.Response == C_GPRSClosedSuccessfully) {   
            GSMRes = C_GPRSClosedSuccessfully;
            GSMEntryState = C_Shutdownmodem;
        }
        else if (ModemReturn.Response == C_ModemFault){
            GSMRes = C_ModemFault;
            GSMEntryState = C_Shutdownmodem;
        }
    }
    else if(GSMEntryState == C_Shutdownmodem){
        GSMRes = ShutDownModem(1);
        if(GSMRes == C_PowerDownSuccessfully) {                                   //Enter Sleep Mode
            if(!PrevState){
                GSMCommunicateFlag = CLEAR;
            }
            else SMSFlag = CLEAR;
            ModemStatus1 = PowerDown;
            GSMEntryState = C_Open_Modem;
        }
        else if(GSMRes == C_ImproperShutDown){
            if(!PrevState){
                GSMCommunicateFlag = CLEAR;
            }
            else SMSFlag = CLEAR;
            GSMEntryState = C_Open_Modem;
            ModemStatus1 = PowerDown;
        }
    }
    else if(GSMEntryState == C_LoadSMS){
        SMSTimeOutFlag = 0;
        PhNo = 0;
        if(PeriodicSMSFlag || SendSMSAlertsFlag){
            CreateSMSToSend(&GsmTxBuff[200]);
            GSMEntryState = C_SendSMS;
        }
        else{
            GSMEntryState = C_Shutdownmodem;
            PeriodicSMSFlag = 0;
            SendSMSAlertsFlag = 0;
        }
    }
    else if(GSMEntryState == C_SendSMS){
        GSMRes = SendSubscriberMSg(&PhoneNo[PhNo][0], &GsmTxBuff[200], &TimeTaken);
        if(GSMRes == C_MesgSentSuccessfully){
            if(++PhNo >= MaxPhNos){
                GSMEntryState = C_LoadSMS;
            }
        }
        else if(GSMRes == C_ModemFault){	
            GSMEntryState = C_Shutdownmodem;
            SMSFlag = CLEAR;
            PeriodicSMSFlag = 0;
            SendSMSAlertsFlag = 0;
        }
        else if(GSMRes == C_MgsSendingError){
            if(++SMSTimeOutFlag < 3){

            }
            else{
                GSMEntryState = C_Shutdownmodem; 
                PeriodicSMSFlag = 0;
                SendSMSAlertsFlag = 0;
//                ModemStatus1 = PowerDown;
            }
        }
    }
}
/* End Function HandleModemCommunication() */


/* Function LoadPeriodicHeader() - Creates the periodic header */
BYTE LoadDayHeader(unsigned char *BufPtr, UINT32 SeqNo)
{	BYTE *Ptr8, i, j, Limit;
	UINT32 T32;
	UINT16 T16, TotalBytes=0, CRC;
	Ptr8 = BufPtr;
	*Ptr8++ = 0x02;                                                             // Periodic Header
	Ptr8 += 2;                                                                  // Save Space for LLLL
    Serialize32BitMSB(Ptr8, SeqNo);                                             // Sequence No
    Ptr8 += 4;
    Serialize32BitMSB(Ptr8, UnitID);                                            // UnitID No
	Ptr8 += 4;
    *Ptr8++ = 0;                                                                // Data & Time Metric ID (MSB)
    *Ptr8++ = 1;                                                                // Data & Time Metric ID (LSB)
    TotalBytes += 10;
	// flow metric id
    i = 0;
    Limit = AnFlowCount + DigFlowCount;
    while(i < Limit){
        j = i * 4;
        T32 = Read_Ext_EEPDW(j + 0x4c0);									// Load Sensor ID
        Serialize32BitMSB(Ptr8, T32);
        Ptr8 += 4;
        j = i * 2;
        T16 = Read_Ext_EEPW(j + 0x680);										// Load Metric
        Serialize16BitMSB(Ptr8, T16);
        Ptr8 += 2;
        TotalBytes += 6;                                                    // MetricID (2 Bytes) + Device ID (4 Bytes)
        i++;
    }
    
//    i =0;
//    do{
//        if(Bit_test(ConfiguredFlowChannels, i+8)){
//			j = i * 4;
//			T32 = Read_Ext_EEPDW(j + 0x4c0);									// Load Sensor ID
//            Serialize32BitMSB(Ptr8, T32);
//            Ptr8 += 4;
//			j = i * 2;
//			T16 = Read_Ext_EEPW(j + 0x680);										// Load Metric
//            Serialize16BitMSB(Ptr8, T16);
//            Ptr8 += 2;
//            TotalBytes += 6;                                                    // MetricID (2 Bytes) + Device ID (4 Bytes)
//            
//        }
//    }while(++i < 8);
	
	// Load RS485 sensors and metrics
/*	i = 0;
	do{
		j = i * 2;
		T16 = Read_Ext_EEPW(j + 0x688);
		if((T16 >= 1) && (T16 < 19)){                                           // Metric ID 1 - 18 
			j = i * 4;
			T32 = Read_Ext_EEPDW(j + 0x4d8);
            Serialize32BitMSB(Ptr8, T32);
            Ptr8 += 4;
            Serialize16BitMSB(Ptr8, T16);
            Ptr8 += 2;
			// Load Metric
            TotalBytes += 6;                                                    // MetricID (2 Bytes) + Device ID (4 Bytes)            
		}
	}while(++i < 100);   */                                                       // 100 words max
    TotalBytes += 2;                                                            //Including CRC
    BufPtr++;                                                                  //To Set the Exact position to the Second Byte
	*BufPtr++ =  *((BYTE *)&TotalBytes+1);
	*BufPtr++ =  *((BYTE *)&TotalBytes);
	CRC = CalcCRC(Ptr8, (TotalBytes+1));                                        // Exclude CRC (3 bytes in top and exclude the crc in totalbytes(3-2))
    Serialize16BitMSB(Ptr8, CRC);                                               // Load CRC
    
    return (TotalBytes + 3);
}
/* End Function LoadPeriodicHeader() */


/* Function LoadPeriodicHeader() - Creates the periodic header */
BYTE LoadPeriodicHeader(unsigned char *BufPtr, UINT32 SeqNo)
{	BYTE *Ptr8, i, j, Limit;
	UINT32 T32;
	UINT16 T16, TotalBytes=0, CRC;
	Ptr8 = BufPtr;
	*Ptr8++ = 0x01;                                                             // Periodic Header
	Ptr8 += 2;                                                                  // Save Space for LLLL
    Serialize32BitMSB(Ptr8, SeqNo);                                             // Sequence No
    Ptr8 += 4;
    Serialize32BitMSB(Ptr8, UnitID);                                            // UnitID No
	Ptr8 += 4;
    *Ptr8++ = 0;                                                                // Data & Time Metric ID (MSB)
    *Ptr8++ = 1;                                                                // Data & Time Metric ID (LSB)
    TotalBytes += 10;
	i = 0;                                                                      // Analog and Flow
	do{
		if(Bit_test(ConfiguredANChannels, i)){
			j = i * 4;
			T32 = Read_Ext_EEPDW(j + 0x4a0);									// Load Sensor ID
            Serialize32BitMSB(Ptr8, T32);
            Ptr8 += 4;
			j = i * 2;
			T16 = Read_Ext_EEPW(j + 0x670);										// Load Metric
            Serialize16BitMSB(Ptr8, T16);
            Ptr8 += 2;
            TotalBytes += 6;                                                    // MetricID (2 Bytes) + Device ID (4 Bytes)
		}
	}while(++i < 8);
     
    // flow metric id
    i = 0;
    Limit = AnFlowCount + DigFlowCount;
    while(i < Limit){
        j = i * 4;
        T32 = Read_Ext_EEPDW(j + 0x4c0);									// Load Sensor ID
        Serialize32BitMSB(Ptr8, T32);
        Ptr8 += 4;
        j = i * 2;
        T16 = Read_Ext_EEPW(j + 0x680);										// Load Metric
        Serialize16BitMSB(Ptr8, T16);
        Ptr8 += 2;
        TotalBytes += 6;                                                    // MetricID (2 Bytes) + Device ID (4 Bytes)
        i++;
    }
    
//    i =0;
//    do{
//        if(Bit_test(ConfiguredFlowChannels, i+8)){
//			j = i * 4;
//			T32 = Read_Ext_EEPDW(j + 0x4c0);									// Load Sensor ID
//            Serialize32BitMSB(Ptr8, T32);
//            Ptr8 += 4;
//			j = i * 2;
//			T16 = Read_Ext_EEPW(j + 0x680);										// Load Metric
//            Serialize16BitMSB(Ptr8, T16);
//            Ptr8 += 2;
//            TotalBytes += 6;                                                    // MetricID (2 Bytes) + Device ID (4 Bytes)
//            
//        }
//    }while(++i < 8);
	
	// Load RS485 sensors and metrics
	if(MaxRS485Metrics){
        i = 0;
        do{
            j = i * 2;
            T16 = Read_Ext_EEPW(j + 0x690);
            //if((T16 >= 1) && (T16 < 19)){                                           // Metric ID 1 - 18 
            j = i * 4;
            T32 = Read_Ext_EEPDW(j + 0x4e0);
            Serialize32BitMSB(Ptr8, T32);
            Ptr8 += 4;
            Serialize16BitMSB(Ptr8, T16);
            Ptr8 += 2;
            // Load Metric
            TotalBytes += 6;                                                    // MetricID (2 Bytes) + Device ID (4 Bytes)            
            //}
        }while(++i < MaxRS485Metrics);                                                          // 100 words max
    }
    TotalBytes += 2;                                                            //Including CRC
    BufPtr++;                                                                  //To Set the Exact position to the Second Byte
	*BufPtr++ =  *((BYTE *)&TotalBytes+1);
	*BufPtr++ =  *((BYTE *)&TotalBytes);
	CRC = CalcCRC(Ptr8, (TotalBytes+1));                                        // Exclude CRC (3 bytes in top and exclude the crc in totalbytes(3-2))
    Serialize16BitMSB(Ptr8, CRC);                                               // Load CRC
    
    return (TotalBytes + 3);
}
/* End Function LoadPeriodicHeader() */

/* Function LoadPerData() - Load the Periodic */
UINT16 LoadPerData(BYTE *BuffPtr , BYTE *TempCopyBuff, BYTE NoOfRec){
    BYTE *Ptr8;
    UINT16 CRC, TotalBytes = 0, RecSize;
    UINT16_VAL T16;
    
    Ptr8 = BuffPtr;
    *Ptr8++ = 0x81;                                                             //Periodic Record
	Ptr8 += 2;                                                                  // Save Space for LLLL
    Serialize32BitMSB(Ptr8, RecordSequenceNumber);                              // Sequence No
    Ptr8 += 4;
    Serialize32BitMSB(Ptr8, UnitID);                                            // UnitID No
	Ptr8 += 4;
    TotalBytes += 8;
    RecSize = PerRecStruct.RecSize - 6;                                         // Exclude CRC
    while((NoOfRec--)){
        Ptr8[3] = *TempCopyBuff++;
        Ptr8[2] = *TempCopyBuff++;
        Ptr8[1] = *TempCopyBuff++;
        Ptr8[0] = *TempCopyBuff++;
        Ptr8   += 4;
        while(RecSize--)
        {
            *Ptr8++ = *TempCopyBuff++;
        }
        RecSize = PerRecStruct.RecSize - 6;                                         // Exclude CRC
        TotalBytes += (PerRecStruct.RecSize - 2);
        TempCopyBuff++;
        TempCopyBuff++;
    }
    TotalBytes += 2;                                                            //Including CRC
    BuffPtr++;                                                                  //To Set the Exact position to the Second Byte
	T16.Val = TotalBytes;
    *BuffPtr++ = T16.byte.HB;
	*BuffPtr++ =  T16.byte.LB;
	CRC = CalcCRC(Ptr8, (TotalBytes+1));                                        // Exclude CRC 
    Serialize16BitMSB(Ptr8, CRC);                                               // Load CRC
    
    return (TotalBytes + 3);
}
/* End Function LoadPerData()*/

/* Function LoadPerData() - Load the Periodic */
BYTE LoadDayData(BYTE *BuffPtr , BYTE *TempCopyBuff, BYTE NoOfRec){
    BYTE *Ptr8;
    UINT16 CRC, TotalBytes = 0, RecSize;
    
    Ptr8 = BuffPtr;
    *Ptr8++ = 0x82;                                                             //Periodic Record
	Ptr8 += 2;                                                                  // Save Space for LLLL
    Serialize32BitMSB(Ptr8, RecordSequenceNumber);                              // Sequence No
    Ptr8 += 4;
    Serialize32BitMSB(Ptr8, UnitID);                                            // UnitID No
	Ptr8 += 4;
    TotalBytes += 8;
    RecSize = PerRecStruct.RecSize - 6;                                         // Exclude CRC
    while((NoOfRec--)){
        Ptr8[3] = *TempCopyBuff++;
        Ptr8[2] = *TempCopyBuff++;
        Ptr8[1] = *TempCopyBuff++;
        Ptr8[0] = *TempCopyBuff++;
        Ptr8   += 4;
        while(RecSize--)
        {
            *Ptr8++ = *TempCopyBuff++;
        }
        RecSize = PerRecStruct.RecSize - 6;                                         // Exclude CRC
        TotalBytes += (PerRecStruct.RecSize - 2);
    }
    TotalBytes += 2;                                                            //Including CRC
    BuffPtr++;                                                                  //To Set the Exact position to the Second Byte
	*BuffPtr++ =  *((BYTE *)&TotalBytes+1);
	*BuffPtr++ =  *((BYTE *)&TotalBytes);
	CRC = CalcCRC(Ptr8, (TotalBytes+1));                                        // Exclude CRC 
    Serialize16BitMSB(Ptr8, CRC);                                               // Load CRC
    
    return (TotalBytes + 3);
}
/* End Function LoadPerData()*/

void Load_MQTTParam()
{
    MqttStackcredentials.RcvCount 			= &GPRS_Credentials.RcvCount;       // UART Data receive count 
	MqttStackcredentials.Rxbuf 				= GPRS_Credentials.RcvDataBuffer;	// Receive buffer
	MqttStackcredentials.TransmitTimeOut 	= 30000;                            // In Milliseconds
	MqttStackcredentials.FuncCallTim		= 500;                             // In Milliseconds	
	MqttStackcredentials.LRxbufferlen		= sizeof(GPRS_Credentials.RcvDataBuffer);		
	MqttStackcredentials.LMaxTxbuflen		= sizeof(GsmTxBuff);
    MqttStackcredentials.RxPayloadbuffer    = MqttRcvBuff;                      // Mqtt Subscribe buffer (Safe buffer) need to add
    MqttStackcredentials.HEAD               = &HEADcnt;
    MqttStackcredentials.WaitForGsmRecTimeout = &WaitForGsmRecTimeout;
    Init_MQTT_Stack((Send_UART_Text)SendText_UART1_24Series,(Send_UART_Data)SendData_UART1_24Series,&MqttStackcredentials);
}

/* Function CreateAlarmMessage() - Creates the message to send in case of an alarm ON / OFF */
BYTE CreateAlarmMessage(AlarmCredit AlmCdts)
{	
    BYTE TotalBits,NoOfBytes, *TempBuf, ReturnVal = 0, j;
    BYTE Limit, i, k, T8;
    UINT16 CRC, TMP16, T16;
    
    NoOfBytes = 0;    
    TempBuf = AlmCdts.LogBuf;
	*AlmCdts.LogBuf++ = 18;                     								// Message identifier
    Serialize32BitMSB(AlmCdts.LogBuf, UnitID);                                  // Unit ID 32 bit
	AlmCdts.LogBuf += 4;
    Serialize16BitMSB(AlmCdts.LogBuf, AlmCdts.SequenceID);
    AlmCdts.LogBuf += 2;
    Serialize32BitMSB(AlmCdts.LogBuf, AlmCdts.DateTime32);  // Date/Time 32 bit
    AlmCdts.LogBuf  += 4;
    *AlmCdts.LogBuf++   = 1;
    if(!AlmCdts.Alarms_Errors){
        *AlmCdts.LogBuf++   = 1;
        T16 = AlmCdts.ERROR + 50000;
        Serialize16BitMSB(AlmCdts.LogBuf,T16);
    }
    else{
        if(AlmCdts.Nature){
            *AlmCdts.LogBuf++   = 1;
            Serialize16BitMSB(AlmCdts.LogBuf,AlmCdts.ALARM);
                                                                                                                                                                                                                                                                    
        }
        else{
            *AlmCdts.LogBuf++   = 0;
            Serialize16BitMSB(AlmCdts.LogBuf,AlmCdts.ALARM);
        }  
    }
    AlmCdts.LogBuf += 2;
    NoOfBytes += 15;
    if(AlmCdts.PeriodicSnapSHT){
            // Snapshot of variables now
        ReturnVal = CreateCriticalParamSnap(AlmCdts.LogBuf, AlmCdts.MetricNumber);                               // Create snapshot from this point
        AlmCdts.LogBuf += ReturnVal;
        NoOfBytes += ReturnVal;
        Serialize32BitFloatMSB(AlmCdts.LogBuf,(BYTE *)&AlmCdts.Val); AlmCdts.LogBuf += 4;
        NoOfBytes += 4;
    }
    CRC = CalcCRC(TempBuf, NoOfBytes);
    Serialize16BitMSB(AlmCdts.LogBuf, CRC);                                             // Load CRC  
    
	// LogBuf has the total message to be sent - Send this to server using MQTT
    return (NoOfBytes+2);
}
/* End Function CreateAlarmMessage() */

/* Function CreateHealthReport() - Creates a health report to send to the server */
BYTE CreateHealthReport(BYTE *LogBuf)
{ 
    BYTE *TempPtr;
    UINT16 CRC;
    UINT16_VAL T16Val;
        
    TempPtr = LogBuf;
	*LogBuf++ = 0x11;                                                         	// Message identifier
    Serialize32BitMSB(LogBuf, UnitID);                                          // Unit ID 32 bit
	LogBuf += 4;
    Serialize32BitMSB(LogBuf, MakeDate32(&DateTime));                           // Date/Time 32 bit
    LogBuf += 4;     
    *LogBuf++ = 0;                                                              //Metric id for CSQ
    *LogBuf++ = 0x11;                                                           
    *LogBuf++ = 0;
    *LogBuf++ = ModemIntVar.CSQ;
    *LogBuf++ = 0;                                                              //Metric id for GSM Connect Time
    *LogBuf++ = 0x12;                                                           
    T16Val.Val = GSMConnTime / 2;
    *LogBuf++ = T16Val.byte.HB;
    *LogBuf++ = T16Val.byte.LB;
    *LogBuf++ = 0;                                                              //Metric id for GPRS Connect Time
    *LogBuf++ = 0x13;                                                           
    T16Val.Val = GPRSConnTime / 2;
    *LogBuf++ = T16Val.byte.HB;
    *LogBuf++ = T16Val.byte.LB;
    *LogBuf++ = 0;                                                              //Metric id for Data Transmit Time
    *LogBuf++ = 0x14;                                                           
    T16Val.Val = ComTime / 2;
    *LogBuf++ = T16Val.byte.HB;
    *LogBuf++ = T16Val.byte.LB;
    CRC = CalcCRC(TempPtr, 25);
    Serialize16BitMSB(LogBuf, CRC);                                             // Load CRC
    return (27);
}
/* End Function CreateHealthReport() */

/* Function CreateOutputMessage() - Creates the output message to send to the server using GSV protocol */
BYTE CreateOutputMessage(OutPutCredits OUTPutsCrdts)
{
    BYTE TotalBits,NoOfBytes, *TempBuff, i, T8, ReturnVal = 0, j;
    UINT16 CRC;
    
    TempBuff = OUTPutsCrdts.LogBuf;
    NoOfBytes = 0;
    
	*OUTPutsCrdts.LogBuf++ = 16;                                                // Message identifier
    Serialize32BitMSB(OUTPutsCrdts.LogBuf, UnitID);                             // Unit ID 32 bit
	OUTPutsCrdts.LogBuf += 4;
    Serialize16BitMSB(OUTPutsCrdts.LogBuf, OUTPutsCrdts.SequenceID);
    //*OUTPutsCrdts.LogBuf++ = 0;                                               // Seq#: 0000 - Originated from device
    //*OUTPutsCrdts.LogBuf++ = 0;
    OUTPutsCrdts.LogBuf += 2;
    Serialize32BitMSB((BYTE *)OUTPutsCrdts.LogBuf, OUTPutsCrdts.DateTime32);            // Date/Time 32 bit
    OUTPutsCrdts.LogBuf += 4;     
	if(OUTPutsCrdts.Status == 1){
		*OUTPutsCrdts.LogBuf++ = 1;                   					// Send ON Status
		*OUTPutsCrdts.LogBuf++ = 1;                                             // ON Status
	}
	else{
        *OUTPutsCrdts.LogBuf++ = 1;                   					// Send ON Status
		*OUTPutsCrdts.LogBuf++ = 0;
	}
    
    *OUTPutsCrdts.LogBuf++ = (OUTPutsCrdts.OutPutNumber + 1);
    
    NoOfBytes += 14; 
	
    if(OUTPutsCrdts.PeriodicSnapSHT){
        // Snapshot of variables now
        ReturnVal = CreateCriticalParamSnap(OUTPutsCrdts.LogBuf, OUTPutsCrdts.OutPutNumber);                   // Create snapshot from this point
        OUTPutsCrdts.LogBuf += ReturnVal;
        NoOfBytes += ReturnVal;
    //    Analog[0] = 12.3;                                                           // test
        Serialize32BitFloatMSB(OUTPutsCrdts.LogBuf,(BYTE *)&OUTPutsCrdts.Val); OUTPutsCrdts.LogBuf += 4;
        NoOfBytes += 4;
    }
    CRC = CalcCRC(TempBuff, NoOfBytes);
    Serialize16BitMSB(OUTPutsCrdts.LogBuf, CRC);                                             // Load CRC  
	// LogBuf has the total message to be sent - Send this to server using MQTT
    return(NoOfBytes+2);
}
/* End Function CreateOutputMessage() */

BYTE CreateCriticalParamSnap(BYTE *LogTempBuff, BYTE MetricNumber){
    BYTE NoofBytes = 0;
    UINT16 T16;
    UINT32 T32;
    
    T32 = Read_Ext_EEPDW(0x4a0 + (MetricNumber * 4));                                                //Load Sensor ID
    Serialize32BitMSB(LogTempBuff, T32);
    LogTempBuff += 4;
    T16 = Read_Ext_EEPW(0x670 + (MetricNumber * 2));                                                 //Load Metric ID
    Serialize16BitMSB(LogTempBuff, T16);
    LogTempBuff += 2; NoofBytes = 6;
    
    return NoofBytes;
}

/* Function UpdateAnalog() - Updates all analog values */
void UpdateAnalog(void)
{	unsigned char i;
    UINT16 T16;
    UINT32 T32;
	i    = ADCChannel[ADCCounter];
    T16  = ADC(i);                                        		// Read all channels
    T32  = PREVADCVal[ADCCounter];
	T32  = (T32 * (UINT32)7) + (UINT32)T16;
    T32 /= 8; 
    ADCVal[ADCCounter]     = (UINT16)T32;
    PREVADCVal[ADCCounter] = (UINT16)T32;
	if(++ADCCounter > 7)ADCCounter = 0;
}
/* End Function UpdateAnalog() */

void LoadParamTitle(void)
{ 
    BYTE  TitleBuf[10], *TitlePtr, i, j;
    UINT32 StartAddr, Value = 0;
    
    
    StartAddr = 0x100;
    i = 0;
    do{
        Value = (8 *i) + (StartAddr);
        TitlePtr = TitleBuf; 
        *TitlePtr++ = 'A';
        *TitlePtr++ = 'n';
        *TitlePtr++ = '#';
        *TitlePtr++ = i + 0x31;                                                 // To display the number
        *TitlePtr++ = 'b';
        *TitlePtr++ = 'a';
        *TitlePtr++ = 'r';
        *TitlePtr++ = 0;
        
        j = 0;
        do{
            Write_Ext_EEPB(Value++,TitleBuf[j]);
        }while(++j < 9);
    }while(++i < 8);
    
    StartAddr = 0x140;
    i = 0;
    do{
        Value = (8 *i) + (StartAddr);
        TitlePtr = TitleBuf; 
        *TitlePtr++ = 'R';
        *TitlePtr++ = 'F';
        *TitlePtr++ = '#';
        *TitlePtr++ = i + 0x31; 
        *TitlePtr++ = 'm';
        *TitlePtr++ = '3';
        *TitlePtr++ = 'H';
        *TitlePtr++ = 0;
        
        j = 0;
        do{
            Write_Ext_EEPB(Value++,TitleBuf[j]);
        }while(++j < 8);
    }while(++i < 8);    
    
}

/* Function DispDateTime() - Displays Time on selected line */
void DispDateTime(unsigned char Line, DateTimeStruct *Dt)
{	unsigned char *Ptr8, i;
	if(Line)i = 0xc0;
	else i = 0x80;
	PrtCmd(i);
	Ptr8 = &Dt->Hours;															// To point to Hours
	i = 2;
	do{                                                                         // Display Hours and minutes
		if(i==2){
			if(*Ptr8 > 12)Bin2BCD(*Ptr8-12);
			else Bin2BCD(*Ptr8);
		}
		else Bin2BCD(*Ptr8);
		DspVal(16,1);
		if(i != 1)PrtChr(':');
		Ptr8--;
	}while(--i);
	if(Dt->Hours > 11)PrtChr('P');
	else PrtChr('A');
	PrtChr('M');
	PrtChr(' ');
	Ptr8 = &Dt->Date;                                                            // To Point to Date
	i = 3;
	do{                                                                         // Display Date/Month/Year
		Bin2BCD(*Ptr8);
		DspVal(16,1);
		if(i != 1) PrtChr('/');
		Ptr8++;
	}while(--i);
	PrtChr(' ');
}
/* End Function DispDateTime() */

/* Function ReplyToWrite() - Writes the device parameters sent from server to Flash/EEPROM */
UINT16 ReplyToWrite(BYTE *RawPtrBuf, BYTE *PayloadPtr, UINT16 TotalPayLen)
{
	BYTE T8, *StartBufPtr;
    UINT16 ParamID, i, y, NoofBytes = 0;
    UINT16_VAL ST16;
    UINT32_VAL ST32;
    AppDataStruct DataAddrStruct;
	
    StartBufPtr = PayloadPtr;
    *PayloadPtr++ = 0xa0;                                                       // read reply header
    *PayloadPtr++ = *((BYTE *)&UnitID+3);                                       // unit id
    *PayloadPtr++ = *((BYTE *)&UnitID+2);
    *PayloadPtr++ = *((BYTE *)&UnitID+1);
    *PayloadPtr++ = *((BYTE *)&UnitID);
    *PayloadPtr++ = *((BYTE *)&Read_SeqNo+1);                                   // Seq.no
    *PayloadPtr++ = *((BYTE *)&Read_SeqNo);
    
//    TotalPayLen -= 9;                                                           // Exclude the upper 7 bytes and 2 CRC    
    NoofBytes = 7;
	i = 0;
    y = 7;
	do{
        // Parameter Start ID
        ST16.byte.HB =  RawPtrBuf[y++];                                         // Retrieve the Param to Write
        ST16.byte.LB =  RawPtrBuf[y++];
        ParamID = ST16.Val;
		DataAddrStruct = GetAddressDataType(ParamID - 1);                           // Returns data type and Address of selected param ID
        y++;                                                                 // DataType (2 BYTES)
		if((DataAddrStruct.DataType == C_UINT16) || (DataAddrStruct.DataType == C_SINT16)){                                // Write and Read 16 bit
            ST16.byte.HB = RawPtrBuf[y++];                                      // write value
            ST16.byte.LB = RawPtrBuf[y++];
            ST16.byte.HB = RawPtrBuf[y++];                                      // write value
            ST16.byte.LB = RawPtrBuf[y++];
            Write_Ext_EEPW(DataAddrStruct.Address,ST16.Val);
            *PayloadPtr++ = *((BYTE *)&ParamID+1);
            *PayloadPtr++ = *((BYTE *)&ParamID);
			*PayloadPtr++ = 2;//DataAddrStruct.DataType;
            *PayloadPtr++ = 0;
            *PayloadPtr++ = 0;
            *PayloadPtr++ = ST16.byte.HB;
            *PayloadPtr++ = ST16.byte.LB;
            NoofBytes += 7;            
		}
		else if((DataAddrStruct.DataType == C_UINT32) || (DataAddrStruct.DataType == C_SINT32)){                           // Write and Read 32 bit
            ST32.byte.MB = RawPtrBuf[y++];                                      // write value
            ST32.byte.UB = RawPtrBuf[y++];
            ST32.byte.HB = RawPtrBuf[y++];
            ST32.byte.LB = RawPtrBuf[y++];
            Write_Ext_EEPDW(DataAddrStruct.Address,ST32.Val);
            *PayloadPtr++ = *((BYTE *)&ParamID+1);
            *PayloadPtr++ = *((BYTE *)&ParamID);
			*PayloadPtr++ = DataAddrStruct.DataType;
            *PayloadPtr++ = ST32.byte.MB;
            *PayloadPtr++ = ST32.byte.UB;
            *PayloadPtr++ = ST32.byte.HB;
            *PayloadPtr++ = ST32.byte.LB;
            NoofBytes += 7;
		}        
		else if(DataAddrStruct.DataType == C_String){                           // Read String variable
            *PayloadPtr++ = *((BYTE *)&ParamID+1);
            *PayloadPtr++ = *((BYTE *)&ParamID);
			*PayloadPtr++ = DataAddrStruct.DataType;
            NoofBytes += 3;
            do{
                T8 = RawPtrBuf[y++];
                Write_Ext_EEPB(DataAddrStruct.Address++,T8);
                *PayloadPtr++ = T8;
                NoofBytes++;
            }while(T8);
		}  
	}while(NoofBytes < (TotalPayLen - 2));
    ReadConstants();
	ST16.Val = CalcCRC(StartBufPtr, NoofBytes);
	*PayloadPtr++ = ST16.byte.HB;
	*PayloadPtr++ = ST16.byte.LB;
    
    return (NoofBytes+2);
	
}
/* End Function ReplyToWrite() */

/* Function ReplyToRead() - Forms a reply to read function in GSV protocol */ 
UINT16 ReplyToRead(BYTE *RawPtrBuf, BYTE *PayloadPtr)
{	
	BYTE T8 = 0, *StartBufPtr;
    UINT16 ParamID, NoOfParams, i, j, T16 = 0, NoofBytes = 0;
    UINT16_VAL ST16;
    UINT32 T32 = 0;
    AppDataStruct DataAddrStruct;
    
    StartBufPtr = PayloadPtr;
    *PayloadPtr++ = 0xa0;                                                       // read reply header
    *PayloadPtr++ = *((BYTE *)&UnitID+3);                                       // unit id
    *PayloadPtr++ = *((BYTE *)&UnitID+2);
    *PayloadPtr++ = *((BYTE *)&UnitID+1);
    *PayloadPtr++ = *((BYTE *)&UnitID);
    *PayloadPtr++ = *((BYTE *)&Read_SeqNo+1);                                   // Seq.no
    *PayloadPtr++ = *((BYTE *)&Read_SeqNo);
	// Parameter Start ID
    ST16.byte.HB =  RawPtrBuf[7];                                               // Retrieve the StartParam to read
    ST16.byte.LB =  RawPtrBuf[8];
    ParamID = ST16.Val;
    
    ST16.byte.HB =  RawPtrBuf[9];                                               // total number of param to read
    ST16.byte.LB =  RawPtrBuf[10];
    NoOfParams = ST16.Val;                                                      
    
    NoofBytes = 7;
	i = 0;
	do{
		DataAddrStruct = GetAddressDataType(ParamID);                           // Returns data type and Address of selected param ID
		if((DataAddrStruct.DataType == C_UINT16) || (DataAddrStruct.DataType == C_SINT16)){                                // Read 16 bit
			T16 = Read_Ext_EEPW(DataAddrStruct.Address);
            *PayloadPtr++ = *((BYTE *)&ParamID+1);
            *PayloadPtr++ = *((BYTE *)&ParamID);
            *PayloadPtr++ = DataAddrStruct.DataType;
            *PayloadPtr++ = *((BYTE *)&T16+1);
            *PayloadPtr++ = *((BYTE *)&T16);
            NoofBytes += 5;
		}
		else if((DataAddrStruct.DataType == C_UINT32)||(DataAddrStruct.DataType == C_SINT32)){                           // Read 32 bit
			T32 = Read_Ext_EEPDW(DataAddrStruct.Address);
            *PayloadPtr++ = *((BYTE *)&ParamID+1);
            *PayloadPtr++ = *((BYTE *)&ParamID);
			*PayloadPtr++ = DataAddrStruct.DataType;
            *PayloadPtr++ = *((BYTE *)&T32+3);
            *PayloadPtr++ = *((BYTE *)&T32+2);
            *PayloadPtr++ = *((BYTE *)&T32+1);
            *PayloadPtr++ = *((BYTE *)&T32);
            NoofBytes += 7;
		}        
		else if(DataAddrStruct.DataType == C_String){                           // Read String variable
            *PayloadPtr++ = *((BYTE *)&ParamID+1);
            *PayloadPtr++ = *((BYTE *)&ParamID);
			*PayloadPtr++ = DataAddrStruct.DataType;
            NoofBytes += 3;
            j = 0;
            do{
                T8 = Read_Ext_EEPB(DataAddrStruct.Address++);
                if(((T8 != 0)&&(T8 > 0x20)&&(T8 < 0x7f))){                    // next value should not be a space(0x20) or null
                    *PayloadPtr++ = *((BYTE *)&T8);
                    NoofBytes++;
                }
                else { break;}
            }while(++j < DataAddrStruct.StringLen);  
			*PayloadPtr++ = 0;                                                  // String end with '0' 
            NoofBytes++;
		}        
		ParamID++;
	}while(++i < NoOfParams);
	ST16.Val = CalcCRC(StartBufPtr, NoofBytes);
	*PayloadPtr++ = ST16.byte.HB;
	*PayloadPtr++ = ST16.byte.LB;
    
    return (NoofBytes+2);
}
/* End Function ReplyToRead() */

/* Function AnalyseTheData() - Analyse the data From the server */
UINT16 AnalyseTheData(MQTT_RETURNABLES *Returnables)
{
    BYTE *RawPayloadBuffer;
    UINT16 T16, PayloadLen;
    UINT16_VAL ST16;
    UINT32_VAL ST32;
    float F32;
    
    PayloadLen = 0;
	
    RawPayloadBuffer = Returnables->RxPayloadbuffer;
    ST32.byte.MB     = RawPayloadBuffer[1];                                     // Check UnitID
    ST32.byte.UB     = RawPayloadBuffer[2];
    ST32.byte.HB     = RawPayloadBuffer[3];
    ST32.byte.LB     = RawPayloadBuffer[4];
    if(ST32.Val == UnitID){
        ST16.byte.HB     = RawPayloadBuffer[Returnables->PayloadLen - 2];       // Check CRC
        ST16.byte.LB     = RawPayloadBuffer[Returnables->PayloadLen - 1];
        T16              = CalcCRC(RawPayloadBuffer,(Returnables->PayloadLen - 2));
        if(T16 == ST16.Val){ 
            ST16.byte.HB                  = RawPayloadBuffer[5];
            ST16.byte.LB                  = RawPayloadBuffer[6];
            Read_SeqNo                    = ST16.Val;
            if(RawPayloadBuffer[0] == 0x20){                                    // Read Function
	            PayloadLen = ReplyToRead(RawPayloadBuffer, &GsmTxBuff[100]);
            }
            else if(RawPayloadBuffer[0] == 0x21){                               // Write Function
	            PayloadLen = ReplyToWrite(RawPayloadBuffer, &GsmTxBuff[100], Returnables->PayloadLen);
            }
            else if(RawPayloadBuffer[0] == 0x30){                               // Command Function
               PayloadLen = PrepareResponseForCommand(RawPayloadBuffer);
            }
        } 
		else{                                                                   // CRC Fail
            LogAsyncData(ServerAlarmSet,50021);                                // CRC Error
		}
        return PayloadLen;
    }
    else return 0;
}
/* End of the function AnalyseData() */

/* Function HardwarePulseAlignment() -  Align the Pulse according to the hardware */
BYTE HardwarePulseAlignment(UINT16 Val)
{
    if(Bit_test(Val, 15))Bit_Set(&Val,0);                                       // align the bit according to the bit position
    else if(Bit_test(Val, 14))Bit_Set(&Val,1);
    else if(Bit_test(Val, 13))Bit_Set(&Val,2);
    else if(Bit_test(Val, 12))Bit_Set(&Val,3);
    else if(Bit_test(Val, 8))Bit_Set(&Val,4);
    else if(Bit_test(Val, 9))Bit_Set(&Val,5);
    else if(Bit_test(Val, 10))Bit_Set(&Val,6);
    else if(Bit_test(Val, 11))Bit_Set(&Val,7);
    
    return Val;
}
/* End of the Function HardwarePulseAlignment() */

/* Function GetAddress() -  Return the address and DataType of the Param Id*/
AppDataStruct GetAddressDataType(UINT16 ParamNo)
{
    AppDataStruct DataAddrStruct;
    
    if(ParamNo < 32){
        DataAddrStruct.Address = ParamNo * 2;
        DataAddrStruct.DataType = C_SINT16;
        DataAddrStruct.StringLen = 2;
    }
    else if(ParamNo < 128){
        ParamNo -= 32;
        DataAddrStruct.Address = 0x40 + (ParamNo * 2);
        DataAddrStruct.DataType = C_UINT16;
        DataAddrStruct.StringLen = 2;
    }
    else if (ParamNo < 360){
        ParamNo -= 128;
        DataAddrStruct.Address = 0x0100 +(ParamNo * 4);                           // unit and title
        DataAddrStruct.DataType = C_String;    
        DataAddrStruct.StringLen = 4;
    }
    else if(ParamNo < 476){
        ParamNo -= 360;
        DataAddrStruct.Address = 0x4a0 +(ParamNo *4);                           // Sensor ID
        DataAddrStruct.DataType = C_UINT32;        
        DataAddrStruct.StringLen = 4;
    }   
    else if(ParamNo < 592){
        ParamNo -= 476;
        DataAddrStruct.Address = 0x670 +(ParamNo *2);                           // Sensor ID
        DataAddrStruct.DataType = C_UINT16;
        DataAddrStruct.StringLen = 2;
    }
    else if(ParamNo < 612){
        ParamNo -= 592;
        DataAddrStruct.Address =  0x758 +(ParamNo *4);                           // Sensor ID
        DataAddrStruct.DataType = C_UINT32;
        DataAddrStruct.StringLen = 4;
    }
    else if(ParamNo < 712){
        ParamNo -= 612;
        DataAddrStruct.Address = 0x7a8 +(ParamNo *2);                           // Sensor ID
        DataAddrStruct.DataType = C_UINT16;
        DataAddrStruct.StringLen = 2;
    }
    else if(ParamNo < 720){
        ParamNo -= 712;
        DataAddrStruct.Address = 0x870 +(ParamNo *4);                           // Sensor ID
        DataAddrStruct.DataType = C_UINT32;
        DataAddrStruct.StringLen = 4;
    }
    else if(ParamNo < 742){
        ParamNo -= 720;
        DataAddrStruct.Address = 0x890 +(ParamNo * 16);                           // unit and title
        DataAddrStruct.DataType = C_String;    
        DataAddrStruct.StringLen = 16;
    }
    else if(ParamNo < 746){
        ParamNo -= 742;
        DataAddrStruct.Address = 0x9f0 +(ParamNo *4);                           // Sensor ID
        DataAddrStruct.DataType = C_UINT32;
        DataAddrStruct.StringLen = 4;
    }
    else if(ParamNo < 810){
        ParamNo -= 746;
        DataAddrStruct.Address = 0x9a0 +(ParamNo * 16);                           // unit and title
        DataAddrStruct.DataType = C_String;    
        DataAddrStruct.StringLen = 16;
    }
    else if((ParamNo == 810)||(ParamNo == 811)){
        ParamNo -= 810;
        DataAddrStruct.Address = 0xDa0 +(ParamNo *4);                           // Sensor ID
        DataAddrStruct.DataType = C_UINT32;
        DataAddrStruct.StringLen = 4;
    }
    //else{
     //   ParamNo = 0;
    //    DataAddrStruct.Address = 0x0Da4;                           // Sensor ID
    //    DataAddrStruct.DataType = C_UINT32;
    //}
//    else if((ParamNo > 471)&&(ParamNo < 588)){
//        ParamNo -= 476;
//        DataAddrStruct.Address = 0x668 +(ParamNo *2);                           // Metric ID
//        DataAddrStruct.DataType = C_UINT16;        
//    }
//    else if((ParamNo > 587) && (ParamNo < 609)){
//        ParamNo -= 588;
//        DataAddrStruct.Address = 0x750 +(ParamNo *4);                           // queries ID
//        DataAddrStruct.DataType = C_UINT32;        
//    }
//    else if(){
//        
//    }
//    else if((ParamNo > 608) && (ParamNo < 710)){
//        ParamNo -= 609;
//        DataAddrStruct.Address = 0x7a0 +(ParamNo * 2);
//        DataAddrStruct.DataType = C_UINT16;           
//    }
//    else if(ParamNo == 710){                                                    // UNIT ID
//        DataAddrStruct.Address = 0x800;                           
//        DataAddrStruct.DataType = C_UINT32;        
//    }
//    else if((ParamNo == 711) || (ParamNo == 712)){
//        ParamNo -= 711;
//        DataAddrStruct.Address = 0x804 +(ParamNo * 4);
//        DataAddrStruct.DataType = C_UINT32;
////        DataAddrStruct.StringLen = 12;
//    }
//    else if((ParamNo > 712)&&(ParamNo < 718)){
//        ParamNo -= 713;
//        DataAddrStruct.Address = 0x80c +(ParamNo * 2);
//        DataAddrStruct.DataType = C_UINT16;        
//    }
//    else if(((ParamNo > 717)&&(ParamNo < 740))||((ParamNo > 741)&&(ParamNo < 806))){
//        if(ParamNo < 740){
//            ParamNo -= 718;
//            DataAddrStruct.Address = 0x820 +(ParamNo * 16);
//        }
//        else {
//            ParamNo -= 742;
//            DataAddrStruct.Address = 0x9B0 + (ParamNo * 16);
//        }
//        DataAddrStruct.DataType = C_String;
//        DataAddrStruct.StringLen = 16;        
//    }
//    else if ((ParamNo == 740)||(ParamNo == 741)||(ParamNo == 806)){
//        if(ParamNo == 806){
//            DataAddrStruct.Address = 0xD00;
//        }
//        else{
//            ParamNo -= 740;
//            DataAddrStruct.Address = 0x990 +(ParamNo * 4);                           
//        }
//        DataAddrStruct.DataType = C_UINT32;        
//    }
//    else if((ParamNo > 808)&&(ParamNo < 817)){
//        DataAddrStruct.DataType = C_UINT32;                
//    }
    else{
        DataAddrStruct.DataType = C_UINT32;                                            //  for not asign value
    }
    return DataAddrStruct;  
}
/* End of the Function GetAddress()*/

/* Function DispAlarms() - Displays Alarms and messages in a scrolling fashion */
void DispAlarms(BYTE LineNo)
{	BYTE i, ErrCount, T8;
    UINT16 MsgAddr;
    
	ErrCount = CheckMessageCount();                                             // Get total # of messages to display
	if(!ErrCount)DMsg(LineNo, 0, 6);											// All Systems Normal
	else{                                                                       // Display One Alarm after the other
		FindNextAlarm();														// Start from the next alarm
        MsgAddr = 0x9A0 +(CurAlarm * 16);                                       // 2 Byte unique alarm msg 
        i = 0;
        PrtCmd(LineAddr[LineNo]);
        do{
            T8 = Read_Ext_EEPB(MsgAddr++);
            PrtChr(T8);
        }while(++i < 16);	
	}
}
/* End Function DispAlarms() */

/* Function FindNextAlarm() - Finds the next Alarm from current Alarm */
void FindNextAlarm(void)
{	BYTE i, ByteID, BitID, ErrByte;
	i = CurAlarm;
	do{
		if(++i > 35)i = 0;														// 35 Bytes of alarms
		ByteID = i/8;															// Byte corresponding to alarm
		BitID = i%8;															// Bit Position in selected byte
		ErrByte = Alarms[ByteID] & 0xff;
		if(Bit_test(ErrByte, BitID))CurAlarm = i;
	}while(i != CurAlarm);
}
/* End Function FindNextAlarm */

/* Function CheckMessageCount() - Checks and displays messages count to be displayed */
BYTE CheckMessageCount(void)
{	BYTE ErrCount, i, j, ErrByte;
    ErrCount = 0;
	i = 0;																		// 5 Bytes to check
	do{
		ErrByte = Alarms[i] & 0xff;
    	j = 0;
	    do{
			if(Bit_test(ErrByte, j))ErrCount++;
	    }while(++j < 8);
	}while(++i < 6);
	return ErrCount;
}
/* End Function CheckMessageCount */

/* Function ShowIO() - shows Inputs and outputs */
void ShowIO(void)
{	BYTE i, cflag;

    PrtCmd(LineAddr[0] + 5);
    i = 0;
    do{
        cflag = 0;
        if(Bit_test(Inputs, (7-i)))cflag = 1;
        if(cflag)PrtChr('1');													// ON
		else PrtChr('O');														// OFF
    }while(++i < 8);
    PrtCmd(LineAddr[1] + 5);
    i = 0;
    do{
        cflag = 0;
        if(Bit_test(Outputs, (7-i)))cflag = 1;
        if(cflag)PrtChr('1');													// ON
		else PrtChr('O');														// OFF
    }while(++i < 8);
}
/* End Function ShowIO() */

///* Function PgmMode() - Programming Mode Functions */
//void PgmMode(void)
//{
//    BYTE i, MenuMin, T8[16], MaxVal, MinVal, BrightnessFlag,ClearPrevDisplay, ExitCounter,ExitFlag,Value, UpdateDisplay, Flag; 
//    UINT16  MenuMax, T16;
//    UINT32 T32;
//    AppDataStruct DataAddrStruct;
//    
//    DMsg(0,1,10);                                                               // Enter the Param Number (Dsp)
//    ClearLine(1);
//    PrtCmd(LineAddr[0]+10);
//    UpdateDisplay = 1;
//    MenuMax = 817;                                                             
//    ExitFlag = ExitCounter = ClearPrevDisplay = BrightnessFlag = Value = Flag = T16 = MenuMin = 0;
//    while(!ExitFlag){
//        if(KeyIn){
//            KeyIn = ExitCounter = 0;
//            if(KeyPressed == DKey){
//                ExitFlag = 1;
//            }
//            else if(KeyPressed == UpKey){
//                if(++Menu > MenuMax) Menu = MenuMin;
//                UpdateDisplay = 1;
//            }
//            else if(KeyPressed == DwnKey){
//                if(--Menu == 0xffff) Menu = MenuMax;
//                UpdateDisplay = 1;
//            }
//            else if(KeyPressed == ExtUpKey){
//                Menu += 5;
//                if(++Menu > MenuMax) Menu = MenuMin; 
//                UpdateDisplay = 1;
//            }
//            else if(KeyPressed == ExtDwnKey){
//                Menu -= 5;
//                if(--Menu == 0xffff) Menu = MenuMax;
//                UpdateDisplay = 1;
//            }
//            else if(KeyPressed == PKey){
//                DataAddrStruct = GetAddressDataType(Menu);
//                if(DataAddrStruct.DataType == C_String){
//                    MinVal = 0x20; MaxVal = 0x7E;
//                }
//                else{
//                    MinVal = 0x30; MaxVal = 0x39; 
//                }
//                if((Menu > 107)&&(Menu < 124)){
//                    CalibrateMenu(Menu);
//                    ClearPrevDisplay = 1;
//                }
//               else if((Menu == 711)||(Menu == 712)){
//                    ProgramIP(Menu);
//                    ClearPrevDisplay = 1;                                       // To clear and display the prev menu
//                }
//                else if(Menu == 807) {
//                    SetRTC();
//                    ClearPrevDisplay = 1;                                       // To clear and display the prev menu
//                }
//                else if(Menu == 809){ EraseRecord(); ClearPrevDisplay = 1; }
//                else {
//                    PgmCx(DataAddrStruct.DataType,Menu,MinVal,MaxVal);
//                }
//                ClearLine(1);
//                if(++Menu > MenuMax)Menu = MenuMax;
//                UpdateDisplay = 1;
//            }
//        }
//        if(UpdateDisplay){
//            UpdateDisplay = 0;
//            if(ClearPrevDisplay){
//                ClearPrevDisplay = 0;
//                DMsg(0,1,10);                                                   // Param Number (Dsp)
//                PrtCmd(LineAddr[0]+10);
//            }
//            ClearLine(1);
//            PrtCmd(LineAddr[0]+0x0f);
//            PrtChr(' ');
//            PrtCmd(LineAddr[0]+10);
//            Bin2BCD(Menu+1);
//            DspVal(0,3);
//            DataAddrStruct = GetAddressDataType(Menu);
//            T32 = 0;
//            if(DataAddrStruct.DataType == C_UINT16){
//                T32 = Read_Ext_EEPW(DataAddrStruct.Address);
//                Flag = 1;
//            }
//            else if(DataAddrStruct.DataType == C_UINT32){
//                T32 = Read_Ext_EEPDW(DataAddrStruct.Address);   
//                Flag = 1;
//            }
//            else if(DataAddrStruct.DataType == C_String){
//                if((Menu == 711) || (Menu == 712)){
//                    i = 0; Flag = 0; T16 = DataAddrStruct.Address; ClearLine(1);
//                    PrtCmd(LineAddr[1]);
//                    do{
//                        T8[i] = Read_Ext_EEPB(T16++);
//                        Bin2BCD(T8[i]);
//                        DspVal(0,2);
//                        PrtChr('.');                        
//                    }while(++i < 4);
//                }
//                else{
//                    i = 0; Flag = 0; T16 = DataAddrStruct.Address; ClearLine(1);
//                    do{
//                        T8[i] = Read_Ext_EEPB(T16++);
//                        PrtCmd(0xc0 + i);
//                        PrtChr(T8[i]); 
//                    }while(++i < DataAddrStruct.StringLen);
//                }
//            }
//            if(Flag == 1){                                                      // Only for the unsigned value 
//                Flag = 0;
//                Bin2BCD(T32);
//                i = 0;
//                do{
//                    T8[i] = BCDValue[i] ;
//                    PrtCmd(0xcf - i);
//                    PrtChr(T8[i]);                                              // to display the digit 
//                }while(++i < 10);
//            }
//        }
//      if(Refresh_1sFlag){
//         Refresh_1sFlag = 0;
//         if(++ExitCounter > 30)ExitFlag = 1;
//      } 
//    }
//}   
///* End of the function PgmMode() */     

/* Function PgmMode() - Programming Mode Functions */
void PgmMode(void)
{
    BYTE i, MenuMin, T8[16], ClearPrevDisplay, ExitCounter, ExitFlag, Value, Flag, UpdateDisplay, dp = 0; 
    UINT16  MenuMax, T16;
    INT16 ST16;
    UINT32 T32;
    AppDataStruct DataAddrStruct;
    
    DMsg(0,1,10);                                                               // Enter the Param Number (Dsp)
    ClearLine(1);
    PrtCmd(LineAddr[0]+10);
    UpdateDisplay = 1;
    MenuMax = 822;                                                             
    ExitFlag = ExitCounter = ClearPrevDisplay = Value = T16 = Flag = MenuMin = 0;
    while(!ExitFlag){
        if(KeyIn){
            KeyIn = 0; ExitCounter = 0;
            if(KeyPressed == DKey){
                ExitFlag = 1;
            }
            else if(KeyPressed == UpKey){
                if(++Menu > MenuMax) Menu = MenuMin;
                UpdateDisplay = 1;
            }
            else if(KeyPressed == DwnKey){
                if(--Menu == 0xffff) Menu = MenuMax;
                UpdateDisplay = 1;
            }
            else if(KeyPressed == ExtUpKey){
                Menu += 10;
                if(++Menu > MenuMax) Menu = MenuMin; 
                UpdateDisplay = 1;
            }
            else if(KeyPressed == ExtDwnKey){
                Menu -= 10;
                if(--Menu > MenuMax) Menu = MenuMax;
                UpdateDisplay = 1;
            }
            else if(KeyPressed == PKey){
                if((Menu > 111)&&(Menu < 128)){
                    CalibrateMenu(Menu);
                    ClearPrevDisplay = 1;
                }
               else if((Menu == 713)||(Menu == 714)){
                    GetIPAddress(Menu);
                    ClearPrevDisplay = 1;                                       // To clear and display the prev menu
                }
                else if(Menu == 812) {
                    SetRTC();
                    ClearPrevDisplay = 1;                                       // To clear and display the prev menu
                }
                else if(Menu == 813){ EraseRecord(); ClearPrevDisplay = 1; }
                else if(Menu == 822){  ModemDiag(); ClearPrevDisplay = SET; }
                else {
                    DataAddrStruct = GetAddressDataType(Menu);
                    if(DataAddrStruct.DataType < 2){
                        GetUserNum16(Menu , dp);
                        ClearPrevDisplay = 1;
                    }
                    else if(DataAddrStruct.DataType < 4){
                        GetUserNum32(Menu , dp);
                        ClearPrevDisplay = 1;
                    }
                    else if(DataAddrStruct.DataType == C_String){
                        GetText(Menu);
                    }
                }                
                ClearLine(1);
                if(++Menu > MenuMax)Menu = MenuMax;
                UpdateDisplay = 1;
            }
        }
        if(UpdateDisplay){
            UpdateDisplay = 0;
            if(ClearPrevDisplay){
                ClearPrevDisplay = 0;
                DMsg(0,1,10);                                                   // Param Number (Dsp)
                PrtCmd(LineAddr[0]+10);
            }
            ClearLine(1);
            PrtCmd(LineAddr[0]+0x0E);
            PrtChr(' ');
            PrtCmd(LineAddr[0]+9);
            Sign = 0;
            Bin2BCD(Menu);
            DspVal(0,2);
            DataAddrStruct = GetAddressDataType(Menu);
            T32 = 0;
            if(DataAddrStruct.DataType == C_UINT16){
                T16 = Read_Ext_EEPW(DataAddrStruct.Address);
                Flag = 1;
                Sign = 0;
            }
            else if(DataAddrStruct.DataType == C_UINT32){
                T32 = Read_Ext_EEPDW(DataAddrStruct.Address);   
                Flag = 1;
                Sign = 0;
                if((Menu == 713) || (Menu == 714)){
                    i = 0; Flag = 0; 
                    T16 = DataAddrStruct.Address; 
                    ClearLine(1);
                    PrtCmd(LineAddr[1]);
                    do{
                        T8[i] = Read_Ext_EEPB(T16++);
                        Bin2BCD(T8[i]);
                        DspVal(0,2);
                        PrtChr('.');                       
                    }while(++i < 4);
                }                
            }
            else if(DataAddrStruct.DataType == C_SINT16){                                               // 0-unsigned, 1-signed
                ST16 = (INT16)Read_Ext_EEPW(DataAddrStruct.Address);
                if(ST16 < 0){
                    T16 = (UINT16)(0 - ST16);
                    Sign = 1;
                }
                else T16 = ST16;
                Flag = 1;
            }
            
            else if(DataAddrStruct.DataType == C_String){
                Sign = 0;
//                if((Menu == 713) || (Menu == 714)){
//                    i = 0; Flag = 0; 
//                    T16 = DataAddrStruct.Address; 
//                    ClearLine(1);
//                    PrtCmd(LineAddr[1]+0x0c);
//                    do{
//                        T8[i] = Read_Ext_EEPB(T16++);
//                        Bin2BCD(T8[i]);
//                        DspVal(0,2);
//                        PrtChr('.');
//                        PrtCmd(0xcc-((i+1)*4));                        
//                    }while(++i < 4);
//                }
//                else{
                    i = 0; Flag = 0; T16 = DataAddrStruct.Address; ClearLine(1);
                    do{
                        T8[i] = Read_Ext_EEPB(T16++);
                        PrtCmd(0xc0 + i);
                        if(T8[i] == 0)PrtChr(' ');
                        else PrtChr(T8[i]); 
                    }while(++i < DataAddrStruct.StringLen);
//                }
            }
            if(Flag == 1){                                                      // Only for the unsigned value 
                Flag = 0;
                dp = GetDPFrmParamID(Menu);
                if(DataAddrStruct.DataType < 2){
                    PrtCmd(LineAddr[1]+5);
                    if(DataAddrStruct.DataType == C_SINT16)SBin2BCD(ST16);
                    else Bin2BCD(T16);
                    DspVal(dp, 4);
                }
                else {
                    PrtCmd(LineAddr[1]+3);
                    Bin2BCD(T32);
                    DspVal(dp,9);
                }
            }
        }
      if(Refresh_1sFlag){
         Refresh_1sFlag = 0;
         if(++ExitCounter > 30)ExitFlag = 1;
      } 
    }
}   
/* End of the function PgmMode() */ 


BYTE GetDPFrmParamID(UINT16 Menu){
    BYTE dp;
    
//    if((Menu < 4)||(Menu == 80)||(Menu == 81)){
//        dp = DP[0];
//    }
//    else if(((Menu > 3)&&(Menu < 8))||(Menu == 82)||(Menu == 83)){
//        dp = DP[1];
//    }
//    else if(((Menu > 7)&&(Menu < 12))||(Menu == 84)||(Menu == 85)){
//        dp = DP[2];
//    }
//    else if(((Menu > 11)&&(Menu < 16))||(Menu == 86)||(Menu == 87)){
//        dp = DP[3];
//    }
//    else if(((Menu > 15)&&(Menu < 20))||(Menu == 88)||(Menu == 89)){
//        dp = DP[4];
//    }
//    else if(((Menu > 19)&&(Menu < 24))||(Menu == 90)||(Menu == 91)){
//        dp = DP[5];
//    }
//    else if(((Menu > 23)&&(Menu < 28))||(Menu == 92)||(Menu == 93)){
//        dp = DP[6];
//    }
//    else if(((Menu > 27)&&(Menu < 32))||(Menu == 94)||(Menu == 95)){
//        dp = DP[7];
//    }
//    else if((Menu == 48)||(Menu == 49)){
//        dp = DP[8];
//    }
//    else if((Menu == 50)||(Menu == 51)){
//        dp = DP[9];
//    }
//    else if((Menu == 52)||(Menu == 53)){
//        dp = DP[10];
//    }
//    else if((Menu == 54)||(Menu == 55)){
//        dp = DP[11];
//    }
//    else if((Menu == 56)||(Menu == 57)){
//        dp = DP[12];
//    }
//    else if((Menu == 58)||(Menu == 59)){
//        dp = DP[13];
//    }
//    else if((Menu == 60)||(Menu == 61)){
//        dp = DP[14];
//    }
//    else if((Menu == 62)||(Menu == 63)){
//        dp = DP[15];
//    }    
//    else{
//        dp = 0;
//    }
    dp = 0;
    return dp;
}
/*End Function GetDpFrmParam */

/* Function GetUserNum16() - Edit the 16bit signed/unsigned number */
void GetUserNum16(UINT16 ParamID, BYTE DP)
{
    bool Eflag, ExitCounter, DSign;
    unsigned char i, j, DspPos, CurVal[5], MaxVal;
    INT16 ST16;
    UINT16 T16 = 0, Tmp16;
    AppDataStruct ParamProperties;

	// Param.Address, DataType, MinVal, MaxVal
	// Display the current value    
    PrtCmd(0x8e);
    PrtChr('E');                                                                // To denote it is in editable mode
    ClearLine(1);
    ParamProperties = GetAddressDataType(ParamID);   
	DP = 0;
    DSign = 0;                                                                   // Positive
	if(ParamProperties.DataType){                                               // 0-unsigned, 1-signed
		ST16 = (INT16)Read_Ext_EEPW(ParamProperties.Address);
		if(ST16 < 0){
			T16 = (UINT16)(0 - ST16);
			DSign = 1;
		}
        else{
            T16 = (UINT16)(ST16);
        }
    }
	else T16 = Read_Ext_EEPW(ParamProperties.Address);
	Bin2BCD(T16);
	i = 0;
	do{
		CurVal[i] = BCDValue[i];
	}while(++i < 5);
	PrtCmd(0xc5);
	if(DSign)PrtChr('-');
	else PrtChr('+');
    Sign = 0;
	DspVal(16, 4);                                                              // Starting from C6
	if(ParamProperties.DataType){ 
        DspPos = 0xc5; j = 5;
    }
	else { DspPos = 0xc6; j = 4;}
	PrtCmd(DspPos);
    PrtCmd(0x0e);                                                               // Cursor ON   
    Eflag = 1;
    ExitCounter = 0;
	// Now manipulate one charcter after other
    while(Eflag){
//    Scan();
	if(KeyIn){
            KeyIn = 0;
            if(KeyPressed == UpKey){                                                // Increment Digit at selected location
                if(j == 5){                                                         // +- sign
                    if(DSign){
                        DSign = 0;
                        PrtChr('+');
                    }
                    else{
                        DSign = 1;
                        PrtChr('-');
                    }
                    PrtCmd(DspPos);
                }
                else{
                    if(ParamProperties.DataType && (j==4))MaxVal = 0x33;
                    else if((!ParamProperties.DataType) && (j==4))MaxVal = 0x36;
                    else MaxVal = 0x39;
                    CurVal[j] = SetDigitVal(1, MaxVal, 0x30, CurVal[j]);
                    PrtChr(CurVal[j]);
                    PrtCmd(DspPos);
                }
            }
            else if(KeyPressed == DwnKey){
                if(j == 5){
                    if(DSign){
                        DSign = 0;
                        PrtChr('+');
                    }
                    else{
                        DSign = 1;
                        PrtChr('-');
                    }
                    PrtCmd(DspPos);                    
                }
                else{
                    if(ParamProperties.DataType && (j==4))MaxVal = 0x33;
                    else if((!ParamProperties.DataType) && (j==4))MaxVal = 0x36;
                    else MaxVal = 0x39;
                    CurVal[j] = SetDigitVal(0 ,MaxVal, 0x30, CurVal[j]);
                    PrtChr(CurVal[j]);
                    PrtCmd(DspPos);
                }
            }
            else if(KeyPressed == PKey){                            				// Next Digit
                if(--j == 0xff){
                    if(!ParamProperties.DataType){
                        j = 4;
                    }
                    else{
                        j = 5;
                    }
                }
                
                //if(++DspPos == (0xcb))DspPos++;
                if(++DspPos == 0xcb)DspPos = 0xc5;
                if((!ParamProperties.DataType)&&(DspPos == 0xc5)){
                    DspPos = 0xc6;
                }
                PrtCmd(DspPos);
            }
            else if(KeyPressed == DKey){
                // Discard and exit
                Eflag = 0;
            }
            else if(KeyPressed == ExtPKey){
                Tmp16 = 1;
                i = T16 = 0;
                do{
                    T16 += ((UINT16)(CurVal[i] - 0x30) * Tmp16);
                    Tmp16 *= 10;
                }while(++i < 5);
                if(ParamID == 79){
                    Write_Ext_EEPW(0x9e,(T16*100));
                    OC1R = T16 * 100;
                }
                else{
                // Form 16 bit number
                    if(DSign)ST16 = 0 - (INT16)T16;
                    // Save Number & Exit
                    if(DSign){
                        Write_Ext_EEPW(ParamProperties.Address,(INT16)ST16);        
                    }
                    else Write_Ext_EEPW(ParamProperties.Address, T16);
                }
                Eflag = 0;
                DMsg(1,1,9);                                                    // Saving
                Delay_ms(300);
                KeyIn = 0;
            }
            Delay_ms(100);
        }
        if(Refresh_1sFlag){
            Refresh_1sFlag = 0;
            if(++ExitCounter > 30){
                 ExitCounter = 0;
                 Eflag = 0;
            }
        }    
    }
    PrtCmd(0x0c);                                                               // Cursor OFF	
}
/* End function GetUserNum16() */ 



/* Function SetDigitVal- To Increment or Decrement the Selected Digit within the User Limit */               
BYTE SetDigitVal(BYTE FunType, BYTE MaxVal, BYTE MinVal, BYTE CurVal)
{
    if(FunType == 1){                                                           // FunType 1: Increment  0: Decrement
        if(++CurVal > MaxVal) CurVal = MinVal;
    }
    else{
        if(--CurVal == 0xff) CurVal = MinVal;
        if(CurVal < MinVal) CurVal = MinVal;
    }
    return CurVal;
}   
/* End Function SetDigitVal() */

/* Function GetUserNum32() - Edit the 16bit signed/unsigned number */
void GetUserNum32(UINT16 ParamID, BYTE DP)
{
    bool Eflag, ExitCounter, DSign;
    unsigned char i, j, DspPos, CurVal[10], MaxVal;
    INT32 ST32;
    UINT32 T32 = 0, Tmp32;
    AppDataStruct ParamProperties;

	// Param.Address, DataType, MinVal, MaxVal
	// Display the current value    
    PrtCmd(0x8e);
    PrtChr('E');                                                                // To denote it is in editable mode
    ClearLine(1);
    ParamProperties = GetAddressDataType(ParamID);   
	DSign = 0;                                                                   // Positive
	DP = 0;
    if((Menu > 810)&&(Menu < 819)){
        T32 = 0;
    }
    else if(ParamProperties.DataType == 3){                                          // 2-unsigned, 3-signed
		ST32 = (INT16)Read_Ext_EEPDW(ParamProperties.Address);
		if(ST32 < 0){
			T32 = (UINT16)(0 - ST32);
			DSign = 1;
		}
        else T32 = (UINT16)(ST32);
    }
	else T32 = Read_Ext_EEPDW(ParamProperties.Address);
    
	Bin2BCD(T32);
	i = 0;
	do{
		CurVal[i] = BCDValue[i];
	}while(++i < 10);
	PrtCmd(0xc2);
	if(DSign)PrtChr('-');
	else PrtChr('+');
    Sign = 0;
	DspVal(16, 9);                                                              // Starting from C6
	if(ParamProperties.DataType == 3){                                          // signed value
        DspPos = 0xc2; j = 10;
    }
	else { DspPos = 0xc3; j = 9;}                                               // unsigned value
	PrtCmd(DspPos);
    PrtCmd(0x0e);                                                               // Cursor ON   
    Eflag = 1;
    ExitCounter = 0;
	// Now manipulate one charcter after other
    while(Eflag){
//    Scan();
	if(KeyIn){
            KeyIn = 0;
            if(KeyPressed == UpKey){                                                // Increment Digit at selected location
                if(j == 10){                                                         // +- sign
                    if(DSign){
                        DSign = 0;
                        PrtChr('+');
                    }
                    else{
                        DSign = 1;
                        PrtChr('-');
                    }
                    PrtCmd(DspPos);
                }
                else{
                    if((ParamProperties.DataType == 3)&& (j==9))MaxVal = 0x32;
                    else if((ParamProperties.DataType == 2) && (j==9))MaxVal = 0x34;
                    else MaxVal = 0x39;
                    CurVal[j] = SetDigitVal(1, MaxVal, 0x30, CurVal[j]);
                    PrtChr(CurVal[j]);
                    PrtCmd(DspPos);
                }
            }
            else if(KeyPressed == DwnKey){
                if(j == 10){
                    if(DSign){
                        DSign = 0;
                        PrtChr('+');
                    }
                    else{
                        DSign = 1;
                        PrtChr('-');
                    }
                    PrtCmd(DspPos);                    
                }
                else{
                    if((ParamProperties.DataType == 3)&& (j==9))MaxVal = 0x32;
                    else if((ParamProperties.DataType == 2) && (j==9))MaxVal = 0x34;
                    else MaxVal = 0x39;
                    CurVal[j] = SetDigitVal(0 ,MaxVal, 0x30, CurVal[j]);
                    PrtChr(CurVal[j]);
                    PrtCmd(DspPos);
                }
            }
            else if(KeyPressed == PKey){                            				// Next Digit
                if(--j == 0xff){
                    if(ParamProperties.DataType == 2){
                        //unsigned value
                        j = 9;
                    }
                    else{
                        //signed value
                        j = 10;
                    }
                }                
                //if(++DspPos == (0xcd-DP))DspPos++;
                //DspPos++;
                if(++DspPos == 0xcd)DspPos = 0xc2;
                if((ParamProperties.DataType == 2)&&(DspPos == 0xc2)){
                    DspPos = 0xc3;
                }
                PrtCmd(DspPos);
            }
            else if(KeyPressed == DKey){
                // Discard and exit
                Eflag = 0;
            }
            else if(KeyPressed == ExtPKey){
                Tmp32 = 1;
                i = T32 = 0;
                do{
                    T32 += ((UINT32)(CurVal[i] - 0x30) * Tmp32);
                    Tmp32 *= 10;
                }while(++i < 10);
                if((Menu > 813)&&(Menu < 822)){                               // Set Total Flow
                    //f  = T32;
                    //f /= (float)Pow10[DP];
                    if(Menu == 814){
                        TF[0] = T32;
                        TFDec[0] = 0;
                    }
                    else if(Menu == 815){
                        TF[1]  = T32;
                        TFDec[1] = 0;
                    }
                    else if(Menu == 816){
                        TF[2]  = T32;
                        TFDec[2] = 0;
                    }
                    else if(Menu == 817){
                        TF[3]  = T32;
                        TFDec[3] = 0;
                    }
                    else if(Menu == 818){
                        TF[4]  = T32;
                        TFDec[4] = 0;
                    }
                    else if(Menu == 819){
                        TF[5]  = T32;
                        TFDec[5] = 0;
                    }
                    else if(Menu == 820){
                        TF[6]  = T32;
                        TFDec[6] = 0;
                    }
                    else if(Menu == 821){
                        TF[7]  = T32;
                        TFDec[7] = 0;
                    }
                }
                else{
                    // Form 16 bit number
                    if(DSign)ST32 = 0 - (INT32)T32;
                    // Save Number & Exit
                    if(DSign){
                        Write_Ext_EEPDW(ParamProperties.Address,(INT32)ST32);        
                    }
                    else Write_Ext_EEPDW(ParamProperties.Address, T32);
                }
                Eflag = 0;
                DMsg(1,1,9);                                                    // Saving
                Delay_ms(300);
                KeyIn = 0;
            }
            Delay_ms(100);
        }
        if(Refresh_1sFlag){
            Refresh_1sFlag = 0;
            if(++ExitCounter > 30){
                 ExitCounter = 0;
                 Eflag = 0;
            }
        }    
    }
    PrtCmd(0x0c);                                                               // Cursor OFF	
}
/* End function GetUserNum32() */ 

/* Function GetText() - Programs the various settings and parameters in the system */
void GetText(UINT16 ParamID)
{
    bool cflag, ExitFlag ;
    BYTE i, T8[16], Index, ExitCounter, MinVal, MaxVal;
	UINT32 j;
    AppDataStruct DataAddrStruct;
	
    cflag = 1; MinVal = 0x20; MaxVal = 0x7e;
  	ExitFlag = 0; ExitCounter = 0; Index = 0;
    PrtCmd(0x8E);
    PrtChr('E');                                                                // To denote it is in editable mode
    PrtCmd(LineAddr[1]);
	PrtCmd(0x0e);                                                               // Cursor ON                                                              // Cursor ON
    DataAddrStruct = GetAddressDataType(ParamID);
    i = 0; j = DataAddrStruct.Address;
    do{
        T8[i] = Read_Ext_EEPB(j++);
        PrtCmd(0xc0 + i);
        if(T8[i] < MinVal)T8[i] = MinVal;
        PrtChr(T8[i]); 
    }while(++i < DataAddrStruct.StringLen);
    while(!ExitFlag){
//        Scan();
		ClrWdt();
		if(KeyIn){
			KeyIn = 0; ExitCounter = 0;
			if(KeyPressed == PKey){                                             // Move the position of the digit
                if(++Index > (DataAddrStruct.StringLen - 1))Index = 0;
                cflag = 1;
			}
            else if(KeyPressed == ExtPKey){                                     // Save and Exit
                i = 0;
                do{
                    if(T8[i] == MinVal)T8[i] = 0;
                    Write_Ext_EEPB(DataAddrStruct.Address++,T8[i]);
                }while(++i < DataAddrStruct.StringLen);
                ExitFlag = 1;
                PrtCmd(0x0c);                                                   // Cursor OFF
                ClearLine(1);
                DMsg(1,1,9);                                                    // Saving
                Delay_ms(500);
                KeyIn = 0;
            }
            else if(KeyPressed == UpKey){
                if(++T8[Index] > MaxVal) T8[Index] = MaxVal;
                if(T8[Index] < MinVal) T8[Index] = MinVal; 
                cflag = 1;
            }
            else if(KeyPressed == ExtUpKey){
                T8[Index] += 5;
                if(T8[Index] > MaxVal) T8[Index] = MaxVal;
                cflag = 1;
            }
            else if(KeyPressed == ExtDwnKey){
                T8[Index] -= 5;
                if(T8[Index] < MinVal)T8[Index]= MinVal;
                cflag = 1;                
            }
            else if(KeyPressed == DwnKey){
                if(--T8[Index] < MinVal) T8[Index]= MinVal;                      //if(--T8[Index] == 0xff) T8[Index]= MaxVal;
                if(T8[Index] > MaxVal)T8[Index] = MaxVal; 
                cflag = 1;
            }
			else if(KeyPressed == DKey){
				ExitFlag = 1;
                PrtCmd(0x0c);                                                   // Cursor OFF
			}
		}
		if(cflag){
			cflag = 0;
            PrtCmd(0xc0 + Index);                                               // Where to display
            PrtChr(T8[Index]);                                                   // Display Digit
            PrtCmd(0xc0 + Index);                                               // Where to display
		}
		if(Refresh_1sFlag){
			Refresh_1sFlag = 0;
			if(++ExitCounter > 30){
				ExitFlag = 0;
			}
		}
	} 
}
/* End Function Gettext() */

/* Function PgmCx() - Programs the various settings and parameters in the system */
void PgmCx(BYTE DataTyp, UINT16 ParamID, BYTE MinVal, BYTE MaxVal)
{
    bool Flag, cflag, ExitFlag ;
    BYTE i, T8[16], Index, ExitCounter;
	UINT32 j,T32, M32;
    AppDataStruct DataAddrStruct;
	

    cflag = 1;
  	ExitFlag = 0; ExitCounter = 0; Flag = 0; Index = 0;
    PrtCmd(0x8f);
    PrtChr('E');                                                                // To denote it is in editable mode
    PrtCmd(LineAddr[1]);
	PrtCmd(0x0e);                                                               // Cursor ON                                                              // Cursor ON
    DataAddrStruct = GetAddressDataType(ParamID);
    T32 = 0;
    if(DataAddrStruct.DataType == C_UINT16){
        T32 = Read_Ext_EEPW(DataAddrStruct.Address);
        Flag = 1;
    }
    else if(DataAddrStruct.DataType == C_UINT32) {
        T32 = Read_Ext_EEPDW(DataAddrStruct.Address);
        Flag = 1;        
    }
    else if(DataAddrStruct.DataType == C_String) {
        i = 0; j = DataAddrStruct.Address;
        do{
            T8[i] = Read_Ext_EEPB(j++);
            PrtCmd(0xc0 + i);
            PrtChr(T8[i]); 
        }while(++i < DataAddrStruct.StringLen);
    }    
    if(Flag == 1){                                                              // Only for the unsigned value 
        Bin2BCD(T32);
        i = 0;
        do{
            T8[i] = BCDValue[i] ;
            PrtCmd(0xcf - i);
            PrtChr(T8[i]);                                                      // to display the digit 
        }while(++i < 10);
    }
    while(!ExitFlag){
		ClrWdt();
		if(KeyIn){
			KeyIn = 0; ExitCounter = 0;
			if(KeyPressed == PKey){                                             // Move the position of the digit
                if(DataAddrStruct.DataType == C_String){
                    if(++Index > 15)Index = 0;
                }
                else {
                    if(++Index > 9)Index = 0;
                }
                cflag = 1;
			}
            else if(KeyPressed == ExtPKey){                                     // Save and Exit
                if(Flag == 1){                                                  // Only for the unsigned value
                    M32 = 1;
                    T32 = 0;
                    i=0;
                    do{
                        T32 += ((UINT32)(T8[i]-0x30) * M32);
                        M32 *= 10;
                    }while(++i < 10);
                    if(ParamID == 808){
                        Write_Ext_EEPW(0x9e,(T32*100));
                        OC1R = T32 * 100;
                    }
                    if((ParamID > 810)&&(ParamID < 819)){
                        if(ParamID == 811) TF[0] = T32;
                        if(ParamID == 812) TF[1] = T32;
                        if(ParamID == 813) TF[2] = T32;
                        if(ParamID == 814) TF[3] = T32;
                        if(ParamID == 815) TF[4] = T32;
                        if(ParamID == 816) TF[5] = T32;
                        if(ParamID == 817) TF[6] = T32;
                        if(ParamID == 818) TF[7] = T32;
                    }
                    else{
                        if(DataTyp == C_UINT16){
                            Write_Ext_EEPW(DataAddrStruct.Address,(UINT16)T32);
                        }
                        else if(DataAddrStruct.DataType == C_UINT32){
                            Write_Ext_EEPDW(DataAddrStruct.Address,T32);   
                        }
                    }
                }
                else{
                    i = 0;
                    do{
                        Write_Ext_EEPB(DataAddrStruct.Address++,T8[i]);
                    }while(++i < DataAddrStruct.StringLen);
                }
                ExitFlag = 1;
                PrtCmd(0x0c);                                                   // Cursor OFF
                ClearLine(1);
                DMsg(1,1,9);                                                    // Saving
                Delay_ms(500);
            }
            else if(KeyPressed == UpKey){
                if(++T8[Index] > MaxVal) T8[Index] = MinVal;
                if(T8[Index] < MinVal) T8[Index] = MinVal; 
                cflag = 1;
            }
            else if(KeyPressed == ExtUpKey){
                T8[Index] += 5;
                cflag = 1;
            }
            else if(KeyPressed == ExtDwnKey){
                T8[Index] -= 5;
                cflag = 1;                
            }
            else if(KeyPressed == DwnKey){
                if(--T8[Index] < MinVal) T8[Index]= MaxVal;                      //if(--T8[Index] == 0xff) T8[Index]= MaxVal;
                cflag = 1;
            }
			else if(KeyPressed == DKey){
				ExitFlag = 1;
                PrtCmd(0x0c);                                                   // Cursor OFF
			}
		}
		if(cflag){
			cflag = 0;
            if(DataAddrStruct.DataType == C_String){
                PrtCmd(0xc0 + Index);                                           // Where to display
                PrtChr(T8[Index]);                                              // Display Digit
                PrtCmd(0xc0 + Index);                                           // Where to display
            }
            else{
                PrtCmd(0xcf - Index);                                           // Where to display
                PrtChr(T8[Index]);                                              // Display Digit
                PrtCmd(0xcf - Index);                                           // Where to display
            }
		}
		if(Refresh_1sFlag){
			Refresh_1sFlag = 0;
			if(++ExitCounter > 30){
				ExitFlag = 1;
                ExitCounter = 0;
			}
		}
	} 
}
/* End Function Pgmcx() */ 

/* Function GetPassword() - Gets a 4 digit password to enter Programming menu */
BYTE const Passwor[4] = {DKey, UpKey, DKey, DwnKey};
BYTE GetPassword(void)
{	BYTE i, cflag, eflag;
	BYTE ExitCounter;
	DMsg(0, 0, 22);
	ClearLine(1);
	PrtCmd(0xc7);
	cflag = 1;                                    // To Check Password
	i = 0;
	eflag = 1;
	ExitCounter = 0;
	while(eflag){
		ClrWdt();
		if(KeyIn){
			ExitCounter = 0;
			KeyIn = 0;
			if(Passwor[i] != KeyPressed) cflag = 0;      // User Password
			if(++i > 3) eflag = 0;
			PrtChr('*');
		}
		if(Refresh_1sFlag){
			Refresh_1sFlag = 0;
			if(++ExitCounter > 20)eflag = 0;
		}
	}
	if(cflag) return 1;
	else return 0;									
}
/* End Function GetPassword() */

/* Function GetMeATopic() - Switches the Topic based on the Type  */
void GetMeATopic(BYTE TopicFun)
{                                                                               //TopicFun  0 - Subscribe : 1- Publish
    BYTE i, Val;
    UINT32 Ptr;

    TopicFun--;                                                                 // Need to sub the topic from first
    Ptr = 0x980 + (TopicFun * 16);
    Val = Read_Ext_EEPB(Ptr++);
    if(Val){
        i = 0;
        do{
            SubTopic[i] = Val; 
            Val = Read_Ext_EEPB(Ptr++);
            if(Val == 0x20){
                SubTopic[i] = 0;
                break;
            }
            
        }while(++i < 12);
        SubTopic[11] = 0;
    }
}
/* END Function GetMeATopic() */

/* Function GetMeATopic() - Switches the Topic based on the Type  */
void GetMeATopicPub(BYTE TopicFun)
{                                                                               //TopicFun  0 - Subscribe : 1- Publish
    BYTE i, Val;
    UINT32 Ptr;

    TopicFun--;                                                                 // Need to sub the topic from first
    Ptr = 0x980 + (TopicFun * 16);
    Val = Read_Ext_EEPB(Ptr++);
    if(Val){
        i = 0;
        do{
            PublishTopic[i] = Val; 
            Val = Read_Ext_EEPB(Ptr++);
            if(Val == 0x20){
                PublishTopic[i] = 0;
                break;
            }
        }while(++i < 12);
        PublishTopic[11] = 0;
    }
}
/* END Function GetMeATopic() */

/* Function SetDefaultComParam()- set the default communication param for starting time */
void SetDefaultComParam()
{
    BYTE i, k, l, *WritePtr = 0, T8, Buf[4];
    UINT16 StAddr, Val_16, T16, StartAddr;
    UINT32 P1_T32, P2_T32;
    
    k = 0;            T8 = 0;l = 0;
    while(k < 40){
        if(k == 0) WritePtr = (BYTE *)C_MobileNo1;
        else if(k == 1) WritePtr = (BYTE *)C_MobileNo2;
        else if(k == 2) WritePtr = (BYTE *)C_MobileNo3;
        else if(k == 3) WritePtr = (BYTE *)C_MobileNo4;
        else if(k == 4) WritePtr = (BYTE *)C_MobileNo5;
        else if(k == 5) WritePtr = (BYTE *)C_MobileNo6;
        else if(k == 6) WritePtr = (BYTE *)C_MobileNo7;
        else if(k == 7) WritePtr = (BYTE *)C_MobileNo8;
        else if(k == 8) WritePtr = (BYTE *)C_MobileNo9;
        else if(k == 9) WritePtr = (BYTE *)C_MobileNo10;
        else if(k == 10) WritePtr = (BYTE *)C_APN1;
        else if(k == 11) WritePtr = (BYTE *)C_APN2;
        else if(k == 12) WritePtr = (BYTE *)C_Domain1;
        else if(k == 13) WritePtr = (BYTE *)C_Domain2;
        else if(k == 14) WritePtr = (BYTE *)C_MqttTopic1;
        else if(k == 15) WritePtr = (BYTE *)C_MqttTopic2;
        else if(k == 16) WritePtr = (BYTE *)C_MqttTopic3;
        else if(k == 17) WritePtr = (BYTE *)C_MqttTopic4;
        else if(k == 18) WritePtr = (BYTE *)C_MqttTopic5;
        else if(k == 19) WritePtr = (BYTE *)C_ClientUserID;
        else if(k == 20) WritePtr = (BYTE *)C_ClientPwd;        
        else if((k > 20)&& (k < 29)) WritePtr = (BYTE *)C_Alarm1SMS;
        else if((k > 28)&&(k < 37)) WritePtr = (BYTE *)C_Alarm2SMS;
        else if(k == 37) WritePtr = (BYTE *)C_Alarm3SMS;
        else if(k == 38) WritePtr = (BYTE *)C_Alarm4SMS;
        else if(k == 39) WritePtr = (BYTE *)C_Alarm5SMS;
        
        if(k < 14) {
            T8 = k;
            StAddr = 0x890 + (T8 * 16);
            i = 0;
            do{                                                    // Loading Mobile, APN, Domain, Topic
                Write_Ext_EEPB(StAddr++, *WritePtr++);
            }while(++i < 16);
            k++;
        }
        else if(k < 21) {
            T8 = k - 14;
            StAddr = 0x980 + (T8 * 16);
            i = 0;
            do{                                                    // Loading Mobile, APN, Domain, Topic
                Write_Ext_EEPB(StAddr++, *WritePtr++);
            }while(++i < 16);
            k++;
        }        
        else{
            i = 0;
            T8 = k - 21;
            StAddr = 0x9f0 + (T8 * 16);
            do{                                                    // Loading Other values
                Write_Ext_EEPB(StAddr++, *WritePtr++);
            }while(++i < 15);
            Write_Ext_EEPB(StAddr++, (l+0x30));
            if(++l >= 8)l = 0; 
            k++;
        }
    }
    LoadParamTitle();
    Write_Ext_EEPDW(0x870,C_UnitID);
    
    P1_T32 = P2_T32 = 0;    
    k = 0;
    do{
        i = 4; T16 = 1000;
        if(k == 0){ P1_T32 = C_DefaultServerIP1_1; P2_T32 = C_DefaultServerIP1_2; StartAddr = 0x874;}
        else { P1_T32 = C_DefaultServerIP2_1; P2_T32 = C_DefaultServerIP2_2; StartAddr = 0x878; }
        Val_16 = P1_T32 % T16;
        Buf[1] = Val_16;
        Val_16 = P1_T32 / T16;   
        Buf[0] = Val_16;
        Val_16 = P2_T32 % T16;
        Buf[3] = Val_16;
        Val_16 = P2_T32 / T16;     
        Buf[2] = Val_16;
        i = 0;
        do{
            Write_Ext_EEPB(StartAddr++,Buf[i]);
        }while(++i < 4);
    }while(++k < 2);    
    
    Write_Ext_EEPDW(0x087c, C_DefaultServerPort1); 
    Write_Ext_EEPDW(0x0880, C_DefaultServerPort2);
    
}
/* End of the function SetDefaultComParam()*/

/* Function CalibrateMenu() - Calibrate the i/p value */
void CalibrateMenu(UINT16 ParamID)
{
    BYTE i, Calibration, ExitCounter,ExitFlag, UpdateDisplay; 
    UINT32 T32 = 0;
    AppDataStruct DataAddrStruct;
    
    ClearLine(1);
    Calibration = UpdateDisplay = 1;
    ExitFlag = ExitCounter = i = 0;
    DataAddrStruct = GetAddressDataType(ParamID);
    
    if(Menu < 114) i = 1;
    else if(Menu < 116) i = 2;
    else if(Menu < 118) i = 3;
    else if(Menu < 120) i = 4;
    else if(Menu < 122) i = 5;
    else if(Menu < 124) i = 6;
    else if(Menu < 126) i = 7;
    else if(Menu < 128) i = 8;
    
    PrtCmd(LineAddr[0]);
    PrtChr('A');
    PrtChr('N');
    PrtChr('#');
    PrtChr(i + 0x30);
    PrtChr(' ');
    if(!(Menu % 2)){
        PrtChr('4');
        PrtChr('m');
        PrtChr('A');
        PrtChr(':');
        PrtChr(' ');
        PrtChr('8');
        PrtChr('3');
        PrtChr('9');
    }
    else{
        PrtChr('2');
        PrtChr('0');
        PrtChr('m');
        PrtChr('A');
        PrtChr(':');
        PrtChr(' ');
        PrtChr('3');
        PrtChr('5');
        PrtChr('0');
        PrtChr('0');
    }
    while(!ExitFlag){
        if(Calibration == 1){
                if(Menu < 114){ 
                    //i = ADCChannel[0];
                    T32 = ADCVal[0];
                }
                else if(Menu < 116){ 
                    //i = ADCChannel[1];
                    T32 = ADCVal[1];
                }
                else if(Menu < 118){ 
                    //i = ADCChannel[2];
                    T32 = ADCVal[2];
                }
                else if(Menu < 120){ 
                    //i = ADCChannel[3];
                    T32 = ADCVal[3];
                }
                else if(Menu < 122){ 
                    //i = ADCChannel[4];
                    T32 = ADCVal[4];
                }
                else if(Menu < 124){ 
                    //i = ADCChannel[5];
                    T32 = ADCVal[5];
                }
                else if(Menu < 126){ 
                    //i = ADCChannel[6];
                    T32 = ADCVal[6];
                }
                else if(Menu < 128){ 
                    //i = ADCChannel[7];
                    T32 = ADCVal[7];
                }
                UpdateDisplay = 1;
        }
        if(KeyIn){
            KeyIn = 0; ExitCounter = 0;
            if(KeyPressed == DKey){
                ExitFlag = 1;
                ClearLine(0);
            }
            else if(KeyPressed == UpKey){
                ++T32;
                UpdateDisplay = 1;
                Calibration = 0;
            }
            else if(KeyPressed == DwnKey){
                --T32;
                UpdateDisplay = 1;
                Calibration = 0;
            }
            else if(KeyPressed == ExtPKey){
                Write_Ext_EEPW(DataAddrStruct.Address,T32);
                UpdateDisplay = 1; 
                ExitFlag = 1;
                //ClearLine(0);
                DMsg(1,1,9);                                                    // Saving
                Delay_ms(300);
                //ClearLine(0);
                Delay_ms(100);
                 KeyIn = 0;
            }
        }
        if(UpdateDisplay){
            UpdateDisplay = 0;
            PrtCmd(LineAddr[1]+10);
            Bin2BCD(T32);
            DspVal(0,3);
        }
      if(Refresh_1sFlag){
         Refresh_1sFlag = 0;
         if(++ExitCounter > 30)ExitFlag = 1;
      } 
    }
}
/* End Function CalibrateMenu() */


/*Function CreateSMSToSend() - Create the the SMS according to the alarm / periodic  */
void CreateSMSToSend(BYTE *UserSmsBuff){
    BYTE ChlNo, i, j, k, TextNo, dp, T8, StartBitNo;
    UINT16 MsgAddr;
    float Value;
    UINT32 T32;
    
    UserSmsBuff += sprintf((char *)UserSmsBuff,"ID:%02ld",UnitID); 
    *UserSmsBuff++ = '\r';
    *UserSmsBuff++ = '\n';  
    UserSmsBuff += sprintf((char *)UserSmsBuff, "%02d/%02d/%02d,%02d:%02d:%02d",DateTime.Date, DateTime.Month, DateTime.Year, DateTime.Hours, DateTime.Minutes, DateTime.Seconds); //Preparing Date and Time
    *UserSmsBuff++ = '\r';
    *UserSmsBuff++ = '\n';    

    if(PeriodicSMSFlag){                                                        // Schedule based SMS
        PeriodicSMSFlag = CLEAR;
       /* i = 0;
        do{
            if(Bit_test(PeriodicSMSConfig,i)){
                //if(Bit_test(ConfiguredANChannels,i)){                         // To Load the analog value
                    MsgAddr = 0x100 + (i * 8);
                    j = 0; T8 = 0;
                    do{
                        T8 = Read_Ext_EEPB(MsgAddr++);                          // To display the title 
                        if(!T8) *UserSmsBuff++ = 0x20;
                        else *UserSmsBuff++ = T8;                        
                    }while(++j < 4);
                    *UserSmsBuff++ = ':';
                    *UserSmsBuff++ = 0x20;
                    dp = ANDP[i];
                    if(dp > 3) dp = 3;
                    Value = Analog[i];
                    Value *= (float)Pow10[dp];
                    T32 = (UINT32)Value;
                    Bin2BCD(T32);
                    DspSMSVal(dp,4,UserSmsBuff);
                    UserSmsBuff += 5;
                    if(dp)UserSmsBuff++;
                    j = 0; T8 = 0;
                    do{
                        T8 = Read_Ext_EEPB(MsgAddr++);                          // To display the unit of the param
                        if(!T8) *UserSmsBuff++ = 0x20;
                        else *UserSmsBuff++ = T8;
                    }while(++j < 4);
                    *UserSmsBuff++ = '\r';
                    *UserSmsBuff++ = '\n';                
               // }
            }
            if(Bit_test(PeriodicSMSConfig,(i+8)))
            {
               // if(Bit_test(i)){                                              // To Load the digital input value
                    MsgAddr = 0x140 + (i * 8);
                    j = 0; T8 = 0;
                    do{
                        T8 = Read_Ext_EEPB(MsgAddr++);                          // To display the unit of the param
                        if(!T8) *UserSmsBuff++ = 0x20;
                        else *UserSmsBuff++ = T8;
                    }while(++j < 4);
                    *UserSmsBuff++ = ':';   
                    *UserSmsBuff++ = 0x20;
                    dp = RFDP[i];
                    if(dp > 3) dp = 3;
                    Value = RF[i];
                    Value *= (float)Pow10[dp];
                    T32 = (UINT32)Value;
                    Bin2BCD(T32);
                    DspSMSVal(dp,4,UserSmsBuff);
                    UserSmsBuff += 5;
                    if(dp)UserSmsBuff++;
                    j = 0; T8 = 0;
                    do{
                        T8 = Read_Ext_EEPB(MsgAddr++);                      // To display the unit of the param
                        if(!T8) *UserSmsBuff++ = 0x20;
                        else *UserSmsBuff++ = T8;
                    }while(++j < 4);
//                    *UserSmsBuff++ = 0x20;
//                    *UserSmsBuff++ = 0x20;
//                    *UserSmsBuff++ = 0x20;
//                    *UserSmsBuff++ = 0x20;
                    *UserSmsBuff++ = '\r';
                    *UserSmsBuff++ = '\n'; 
                    *UserSmsBuff++ = 'T';
                    *UserSmsBuff++ = 'F';
                    *UserSmsBuff++ = '#';
                    *UserSmsBuff++ = ':';
                    *UserSmsBuff++ = 0x20;
                    dp = TFDP[i];
                    if(dp > 3) dp = 3;
                    //Value = TF[i];
                    //Value *= (float)Pow10[dp];
                    //T32 = (UINT32)Value;
                    Bin2BCD(TF[i]);	
                    DspSMSVal(0,9,UserSmsBuff);
                    UserSmsBuff += 10;
                    if(dp){
                        *UserSmsBuff++ = '.';
                        Bin2BCD(TFAdp[i]);
                        *UserSmsBuff++ =  BCDValue[2];
                        if(dp >= 2){
                            *UserSmsBuff++ = BCDValue[1];
                        }
                        if(dp == 3){
                            *UserSmsBuff++ = BCDValue[0];
                        }
                        //DspSMSVal(0,(dp - 1),UserSmsBuff);
                        //UserSmsBuff += (dp);
                    }
                    *UserSmsBuff++ = ' ';
                    *UserSmsBuff++ = 'm';
                    *UserSmsBuff++ = '3';
                    *UserSmsBuff++ = '\r';
                    *UserSmsBuff++ = '\n';
                //}
            }
            *UserSmsBuff++ = '\r';
            *UserSmsBuff++ = '\n';   
        }while(++i < 8);*/
        *UserSmsBuff++ = 0;
    }    
    else{                                                                       // Event Based SMS
/*		// Handle AlarmsON first
		if(AlarmsONSMSFlag[0] || AlarmsONSMSFlag[1] || AlarmsONSMSFlag[2] || AlarmsONSMSFlag[3] || AlarmsONSMSFlag[4] || AlarmsONSMSFlag[5] || AlarmsONSMSFlag[6] || AlarmsONSMSFlag[7]){
            *UserSmsBuff++ = 'A';
            *UserSmsBuff++ = 'l';
            *UserSmsBuff++ = 'm';
            *UserSmsBuff++ = 'O';
            *UserSmsBuff++ = 'N';
            *UserSmsBuff++ = ':';
            i = 0;
            do{
                if(AlarmsONSMSFlag[i]){												// Alarm ON present
                    j = 0;
                    do{
                        if(Bit_test(AlarmsONSMSFlag[i], j)){						// Alarm Present - Load the user defined message
                            *UserSmsBuff++ = '\r';
                            *UserSmsBuff++ = '\n';
                            MsgAddr = i;
                            MsgAddr *= 128;											// 8 * 16 characters per block
                            MsgAddr += (j * 16);									// Position within the block
                            MsgAddr += 0x9a0;										// 16 chr per message, 8 messages per byte 
                            k = 0;
                            do{
                                T8 = Read_Ext_EEPB(MsgAddr++);
                                if(!T8) *UserSmsBuff++ = 0x20;
                                else *UserSmsBuff++ = T8;
                            }while(++k < 16);										// 16 Characters per alarm
                        }
                    }while(++j < 8);												// 8 bits per byte
                }
            }while(++i < 8);														// 64 bits organized as 8 octets
            *UserSmsBuff++ = '\r';
            *UserSmsBuff++ = '\n';
        }
        if(AlarmsOFFSMSFlag[0] || AlarmsOFFSMSFlag[1] || AlarmsOFFSMSFlag[2] || AlarmsOFFSMSFlag[3] || AlarmsOFFSMSFlag[4] || AlarmsOFFSMSFlag[5] || AlarmsOFFSMSFlag[6] || AlarmsOFFSMSFlag[7]){
            // Handle AlarmsOFF next
            *UserSmsBuff++ = 'A';
            *UserSmsBuff++ = 'l';
            *UserSmsBuff++ = 'm';
            *UserSmsBuff++ = 'O';
            *UserSmsBuff++ = 'F';
            *UserSmsBuff++ = 'F';
            *UserSmsBuff++ = ':';
            i = 0;
            do{
                if(AlarmsOFFSMSFlag[i]){											// Alarm ON present
                    j = 0;
                    do{
                        if(Bit_test(AlarmsOFFSMSFlag[i], j)){						// Alarm Present - Load the user defined message
                            *UserSmsBuff++ = '\r';
                            *UserSmsBuff++ = '\n';
                            MsgAddr = i;
                            MsgAddr *= 128;											// 8 * 16 characters per block
                            MsgAddr += (j * 16);									// Position within the block
                            MsgAddr += 0x9a0;										// 16 chr per message, 8 messages per byte 
                            k = 0;
                            do{
                                T8 = Read_Ext_EEPB(MsgAddr++);
                                if(!T8) *UserSmsBuff++ = 0x20;
                                else *UserSmsBuff++ = T8;
                            }while(++k < 16);
                        }
                    }while(++j < 8);												// 8 bits per byte
                }
            }while(++i < 8);														// 64 bits organized as 8 octets
        }*/
		*UserSmsBuff = 0;														// End of message (null)
        SendSMSAlertsFlag = 0;
	}
}
/* End of the CreateUsrSMS()*/

/* Function SetRTC() - Sets the RTC */
void SetRTC(void) 
{	unsigned char i, j, Tmp8[6], ExitCounter, eflag, cflag;
	ExitCounter = 0;
	DMsg(0, 0, 13);                                                             // Time    xx:xx:xx      0:1:2
	DMsg(1, 0, 14);                                                             // Date    xx:xx:xx      3:4:5
	i = 3;                                                                      // RTC
	ReadRTC_ISL1208(&DateTime);
	Tmp8[0] = DateTime.Hours;
	Tmp8[1] = DateTime.Minutes;
	Tmp8[2] = DateTime.Seconds;
	Tmp8[3] = DateTime.Date;
	Tmp8[4] = DateTime.Month;
	Tmp8[5] = DateTime.Year;
	eflag = cflag = 1;
	i = KeyIn = 0;
	while(eflag){
		ClrWdt();
		if(KeyIn){
			KeyIn = 0; ExitCounter = 0;
			if(KeyPressed == UpKey){
				j = Tmp8[i] + 1;
				if(i == 0){ if(j>24) j = 24;}
				else if(i < 3){ if(j>59) j = 59;}
				else if(i == 3){ if(j > 31) j = 31;}
				else if(i == 4){ if(j > 12) j = 12;}
				else {if(j>99) j = 99;}
				Tmp8[i] = j;
				cflag = 1;
			}
			else if(KeyPressed == DwnKey){
				if(--Tmp8[i] == 0xff) Tmp8[i] = 0;
				cflag = 1;
			}
			else if(KeyPressed == PKey){
				if(++i > 5) i = 0;
				cflag = 1;
			}
			else if(KeyPressed == ExtPKey){									// Set RTC Values
				i = 0;
				do{
					Bin2BCD(Tmp8[i]);
					j = (BCDValue[1] - 0x30) * 16 + (BCDValue[0] - 0x30);	// Convert to Packed BCD
					if(i == 0)Bit_Set(&j, 7);
					if(i < 3)WriteI2C1(0xde,2-i, j);						// Write back to RTC
					else WriteI2C1(0xde, i, j);								// Date registers
				}while(++i < 6);
				eflag = 0;
                DMsg(1,1,9);                                                    // Saving
                Delay_ms(500);

			}
            else if(KeyPressed == DKey){
                eflag = 0;
                cflag = 1;
            }
		}
		if(cflag){
			cflag = 0;
			PrtCmd(0x0c);													// Turn OFF Cursor
			PrtCmd(0x87);													// Print Time first
			j = 0;
			do{
				if(j == 3)PrtCmd(0xc7);										// Next Date Line
				Bin2BCD(Tmp8[j]);
				DspVal(0,1);												// Display 2 Characters
				if((j!=2)&&(j!=5)) PrtChr(':');
			}while(++j < 6);
			// Set Cursor at correct position
			if(i < 3)j = 0x87 + i*3;
			else j = 0xc7 + (i*3) - 9;										// ((i-3)*3);
			PrtCmd(j);
			PrtCmd(0x0e);													// Cursor ON
		}
		// Timeout Functions
		if(Refresh_1sFlag){
			Refresh_1sFlag = 0;												// Line#1: BTS, IPM Bat. Voltages
			if(++ExitCounter > 10)eflag = 0;
		}
	}
	PrtCmd(0x0c);       	
}
/* End Function SetRTC() */


/* Function GetIPAddress() - Edit the IP Address */
void GetIPAddress(UINT16 ParamID)
{
	bool Eflag, ExitCounter;
    unsigned char i, l, j, k, /**Ptr8, T8,*/ DspPos, CurVal[12], Result[4], CurIP[4];
    UINT16 Tmp8, T16;
//	UINT32 T32;
    AppDataStruct ParamProperties;
    
    ParamProperties = GetAddressDataType(ParamID); 
    i = 0; T16 = ParamProperties.Address;
    do{
        CurIP[i] = Read_Ext_EEPB(T16++); 
    }while(++i < 4);
    PrtCmd(0x8E); 
    PrtChr('E');
	// Display the current value
	DMsg(1,0,10);                                                               // xxx.xxx.xxx.xxx (x space)
	DspPos = 0xcc;                                                              // Position of LSB in display
	i = 0; k = 3;
	do{
        Sign = 0;
		Bin2BCD(CurIP[k]);
		j = i * 3;
		CurVal[j++] = BCDValue[0];                                              // For Value in each location
		CurVal[j++] = BCDValue[1];
		CurVal[j] = BCDValue[2];
		PrtCmd(DspPos);
		DspVal(0, 2);
		DspPos -= 4;                                                            // For next byte
        k--;
	}while(++i < 4);
    
    PrtCmd(LineAddr[1]+3);
    PrtChr('.');
    PrtCmd(LineAddr[1]+7);
    PrtChr('.');
    PrtCmd(LineAddr[1]+11);
    PrtChr('.');
	
    Eflag = ExitCounter = 0;
	// Now manipulate one charcter after other
    PrtCmd(LineAddr[1]);
	PrtCmd(0x0e);
    PrtCmd(LineAddr[1]);
	DspPos = 0xc0;
	j = 11;
    while(!Eflag){
//        Scan();
        if(KeyIn){
            KeyIn = 0;
            if(KeyPressed == UpKey){                                            // Increment Digit at selected location
                CurVal[j] = SetDigitVal(1,0x39, 0x30, CurVal[j]);
                PrtChr(CurVal[j]);
                PrtCmd(DspPos);
            }
            else if(KeyPressed == DwnKey){
                CurVal[j] = SetDigitVal(0,0x39, 0x30, CurVal[j]);               // Decrement Digit at Selected location
                PrtChr(CurVal[j]);			
                PrtCmd(DspPos);
            }
            else if(KeyPressed == PKey){				// Next Digit
                if(--j > 254)j = 11;
                DspPos++;
                if((DspPos == 0xc3) || (DspPos == 0xc7) || (DspPos == 0xcb))DspPos++;
                else if(DspPos == 0xcf)DspPos = 0xc0;
                PrtCmd(DspPos);
            }
            else if(KeyPressed == DKey){
                // Discard and exit
                Eflag = 1;
            }
            else if(KeyPressed == ExtPKey){
                i = 0;
                l = 3; 
                do{
                    Tmp8 = 1;
                    j = i * 3;
                    k = Result[i] = 0;
                    do{
                        Result[i] += (CurVal[j++] - 0x30) * Tmp8;
                        Tmp8 *= 10; 
                    }while(++k < 3);
                    l--;
                }while(++i < 4);
                // Form 32 bit number
                i = 0;
                do{
                    Write_Ext_EEPB(ParamProperties.Address++,Result[3-i]);
                }while(++i < 4);
//                DeSerialize32Bit(Result, &T32);                                  // Form the 32bit Variable
                // Save Number & Exit
//                Write_Ext_EEPDW(ParamProperties.Address,T32);
                Eflag = 1;
            }
            Delay_ms(100);
        }
        if(Refresh_1sFlag){
            Refresh_1sFlag = 0;
            if(++ExitCounter > 30){
                 ExitCounter = 0;
                 Eflag = 1;
            }
        }
    }
    PrtCmd(0x0c);                                                               // Cursor OFF	    
}
/* End function SetIPAddress() */

/* Function Erase Record - Erase the Record Stored in the EEPROM */
void EraseRecord(){
   bool eflag; 
   UINT32 Address, Length;
    
   DMsg(0,0,25);                                                                // Display Resetting menu
   DMsg(1,0,21);
   eflag = 1;
   while(eflag){
       if(KeyIn){
           KeyIn = 0;
           if(KeyPressed == PKey){
               ClearLine(0);
               ClearLine(1);
               DMsg(0,0,17);
               //To Erase the TF Record
                Address = TFRecStruct.StartAddr;
                Length = TFRecStruct.RecSize;
                do{
                    Write_Ext_EEPDW(Address,0xffffffff);
                    Address +=  Length;       
                }while(Address < TFRecStruct.EndAddr);
                
                // To Erase the Day Record
//                Address = DayRecStruct.StartAddr;
//                Length = DayRecStruct.RecSize;
//                do{
//                    Write_Ext_EEPW(Address,0xffff);
//                    Address +=  Length;       
//                }while(Address < DayRecStruct.EndAddr); 
                
                // To Erase the Alarm Record
                Address = AlarmErrorServerfailRespRecStruct.StartAddr;
                Length = AlarmErrorServerfailRespRecStruct.RecSize;
                do{
                    Write_Ext_EEPDW(Address,0xffffffff);
                    Address +=  Length;       
                }while(Address < AlarmErrorServerfailRespRecStruct.EndAddr);
                
                // To Erase the Periodic Record
                Address = PerRecStruct.StartAddr;
                Length = PerRecStruct.RecSize;
                do{
                    Write_Ext_EEPDW(Address,0xffffffff);
                    Address +=  Length;       
                }while(Address < PerRecStruct.EndAddr);
                
                
                Init_Buffer_handling();                                                     // Re-Init the Buffer Handling
                eflag = 0;
           }
           else if(KeyPressed == DKey){
               eflag = 0;
           }
       }
   }
}
/* End of the function EraseRecord() */


/* Function HandleRS485Msg() - Handle the msg from the master device */
void HandleRS485Msg(void){
    BYTE i;
    UINT16 T16, StAddress, Length, ST16;
    UINT16_VAL CRC, Addr, Len, ParamData;
    BYTE *fPtr;
    
    if((R485MsgStatus == 1)&&(RS485SlaveID != 0)){
        if(RS485RcvBuf[0] == RS485SlaveID){                                     // Check the Device Salve ID
            if((RS485RcvBuf[1] == 0x03)||(RS485RcvBuf[1] == 0x06)){             // Check Read and Write Function is Rcved
                CRC.byte.LB = RS485RcvBuf[6];
                CRC.byte.HB = RS485RcvBuf[7];
                T16 = CalcCRC(RS485RcvBuf,6);
                if(CRC.Val == T16){                                             // CRC check
                    R485MsgStatus = C_MsgRcved;
                }
                else {
                    R485MsgStatus = CLEAR;
                }
            }
        }
        else{
            R485MsgStatus = RS485RcvCount = CLEAR;
        }
    }
    if(R485MsgStatus == C_MsgRcved){
        Addr.byte.HB = RS485RcvBuf[2];
        Addr.byte.LB = RS485RcvBuf[3];
        StAddress = Addr.Val;
        Len.byte.HB = RS485RcvBuf[4];
        Len.byte.LB = RS485RcvBuf[5];
        Length = Len.Val;
        if(RS485RcvBuf[1] == 0x03){         
            RS485RcvBuf[2] = Length * 2;
            i = 3;
            if(StAddress < 0x1000){                                             // RAM Variables
                fPtr = Analog;
                fPtr += StAddress;
                do{
                    RS485RcvBuf[i++] = *fPtr++; 
                    RS485RcvBuf[i++] = *fPtr++;                		
                }while(--Length);
            }
            else if(StAddress >= 0x1000){                                       // ROM Variables
				StAddress -= 0x01000;
				StAddress *= 2;
				do{                                                                
					ST16 = Read_Ext_EEPW(StAddress);
					RS485RcvBuf[i++] = Make8(ST16, 1);
					RS485RcvBuf[i++] = Make8(ST16, 0);
					StAddress += 2;                                             // No Response
				}while(--Length);
            }
            CRC.Val = CLEAR;
            CRC.Val = CalcCRC(RS485RcvBuf,i);
            RS485RcvBuf[i++] = CRC.byte.LB; 
            RS485RcvBuf[i++] = CRC.byte.HB; 
            RS485_Enable = 1;
            SendData_UART2_24Series(RS485RcvBuf,i);                             // RS485 Data Send 
            RS485_Enable = 0;
        }
        else if(RS485RcvBuf[1] == 0x06){
            if(StAddress >= 0x1000){
                StAddress -= 0x1000;
                StAddress *= 2;
                ParamData.byte.HB = RS485RcvBuf[4];
                ParamData.byte.LB = RS485RcvBuf[5];
                Write_Ext_EEPW(StAddress, ParamData.Val);
                CRC.Val = CalcCRC(RS485RcvBuf,6);
                RS485RcvBuf[6] = CRC.byte.LB; 
                RS485RcvBuf[7] = CRC.byte.HB; 
                RS485_Enable = 1;
                SendData_UART2_24Series(RS485RcvBuf,8);                         // RS485 Data Send 
                RS485_Enable = 0;
                ReadConstants();
            }
        }
        R485MsgStatus = CLEAR;
    }
}
/* End Function HandleRS485Msg() */


/* Function HandleMQTTCommunication() - Handles modem communication to the server / user  (Need to Edit For all record send ) */
BYTE HandleMQTTCommunication()
{   
    BYTE Response, RecordReturn = 0, i;
    UINT16 PayLoadLen = 0, StAddr;
    Mqtt_Returns.Response = Response = 0;
//    EventType EvntType;
    
    switch(HandlerState)
    {
        case LoadConnectionCredits:                                             // Load the Connection credital for mqtt connection
            MQTTConnect.ClientID = UnitID;
            i = 0; StAddr = 0x11c;
            do{
                MQTTConnect.Username[i] = Read_Ext_EEPB(StAddr++);
            }while(++i < 12);
            MQTTConnect.Username[11] = 0;
            i = 0; StAddr = 0x128;
            do{
                MQTTConnect.Password[i] = Read_Ext_EEPB(StAddr++);
            }while(++i < 12);
            MQTTConnect.Password[11] = 0;
            MQTT_TxParameters.ConnectData    = &MQTTConnect;   
            MQTT_TxParameters.TopicTOPublish = &PublishTopic[0];      
            MQTT_TxParameters.TxPayload      = &GsmTxBuff[100];                      // Export Payload buff
            MQTT_TxParameters.Settings       = 0;
            MQTT_TxParameters.BlockSubScrb   = CLEAR;
            MQTT_TxParameters.Txbuff         = GsmTxBuff;                               // Actual Buff to send 
            
            MQTT_SubParameters.ConnectData         = &MQTTConnect;
            MQTT_SubParameters.SubscribeTopic      = &SubTopic[0];
            MQTT_SubParameters.Txbuff              = GsmTxBuff;
            
            SubscriptionIndex = 0;                                              // 1 first topic to subscribe

        case NeedForSubscription:
            if(++SubscriptionIndex <= C_MaxNumOfSubTopics){                                        // first 2 topic on EEPROM layout for Subscription
                GetMeATopic(SubscriptionIndex);
                HandlerState                            = SetPropertyForImport;
                SubscriptionDone                        = 0;
                SubscriptionFlag[SubscriptionIndex - 1] = 0;
                NewSubscription                         = 1;                                            // new topic to sub
                SubTimeout                              = 0;
                break;
            }
            else{
                SubscriptionIndex = C_MaxNumOfSubTopics;
                NewSubscription   = 0;
                SubscriptionDone  = 1;                                           // Export the communication record
                HandlerState      = CheckForComFlag;
            }

        case CheckForComFlag:
            if((PeriodicSMSFlag || SendSMSAlertsFlag)&&(MaxPhNos)){
                MQTT_Disconnect();
                HandlerState = EndUpCommunication;
                break;
            } 
            else if(SendHealthStatusToServerFlag){
                HeaderByte = C_HealthStatus;
                HandlerState = SetPropertyForExport;
            }
            else if(SendModeOfOperationFlag){
                HeaderByte = C_OperationalStatus;
                HandlerState = SetPropertyForExport;
            }
            else{
                NoOfRecords = GetStoredData(&AlarmErrorServerfailRespRecStruct,&GsmTxBuff[200]);
                if(NoOfRecords){
                    if(GsmTxBuff[206] < OutPutSet){
                        HeaderByte = C_AlarmRecord;
                    }
                    else{
                        HeaderByte = C_OutputStatus;
                    }
                    HandlerState = SetPropertyForExport;
                }
                else{
//                    NoOfRecords = GetStoredData(&PerRecStruct,&GsmTxBuff[200]);
//                    if(NoOfRecords){
//                        RecordSequenceNumber = PerRecStruct.ReadAddr;
//                        HeaderByte           = C_PeriodicRecord;
//                        HandlerState         = SetPropertyForExport;
//                    }
//                    else{
//                        HandlerState = SetPropertyForImport;
//                        break;
//                    }
                    if(PerRecStruct.SaveAddr != PerRecStruct.ReadAddr){
                        RecordSequenceNumber = PerRecStruct.ReadAddr;
                        HeaderByte           = C_PeriodicRecord;
                        HandlerState         = SetPropertyForExport;
                    }
                    else{
                        HandlerState = SetPropertyForImport;
                        break;
                    }
                }
            }
      //}

        case SetPropertyForExport:
            MQTT_TxParameters.TopicTOPublish = &PublishTopic[0];      
            MQTT_TxParameters.TxPayload = &GsmTxBuff[100];                      // Export Payload buff
            MQTT_TxParameters.Settings = 0;
            MQTT_TxParameters.BlockSubScrb = CLEAR;
            MQTT_TxParameters.Txbuff = GsmTxBuff;                               // Actual Buff to send 
            if(HeaderByte > 1){                                                 // If periodic record and Day record it will Load the Header for Data
                HandlerState = LoadPayload;
                GetMeATopicPub(3);                                              // Topic for AsyncData
                break;
            }
            else{
                GetMeATopicPub(4);                                              // Periodic and Day Record Topic
                HandlerState = CheckHeaderResponse;
            }

        case LoadHeader:                                                        // Load Header for Periodic and Day Record
            if(HeaderByte == C_PeriodicRecord){
                PayLoadLen = LoadPeriodicHeader(&GsmTxBuff[100], RecordSequenceNumber);
            }
            else{
//                PayLoadLen = LoadDayHeader(&GsmTxBuff[100], RecordSequenceNumber);
            }
            MQTT_TxParameters.ActualPayloadlen = PayLoadLen;

        case CheckHeaderResponse: 
            SendDataToServer(&MQTT_TxParameters, &Mqtt_Returns);        
            if(Mqtt_Returns.Response == SUCCESS){
                NoOfRecords = GetStoredData(&PerRecStruct,&GsmTxBuff[200]);
                if(NoOfRecords){
                    HandlerState = LoadPayload;
                }
                else{
                    HandlerState = SetPropertyForImport;
                    break;
                }
                    
                //HandlerState = LoadPayload; 
            }
            else if(Mqtt_Returns.Response == C_DataReceived){
                HandlerState =  SetPropertyForReplyGeneration;
                break;
            }
            else if(Mqtt_Returns.Response == C_TimeOutOccured){
                HandlerState = EndUpCommunication;
                break;                
            }
            else{
                break;
            }

        case LoadPayload:
            if(HeaderByte == C_PeriodicRecord){
                PayLoadLen = LoadPerData(&GsmTxBuff[100],&GsmTxBuff[200],NoOfRecords);
            }
            else if(HeaderByte == C_DayRecord){
//                PayLoadLen = LoadDayData(&GsmTxBuff[100],&GsmTxBuff[200],NoOfRecords);
            }
            else if(HeaderByte > 2){
                PayLoadLen = PreparePacketise(HeaderByte,&GsmTxBuff[100], &GsmTxBuff[200]);
                NoOfRecords = 1;
            }
            if(NoOfRecords == 0){                                               // no more record to send
                HandlerState = CheckForComFlag;
                ConnectionFlag = CLEAR;
                break;
            }
            else{
                MQTT_TxParameters.ActualPayloadlen = PayLoadLen;
                HandlerState = CheckPayloadResponse;
            }        

        case CheckPayloadResponse:
            SendDataToServer(&MQTT_TxParameters, &Mqtt_Returns);        
            if(Mqtt_Returns.Response == SUCCESS){               
                if(HeaderByte == C_PeriodicRecord){
                    RecordReturn = AckBlock(&PerRecStruct);                     // For Filling Point 
                    NoOfRecords = GetStoredData(&PerRecStruct,&GsmTxBuff[200]);
                    if(NoOfRecords){
                        HandlerState  = LoadPayload;
                    }
                    else{
                        HandlerState  = CheckForComFlag;
                    }
                    break;
                        
                }
//                else if(HeaderByte == C_DayRecord){
//                    RecordReturn = AckBlock(&DayRecStruct);                     // For Filling Point 
//                    NoOfRecords = GetStoredData(&DayRecStruct,&GsmTxBuff[200]);
//                    if(NoOfRecords){
//                        HandlerState  = LoadPayload;
//                    }
//                    else{
//                        HandlerState  = CheckForComFlag;
//                    }
//                    break;
//                }
                else if(HeaderByte > 1) {
                    if(HeaderByte == C_OperationalStatus){
                        SendModeOfOperationFlag = CLEAR;
                        HandlerState  = CheckForComFlag;
                        break;
                    }
                    else if(HeaderByte == C_HealthStatus){
                        SendHealthStatusToServerFlag = CLEAR;
                        HandlerState  = CheckForComFlag;
                        break;
                    }
                    else{
                        RecordReturn = AckBlock(&AlarmErrorServerfailRespRecStruct);                     // For Filling Point 
                        HandlerState  = CheckForComFlag;
                        break;
                    }
                }         
            }
            else if(Mqtt_Returns.Response == C_DataReceived){
                HandlerState =  SetPropertyForReplyGeneration;
                break;
            }
            else if(Mqtt_Returns.Response == C_TimeOutOccured){
                HandlerState = EndUpCommunication;
                break;                
            }
            else{
                break;
            }

        case SetPropertyForImport:
            MQTT_SubParameters.NeedForSubscription = 0;//NewSubscription;           // For new subscription the topic set 1 or set 0
            MQTT_TxParameters.BlockSubScrb = CLEAR;
            HandlerState = RcvDatafromserver; 

        case RcvDatafromserver:
            GetDataFromServer(&MQTT_SubParameters, &Mqtt_Returns);        
            if(Mqtt_Returns.Response == C_DataReceived){
//                if(SystemMode == C_EmergencyMode){
//                    HandlerState = CheckForComFlag;
//                    AlarmsON[2] = Bit_Set(AlarmsON[2],2);
//                    AlAlarmON  = 1;
//                    SendAlarmStatusFlag = SET;
//                }
//                else {
//                HandlerState = SetPropertyForReplyGeneration;
//                }
               if(!SubscriptionDone){
                    HandlerState = NeedForSubscription;
                    SubscriptionFlag[SubscriptionIndex - 1] = SET;
                    break;
               }
               else{
                   HandlerState = SetPropertyForReplyGeneration;
               }
            }
            else if(Mqtt_Returns.Response == SubscriptionSuccessfully){
                if(!SubscriptionDone){
                    HandlerState = NeedForSubscription;
                    SubscriptionFlag[SubscriptionIndex - 1] = SET;
                    //NewSubscription = 0;
                }
                else{
                    HandlerState = CheckForComFlag;
                }
                break;
            }
            else if(Mqtt_Returns.Response == C_TimeOutOccured){
//                if(!SubscriptionDone){
//                    if(SubscriptionFlag[SubscriptionIndex - 1]){
//                        HandlerState = NeedForSubscription;
//                        break;
//                     }
//                }
//                else{
                HandlerState     = EndUpCommunication;
                break;
//                }
            }
            else{
                if(!SubscriptionDone){
                    if(++SubTimeout > 60){
//                        HandlerState     = EndUpCommunication;
                        HandlerState = NeedForSubscription;
                        SubscriptionFlag[SubscriptionIndex - 1] = SET;
                        break;
                    }
//                    if(SubscriptionFlag[SubscriptionIndex - 1] == 1){
//                        HandlerState = NeedForSubscription;
//                    }
                }
                else{
                    HandlerState = CheckForComFlag;
                }
                break;
            }

        case SetPropertyForReplyGeneration:
            GetMeATopicPub(3);
//            MQTT_TxParameters.TopicTOPublish = &PublishTopic[0];
            MQTT_TxParameters.BlockSubScrb = 2;
            PayLoadLen = AnalyseTheData(&Mqtt_Returns);                         // Analyse the data from server and create the response
            if(PayLoadLen > 2){                                                 // valid msg
                MQTT_TxParameters.ActualPayloadlen = PayLoadLen; 
                HandlerState = CheckReplyResponse;
            }
            else{
//                if(!SubscriptionDone){
//                    HandlerState = SetPropertyForImport;
//                }
//                else{
                HandlerState = CheckForComFlag;
//                }
                break;
            }

        case CheckReplyResponse:
            SendDataToServer(&MQTT_TxParameters, &Mqtt_Returns);
            if(Mqtt_Returns.Response == SUCCESS){               
//                if(!SubscriptionDone){
//                    HandlerState = SetPropertyForImport;
//                }
//                else{
                HandlerState = CheckForComFlag;
//                }
                break;
            }           
            else if(Mqtt_Returns.Response == C_TimeOutOccured){
                HandlerState = EndUpCommunication;
            }
            else{  break;}                                                      

        case EndUpCommunication:
            ReInItMQTTStack();
            Response = 1;                                                        // Close TCP
            break;

        default:
            break;
//
    }
    if(Mqtt_Returns.Response >= 199){
        Response = 100;                                                         // modem reinit
    }
    else { /* do nothing */ }
    
    return Response;        
}
/* End of HandleMQTTCommunication() */


/* Function PreparePacketise() -  Prepare the Export Packetization for MQTT */
UINT16 PreparePacketise(BYTE HB, BYTE *DestinationBuffer, BYTE *SourceBuffer)
{
	UINT16 PayloadLen = 0;
    UINT16 T16;
    UINT32 T32;
    
    switch(HB){
        case C_AlarmRecord:
            DestinationBuffer[0] = 18;                                          // Message identifier
            Serialize32BitMSB(&DestinationBuffer[1], UnitID);                   // Unit ID 32 bit
            memcpy(&DestinationBuffer[5],&SourceBuffer[4],2);                   // sequence id
            memcpy(&T32,&SourceBuffer[0],4);
            Serialize32BitMSB(&DestinationBuffer[7], T32);                      // Date & time
            DestinationBuffer[11] = 1;                                          // number of alarms
            if((SourceBuffer[6] == AlarmSet)||(SourceBuffer[6] == ServerAlarmSet)){
                DestinationBuffer[12] = 1;                                      // Alarm/Error SET
            }
            else{
                DestinationBuffer[12] = 0;                                      // Alarm/Error RESET
            }
            memcpy(&DestinationBuffer[13],&SourceBuffer[7],2);
            PayloadLen = 15;
            T16 = PocketiseEventSnapshot(&SourceBuffer[9],&DestinationBuffer[15]);
            PayloadLen += T16;
            T16 = CalcCRC(DestinationBuffer,PayloadLen);
            Serialize16BitMSB(&DestinationBuffer[PayloadLen],T16);
            PayloadLen += 2;
            break;
            
        case C_OutputStatus:
            DestinationBuffer[0] = 16;                                          // Message identifier
            Serialize32BitMSB(&DestinationBuffer[1], UnitID);                   // Unit ID 32 bit
            memcpy(&DestinationBuffer[5],&SourceBuffer[4],2);                   // sequence id
            memcpy(&T32,&SourceBuffer[0],4);
            Serialize32BitMSB(&DestinationBuffer[7], T32);                      // Date & time
            DestinationBuffer[11] = 1;                                          // number of alarms
            if((SourceBuffer[6] == OutPutSet)||(SourceBuffer[6] == ServerOutPutSet)){
                DestinationBuffer[12] = 1;                                      // Alarm/Error SET
            }
            else{
                DestinationBuffer[12] = 0;                                      // Alarm/Error RESET
            }
            DestinationBuffer[13] = SourceBuffer[8];
            PayloadLen = 14;
            PayloadLen += PocketiseEventSnapshot(&SourceBuffer[9],&DestinationBuffer[14]);
            T16 = CalcCRC(DestinationBuffer,PayloadLen);
            Serialize16BitMSB(&DestinationBuffer[PayloadLen],T16);
            PayloadLen += 2;
            break;
            
            
            
        case C_HealthStatus:
            PayloadLen = CreateHealthReport(DestinationBuffer);
            break;
            
        case C_OperationalStatus:
            DestinationBuffer[0] = 0x13;                                             // RTU Status
            Serialize32BitMSB(&DestinationBuffer[1], UnitID); 
            Serialize16BitMSB(&DestinationBuffer[5], RTUStatusChangeSeqId);
            Serialize32BitMSB(&DestinationBuffer[7], RTUStatusChangeDateTime);
            DestinationBuffer[11] = PrevOperationalStatus;
            Serialize16BitMSB(&DestinationBuffer[12], CalcCRC(DestinationBuffer,12));
            
            PayloadLen = 14;
            break;   
            
    }
	return PayloadLen;
}
/* End Function PreparePacketise() */

/* Function PocketiseEventSnapshot() - Creates the user defined snapshot of variables to be captured */
UINT16 PocketiseEventSnapshot(BYTE *SourcePtr,BYTE *DestPtr)
{	BYTE i, j, *Ptr8,k;
    UINT16 RetVal = 0;
	if(SnapshotDef[0]){															// Analog Parameters
		i = 0;
		do{
			if(Bit_test(SnapshotDef[0], i)){									// Analog Channel was included
				CreateCriticalParamSnap(DestPtr, i);                            // packs Sensor id & metric id
                DestPtr   += 6;
                memcpy(DestPtr,SourcePtr,4);                                    // packs analog values
				SourcePtr += 4;
                DestPtr   += 4;
                RetVal    += 10;
			}
		}while(++i < 8);
	}
	if(SnapshotDef[1]){															// Flow Parameters
		i = 0;
		do{
			if(Bit_test(SnapshotDef[1], i)){									// Digital Channel was included
				CreateCriticalParamSnap(DestPtr, (i+8));                        // packs Sensor id & metric id
                DestPtr += 6;
                memcpy(DestPtr,SourcePtr,12);                                   // packs digital values
				SourcePtr += 12;
                DestPtr   += 12;
                RetVal    += 18;
			}
		}while(++i < 8);
	}
	i = 2;k = 0;																		// RS485 Parameters
	do{
		j = 0;
		do{
			if(Bit_test(SnapshotDef[i], j)){									// Selected RS485 Parameter
                CreateCriticalParamSnap(DestPtr, (((i * 8) + j) + 16));     // packs Sensor id & metric id
                DestPtr   += 6;
                RetVal    += 6;
                if ((RSMetric[k] == 0)||(RSMetric[k] == 0xFFFF))break;      // End of metrics
                else{
                    if(RSMetric[k] == 2){                                   // RF,TF
                        memcpy(DestPtr,SourcePtr,8);                        // packs digital values
                        SourcePtr += 8;
                        DestPtr   += 8;
                        RetVal    += 8;
                    }
                    else if(RSMetric[k] == 13){                             // POWER
                        memcpy(DestPtr,SourcePtr,48);                       // packs digital values
                        SourcePtr += 48;
                        RetVal    += 48;
                        DestPtr   += 48;
                    }
                    else if((RSMetric[k] == 8) || (RSMetric[k] == 16)){     // 16 BIT flag
                        memcpy(DestPtr,SourcePtr,2);                        // packs digital values
                        SourcePtr += 2;
                        RetVal    += 2;
                        DestPtr   += 2;
                    }
                    else if((RSMetric[k] == 9) || (RSMetric[k] == 1)){      // 32 BIT flag
                        memcpy(DestPtr,SourcePtr,4);                        // packs digital values
                        SourcePtr += 4;
                        RetVal    += 4;
                        DestPtr   += 4;
                    }				
                    else if((RSMetric[k] > 15) && (RSMetric[k] < 21)){      // 16 bit flag
                        memcpy(DestPtr,SourcePtr,8);                        // packs digital values
                        SourcePtr += 8;
                        RetVal    += 8;
                        DestPtr   += 8;
                    }
                    else if(RSMetric[k] == 22){                             // 10 byte card id
                        memcpy(DestPtr,SourcePtr,10);                       // packs digital values
                        SourcePtr += 10;
                        RetVal    += 10;
                        DestPtr   += 10;
                    }
                    else if(RSMetric[k] == 23){                             // RF , TF(Double))
                        memcpy(DestPtr,SourcePtr,12);                       // packs digital values
                        SourcePtr += 12;
                        RetVal    += 12;
                        DestPtr   += 12;
                    }
                    else if(RSMetric[k] == 24){                             // TF Double 
                        memcpy(DestPtr,SourcePtr,8);                        // packs digital values
                        SourcePtr += 8;
                        RetVal    += 8;
                        DestPtr   += 8;
                    }
                    else{                                                   // float
                        memcpy(DestPtr,SourcePtr,4);                        // packs digital values
                        SourcePtr += 4;
                        RetVal    += 4;
                        DestPtr   += 4;
                    }
                }
                k++;
			}			
		}while(++j < 8);
	}while(++i < 8);
    return RetVal;
}
/* End Function PocketiseEventSnapshot() */


/* Function PrepareResponseForCommand() -  For the prepare the packetization for server command routine*/
BYTE PrepareResponseForCommand(BYTE *RawPtrBuf)
{
	BYTE CmdID, TotalParam, OutputID[8], i, T8, AlrmErrStat, PayloadLen, OperationMode = 0;
    UINT16_VAL ST16;
    float F32;
    AlarmCredit AlarmErrStruct;
    OutPutCredits OPCdts;
	AlrmErrStat = 0;
    
    ST16.byte.HB = RawPtrBuf[7];                                                // Command ID
    ST16.byte.LB = RawPtrBuf[8];
    CmdID = ST16.Val;
    ST16.byte.HB = RawPtrBuf[9];                                                // Total No Of Param
    ST16.byte.LB = RawPtrBuf[10];
    TotalParam = ST16.Val;
    i = 0; T8 = 11;
    do{
        ST16.byte.HB = RawPtrBuf[T8++];                                         // Output Param
        ST16.byte.LB = RawPtrBuf[T8++];
        if((!ST16.Val)||(ST16.Val > 7)) {
            LogAsyncData(ServerAlarmSet,50023);                            // Invalid Parameter
            AlrmErrStat = 1;
            break;
        }
        OutputID[i] = ST16.Val - 1;
    }while(++i < (TotalParam));
    if(!AlrmErrStat){ 
        if(CmdID == 0x01){
            ST16.byte.HB = RawPtrBuf[10];                                       // Total No Of Param
            ST16.byte.LB = RawPtrBuf[11];  
            OperationMode = ST16.Val;
            if(OperationMode == C_AutoMode){
                SystemMode = C_AutoMode;
                ServerModeSeqNum = Read_SeqNo;
            }
            else if(OperationMode == C_ServerMode){
                SystemMode = C_ServerMode;
                ServerModeSeqNum = Read_SeqNo;
            }
            else{
                LogAsyncData(ServerAlarmSet,50023);                            // Invalid Parameter 
            }
        }
        else if((CmdID == 0x02)||(CmdID == 0x03)){
            if(TotalParam < 9){
                if(CmdID == 0x02){                                              // Set the output
                    if(SystemMode == C_ServerMode){
                        i = 0;
                        do{
                            if(Bit_test(RemoteRelayCtrl,OutputID[i])){
                                Bit_Set(&Outputs,OutputID[i]);                  // sever op set
                                LogAsyncData(ServerOutPutSet,(OutputID[i] + 1));
                            }
                            else{
                                LogAsyncData(ServerAlarmSet,50024);            // Invalid Relay Operation
                            }
                        }while(++i < TotalParam);
                    }
                    else{
                        LogAsyncData(ServerAlarmSet,50026);                    // Could not execute due to mode
                    }
                }
                else if(CmdID == 0x03){                                         // Clear the Output
                    if(SystemMode == C_ServerMode){
                        i = 0;		
                        do{
                            if(Bit_test(RemoteRelayCtrl,OutputID[i])){          
                                Bit_Clear(&Outputs,OutputID[i]);                // server op reset
                                LogAsyncData(ServerOutPutReSet,(OutputID[i] + 1));
                            }
                            else{
                                LogAsyncData(ServerAlarmSet,50024);            // Invalid Relay Operation
                            }
                        }while(++i < TotalParam);
                    }
                    else{
                        LogAsyncData(ServerAlarmSet,50026);                    // Could not execute due to mode
                    }
                }
            }
            else {
                LogAsyncData(ServerAlarmSet,50023);                            // Invalid Parameter
            }
        }
        else {
            LogAsyncData(ServerAlarmSet,50025);                                // Invalid Server Cmd 
        }
    }
    return 0;
}
/* End Function PrepareResponseForCommand() */

/* Function  DisplayModemResText() - it is used to display the response return from the modem *       
 void DisplayModemResText()        
 {     
     BYTE *StringToDisp = 0, Buf[16], i ;
     
     PrtCmd(LineAddr[0]);
     i = CurStat;
     do{
         if(++i > 6)i = 0;
         if(Bit_test(ModemReturn.StatusFlags.Val,i)) {
             CurStat = i;
             break;
         }
     }while(i != CurStat);
     if(GSMEntryState == C_Open_Modem){
         switch(CurStat)
         {
             case 0:
                 StringToDisp = (BYTE*)" Modem is Fault ";
                 break;
             case 1:
                 StringToDisp = (BYTE*)"  SIM NOT FOUND ";
                 break;
             case 2:
                 StringToDisp = (BYTE*)"SIM NETWORK FAIL";
                 break;
             case 3:
                 StringToDisp = (BYTE*)"    CME ERROR   ";
                 break;
             case 4:
                 StringToDisp = (BYTE*)"   MODEM ERROR  ";
                 break;
             case 5:
                 StringToDisp = (BYTE*)"NETWORK REG FAIL";
                 break;
             case 6:
                 StringToDisp = (BYTE*)"NetworkSearching";
                 break;
             default:
                 break;                 
         }
     }
     else{
         switch(CurStat)
         {
             case 0:
                 StringToDisp = (BYTE*)" Modem is Fault ";
                 break;
             case 1:
                 StringToDisp = (BYTE*)" Connection Fail";
                 break;
             case 2:
                 StringToDisp = (BYTE*)"SIM NETWORK FAIL";
                 break;
             case 3:
                 StringToDisp = (BYTE*)" Clock Received ";
                 break;
             case 4:
                 StringToDisp = (BYTE*)"NetworkActivated";
                 break;
             case 5:
                 StringToDisp = (BYTE*)"NETWORK REG FAIL";
                 break;
             case 6:
                 StringToDisp = (BYTE*)"SIM REG Success";
                 break;
             default:
                 break;                 
         }      
     }     
     i = 0;
     do{
         Buf[i] = *StringToDisp++;
         PrtChr(Buf[i]);
     }while(++i < 16);     
 }
 * End Function  DisplayModemResText()*
 
 * Function DisplayMQTTResText() - Display the Mqtt status to the user screen *
 void DisplayMQTTResText()
{   
     BYTE *StringToDisp = 0, Buf[16], i ;
     
     PrtCmd(LineAddr[1]);
 
     switch(Mqtt_Returns.Response)
     {
         case 20:
             StringToDisp = (BYTE*)"ConnetSuccessful";
             break;
         case 21:
             StringToDisp = (BYTE*)"PubSuccessfully";
             break;
         case 22:
             StringToDisp = (BYTE*)"SubscribedMsage";
             break;
         case 23:
             StringToDisp = (BYTE*)"SubSuccessfully";
             break;
         case 199:
             StringToDisp = (BYTE*)"MqttError";
             break;
         case 200:
             StringToDisp = (BYTE*)"ConnectPktLenErr";
             break;
         case 201:
             StringToDisp = (BYTE*)"ConnectingError";
             break;
         case 202:
             StringToDisp = (BYTE*)"PubPktLenError";
             break;
         case 203:
             StringToDisp = (BYTE*)"SubPktLrnError";
             break;
         case 205:
             StringToDisp = (BYTE*)"InvalidCmdFrmSer";
             break;
         case 206:
             StringToDisp = (BYTE*)"ConnectionClose";
             break;
         case 250:
             StringToDisp = (BYTE*)"C_InvalidState";
         default:
             break;                 
     }    
     i = 0;
     do{
         Buf[i] = *StringToDisp++;
         PrtChr(Buf[i]);
     }while(++i < 16);          
     
 }   
 * End Function DisplayMQTTResText() */
 
  
 /* Function HandleCommunication - Handle the communication sequence */
 void HandleCommunication(void)
 {
        switch(ModemStatus1){
            case InitModemState:                                                // Power on the modem
                EnableUART();
                PowerWaitingState = 0;
                GSMResetCounter   = 0;
                SMSTimeOutFlag    = 0;
                ModemStatus1 = WaitForTheStatus1;
            case WaitForTheStatus1:                                             // waiting for power on
                if(PowerOnModem()){
                    PowerWaitingState = 0;
                    ModemStatus1 = ModemCommState;
                    GSMEntryState = C_Open_Modem;
                }
                else break;
            case ModemCommState:
                HandleModemCommunication();
                if((!GSMCommunicateFlag) && (!SMSFlag)){

                }
                else break;
            case PowerDown:                                                     // Disable the modem power when communication is done
                ComTime = TimeTakenForLastCom;
                TimeTakenForLastCom = CLEAR;
                GSMConnTime =  CLEAR;
                GPRSConnTime = CLEAR;
                DisableUART();
                ModemStatus1 = WaitForTheStatus2;
            case WaitForTheStatus2:
                if(PowerOFFModem()){
                    ModemStatus1 = InitModemState;
                    GSMEntryState = C_Open_Modem;
                }
                break;
            default:
                break;
        }     
 }
 /* End Function HandleCommunication() */
 
 /* Function Load_GPRSParam() - Load the gprs credential to load the gprs */
 void Load_GPRSParam()
 {
     BYTE i, j, ServPart[4];
     UINT16 T16, StAddr;
     
    GPRS_Credentials.UsrConfig.bits.DomainNameServer = CLEAR;
     
    if(Bit_test(SystemSettings,5)){
        T16 = 0x878;
    }
    else T16 = 0x874;
    ServPart[0] = Read_Ext_EEPB(T16++);
    ServPart[1] = Read_Ext_EEPB(T16++);
    ServPart[2] = Read_Ext_EEPB(T16++);
    ServPart[3] = Read_Ext_EEPB(T16++);
    
    sprintf((char*)OpenGprsCredential.ServerAddr, (C_Ch)"%d.%d.%d.%d", ServPart[0],ServPart[1],ServPart[2],ServPart[3]);
    
    if(Bit_test(SystemSettings,5)){
        T16 = 0x880;
    }
    else T16 = 0x87c;

    OpenGprsCredential.ServerPort = Read_Ext_EEPW(T16);
   
    T16 = 0x930;
    i = 0;
    do{
        OpenGprsCredential.AccessPointName[i] = Read_Ext_EEPB(T16++);
    }while(++i < 16);
    OpenGprsCredential.AccessPointName[15] = 0;
    
    i = 0; MaxPhNos = 0;
    do
    {
        j = 0; 
        StAddr = 0x890 +(i*16);        
        do{
            PhoneNo[i][j] = Read_Ext_EEPB(StAddr++);            
        }while(++j < 13);
        if((PhoneNo[i][0] == 0)||(PhoneNo[i][0] == 0x20)) break;
        MaxPhNos++;
        PhoneNo[i][13] = 0;
    }while(++i < 10);   
    
 }
 /* End Function Load_GPRSParam() */
 
/* Function LoadNISTServerParam() -  To Load the */ 
void LoadNISTServerParam(void)
 {
    GPRS_Credentials.UsrConfig.bits.DomainNameServer = 1;                   //nist time testing variable
    GPRS_Credentials.UsrConfig.bits.ServerTimeRequest = SET;
    GPRS_Credentials.TimeUpdateData = TimeTempBuffer;
    UpdateTimefromServer = SET;
    OpenGprsCredential.ServerAddr[0] = 't';
    OpenGprsCredential.ServerAddr[1] = 'i';
    OpenGprsCredential.ServerAddr[2] = 'm';
    OpenGprsCredential.ServerAddr[3] = 'e';
    OpenGprsCredential.ServerAddr[4] = '.';
    OpenGprsCredential.ServerAddr[5] = 'n';
    OpenGprsCredential.ServerAddr[6] = 'i';
    OpenGprsCredential.ServerAddr[7] = 's';
    OpenGprsCredential.ServerAddr[8] = 't';
    OpenGprsCredential.ServerAddr[9] = '.';
    OpenGprsCredential.ServerAddr[10] = 'g';
    OpenGprsCredential.ServerAddr[11] = 'o';
    OpenGprsCredential.ServerAddr[12] = 'v';
    OpenGprsCredential.ServerAddr[13] = 0;
    OpenGprsCredential.ServerPort = 13;   
}
/* End Function LoadNISTServerParam() */

/* Function UpdateTotalFlow() - Update the TF stored in the good record */
void UpdateTotalFlow(BYTE RecordRtrn)
{
    BYTE i, Cnt, j;
    UINT32 Address;
//    UINT32_VAL ST32;
    i       = 0;
    if(RecordRtrn){
        Cnt     = DigFlowCount + AnFlowCount;
        j       = Cnt;
        Address = TFRecStruct.SaveAddr;   
        if(Cnt){
            while(j){
                if(i < Cnt){
                    Address     += 4;                                               // Skip datatime
                    TF[i]        = Read_Ext_EEPDW(Address);                         // TF
                    Address     += 4;                                               
                    TFDec[i]     = Read_Ext_EEPDW(Address);                         // TFDEC
                    //Address     += 4;       
                }
                else{
                    TF[i]    = 0;
                    TFDec[i] = 0;
                }
                i++;
                j--;
            }
        }
        else{
            do{
                TF[i]    = 0;
                TFDec[i] = 0;
            }while(++i < 8);
        }
        TFRecStruct.SaveAddr += TFRecStruct.RecSize;
        if(TFRecStruct.SaveAddr >= TFRecStruct.EndAddr) TFRecStruct.SaveAddr = TFRecStruct.StartAddr;
    }
    else {
        do{
            TF[i]    = 0;
            TFDec[i] = 0;
        }while(++i < 8);
    }
}
/*End Function UpdateTotalFlow()*/

/* Function ModemDiag() - Sends and Receive the Data to/from modem */
void ModemDiag()
{
    BYTE Flag, Mode, Data[32], Index, i, UpdateDisplay;
    Index = 0; 
    EnableUART();
    
    PrevDate = 32;
    Delay_ms(1000);
    UpdateDisplay = 1;
    Data[0] = 'A';
    Data[1] = 'T';
    Data[2] = '+';
    Data[3] = 'C';
    Data[4] = 'T';
    Data[5] = 'Z';
    Data[6] = 'U';
    Data[7] = '=';
    Data[8] = '3';
    Data[9] = 32;
    i = 10;
    do{
        Data[i] = 'A';
        GPRS_Credentials.RcvDataBuffer[i] = 0;
    }while(++i < 32);
    Data[16] = Data[32] = 0;
    Mode = 1;
    Flag = 1;
    while(Flag){
        if(Mode){
            if(KeyIn){
                KeyIn = 0;
                if(KeyPressed == UpKey){
                    if(++Data[Index] > 126)Data[Index] = 126;
                    UpdateDisplay = 1;
                }
                else if(KeyPressed == DwnKey){
                    if(--Data[Index] < 32)Data[Index] = 32;
                    UpdateDisplay = 1;
                }
                else if(KeyPressed == PKey){
                    if(++Index >= 32)Index = 0;
                }
                else if(KeyPressed == DKey){
                    Flag = 0;
                }
                else if(KeyPressed == ExtDwnKey){
                    Data[Index] = 32;
                }
                else if(KeyPressed == ExtPKey){
//                    memcpy(&Data[16],&Data[17],15);
//                    memcpy(&Data[31],&Data[33],15);
//                    memcpy(&Data[46],&Data[49],15);
                    i = 0;
                    do{
                        if(Data[i] == 32){
                            break;
                        }
                    }while(++i < 32);
                    Data[i++] = '\r';
                    Data[i++] = '\n';
                    Data[i++] = 0;
                    while(1){
                        if(HalfASecondFlag){
                            HalfASecondFlag = 0;
                            if(PowerOnModem()){
                                break;
                            }
                        }
                    }
                    GPRS_Credentials.RcvCount = 0;
                    SendText_UART1_24Series(Data);
                    Delay_ms(1000);
                    Delay_ms(1000);
                    PrtCmd(0x80);
                    i = 0;
                    do{
                        PrtChr(GPRS_Credentials.RcvDataBuffer[i]);
                        if(i == 15)PrtCmd(0xc0);
                    }while(++i < 32);
                    Delay_ms(1000);
                    Delay_ms(1000);
                    Mode = 0;
                    Flag = CLEAR;
                    
                }
            }
            if(UpdateDisplay){
                UpdateDisplay = 0;
                PrtCmd(LineAddr[0]);
                i = 0; 
                do{
                    PrtChr(Data[i]);                    
                    if(i == 15) PrtCmd(LineAddr[1]);
                }while(++i < 32);
            }
        }
        else{
            if(KeyIn){
                KeyIn = 0;
                if(KeyPressed == ExtPKey){
                    Mode = 0;
                }
                else if(KeyPressed == DKey){
                    Flag = 0;
                } 
            }
            if(Refresh_1sFlag){
                Refresh_1sFlag = 0;
                PrtCmd(0x80);
                i = 0;
                do{
                    PrtChr(GPRS_Credentials.RcvDataBuffer[i]);
                    if(i == 15)PrtCmd(0xc0);
                }while(++i < 32);
            }
        }
    }
    GSMCommunicateFlag = 1;
}
/* END Function ModemDiag() */


///**/
//void RFID(void)
//{
//    BYTE Data;
//  RS485_Enable = 0;
//  Delay_ms(1000);
//  RS485_Enable = 1;
//  Delay_ms(1000);
//  RS485RcvCount = 0;
//  
//  
//  RS485RcvBuf[0] = (TModeReg << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  while(!(RS485RcvCount > 0));
//  RS485RcvBuf[0] = (0x8D );//<< 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  Delay_ms(200);// Tauto=1; f(Timer) = 6.78MHz/TPreScaler
//  RS485RcvCount = 0;
//  RS485RcvBuf[0] = (TPrescalerReg << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  while(!(RS485RcvCount > 0));
//  RS485RcvBuf[0] = (0x3E);// << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  Delay_ms(200);
//  RS485RcvCount = 0;
//  RS485RcvBuf[0] = (TReloadRegL << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  while(!(RS485RcvCount > 0));
//  RS485RcvBuf[0] = (30 );//<< 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  Delay_ms(200);
//  RS485RcvCount = 0;
//  RS485RcvBuf[0] = (TReloadRegH << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  while(!(RS485RcvCount > 0));
//  RS485RcvBuf[0] = 0;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  Delay_ms(200);
//  RS485RcvCount = 0;
//  RS485RcvBuf[0] = (TxAutoReg << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  while(!(RS485RcvCount > 0));
//  RS485RcvBuf[0] = (0x40);// << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  Delay_ms(200);
//  RS485RcvCount = 0;
//  RS485RcvBuf[0] = (ModeReg << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  while(!(RS485RcvCount > 0));
//  RS485RcvBuf[0] = (0x3D);// << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  Delay_ms(200);
//  
//  /*RS485RcvCount = 0;
//  RS485RcvBuf[0] = (TxControlReg << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  while(!(RS485RcvCount > 0));
//  RS485RcvBuf[0] = (0x03 << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  Delay_ms(200);
//  */RS485RcvCount = 0;
//  RS485RcvBuf[0] = ((TxControlReg << 1 ) & 0x7e) | 0x80;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  Delay_ms(200);
//  
//  while(!(RS485RcvCount > 0));
//  RS485RcvBuf[0] |= 0x03; 
//  Data = (RS485RcvBuf[0] );//<< 1 ) & 0x7e;
//  
//  RS485RcvCount = 0;
//  RS485RcvBuf[0] = (TxControlReg << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  while(!(RS485RcvCount > 0));
//  RS485RcvCount = 0;
//  RS485RcvBuf[0] = (Data );//<< 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  while(!(RS485RcvCount > 0));
//  
//  
//  //RS485RcvBuf[0] = (0x03 << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  
//  
//  
//  
//  
//  
//  
//  /**
//  writeToRegister(TPrescalerReg, 0x3E);  // TModeReg[3..0] + TPrescalerReg 
//  delay_ms(20); 
//  writeToRegister(TReloadRegL, 30); 
//  delay_ms(20); 
//  writeToRegister(TReloadRegH, 0); 
//  delay_ms(20); 
//  writeToRegister(TxAutoReg, 0x40);      // 100%ASK 
//  delay_ms(20); 
//  writeToRegister(ModeReg, 0x3D);        // CRC initial value 0x6363 
//  delay_ms(20); 
// //writeToRegister(TxControlReg, 0x82);      
//  delay_ms(20); 
// setBitMask(TxControlReg, 0x03);        // Turn antenna on. 
//    
//    */
//}


/* Function LogAsyncDatas() - Stores the async records *
void LogAsyncDatas(BYTE EventNature, BYTE *PTR, BYTE Length, BYTE MetricNumber, UINT16 EventNumber)
{
    BYTE Buffer[30];
    Serialize32Bit(Buffer,MakeDate32(&DateTime));
    Buffer[4] = EventNature;
    Serialize16Bit(&Buffer[5],EventNumber);
    Serialize16Bit(&Buffer[7],MetricNumber);
    memcpy(&Buffer[9], (BYTE *)&Value,Length);
    // Buffer ready to store, T16 has total length
    SaveRecord(C_AlarmRecord, &AlarmErrorServerfailRespRecStruct, &TFRecStruct, Buffer);        //Save the record in EEPROM
}
/* END Function LogAsyncDatas() */

#if (C_ApplicationSpecific == 1)

//BYTE PumpON,PrevPumpON , CheckPumpFeedback, CanRunPump, PumpBypass;
//UINT16 EEPVal[60], PumpCheckTimer[4];
//UINT16 V[3], Current[3], ETimer[5], PF, PumpRunHours[10], TFDaily[10];
//
//BYTE PumpRunMethod;
//
//BYTE CheckPumpTiming(UINT16 PumpStartTime, UINT16 PumpEndTime);


void UpdateDigital(void)
{
    if(Bit_test(Inputs,7))CheckPumpFeedback = CLEAR;
    else CheckPumpFeedback = SET;
    
}

void UpdateApplicationSpecificVariables(void)
{
//    V[0] = ;
//    V[1] = ;
//    V[2] = ;
//    
//    Current[0] = ;
//    Current[1] = ;
//    Current[2] = ;
//    
//    PF = ;
}


/* Function ServerModeLogic() - Pumps ON/OFF from server */
void ServerModeLogic(void)
{
	// Code here to switch on pumps from server
	
	// Power Parameters protection
	CheckPowerParameters();													// Check all power parameters
	if((Alarms[0] & 0b11000000) || (Alarms[2] & 0b00100000)){				// Over Voltage, Under Voltage, High Current
		PumpON = 0;
		return;
	}

	// Check for pump fail condition - Check and turn off respective pumps
	if(CheckPumpFeedback)CheckPumpFail();									// Application setting for checking feedback condition
	if(Bit_test(Alarms[1], 4))Bit_Clear(&PumpON, 0);							// Pump#1 Fail
	if(Bit_test(Alarms[1], 5))Bit_Clear(&PumpON, 1);							// Pump#2 Fail
	if(Bit_test(Alarms[1], 6))Bit_Clear(&PumpON, 2);							// Pump#3 Fail

}
/* End Function ServerModeLogic() */

/* Function ApplicationLogic() - Main application logic to switch ON/OFF pumps */
void ApplicationLogic(void)													// Auto Mode Logic
{
    UINT16 SumpLevel, i, Result, j, T8, tmp8 = 0;
    float F32;
	// Condition to determine if pumps can be run based on Sump Level
    F32 = Analog[0] * (float)100;
    SumpLevel = (UINT16)F32;
    
	if(SumpLevel < EEPVal[2])CanRunPump = 0;								// Sump Level low - swithc off any pump running
	else{
		if(!CanRunPump){													// Can run pump again?
			if(SumpLevel >= EEPVal[0])CanRunPump = 1;					// Hysteresis to avoid pump chatter
		}
	}
	if(!CanRunPump){														// Stop Pumps Now
		PumpON = 0;															// Stop All pumps
		return;																// Nothing else to do
	}
	
	// Power Parameters protection
	CheckPowerParameters();													// Check all power parameters
	if((Alarms[0] & 0b11000000) || (Alarms[2] & 0b00100000)){				// Over Voltage, Under Voltage, High Current
		PumpON = 0;
		return;
	}
	
	// Pump Start/Stop Logic
	if((PumpRunMethod == 0) || (PumpRunMethod == 2) || (PumpRunMethod == 3)){// 0:Start/Stop based on timing, 2:Timing + Run Hours, 3:Timing + Flow
		i = 0;
		do{
			Result = j = 0;
			do{																// Check all 4 time slots
				Result |= CheckPumpTiming(EEPVal[16 + (i * 8) + (j * 2)],EEPVal[17 + (i * 8) + (j * 2)]);	// Check if respective pump needs to be ON
			}while(++j < 4);
			if(Result)Bit_Set(&PumpON, i);
			else Bit_Clear(&PumpON, i);
		}while(++i < 3);
		// Cap on run hours
		if(PumpRunMethod == 2){
            if(PumpRunHours[i] > EEPVal[40 + i])Bit_Clear(&PumpON, i);
			//if(PumpRunHours[i] > PumpRunTimeDay[i])Bit_Clear(PumpON, i);
		}
		// Cap based on daily flow
		if(PumpRunMethod == 3){
            if(TFDaily[i] > EEPVal[45 + i])Bit_Clear(&PumpON, i);
			//if(TFDaily[i] > DailyFlow[i])Bit_Clear(PumpON, i);
		}
	}
	else if(PumpRunMethod == 1){											// Pump Run based on Run hours per day
		i = 0;
		do{																	// PumpRunHours should be reset every day midnight
			if(PumpRunHours[i] < EEPVal[40 + i])Bit_Set(&PumpON, i);		// PumpRunHours should be updated and stored when pump is running
			else Bit_Clear(&PumpON, i);
		}while(++i < 3);
	}
	
	// Check for pump fail condition - Check and turn off respective pumps
	if(CheckPumpFeedback)CheckPumpFail();									// Application setting for checking feedback condition
	if(Bit_test(Alarms[1], 4))Bit_Clear(&PumpON, 0);							// Pump#1 Fail
	if(Bit_test(Alarms[1], 5))Bit_Clear(&PumpON, 1);							// Pump#2 Fail
	if(Bit_test(Alarms[1], 6))Bit_Clear(&PumpON, 2);							// Pump#3 Fail
	
	// Check for Pump Bypass - Bypassed pumps will not be switch ON
	PumpON &= PumpBypass;
    
    
    // Mode of operation
    if(PrevOperationalStatus != PumpRunMethod){
        PrevOperationalStatus   = PumpRunMethod;
        RTUStatusChangeDateTime = MakeDate32(&DateTime);
        SendModeOfOperationFlag = SET; 
    }
    
    // 
    
    // Output Change
    T8  = PumpON ^ PrevPumpON;
    T8 &= 0x07;
    if(T8){
        PrevPumpON = PumpON;
        i = 0;
        do{
            if(Bit_test(T8,i)){
                if(Bit_test(PumpON , i)){
                    LogAsyncDatas(OutPutSet,&Analog[0],4,0,(i));
                }
                else{
                    LogAsyncDatas(OutPutReSet,&Analog[0],4,0,(i));
                }
            }
        }while(++i < 3);
    }
    
    // Alarms change
    
    i = 0;
    do{
        j = 0;
        do{
            if(Bit_test(Alarms[i],j) != Bit_test(PrevAlarms[i],j)){
                if(Bit_test(Alarms[i],j)){
                    LogAsyncDatas(AlarmSet,&tmp8,4,0,0);
                }
                else{
                    LogAsyncDatas(AlarmReSet,&tmp8,4,0,0);
                }
            }
        }while(++j < 8);
        PrevAlarms[i] = Alarms[i];
    }while(++i < 2);
    
    
    Outputs = PumpON;
}
/* End Function ApplicationLogic() */



/* Function CheckPumpFail() - Check if pump failed to start */
void CheckPumpFail(void)
{	BYTE i;
	i = 0;
	do{
		if(Bit_test(PumpON, i)){
			if(++PumpCheckTimer[i] > 30){
				PumpCheckTimer[i] = 90;
				if(Bit_test(Inputs, i)){									// Check Feedback
					Bit_Set(&Alarms[1], 4+i);
				}
			}
		}
		else{
			PumpCheckTimer[i] = 0;
		}
	}while(++i < 3);
}
/* End Function CheckPumpFail() */

/* Function CheckPowerParameters() - For Pump Protection */
void CheckPowerParameters(void)
{	UINT16 VMax, VMin;
	BYTE i;
	
	// Over Voltage
	if((V[0] > EEPVal[6]) || (V[1] > EEPVal[6]) || (V[2] > EEPVal[6])){
		if(++ETimer[0] > 2){
			ETimer[0] = 2;
			Bit_Set(&Alarms[0], 6);
		}
	}
	else{
		Bit_Clear(&Alarms[0], 6);
		ETimer[0] = 0;
	}
	
	// Under Voltage
	if((V[0] < EEPVal[7]) || (V[1] < EEPVal[7]) || (V[2] < EEPVal[7])){
		if(++ETimer[1] > 2){
			ETimer[1] = 2;
			Bit_Set(&Alarms[0], 7);
		}
	}
	else{
		Bit_Clear(&Alarms[0], 7);
		ETimer[1] = 0;
	}

	// Voltage Imbalance
	VMax = 0;
	VMin = 0xffff;
	i = 0;
	do{
		if(V[i] > VMax)VMax = V[i];
		if(V[i] < VMin)VMin = V[i];
	}while(++i < 3);
	if((VMax - VMin) > 500){												// 50V difference between phases
		if(++ETimer[2] > 2){
			ETimer[2] = 2;
			Bit_Set(&Alarms[1], 0);
		}
	}
	else{
		Bit_Clear(&Alarms[1], 0);
		ETimer[2] = 0;
	}
	
	// Current Imbalance
	VMax = 0;
	VMin = 0xffff;
	i = 0;
	do{
		if(Current[i] > VMax)VMax = Current[i];
		if(Current[i] < VMin)VMin = Current[i];
	}while(++i < 3);
	if((VMax - VMin) > 500){												// 5A difference between phases
		if(++ETimer[3] > 2){
			ETimer[3] = 2;
			Bit_Set(&Alarms[1], 1);
		}
	}
	else{
		Bit_Clear(&Alarms[1], 1);
		ETimer[3] = 0;
	}
	
	// Low PF
	if(PF < EEPVal[14]){
		if(++ETimer[4] > 2){
			ETimer[4] = 2;
			Bit_Set(&Alarms[1], 2);
		}
	}
	else{
		Bit_Set(&Alarms[1], 2);
		ETimer[4] = 0;
	}
	
	// Over Current for pumps - First find current allowed according to pumps run
	if(!Bit_test(&Alarms[2], 5)){											// Normal Current Condition
		i = VMax = 0;
		do{
			if(Bit_test(PumpON, i))VMax += EEPVal[8 + i];
		}while(++i < 3);
		if((Current[0] > VMax) || (Current[1] > VMax) || (Current[2] > VMax)){
			if(++ETimer[5] > 2){
				ETimer[5] = 2;
				Bit_Set(&Alarms[2], 5);
			}
		}
		else{
			Bit_Clear(&Alarms[2], 5);
			ETimer[5] = 0;
		}
	}
	else ETimer[5] = 0;
}
/* End Function CheckPowerParameters() */

/* Function CheckPumpTiming() - Checks to see if pump should be ON/OFF */
BYTE CheckPumpTiming(UINT16 PumpStartTime, UINT16 PumpEndTime)
{	UINT16 CTimeSt, CTimeEnd, CTime;
	BYTE Xh, Xl, AvLamp;
	AvLamp = 0;
	Xh = Make8(PumpStartTime, 1);											// Pump Start Hours
	Xl = Make8(PumpStartTime, 0);											// Pump Start Minutes
	CTimeSt = Xh;
	CTimeSt = CTimeSt * 60 + (UINT16)Xl;
	Xh = Make8(PumpEndTime, 1);												// Pump End Hours
	Xl = Make8(PumpEndTime, 0);												// Pump End Minutes
	CTimeEnd = Xh;
	CTimeEnd = CTimeEnd * 60 + (UINT16)Xl;
	CTime = DateTime.Hours;
	CTime = CTime * 60 + (UINT16)DateTime.Minutes;
	if(CTimeEnd > CTimeSt){
		if((CTime >= CTimeSt) && (CTime <= CTimeEnd))AvLamp = 1;
	}
	else{
		if((CTime >= CTimeSt) || (CTime <= CTimeEnd))AvLamp = 1;
	}
	return AvLamp;
}
/* End Function CheckPumpTiming() */


/* */
void ApplicationSpecificReadConstants(void)
{
    UINT16 i;
    i = 0;
    do{
        EEPVal[i] = Read_Ext_EEPW(i * 2);
    }while(++i < 60);
}
/* */

#endif


