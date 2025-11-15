#
# Generated Makefile - do not edit!
#
# Edit the Makefile in the project folder instead (../Makefile). Each target
# has a -pre and a -post target defined where you can add customized code.
#
# This makefile implements configuration specific macros and targets.


# Include project Makefile
ifeq "${IGNORE_LOCAL}" "TRUE"
# do not include local makefile. User is passing all local related variables already
else
include Makefile
# Include makefile containing local settings
ifeq "$(wildcard nbproject/Makefile-local-default.mk)" "nbproject/Makefile-local-default.mk"
include nbproject/Makefile-local-default.mk
endif
endif

# Environment
MKDIR=gnumkdir -p
RM=rm -f 
MV=mv 
CP=cp 

# Macros
CND_CONF=default
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
IMAGE_TYPE=debug
OUTPUT_SUFFIX=elf
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=${DISTDIR}/ICG_IO_CARD.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
else
IMAGE_TYPE=production
OUTPUT_SUFFIX=hex
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=${DISTDIR}/ICG_IO_CARD.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
endif

ifeq ($(COMPARE_BUILD), true)
COMPARISON_BUILD=-mafrlcsj
else
COMPARISON_BUILD=
endif

# Object Directory
OBJECTDIR=build/${CND_CONF}/${IMAGE_TYPE}

# Distribution Directory
DISTDIR=dist/${CND_CONF}/${IMAGE_TYPE}

# Source Files Quoted if spaced
SOURCEFILES_QUOTED_IF_SPACED=ADC-Driver/ADC.c Delay-Driver/Delay.c UART-Driver/SendData_UART1_24.c UART-Driver/SendData_UART2_24.c UART-Driver/SendText_UART1_24.c UART-Driver/SendText_UART2_24.c Utilities-Driver/BinaryStringsearch.c Utilities-Driver/Bit_Manipulation.c Utilities-Driver/Calculate_16Bit_CRC.c Utilities-Driver/DateCalculations.c Utilities-Driver/Packetizing_Routines.c Utilities-Driver/ParseTimefrom_NIST.c ICG100V2.c

# Object Files Quoted if spaced
OBJECTFILES_QUOTED_IF_SPACED=${OBJECTDIR}/ADC-Driver/ADC.o ${OBJECTDIR}/Delay-Driver/Delay.o ${OBJECTDIR}/UART-Driver/SendData_UART1_24.o ${OBJECTDIR}/UART-Driver/SendData_UART2_24.o ${OBJECTDIR}/UART-Driver/SendText_UART1_24.o ${OBJECTDIR}/UART-Driver/SendText_UART2_24.o ${OBJECTDIR}/Utilities-Driver/BinaryStringsearch.o ${OBJECTDIR}/Utilities-Driver/Bit_Manipulation.o ${OBJECTDIR}/Utilities-Driver/Calculate_16Bit_CRC.o ${OBJECTDIR}/Utilities-Driver/DateCalculations.o ${OBJECTDIR}/Utilities-Driver/Packetizing_Routines.o ${OBJECTDIR}/Utilities-Driver/ParseTimefrom_NIST.o ${OBJECTDIR}/ICG100V2.o
POSSIBLE_DEPFILES=${OBJECTDIR}/ADC-Driver/ADC.o.d ${OBJECTDIR}/Delay-Driver/Delay.o.d ${OBJECTDIR}/UART-Driver/SendData_UART1_24.o.d ${OBJECTDIR}/UART-Driver/SendData_UART2_24.o.d ${OBJECTDIR}/UART-Driver/SendText_UART1_24.o.d ${OBJECTDIR}/UART-Driver/SendText_UART2_24.o.d ${OBJECTDIR}/Utilities-Driver/BinaryStringsearch.o.d ${OBJECTDIR}/Utilities-Driver/Bit_Manipulation.o.d ${OBJECTDIR}/Utilities-Driver/Calculate_16Bit_CRC.o.d ${OBJECTDIR}/Utilities-Driver/DateCalculations.o.d ${OBJECTDIR}/Utilities-Driver/Packetizing_Routines.o.d ${OBJECTDIR}/Utilities-Driver/ParseTimefrom_NIST.o.d ${OBJECTDIR}/ICG100V2.o.d

# Object Files
OBJECTFILES=${OBJECTDIR}/ADC-Driver/ADC.o ${OBJECTDIR}/Delay-Driver/Delay.o ${OBJECTDIR}/UART-Driver/SendData_UART1_24.o ${OBJECTDIR}/UART-Driver/SendData_UART2_24.o ${OBJECTDIR}/UART-Driver/SendText_UART1_24.o ${OBJECTDIR}/UART-Driver/SendText_UART2_24.o ${OBJECTDIR}/Utilities-Driver/BinaryStringsearch.o ${OBJECTDIR}/Utilities-Driver/Bit_Manipulation.o ${OBJECTDIR}/Utilities-Driver/Calculate_16Bit_CRC.o ${OBJECTDIR}/Utilities-Driver/DateCalculations.o ${OBJECTDIR}/Utilities-Driver/Packetizing_Routines.o ${OBJECTDIR}/Utilities-Driver/ParseTimefrom_NIST.o ${OBJECTDIR}/ICG100V2.o

# Source Files
SOURCEFILES=ADC-Driver/ADC.c Delay-Driver/Delay.c UART-Driver/SendData_UART1_24.c UART-Driver/SendData_UART2_24.c UART-Driver/SendText_UART1_24.c UART-Driver/SendText_UART2_24.c Utilities-Driver/BinaryStringsearch.c Utilities-Driver/Bit_Manipulation.c Utilities-Driver/Calculate_16Bit_CRC.c Utilities-Driver/DateCalculations.c Utilities-Driver/Packetizing_Routines.c Utilities-Driver/ParseTimefrom_NIST.c ICG100V2.c



CFLAGS=
ASFLAGS=
LDLIBSOPTIONS=

############# Tool locations ##########################################
# If you copy a project from one host to another, the path where the  #
# compiler is installed may be different.                             #
# If you open this project with MPLAB X in the new host, this         #
# makefile will be regenerated and the paths will be corrected.       #
#######################################################################
# fixDeps replaces a bunch of sed/cat/printf statements that slow down the build
FIXDEPS=fixDeps

.build-conf:  ${BUILD_SUBPROJECTS}
ifneq ($(INFORMATION_MESSAGE), )
	@echo $(INFORMATION_MESSAGE)
endif
	${MAKE}  -f nbproject/Makefile-default.mk ${DISTDIR}/ICG_IO_CARD.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}

MP_PROCESSOR_OPTION=24FJ128GA308
MP_LINKER_FILE_OPTION=,--script=p24FJ128GA308.gld
# ------------------------------------------------------------------------------------
# Rules for buildStep: compile
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
${OBJECTDIR}/ADC-Driver/ADC.o: ADC-Driver/ADC.c  .generated_files/flags/default/bbfb39a999cc31a471a5808becd3565bb26310e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/ADC-Driver" 
	@${RM} ${OBJECTDIR}/ADC-Driver/ADC.o.d 
	@${RM} ${OBJECTDIR}/ADC-Driver/ADC.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ADC-Driver/ADC.c  -o ${OBJECTDIR}/ADC-Driver/ADC.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/ADC-Driver/ADC.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/Delay-Driver/Delay.o: Delay-Driver/Delay.c  .generated_files/flags/default/14dcef797ec108722b74813b5565035299b69792 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/Delay-Driver" 
	@${RM} ${OBJECTDIR}/Delay-Driver/Delay.o.d 
	@${RM} ${OBJECTDIR}/Delay-Driver/Delay.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  Delay-Driver/Delay.c  -o ${OBJECTDIR}/Delay-Driver/Delay.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Delay-Driver/Delay.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/UART-Driver/SendData_UART1_24.o: UART-Driver/SendData_UART1_24.c  .generated_files/flags/default/a311357aafc17535146c97e6b1158afd5a80f871 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/UART-Driver" 
	@${RM} ${OBJECTDIR}/UART-Driver/SendData_UART1_24.o.d 
	@${RM} ${OBJECTDIR}/UART-Driver/SendData_UART1_24.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  UART-Driver/SendData_UART1_24.c  -o ${OBJECTDIR}/UART-Driver/SendData_UART1_24.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/UART-Driver/SendData_UART1_24.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/UART-Driver/SendData_UART2_24.o: UART-Driver/SendData_UART2_24.c  .generated_files/flags/default/5ff0f2c121d29fc23f1c8494a6344e6e8586a6a0 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/UART-Driver" 
	@${RM} ${OBJECTDIR}/UART-Driver/SendData_UART2_24.o.d 
	@${RM} ${OBJECTDIR}/UART-Driver/SendData_UART2_24.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  UART-Driver/SendData_UART2_24.c  -o ${OBJECTDIR}/UART-Driver/SendData_UART2_24.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/UART-Driver/SendData_UART2_24.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/UART-Driver/SendText_UART1_24.o: UART-Driver/SendText_UART1_24.c  .generated_files/flags/default/e7c78909841b55e15ba9e1e8e0842163a31d61ee .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/UART-Driver" 
	@${RM} ${OBJECTDIR}/UART-Driver/SendText_UART1_24.o.d 
	@${RM} ${OBJECTDIR}/UART-Driver/SendText_UART1_24.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  UART-Driver/SendText_UART1_24.c  -o ${OBJECTDIR}/UART-Driver/SendText_UART1_24.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/UART-Driver/SendText_UART1_24.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/UART-Driver/SendText_UART2_24.o: UART-Driver/SendText_UART2_24.c  .generated_files/flags/default/6eee91bac91ba0710202f7666a370d5097613a17 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/UART-Driver" 
	@${RM} ${OBJECTDIR}/UART-Driver/SendText_UART2_24.o.d 
	@${RM} ${OBJECTDIR}/UART-Driver/SendText_UART2_24.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  UART-Driver/SendText_UART2_24.c  -o ${OBJECTDIR}/UART-Driver/SendText_UART2_24.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/UART-Driver/SendText_UART2_24.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/Utilities-Driver/BinaryStringsearch.o: Utilities-Driver/BinaryStringsearch.c  .generated_files/flags/default/cfa613f491095b5f2475315a48598cfebf823ae8 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/Utilities-Driver" 
	@${RM} ${OBJECTDIR}/Utilities-Driver/BinaryStringsearch.o.d 
	@${RM} ${OBJECTDIR}/Utilities-Driver/BinaryStringsearch.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  Utilities-Driver/BinaryStringsearch.c  -o ${OBJECTDIR}/Utilities-Driver/BinaryStringsearch.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Utilities-Driver/BinaryStringsearch.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/Utilities-Driver/Bit_Manipulation.o: Utilities-Driver/Bit_Manipulation.c  .generated_files/flags/default/c20d8c120b3381887f86870d3d9ab27b544dea1f .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/Utilities-Driver" 
	@${RM} ${OBJECTDIR}/Utilities-Driver/Bit_Manipulation.o.d 
	@${RM} ${OBJECTDIR}/Utilities-Driver/Bit_Manipulation.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  Utilities-Driver/Bit_Manipulation.c  -o ${OBJECTDIR}/Utilities-Driver/Bit_Manipulation.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Utilities-Driver/Bit_Manipulation.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/Utilities-Driver/Calculate_16Bit_CRC.o: Utilities-Driver/Calculate_16Bit_CRC.c  .generated_files/flags/default/bdb18be646255a86bafb553657aff28eeb46224a .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/Utilities-Driver" 
	@${RM} ${OBJECTDIR}/Utilities-Driver/Calculate_16Bit_CRC.o.d 
	@${RM} ${OBJECTDIR}/Utilities-Driver/Calculate_16Bit_CRC.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  Utilities-Driver/Calculate_16Bit_CRC.c  -o ${OBJECTDIR}/Utilities-Driver/Calculate_16Bit_CRC.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Utilities-Driver/Calculate_16Bit_CRC.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/Utilities-Driver/DateCalculations.o: Utilities-Driver/DateCalculations.c  .generated_files/flags/default/d10209746bf1859d51ea132eecd6c7f1e232430c .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/Utilities-Driver" 
	@${RM} ${OBJECTDIR}/Utilities-Driver/DateCalculations.o.d 
	@${RM} ${OBJECTDIR}/Utilities-Driver/DateCalculations.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  Utilities-Driver/DateCalculations.c  -o ${OBJECTDIR}/Utilities-Driver/DateCalculations.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Utilities-Driver/DateCalculations.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/Utilities-Driver/Packetizing_Routines.o: Utilities-Driver/Packetizing_Routines.c  .generated_files/flags/default/4da7856b1f5153b16592ecf45e4a45f9527d5cf0 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/Utilities-Driver" 
	@${RM} ${OBJECTDIR}/Utilities-Driver/Packetizing_Routines.o.d 
	@${RM} ${OBJECTDIR}/Utilities-Driver/Packetizing_Routines.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  Utilities-Driver/Packetizing_Routines.c  -o ${OBJECTDIR}/Utilities-Driver/Packetizing_Routines.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Utilities-Driver/Packetizing_Routines.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/Utilities-Driver/ParseTimefrom_NIST.o: Utilities-Driver/ParseTimefrom_NIST.c  .generated_files/flags/default/ec4fb378b4a2aa332704158d6138e88c22277de1 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/Utilities-Driver" 
	@${RM} ${OBJECTDIR}/Utilities-Driver/ParseTimefrom_NIST.o.d 
	@${RM} ${OBJECTDIR}/Utilities-Driver/ParseTimefrom_NIST.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  Utilities-Driver/ParseTimefrom_NIST.c  -o ${OBJECTDIR}/Utilities-Driver/ParseTimefrom_NIST.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Utilities-Driver/ParseTimefrom_NIST.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/ICG100V2.o: ICG100V2.c  .generated_files/flags/default/edd4acfd10edf9e0e1e72174f12c29316ef8f0e6 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/ICG100V2.o.d 
	@${RM} ${OBJECTDIR}/ICG100V2.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ICG100V2.c  -o ${OBJECTDIR}/ICG100V2.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/ICG100V2.o.d"      -g -D__DEBUG   -mno-eds-warn  -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
else
${OBJECTDIR}/ADC-Driver/ADC.o: ADC-Driver/ADC.c  .generated_files/flags/default/e82fce906d468b85112d044aacbb1dc2aa042916 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/ADC-Driver" 
	@${RM} ${OBJECTDIR}/ADC-Driver/ADC.o.d 
	@${RM} ${OBJECTDIR}/ADC-Driver/ADC.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ADC-Driver/ADC.c  -o ${OBJECTDIR}/ADC-Driver/ADC.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/ADC-Driver/ADC.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/Delay-Driver/Delay.o: Delay-Driver/Delay.c  .generated_files/flags/default/ce537ea3d4e09d755499e9b2a4253db2f316d4f8 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/Delay-Driver" 
	@${RM} ${OBJECTDIR}/Delay-Driver/Delay.o.d 
	@${RM} ${OBJECTDIR}/Delay-Driver/Delay.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  Delay-Driver/Delay.c  -o ${OBJECTDIR}/Delay-Driver/Delay.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Delay-Driver/Delay.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/UART-Driver/SendData_UART1_24.o: UART-Driver/SendData_UART1_24.c  .generated_files/flags/default/436069bab6e1c13c55c1d33650705032d56e4209 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/UART-Driver" 
	@${RM} ${OBJECTDIR}/UART-Driver/SendData_UART1_24.o.d 
	@${RM} ${OBJECTDIR}/UART-Driver/SendData_UART1_24.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  UART-Driver/SendData_UART1_24.c  -o ${OBJECTDIR}/UART-Driver/SendData_UART1_24.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/UART-Driver/SendData_UART1_24.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/UART-Driver/SendData_UART2_24.o: UART-Driver/SendData_UART2_24.c  .generated_files/flags/default/25b4ded0b2af486d1b9a64b5d10d4b33975d872d .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/UART-Driver" 
	@${RM} ${OBJECTDIR}/UART-Driver/SendData_UART2_24.o.d 
	@${RM} ${OBJECTDIR}/UART-Driver/SendData_UART2_24.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  UART-Driver/SendData_UART2_24.c  -o ${OBJECTDIR}/UART-Driver/SendData_UART2_24.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/UART-Driver/SendData_UART2_24.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/UART-Driver/SendText_UART1_24.o: UART-Driver/SendText_UART1_24.c  .generated_files/flags/default/e44f0ba91d0881fa90bf5d92371b3de900b4231c .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/UART-Driver" 
	@${RM} ${OBJECTDIR}/UART-Driver/SendText_UART1_24.o.d 
	@${RM} ${OBJECTDIR}/UART-Driver/SendText_UART1_24.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  UART-Driver/SendText_UART1_24.c  -o ${OBJECTDIR}/UART-Driver/SendText_UART1_24.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/UART-Driver/SendText_UART1_24.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/UART-Driver/SendText_UART2_24.o: UART-Driver/SendText_UART2_24.c  .generated_files/flags/default/59397c45feca13bffe560bc275d20cac32863304 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/UART-Driver" 
	@${RM} ${OBJECTDIR}/UART-Driver/SendText_UART2_24.o.d 
	@${RM} ${OBJECTDIR}/UART-Driver/SendText_UART2_24.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  UART-Driver/SendText_UART2_24.c  -o ${OBJECTDIR}/UART-Driver/SendText_UART2_24.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/UART-Driver/SendText_UART2_24.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/Utilities-Driver/BinaryStringsearch.o: Utilities-Driver/BinaryStringsearch.c  .generated_files/flags/default/cb52309480c9680cced9582479ad7cbff1ad9d8d .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/Utilities-Driver" 
	@${RM} ${OBJECTDIR}/Utilities-Driver/BinaryStringsearch.o.d 
	@${RM} ${OBJECTDIR}/Utilities-Driver/BinaryStringsearch.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  Utilities-Driver/BinaryStringsearch.c  -o ${OBJECTDIR}/Utilities-Driver/BinaryStringsearch.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Utilities-Driver/BinaryStringsearch.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/Utilities-Driver/Bit_Manipulation.o: Utilities-Driver/Bit_Manipulation.c  .generated_files/flags/default/fa23ced6bedb6d1adbac6ffc6a1301228fa2aac3 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/Utilities-Driver" 
	@${RM} ${OBJECTDIR}/Utilities-Driver/Bit_Manipulation.o.d 
	@${RM} ${OBJECTDIR}/Utilities-Driver/Bit_Manipulation.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  Utilities-Driver/Bit_Manipulation.c  -o ${OBJECTDIR}/Utilities-Driver/Bit_Manipulation.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Utilities-Driver/Bit_Manipulation.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/Utilities-Driver/Calculate_16Bit_CRC.o: Utilities-Driver/Calculate_16Bit_CRC.c  .generated_files/flags/default/35cf8cb74750382f79b32dea54ce2d663cbb9f26 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/Utilities-Driver" 
	@${RM} ${OBJECTDIR}/Utilities-Driver/Calculate_16Bit_CRC.o.d 
	@${RM} ${OBJECTDIR}/Utilities-Driver/Calculate_16Bit_CRC.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  Utilities-Driver/Calculate_16Bit_CRC.c  -o ${OBJECTDIR}/Utilities-Driver/Calculate_16Bit_CRC.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Utilities-Driver/Calculate_16Bit_CRC.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/Utilities-Driver/DateCalculations.o: Utilities-Driver/DateCalculations.c  .generated_files/flags/default/d198d9997c19e0b39e77a99c0c18e17f9bd069a3 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/Utilities-Driver" 
	@${RM} ${OBJECTDIR}/Utilities-Driver/DateCalculations.o.d 
	@${RM} ${OBJECTDIR}/Utilities-Driver/DateCalculations.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  Utilities-Driver/DateCalculations.c  -o ${OBJECTDIR}/Utilities-Driver/DateCalculations.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Utilities-Driver/DateCalculations.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/Utilities-Driver/Packetizing_Routines.o: Utilities-Driver/Packetizing_Routines.c  .generated_files/flags/default/c98cd9eb0cd1d5f2590c16bc0d1e624136b935f .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/Utilities-Driver" 
	@${RM} ${OBJECTDIR}/Utilities-Driver/Packetizing_Routines.o.d 
	@${RM} ${OBJECTDIR}/Utilities-Driver/Packetizing_Routines.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  Utilities-Driver/Packetizing_Routines.c  -o ${OBJECTDIR}/Utilities-Driver/Packetizing_Routines.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Utilities-Driver/Packetizing_Routines.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/Utilities-Driver/ParseTimefrom_NIST.o: Utilities-Driver/ParseTimefrom_NIST.c  .generated_files/flags/default/d8c07669dbe8b198e0b337cdd487b48ab9ffc074 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/Utilities-Driver" 
	@${RM} ${OBJECTDIR}/Utilities-Driver/ParseTimefrom_NIST.o.d 
	@${RM} ${OBJECTDIR}/Utilities-Driver/ParseTimefrom_NIST.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  Utilities-Driver/ParseTimefrom_NIST.c  -o ${OBJECTDIR}/Utilities-Driver/ParseTimefrom_NIST.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Utilities-Driver/ParseTimefrom_NIST.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
${OBJECTDIR}/ICG100V2.o: ICG100V2.c  .generated_files/flags/default/b222b63081f6339100568a38f7651279b3e8e937 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/ICG100V2.o.d 
	@${RM} ${OBJECTDIR}/ICG100V2.o 
	${MP_CC} $(MP_EXTRA_CC_PRE)  ICG100V2.c  -o ${OBJECTDIR}/ICG100V2.o  -c -mcpu=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/ICG100V2.o.d"      -mno-eds-warn  -g -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -fno-short-double -mlarge-code -O0 -msmart-io=1 -Wall -msfr-warn=off   
	
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: assemble
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: assemblePreproc
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: link
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
${DISTDIR}/ICG_IO_CARD.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk    
	@${MKDIR} ${DISTDIR} 
	${MP_CC} $(MP_EXTRA_LD_PRE)  -o ${DISTDIR}/ICG_IO_CARD.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}  ${OBJECTFILES_QUOTED_IF_SPACED}      -mcpu=$(MP_PROCESSOR_OPTION)        -D__DEBUG=__DEBUG   -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)   -mreserve=data@0x800:0x81B -mreserve=data@0x81C:0x81D -mreserve=data@0x81E:0x81F -mreserve=data@0x820:0x821 -mreserve=data@0x822:0x823 -mreserve=data@0x824:0x827 -mreserve=data@0x82A:0x84F   -Wl,--local-stack,,--defsym=__MPLAB_BUILD=1,--defsym=__MPLAB_DEBUG=1,--defsym=__DEBUG=1,-D__DEBUG=__DEBUG,,$(MP_LINKER_FILE_OPTION),--stack=16,--check-sections,--data-init,--pack-data,--handles,--isr,--no-gc-sections,--fill-upper=0,--stackguard=16,--no-force-link,--smart-io,-Map="${DISTDIR}/${PROJECTNAME}.${IMAGE_TYPE}.map",--report-mem,--memorysummary,${DISTDIR}/memoryfile.xml$(MP_EXTRA_LD_POST)  
	
else
${DISTDIR}/ICG_IO_CARD.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk   
	@${MKDIR} ${DISTDIR} 
	${MP_CC} $(MP_EXTRA_LD_PRE)  -o ${DISTDIR}/ICG_IO_CARD.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX}  ${OBJECTFILES_QUOTED_IF_SPACED}      -mcpu=$(MP_PROCESSOR_OPTION)        -omf=elf -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -Wl,--local-stack,,--defsym=__MPLAB_BUILD=1,$(MP_LINKER_FILE_OPTION),--stack=16,--check-sections,--data-init,--pack-data,--handles,--isr,--no-gc-sections,--fill-upper=0,--stackguard=16,--no-force-link,--smart-io,-Map="${DISTDIR}/${PROJECTNAME}.${IMAGE_TYPE}.map",--report-mem,--memorysummary,${DISTDIR}/memoryfile.xml$(MP_EXTRA_LD_POST)  
	${MP_CC_DIR}\\xc16-bin2hex ${DISTDIR}/ICG_IO_CARD.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX} -a  -omf=elf   
	
endif


# Subprojects
.build-subprojects:


# Subprojects
.clean-subprojects:

# Clean Targets
.clean-conf: ${CLEAN_SUBPROJECTS}
	${RM} -r ${OBJECTDIR}
	${RM} -r ${DISTDIR}

# Enable dependency checking
.dep.inc: .depcheck-impl

DEPFILES=$(wildcard ${POSSIBLE_DEPFILES})
ifneq (${DEPFILES},)
include ${DEPFILES}
endif
