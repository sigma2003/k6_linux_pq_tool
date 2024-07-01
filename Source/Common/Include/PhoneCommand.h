/*
 * SPDX-FileCopyrightText: 2023 Unisoc (Shanghai) Technologies Co., Ltd
 * SPDX-License-Identifier: LicenseRef-Unisoc-General-1.0
 *
 * Copyright 2023 Unisoc (Shanghai) Technologies Co., Ltd.
 * Licensed under the Unisoc General Software License, version 1.0 (the License);
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 * https://www.unisoc.com/en_us/license/UNISOC_GENERAL_LICENSE_V1.0-EN_US
 * Software distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
 * See the Unisoc General Software License, version 1.0 for more details.
 */
#ifndef _PHONECOMMAND_H_2B41BCAA_1B96_409C_A2F5_ED05EF4ABDD5_
#define _PHONECOMMAND_H_2B41BCAA_1B96_409C_A2F5_ED05EF4ABDD5_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "global_err.h"
#include "cellular_def.h"
#include "ICommChannel.h"
#include "phdef.h"
#include "IDevMonitor.h"
#include "callback_def.h"


///
#ifdef __cplusplus
    #ifdef PHONECOMMAND_EXPORTS
        #define SP_EXPORT extern "C" __declspec (dllexport)
    #else
        #define SP_EXPORT extern "C" __declspec (dllimport)
    #endif
    #else
    #ifdef PHONECOMMAND_EXPORTS
        #define SP_EXPORT __declspec (dllexport)
    #else
        #define SP_EXPORT __declspec (dllimport)
    #endif
#endif



//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

///
/// Endian Settings
///
typedef enum
{
    SP_AUTO_ENDIAN    = 0,
    SP_BIG_ENDIAN,
    SP_LITTLE_ENDIAN

} SP_ENDIAN_TYPE;

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///
/// Create & Release phone object
/// @param pLogUtil -  [I] Pointer to ISpLog object, refer to <ISpLogExport.h> 
///
SP_EXPORT SP_HANDLE SP_API SP_CreatePhone (LPVOID pLogUtil);
SP_EXPORT void      SP_API SP_ReleasePhone(SP_HANDLE hDiagPhone);


///
/// Monitor
///
SP_EXPORT void SP_API SP_AddMonitr(SP_HANDLE hDiagPhone, IDevMonitor* lpMonitor);

typedef void  (__stdcall *SPCB_OnDevChange)(INT nEvent, LPCVOID lpData, LPCVOID lpUser);
typedef BOOL  (__stdcall *SPCB_OnDevAssert)(DUT_ASSERT_STATE eState, LPCVOID lpData, LPCVOID lpUser);

SP_EXPORT void SP_API SP_SetDevChangeCallBack(SP_HANDLE hDiagPhone, SPCB_OnDevChange cb, LPCVOID lpUserData);
SP_EXPORT void SP_API SP_SetDevAssertCallBack(SP_HANDLE hDiagPhone, SPCB_OnDevAssert cb, LPCVOID lpUserData);


///
/// Property
///
typedef enum
{
    ///
    /// Command Timeout, unit: ms
    /// Example:
    ///      DWORD dwTimeOut = 3000; 
    ///      SetProperty(SP_ATTR_TIMEOUT, 0, (DWORD) dwTimeOut);
    ///      GetProperty(SP_ATTR_TIMEOUT, 0, (DWORD)&dwTimeOut);
    ///
    SP_ATTR_TIMEOUT         = 1,

    ///
    /// Endian Setting (refer to: ENDIAN_TYPE)
    /// Example:
    ///      DWORD dwLowEndian = ENDIAN_LITTLE; 
    ///      SetProperty(SP_ATTR_ENDIAN, 0, (DWORD) dwLowEndian);
    ///      GetProperty(SP_ATTR_ENDIAN, 0, (DWORD)&dwLowEndian);
    ///
    SP_ATTR_ENDIAN          = 2,

    ///
    /// Magic Number of phase check. (refer to 'phdef.h')
    /// Example:
    ///      DWORD dwMagicNum = SP09_SPPH_MAGIC_NUMBER; 
    ///      SetProperty(SP_ATTR_MAGIC_NUMBER, 0, (DWORD) dwMagicNum);
    ///      GetProperty(SP_ATTR_MAGIC_NUMBER, 0, (DWORD)&dwMagicNum);
    ///
    SP_ATTR_MAGIC_NUMBER    = 3,  

    ///
    /// 
    ///
    SP_ATTR_USB_ENUMMODE    = 4,

    ///
    /// Save *.logel file to replay by ArmLogel.exe
    ///
    SP_ATTR_LOGEL_FILE      = 5,

    ///
    /// Device plugged in/out information
    ///
    SP_ATTR_DBT_INFO        = 6,


    ///
    ///
    ///
    SP_ATTR_SOCKET_SETTING  = 7,

    ///
    ///
    ///
    SP_ATTR_CONTAINER       = 8,


    ///
    SP_ATTR_MAX_PROPERTY

} SP_PHONE_PROPERTY;

//
typedef struct _tagSOCKET_SETTING
{
    BOOL  bConnect;
    CHAR  szIP[MAX_IP_ADDR_LEN];
    DWORD dwPort;

    STRUCT_INITIALIZE(_tagSOCKET_SETTING);

    BOOL operator == (const _tagSOCKET_SETTING& rhs)
    {
        if (this == &rhs)
        {
            return TRUE;
        }
        else
        {
            return !memcmp(this, &rhs, sizeof(*this));
        }
    };

} SOCKET_SETTING;

SP_EXPORT SPRESULT SP_API SP_SetProperty(SP_HANDLE hDiagPhone, INT iProperty, INT iFlag, LPCVOID lpValue);
SP_EXPORT SPRESULT SP_API SP_GetProperty(SP_HANDLE hDiagPhone, INT iProperty, INT iFlag, LPVOID  lpValue);

/// Endian Convert
SP_EXPORT uint8*   SP_API SP_Convert16(SP_HANDLE hDiagPhone, uint8* lpData, uint32 u32Size);
SP_EXPORT uint8*   SP_API SP_Convert32(SP_HANDLE hDiagPhone, uint8* lpData, uint32 u32Size);

/// 
/// Open & Close port 
/// @param  - [I] Pointer to CHANNEL_ATTRIBUTE structure
///
SP_EXPORT SPRESULT SP_API SP_BeginPhoneTest(SP_HANDLE hDiagPhone, PCCHANNEL_ATTRIBUTE lpArg);
SP_EXPORT void     SP_API SP_EndPhoneTest(SP_HANDLE hDiagPhone);

SP_EXPORT uint32   SP_API SP_GetUsbPort(SP_HANDLE hDiagPhone);
SP_EXPORT BOOL     SP_API SP_Opend(SP_HANDLE hDiagPhone);

/// 
///
SP_EXPORT SPRESULT SP_API SP_AssertUE(SP_HANDLE hDiagPhone);

///
/// Send & Read RAW data [Synchronously read]
/// @param lpData         - [I] Pointer to the buffer that contains the RAW data to send
/// @param u32BytesToSend - [I] Specifies the size in bytes to send
/// @param lpBuff         - [O] Pointer to the buffer that receives the RAW data read
/// @param u32BytesToRead - [I] Specifies the size in bytes to read
/// @param u32TimeOut     - [I] Specifies the timeout in ms to read
/// 
SP_EXPORT uint32   SP_API SP_Write(SP_HANDLE hDiagPhone, LPCVOID lpData, uint32 u32BytesToSend);
SP_EXPORT uint32   SP_API SP_Read (SP_HANDLE hDiagPhone, LPVOID  lpBuff, uint32 u32BytesToRead, uint32 u32TimeOut);

/// Send command and receive response package by DIAG protocol
/// @param u8SendType     - [I] Command type
/// @param u8SendSubType  - [I] Command sub type
/// @param lpSendBuf      - [I] Pointer to the buffer that contains data to send
/// @param u32BytesToSend - [I] Specifies the size in bytes to send
/// @param u8RecvType     - [I] Type of response package
/// @param u8RecvSubType  - [I] Sub type of response package
/// @param lpBuff         - [O] Pointer to the buffer that receives data
/// @param u32BufSize     - [I] Specifies the size in bytes to read
/// @param lpu32RecvBytes - [O] Pointer to the variable that receives the number of bytes read
/// @param u32TimeOut     - [I] Specifies the timeout in ms to read
SP_EXPORT SPRESULT SP_API SP_SendAndRecvDiagPackage(
     SP_HANDLE hDiagPhone,
     uint8 u8SendType, uint8 u8SendSubType, const void* lpSendBuf, uint32 u32BytesToSend,
     uint8 u8RecvType, uint8 u8RecvSubType, void* lpBuff, uint32 u32BufSize, uint32* lpu32RecvBytes,
     uint32 u32TimeOut
     );
     
/// 
/// Send AT Command
/// @param lpszAT           - [I] AT command string
/// @param bWantReply       - [I] true: has response  false: no response
/// @param lpBuff           - [O] Pointer to the buffer that receives the response string
/// @param u32BufSize       - [I] Specifies the bytes of 'lpBuff' buffer
/// @param lpu32RecvBytes   - [O] Pointer to the variable that receives the number of bytes read
/// @param u32TimeOut       - [I] Timeout in milliseconds.
/// 
SP_EXPORT SPRESULT SP_API SP_SendATCommand(
    SP_HANDLE hDiagPhone, 
    LPCSTR  lpszAT, 
    BOOL    bWantReply, 
    LPVOID lpBuff, uint32 u32BufSize, uint32* lpu32RecvBytes, 
    uint32 u32TimeOut
    );

/// 
/// Send AT Command, special for simlock 
/// @param lpszAT           - [I] AT command string
/// @param bWantReply       - [I] true: has response  false: no response
/// @param lpBuff           - [O] Pointer to the buffer that receives the response string
/// @param u32BufSize       - [I] Specifies the bytes of 'lpBuff' buffer
/// @param lpu32RecvBytes   - [O] Pointer to the variable that receives the number of bytes read
/// @param u32TimeOut       - [I] Timeout in milliseconds.
/// 
SP_EXPORT SPRESULT SP_API SP_SendATCommand2(
	SP_HANDLE hDiagPhone, 
	LPCSTR  lpszAT, 
	BOOL    bWantReply, 
	LPVOID lpBuff, uint32 u32BufSize, uint32* lpu32RecvBytes, 
	uint32 u32TimeOut
	);
/// Set fixed search channel to speed up signal synchronization
/// This function is only available for XXX post mode (Signal mode)
///
/// @param eMode        - [I] Specifies module like Cellular(GSM/WCDMA/TD/LTE) or WCN(WIFI/BT/GPS)
/// @param eBand        - [I] Specifies the band 
/// @param nArfcn       - [I] Specifies the broadcast channel to set up.
/// 
SP_EXPORT SPRESULT SP_API SP_SetCampParam(SP_HANDLE hDiagPhone, SP_MODE_INFO eMode, SP_BAND_INFO eBand, int nArfcn);


///
typedef enum
{      
    RM_INTERNAL_POWEROFF_MODE       =   -3,         // Internal Use Only, NOT for customer
    RM_INTERNAL_DEEPSLEEP_MODE      =   -2,         // Internal Use Only, NOT for customer
    RM_INVALID_MODE                 =   -1,
    RM_NORMAL_MODE                  = 0x00,

    /// 1st GSM 
    RM_CALIBRATION_MODE             = 0x01,         /// 1st GSM CAL   [GSM ONLY & TD+GSM DUAL MODE]
    RM_CALIBR_POST_MODE             = 0x05,         /// 1st GSM POST  [GSM ONLY & TD+GSM DUAL MODE]

    /// TD
    RM_TD_CALIBRATION_MODE          = 0x07,         /// TD CAL          
    RM_TD_CALIBR_POST_MODE          = 0x08,         /// TD POST  

    ///
    RM_CALIBR_NV_ACCESS_MODE        = 0x0A,

    /// WCDMA
    RM_WCDMA_CALIBRATION_MODE       = 0x0B,         /// WCDMA CAL
    RM_WCDMA_CALIBR_POST_MODE       = 0x0C,         /// WCDMA POST

    /// 2nd GSM 
    /// 20180322 @JXP We have no such products now, Replaced by RM_CALIBRATION_MODE or RM_CALIBR_POST_MODE mode
#ifdef __SUPPORT_DUAL_GSM__
    RM_WCDMA_GSM_CALIBR_CAL_MODE    = 0x0E,         /// 2nd GSM CAL   [WCDMA+GSM DUAL MODE]
    RM_WCDMA_GSM_CALIBR_POST_MODE   = 0x0F,         /// 2nd GSM POST  [WCDMA+GSM DUAL MODE]
#endif

    /// LTE
    RM_LTE_CALIBRATION_MODE         = 0x10,         /// TDD/FDD LTE CAL
    RM_LTE_CALIBR_POST_MODE         = 0x11,         /// TDD/FDD LTE POST

	///C2K
	RM_C2K_CALIBRATION_MODE         = 0x12,         /// C2K CAL
	RM_C2K_CALIBR_POST_MODE         = 0x13,         /// C2K POST

    /// MISC 
    RM_AUTOTEST_MODE                = 0x15,         /// BBAT [MMI]
    RM_AP_CALIBRATION_MODE			= 0x16,         /// AP, CP is shut down

	//Uboot Security Boot
	RM_UBOOT_CALIBRATION_MODE       = 0x17,         ///UBoot Security

    //NR
    RM_NR_CALIBRATION_MODE          = 0x18,
    RM_NR_CALIBR_POST_MODE          = 0x19,

	/// DMR
	RM_DMR_NONSIG_TEST_MOD			= 0x20,			///DMR NST 0x20
	RM_DMR_CALIBRATION_MOD			= 0x21,			///DMR CAL 0x21
	RM_DMR_SIG_TEST_MOD				= 0x22,			///DMR SIGNAL 0x22



    RM_MAX_MODE                     = 0x7F

} RM_MODE_ENUM;

typedef struct  
{
	LPCWSTR      name;
	RM_MODE_ENUM mode;
}DUT_MODE;

#if _MSC_VER > 1000
static DUT_MODE M_DUT_MODE[] = 
{
	{L"Automatically",  RM_INVALID_MODE},

	{L"Normal Mode",  RM_NORMAL_MODE},

	{L"GSM Calibration",  RM_CALIBRATION_MODE},
	{L"GSM Signal", RM_CALIBR_POST_MODE},

	{L"WCDMA Calibration",  RM_WCDMA_CALIBRATION_MODE},
	{L"WCDMA Signal", RM_WCDMA_CALIBR_POST_MODE},

	{L"LTE Calibration",  RM_LTE_CALIBRATION_MODE},
	{L"LTE Signal", RM_LTE_CALIBR_POST_MODE},

	{L"C2K Calibration",  RM_C2K_CALIBRATION_MODE},
	{L"C2K Signal", RM_C2K_CALIBR_POST_MODE},

	{L"NR Calibration",  RM_NR_CALIBRATION_MODE},
	{L"NR Signal", RM_NR_CALIBR_POST_MODE},

	{L"TD Calibration",  RM_TD_CALIBRATION_MODE},
	{L"TD Signal", RM_TD_CALIBR_POST_MODE},

#ifdef __SUPPORT_DUAL_GSM__
	{L"2nd GSM Calibration",  RM_WCDMA_GSM_CALIBR_CAL_MODE},
	{L"2nd GSM Signal", RM_WCDMA_GSM_CALIBR_POST_MODE},
#endif

	{L"BBAT", RM_AUTOTEST_MODE},

	{L"AP", RM_AP_CALIBRATION_MODE},

	{L"DMR NST", RM_DMR_NONSIG_TEST_MOD},
	{L"DMR Calibration", RM_DMR_CALIBRATION_MOD},
	{L"DMR Signal", RM_DMR_SIG_TEST_MOD},
	{L"Program Key", RM_UBOOT_CALIBRATION_MODE}
};
#endif

#define  MAX_DUT_MODE (sizeof(M_DUT_MODE)/sizeof(DUT_MODE))

///
/// Mode Operation
/// @param bUsbDevice      - [I] TRUE: USB, FALSE: UART
/// @param nExpPort        - [I] Specifies the target USB port, -1: no target port.  
///                              Available when bUsbDevice is TRUE
/// @param eMode           - [I] Specifies the phone mode 
/// @param hMonitorEvent   - [I] Specifies the event created by invoker to receives the notification that the operation result.
///                              If NULL, API will not return until DUT is under the specified mode successfully
/// @param u32TimeOut      - [I] Timeout in ms. If 0, means infinite. 
///                              If hMonitorEvent is NULL, timeout should not be 0.
///
SP_EXPORT SPRESULT SP_API SP_EnterModeProcess(
    SP_HANDLE hDiagPhone, 
    BOOL bUsbDevice, 
    int nExpPort, 
    RM_MODE_ENUM eMode, 
    HANDLE hMonitorEvent, 
    uint32 u32TimeOut
    );

SP_EXPORT void SP_API SP_StopModeProcess(SP_HANDLE hDiagPhone);

///
/// DeepSleep & PowerOff mode
/// Once the DUT is under DeepSleep or PowerOff mode, DIAG commands will not be responded anymore, then 
/// the only way to continue to communicate is rebooting.
///
SP_EXPORT SPRESULT SP_API SP_DeepSleep(SP_HANDLE hDiagPhone);
SP_EXPORT SPRESULT SP_API SP_PowerOff( SP_HANDLE hDiagPhone);

SP_EXPORT SPRESULT SP_API SP_RestartPhone(SP_HANDLE hDiagPhone);

///
/// Read software version information
/// @param eType      - [I] 0: CP software version   1: AP software version
/// @param lpBuff     - [O] Pointer to the buffer that receives the version string
/// @param u32BufSize - [I] Specifies the size of 'lpBuff' in bytes.
///
typedef enum
{
    CP = 0,
    AP = 1
} PC_SWVER_TYPE;    
SP_EXPORT SPRESULT SP_API SP_GetSWVer(SP_HANDLE hDiagPhone, PC_SWVER_TYPE eType, void* lpBuff, uint32 u32BufSize);


///
/// Get UID
SP_EXPORT SPRESULT SP_API SP_GetUID(SP_HANDLE hDiagPhone, uint8 UID[20]);
/// LotID_waferID_坐标X_坐标
SP_EXPORT SPRESULT SP_API SP_GetUID_V2(SP_HANDLE hDiagPhone, LPVOID lpBuff, UINT32 u32BufLen);

///NBD
//////////////////////////////////////////////////////////////////////////
SP_EXPORT SPRESULT SP_API SP_NBDCheckEfuse(SP_HANDLE hDiagPhone,  void *lpModel, uint32 u32ModelLen, void *lpRecvBuff, uint32 u32RecvBuffLen);
SP_EXPORT SPRESULT SP_API SP_NBDReadUID(SP_HANDLE hDiagPhone, LPBYTE lpSendKey, uint32 ulSendKeyLen, UINT *UidBitLen, LPBYTE lpRecvUidBuffer, uint32 ulRecvLen, uint32 *ulUidBufLen);
SP_EXPORT SPRESULT SP_API SP_NBDWriteEfuse(SP_HANDLE hDiagPhone,  void *lpBuff, uint32 ulBuffLen);

///
/// Enable/Disable ARM trace output 
/// @param bEnable - [I] TRUE: Enable / FALSE: Disable
///
SP_EXPORT SPRESULT SP_API SP_EnableArmLog(SP_HANDLE hDiagPhone, BOOL bEnable);

//////////////////////////////////////////////////////////////////////////
// Keyboard: virtual key code
#define SCI_VK_0            		('0')
#define SCI_VK_1            		('1')
#define SCI_VK_2            		('2')
#define SCI_VK_3            		('3')
#define SCI_VK_4            		('4')
#define SCI_VK_5            		('5')
#define SCI_VK_6            		('6')
#define SCI_VK_7            		('7')
#define SCI_VK_8           		    ('8')
#define SCI_VK_9            		('9')
#define SCI_VK_STAR        		    ('*')
#define SCI_VK_POUND      	    	('#')

#define SCI_VK_CALL       		    (0x01)
// If a key is used as both SCI_VK_POWER and SCI_VK_CANCEL, only use SCI_VK_POWER
#define SCI_VK_POWER     		    (0x02)   
#define SCI_VK_CANCEL    		    (0x03)    
#define SCI_VK_UP           		(0x04)
#define SCI_VK_DOWN      		    (0x05)
#define SCI_VK_LEFT        		    (0x06)
#define SCI_VK_RIGHT       		    (0x07)
#define SCI_VK_MENU_SELECT  	    (0x08)
#define SCI_VK_MENU_CANCEL  	    (0x09)
#define SCI_VK_SIDE_UP      	    (0x0A)
#define SCI_VK_SIDE_DOWN    	    (0x0B)
#define SCI_VK_OK           	    (0x0C)
#define SCI_VK_WEB          	    (0x0D)
#define SCI_VK_CAMERA       	    (0x0E)
///
/// Keyboard press
/// @param u32KeyCode - [I] Specifies the keyboard code which is defined below
///
SP_EXPORT SPRESULT SP_API SP_PressKeyboard(SP_HANDLE hDiagPhone, uint32 u32KeyCode);

///
/// Vibrate on/off 
/// @param bOn - TRUE: on  FALSE: off
///
SP_EXPORT SPRESULT SP_API SP_VibrateOn(SP_HANDLE hDiagPhone, BOOL bOn);

///
/// LED on/off 
/// @param bOn - TRUE: on  FALSE: off
///
SP_EXPORT SPRESULT SP_API SP_LedOn(SP_HANDLE hDiagPhone, BOOL bOn);

///
/// Get voltage
/// @param lpu32mV  - [O] Return the voltage, unit is mV
///
SP_EXPORT SPRESULT SP_API SP_GetVoltage(SP_HANDLE hDiagPhone, uint32* lpu32mV);


///
/// R/W Register 
/// @param eMode      - [I]   BYTE/WORD/DWORD access mode
/// @param u32RegAddr - [I]   Specifies the start address to R/W
/// @param u32Count   - [I]   Specifies the count of register values to R/W, not in bytes
/// @param lpData     - [I/O] Pointer to the buffer that receives/contains the register values
///
typedef enum
{
    PC_BYTE_ACCESS	= 0,		
    PC_WORD_ACCESS, 		
    PC_DWORD_ACCESS	

} PC_ACCESS_MODE_E;

SP_EXPORT SPRESULT SP_API SP_LoadRegister(SP_HANDLE hDiagPhone, PC_ACCESS_MODE_E eMode, uint32 u32RegAddr, uint32 u32Count, LPVOID  lpData);
SP_EXPORT SPRESULT SP_API SP_SaveRegister(SP_HANDLE hDiagPhone, PC_ACCESS_MODE_E eMode, uint32 u32RegAddr, uint32 u32Count, LPCVOID lpData);

//////////////////////////////////////////////////////////////////////////
/// Product data access structure 
#define FNAMASK_RW_IMEI1                (0x01)      /// BIT0
#define FNAMASK_RW_IMEI2                (0x02)      /// BIT1
#define FNAMASK_RW_BTADDR               (0x04)      /// BIT2
#define FNAMASK_RW_IMEI3                (0x10)      /// BIT4
#define FNAMASK_RW_IMEI4                (0x20)      /// BIT5
#define FNAMASK_RW_WIFIADDR             (0x40)      /// BIT6

#define MAX_IMEI_STR_LENGTH             (16)        /// IMEI string length 
#define MAX_IMEI_NV_LENGTH              ( 8)        /// IMEI NV size
#define MAX_BT_ADDR_NV_LENGTH           ( 6)        /// Blue-tooth address NV size
#define MAX_BT_ADDR_STR_LENGTH          (13)        /// Blue-tooth address string length
#define MAX_WIFI_ADDR_NV_LENGTH         ( 6)        /// WIFI MAC address NV size
#define MAX_WIFI_ADDR_STR_LENGTH        (13)        /// WIFI MAC address string length

typedef struct 
{
    uint32  u32OperMask;
    uint8   szImei1   [MAX_IMEI_STR_LENGTH     ];
    uint8   szImei2   [MAX_IMEI_STR_LENGTH     ];
    uint8   szImei3   [MAX_IMEI_STR_LENGTH     ];
    uint8   szImei4   [MAX_IMEI_STR_LENGTH     ];
    uint8   szBTAddr  [MAX_BT_ADDR_STR_LENGTH  ];
    uint8   szWIFIAddr[MAX_WIFI_ADDR_STR_LENGTH]; 

} PC_PRODUCT_DATA, *LPPC_PRODUCT_DATA;
typedef const PC_PRODUCT_DATA* LPCPC_PRODUCT_DATA;

SP_EXPORT SPRESULT SP_API SP_LoadProductData(SP_HANDLE hDiagPhone, LPPC_PRODUCT_DATA  lpData, uint32 u32TimeOut);
SP_EXPORT SPRESULT SP_API SP_SaveProductData(SP_HANDLE hDiagPhone, LPCPC_PRODUCT_DATA lpData, uint32 u32TimeOut);


// Bug948780: R/W GEID(IMEI & MEID)
#define GEIDMASK_RW_IMEI1                (0x01)      /// BIT0
#define GEIDMASK_RW_IMEI2                (0x02)      /// BIT1
#define GEIDMASK_RW_MEID1                (0x04)      /// BIT2
#define GEIDMASK_RW_MEID2                (0x08)      /// BIT3
#define GEIDMASK_RW_IMEI3                (0x10)      /// BIT4
#define GEIDMASK_RW_IMEI4                (0x20)      /// BIT5
#define MAX_GEID_STR_LENGTH              ( 16 )      /// GEID string including NULL terminate character.
typedef struct _tagPC_GEID_T
{
    uint32 u32Mask;
    CHAR   IMEI1[MAX_GEID_STR_LENGTH];
    CHAR   IMEI2[MAX_GEID_STR_LENGTH];
    CHAR   IMEI3[MAX_GEID_STR_LENGTH];
    CHAR   IMEI4[MAX_GEID_STR_LENGTH];
    CHAR   MEID1[MAX_GEID_STR_LENGTH];
    CHAR   MEID2[MAX_GEID_STR_LENGTH];
    STRUCT_INITIALIZE(_tagPC_GEID_T);
} PC_GEID_T;
SP_EXPORT SPRESULT SP_API SP_LoadGEID(SP_HANDLE hDiagPhone, PC_GEID_T* lpGEID, uint32 u32TimeOut);
SP_EXPORT SPRESULT SP_API SP_SaveGEID(SP_HANDLE hDiagPhone, const PC_GEID_T* lpGEID, uint32 u32TimeOut);


///
/// R/W Product Info. Area [PhaseCheck]
/// Support SP05 & SP09 & SP15 structure which is defined in <phdef.h>
/// @param eMagic           - [I  ] Magic number defined in <phdef.h>
/// @param lpBuff           - [I/O] Pointer to the buffer that contains the data to write or receives the data to read 
/// @param u32BytesToRead   - [I  ] Specifies the bytes to read
/// @param u32BytesToWrite  - [I  ] Specifies the bytes to write
/// @param u32TimeOut       - [I  ] Timeout in milliseconds.
//
SP_EXPORT SPRESULT SP_API SP_LoadPhaseCheck(
    SP_HANDLE hDiagPhone, 
    SPPH_MAGIC eMagic, 
    LPVOID  lpBuff, 
    uint32 u32BytesToRead,  
    uint32 u32TimeOut
    );
SP_EXPORT SPRESULT SP_API SP_SavePhaseCheck(
    SP_HANDLE hDiagPhone, 
    SPPH_MAGIC eMagic, 
    LPCVOID lpBuff, 
    uint32 u32BytesToWrite, 
    uint32 u32TimeOut
    );

///
/// R/W customize of miscdata
/*
        0 - 4K              PhaseCheck
        4K - 8K             root recorder（是否root过）
        8K~8K+512Byte       Verified Boot功能
        512K~516K           ADC数据存储
        517K~517K+1K        保存pac的创建时间
        768K- 1024K         客户自定义区                   <-- R/W
    */
#define MISCDATA_CUSTOMER_OFFSET    (768*1024)
SP_EXPORT SPRESULT SP_API SP_LoadMiscData(
    SP_HANDLE hDiagPhone, 
    uint32    u32Offset,
    LPVOID    lpBuff, 
    uint32    u32BytesToRead,   // Maximize: 7.5KB
    uint32    u32TimeOut
    );
SP_EXPORT SPRESULT SP_API SP_SaveMiscData(
    SP_HANDLE hDiagPhone, 
    uint32    u32Offset,
    LPCVOID   lpBuff, 
    uint32    u32BytesToWrite,  // Maximize: 7.5KB
    uint32    u32TimeOut
    );

// Dump l_fixnv1
SP_EXPORT SPRESULT SP_API SP_fixnvDump(SP_HANDLE hDiagPhone, LPCWSTR lpszDumpFile);

// u32type: 1 - uboot; 2 - yLog(Including Kernel & Android(Engpc))
enum
{
    LOG_UBOOT = 1,
    LOG_YLOG  = 2
};
SP_EXPORT SPRESULT SP_API SP_apLogDump(SP_HANDLE hDiagPhone, uint32 u32type, LPCWSTR lpszDumpFile);

///only support tinno
SP_EXPORT SPRESULT SP_API SP_apGetFTMResult(SP_HANDLE hDiagPhone, LPVOID lpBuff, uint32 ulBuffLen);
SP_EXPORT SPRESULT SP_API SP_apGetCustomerVersion(SP_HANDLE hDiagPhone, LPVOID lpBuff, uint32 ulBuffLen);
SP_EXPORT SPRESULT SP_API SP_apGetInternalVersion(SP_HANDLE hDiagPhone, LPVOID lpBuff, uint32 ulBuffLen);


///
/// R/W SN (Serial Number)
/// @param eSN         - [I  ] SN number: 1 or 2
/// @param lpSN        - [I/O] Specifies the serial number string buffer.
///                            Version  |  MAX. SN length including '\0' 
///                            SP05    |     24
///                            SP09    |     24
///                            SP15    |     64
/// @param u32SNLength - [I  ] Specifies the SN length
//
typedef enum
{
    SN1 = 1,
    SN2 = 2

} SN_TYPE;

SP_EXPORT SPRESULT SP_API SP_LoadSN(SP_HANDLE hDiagPhone, SN_TYPE eSN, LPSTR  lpSN, uint32 u32SNLength);
SP_EXPORT SPRESULT SP_API SP_SaveSN(SP_HANDLE hDiagPhone, SN_TYPE eSN, LPCSTR lpSN, uint32 u32SNLength);

//read write nv
SP_EXPORT SPRESULT SP_API SP_ReadNV (SP_HANDLE hDiagPhone, uint16 u16NvID, LPVOID lpData, uint32 u32BytesToRead, uint32 *lpu32RecvLen);
SP_EXPORT SPRESULT SP_API SP_WriteNV(SP_HANDLE hDiagPhone, uint16 u16NvID, LPCVOID lpData, uint32 u32BytesToWrite);

///
/// BBAT Command (MMI CIT)
/// Contact with SPRD HW HQC team for detail information
/// Email: will.guo@spreadtrum.com/fatian.fu@spreadtrum.com
/// 
SP_EXPORT SPRESULT SP_API SP_AutoBBTest(
    SP_HANDLE hDiagPhone, 
    int     nCmd, 
    LPCVOID lpData, 
    uint32  u32BytesToWrite, 
    LPVOID  lpBuff, 
    uint32  u32BytesToRead, 
    uint32  u32TimeOut
);
// MMI FLAG
typedef struct  
{
    unsigned short uType; //00:whole phone test; 01:PCBA test; 02:BBAT test
    unsigned char uBuff[256]; //64*4
}PC_MMI_CIT_T, *LPPC_MMI_CIT_T;
SP_EXPORT SPRESULT SP_API SP_apReadMMI(SP_HANDLE hDiagPhone, PC_MMI_CIT_T* pMMICIT);
SP_EXPORT SPRESULT SP_API SP_apWriteMMI(SP_HANDLE hDiagPhone, const PC_MMI_CIT_T* pMMICIT);

SP_EXPORT SPRESULT SP_API SP_apSetBackLight(SP_HANDLE hDiagPhone, uint32 nTime);
SP_EXPORT SPRESULT SP_API SP_apSetPwrMode(SP_HANDLE hDiagPhone, uint32 nMode);
SP_EXPORT SPRESULT SP_API SP_apGetModuleInfo(SP_HANDLE hDiagPhone, LPSTR lpModule);
SP_EXPORT SPRESULT SP_API SP_apGetLCS(SP_HANDLE hDiagPhone, int32 *nRet);
SP_EXPORT SPRESULT SP_API SP_apSetRMA(SP_HANDLE hDiagPhone);
SP_EXPORT SPRESULT SP_API SP_apGetSocId(SP_HANDLE hDiagPhone, uint8* lpSocId,  uint32* nLen);

#if _MSC_VER > 1000
#pragma region FM_API
#endif
//////////////////////////////////////////////////////////////////////////
///
/// FM
///
typedef struct
{
    uint8	    result;		// Tune:	0: tune successful; 
                            //			1: tune failure;
                            // Seek:	0: seek out valid channel successful; 
                            //			1: seek out valid channel failure;
    uint8	    stereo;		// 0: Stereo; Other: Mono;
    uint16	      rssi;		// RSSI Value
    uint32	      freq;		// Frequency, Unit:KHz
    uint32	  powerind;	    // Power indicator
    uint32	freqoffset;	    // Frequency offset
    uint32	  pilotDet;	    // pilot_Det
    uint32	  nodaclpf;	    // No_Dac_lpf

} FM_SIGNAL_PARAM_T, *LPFM_SIGNAL_PARAM_T;

///
/// Open/Close FM
/// @param bOpen   - [I] TRUE: Open; FALSE: Close 
///
SP_EXPORT SPRESULT SP_API SP_fmOpen(SP_HANDLE hDiagPhone, BOOL bOpen);

/// 
/// Set volume
/// @param nVolume - [I] nVolume <= 0: Mute
///
SP_EXPORT SPRESULT SP_API SP_fmSetVolume(SP_HANDLE hDiagPhone, int nVolume);

/// 
/// Get tuning information
/// @param u32freq    - [I] Specifies the frequency to tune
/// @param lpInfo     - [O] Pointer to the structure receives the information
/// 
SP_EXPORT SPRESULT SP_API SP_fmGetTuneInfo(SP_HANDLE hDiagPhone, uint32 u32freq, LPFM_SIGNAL_PARAM_T lpInfo);

///
/// Seek channel
/// @param u32freq    - [I] Specifies the frequency to tune
/// @param bDirection - [I] TRUE : Backward   FALSE : Forward
///
SP_EXPORT SPRESULT SP_API SP_fmSeekChannel(SP_HANDLE hDiagPhone, uint32 u32freq, BOOL bDirection, LPFM_SIGNAL_PARAM_T lpInfo);

///
/// Load/Save FM register 
/// @param u32Addr    - [I]   Specifies the start address to R/W
/// @param u32Count   - [I]   Specifies the count of register values to R/W, not bytes
/// @param lpu32Data  - [I/O] Pointer to the buffer that receives/contains the register values
///
SP_EXPORT SPRESULT SP_API SP_fmLoadRegister(SP_HANDLE hDiagPhone, uint32 u32Addr, uint32 u32Count, uint32* lpu32Data);
SP_EXPORT SPRESULT SP_API SP_fmSaveRegister(SP_HANDLE hDiagPhone, uint32 u32Addr, uint32 u32Count, const uint32* lpu32Data);

#if _MSC_VER > 1000
#pragma endregion 
#endif

// ADC (CP)
typedef struct
{
    uint8   nChannel;  //  In
    uint16  adc;       // Out
    uint8   flag;      // Out
    uint8   nvoffset;  // Out
} PC_ADC_T, *LPPC_ADC_T;
SP_EXPORT SPRESULT SP_API SP_GetADC(SP_HANDLE hDiagPhone, LPPC_ADC_T pADC);

#if _MSC_VER > 1000
#pragma region AP_API
#endif
//////////////////////////////////////////////////////////////////////////
/// AP
///

///
/// ADC operation of AP side
///
/// Total count is 12 DWORD values.
/// adc[ 0]: Slope of AUX ADC, slope K = (adc_4.2V - adc_3.6V) / (4.2V - 3.6V)
///          adc[0] = K << 16 | P  (P = 10000)
/// adc[ 2]: AUX adc_4.2V << 16 | 4200mV
/// adc[ 3]: AUX adc_3.6V << 16 | 3600mV
/// adc[ 4]: FGU adc_4.2V << 16 | 4200mV
/// adc[ 5]: FGU adc_3.6V << 16 | 3600mV
/// adc[ 6]: 0mA adc_4.2V
/// adc[10]: If adc[10] = 0x02, it indicates that FGU should be calibrated.
/// adc[11]: Calibration flag:
///          BIT0(0x01): AUX ADC calibrated pass
///          BIT1(0x02): FGU ADC calibrated pass
#define MAX_AP_ADC_DATA_NUM       (12)
typedef enum
{
    AP_ADC_AUX          = 0,
    AP_ADC_LOAD         = 1,
    AP_ADC_SAVE         = 2,
    AP_ADC_FGU          = 3,
    AP_ADC_0mA          = 4,
    AP_ADC_CHECK_FGU    = 5,
    AP_ADC_FGU_VOLT     = 6,
    AP_ADC_FGU_CURR     = 7,
    AP_ADC_MAX
} AP_ADC_CMD;

///
/// AP_ADC_AUX: 
/// @ input[0]: Channel number, for example: 6
/// @output[0]: AUX ADC value 
///
/// AP_ADC_LOAD: 
/// @ input[X]: N/A   
/// @output[0-11]: Array to receives data read from DUT
///
/// AP_ADC_SAVE: 
/// @ input[0-11]: Array contains the data to save into DUT
/// @output[X]: N/A
///
/// AP_ADC_FGU: 
/// @ input[0]: Channel number, for example: 6
/// @output[0]: FGU ADC value 
/// 
/// AP_ADC_0mA: 
/// @ input[0]: Channel number, for example: 6
/// @output[0]: 0mA ADC value 
///
SP_EXPORT SPRESULT SP_API SP_apADC(SP_HANDLE hDiagPhone, int nCmd, const uint32 input[MAX_AP_ADC_DATA_NUM]/*IN*/, uint32 output[MAX_AP_ADC_DATA_NUM]/*OUT*/);


///
/// R/W AP file content
/// @param lpszApFileName     - [I  ] Specifies the path of AP file to R/W
/// @param lpData             - [I/O] Pointer to the buffer that receives/contains the file data
/// @param nNbrofBytesToRead  - [I  ] Specifies the data size in bytes to load
/// @param nNbrofBytesToWrite - [I  ] Specifies the data size in bytes to save
/// @param lpNbrOfBytesRead   - [O  ] If NULL == lpData or 0 == nNbrofBytesToRead, lpNbrOfBytesRead returns the file size.
///                                   Otherwise returns the actual data size in bytes loaded.
///
SP_EXPORT SPRESULT SP_API SP_apLoadFile(
    SP_HANDLE hDiagPhone, 
    LPCSTR lpszApFileName, 
    LPVOID lpData, 
    uint32 nNbrofBytesToRead, 
    uint32* lpNbrOfBytesRead, 
    uint32 ulTimeOut
    );
SP_EXPORT SPRESULT SP_API SP_apSaveFile(
    SP_HANDLE hDiagPhone, 
    LPCSTR lpszApFileName, 
    LPVOID lpData, 
    uint32 nNbrofBytesToWrite
    );


///
/// Support charge current test, can modify the current value.
/// @param lpCharge             - [I/O] Pointer to the buffer that contains command and receives 
///                                 battery current and charging current.
///
typedef enum
{
    CHARGE_OFF      = 0,
    CHARGE_ON       = 1,
    CHARGE_CURRENT  = 2,
    CHARGE_CURRENT_CHANGE = 3,
} CHARGE_COMMAND;
typedef struct  
{
    CHARGE_COMMAND cmd;
    long  charging_current;
    long  battery_current;
} PC_CHARGE_T;

SP_EXPORT SPRESULT SP_API SP_apChargeCmd(SP_HANDLE hDiagPhone, PC_CHARGE_T* lpCharge);

typedef struct _tagTSX_DATA
{
	unsigned int freq_error;
	unsigned int temperature; 

	STRUCT_INITIALIZE(_tagTSX_DATA);
} TSX_DATA;
SP_EXPORT SPRESULT SP_API SP_apSaveTsxData(SP_HANDLE hDiagPhone, const TSX_DATA* pTsxData);
SP_EXPORT SPRESULT SP_API SP_apLoadTsxData(SP_HANDLE hDiagPhone, TSX_DATA* pTsxData);

typedef struct _tagTSX_DATA_V2
{
	unsigned int freq_error;
	unsigned int tsxTemp; 
	unsigned int oscTemp; 

	STRUCT_INITIALIZE(_tagTSX_DATA_V2);
} TSX_DATA_V2;
SP_EXPORT SPRESULT SP_API SP_apSaveTsxDataV2(SP_HANDLE hDiagPhone, const TSX_DATA_V2* pTsxData);
SP_EXPORT SPRESULT SP_API SP_apLoadTsxDataV2(SP_HANDLE hDiagPhone, TSX_DATA_V2* pTsxData);


typedef struct _tagWCN_CAL_DATA_V1
{
	uint32 flag;
	uint16 dac;
	uint16 reserved;
	STRUCT_INITIALIZE(_tagWCN_CAL_DATA_V1);
} WCN_CAL_DATA_V1;

SP_EXPORT SPRESULT SP_API SP_apLoadRawWcnData(SP_HANDLE hDiagPhone, LPVOID pData, uint32 ulDataLen);
SP_EXPORT SPRESULT SP_API SP_apSaveRawWcnData(SP_HANDLE hDiagPhone, LPCVOID pData, uint32 ulDataLen);

// Bug896218
// 获取电池电量，返回电量百分比
SP_EXPORT SPRESULT SP_API SP_apGetBatteryCapacity(SP_HANDLE hDiagPhone, uint32* pu32Capacity);


#if _MSC_VER > 1000
#pragma endregion
#endif

#if _MSC_VER > 1000
#pragma region GSM_API
#endif
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///
///                                                          GSM 
///

typedef enum                                 
{                                           
    CALI_CALIBRATION_ALL            = 00,              
    CALI_ADC,                       //01    CP 'adc'
    CALI_AFC_CENTER,                //02    'aero1_RF_AFC_STRUCT.afc_center'       
    CALI_AFC_HZ_6BITS,              //03    'aero1_RF_AFC_STRUCT.afc_slop_hz_per_6bits'
    CALI_AFC_SLOPE,                 //04    'aero2_RF_AFC_STRUCT.slope_struct.slope_value_arr[17]'
    CALI_AFC_SLOPE_LEN,             //05    'aero2_RF_AFC_STRUCT.slope_length' 
    CALI_AFC_CDAC,                  //06    'aero2_RF_AFC_STRUCT.CDAC'
    CALI_AFC_CAFC,                  //07    'aero2_RF_AFC_STRUCT.CAFC' 
    CALI_RAMP_TABLE,                //08    'RF_ramp_table_T.stageX.RF_ramp_up_table_stageX[20]' 
    CALI_RAMP_TABLE_CONST_UP,       //09    'rf_ramp_param_constant_up[16]'
    CALI_RAMP_TABLE_CONST_DN,       //0A    'rf_ramp_param_constant_down[16]' 
    CALI_RAMP_UP_PARAM_NUM,         //0B    'rf_ramp_up_param_num' 
    CALI_RAMP_DELTA_TIMING,         //0C    'RF_ramp_delta_timing[16]'
    CALI_RAMP_DUARATOIN,            //0D    'RF_ramp_PA_power_on_duration[16]'
    CALI_AFC_RANGE,                 //0E    'aero2_RF_AFC_STRUCT.slope_struct.afc_range_arr[17]' 
    CALI_AFC_SLOPE_RECI,            //0F    'aero2_RF_AFC_STRUCT.slope_struct.slope_value_reciprocal_arr[17]' 
    CALI_TX_COMP_ARFCN_INDEX,       //10    'TX_compensate_boundary_arfcn_index[5]'  
    CALI_RX_COMP_ARFCN_INDEX,       //11    '' 
    CALI_RX_COMP_VALUE,             //12    'RX_compensate_value[75]' 
    CALI_TX_ARFCN,                  //13    
    CALI_TX_PCL,                    //14    'RF_ramppwr_step_factor[80]' 
    CALI_TX_PWR_STEP_FACTOR,        //15     
    CALI_RX_ARFCN,                  //16     
    CALI_AGC_CRTL_WORD,             //17    'agc_ctrl_word[91]'
    CALI_MAX_RF_GAIN_INDEX,         //18     
    CALI_RSSI,                      //19
    CALI_RXLEV,                     //1A    
    CALI_ACTIVE_DEACTIVE,	        //1B    
    CALI_TX_ON_OFF, 		        //1C    
    CALI_RX_ON_OFF,	                //1D    
    CALI_IMEI,                      //1E    
    CALI_CHIP_ID,                   //1F	         
    CALI_SAVE_TO_NV,                //20 
    CALI_RF_SOLUTION,				//21       
    CALI_MODE_READY,			    //22    referred by ref ucom cr108228               
    CALI_IMEI1,                     //23

    //for MCS5-9
    CALI_8PSK_TX_PWR_STEP_FACTOR= 0x24,   //0x24    '8psk_step_factor'
    CALI_8PSK_TX_PWR_TX_GAIN,             //0x25    '8psk_tx_gain_table.8psk_tx_gain[5]'
    CALI_8PSK_RAMP_DELTA_TIMING,          //0x26
    CALI_8PSK_RAMP_DUARATOIN,             //0x27  
    CALI_NOSINGAL_RXTXLOOP      = 0x28,   //0x28 (value defined by tools team)
    CALI_RXADC_DCVOLTAGE,                 //0x29
    CALI_MODE_T2G_INIT,                   //0x2A
    CALI_MODE_T2G,                        //0x2B
    CALI_FDT                    = 0x2D,   //0x2D
    CALI_NOSINGAL_RXTXLOOP_EX   = 0x2E,
	CALI_RFIC_SWITCH			= 0x2F,

    //====================
    CALI_OSCI_TEMP_COM_IN_DAC   = 0x30,           // int16  osci_temp_comp_in_dac[ NUM_TEMP_BANDS ];  In Hz

    CALI_TEMPERATURE_GSM_TX_COMPENSATE,         // int16 temperature_gsm_tx_compensate_value[9]
    CALI_TEMPERATURE_EDGE_TX_COMPENSATE,        // int16 temperature_edge_tx_compensate_value[9]
    CALI_TEMPERATURE_GSM_TXPOWER_COMPENSATE,    // int16 volatge_gsm_txpower_compensate_value[6]
    CALI_TEMPERATURE_EDGE_TXPOWER_COMPENSATE,   // int16 volatge_edge_txpower_compensate_value[6]

    CALI_TX_COMPENSATE_BOUNDARY_ARFCN_INDEX,    // int16 TX_compensate_boundary_arfcn_index[4]

    CALI_TEMPERATURE_RX_COMPENSATE_ADC,         // int16 temperature_RX_compensate_boundary_ADC[4]
    CALI_TEMPERATURE_RX_LEVEL_COMPENSATE,       // int16 temperature_rx_level_compensate_value[5]
    CALI_TEMPERATURE_TX_COMPENSATE_ADC,         // int16 temperature_TX_compensate_boundary_ADC[4]
    CALI_TEMPERATURE_TX_RAMPWR_STEP_FACTOR,     // int16 temperature_TX_rampwr_step_factor[5]

    CALI_RF_EDGE_DELTA_TIMING,                  // int16 rf_edge_delta_timing       (ramp_switch_level)
    CALI_RF_EDGE_POWER_ON_DURATION,             // int16 rf_edge_power_on_duration  (afc_alg_bias)

	CALI_RF_EDGE_POWER_DETECT	= 0x3C,
	CALI_MGB_CAL				= 0x40,
    CALI_AFC_COMMON             = 0x40,
	CALI_NOSINGAL_LMT			= 0x41, 
	CALI_AGC_CALI_PARAM_PRI		= 0x42, 
	CALI_AGC_CALI_PARAM_DIV		= 0x43,
	CALI_AGC_COMP_CH_PRI		= 0x44,
	CALI_AGC_COMP_CH_DIV		= 0x45,
	CALI_AGC_GAIN_TABLE			= 0x46,
	CALI_TRANSCEIVER_TEMP		= 0x47,
	CALI_TEMP_SENSOR			= 0x48,
	CALI_ANT_SWITCH				= 0x49,
	CALI_MAX_RF_GAIN_INDEX_DIV	= 0X4A,
	CALI_AGC_CRTL_WORD_DIV		= 0X4B,
	CALI_RX_COMP_VALUE_DIV		= 0X4C,
	CALI_GSM_DIV_BAND			= 0x4D,
	CALI_PMIC_AFC_CALI			= 0x4E,
	CALI_AFC_START				= 0x4F,
    CALI_END

} L1_CALIBRATION_PARAM_E; 

typedef enum
{
    GSM_RX_GAIN_VERSION,
    PRI_LNA_NOBLOCKER,
    PRI_LNA_BLOCKER,
    PRI_NOLNA_NOBLOCKER,
    PRI_NOLNA_BLOCKER,
    DIV_LNA_NOBLOCKER,
    DIV_LNA_BLOCKER,
    DIV_NOLNA_NOBLOCKER,
    DIV_NOLNA_BLOCKER,
    GSM_RX_GAIN_RESERVE,
}GSM_RX_GAIN_INDEX;


typedef enum 
{
    XO     = -1,
    DCXO   =  0,
    VCTCXO =  1,
    TSX    =  2, 
    TCXO   =  3,
    MAX_CRYSTAL_TYPE
} CRYSTAL_TYPE;

typedef struct
{
    uint16  AFC0;
    uint16  AFC_K;
    uint16  reserved0;
    uint16  reserved1;
} TCXO_CALI_NV;

typedef struct
{
    uint16  DCXO_CAFC_slope;
    uint16  CDAC;
    uint16  CAFC;
    uint16  reserved; //DCXO temperature cali flag
} DCXO_CALI_NV;

typedef struct _tagAFC_CALI_NV
{
    uint16   AFC_version;
    uint16   Crystal_type;
    uint16   Cali_freq;
    uint16   reserved;
    TCXO_CALI_NV tcxoVal;
    DCXO_CALI_NV dcxoVal;

    STRUCT_INITIALIZE(_tagAFC_CALI_NV);
} AFC_CALI_NV;

typedef struct
{
	uint32  AFC0;
	uint32  AFC_K;
	uint32  reserved0;
	uint32  reserved1;
} TCXO_CALI_NV_V3;

typedef struct
{
	uint32  DCXO_CAFC_slope;
	uint32  CDAC;
	uint32  CAFC;
	uint32  reserved; 
} DCXO_CALI_NV_V3;

typedef struct _tagAFC_CALI_NV_V3
{
	uint16   AFC_version;
	uint16   Cali_freq;
	uint16   reserved0;
	uint16   reserved1;
	TCXO_CALI_NV_V3 tcxoVal;
	DCXO_CALI_NV_V3 dcxoVal;
	uint16   Crystal_type;
	STRUCT_INITIALIZE(_tagAFC_CALI_NV_V3);
} AFC_CALI_NV_V3;
///
/// R/W GSM L1 parameters including NV data
///
/// @param bFlash       - [I  ] TRUE: FLASH   FALSH: RAM
/// @param eType        - [I  ] Specifies the item to R/W
/// @param eBand        - [I  ] Specifies the band
/// @param nIndex       - [I  ] Specifies the offset 
/// @param nLength      - [I  ] Specifies the size in bytes of 'lpData'
/// @param lpData       - [I/O] Pointer to the buffer that receives/contains the data
/// @param u32TimeOut   - [I  ] Timeout in milliseconds.
SP_EXPORT SPRESULT SP_API SP_gsmSaveParam(
    SP_HANDLE         hDiagPhone,
    BOOL                  bFlash, 
    L1_CALIBRATION_PARAM_E eType, 
    SP_BAND_INFO           eBand, 
    uint16                nIndex, 
    uint16               nLength, 
    LPCVOID               lpData,
    uint32             u32TimeOut 
    );

SP_EXPORT SPRESULT SP_API SP_gsmLoadParam(
    SP_HANDLE         hDiagPhone,
    BOOL                  bFlash, 
    L1_CALIBRATION_PARAM_E eType, 
    SP_BAND_INFO           eBand, 
    uint16                nIndex, 
    uint16               nLength, 
    LPVOID                lpData,
    uint32             u32TimeOut
    );

/// Flush NV into flash
/// @param u32TimeOut  - [I] Timeout in milliseconds.
SP_EXPORT SPRESULT SP_API SP_gsmSaveToFlash(SP_HANDLE hDiagPhone, uint32 u32TimeOut);

typedef enum
{
    DSP_TX_TYPE_ALL_ZERO = 0,
    DSP_TX_TYPE_ALL_SET  = 1,
    DSP_TX_TYPE_RANDOM   = 2,
    DSP_TX_TYPE_RACH     = 3,
    DSP_TX_TYPE_EDGE     = 4,
    MAX_DSP_TX_TYPE 

} DSP_TX_TYPE_E;


//on tool side:MCS1-9 use value 0-8,arm layer1 should trans this value to TX_CODE_MCS1-9
enum TOOL_TX_CODE_E
{
    TOOL_TX_CODE_MCS1   = 0x00,
    TOOL_TX_CODE_MCS2   = 0x01,
    TOOL_TX_CODE_MCS3   = 0x02,
    TOOL_TX_CODE_MCS4   = 0x03,
    TOOL_TX_CODE_MCS5   = 0x04,
    TOOL_TX_CODE_MCS6   = 0x05,
    TOOL_TX_CODE_MCS7   = 0x06,
    TOOL_TX_CODE_MCS8   = 0x07,
    TOOL_TX_CODE_MCS9   = 0x08
};

// GSM TX
typedef struct 
{
    DSP_TX_TYPE_E  data_type;
    uint16     coding_scheme;
    uint16 training_sequence;
    uint16     puncture_type;  

} PC_TX_PARAM_T, *LPPC_TX_PARAM_T;

// AFC
typedef struct
{
    SP_BAND_INFO eBand;         // Band
    uint16        uPCL;         // Power Control Level, namely , PCL
    uint16      uArfcn;         // Traffic Channel 
    BOOL       bVCTCXO;         // VCTCXO or DCXO
    uint16     uDacVal;         // CDAC
    uint16     uAfcVal;         // CAFC

} PC_AFC_REQ_T, *LPPC_AFC_REQ_T;

typedef struct
{
	SP_BAND_INFO eBand;         // Band
	uint16        uPCL;         // Power Control Level, namely , PCL
	uint16      uArfcn;         // Traffic Channel 
	BOOL       bVCTCXO;         // VCTCXO or DCXO
	uint32     uAfcVal;         // CAFC
	uint16     uDacVal;         // CDAC   	

} PC_PMIC_AFC_32Bit_REQ_T, *LPPC_PMIC_AFC_32Bit_REQ_T;

// Factor
typedef struct
{
    SP_BAND_INFO eBand;         // Band
    uint16      uArfcn;         // ARFCN
    uint16        uPCL;         // Power Level
    uint16     uFactor;         // Power Factor [0 - 32767]

} PC_PWR_FACTOR_PARAM_T, *LPPC_PWR_FACTOR_PARAM_T;

// APC
typedef struct
{
    PC_PWR_FACTOR_PARAM_T pwrFactor;

} PC_APC_REQ_T, *LPPC_APC_REQ_T;

// AGC
typedef struct
{
    SP_BAND_INFO eBand;         // Band
    uint16      uArfcn;         // ARFCN 
    uint16  uGainIndex;         // gain index
    uint16  uGainValue;         // gain value

} PC_AGC_REQ_T, *LPPC_AGC_REQ_T;

#define MAX_AGC_RESULT_NUM   40
typedef struct
{
    int32       bValid;
    uint16      nRxlev;
    uint16       nRssi; 	

    // ------------ Add for TD ------------ [[[ 
    int32     nRssiNum;
    uint16  nRssiState[MAX_AGC_RESULT_NUM];
    uint16    nRssiVal[MAX_AGC_RESULT_NUM];
    // ------------ End for TD ------------ ]]]

} PC_AGC_VALUE_CNF_T, *LPPC_AGC_VALUE_CNF_T;

///
/// GSM FDT
/// 
#define GSM_MAX_FDT_SLOT		    ( 4 )

typedef enum
{
    GSM_FDT_SET_TX_PARAM        = 0,
    GSM_FDT_SET_RX_PARAM        = 1,
    GSM_FDT_START_TX            = 3,
    GSM_FDT_START_RX            = 4,
    GSM_FDT_RECV_RX             = 5,
    GSM_FDT_SET_TX_8PSK         = 6,
    GSM_FDT_START_TX_8PSK       = 7,
    GSM_FDT_RECV_TX_PARAM_CNF   = 8,
    MAX_GSM_FDT_CMD

} GSM_FDT_CMD;

typedef struct
{
    SP_BAND_INFO  band;                       // Band 
    uint16       arfcn;                       // ARFCN
    uint8    slot_mask;                       // (BIT MAP) which slot of 0-7 is used, (Slot < MAX_USED_SLOT_COUNT)
    uint16       factor[GSM_MAX_FDT_SLOT];    // Factor table of used slots
    uint16 factor_index[GSM_MAX_FDT_SLOT];    // Index of factor table [0-79] 
    double      dExpPwr[MAX_GSM_TDMA_SLOT];

} GSM_FDT_TX_FRAME;

typedef enum
{
    FCB  = 0,
    FSB,
    PRBS,
    DUMMY

} GSM_FDT_SLOT_TYPE;

typedef struct
{
    SP_BAND_INFO           band;                          // Band 
    uint16                arfcn;                          // ARFCN
    uint8             slot_mask;                          // (BIT MAP) which slot of 0-7 is used, (Slot < MAX_USED_SLOT_COUNT)
    uint16           gain_value[GSM_MAX_FDT_SLOT];
    uint16           gain_index[GSM_MAX_FDT_SLOT];
    GSM_FDT_SLOT_TYPE slot_type[GSM_MAX_FDT_SLOT];

} GSM_FDT_RX_FRAME;

typedef enum
{
    GSM_FDT_SUCC                = 0,
    GSM_FDT_FAIL                = 1,
    GSM_FDT_PARAM_SET_ERROR     = 2,
    GSM_FDT_NORXFRM_ERROR       = 3,
    GSM_FDT_RET_SCH_FAIL        = 4,        // Search SCH failed
    GSM_FDT_RET_BSIC_CHECK_FAIL = 5         // BSIC Check failed

} GSM_FDT_STATE_E;	

#define MAX_GSM_FDT_RSSI_COUNT		(350)
typedef struct
{
    GSM_FDT_STATE_E state;
    uint32       data_num;
    int32            data[MAX_GSM_FDT_RSSI_COUNT];

} GSM_FDT_RES;

typedef struct
{
    GSM_FDT_CMD    cmd;      // FDT command
    uint32     nParam1;      // Reserved :(When set rx) Repeat Count of 'Dummy' Frame on normal Sync_cycle (Default value = 21)
    uint32     nParam2;      // Reserved :(When set rx) Sync_timeout 
    uint32     nParam3;      // Reserved :(When set rx) Repeat Count  of 'Dummy' Frame on last Sync_cycle (Default value = 15)
    uint32     nParam4;      // Reserved 
    uint32 frame_count;      // Frame number
    void      *pFrames;      // Frame parameters

} GSM_FDT_REQ;

typedef struct
{
    uint32 band;                               // Band 
    uint16 arfcn;                              // ARFCN
    uint8  slot_mask;                          // (BIT MAP) which slot of 0-7 is used, (Slot < MAX_USED_SLOT_COUNT)
    uint8  slot_num;                           // How many slots is used (slot_num < MAX_USED_SLOT_COUNT)
    uint16 gain_value[GSM_MAX_FDT_SLOT];
    uint16 gain_index[GSM_MAX_FDT_SLOT];
    uint32 slot_type [GSM_MAX_FDT_SLOT];
} CGSMDutRxFrame;

/// Set TX parameters such as EDGE or GMSK modulation 
SP_EXPORT void     SP_API SP_gsmSetTxParam(SP_HANDLE hDiagPhone, const PC_TX_PARAM_T tx);

///
/// Active DSP
/// --
/// @param bActive - [I] TRUE: Active, FALSE: De-Active
/// 
SP_EXPORT SPRESULT SP_API SP_gsmActive(SP_HANDLE hDiagPhone, BOOL bActive);

///
/// Set ARFCN & PCL
/// --
/// @param Arfcn   - [I] Specifies the GSM TCH ARFCN
/// @param PCL     - [I] Specifies PCL 
///
SP_EXPORT SPRESULT SP_API SP_gsmSetArfcn(SP_HANDLE hDiagPhone, SP_BAND_INFO eBand, uint16 Arfcn);
SP_EXPORT SPRESULT SP_API SP_gsmSetPCL  (SP_HANDLE hDiagPhone, SP_BAND_INFO eBand, uint16 PCL);

///
/// Set factor to change TX power 
///
SP_EXPORT SPRESULT SP_API SP_gsmSetPwrFactor(SP_HANDLE hDiagPhone, const PC_PWR_FACTOR_PARAM_T* req);

/// Start/Stop TX 
/// --
/// @param bOn     - [I] TRUE: Start FALSE: Stop
SP_EXPORT SPRESULT SP_API SP_gsmTxOn(SP_HANDLE hDiagPhone, SP_BAND_INFO eBand, BOOL bOn);

/// Start/Stop RX 
/// --
/// @param u16GainIndex   - [I] Specifies the gain index
/// @param u16GainValue   - [I] Specifies the gain value
/// @param u16SampleCount - [I] Specifies the sample count
SP_EXPORT SPRESULT SP_API SP_gsmRxOn(
    SP_HANDLE hDiagPhone, 
    SP_BAND_INFO eBand, 
    BOOL bOn, 
    uint16 u16GainIndex, 
    uint16 u16GainValue, 
    uint16 u16SampleCount
    );

/// Get RSSI & RX LEVEL
SP_EXPORT SPRESULT SP_API SP_gsmGetRxRSSI (SP_HANDLE hDiagPhone, SP_BAND_INFO eBand, uint16* rssi);
SP_EXPORT SPRESULT SP_API SP_gsmGetRxLevel(SP_HANDLE hDiagPhone, SP_BAND_INFO eBand, uint16* rxlv);

/// Calibration
/// [COMMON] APC & AGC 
SP_EXPORT SPRESULT SP_API SP_gsmAPC(SP_HANDLE hDiagPhone, BOOL bApcStart, const PC_APC_REQ_T* req);
SP_EXPORT SPRESULT SP_API SP_gsmAGC(SP_HANDLE hDiagPhone, BOOL bAgcStart, const PC_AGC_REQ_T* req, PC_AGC_VALUE_CNF_T* cnf);

/// [COMMON] AFC
SP_EXPORT SPRESULT SP_API SP_gsmAFC(SP_HANDLE hDiagPhone, BOOL bAfcStart, const PC_AFC_REQ_T* req);
SP_EXPORT SPRESULT SP_API SP_gsmSetCDAC(SP_HANDLE hDiagPhone,int16 CDAC);
SP_EXPORT SPRESULT SP_API SP_gsmSetCAFC(SP_HANDLE hDiagPhone,int16 CAFC);
SP_EXPORT SPRESULT SP_API SP_gsmSetAfcCenter(SP_HANDLE hDiagPhone,int16 CAFC);

SP_EXPORT SPRESULT SP_API SP_gsmPmicAFC(SP_HANDLE hDiagPhone, BOOL bAfcStart, const PC_AFC_REQ_T* req);

SP_EXPORT SPRESULT SP_API SP_gsmAFCStart(SP_HANDLE hDiagPhone,BOOL bAfcStart);
SP_EXPORT SPRESULT SP_API SP_gsmSetCDAC_32Bit(SP_HANDLE hDiagPhone,uint32 CDAC);
SP_EXPORT SPRESULT SP_API SP_gsmSetCAFC_32Bit(SP_HANDLE hDiagPhone,uint32 CAFC);
SP_EXPORT SPRESULT SP_API SP_gsmSetAfcCenter_32Bit(SP_HANDLE hDiagPhone,uint32 CAFC);
SP_EXPORT SPRESULT SP_API SP_gsmPmicAFC_32Bit(SP_HANDLE hDiagPhone, BOOL bAfcStart, const PC_PMIC_AFC_32Bit_REQ_T* req);

/// [FDT] APC & AGC
SP_EXPORT SPRESULT SP_API SP_gsmFDT(SP_HANDLE hDiagPhone, const GSM_FDT_REQ* req, GSM_FDT_RES* ack, uint32 u32TimeOut);

/// GSM NonSignal Final Test Command
typedef enum
{
    MODE_RXTXLOOP_A,
    MODE_RXTXLOOP_B,
    MODE_RXTXLOOP_C

} L1_NONSIGNAL_MODE_E;

typedef enum
{
    MODE_BURST,
    MODE_SPEECH
} L1_NONSIGNAL_BER_MODE_E;

typedef enum
{
    CMD_RXTXLOOP_NULL,              //= 0x00,  used  as a state, real command should not be this value
    CMD_RXTXLOOP_INITIATE,
    CMD_RXTXLOOP_STARTLOOP,
    CMD_RXTXLOOP_STOPLOOP,
    CMD_RXTXLOOP_CHANGE_PCL,        // change power level(must used in TCH loop backing state)
    CMD_RXTXLOOP_CHANGE_TCHARFCN,
    CMD_RXTXLOOP_GET_RXLEV,
    CMD_RXTXLOOP_UPDATE_CALINV,
    CMD_RXTXLOOP_INIT_SEBER,
    CMD_RXTXLOOP_GET_SEBER,
    CMD_RXTXLOOP_MAX

} L1_RXTXLOOP_COMMAND_E;

// result enum of RXTX-loop state(sub action refer to sub state ), to notify DIAG command process result.
typedef enum
{
    RET_RXTXLOOP_OK,        //
    RET_RXTXLOOP_WAKEDSP_FAIL,
    RET_RXTXLOOP_MEASUREMENT_FAIL,
    RET_RXTXLOOP_SCHSEARCH_FAIL,
    RET_RXTXLOOP_SCHREAD_FAIL,
    RET_RXTXLOOP_CAMP_FAIL,
    RET_RXTXLOOP_STARTLOOP_FAIL,
    RET_RXTXLOOP_CHANGEPCL_FAIL,
    RET_RXTXLOOP_INIT_FAIL,
    RET_RXTXLOOP_CHANGEARFCN_FAIL,
    RET_RXTXLOOP_EXCEPTION,    
    RET_RXTXLOOP_GETRXLEV_FAIL,
    RET_RXTXLOOP_SEBER_READY,           // SEBER
    RET_RXTXLOOP_SEBER_UNDER_TESTING,   // SEBER
    RET_RXTXLOOP_MAX

} L1_RXTXLOOP_RESULT_E;  

typedef struct _tagPC_NONSIGNAL_REQ_T
{
    L1_NONSIGNAL_MODE_E   eMode;
    L1_RXTXLOOP_COMMAND_E  eCmd;    
    SP_BAND_INFO          eBand;  
    uint16               nArfcn;      
    uint16           nTrafficTn;
    uint16                 nTsc;
    uint16                 nPcl;
    uint16           nTotalBits;  // SEBER 
    uint16            nBitsMode;  // SEBER

} PC_NONSIGNAL_REQ_T, *LPPC_NONSIGNAL_REQ_T; 


// struct for l1 to send  confirm to DIAG (PC tool)
typedef struct _tagPC_NONSIGNAL_CNF_T
{ 
    uint16    nResult;    // L1_RXTXLOOP_RESULT_E
    uint16   nRxLevel;      
    uint16    nRxQual;
    uint16    nDummy0;   
    // SEBER, ONLY available while cmd = CMD_RXTXLOOP_GET_SEBER
    uint16 nErrorBits;
    uint16 nTotalBits;

} PC_NONSIGNAL_CNF_T, *LPPC_NONSIGNAL_CNF_T;

///
SP_EXPORT SPRESULT SP_API SP_gsmNST(SP_HANDLE hDiagPhone, const PC_NONSIGNAL_REQ_T* req, PC_NONSIGNAL_CNF_T* ack);

typedef enum
{
    CMD_LMT_NULL,              //= 0x00,  used  as a state, real command should not be this value
    CMD_LMT_INITIATE,
    CMD_LMT_SYNC,
    CMD_LMT_START,
    CMD_LMT_GET_RXLEV_SEBER,
    CMD_LMT_STOP,
    CMD_LMT_MAX
} L1_LMT_COMMAND_E;

typedef  struct 
{
    unsigned short  nBand;  
    unsigned short  nArfcn; 
    unsigned short  nPcl;
    unsigned short  nULSlotMask;
    unsigned short  nSlot_num; 
    unsigned short  nFrames;
} PC_NONSIGNAL_LMT_TX_CFG_T;

typedef  struct 
{
    unsigned short  nBand;
    unsigned short  nArfcn;
    unsigned short  nDLSlotMask;
    unsigned short  nSlot_num;
    unsigned short  nFrames;
    unsigned short  nTotalBits;
    unsigned short  RxlBer_Mask;  //01; RXL ;10,ber ; 11 rxl&ber
} PC_NONSIGNAL_LMT_RX_CFG_T;

typedef  struct 
{
    unsigned short  tsc;
    unsigned short  LoopMode;           //Loopmode a/b/c
    unsigned short  nBerMode;           //speech mode ¡¢burst mode
    unsigned short  nTxCfgNum;
    unsigned short  nRxCfgNum;
    PC_NONSIGNAL_LMT_TX_CFG_T *tTxCfg;
    PC_NONSIGNAL_LMT_RX_CFG_T *tRxCfg;
} PC_NONSIGNAL_LMT_PARAM_T;

typedef struct _tagPC_NONSIGNAL_LMT_RXlVl_CNF_T
{ 
    unsigned short  nRxLevel;
    unsigned short  nRxQual;
} PC_NONSIGNAL_LMT_RXlVl_CNF_T, *LPPC_NONSIGNAL_LMT_RXlVl_CNF_T;

typedef struct _tagPC_NONSIGNAL_LMT_BER_CNF_T
{ 
    unsigned short  nErrorBits;
    unsigned short  nTotalBits;
    unsigned short	nStatus;
} PC_NONSIGNAL_LMT_BER_CNF_T, *LPPC_NONSIGNAL_LMT_BER_CNF_T;

typedef struct _tagPC_NONSIGNAL_LMT_RX_CNF_T
{
    unsigned short nBand;
    unsigned short nChannel;
    PC_NONSIGNAL_LMT_RXlVl_CNF_T tRxLvl;
    PC_NONSIGNAL_LMT_BER_CNF_T	 tBER;
}PC_NONSIGNAL_LMT_RX_CNF_T, *LPPC_NONSIGNAL_LMT_RX_CNF_T;

//GSM LMT Start
SP_EXPORT SPRESULT SP_API SP_gsmLmt_Init(SP_HANDLE hDiagPhone,const PC_NONSIGNAL_LMT_PARAM_T *pFDTReq);
SP_EXPORT SPRESULT SP_API SP_gsmLmt_Start(SP_HANDLE hDiagPhone);
SP_EXPORT SPRESULT SP_API SP_gsmLmt_GetRxResult(SP_HANDLE hDiagPhone,int nDataCount, PC_NONSIGNAL_LMT_RX_CNF_T *arrtRxl);
SP_EXPORT SPRESULT SP_API SP_gsmLmt_Stop(SP_HANDLE hDiagPhone);					
SP_EXPORT SPRESULT SP_API SP_gsmLmt_IsSync(SP_HANDLE hDiagPhone);
//GSM LMT End

/// GSM & TD-SCDMA calibration flag
#define TEST_FLAG_CALI_PCS_AGC          (0X00000001)
#define TEST_FLAG_CALI_PCS_APC          (0X00000002)
#define TEST_FLAG_CALI_DCS_AGC          (0X00000004)
#define TEST_FLAG_CALI_DCS_APC          (0X00000008)
#define TEST_FLAG_CALI_EGSM_AGC         (0X00000010)
#define TEST_FLAG_CALI_EGSM_APC         (0X00000020)
#define TEST_FLAG_CALI_GSM850_AGC       (0X00000040)
#define TEST_FLAG_CALI_GSM850_APC       (0X00000080)
#define TEST_FLAG_CALI_AFC              (0X00000100)
#define TEST_FLAG_CALI_ADC              (0X00000200)
#define TEST_FLAG_FINAL_PCS             (0X00000400)
#define TEST_FLAG_FINAL_DCS             (0X00000800)
#define TEST_FLAG_FINAL_EGSM            (0X00001000)
#define TEST_FLAG_FINAL_GSM850          (0X00002000)
#define TEST_FLAG_CALI_TD_AFC           (0x00004000)
#define TEST_FLAG_CALI_TD_APC           (0x00008000)
#define TEST_FLAG_CALI_TD_AGC           (0x00010000)
#define TEST_FLAG_FINAL_TD              (0x00020000)
#define TEST_FLAG_ANTENNA               (0x00040000)
#define TEST_FLAG_CMMB                  (0x00080000)
#define TEST_FLAG_CALI_EDGE             (0x00100000)        /// Bug: 263758 Add EDGE flag
#define TEST_FLAG_FINAL_EDGE            (0x00200000)        /// Bug: 263758 Add EDGE flag
#define TEST_FLAG_RESERVED3             (0x00400000)
#define TEST_FLAG_RESERVED4             (0x00800000)
#define TEST_FLAG_RESERVED5             (0x01000000)
#define TEST_FLAG_RESERVED6             (0x02000000)
#define TEST_FLAG_RESERVED7             (0x04000000)
#define TEST_FLAG_MMI_CIT               (0x08000000)
#define TEST_FLAG_CUSTOMER1             (0x10000000)
#define TEST_FLAG_CUSTOMER2             (0x20000000)
#define TEST_FLAG_CUSTOMER3             (0x40000000)
#define TEST_FLAG_CUSTOMER4             (0x80000000)

SP_EXPORT SPRESULT SP_API SP_gsmLoadCalFlag(SP_HANDLE hDiagPhone, uint32 *lpflag);
SP_EXPORT SPRESULT SP_API SP_gsmSaveCalFlag(SP_HANDLE hDiagPhone, uint32 flag);

/// 
SP_EXPORT SPRESULT SP_API SP_gsmCalSwitchToTDCal(SP_HANDLE hDiagPhone);

typedef struct
{
    uint16 adc1;
    uint16 adc0;
    uint16 k;
    uint16 c0;
    uint16 c1;
}TRANSCEIVER_TEMP_T;

SP_EXPORT SPRESULT SP_API SP_gsmGetTransTemperature(SP_HANDLE hDiagPhone,  TRANSCEIVER_TEMP_T *pTemp);
SP_EXPORT SPRESULT SP_API SP_lteGetTransceiverTemp(SP_HANDLE hDiagPhone, TRANSCEIVER_TEMP_T *pTemp);

SP_EXPORT SPRESULT SP_API SP_gsmAntSwitch(SP_HANDLE hDiagPhone, SP_BAND_INFO eBand, uint32 nAnt );  //0: RFIC #1 	1: RFIC #2

#if _MSC_VER > 1000
#pragma endregion 
#endif

#if _MSC_VER > 1000
#pragma region TDSCDMA_API
#endif
//////////////////////////////////////////////////////////////////////////
///
///                             TD-SCDMA 
///
#define TD_MAX_NV_DATA_NUM       (0xC00)   
typedef enum	   
{
    TD_NV_CAL_AFC                           = 0,            // TD_CalibrationParam: afc_cal
    TD_NV_CAL_AGC_GAIN_WORD                 = 1,            // TD_CalibrationParam: agc_gain_word
    TD_NV_DOWNLOAD_AGC_CTRL_WORD            = 2,            // TD_DownloadParam: agc_ctrl_word
    TD_NV_CAL_APC_CONTROL_WORD_INDEX        = 3,            // TD_CalibrationParam: TDPA_APC_control_word_index
    TD_NV_DOWNLOAD_AGC_COMPENSATION         = 4,            // TD_DownloadParam: AGC_temp_compensation
    TD_NV_DOWNLOAD_APC_COMPENSATION         = 5,            // TD_DownloadParam: APC_compensation
    TD_NV_DOWNLOAD_VOLTAGE_COMPENSATION     = 7,		    // VOLTAGE compensation ADC
    TD_NV_DOWNLOAD_TEMP_INDICATOR           = 8,            // TD_DownloadParam: temp_indicator
    TD_NV_DOWNLOAD_RESERVED                 = 9,            // TD_DownloadParam: reserved
    TD_NV_DOWNLOAD_LOGIC                    = 10            // TD_DownloadParam: reserved

} TD_NV_TYPE_E;

typedef struct _tagPC_TD_NV_T
{   
    TD_NV_TYPE_E    eNvType;                    // data type
    unsigned short  nDataNum;                   // data len	
    unsigned short  nData[TD_MAX_NV_DATA_NUM];  // data

} PC_TD_NV_T, *LPPC_TD_NV_T;	

//TD FDT
#define MAX_CHANNEL_NUM  13
#define MAX_FDT_RX_REPEAT_NUM 5
#define MAX_FDT_AGC_RESULT_NUM  ((MAX_CHANNEL_NUM) * (MAX_FDT_RX_REPEAT_NUM) * (10))  // from zhongping

typedef struct
{
    uint16  nStartFactor;	            //起始控制字
    uint8  	nFram;	                            //此频点下APC总共需要发射的控制字数目
    uint8  	cal_apc_step;	                    //控制字步进
}PC_ARR_TX_T,*pPC_ARR_TX_T;

#define MAX_MODE_NUMBER 4
typedef struct
{ 
    uint16  	nArfcn;	            //频点
    uint16	    nApcArrNum;         //增益模式个数
    PC_ARR_TX_T         ApcTxArr[MAX_MODE_NUMBER]; 
}PC_TD_ARFCN,*pPC_TD_ARFCN;

typedef struct
{
    uint32 nChanelNum;          //校准频点总数目,不超过  MAX_CHANNEL_NUM        
    PC_TD_ARFCN Arfcn[MAX_CHANNEL_NUM];	
}PC_TD_FDT_TX_PARAM,*pPC_TD_FDT_TX_PARAM;

typedef struct
{
    uint16      nTrigNum;           //trig帧数目
    uint16      nTxFlag;  
    PC_TD_FDT_TX_PARAM      txFDTpara;             
}PC_TD_FDT_TX,*LPPC_TD_FDT_TX;

typedef struct
{
    uint16  nChanelNum;          //校准频点总数目,不超过  MAX_CHANNEL_NUM        
    uint16  Arfcn[MAX_CHANNEL_NUM];
    uint16	nRxGainNum;         //校准的增益数量
    uint16  nRxGainData[10];    //校准的增益

}PC_TD_FDT_RX_PRAM,*pPC_TD_FDT_RX_PRAM;

typedef struct
{
    unsigned short      nTrigNum;           //trig帧数目
    PC_TD_FDT_RX_PRAM      rxFDTpara;               
}PC_TD_FDT_RX,*pPC_TD_FDT_RX;

typedef struct
{
    uint16   nArfcn;
    uint16   nRxGain;
    int16    nRssi;
}PC_TD_FDT_AGC_RESULT,*pPC_TD_FDT_AGC_RESULT;

typedef struct
{
    uint16   nReultNum;
    PC_TD_FDT_AGC_RESULT     cali_FDT_AGC_result_arr[MAX_FDT_AGC_RESULT_NUM];
} PC_TD_FDT_RX_CNF, *LPPC_TD_FDT_RX_CNF;

typedef struct _tagFACTOR_TX_T
{
    uint16 	nFactor;	
    uint16 	nTxNumber;	        // 表示连续发送的点数

} PC_FACTOR_TX_T;

typedef struct _tagPC_TD_TX_SWEEP_T
{
    uint32	nFreq;				// directly use freq
    uint16 	nFactorStep; 		// 表示发送功率的步径
    uint16 	nTriggerLevel; 
    uint16	nFactorNumber;
    PC_FACTOR_TX_T 	FactorArr[8]; // actual max number is 3

} PC_TD_TX_SWEEP_T, *LPPC_TD_TX_SWEEP_T;

//////////////////////////////////////////////////////////////////////////
/// TD NST
typedef enum
{
    TDPWR_TPC = 0,	// Default, change TXP by TPC command
    TDPWR_ALT = 1 	// Change TXP by specified power

} TDPWR_E;

typedef enum
{
    CMD_RXTXLOOP_TDNULL = 0,
    CMD_RXTXLOOP_UPDATE_TDRF_PARAM_DSP,
    CMD_RXTXLOOP_TDINITIATE,
    CMD_RXTXLOOP_TDSTARTLOOP,
    CMD_RXTXLOOP_TDSTOPLOOP,
    CMD_RXTXLOOP_TDCHANGE_ARFCN,
    CMD_RXTXLOOP_TDMODE_CHANGE,
    CMD_RX_GET_RSCP,
    CMD_RXTX_INIT_TDBER,
    CMD_RXTX_GET_TDBER,
    CMD_TX_CHANGE_PWR,  // change TXP by specified power or TPC 
    CMD_RXTXLOOP_TDMAX
} TD_NONSIGNAL_COMMAND_E;

typedef enum
{
    TDCC1_1  = 0,
    TDCC2_1,
    TDCC2_2,
    TDCC4_1,
    TDCC4_2,
    TDCC4_3,
    TDCC4_4,
    TDCC8_1,
    TDCC8_2,
    TDCC8_3,
    TDCC8_4,
    TDCC8_5,
    TDCC8_6,
    TDCC8_7,
    TDCC8_8,
    TDCC16_1,
    TDCC16_2,
    TDCC16_3,
    TDCC16_4,
    TDCC16_5,
    TDCC16_6,
    TDCC16_7,
    TDCC16_8,
    TDCC16_9,
    TDCC16_10,
    TDCC16_11,
    TDCC16_12,
    TDCC16_13,
    TDCC16_14,
    TDCC16_15,
    TDCC16_16,
    TDCHANN_CODE_MAX

} TD_CHAN_CODE_E;


typedef struct
{
    uint32	ul_chan_code[16];
    uint32	dl_chan_code[16];
    uint16  arfcn;
    uint16  cell_param_id;   
    uint16  ul_slot ;
    uint16  ul_midamble_alloc_mode;
    uint16  ul_midamble;
    uint16  ul_midamble_shift ;
    uint16  ul_kcell ;
    uint16  dl_slot ;
    uint16  dl_midamble_alloc_mode;
    uint16  dl_midamble;
    uint16  dl_midamble_shift ;
    uint16  dl_kcell ;
    int8    prx_up_dpch_des;
    uint8   pccpch_tx_power;
    uint8   ul_chan_code_num;
    uint8   dl_chan_code_num;
    uint16  reserved[7];

} PC_TD_NONSIGNAL_REQ, *LPPC_TD_NONSIGNAL_REQ;

typedef struct
{
    uint16 is_result_valid;
    uint16 uRet;
    uint16 reserver[6];
} PC_TD_NONSIGNAL_CNF, *LPPC_TD_NONSIGNAL_CNF;

typedef struct
{
    unsigned short WordBand23G[10][100];
    unsigned short ReservedBand23G[2][100];
    unsigned short WordBand2G[3][100];
    unsigned short ReservedBand2G[100];
    unsigned short WordBand19G[8][100];
    unsigned short ReservedBand19G[100];
}TD_APC_NV,*LPTD_APC_NV;

typedef struct
{
    unsigned short WordBand23G[10][115];
    unsigned short ReservedBand23G[2][115];
    unsigned short WordBand2G[3][115];
    unsigned short ReservedBand2G[115];
    unsigned short WordBand19G[8][115];
    unsigned short ReservedBand19G[115];
}TD_AGC_NV,*LPTD_AGC_NV;


SP_EXPORT SPRESULT SP_API SP_tdLoadNV(SP_HANDLE hDiagPhone, PC_TD_NV_T* lpNV);
SP_EXPORT SPRESULT SP_API SP_tdSaveNV(SP_HANDLE hDiagPhone, const PC_TD_NV_T* lpNV);
SP_EXPORT SPRESULT SP_API SP_tdNST(SP_HANDLE hDiagPhone,TD_NONSIGNAL_COMMAND_E eCmd, const PC_TD_NONSIGNAL_REQ* req, PC_TD_NONSIGNAL_CNF* ack);
SP_EXPORT SPRESULT SP_API SP_tdActive(SP_HANDLE hDiagPhone, BOOL bActive);
SP_EXPORT SPRESULT SP_API SP_tdSaveToFlash(SP_HANDLE hDiagPhone, uint32 u32TimeOut);
SP_EXPORT SPRESULT SP_API SP_tdCalSwitchTogsmCal(SP_HANDLE hDiagPhone);
SP_EXPORT SPRESULT SP_API SP_tdFDTTX(SP_HANDLE hDiagPhone,const PC_TD_FDT_TX *lpParam);
SP_EXPORT SPRESULT SP_API SP_tdFDTRX(SP_HANDLE hDiagPhone,const PC_TD_FDT_RX *lpParam,PC_TD_FDT_RX_CNF *lpAck);
SP_EXPORT SPRESULT SP_API SP_tdTxGroupSweep(SP_HANDLE hDiagPhone, const PC_TD_TX_SWEEP_T *pParam);
SP_EXPORT SPRESULT SP_API SP_tdAgcStart(SP_HANDLE hDiagPhone, bool bAgcStart, const PC_AGC_REQ_T *pReq, PC_AGC_VALUE_CNF_T	*pAck);
#if _MSC_VER > 1000
#pragma endregion   
#endif

#if _MSC_VER > 1000
#pragma region WCDMA_API
#endif
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///
///                                                    WCDMA 
///
typedef enum
{
    RF_OFF  = 0,
    RF_ON   = 1,
    RF_IRR  = 2

} RF_WCDMA_OPERATE_E;

//
typedef enum
{
    RF_TX_HIGH_MODE = 0,
    RF_TX_MID_MODE  = 1,
    RF_TX_LOW_MODE  = 2,
    RF_TX_MAX_MODE

} RF_WCDMA_TX_MODE_E;

typedef enum
{
    RF_OP_SUCCESS    = 0,
    RF_OP_FAIL       = 1,
    RF_OP_SUCCESS_V2 = 2,
    RF_OP_FAIL_V2    = 3

} RF_WCDMA_OP_RESULT_E;


typedef enum
{
    RF_PATH_PRIMARY     = 0,
    RF_PATH_DIVERSITY   = 1,
    RF_PATH_PRIMARYAND_DIVERSITY = 2,   // V2
    MAX_RF_CHAIN_NUM

} RF_WCDMA_PATH_E;

typedef enum
{
    FDT_TX_MASK_DEFAULT     = 0x0000,
    FDT_TX_ENABLE_HDT       = 0x0001,
    FDT_TX_ENABLE_PA_DCDC   = 0x0002,
    FDT_TX_DCDC_CTRL_TYPE   = 0x0004,
    FDT_TX_DAC_OUTPUT_DC    = 0x0008,
    FDT_TX_ENABLE_INTERCAL_TYPE = 0x0010,

} TX_WCDMA_CMD_MASK;

typedef enum
{
    RF_AFC_TYPE_TCXO = 0,
    RF_AFC_TYPE_DCXO = 1

} RF_WCDMA_TCXO_TYPE;

typedef enum
{
    RF_CTRL_DCDC_BY_VALUE = 0,
    RF_CTRL_DCDC_BY_INDEX = 1

} RF_WCDMA_DCDC_TYPE;

// TCXO 
typedef struct 
{
    RF_WCDMA_TCXO_TYPE type;
    uint32             cdac;
    uint32             cafc;
    uint32      reserved[3];

} PC_CALI_WCDMA_SET_AFC_VALUE_REQ_T, *LPPC_CALI_WCDMA_SET_AFC_VALUE_REQ_T;


// TX ON/OFF
typedef struct
{
    SP_BAND_INFO         band;                   
    RF_WCDMA_PATH_E      path;                   
    RF_WCDMA_OPERATE_E on_off;                
    uint16              arfcn;
    RF_WCDMA_TX_MODE_E   mode;      
    uint16           cmd_mask;       // TX_WCDMA_CMD_MASK
    uint16         dcdc_value;
    uint16         gain_index;            
    uint16             iq_com;

} PC_CALI_WCDMA_TX_REQ_T, *LPPC_CALI_WCDMA_TX_REQ_T;

// Set TX gain 
typedef struct
{    
    SP_BAND_INFO        band;   
    RF_WCDMA_PATH_E     path;    
    RF_WCDMA_TX_MODE_E  mode;   
    uint16          cmd_mask;       // TX_WCDMA_CMD_MASK
    uint16        dcdc_value;
    uint16        gain_index;       
    uint16            iq_com;

} PC_CALI_WCDMA_TX_SET_GAIN_REQ_T, *LPPC_CALI_WCDMA_TX_SET_GAIN_REQ_T;

typedef struct
{   
    uint32  gain_code;
    uint32  hdt_value;
    uint32 dcdc_value;
    uint32  values[3];

} PC_CALI_WCDMA_TX_SET_GAIN_RLT_T, *LPPC_CALI_WCDMA_TX_SET_GAIN_RLT_T;

// RX ON/OFF
typedef struct 
{
    SP_BAND_INFO         band;                  
    RF_WCDMA_PATH_E      path;                   
    RF_WCDMA_OPERATE_E on_off;   //2: IQ imbalance calibration              
    uint16              arfcn; 
    uint16         gain_index;        

} PC_CALI_WCDMA_RX_REQ_T, *LPPC_CALI_WCDMA_RX_REQ_T;

typedef struct
{   
    SP_BAND_INFO    band;
    RF_WCDMA_PATH_E path;      //0: primary 1: diversity
    uint16    gain_index;

} PC_CALI_WCDMA_RX_SET_GAIN_REQ_T, *LPPC_CALI_WCDMA_RX_SET_GAIN_REQ_T;

typedef struct
{   
    uint32 gain_code;
    uint32      rssi;
    uint32 values[4];

} PC_CALI_WCDMA_RX_SET_GAIN_RLT_T, *LPPC_CALI_WCDMA_RX_SET_GAIN_RLT_T;


// TX V2
#define MAX_WCDMA_SEQ_NUM_V2                (20)
#define MAX_WCDMA_ENTRY_PER_SEQ_NUM_V2      (40)
#define MAX_WCDMA_TX_SEG_NUMBER_V2          (15)
#define MAX_WCDMA_TX_SEG_NUMBER_V6          (1000)
typedef struct
{
    uint16  start_gain_index;       
    int16    gain_index_step;       
    uint16          step_num;   
    RF_WCDMA_TX_MODE_E  mode;       
    uint8         dcdc_value;       
    SP_BAND_INFO        band;    
    uint16            uarfcn;      
    uint32              flag;

} PC_CALI_WCDMA_TX_ENTRY_V2_T;

typedef struct
{
    uint32 seg_num;    // seg num 
    PC_CALI_WCDMA_TX_ENTRY_V2_T seg[MAX_WCDMA_TX_SEG_NUMBER_V2];

} PC_CALI_WCDMA_TX_SEQ_V2_T;

typedef struct
{
    RF_WCDMA_TX_MODE_E   dft_mode;           
    uint16         dft_dcdc_value; 
    uint16         dft_gain_index;  
    uint16             dft_iq_com;  
    RF_WCDMA_PATH_E          path;  
    uint16    inter_cnt_change_ch;  
    uint16               cmd_mask;          
    uint16                seq_num;      
    PC_CALI_WCDMA_TX_SEQ_V2_T seq[MAX_WCDMA_SEQ_NUM_V2];

} PC_CALI_WCDMA_TX_CONFIG_V2_T;

// RX V2
typedef struct
{
    uint16 gain_index;    // gain index 15:8 for diversity 7:0 for primary
    uint16     uarfcn;

} PC_CALI_WCDMA_RX_ENTRY_V2_T;

typedef struct
{
    uint16  array_num;
    SP_BAND_INFO band;
    PC_CALI_WCDMA_RX_ENTRY_V2_T array[MAX_WCDMA_ENTRY_PER_SEQ_NUM_V2];

} PC_CALI_WCDMA_RX_SEQ_V2_T;

typedef struct
{
    uint16         dft_gain_index;
    uint16    inter_cnt_change_ch; 
    RF_WCDMA_PATH_E          path;               
    uint16                seq_num;       
    PC_CALI_WCDMA_RX_SEQ_V2_T seq[MAX_WCDMA_SEQ_NUM_V2];

} PC_CALI_WCDMA_RX_CONFIG_V2_T;

// FDT V2
typedef struct 
{
    uint32 interval;    
    PC_CALI_WCDMA_TX_CONFIG_V2_T tx;
    PC_CALI_WCDMA_RX_CONFIG_V2_T rx;

} PC_CALI_WCDMA_TXRX_SEQ_REQ_V2_T, *LPPC_CALI_WCDMA_TXRX_SEQ_REQ_V2_T;

//FDT V6
typedef struct
{
    uint16 uarfcn_num;
    uint16 uarfcn[20];
    uint16 gain_num;
    uint16 gain_index[10];    // gain index 15:8 for diversity 7:0 for primary
} PC_CALI_WCDMA_RX_ENTRY_V6_T;

typedef struct
{
    uint16 dft_gain_index;
    uint16 path;                    //参见RF_PATH_e定义
    PC_CALI_WCDMA_RX_ENTRY_V6_T array[5];
} PC_CALI_WCDMA_RX_CONFIG_V6_T;

typedef struct
{
    uint16 start_gain_index;       //tx 起始设置gain index    .
    uint8  gain_index_step;        //步长
    uint8  step_num;                //step 个数
    uint8  mode;
    uint8  dcdc;
    uint16 uarfcn;                 //freq
} PC_CALI_WCDMA_TX_ENTRY_V6_T;

typedef struct
{
    uint8  path;
    uint8  dft_mode;            //参见RF_TX_MODE_e定义  
    uint16 dft_dcdc_value;      //默认dcdc值
    uint16 dft_gain_index;      //默认gain index             
    uint16 cmd_mask;           
    uint16 totalcount;    
    uint16 arraycountperband[5];
    PC_CALI_WCDMA_TX_ENTRY_V6_T array[MAX_WCDMA_TX_SEG_NUMBER_V6];//数量可变
} PC_CALI_WCDMA_TX_CONFIG_V6_T;
typedef struct 
{
    uint32 interval;                //step间隔，单位ms
    uint16 band[5];
    uint16 inter_cnt_change_ch;
    PC_CALI_WCDMA_RX_CONFIG_V6_T rx;
    PC_CALI_WCDMA_TX_CONFIG_V6_T tx;
} PC_CALI_WCDMA_TXRX_SEQ_REQ_V6_T,*LPPC_CALI_WCDMA_TXRX_SEQ_REQ_V6_T;

// FDT V2 RSSI
typedef struct
{
    uint32 array_num;
    uint32 rssi[MAX_WCDMA_ENTRY_PER_SEQ_NUM_V2]; // 31:16 for diversity 15:0 for primary

} PC_CALI_WCDMA_RX_RSSI_SEQ_V2_T;

typedef struct
{
    uint32 seq_num;        
    PC_CALI_WCDMA_RX_RSSI_SEQ_V2_T channel[MAX_WCDMA_SEQ_NUM_V2];

} PC_CALI_WCDMA_RX_RSSI_RESULT_V2_T;

typedef struct
{
    uint32 state;      // Operation result
    PC_CALI_WCDMA_RX_RSSI_RESULT_V2_T result;

} PC_CALI_WCDMA_RX_SEQ_RSSI_V2_RLT_T, *LPPC_CALI_WCDMA_RX_SEQ_RSSI_V2_RLT_T;

// FDT V6 RSSI
typedef struct
{
    uint32 rxrssi_num;
    uint32 rxrssi[1000]; //31:16 for diversity 15:0 for primary 数量可变
} PC_CALI_WCDMA_RX_SEQ_RSSI_V6_RLT_T,*LPPC_CALI_WCDMA_RX_SEQ_RSSI_V6_RLT_T;

//FDT V6 TX RSSI only for Internal Cal

typedef struct
{
    uint32 txdb_num;
    int16  txdbQ16[10000]; //数量可变
}PC_CALI_WCDMA_TX_SEQ_RSSI_V6_RLT_T,*LPPC_CALI_WCDMA_TX_SEQ_RSSI_V6_RLT_T;

//TX RSSI DEBUG INFO only for Internal Cal
typedef struct
{
    uint8  band;
    uint8  tx_gain_mode;
    uint16 tx_dcdc_index;
    uint16 tx_gain_index;
    uint16 tx_uarfcn;
    uint8  rx_pri_gain_index;
    uint8  rx_pri_gain_index_previous;
    uint8  rx_pri_gain_index_next;
    uint8  reserved;
    uint32 rx_pri_rssi_gain_index;
    uint32 rx_pri_rssi_gain_index_previous; 
    uint32 rx_pri_rssi_gain_index_next; 
    uint16 rx_pri_gain_index_db_delta;
    uint16 rx_pri_gain_code;	
    uint16 rx_pri_gain_code_previous;	
    uint16 rx_pri_gain_code_next;
    int16  tx_pri_rssi_db;
    uint16 reserved1;
}PC_CALI_WCDMA_TX_RSSI_DEBUG_SEG_V6_T;

typedef struct
{
	uint32 array_num;
	PC_CALI_WCDMA_TX_RSSI_DEBUG_SEG_V6_T array[2000]; //数量可变
}PC_CALI_WCDMA_TX_RSSI_DEBUG_V6_T,*LPPC_CALI_WCDMA_TX_RSSI_DEBUG_V6_T;

//Internal Cal Start req
typedef struct
{
	uint8  ref_mode;
	uint8  ref_dcdc;
	uint16 ref_gain_index; //tx gain index
	int16  ref_powerQ16; //txpower * 16
	uint16 ref_hdt[3];      //hdet value
} PC_CALI_WCDMA_TX_INTCAL_REF_T;

typedef struct
{
	uint16 band;
	uint16 uarfcn_num;
	uint16 uarfcn[15];    //freq
	uint16 ref_num;  //
	PC_CALI_WCDMA_TX_INTCAL_REF_T refinfo[15][10];
	int16  endpower; //
	uint16 pwrdelta; //
	uint16 idxdelta;
	int16  hdetstartpower;
	int16  hdetendpower;
	int16  maxpowerQ16;  //
	uint16 start_gain_index_num;
	uint16 start_gain_index[1000];//
} PC_CALI_WCDMA_TX_INTCAL_DATA_T;

typedef struct
{
	PC_CALI_WCDMA_TX_INTCAL_DATA_T txdata;
} PC_CALI_WCDMA_INTCAL_START_V1_REQ_T,*LPPC_CALI_WCDMA_INTCAL_START_V1_REQ_T;

typedef struct
{
	uint32 result;  
	uint8  message[128];
} PC_CALI_WCDMA_INTCAL_START_V1_RLT_T,*LPPC_CALI_WCDMA_INTCAL_START_V1_RLT_T;

//Internal Cal Debug Info
typedef enum
{
	APC_NV_TYPE = 0,
	BANDINFO_NV_TYPE,
	APC_DATA_TYPE,
	HDET_DATA_TYPE,
} CALI_WCDMA_TX_DEBUG_INFO_TYPE;

typedef struct _tagHDET_INFO_DEBUG
{
	uint16 nHdetValue[3];
	int16  dPowerQ16;
	int16  dTxdbQ16;
}HDET_INFO_DEBUG, *LPHDET_INFO_DEBUG;

typedef struct _tagTXPOWER_INFO_DEBUG
{
	int16 gainmode;
	int16 dcIndex;
	int16 gainindex;
	int16 dPowerQ16;
	int16 dTxdbQ16;
}TXPOWER_INFO_DEBUG, *LPTXPOWER_INFO_DEBUG;

typedef struct
{
	uint16 type;
	uint16 reserve1;
	uint16 reserve2;
} PC_CALI_WCDMA_TX_SEQ_DEBUG_PS_REQ_T,*LPPC_CALI_WCDMA_TX_SEQ_DEBUG_PS_REQ_T;

typedef struct
{
	uint16 type;
	uint16 count;
	uint32 length;
	uint8  buffer[20000];
} PC_CALI_WCDMA_TX_SEQ_DEBUG_PS_RLT_T,*LPPC_CALI_WCDMA_TX_SEQ_DEBUG_PS_RLT_T;


// HDT
#define  MAX_HDT_ENTRY_PER_SEQ_NUM  (100)
typedef struct
{
    uint32 array_num; // seg number 
    PC_CALI_WCDMA_TX_ENTRY_V2_T array[MAX_HDT_ENTRY_PER_SEQ_NUM];
} PC_CALI_WCDMA_TX_HDT_T;

typedef struct 
{
    RF_WCDMA_TX_MODE_E dft_mode;           
    uint16       dft_dcdc_value;   
    uint16       dft_gain_index;    
    uint16           dft_iq_com;   
    RF_WCDMA_PATH_E        path;           
    uint16  inter_cnt_change_ch;    
    uint16             cmd_mask;           
    uint16             interval;    
    PC_CALI_WCDMA_TX_HDT_T  seq;

} PC_CALI_WCDMA_TX_HDT_REQ_T, *LPPC_CALI_WCDMA_TX_HDT_REQ_T;


typedef struct
{
    uint32 array_num;
    uint32 result[MAX_HDT_ENTRY_PER_SEQ_NUM]; 

} PC_CALI_WCDMA_TX_HDT_RESULT_T;

typedef struct
{
    uint32 state;  
    PC_CALI_WCDMA_TX_HDT_RESULT_T result;

} PC_CALI_WCDMA_TX_HDT_RESULT_RLT_T, *LPPC_CALI_WCDMA_TX_HDT_RESULT_RLT_T;

// HDT_V2
#define MAX_HDT_ENTRY_PER_SEQ_V2_NUM    (100)
#define MAX_HDT_SEQ_V2_NUM              ( 20)

#define MAX_HDT_ENTRY_PER_SEQ_V4_NUM	( 50)
#define MAX_HDT_SEQ_V4_NUM				( 15)

#define MAX_HDT_ENTRY_PER_SEQ_V6_NUM	( 1000)

typedef struct
{
    uint32 array_num;
    uint16 result[100];

} PC_WCDMA_TX_HDT_SEQ_V2_T;

typedef struct
{
    uint32 seq_num;
    PC_WCDMA_TX_HDT_SEQ_V2_T seq_result[MAX_HDT_SEQ_V2_NUM]; 

} PC_CALI_WCDMA_TX_HDT_RESULT_V2_T;

typedef struct
{
    uint32 state;  
    PC_CALI_WCDMA_TX_HDT_RESULT_V2_T hdt;

} PC_CALI_WCDMA_TX_HDT_RESULT_RLT_V2_T, *LPPC_CALI_WCDMA_TX_HDT_RESULT_RLT_V2_T;

// HDT_V3
typedef struct
{
    uint32 array_num;
    uint16 result[100][3];

} PC_WCDMA_TX_HDT_SEQ_V3_T;

typedef struct
{
    uint32 seq_num;
    PC_WCDMA_TX_HDT_SEQ_V3_T seq_result[MAX_HDT_SEQ_V2_NUM]; 

} PC_CALI_WCDMA_TX_HDT_RESULT_V3_T;

typedef struct
{
    uint32 state;  
    PC_CALI_WCDMA_TX_HDT_RESULT_V3_T hdt;

} PC_CALI_WCDMA_TX_HDT_RESULT_RLT_V3_T, *LPPC_CALI_WCDMA_TX_HDT_RESULT_RLT_V3_T;

typedef struct
{
    uint32 array_num;
    uint16 result[MAX_HDT_ENTRY_PER_SEQ_V4_NUM][3];

}PC_WCDMA_TX_HDT_SEQ_V4_T;

typedef struct
{
    uint32 seq_num;
    PC_WCDMA_TX_HDT_SEQ_V4_T seq_result[MAX_HDT_SEQ_V4_NUM]; 

} PC_CALI_WCDMA_TX_HDT_RESULT_V4_T;

typedef struct
{
    uint32 state;  
    PC_CALI_WCDMA_TX_HDT_RESULT_V4_T hdt;

} PC_CALI_WCDMA_TX_HDT_RESULT_RLT_V4_T, *LPPC_CALI_WCDMA_TX_HDT_RESULT_RLT_V4_T;
//HDT V6
typedef struct
{
	uint32 hdt_num;
	uint16 hdt[MAX_HDT_ENTRY_PER_SEQ_V6_NUM][3]; //dynamic cout
}PC_CALI_WCDMA_TX_HDT_RESULT_RLT_V6_T,*LPPC_CALI_WCDMA_TX_HDT_RESULT_RLT_V6_T;


// Dynamic Power
typedef struct 
{
    uint32 interval;     
    PC_CALI_WCDMA_TX_CONFIG_V2_T tx;

} PC_CALI_WCDMA_TX_DYNAMIC_PWR_REQ_V2_T;

// Read calibration version
typedef struct  
{
    uint32 param[5];

}PC_CALI_WCDMA_DBG_CMD_REQ, *LPPC_CALI_WCDMA_DBG_CMD_REQ;

typedef struct
{
    uint32  state;
    uint32   type;
    uint32 rlt[5];

}PC_CALI_WCDMA_DBG_CMD_RLT, *LPPC_CALI_WCDMA_DBG_CMD_RLT;

typedef struct
{
    uint32 type;

} PC_WCDMA_IQ_IMBALANCE_REQ_T;

typedef struct 
{
    uint32    res_I2Q;
    int32  Phdeg_best;  

} PC_WCDMA_IQ_IMBALANCE_RLT_T, *LPPC_WCDMA_IQ_IMBALANCE_RLT_T;


typedef struct
{
    RF_WCDMA_PATH_E path;   
    SP_BAND_INFO    band;    
    uint16     dl_uarfcn;   
    uint16    gain_index;

} PC_CALI_WCDMA_RX_ICI_COMP_REQ_T, *LPPC_CALI_WCDMA_RX_ICI_COMP_REQ_T;

typedef struct 
{
    uint32           rssi;
    int32  real_coeff[34];  // [33] is always 0
    int32 image_coeff[34];  // [33] is always 0 

} PC_CALI_WCDMA_RX_ICI_COMP_RLT_T, *LPPC_CALI_WCDMA_RX_ICI_COMP_RLT_T;

// WCDMA TEST FLAG 
#define WCDMA_TESTFLAG_CALI_BANDI           0x0001
#define WCDMA_TESTFLAG_CALI_BANDII          0x0002
#define WCDMA_TESTFLAG_CALI_BANDV           0x0004
#define WCDMA_TESTFLAG_CALI_BANDVIII        0x0008
#define WCDMA_TESTFLAG_CALI_BANDXIX         0x0010
#define WCDMA_TESTFLAG_CALI_BANDVI          0x0020
#define WCDMA_TESTFLAG_CALI_BANDIV          0x0040
#define WCDMA_TESTFLAG_FINAL_TEST           0x1000  

SP_EXPORT SPRESULT SP_API SP_wcdmaActive(SP_HANDLE hDiagPhone, BOOL bActive);
SP_EXPORT SPRESULT SP_API SP_wcdmaSetAfcValue(SP_HANDLE hDiagPhone, const PC_CALI_WCDMA_SET_AFC_VALUE_REQ_T* req);
SP_EXPORT SPRESULT SP_API SP_wcdmaTxOnOff(SP_HANDLE hDiagPhone, const PC_CALI_WCDMA_TX_REQ_T* req);
SP_EXPORT SPRESULT SP_API SP_wcdmaSetDCDC(SP_HANDLE hDiagPhone, RF_WCDMA_DCDC_TYPE eType, uint32 u32Value);
SP_EXPORT SPRESULT SP_API SP_wcdmaSetTxgain(SP_HANDLE hDiagPhone, const PC_CALI_WCDMA_TX_SET_GAIN_REQ_T* req, LPPC_CALI_WCDMA_TX_SET_GAIN_RLT_T rlt);
SP_EXPORT SPRESULT SP_API SP_wcdmaSetHDTRange(SP_HANDLE hDiagPhone, int32 i32Range);
SP_EXPORT SPRESULT SP_API SP_wcdmaGetHDT(SP_HANDLE hDiagPhone, RF_WCDMA_PATH_E ePath, uint32* hdt);
SP_EXPORT SPRESULT SP_API SP_wcdmaRxOnOff(SP_HANDLE hDiagPhone, const PC_CALI_WCDMA_RX_REQ_T* req);
SP_EXPORT SPRESULT SP_API SP_wcdmaSetRxgain(SP_HANDLE hDiagPhone, const PC_CALI_WCDMA_RX_SET_GAIN_REQ_T* req, LPPC_CALI_WCDMA_RX_SET_GAIN_RLT_T rlt);
SP_EXPORT SPRESULT SP_API SP_wcdmaGetRSSI(SP_HANDLE hDiagPhone, RF_WCDMA_PATH_E ePath, uint32* rssi1, uint32* rssi2);
SP_EXPORT SPRESULT SP_API SP_wcdmaGetAusRSSI(SP_HANDLE hDiagPhone, RF_WCDMA_PATH_E ePath, uint32* rssi);
SP_EXPORT SPRESULT SP_API SP_wcdmaCalIQ(SP_HANDLE hDiagPhone, RF_WCDMA_PATH_E ePath, int32* cof_i, int32* cof_q);
SP_EXPORT SPRESULT SP_API SP_wcdmaDP(SP_HANDLE hDiagPhone, const PC_CALI_WCDMA_TX_DYNAMIC_PWR_REQ_V2_T* req);
SP_EXPORT SPRESULT SP_API SP_wcdmaDP_V3(SP_HANDLE hDiagPhone, const PC_CALI_WCDMA_TX_DYNAMIC_PWR_REQ_V2_T* req);
SP_EXPORT SPRESULT SP_API SP_wcdmaFDT_V2(SP_HANDLE hDiagPhone, const PC_CALI_WCDMA_TXRX_SEQ_REQ_V2_T* req);
SP_EXPORT SPRESULT SP_API SP_wcdmaFDT_V4(SP_HANDLE hDiagPhone, const PC_CALI_WCDMA_TXRX_SEQ_REQ_V2_T* req);
SP_EXPORT SPRESULT SP_API SP_wcdmaFDT_V6(SP_HANDLE hDiagPhone, const PC_CALI_WCDMA_TXRX_SEQ_REQ_V6_T* req);
SP_EXPORT SPRESULT SP_API SP_wcdmaGetFDTRxValues_V2(SP_HANDLE hDiagPhone, LPPC_CALI_WCDMA_RX_SEQ_RSSI_V2_RLT_T rlt);
SP_EXPORT SPRESULT SP_API SP_wcdmaGetFDTRxValues_V4(SP_HANDLE hDiagPhone, LPPC_CALI_WCDMA_RX_SEQ_RSSI_V2_RLT_T rlt);
SP_EXPORT SPRESULT SP_API SP_wcdmaGetFDTRxValues_V6(SP_HANDLE hDiagPhone, LPPC_CALI_WCDMA_RX_SEQ_RSSI_V6_RLT_T rlt);
SP_EXPORT SPRESULT SP_API SP_wcdmaGetHDTValues_V2(SP_HANDLE hDiagPhone, LPPC_CALI_WCDMA_TX_HDT_RESULT_RLT_V2_T rlt);
SP_EXPORT SPRESULT SP_API SP_wcdmaGetHDTValues_V3(SP_HANDLE hDiagPhone, LPPC_CALI_WCDMA_TX_HDT_RESULT_RLT_V3_T rlt);
SP_EXPORT SPRESULT SP_API SP_wcdmaGetHDTValues_V4(SP_HANDLE hDiagPhone, LPPC_CALI_WCDMA_TX_HDT_RESULT_RLT_V4_T rlt);
SP_EXPORT SPRESULT SP_API SP_wcdmaGetHDTValues_V6(SP_HANDLE hDiagPhone, LPPC_CALI_WCDMA_TX_HDT_RESULT_RLT_V6_T rlt);
SP_EXPORT SPRESULT SP_API SP_wcdmaGetFDTTxValues_V6(SP_HANDLE hDiagPhone, LPPC_CALI_WCDMA_TX_SEQ_RSSI_V6_RLT_T rlt);
SP_EXPORT SPRESULT SP_API SP_wcdmaGetFDTTxDebug_V6(SP_HANDLE hDiagPhone,LPPC_CALI_WCDMA_TX_RSSI_DEBUG_V6_T pValues);
SP_EXPORT SPRESULT SP_API SP_wcdmaInternalCal_Init(SP_HANDLE hDiagPhone);
SP_EXPORT SPRESULT SP_API SP_wcdmaInternalCal_Start(SP_HANDLE hDiagPhone,const PC_CALI_WCDMA_INTCAL_START_V1_REQ_T *req,PC_CALI_WCDMA_INTCAL_START_V1_RLT_T *pResult);
SP_EXPORT SPRESULT SP_API SP_wcdmaInternalCal_Stop(SP_HANDLE hDiagPhone,uint32 bSaveNv);
SP_EXPORT SPRESULT SP_API SP_wcdmaInternal_Debug(SP_HANDLE hDiagPhone,const PC_CALI_WCDMA_TX_SEQ_DEBUG_PS_REQ_T *pReq,PC_CALI_WCDMA_TX_SEQ_DEBUG_PS_RLT_T *pResult);
SP_EXPORT SPRESULT SP_API SP_wcdmaIQImbalance(SP_HANDLE hDiagPhone, const PC_WCDMA_IQ_IMBALANCE_REQ_T* req, LPPC_WCDMA_IQ_IMBALANCE_RLT_T rlt);
SP_EXPORT SPRESULT SP_API SP_wcdmaReadICICompensation(SP_HANDLE hDiagPhone, const PC_CALI_WCDMA_RX_ICI_COMP_REQ_T* req, LPPC_CALI_WCDMA_RX_ICI_COMP_RLT_T rlt);
SP_EXPORT SPRESULT SP_API SP_wcdmaReadCaliVer(SP_HANDLE hDiagPhone, const PC_CALI_WCDMA_DBG_CMD_REQ* req, LPPC_CALI_WCDMA_DBG_CMD_RLT rlt);
SP_EXPORT SPRESULT SP_API SP_wcdmaStartCaptureIQ(SP_HANDLE hDiagPhone, RF_WCDMA_PATH_E ePath, uint32* lpu32nbrofIQBytes);
SP_EXPORT SPRESULT SP_API SP_wcdmaCapturingIQ(SP_HANDLE hDiagPhone, uint32 u32Offset, uint32 u32nbrOfBytesToCapture, LPVOID lpData, uint32* lpu32nbrOfBytesCaptured);
SP_EXPORT SPRESULT SP_API SP_wcdmaDebug(SP_HANDLE hDiagPhone, uint32 input[6], uint32 ouput[6]);
SP_EXPORT SPRESULT SP_API SP_wcdmaLoadCalFlag(SP_HANDLE hDiagPhone, uint16* lpflag);
SP_EXPORT SPRESULT SP_API SP_wcdmaSaveCalFlag(SP_HANDLE hDiagPhone, uint16 flag);
SP_EXPORT SPRESULT SP_API SP_wcdmaQueryBand(SP_HANDLE hDiagPhone, uint32 *pBandNum);
//////////////////////////////////////////////////////////////////////////
/// NV
typedef enum    
{
    WCDMA_CAL_NV_TYPE_VERSION                        =  0,
    WCDMA_CAL_NV_TYPE_AFC                            =  1,
    WCDMA_CAL_NV_TYPE_BAND_INFOR                     =  2,
    WCDMA_CAL_NV_TYPE_AGC_1stBAND                    =  3,
    WCDMA_CAL_NV_TYPE_AGC_2ndBAND                    =  4,
    WCDMA_CAL_NV_TYPE_AGC_3rdBAND                    =  5,
    WCDMA_CAL_NV_TYPE_AGC_4thBAND                    =  6,
    WCDMA_CAL_NV_TYPE_AGC_5veBAND                    =  7,
    WCDMA_CAL_NV_TYPE_APC_1stBAND                    =  8,
    WCDMA_CAL_NV_TYPE_APC_2ndBAND                    =  9,
    WCDMA_CAL_NV_TYPE_APC_3rdBAND                    = 10,
    WCDMA_CAL_NV_TYPE_APC_4thBAND                    = 11,
    WCDMA_CAL_NV_TYPE_APC_5veBAND                    = 12,  
    WCDMA_CAL_NV_TYPE_AGC_DIV_1stBAND                = 13,
    WCDMA_CAL_NV_TYPE_AGC_DIV_2ndBAND                = 14,
    WCDMA_CAL_NV_TYPE_AGC_DIV_3rdBAND                = 15,
    WCDMA_CAL_NV_TYPE_AGC_DIV_4thBAND                = 16,
    WCDMA_CAL_NV_TYPE_AGC_DIV_5veBAND                = 17,
    WCDMA_CAL_NV_TYPE_CAL_FLAG                       = 18,
    WCDMA_CAL_COMANCHE_NV_TYPE_RX_FILTER_PRI_1stBAND = 19,
    WCDMA_CAL_COMANCHE_NV_TYPE_RX_FILTER_PRI_2ndBAND = 20,
    WCDMA_CAL_COMANCHE_NV_TYPE_RX_FILTER_PRI_3rdBAND = 21,
    WCDMA_CAL_COMANCHE_NV_TYPE_RX_FILTER_PRI_4thBAND = 22,
    WCDMA_CAL_COMANCHE_NV_TYPE_RX_FILTER_PRI_5veBAND = 23,

    MAX_WCDMA_CAL_NV_TYPE
} WCDMA_CAL_NV_TYPE_E;

// DOWNLOAD CALIBRATION NV SECTION
typedef enum
{
    WCDMA_DOWNLOAD_NV_INFOR_BAND_SEQ                    =  0,
    WCDMA_DOWNLOAD_NV_INFOR_CAL_CONFIG                  =  1,
    WCDMA_DOWNLOAD_NV_INFOR_TEMP_COMP                   =  2,
    WCDMA_DOWNLOAD_NV_INFOR_TS_COMP                     =  3,
    WCDMA_DOWNLOAD_NV_INFOR_PHASE_COMP                  =  4,
    WCDMA_DOWNLOAD_NV_INFOR_VOL_COMP                    =  5,
    WCDMA_DOWNLOAD_NV_INFOR_TRX_PATH                    =  6,
    WCDMA_DOWNLOAD_NV_INFOR_FIX_POWER_CONFIG            = 14,
    WCDMA_DOWNLOAD_NV_INFOR_RSCP_COMP                   = 15,
    WCDMA_DOWMLOAD_NV_INFOR_HDT_TEMP_COMP               = 16,
    WCDMA_DOWMLOAD_NV_INFOR_TRANCEIVER_TEMP_INDICATOR   = 17,
    WCDMA_DOWNLOAD_NV_INFOR_CAL_CONFIG2                 = 18,
    WCDMA_DOWNLOAD_NV_INFOR_CALI_SETTING                = 20,
	WCDMA_DOWNLOAD_NV_INFOR_TXCAL_CONFIG                = 28,

    MAX_WCDMA_DOWNLOAD_NV_TYPE

} WCDMA_DL_NV_TYPE;


#define WCDMA_MAX_NV_DATA_SIZE         ( 5000 )
typedef struct
{   
    uint32   eNvType;                           // data type:  WCDMA_CAL_NV_TYPE_E or WCDMA_DL_NV_TYPE
    uint16 nDataSize;                           // data size in bytes 
    uint8      nData[WCDMA_MAX_NV_DATA_SIZE];   // data

} PC_WCDMA_NV_PARAM_T, *LPPC_WCDMA_NV_PARAM_T;

SP_EXPORT SPRESULT SP_API SP_wcdmaLoadCalNV(SP_HANDLE hDiagPhone, PC_WCDMA_NV_PARAM_T* lpNV);
SP_EXPORT SPRESULT SP_API SP_wcdmaSaveCalNV(SP_HANDLE hDiagPhone, const PC_WCDMA_NV_PARAM_T* lpNV);
SP_EXPORT SPRESULT SP_API SP_wcdmaSaveToFlash(SP_HANDLE hDiagPhone, uint32 u32TimeOut);
SP_EXPORT SPRESULT SP_API SP_wcdmaLoadDLNV(SP_HANDLE hDiagPhone, PC_WCDMA_NV_PARAM_T *lpNV);
SP_EXPORT SPRESULT SP_API SP_wcdmaSaveDLNV(SP_HANDLE hDiagPhone, const PC_WCDMA_NV_PARAM_T* lpNV);
SP_EXPORT SPRESULT SP_API SP_wcdmaSaveDLNVToFlash(SP_HANDLE hDiagPhone, uint32 u32TimeOut);

#if _MSC_VER > 1000
#pragma region W_NV_Structure
#endif
// WCDMA Calibration NV Structure
typedef struct
{
    uint16 rf_afc_value;   //value
    uint16 rf_afc_slope;   //slope

} W_tcxo_cal_t;

typedef struct
{
    uint16 dcxo_CAFC_slope;
    uint16            CDAC;
    uint16            CAFC;
    uint16        reserved;

} W_dcxo_cal_t;

typedef struct
{
    W_tcxo_cal_t tcxo; 
    W_dcxo_cal_t dcxo;

} W_afc_cal_1950M_t;

typedef struct
{
    uint8                  band_num;
    uint8               dl_freq_num;
    uint8               dl_gain_num;
    uint8              dl_noise_num;
    uint8           dl_freq_num_div;
    uint8           dl_gain_num_div;
    uint8          dl_noise_num_div;    
    uint8               ul_freq_num;
    uint8                ul_mod_num;
    int8     ul_high_gain_max_power;
    int8     ul_high_gain_min_power;
    uint8  ul_high_gain_start_index;
    uint8    ul_high_gain_end_index;    
    int8      ul_mid_gain_max_power;
    int8      ul_mid_gain_min_power;
    uint8   ul_mid_gain_start_index;
    uint8     ul_mid_gain_end_index;  
    int8      ul_low_gain_max_power;
    int8      ul_low_gain_min_power;
    uint8   ul_low_gain_start_index;
    uint8     ul_low_gain_end_index;   
    uint8              ul_hdt_count;
    //max power
    uint8       ul_max_power_enable;
    uint8         ul_max_power_high;
    uint8          ul_max_power_low;
    uint8 ul_calc_slop_between_chan;
    uint8         dl_freq_sweep_num;
    uint8                 reserved0;
    int8	                 coefC0;
    int8                     coefD0;
    uint8                cali_ver_l;
    uint8                cali_ver_h;
    uint8              reserved[32];    

} W_band_cal_infor_entry_t;

typedef struct
{
    W_band_cal_infor_entry_t band[5];  

}CAL_BAND_INFOR;

typedef struct
{
    uint16       noise_power[13];  //3db one step
    uint16      lna_switch_index;
    int16   relative_powerx64_on;
    int16  relative_powerx64_off;
    uint16           iq_rssi[40];
    uint8     agc_gain_table[40];       

} W_agc_params_onefreq_t;

typedef struct
{
    W_agc_params_onefreq_t freq[25];

} CAL_AGC;

typedef struct
{
    W_agc_params_onefreq_t freq[10];

} CAL_DIV;

typedef struct
{
    CAL_AGC		band[5];
    CAL_DIV		band_div[5];

} W_agc_params_t;

typedef struct
{
    uint16 control_word[96];  //1db one step  

} W_apc_control_words_onefreq_t;

typedef struct
{
    int16      power;
    uint16 hdt_value;

} W_apc_hdt_t;

typedef struct
{
    W_apc_hdt_t hdt[9];

} W_apc_hdt_onefreq_t;

typedef struct 
{
    W_apc_hdt_onefreq_t freq[21];
    uint16 reserved[6];

} W_apc_hdt_oneband_t;

typedef struct
{
    //W_apc_control_words_onefreq_t freq[25];
    W_apc_control_words_onefreq_t freq[21];
    W_apc_hdt_oneband_t hdt;

} CAL_APC_HDET;

typedef struct
{
    CAL_APC_HDET band[5];

} W_apc_control_words_t;

typedef struct
{
    uint16    start_uarfcn;
    uint16      end_uarfcn;
    uint16  real_coeff[34];
    uint16 image_coeff[34];

} comanche_w_rx_filter_cal_onefreq_t;

typedef struct
{
    comanche_w_rx_filter_cal_onefreq_t freq[10];

} comanche_w_rx_filter_cal_oneband_t;

typedef struct
{
    comanche_w_rx_filter_cal_oneband_t band[5];

}comanche_w_rx_filter_cal_t;


typedef struct
{
    W_afc_cal_1950M_t   afc;
    CAL_BAND_INFOR		infor;
    W_agc_params_t			agc;
    W_apc_control_words_t	apc;

    comanche_w_rx_filter_cal_t rx_filter;

} W_Calibration_params_t;

typedef struct
{
    uint16 W_cal_param_version;
    uint16 W_cal_flag;
    W_Calibration_params_t params;

} W_CalibrationParam_T;


/* WCDMA_DOWNLOAD_NV_INFOR_BAND_SEQ */
typedef struct
{
    uint16                  band_num;
    uint16            freq_nums_used;  //bit[15:12]:temp comp; bit[11:8]:ts comp; bit[7:4]:phase comp;bit[3:0]:reserved
    uint16  apc_comp_items_selection;
    uint16             apc_comp_type;
    uint16             pa_gain_modes;
    int16               max_tx_power;
    uint16               reserved[6];    

} sr3130_all_tx_compensation_infor_oneband_t;

typedef struct
{
    sr3130_all_tx_compensation_infor_oneband_t band[5];  

} DOL_BAND_INFOR;


/* WCDMA_DOWNLOAD_NV_INFOR_CAL_CONFIG */
typedef struct
{
    uint8         correct_freq_num;
    int8  power_correct_dbm32[119];

} sr3130_hdt_power_correct_one_band_t;

typedef struct
{
    uint8  hdt_enable;
    uint8   reserved0;
    uint8   reserved1;
    uint8   reserved2;
    sr3130_hdt_power_correct_one_band_t band[5];   

} sr3130_hdt_config_t;

typedef struct
{
    int8 start_power;
    int8   end_power;
    uint8 dcdc_index;
    uint8   reserved;

} sr3130_pa_dcdc_config_unit_t;

typedef struct
{
    uint8 high_used;
    uint8  mid_used;
    uint8  low_used;
    uint8  reserved;
    sr3130_pa_dcdc_config_unit_t high[4];
    sr3130_pa_dcdc_config_unit_t  mid[4];
    sr3130_pa_dcdc_config_unit_t  low[4];	

} sr3130_pa_dcdc_config_one_band_t;

typedef struct
{
    uint8  dcdc_enable;
    uint8    reserved0;
    uint8    reserved1;
    uint8    reserved2;
    sr3130_pa_dcdc_config_one_band_t band[5];

} sr3130_pa_dcdc_config_t;

typedef struct
{
    int8 high_start_power;
    int8   high_end_power;
    int8  mid_start_power;
    int8    mid_end_power;
    int8  low_start_power;
    int8    low_end_power;
    int8        reserved0;
    int8        reserved1;	

} sr3130_pa_switch_config_one_band_t;

typedef struct
{
    sr3130_pa_switch_config_one_band_t band[5];

} sr3130_pa_switch_config_t;

typedef struct
{
    sr3130_hdt_config_t       hdt;
    sr3130_pa_dcdc_config_t  dcdc;
    sr3130_pa_switch_config_t  pa;

} DOL_PA_APT_HDET;

typedef struct
{
    //_u32 same_gain_index;//[31:16] FIRST [15:0] LAST
    uint16   same_gain_index_last;
    uint16  same_gain_index_first;
    uint16         cali_index_num;     //[15:8] pri [7:0] div
    uint16      start_noise_index;     //[15:8] pri [7:0] div
    uint16           rx_index[18];     //[7 :0]:gain index  [15:8]: cell power [7:0]:start index [15:8]:end index
    uint16       rx_div_index[18]; 
    uint16           hdt_up_limit;
    uint16         hdt_down_limit;
    uint16    IQ_imbalance_enable;
    uint16 imbalance_cali_channel;
    uint16            reserved[6];

} w_cal_config2_oneband_t;

typedef struct
{
    w_cal_config2_oneband_t band[5];

} w_cal_config2_all_t;

typedef struct
{
    uint8  cali_gain_index;
    uint8       cell_power;
    uint8 cali_start_index;
    uint8   cali_end_index;

} w_rx_cali_point_t;

typedef struct
{
    uint32            cali_index_num;
    uint32               ref_rssi_up;
    uint32             ref_rssi_down;
    uint32                  ref_rssi;
    w_rx_cali_point_t cali_point[10];

} w_rx_cali_t;

typedef struct
{
    uint32          gain_flag_map; //bit0: LNA enable,1:enable,0:disable;bit1:PS_CS sepearate Ps:1, CS:0;
    uint16           hdt_up_limit;
    uint16         hdt_down_limit;
    uint16    IQ_imbalance_enable;
    uint16 imbalance_cali_channel;
    uint8         same_gain_start;
    uint8           same_gain_end;
    uint8    same_noise_index_pri;
    uint8    same_noise_index_div; //use for cali tools config
    w_rx_cali_t     w_rx_cali_pri; //primary rx cali index
    w_rx_cali_t     w_rx_cali_div; //div rx cali index
    int16      ps_dbm_compens[12];

} w_cali_setting_t;

typedef struct
{
    w_cali_setting_t band[5];

} w_band_cali_setting_t;

typedef struct
{
	uint16 txgain_num;
	uint16 txgain_section[16];
} w_cali_txgain_t;

typedef struct
{
	w_cali_txgain_t band[5];
} w_band_cali_txgain_t;


/* WCDMA_DOWNLOAD_NV_INFOR_TEMP_COMP */
typedef struct
{
    int8 gain_mode_comp[16];

} sr3130_gainmode_temp_comp_onefreq_t;

typedef struct
{
    sr3130_gainmode_temp_comp_onefreq_t freq[10];

} sr3130_gainmode_temp_comp_vs_freq_t;


typedef struct
{
    sr3130_gainmode_temp_comp_vs_freq_t  high_mode;
    sr3130_gainmode_temp_comp_vs_freq_t   mid_mode;
    sr3130_gainmode_temp_comp_vs_freq_t   low_mode;

} sr3130_apc_temp_comp_for_oneband_t;

typedef struct
{
    sr3130_apc_temp_comp_for_oneband_t band[5];

} sr3130_apc_temp_compensation_t;

/* WCDMA_DOWNLOAD_NV_INFOR_TS_COMP */
typedef struct
{
    int8 comp_ts[8];

} sr3130_gainSwitch_ts_comp_one_freq_t;

typedef struct
{
    sr3130_gainSwitch_ts_comp_one_freq_t freq[10];

} sr3130_gainSwitch_ts_comp_vs_mode_t;

typedef struct
{
    sr3130_gainSwitch_ts_comp_vs_mode_t H2M;
    sr3130_gainSwitch_ts_comp_vs_mode_t M2H;
    sr3130_gainSwitch_ts_comp_vs_mode_t M2L;
    sr3130_gainSwitch_ts_comp_vs_mode_t L2M;

} sr3130_gainSwitch_pwr_ts_comp_for_oneband_t;

typedef struct
{
    sr3130_gainSwitch_pwr_ts_comp_for_oneband_t band[5];

} sr3130_gainSwitch_Pwr_Ts_compensation_t;

/* WCDMA_DOWNLOAD_NV_INFOR_PHASE_COMP */
typedef struct
{
    int16 freq[10];

} sr3130_gainSwitch_phase_comp_vs_mode_t;

typedef struct
{
    sr3130_gainSwitch_phase_comp_vs_mode_t H2M;
    sr3130_gainSwitch_phase_comp_vs_mode_t M2L;

} sr3130_gainSwitch_phase_comp_for_oneband_t;

typedef struct
{
    sr3130_gainSwitch_phase_comp_for_oneband_t band[5];

} sr3130_gainSwitch_phase_compensation_t;

typedef struct
{
    int8 comp[14];

} w_rscp_temp_compen_one_band_one_freq_t;

typedef struct
{
    uint8 freq_count;
    uint8   reserved;
    w_rscp_temp_compen_one_band_one_freq_t freq[5];

} w_rscp_temp_compen_one_band_t;

typedef struct
{
    w_rscp_temp_compen_one_band_t band[5];
} w_rscp_temp_compensation_t;	
//
/* WCDMA_DOWNLOAD_NV_INFOR_VOL_COMP */
typedef struct
{
    int16 apc_vol_com[10];

} sr3130_apc_voltage_comp_for_oneband_t;

typedef struct
{
    sr3130_apc_voltage_comp_for_oneband_t band[5];

} sr3130_apc_voltage_compensation_t;

//
typedef struct 
{
    uint16 trx_path_config;

} sr3130_trx_path_config_t;

//hdt temp comp
typedef struct
{
    uint16    uarfcn;
    int16  max_power;

} sr3130_fix_max_power_one_uarfcn_t;

typedef struct
{
    uint8       count;
    uint8   reserved0;
    uint8   reserved1;
    uint8   reserved2;
    sr3130_fix_max_power_one_uarfcn_t uarfcn[5];

} sr3130_fix_max_power_one_band_t;

typedef struct
{
    sr3130_fix_max_power_one_band_t band[5];

} sr3130_fix_max_power_config_t;

typedef struct
{
    int8  hdt_power_comp[14];
    uint16          reserved;

} sr3130_hdt_temp_comp_onefreq_t;

typedef struct
{
    sr3130_hdt_temp_comp_onefreq_t freq[5];

} sr3130_hdt_temp_comp_oneband_t;

typedef struct
{
    sr3130_hdt_temp_comp_oneband_t band[5];

} sr3130_hdt_temp_comp_config_t;

typedef struct
{
    uint8  coefficient;
    int8   base_offest;
    uint8 temp_sensor_indicator[14];

} sr3130_tranceiver_temp_indicator_onechip_t;

typedef struct
{
    uint8 temp_indicator_en;
    uint8 reserved;
    sr3130_tranceiver_temp_indicator_onechip_t indicator[4];
} sr3130_tranceiver_temp_indicator_t;	

//
typedef struct  
{
    DOL_BAND_INFOR seq;
    DOL_PA_APT_HDET cal_config;
    sr3130_apc_temp_compensation_t temp;
    sr3130_gainSwitch_Pwr_Ts_compensation_t ts;
    sr3130_gainSwitch_phase_compensation_t phase;
    sr3130_apc_voltage_compensation_t volt;
    sr3130_trx_path_config_t trx_path;
    sr3130_hdt_temp_comp_config_t hdt_temp_comp;

} W_DownloadParam_T;

#if _MSC_VER > 1000
#pragma endregion
#endif

// WCDMA NST
typedef struct
{
    uint32           DL_UARFCN;
    SP_BAND_INFO         eBand;
    uint32         Slot_Format;
    uint32                 PGC;
    uint32           Chnl_Code;
    uint32             TPC_Alg;
    uint32       TPC_Step_Size;
    uint32 Scrambling_Code_Num;

} PC_WNST_START_PARAM_T, *LPPC_WNST_START_PARAM_T;

typedef enum
{
	WCDMA_TPCTYPE_TPC = 0,
	WCDMA_TPCTYPE_CONFIG,
} PC_WCDMA_TPC_CONTROL_TYPE;

typedef struct
{
    uint32         Slot_Format;
    uint32           Chnl_Code;
    uint32             TPC_Alg;
    uint32       TPC_Step_Size;
    uint32 Scrambling_Code_Num;
	uint32 TPC_Type;
	int32  Power;
} PC_WNST_RECONFIG_T, *LPPC_WNST_RECONFIG_T;

typedef enum
{
    WCDMA_MIN_PWR = 0,
    WCDMA_MAX_PWR,

} PC_WCDMA_TPC_CONTROL;

typedef struct  
{
    int32      rscp;
    uint32     rssi;
    int32  rscp_div;
    uint32 rssi_div;

} PC_WNST_RSCP_RLT_T, *LPPC_WNST_RSCP_RLT_T;

typedef struct  
{
    uint32 nTotalBits;
    uint32  nFailBits; 

} PC_WNST_SEBER_RLT_T, *LPPC_WNST_SEBER_RLT_T;

SP_EXPORT SPRESULT SP_API SP_wcdmaNST_Init (SP_HANDLE hDiagPhone);
SP_EXPORT SPRESULT SP_API SP_wcdmaNST_Start(SP_HANDLE hDiagPhone, const PC_WNST_START_PARAM_T* req);
SP_EXPORT SPRESULT SP_API SP_wcdmaNST_ReConfig(SP_HANDLE hDiagPhone, const PC_WNST_RECONFIG_T* req);
SP_EXPORT SPRESULT SP_API SP_wcdmaNST_Stop (SP_HANDLE hDiagPhone);
SP_EXPORT SPRESULT SP_API SP_wcdmaNST_GetRSCP (SP_HANDLE hDiagPhone, LPPC_WNST_RSCP_RLT_T  rlt);
SP_EXPORT SPRESULT SP_API SP_wcdmaNST_GetSEBER(SP_HANDLE hDiagPhone, LPPC_WNST_SEBER_RLT_T rlt);
SP_EXPORT SPRESULT SP_API SP_wcdmaNST_GetDivRSCP (SP_HANDLE hDiagPhone, LPPC_WNST_RSCP_RLT_T  rlt);
SP_EXPORT SPRESULT SP_API SP_wcdmaNST_GetDivSEBER(SP_HANDLE hDiagPhone, LPPC_WNST_SEBER_RLT_T rlt);


/// WCDMA LMT
#define WCDMA_LMT_RX_PRI_MASK    (0x00000001)
#define WCDMA_LMT_RX_DIV_MASK    (0x00000002)
#define WCDMA_LMT_TX_MAXP_MASK   (0x00000004)
#define WCDMA_LMT_TX_MINP_MASK   (0x00000008)
#define WCDMA_LMT_RX_BER_MASK    (0x00000010)

typedef struct
{
	uint32 DL_UARFCN;
	uint32 Band;
	uint32 seg_length;
	uint32 tx_offset;
	uint32 tx_length;
	int32  tx_power_Q16;
	uint32 total_SeBer_num;
	uint32 measure_type_mask;

} WLMT_FastStartSegment_t;


#define MAX_WCDMA_LMT_SEG_NUMBER        (500)
#define MAX_WCDMA_LMT_RLT_DATA_PER_SEG  ( 3 )

typedef struct
{
	uint32 segment_num;
	uint32 Slot_Format;
	uint32 PGC;
	uint32 Scrambling_Code_Num;
	uint32 Chnl_Code;
	uint32 TPC_Alg;
	uint32 TPC_Step_Size;
	WLMT_FastStartSegment_t seg[MAX_WCDMA_LMT_SEG_NUMBER];
} PC_WCDMA_LMT_START_T, *LPPC_WCDMA_LMT_START_T;

typedef enum 
{
	WLMT_INVALID_TYPE    = 0,
	WLMT_RESULT_RX_LEVEL = 1,
	WLMT_RESULT_RX_SBER  = 2

} PC_WCDMA_LMT_RESULT_TYPE;

typedef struct
{
	uint32  seg_idx;
	int16  rssi_pri;
	int16  rscp_pri;
	int16  rssi_div;
	int16  rscp_div;

} PC_WCDMA_LMT_RX_LEVEL_CELL_T;

typedef struct 
{
	uint32 seg_idx;
	uint32 se_ber_error_bits;
	uint32 total_blk;

} PC_WCDMA_LMT_RX_SEBER_CELL_T; 

typedef struct
{
	uint32 req_type;
	uint32 reserved[10];

} PC_WCDMA_LMT_GETRLT_REQ_T, *LPPC_WCDMA_LMT_GETRLT_REQ_T;

typedef struct
{
	uint32 res_type;
	uint32 count;
	uint32 data[MAX_WCDMA_LMT_SEG_NUMBER][MAX_WCDMA_LMT_RLT_DATA_PER_SEG];

} PC_WCDMA_LMT_GETRLT_RLT_T, *LPPC_WCDMA_LMT_GETRLT_RLT_T;


SP_EXPORT SPRESULT  SP_API SP_wcdmaLMT_Init(SP_HANDLE hDiagPhone);
SP_EXPORT SPRESULT  SP_API SP_wcdmaLMT_Start(SP_HANDLE hDiagPhone, const PC_WCDMA_LMT_START_T* pStart);
SP_EXPORT SPRESULT  SP_API SP_wcdmaLMT_Stop(SP_HANDLE hDiagPhone);
SP_EXPORT SPRESULT  SP_API SP_wcdmaLMT_GetResult(SP_HANDLE hDiagPhone, const PC_WCDMA_LMT_GETRLT_REQ_T* pReq, PC_WCDMA_LMT_GETRLT_RLT_T* pRlt);

//end


//////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                              //
//                                            V3                                                //
//                                                                                              //
//////////////////////////////////////////////////////////////////////////////////////////////////
// v3 begin

#define RF_ANT_PRIMARY                  0
#define RF_ANT_DIVERSITY                1
#define RF_ANT_PRIMARY_AND_DIVERSITY    2





typedef enum
{
    RF_WCD_TX_HIGH_MODE = 0,
    RF_WCD_TX_MID_MODE,
    RF_WCD_TX_LOW_MODE,
    RF_WCD_TX_MAX_MODE
}RF_WCD_TX_MODE_E;

typedef enum
{
    RF_WCD_TX_CMD_MASK_ENABLE_PDET     = 0x0001,
    RF_WCD_TX_CMD_MASK_ENABLE_DCDC     = 0x0002,
    RF_WCD_TX_CMD_MASK_DCDC_CTRL_TYPE  = 0x0004,
    RF_WCD_TX_CMD_MASK_DAC_OUTPUT_DC   = 0x0008,
    RF_WCD_TX_CMD_MASK_ENABLE_INTERNAL = 0x0010,
}CAL_WCD_TX_CMD_MASK_E;

typedef enum
{
    RF_WCD_OP_OFF = 0,      
    RF_WCD_OP_ON,           
    RF_WCD_OP_SET_GAIN,     
    RF_WCD_OP_READ_PDET,    
    RF_WCD_OP_READ_RSSI,    
    RF_WCD_OP_MAX
}RF_WCD_OP_TYPE_E;

typedef enum
{
    RF_WCD_ALGO_V0 = 0,
    RF_WCD_ALGO_V1,
    RF_WCD_ALGO_V2,
    RF_WCD_ALGO_V3,
    RF_WCD_ALGO_V4,
    RF_WCD_ALGO_MAX
}RF_WCD_ALGO_VERSION_E;

typedef enum
{
    RF_WCD_STAGE0 = 0,
    RF_WCD_STAGE1,
    RF_WCD_STAGE2,
    RF_WCD_STAGE3,
    RF_WCD_STAGE4,
    RF_WCD_STAGE_MAX
}RF_WCD_STATE_E;

typedef enum
{
    RF_WCD_CMD_SET_RX_GAIN_TYPE = 0,
    RF_WCD_CMD_QUERY_IRR_VERSION,
    RF_WCD_CMD_MAX
}RF_WCD_COM_CMD_E;

typedef enum
{
    RF_WCD_TX_RX_SEQ_RLT_PDET = 0,
    RF_WCD_TX_RX_SEQ_RLT_RX_RSSI,
    RF_WCD_TX_RX_SEQ_RLT_TX_RSSI,
    RF_WCD_TX_RX_SEQ_RLT_TX_RSSI_DBG,
    RF_WCD_TX_RX_SEQ_RLT_MAX
}CAL_WCD_TXRX_SEQ_RLT_TYPE_E;

typedef enum
{
    NST_WCD_RLT_INVLID = 0,
    NST_WCD_RLT_RX_LEVEL,
    NST_WCD_RLT_RX_SEBER,
    NST_WCD_RLT_MAX
}NST_WCD_RLT_TYPE_E;

typedef enum
{
    NST_WCD_FST_RX_PRI_LEVEL_MASK = (1<<0),
    NST_WCD_FST_RX_DIV_LEVEL_MASK = (1<<1),
    NST_WCD_FST_TX_MAX_POWER_MASK = (1<<2),
    NST_WCD_FST_TX_MIN_POWER_MASK = (1<<3),
    NST_WCD_FST_RX_BER_MASK = (1<<4)
}NST_WCD_FST_MEAS_MASK_E;

typedef enum
{
    NST_WCD_NORMAL_PWR = 0,
    NST_WCD_CTRL_PWR = 1
}NST_WCD_TPC_CTRL_E;

typedef enum
{
    NST_WCD_NORMAL = 0,
    NST_WCD_LMT,
}NST_WCD_MODE_TYPE_E;

/// common command
typedef struct
{
    uint32 type;
    uint32 param[5];
}PC_CAL_WCD_COM_CMD_REQ_T;

typedef struct  
{
    uint32 status;
    uint32 result[5];
}PC_CAL_WCD_COM_CMD_RLT_T;

/// afc
typedef struct
{
    uint32 cdac;
    uint32 cafc;
    uint32 param[4];
}PC_CAL_WCD_AFC_REQ_T;

typedef struct  
{
    uint32 status;
    uint32 result[2];
}PC_CAL_WCD_AFC_RLT_T;

/// tx
typedef struct
{
    SP_BAND_INFO  eBand;
    uint8   channel;
    uint8   ant;
    RF_WCD_OP_TYPE_E  op_type;
    uint16  uarfcn;
    RF_WCD_TX_MODE_E  mode;
    CAL_WCD_TX_CMD_MASK_E  cmd_mask;
    uint16  dcdc_value;
    uint16  gain_index;
    uint16  iq_com;
    uint16  param[3];
}PC_CAL_WCD_TX_REQ_T;

typedef struct  
{
    uint32 status;
    uint32 gain_code;
    uint32 pdet_value[3];
    uint32 dcdc_value;
    uint32 result[4];
}PC_CAL_WCD_TX_RLT_T;

/// rx
typedef struct
{
    SP_BAND_INFO  eBand;
    uint8   channel;
    uint8   ant;
    RF_WCD_OP_TYPE_E  op_type;
    uint16  uarfcn;
    uint16  pri_gain_index;
    uint16  div_gain_index;
    uint16  param[4];
}PC_CAL_WCD_RX_REQ_T;

typedef struct
{
    uint32 status;
    uint32 pri_gain_code;
    uint32 div_gain_code;
    uint32 pri_rfic_rssi;
    uint32 div_rfic_rssi;
    uint32 pri_dfe_rssi;
    uint32 div_dfe_rssi;
    uint32 result[4];
}PC_CAL_WCD_RX_RLT_T;

/// irr
typedef struct
{
    uint32 algo_ver;
    uint32 param[4];
}PC_CAL_WCD_IRR_REQ_T;

typedef struct
{
    uint32 status;
    uint32 result[4];
}PC_CAL_WCD_IRR_RLT_T;

/// txrx
typedef struct
{
    uint16 pri_gain_index;
    uint16 div_gain_index;
}PC_CAL_WCD_RX_ENTRY_T;

typedef struct
{
    uint16  start_gain_index;
    uint16  gain_index_step;
    uint8   step_num;
    uint8   mode;
    uint16  dcdc_value;
}PC_CAL_WCD_TX_ENTRY_T;

typedef struct
{
    uint8   band;
    uint8   rx_channel;
    uint8   tx_channel;
    uint8   reserved;
    uint16  rx_cnt;
    uint16  tx_cnt;
    uint16  rx_uarfcn;
    uint16  tx_uarfcn;
}PC_CAL_WCD_BAND_ENTRY_T;

typedef struct
{
    uint8   interval;
    uint8   inter_cnt_change_ch;
    uint8   version;
    uint8   reserved;
    uint8   ant;
    uint8   dft_rx_pri_gain_index;
    uint8   dft_rx_div_gain_index;
    RF_WCD_TX_MODE_E   dft_tx_mode;
    uint16  dft_tx_gain_index;
    uint16  dft_tx_dcdc_value;
    CAL_WCD_TX_CMD_MASK_E  tx_cmd_mask;
    uint16  band_total_cnt;
    uint16  rx_total_cnt;
    uint16  tx_total_cnt;
    PC_CAL_WCD_BAND_ENTRY_T* band;      // PC_CAL_WCD_BAND_ENTRY_T
    PC_CAL_WCD_RX_ENTRY_T* rx;          // PC_CAL_WCD_RX_ENTRY_T
    PC_CAL_WCD_TX_ENTRY_T* tx;          // PC_CAL_WCD_TX_ENTRY_T
}PC_CAL_WCD_TXRX_SEQ_T;

typedef struct
{
    PC_CAL_WCD_TXRX_SEQ_T config;
}PC_CAL_WCD_TXRX_SEQ_REQ_T;

typedef struct
{   
    uint32 status;
    uint32 result[2];
}PC_CAL_WCD_TXRX_SEQ_RLT_T;

/// txrx result
typedef struct
{
    CAL_WCD_TXRX_SEQ_RLT_TYPE_E type;
    uint32 param[2];
}PC_CAL_WCD_TXRX_RLT_REQ_T;

typedef struct  
{
    uint16 pdet[3];
}PC_CAL_WCD_TX_PDET_GROUP_T;

typedef struct  
{
    uint32 pdet_cnt;
    PC_CAL_WCD_TX_PDET_GROUP_T* pdet;
}PC_CAL_WCD_TX_PDET_SEQ_T;

typedef struct
{
    uint16 pri_rssi;
    uint16 div_rssi;
}PC_CAL_WCD_RX_RSSI_GROUP_T;

typedef struct  
{
    uint32 rssi_cnt;
    PC_CAL_WCD_RX_RSSI_GROUP_T* rssi;
}PC_CAL_WCD_RX_RSSI_SEQ_T;

typedef struct  
{
    uint16 rssi;
}PC_CAL_WCD_TX_RSSI_GROUP_T;

typedef struct
{
    uint32 rssi_cnt;
    PC_CAL_WCD_TX_RSSI_GROUP_T* rssi;
}PC_CAL_WCD_TX_RSSI_SEQ_T;

typedef struct  
{
    uint8   band;
    uint8   tx_gain_mode;
    uint16  tx_dcdc_index;
    uint16  tx_gain_index;
    uint16  tx_uarfcn;
    uint32  rx_pri_rssi_gain_index;
    uint16  rx_pri_gain_index_db_delta;
    uint16  rx_pri_gain_code;
}PC_CAL_WCD_TX_RSSI_DEBUG_GROUP_T;

typedef struct
{
    uint32 debug_cnt;
    PC_CAL_WCD_TX_RSSI_DEBUG_GROUP_T* debug;
}PC_CAL_WCD_TX_RSSI_DEBUG_SEQ_T;

typedef struct
{
    uint32 status;
    uint32 len;
    uint32 data;
}PC_CAL_WCD_TXRX_RLT_RLT_T;

/// band query
typedef struct
{
    uint32 param[2];
}PC_CAL_WCD_BAND_QUERY_REQ_T;

typedef struct
{
    uint32 status;
    uint32 band_bitmap; // bit0~bit31 means band1 - band32
    uint32 result[2];
}PC_CAL_WCD_BAND_QUERY_RLT_T;

/// non-signal
/// active/deactive
typedef struct
{
    uint32 param;
}PC_NST_WCD_ACTIVE_REQ_T;

typedef struct
{
    uint32 status;
    uint32 result;
}PC_NST_WCD_ACTIVE_RLT_T;
/// nst start
typedef struct
{
    uint32 dl_uarfcn;
    SP_BAND_INFO band;
    uint32 rx_channel;
    uint32 tx_channel;
    uint32 slot_format;
    uint32 pgc;
    uint32 channel_code;
    uint32 tpc_algo;
    uint32 tpc_step_size;
    uint32 scrambling_code_num;
    uint32 reserved[20];
}PC_NST_WCD_START_REQ_T;

typedef struct
{
    uint32 status;
    uint32 result[2];
}PC_NST_WCD_START_RLT_T;
/// reconfig
typedef struct
{
    uint32  slot_format;
    uint32  channel_code;
    uint32  tpc_algo;
    uint32  tpc_step_size;
    uint32  scrambling_code_num;
    NST_WCD_TPC_CTRL_E  power_type;
    int32   power_value;
    uint32  reserved[20];    
}PC_NST_WCD_RECONFIG_REQ_T;

typedef struct
{
    uint32 status;
    uint32 result[2];
}PC_NST_WCD_RECONFIG_RLT_T;

/// stop
typedef struct
{
    uint32 dummy;
}PC_NST_WCD_STOP_REQ_T;

typedef struct
{
    uint32 status;
    uint32 result[2];
}PC_NST_WCD_STOP_RLT_T;

/// start se-ber
typedef struct  
{
    uint16  ant;
    uint16  padding;
    uint32  total_bit_num;
    uint32  param[2];
}PC_NST_WCD_START_SEBER_REQ_T;

typedef struct
{
    uint32 status;
    uint32 result[2];
}PC_NST_WCD_START_SEBER_RLT_T;

/// get result
typedef struct
{
    NST_WCD_RLT_TYPE_E  type;
    uint16  ant;
    uint32  param[32];
}PC_NST_WCD_GET_RLT_REQ_T;

typedef struct
{
    uint32 status;
    int32 pri_rscp;
    int32 pri_rssi;
    int32 div_rscp;
    int32 div_rssi;
}PC_NST_WCD_GET_RLT_RSCP_T;

typedef struct
{
    uint32 status;
    uint32 se_ber_error;
    uint32 se_ber_status;
}PC_NST_WCD_GET_RLT_SEBER_T;


/// lmt

typedef struct
{
    uint32 seg_num;
    uint32 slot_format;
    uint32 pgc;
    uint32 scrambling_code_num;
    uint32 channel_code;
    uint32 tpc_algo;
    uint32 tpc_step_size;
}PC_NST_WCD_FST_PARAM_T;

typedef struct  
{
    uint32  dl_uarfcn;
    uint32  band;
    uint32  rx_channel;
    uint32  tx_channel;
    uint32  total_length;
    uint32  tx_frames_offset;
    uint32  tx_length;
    int32   tx_power_q4;
    uint32  total_seber_num;
    uint32  measure_type_mask;
}PC_NST_WCD_FST_SEG_T;

typedef struct
{
    PC_NST_WCD_FST_PARAM_T param;
    PC_NST_WCD_FST_SEG_T* seg;
}PC_NST_WCD_FST_START_REQ_T;

typedef struct
{
    uint32 status;
    uint32 result[2];
}PC_NST_WCD_FST_START_RLT_T;

/// lmt get result
typedef struct  
{
    NST_WCD_RLT_TYPE_E type;
    uint32 reserved[10];
}PC_NST_WCD_FST_GET_RLT_REQ_T;

typedef struct  
{
    uint32  seg_index;
    uint16  pri_rssi;
    uint16  pri_rscp;
    uint16  div_rssi;
    uint16  div_rscp;
}PC_NST_WCD_FST_GET_RLT_RSCP_T;

typedef struct  
{
    uint32  seg_index;
    uint32  se_ber_error;
    uint32  total_block;
}PC_NST_WCD_FST_GET_RLT_SEBER_T;

typedef struct  
{
    uint32 status;
    uint32 type;
    uint32 seg_count;
    uint32 data;
}PC_NST_WCD_FST_GET_RLT_RLT_T;

////////////////////////////////////////////////////////nv structure////////////////////////////////////////////////////////////////
/// download 
typedef struct  
{
    uint8   band_num;
    uint8   diversity_enable;
    uint8   upa_limit_power_en;
    uint8   update_prach_power_en;
    uint8   reserved1[12];
    uint16  max_tx_power;
    uint16  min_tx_power;
    uint16  pa_adjust_h_m;
    uint16  pa_adjust_m_l;
    uint16  pa_adjust_h_l;
    uint16  max_prach_power;
    uint16  upa_limit_power;
    uint16  reserved2[9];
}PC_WCD_DL_BAND_INFOR_ENTRY_T;

typedef struct
{
    PC_WCD_DL_BAND_INFOR_ENTRY_T band[10];
}PC_WCD_DL_BAND_INFOR_T;

typedef struct  
{
    uint8   hdet_enable;
    uint8   dcdc_enable;
    uint8   dcdc_continuous_enable;
    uint8   reserved[9];
}PC_WCD_DL_TX_COM_CFG_T;

typedef struct
{
    uint16  hdet_up_limit;
    uint16  hdet_down_limit;
    uint16  reserved[8];
}PC_WCD_DL_TX_COM_CFG_BAND_ENTRY_T;

typedef struct  
{
    PC_WCD_DL_TX_COM_CFG_BAND_ENTRY_T band[10];
}PC_WCD_DL_TX_COM_CFG_BAND_T;

typedef struct  
{
    uint8   high_start_power;
    uint8   high_end_power;
    uint8   mid_start_power;
    uint8   mid_end_power;
    uint8   low_start_power;
    uint8   low_end_power;
    uint8   reserved[2];
}PC_WCD_DL_TX_PA_SW_POINT_ENTRY_T;

typedef struct
{
    PC_WCD_DL_TX_PA_SW_POINT_ENTRY_T band[10];
}PC_WCD_DL_TX_PA_SW_POINT_T;

typedef struct
{
    uint8 start_power;
    uint8 end_power;
    uint8 dcdc_index;
    uint8 reserved;
}PC_WCD_DL_TX_PA_DCDC_CFG_ENTRY_T;

typedef struct  
{
    uint8   high_used;
    uint8   mid_used;
    uint8   low_used;
    uint8   reserved;
    PC_WCD_DL_TX_PA_DCDC_CFG_ENTRY_T    high[4];
    PC_WCD_DL_TX_PA_DCDC_CFG_ENTRY_T    mid[4];
    PC_WCD_DL_TX_PA_DCDC_CFG_ENTRY_T    low[4];
}PC_WCD_DL_TX_PA_DCDC_CFG_BAND_ENTRY_T;
typedef struct
{
    PC_WCD_DL_TX_PA_DCDC_CFG_BAND_ENTRY_T   band[10];
}PC_WCD_DL_TX_PA_DCDC_CFG_T;
typedef struct
{
    uint16  power;
    uint16  dcdc_value;
    uint16  dcdc_power_comp;
}PC_WCD_DL_TX_PA_DCDC_CONTINUOUS_ENTRY_T;
typedef struct  
{
    uint16  dcdc_count;
    PC_WCD_DL_TX_PA_DCDC_CONTINUOUS_ENTRY_T dcdc[50];
}PC_WCD_DL_TX_PA_DCDC_CONTINUOUS_MODE_ENTRY_T;
typedef struct
{
    uint16  dcdc_status;
    PC_WCD_DL_TX_PA_DCDC_CONTINUOUS_MODE_ENTRY_T mode[3];
}PC_WCD_DL_TX_PA_DCDC_CONTINUOUS_BAND_ENTRY_T;
typedef struct
{
    PC_WCD_DL_TX_PA_DCDC_CONTINUOUS_BAND_ENTRY_T    band[10];
}PC_WCD_DL_TX_PA_DCDC_CONTINUOUS_T;
typedef struct
{
    uint8   gain_index;
    uint8   cell_power;
    uint8   start_index;
    uint8   end_index;
}PC_WCD_DL_RX_POINT_ENTRY_T;

typedef struct  
{
    uint8   gain_index;
    uint8   cell_power;
    uint8   gain_start_index;
    uint8   gain_end_index;
}PC_WCD_DL_IRR_POINT_ENTRY_T;

typedef struct
{
    uint16  reserved;
    uint16  freq_offset;
    uint16  target_rssi;
    uint16  gain_count;
    PC_WCD_DL_IRR_POINT_ENTRY_T point[5];
}PC_WCD_DL_IRR_POINT_T;

typedef struct
{
    uint8   pri_lna_type;
    uint8   div_lna_type;
    uint8   reserved[2];
    uint16  irr_enable;
    uint16  irr_channel;
    uint8   same_gain_start;
    uint8   same_gain_end;
    uint8   pri_noise_index_start;
    uint8   div_noise_index_start;
    PC_WCD_DL_IRR_POINT_T pri_irr;
    PC_WCD_DL_IRR_POINT_T div_irr;
    uint32  pri_index_num;
    uint32  pri_ref_rssi_up;
    uint32  pri_ref_rssi_down;
    uint32  pri_ref_rssi;
    PC_WCD_DL_RX_POINT_ENTRY_T  pri_cali_point[10];
    uint32  div_index_num;
    uint32  div_ref_rssi_up;
    uint32  div_ref_rssi_down;
    uint32  div_ref_rssi;
    PC_WCD_DL_RX_POINT_ENTRY_T  div_cali_point[10];
}PC_WCD_DL_RX_ENTRY_T;
typedef struct
{
    PC_WCD_DL_RX_ENTRY_T    band[10];
}PC_WCD_DL_RX_T;
/// calibration
typedef struct
{
    uint8   band_num;
    uint8   dl_freq_num;
    uint8   dl_gain_num;
    uint8   dl_noise_num;
    uint8   dl_freq_num_div;
    uint8   dl_gain_num_div;
    uint8   dl_noise_num_div;
    uint8   ul_freq_num;
    uint8   ul_mod_num;
    uint8   ul_high_gain_max_power;
    uint8   ul_high_gain_min_power;
    uint8   ul_high_gain_start_index;
    uint8   ul_high_gain_end_index;
    uint8   ul_mid_gain_max_power;
    uint8   ul_mid_gain_min_power;
    uint8   ul_mid_gain_start_index;
    uint8   ul_mid_gain_end_index;
    uint8   ul_low_gain_max_power;
    uint8   ul_low_gain_min_power;
    uint8   ul_low_gain_start_index;
    uint8   ul_low_gain_end_index;
    uint8   ul_hdt_count;
    uint8   ul_max_power_enable;
    uint8   ul_max_power_high;
    uint8   ul_max_power_low;
    uint8   ul_calc_slop_between_chan;
    uint8   dl_freq_sweep_num;
    uint8   reserved0;
    uint8   coefC0;
    uint8   coefD0;
    uint8   cali_ver_l;
    uint8   cali_ver_h;
    uint8   reserved[32];
}PC_WCD_CAL_BAND_INFOR_ENTRY_T;
typedef struct  
{
    PC_WCD_CAL_BAND_INFOR_ENTRY_T    band[10];
}PC_WCD_CAL_BAND_INFOR_T;

typedef struct
{
    uint16  iq_rssi[35];
    uint8   sbdc_comp_p5m[35];
    uint8   sbdc_comp_n5m[35];
    uint8   cal_uarfcn;
    uint8   reserved[7];
}PC_WCD_CAL_AGC_FREQ_ENTRY_T;
typedef struct
{
    uint16  count;
    uint16  reserved;
    uint16  dl_uarfcn[360];
    uint8   slope_index[360];
}PC_WCD_CAL_AGC_SLOPE_COMP_ENTRY_T;

typedef struct
{
    PC_WCD_CAL_AGC_FREQ_ENTRY_T freq[15];
}PC_WCD_CAL_AGC_PRI_FREQ_T;

typedef struct
{
    PC_WCD_CAL_AGC_FREQ_ENTRY_T freq[15];
}PC_WCD_CAL_AGC_DIV_FREQ_T;

typedef struct
{
    PC_WCD_CAL_AGC_PRI_FREQ_T pri_freq;
    PC_WCD_CAL_AGC_DIV_FREQ_T div_freq;
    PC_WCD_CAL_AGC_SLOPE_COMP_ENTRY_T   slope_comp;
}PC_WCD_CAL_AGC_BAND_ENTRY_T;

typedef struct
{
    PC_WCD_CAL_AGC_BAND_ENTRY_T band[10];
}PC_WCD_CAL_AGC_T;

typedef struct
{
    uint16  control_word[92];
    uint16  reserved[3];
    uint16  cal_uarfcn;
}PC_WCD_CAL_APC_FREQ_GAIN_ENTRY_T;

typedef struct
{
    uint16  power;
    uint16  hdet;
}PC_WCD_CAL_APC_HDET_ENTRY_T;

typedef struct  
{
    uint16  hdet_range;
    uint16  hdet_h2m_delta;
    uint16  hdet_m2l_delta;
    uint16  reserved;
    PC_WCD_CAL_APC_HDET_ENTRY_T hdet[9];
}PC_WCD_CAL_APC_FREQ_HDET_ENTRY_T;

typedef struct
{
    PC_WCD_CAL_APC_FREQ_GAIN_ENTRY_T    gain;
    PC_WCD_CAL_APC_FREQ_HDET_ENTRY_T    hdet;
}PC_WCD_CAL_APC_FREQ_ENTRY_T;

typedef struct
{
    PC_WCD_CAL_APC_FREQ_ENTRY_T freq[20];
}PC_WCD_CAL_APC_BAND_ENTRY_T;
typedef struct
{
    PC_WCD_CAL_APC_BAND_ENTRY_T band[10];
}PC_WCD_CAL_APC_T;

typedef struct  
{
    uint16  coef_p;
    uint16  coef_k;
    uint16  coef_g;
    uint16  reserved;
}PC_WCD_CAL_IRR_LNA_ENTRY_T;

typedef struct  
{
    PC_WCD_CAL_IRR_LNA_ENTRY_T lna[5];
}PC_WCD_CAL_IRR_T;

////////////////////////////////////////////////////////interface////////////////////////////////////////////////////////////////
/// calibration
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_CalActive(SP_HANDLE hDiagPhone, BOOL bActive);
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_ComCmd(SP_HANDLE hDiagPhone, const PC_CAL_WCD_COM_CMD_REQ_T* pReq, PC_CAL_WCD_COM_CMD_RLT_T* pRlt);
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_SetAfc(SP_HANDLE hDiagPhone, const PC_CAL_WCD_AFC_REQ_T* pReq, PC_CAL_WCD_AFC_RLT_T* pRlt);
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_SetTx(SP_HANDLE hDiagPhone, const PC_CAL_WCD_TX_REQ_T* pReq, PC_CAL_WCD_TX_RLT_T* pRlt);
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_SetRx(SP_HANDLE hDiagPhone, const PC_CAL_WCD_RX_REQ_T* pReq, PC_CAL_WCD_RX_RLT_T* pRlt);
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_SetIrr(SP_HANDLE hDiagPhone, const PC_CAL_WCD_IRR_REQ_T* pReq, PC_CAL_WCD_IRR_RLT_T* pRlt);
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_SetTxRx(SP_HANDLE hDiagPhone, const PC_CAL_WCD_TXRX_SEQ_REQ_T* pReq, PC_CAL_WCD_TXRX_SEQ_RLT_T* pRlt);
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_GetTxRx(SP_HANDLE hDiagPhone, const PC_CAL_WCD_TXRX_RLT_REQ_T* pReq, PC_CAL_WCD_TXRX_RLT_RLT_T* pRlt);
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_QueryBand(SP_HANDLE hDiagPhone, const PC_CAL_WCD_BAND_QUERY_REQ_T* pReq, PC_CAL_WCD_BAND_QUERY_RLT_T* pRlt);
/// non-signal
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_NstActive(SP_HANDLE hDiagPhone, BOOL bActive);
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_NstStart(SP_HANDLE hDiagPhone, const PC_NST_WCD_START_REQ_T* pReq, PC_NST_WCD_START_RLT_T* pRlt);
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_NstReconfig(SP_HANDLE hDiagPhone, const PC_NST_WCD_RECONFIG_REQ_T* pReq, PC_NST_WCD_RECONFIG_RLT_T* pRlt);
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_NstStop(SP_HANDLE hDiagPhone, const PC_NST_WCD_STOP_REQ_T* pReq, PC_NST_WCD_STOP_RLT_T* pRlt);
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_NstStartSeBer(SP_HANDLE hDiagPhone, const PC_NST_WCD_START_SEBER_REQ_T* pReq, PC_NST_WCD_START_SEBER_RLT_T* pRlt);
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_NstGetRscp(SP_HANDLE hDiagPhone, const PC_NST_WCD_GET_RLT_REQ_T* pReq, PC_NST_WCD_GET_RLT_RSCP_T* pRlt);
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_NstGetSeber(SP_HANDLE hDiagPhone, const PC_NST_WCD_GET_RLT_REQ_T* pReq, PC_NST_WCD_GET_RLT_SEBER_T* pRlt);
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_NstSetMode(SP_HANDLE hDiagPhone, NST_WCD_MODE_TYPE_E eMode);
/// lmt
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_NstFstStart(SP_HANDLE hDiagPhone, const PC_NST_WCD_FST_START_REQ_T* pReq, PC_NST_WCD_FST_START_RLT_T* pRlt);
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_NstFstGetRlt(SP_HANDLE hDiagPhone, const PC_NST_WCD_FST_GET_RLT_REQ_T* pReq, PC_NST_WCD_FST_GET_RLT_RLT_T* pRlt);

SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_Save2Flash(SP_HANDLE hDiagPhone);
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_LoadCalFlag(SP_HANDLE hDiagPhone, uint16* pTestFlag);
SP_EXPORT SPRESULT    SP_API SP_ModemV3_WCDMA_SaveCalFlag(SP_HANDLE hDiagPhone, uint16 nTestFlag);
// v3 end
///////////////////////////////////End////////////////////////////////////////////////////////////


/// v3 common
typedef struct
{
    uint32 type;
    uint32 param[5];
}PC_RFB_COM_DEBUG_CMD_REQ_T;

typedef struct
{
    uint32 status;
    uint32 type;
    uint32 result[5];
}PC_RFB_COM_DEBUG_CMD_RLT_T;

typedef struct
{
    uint32 type;
    uint32 param[5];
}PC_RFB_COM_CAPTURE_DATA_REQ_T;

typedef struct
{
    uint32 status;
    uint32 len;
    uint32 result[5];
}PC_RFB_COM_CAPTURE_DATA_RLT_T;

typedef struct
{
    uint32 len;
    uint32 offset;
}PC_RFB_COM_CAPTURE_DATA_READ_REQ_T;

typedef struct
{
    uint32  status;
    uint32  len;
    uint8   data[2000];
}PC_RFB_COM_CAPTURE_DATA_READ_RLT_T;

SP_EXPORT SPRESULT    SP_API SP_rfbDebugCmd(SP_HANDLE hDiagPhone, const PC_RFB_COM_DEBUG_CMD_REQ_T* pReq, PC_RFB_COM_DEBUG_CMD_RLT_T* pRlt);
SP_EXPORT SPRESULT    SP_API SP_rfbCaptureDataLen(SP_HANDLE hDiagPhone, const PC_RFB_COM_CAPTURE_DATA_REQ_T* pReq, PC_RFB_COM_CAPTURE_DATA_RLT_T* pRlt);
SP_EXPORT SPRESULT    SP_API SP_rfbReadData(SP_HANDLE hDiagPhone, const PC_RFB_COM_CAPTURE_DATA_READ_REQ_T* pReq, PC_RFB_COM_CAPTURE_DATA_READ_RLT_T* pRlt);
/// v3 common end


#if _MSC_VER > 1000
#pragma endregion  
#endif

#if _MSC_VER > 1000
#pragma region LTE_API
#endif
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///
///                                                    LTE 
///
//////////////////////////////////////////////////////////////////////////
//define
#define MAX_PC_LTE_APC_CHANNEL_NUM     (40) 
#define MAX_PC_LTE_APC_APT_NUM         (10)

#define MAX_PC_LTE_AGC_CHANNEL_NUM     (40) 
#define MAX_PC_LTE_AGC_GAIN_NUM        (10)
#define MAX_PC_LTE_AGC_RSSI_NUM        (800)

#define MAX_PC_LTE_IRR_REG_NUMBER      (200)
#define MAX_PC_LTE_FDIQ_BAND_NUMBER    (10)

#define MAX_PC_TE_PDT_CHANNEL_NUM      (90)
#define MAX_PC_LTE_PDT_POINT_NUM       (6)
#define MAX_PC_LTE_PDT_VALUE_NUM       (1620)

#define MAX_PC_LTE_TX_DC_ARFCN_NUM     (20)

#define MAX_PC_LTE_NV_LEN              (18200)
#define MAX_PC_LTE_NV_LEN_V2           (18200)
#define MAX_PC_LTE_NV_LEN_V3           (10000)

#define MAX_PC_LTE_NST_ARFCN_NUM       (20)
#define MAX_PC_LTE_NST_TX_NUM          (20)

// LTE TEST FLAG 
#define CALI_FLAG_LTE_AFC_TDD        (0x0001)
#define CALI_FlAG_LTE_AGC_TDD        (0x0002)
#define CALI_FLAG_LTE_APC_TDD        (0x0004)
#define CALI_FLAG_LTE_AFC_FDD        (0x0008)
#define CALI_FlAG_LTE_AGC_FDD        (0x0010)
#define CALI_FLAG_LTE_APC_FDD        (0x0020)

#define FINAL_FLAG_LTE_TDD          (0x1000)
#define ANT_FLAG_LTE_TDD            (0x2000)
#define FINAL_FLAG_LTE_FDD          (0x4000)
#define ANT_FLAG_LTE_FDD            (0x8000)
//////////////////////////////////////////////////////////////////////////

typedef enum
{
    PCS_AGC = 0,

}FLAG_Index;

typedef enum
{
    LTE_RF_ANT_MAIN      = 0x01,
    LTE_RF_ANT_DIVERSITY = 0x02,
    MAX_LTE_RF_ANTENNA

} LTE_RF_ANTENNA_E;

typedef struct
{
    LTE_BW_E eBW;
    uint16   nMainOrDiv;
    uint16   nArfcn;
    uint16   nPa_mode;
    uint16   nApt_value;
    uint16   nAfc_value;
    uint16   nGainFactor;
    int32    reserved[4];
} PC_LTE_AFC_CW_T;


typedef struct 
{
    unsigned short  nArfcn;                 //channel
    unsigned short  indicator;              // Band Indicator
    unsigned short  nOffset;                // freq Offset(Hz)
    unsigned short  afcType;                // Crystal Type
    unsigned short  RxWord;                 // RX word
    unsigned short  CdacMin;                //  Dcxo Min Cdac
    unsigned short  CadcMax;                //  Dcxo Max Cdac
    unsigned short  Afc0;                   //  the Cafc word when we Calibrate CDAC;
    unsigned short  Afc1;                   //   AFC1        
    unsigned short  Afc2;                   //   AFC2       
    unsigned short  Reserved[2];            //
}PC_LTE_AFC_DL_T;

typedef struct
{
    unsigned int     Rssi;                      // 手机返回的Rssi值
    unsigned short   Cdac ;                     // Dcxo 校准之后的Cdac值
    unsigned short   Cafc;                      //  afc值
    unsigned int     FreqError;                 // 计算后的频偏 
    unsigned short   Slope;                     // 斜率
    unsigned short   reserved;         
}PC_LTE_AFC_DL_RESULT_T;

typedef struct 
{
    unsigned short TxWord;       
    unsigned char PaMode;
    unsigned char Apt;
    unsigned char RbNumber;
    unsigned char RbPosition; 
    unsigned char MODULATIONS; // 1:BPSK 2:QPSK 4:QAM16 6:QAM64
    unsigned char subframe[10]; //reserved    Not Use 
}PC_FDT_CALI_TX_struct;

typedef struct 
{
    unsigned short AGC_index;     
    unsigned char subframe[10]; //reserved
}PC_FDT_CALI_RX_struct;

typedef struct
{
    unsigned int      Arfcn;            //Lte channel 
    unsigned char     BandIndicator;    // Band28 Indicator   0:Normal  1: Band28
    unsigned char     cc;               // default :0    not use;
    unsigned char     ant;  //reserved; 
    unsigned char     Mode;             // TestMode    // 0:off 1:Tx 2:Rx 3:RTX
    unsigned char     Bw;
    PC_FDT_CALI_TX_struct    Tx_Config;            
    PC_FDT_CALI_RX_struct    Rx_Config;
}PC_LTE_CALI_LTE_TRX_ALWAYS_ON;

typedef struct
{
    unsigned int   nChannel;  
    unsigned int   eBW;  
    unsigned short nMainOrDiv;   
    unsigned short nFactorStep;  
    unsigned short nAfcVal;      
    unsigned short nPaMode;  
    unsigned short nApt_value;   
    unsigned short nCdac;    
    unsigned short Modulation;   //1 BPSK, 2 QPSK, 4 16QAM  6 64QAM
    unsigned short RbPos;   
    unsigned short RbNum;
    unsigned short nTxNum; 
    int32 reserved[4];
}PC_LTE_CALI_UL_AFC_T;

typedef struct
{
    unsigned short status;
    unsigned short Subframe;
    unsigned short mode;    //0:read one SPI; 1:read all SPI; 2:write one SPI
    unsigned short address;
    unsigned short DateLength;
    unsigned short data[1024];
}PC_LTE_SPI;

typedef struct 
{
    uint32   status;
    uint32   RSSI[2];
}PC_LTE_TRX_RSSI_T;

typedef struct
{ 
    uint16 nArfcn;	           
    uint16 nAgcArrNum;       
    uint16 nAgcRxArr[MAX_PC_LTE_AGC_GAIN_NUM];      
} LTE_FDT_RX_ARFCN_T;

typedef struct
{
    uint32   nChannelNum;     
    LTE_BW_E eBW;                
    uint16   nTrig;   
    uint16   nAfcVal;
    LTE_FDT_RX_ARFCN_T AFRCN[MAX_PC_LTE_AGC_CHANNEL_NUM];	
    uint16   afc1;
    uint16   afc2;
    int32    reserved[3];
    uint8    BandIndicator[MAX_PC_LTE_AGC_CHANNEL_NUM];

} PC_LTE_FDT_RX_T;


typedef struct
{
    uint32 nChannelNum;
    uint32  RSSI[MAX_PC_LTE_AGC_RSSI_NUM];	
    int32  FreqDelta[2];
    int32  reserved[2];
} PC_LTE_FDT_RX_RESULT_T;


typedef struct
{
    uint16 nStartFactor;
    uint16 nApt_value;  
    uint16 nPa_mode;    
    uint16 nTxNum;
} LTE_FDT_TX_CONFIG_T;

typedef struct
{
    uint16 nArfcn;
    uint16 nTxArryNum;
    LTE_FDT_TX_CONFIG_T TX_config[MAX_PC_LTE_APC_APT_NUM];
} LTE_FDT_TX_ARFCN_T;

typedef struct
{
    LTE_BW_E           eBW;
    uint16             nMainOrDiv;
    uint16             nFactorStep;
    uint16             nAfcVal;
    uint16             nChanNum;
    LTE_FDT_TX_ARFCN_T ArfcnGroup[MAX_PC_LTE_APC_CHANNEL_NUM];
    int32              reserved[4];
    uint8              BandIndicator[MAX_PC_LTE_APC_CHANNEL_NUM];
} PC_LTE_FDT_TX_T;

//AGC V2

typedef struct
{
	unsigned short RxIndex : 7;
	unsigned short Reserved : 9;
//	uint16 Reserv;
}PC_LTE_AGC_V2_POINT_T;

typedef struct
{
	unsigned short Arfcn;
	unsigned char Indicator;
	unsigned char PointNumber;
}PC_LTE_AGC_V2_CHANNEL_T;
typedef struct
{
	unsigned short Arfcn;
	unsigned char Indicator;
	unsigned char Voltage : 6;
	unsigned char PaMode : 2;
	unsigned short Word;
	unsigned char Cc : 4;
	unsigned char Ant : 4;
	unsigned char Reserved;
}PC_LTE_AGC_V2_TRIGGER_T;

typedef struct
{
	unsigned char HeaderSize;
	unsigned char Version;
	unsigned char ChannelSize;
	unsigned char ChannelNumber;
	unsigned short ChannelOffset;
	unsigned char Bw;
	unsigned char PointSize;
	unsigned short PointNumber;
	unsigned short PointOffset;
	unsigned short TriggerOffset;
	unsigned char TriggerSize;
	unsigned char Cc;
	unsigned char Ant;
	unsigned char TxRxFreq; //0:Rx 1:Tx
	unsigned char CicleTime; //1
	unsigned char MeasurementTime; //8 //1ms 14
	unsigned char OffsetTime;//2
//	unsigned char Reserved[3];
}PC_LTE_AGC_V2_HEADER_T;

typedef struct
{
	PC_LTE_AGC_V2_HEADER_T Header;
	PC_LTE_AGC_V2_TRIGGER_T Trigger;
	PC_LTE_AGC_V2_CHANNEL_T* Channels;
	PC_LTE_AGC_V2_POINT_T* Points;
}PC_LTE_AGC_V2_T;
//////////////////////////////////////////////////////////////////////////
//AGC V3
typedef struct
{
	uint32 Arfcn;
	unsigned char Indicator;
	unsigned char PointNumber;
//	unsigned char Reserved[2];
}PC_LTE_AGC_V3_CHANNEL_T;

typedef struct
{
	uint32 Arfcn;
	unsigned char Indicator;
	unsigned char Voltage : 6;
	unsigned char PaMode : 2;
	unsigned short Word;
	unsigned char Cc : 4;
	unsigned char Ant : 4;
	//unsigned char Reserved[3];
}PC_LTE_AGC_V3_TRIGGER_T;

typedef struct
{
	PC_LTE_AGC_V2_HEADER_T Header;
	PC_LTE_AGC_V3_TRIGGER_T Trigger;
	PC_LTE_AGC_V3_CHANNEL_T* Channels;
	PC_LTE_AGC_V2_POINT_T* Points;
}PC_LTE_AGC_V3_T;
//////////////////////////////////////////////////////////////////////////
//Apc V2
typedef struct
{
    uint8  HeaderSize;
    uint8  Version;
    uint8  ChannelSize;
    uint8  ChannelCount;
    uint16 ChannelOffset;
    uint8  Bw;
    uint8  AptSize;
    uint16 AptCount;
    uint16 AptOffset;
    uint16 PointCount;
    uint8  Ca;
    uint8  Ant;
    uint8  Internal;
	//int8  Reserved[3];
}PC_LTE_APC_V2_HEADER_T;

typedef struct
{
    uint16 usArfcn;
    uint8 Indicator;
    uint8 AptCount;
}PC_LTE_APC_V2_CHANNEL_T;

typedef struct
{
    uint8 Voltage : 6;
    uint8 PaMode : 2;
    uint8 StepCount;
    uint16 StepLength : 6;
    uint16 BeginWord : 10;
}PC_LTE_APC_V2_APT_T;

typedef struct
{
    uint8 Voltage : 6;
    uint8 PaMode : 2;
    uint8 StepCount;
    uint16 StepLength : 6;
    uint16 BeginWord : 10;
    uint16 RxIndex : 7;
    uint16 Position : 1;
    uint16 Reserved : 8;
}PC_LTE_APC_V2_APT_INTERNAL_T;

typedef struct
{
    PC_LTE_APC_V2_HEADER_T Header;
    PC_LTE_APC_V2_CHANNEL_T* pChannel;
    PC_LTE_APC_V2_APT_T* pApt;
}PC_LTE_APC_V2_T;
//////////////////////////////////////////////////////////////////////////
//APC V3

typedef struct
{
	uint32 usArfcn;
	uint8 Indicator;
	uint8 AptCount;
	uint8 Reserved[2];
}PC_LTE_APC_V3_CHANNEL_T;

typedef struct
{
	PC_LTE_APC_V2_HEADER_T Header;
	PC_LTE_APC_V3_CHANNEL_T* pChannel;
	PC_LTE_APC_V2_APT_T* pApt;
}PC_LTE_APC_V3_T;
//////////////////////////////////////////////////////////////////////////
typedef struct
{
    PC_LTE_APC_V2_HEADER_T Header;
    PC_LTE_APC_V2_CHANNEL_T* pChannel;
    PC_LTE_APC_V2_APT_INTERNAL_T* pApt;
}PC_LTE_APC_V2_INTERNAL_T;

// IRR
typedef struct
{
    LTE_BW_E            eBW;
    LTE_RF_ANTENNA_E    Ant;
    uint16              RxWord;
    uint16              Arfcn;
    uint16              AfcValue;
} PC_LTE_IRR_GAIN_IMBALANCE_T;

typedef struct
{
    uint16 IQ;
    uint16 I;
} PC_LTE_IRR_GAIN_IMBALANCE_RESULT_T;

typedef struct 
{    
    LTE_BW_E eBW;
    uint16   StepCount;
    uint16   RxWordIndex[2];
    int16    CellPower[2]; 
    uint32   Arfcn;
    uint32   Indicator;
} PC_LTE_IRR_TUNING_T;

typedef struct 
{
    int16 iAlphaAmp;    
    int16 iSlopePhase;   
    int16 iShiftPhase;  
} PC_LTE_IRR_RESULT_T;

typedef struct 
{  
    uint16 StepCount;
    PC_LTE_IRR_RESULT_T ArfcnIrrRst[2];
} PC_LTE_IRR_TUNING_RESULT_T;

typedef struct
{
    LTE_BW_E         eBW;
    LTE_RF_ANTENNA_E Ant;
    uint16           Arfcn;
    uint16           RxWord;
    LTE_RB_POSITION_E SignalPosition;
    uint16           AfcValue;
    uint16           RegNum;
    uint16 Reg1[MAX_PC_LTE_IRR_REG_NUMBER];
    uint16 Reg2[MAX_PC_LTE_IRR_REG_NUMBER];

} PC_LTE_IRR_PHASE_T;

typedef struct
{
    uint32 nCount;
    uint16 RSSI[MAX_PC_LTE_IRR_REG_NUMBER];

} PC_LTE_IRR_PHASE_RESULT_T;
//Fdiq
typedef struct
{
	uint16 nRxGainWord[2];
}PC_LTE_FDIQ_RXWord;

typedef struct 
{    
	uint16 BW;
	uint16 nFreqGap;
	unsigned int nBandFlag;
	PC_LTE_FDIQ_RXWord RxGainWord[3];
	unsigned int Arfcn;
} PC_LTE_FDIQ_REQ,*pPC_LTE_FDIQ_REQ;

typedef struct
{
	uint16 BW;
	uint16 nFreqGap;
	unsigned int nBandFlag;
	PC_LTE_FDIQ_RXWord RxGainWord[3];
	unsigned int Arfcn;

}PC_LTE_FDIQ_RXWord_Band;

typedef struct 
{    
	unsigned int nBandNum;
	PC_LTE_FDIQ_RXWord_Band RxGainWordBand[10];
	unsigned int nOffsetTime;
} PC_LTE_FDIQ_M_BAND_REQ;

typedef struct
{
	short p[3];
	short g[3];
	short k[3];
	short factor[3][9];
}PC_LTE_FDIQ_LNA;

typedef struct
{
	PC_LTE_FDIQ_LNA stBandRsp[2];
}PC_LTE_FDIQ_LNA_BAND;

typedef struct 
{  
	PC_LTE_FDIQ_LNA_BAND nRsp[10];
} PC_LTE_FDIQ_RET_T,*pPC_LTE_FDIQ_RET_T;

// Power Detect
typedef struct 
{
    uint16        Arfcn;              
    uint8      RbNumber;           
    uint8    RbPosition;         
    uint8           Apt;             
    uint8        PaMode;    
    uint16  PointNumber;  
    uint16  ControlWord[MAX_PC_LTE_PDT_POINT_NUM];

} PC_LTE_PDT_CHANNEL_T;

typedef struct 
{
    LTE_BW_E                 eBW;                     
    uint16             VctcxoAfc;               
    uint16         ChannelNumber;          
    PC_LTE_PDT_CHANNEL_T arrChannel[MAX_PC_TE_PDT_CHANNEL_NUM]; 
    uint8          BandIndicator[MAX_PC_TE_PDT_CHANNEL_NUM];

} PC_LTE_PDT_REQ_T;

typedef struct 
{
    uint16 nCount; 
    uint16 Value[MAX_PC_LTE_PDT_VALUE_NUM];
    uint16 reserved;

} PC_LTE_PDT_RESULT_T;
//pdt v2
typedef struct _PC_LTE_PDT_V2_HEADER_T
{
	unsigned char       HeaderSize;
	unsigned char       ChannelNumber;            
	unsigned char       ChannelSize;
	unsigned char       Bw;                       
	unsigned char       AptSize;
	unsigned char       Cc;
	unsigned char       Ant;
	unsigned char       Internal;    
	unsigned short      ChannelOffset;
	unsigned short      AptOffset;
	unsigned short      AptNumber;              //total num
	unsigned char       reserve[2];   
}PC_LTE_PDT_V2_HEADER_T;

typedef struct _PC_LTE_PDT_V2_CHANNEL_T
{
	unsigned short  Arfcn;              
	unsigned char   AptNumber;     //each freq   
	unsigned char   RbPosition;
	unsigned char   RbNumber;    
	unsigned char   BandIndicator; 
}PC_LTE_PDT_V2_CHANNEL_T;

typedef struct _PC_LTE_PDT_V3_CHANNEL_T
{
	unsigned int    Arfcn;              
	unsigned char   AptNumber;     //each freq    
	unsigned char   RbPosition;
	unsigned char   RbNumber;    
	unsigned char   BandIndicator; 
}PC_LTE_PDT_V3_CHANNEL_T;

typedef struct _PC_LTE_PDT_V2_APT_T
{
	unsigned short  Apt : 6;                 
	unsigned short  ControlWord : 10;
	//uint16 Reserved;
}PC_LTE_PDT_V2_APT_T;

typedef struct _PC_LTE_PDT_V2_T                                                                                                                   
{                                                                                                                                          
	PC_LTE_PDT_V2_HEADER_T Header;                                                                                                                                       
	PC_LTE_PDT_V2_CHANNEL_T *Channels;                                                                                                       
	PC_LTE_PDT_V2_APT_T *Apts;                                                                                                                  
}PC_LTE_PDT_V2_T;
//pdt v3
typedef struct _PC_LTE_PDT_V3_T                                                                                                                   
{                                                                                                                                          
	PC_LTE_PDT_V2_HEADER_T Header;                                                                                                                                       
	PC_LTE_PDT_V3_CHANNEL_T *Channels;                                                                                                       
	PC_LTE_PDT_V2_APT_T *Apts;                                                                                                                  
}PC_LTE_PDT_V3_T;
//////////////////////////////////////////////////////////////////////////

typedef enum
{
    LTE_SWITCH_SAW   = 0,
    LTE_SWITCH_RFIC,
    LTE_SWITCH_CA,
    LTE_SWITCH_CA_NST,
    LTE_SWITCH_MAX
} LTE_SWITCH_E;

typedef struct
{
    LTE_CA_E Ca; 
} PC_LTE_SWITCH_CA_T;

typedef struct
{
    LTE_SWITCH_E type; 
    uint16 size;
} PC_LTE_SWITCH_REQ_T;

typedef enum
{
    LTE_TX_DC_INDEX_I_ENABLE,
    LTE_TX_DC_INDEX_Q_ENABLE,
}LTE_TX_DC_INDEX;

// DC
typedef struct
{
    uint16 ARFCN;
    int16  StepBegin;
    int16  StepLength;
    uint16 StepNumber;
    uint8  BandIndicator;
    uint8  RbNumber;
    uint8  RbPosition;     
    uint8  PaMode;
    uint8  Apt;
    int16  FixedItemValue;
    uint16 ControlWord;
    LTE_TX_DC_INDEX  LoopItem;      

} PC_LTE_DC_CAL_ARFCN_CONFIG_T;

typedef struct
{
    uint8 ChannelNumber;
    LTE_BW_E eBW;
    PC_LTE_DC_CAL_ARFCN_CONFIG_T ChannelConfig[MAX_PC_LTE_TX_DC_ARFCN_NUM];
} PC_LTE_DC_CAL_CONFIG_T;

//mgb
typedef struct  
{
	unsigned short rf_ic; // 0: RF IC #1 	1: RFIC #2
} PC_LTE_MULTI_RFIC_ID_T;

///
SP_EXPORT SPRESULT SP_API SP_lteActive(SP_HANDLE hDiagPhone, BOOL bActive);
SP_EXPORT SPRESULT SP_API SP_lteTxCW  (SP_HANDLE hDiagPhone, const PC_LTE_AFC_CW_T* req);
SP_EXPORT SPRESULT SP_API SP_lteAgc(SP_HANDLE hDiagPhone, const PC_LTE_FDT_RX_T* req, PC_LTE_FDT_RX_RESULT_T* rlt);
SP_EXPORT SPRESULT SP_API SP_lteApc(SP_HANDLE hDiagPhone, const PC_LTE_FDT_TX_T* req);
SP_EXPORT SPRESULT SP_API SP_lteIrrGainImbalance(SP_HANDLE hDiagPhone, const PC_LTE_IRR_GAIN_IMBALANCE_T* req, PC_LTE_IRR_GAIN_IMBALANCE_RESULT_T* rlt);
SP_EXPORT SPRESULT SP_API SP_lteIrrTuning(SP_HANDLE hDiagPhone, const PC_LTE_IRR_TUNING_T* req, PC_LTE_IRR_TUNING_RESULT_T* rlt);
SP_EXPORT SPRESULT SP_API SP_lteFdiqCal(SP_HANDLE hDiagPhone, const PC_LTE_FDIQ_M_BAND_REQ* req, PC_LTE_FDIQ_RET_T* rlt);
SP_EXPORT SPRESULT SP_API SP_lteIrrPhase(SP_HANDLE hDiagPhone, const PC_LTE_IRR_PHASE_T* req, PC_LTE_IRR_PHASE_RESULT_T* rlt);
SP_EXPORT SPRESULT SP_API SP_ltePDT(SP_HANDLE hDiagPhone, const PC_LTE_PDT_REQ_T* req, PC_LTE_PDT_RESULT_T* rlt);
SP_EXPORT SPRESULT SP_API SP_lteSwitch(SP_HANDLE hDiagPhone, const PC_LTE_SWITCH_REQ_T* req, LPCVOID lpData);
SP_EXPORT SPRESULT SP_API SP_lteTxDC(SP_HANDLE hDiagPhone, const PC_LTE_DC_CAL_CONFIG_T* req);
SP_EXPORT SPRESULT SP_API SP_lteApc_V2(SP_HANDLE hDiagPhone, const PC_LTE_APC_V2_T* req);
SP_EXPORT SPRESULT SP_API SP_LteAgc_V2( SP_HANDLE hDiagPhone, const PC_LTE_AGC_V2_T* pAgcParam, unsigned int* pAgcRet);
SP_EXPORT SPRESULT SP_API SP_LtePdt_V2(SP_HANDLE hDiagPhone, const PC_LTE_PDT_V2_T *req,PC_LTE_PDT_RESULT_T *rlt);
SP_EXPORT SPRESULT SP_API SP_lteApc_V3(SP_HANDLE hDiagPhone, const PC_LTE_APC_V3_T* req);
SP_EXPORT SPRESULT SP_API SP_LteAgc_V3( SP_HANDLE hDiagPhone, const PC_LTE_AGC_V3_T* pAgcParam, unsigned int* pAgcRet);
SP_EXPORT SPRESULT SP_API SP_LtePdt_V3(SP_HANDLE hDiagPhone, const PC_LTE_PDT_V3_T *req,PC_LTE_PDT_RESULT_T *rlt);
SP_EXPORT SPRESULT SP_API SP_lteApc_V4(SP_HANDLE hDiagPhone, void* req, BOOL bLinteger);
SP_EXPORT SPRESULT SP_API SP_LteAgc_V4( SP_HANDLE hDiagPhone, void* pAgcParam, unsigned int* pAgcRet, BOOL bLinteger);
SP_EXPORT SPRESULT SP_API SP_LtePdt_V4(SP_HANDLE hDiagPhone, void *req,PC_LTE_PDT_RESULT_T *rlt, BOOL bLinteger);

enum LTE_NV_VERSION_E
{
    LTE_NV_VERSION_V3 = 3,
    LTE_NV_VERSION_V5 = 5,
    LTE_NV_VERSION_V6 = 6,
    LTE_NV_VERSION_V7 = 7,
    LTE_NV_VERSION_V8 = 8,
};

typedef enum	   
{
    LTE_NV_TYPE_CALI_PARAM_VERSION,
    LTE_NV_TYPE_CALI_PARAM_FLAG,
    LTE_NV_TYPE_FAST_PLLLOCK,
    LTE_NV_TYPE_AGC_GAIN_MAIN,
    LTE_NV_TYPE_AGC_GAIN_DIV,
    LTE_NV_TYPE_AFC_CONTROL,
    LTE_NV_TYPE_APC_CONTROL_WORD_MAIN,
    LTE_NV_TYPE_APC_CONTROL_WORD_DIV,

    LTE_NV_TYPE_DOWNLOAD_PARAM_VERSION,
    LTE_NV_TYPE_ANTENNA_SWITCH,
    LTE_NV_TYPE_DEFAULT_REGISTER,
    LTE_NV_TYPE_AGC_CONTROL_WORD,
    LTE_NV_TYPE_APC_TX_FIR_POWER,

    LTE_NV_V3_TYPE_CALI_AGC_GAIN_MAIN,
    LTE_NV_V3_TYPE_CALI_AGC_GAIN_DIV,
    LTE_NV_V3_TYPE_CALI_AFC_CONTROL,
    LTE_NV_V3_TYPE_CALI_APC_CONTROL,
    LTE_NV_V3_TYPE_CALI_PDET_CONTROL,
    LTE_NV_V3_TYPE_CALI_APT_CONTROL,
    LTE_NV_V3_TYPE_CALI_AGC_CONTROL,
    LTE_NV_V3_TYPE_CALI_POWER_CONFIG,

    LTE_NV_V3_TYPE_DOWNLOAD_BAND_INFO,
    LTE_NV_V3_TYPE_DOWNLOAD_ANTENNA_SWTICH,
    LTE_NV_V3_TYPE_DOWNLOAD_PA_CONFIG,
    LTE_NV_V3_TYPE_DOWNLOAD_TRX_PORT_CONFIG,
    LTE_NV_V3_TYPE_DOWNLOAD_TEMP_INDICATOR,
    LTE_NV_V3_TYPE_DOWNLOAD_APC_TEMP_COMP,
    LTE_NV_V3_TYPE_DOWNLOAD_AGC_TEMP_COMP,
    LTE_NV_V3_TYPE_DOWNLOAD_PDET_TEMP_COMP,
    LTE_NV_V3_TYPE_DOWNLOAD_PDET_RB_COMP,
    LTE_NV_V3_TYPE_DOWNLOAD_APT_CONFIG,
    LTE_NV_V3_TYPE_DOWNLOAD_DEFAULT_RF_REG,
    LTE_NV_V3_TYPE_DOWNLOAD_AGC_CONTROL,
    LTE_NV_V3_TYPE_DOWNLOAD_WIFI_CONFIG,
    LTE_NV_V3_TYPE_DOWNLOAD_TCXO_DCXO_CONFIG,
    LTE_NV_V3_TYPE_CALI_AGC_GAIN_MAIN_CA,
    LTE_NV_V3_TYPE_CALI_AGC_GAIN_DIV_CA,
    LTE_NV_V3_TYPE_CALI_APC_CONTORL_MAIN,
    LTE_NV_V3_TYPE_CALI_APC_CONTORL_DIV,
    LTE_NV_V3_TYPE_CALI_ET_CONTROL,
    LTE_NV_V3_TYPE_DOWNLOAD_ET_CONFIG,
    LTE_NV_V3_TYPE_DOWNLOAD_RESERVED,
    LTE_AFC_COMMON,
    LTE_NV_V3_TYPE_DOWNLOAD_CHECKSUM,

    //version 6
    LTE_NV_V6_TYPE_DOWNLOAD_CHECKSUM = 0x100,
    LTE_NV_V6_TYPE_DOWNLOAD_BAND_INFO,
    LTE_NV_V6_TYPE_DOWNLOAD_APT_STATUS_PCC,
    LTE_NV_V6_TYPE_DOWNLOAD_APT_STATUS_SCC,
    LTE_NV_V6_TYPE_DOWNLOAD_APT_PCC,
    LTE_NV_V6_TYPE_DOWNLOAD_APT_SCC,
    LTE_NV_V6_TYPE_DOWNLOAD_AGC_WORD_MAIN,
    LTE_NV_V6_TYPE_DOWNLOAD_AGC_WORD_DIV,
    LTE_NV_V6_TYPE_DOWNLOAD_FLAG,
    LTE_NV_V6_TYPE_DOWNLOAD_PA_CONFIG,
    LTE_NV_V6_TYPE_DOWNLOAD_RESERVED_BAND_INFO,
	LTE_NV_V6_TYPE_DOWNLOAD_LTE_AGC_SPEC,

    LTE_NV_V6_TYPE_CALI_AGC_MAIN_PCC = 0x150,
    LTE_NV_V6_TYPE_CALI_AGC_MAIN_SCC,
    LTE_NV_V6_TYPE_CALI_AGC_DIV_PCC,
    LTE_NV_V6_TYPE_CALI_AGC_DIV_SCC,
    LTE_NV_V6_TYPE_CALI_APC_PCC,
    LTE_NV_V6_TYPE_CALI_APC_SCC,
    LTE_NV_V6_TYPE_CALI_PDT_MAIN,
    LTE_NV_V6_TYPE_CALI_PDT_DIV,
    LTE_NV_V6_TYPE_CALI_APT_PCC,
    LTE_NV_V6_TYPE_CALI_APT_SCC,
    LTE_NV_V6_TYPE_COMMON_AFC,
    LTE_NV_V6_TYPE_CALI_RESERVED,
    LTE_NV_V6_TYPE_CALI_RX_DC_MAIN_PCC,
    LTE_NV_V6_TYPE_CALI_RX_DC_MAIN_SCC,
    LTE_NV_V6_TYPE_CALI_RX_DC_DIV_PCC,
    LTE_NV_V6_TYPE_CALI_RX_DC_DIV_SCC,
	//FDIQ
	LTE_NV_V6_TYPE_CALI_RX_FDIQ_RPI = 0x160,
	LTE_NV_V6_TYPE_CALI_RX_FDIQ_DIV = 0x161,
	//PA Drop
	LTE_NV_V6_TYPE_CALI_PA_DROP = 0x162,

    //PS Common
    LTE_NV_PS_FDD_BAND = 0x200,
    LTE_NV_PS_TDD_BAND,
    LTE_NV_PS_SUPPORT_BAND,
	LTE_NV_PS_CUSTOMER_SETTINGS = 0x203,

    //NV_V7
    LTE_NV_V7_TYPE_DOWNLOAD_LTE_BW_GAIN_Tuning_RX_PCC_MAIN = 0x250,
    LTE_NV_V7_TYPE_DOWNLOAD_LTE_BW_GAIN_Tuning_RX_PCC_DIV,
} LTE_NV_TYPE_E;

typedef struct
{   
    LTE_NV_TYPE_E eNvType;                
    uint16        nDataCount;     // Specifies the number of data to read
    uint16        nData[MAX_PC_LTE_NV_LEN];   
} PC_LTE_NV_DATA_T;	

typedef struct 
{
    uint16 isPartion;	
    uint16 pationNum;	
    uint16 pationLen[10];	
    uint16 band;		
    uint16 BandDataCount;  
    uint16 reserve[2];

} PC_LTE_NV_V2_DATA_HEADINFO_T;

typedef struct
{   
    LTE_NV_TYPE_E eNvType;
    uint16        nBandNum;
    uint16        reserve;
    PC_LTE_NV_V2_DATA_HEADINFO_T headinfo[20];   
    uint16        nData[MAX_PC_LTE_NV_LEN];    

} PC_LTE_NV_V2_DATA_T;

typedef struct
{
    LTE_NV_TYPE_E   eNvType;        //data type
    unsigned short  Position;
    unsigned short  DataSize;
    unsigned char   Band;
    unsigned char   Indicator;
    unsigned short  nData[MAX_PC_LTE_NV_LEN_V3];    //buffer
} PC_LTE_NV_V3_DATA_T;

///
SP_EXPORT SPRESULT SP_API SP_lteLoadNV(SP_HANDLE hDiagPhone, PC_LTE_NV_DATA_T* nv);
SP_EXPORT SPRESULT SP_API SP_lteSaveNV(SP_HANDLE hDiagPhone, const PC_LTE_NV_DATA_T* nv);
SP_EXPORT SPRESULT SP_API SP_lteSaveToFlash(SP_HANDLE hDiagPhone, uint32 u32TimeOut);
SP_EXPORT SPRESULT SP_API SP_lteLoadNV_V2(SP_HANDLE hDiagPhone, PC_LTE_NV_V2_DATA_T* nv);
SP_EXPORT SPRESULT SP_API SP_lteSaveNV_V2(SP_HANDLE hDiagPhone, const PC_LTE_NV_V2_DATA_T* nv);
SP_EXPORT SPRESULT SP_API SP_lteLoadNV_V3(SP_HANDLE hDiagPhone, PC_LTE_NV_V3_DATA_T* nv);
SP_EXPORT SPRESULT SP_API SP_lteSaveNV_V3(SP_HANDLE hDiagPhone, const PC_LTE_NV_V3_DATA_T* nv);
SP_EXPORT SPRESULT SP_API SP_lteLoadCalFlag(SP_HANDLE hDiagPhone, uint16* lpflag);
SP_EXPORT SPRESULT SP_API SP_lteSaveCalFlag(SP_HANDLE hDiagPhone, uint16 flag);

// Lte DL AFC [6/27/2017 jian.zhong]
SP_EXPORT SPRESULT SP_API SP_LTEDLAfc(SP_HANDLE hDiagPhone, PC_LTE_AFC_DL_T *pParam, PC_LTE_AFC_DL_RESULT_T *pResult);

// LMT
typedef enum
{
    LTE_NST_STATUS_IDLE = 0,
    LTE_NST_STATUS_SYNC,

    LTE_NST_MAX_STATUS
} LTE_NST_STATUS_E;

/// SYNC 
typedef struct  
{
    uint16 Cell_id;                
    uint32 Arfcn;                  
    uint16 Ant;
    uint8  RB_num;                
    LTE_RB_POSITION_E RB_pos;                 
    LTE_BW_E          BW;                    
    uint8  MCS;                  
    uint8  TDD_frameconfig;        
    uint8  reserved;
    float  CellPower;              
    uint16 RTNI;                   
    uint16 redundancy_version;     
    uint16 precoding_information;

} PC_LTE_NST_SYNC_T;

// START 
typedef struct
{
    uint8   frame_num;    
    float   CellPower;      

} PC_LTE_NST_RX_CONFIG_T;

typedef struct _tagPC_LTE_NST_TX_CONFIG_T
{
    uint8             frame_num;          
    uint8             RB_num;           
    LTE_RB_POSITION_E RB_pos;            
    LTE_TPC_E         TPC;              
    int8              closeloop_power;    
    LTE_BW_E          BW;               
    uint8             MCS;               
    uint8             reserved; // LMT温度补偿最大功率校准时，TDD需要将PA设置成常发;

    // Make sure reserved is 0
    STRUCT_INITIALIZE(_tagPC_LTE_NST_TX_CONFIG_T)
} PC_LTE_NST_TX_CONFIG_T;

typedef struct
{
    uint32 arfcn;                         
    uint16 frame_num;                  
    uint8  tx_count;                    
    PC_LTE_NST_RX_CONFIG_T rx;                          
    PC_LTE_NST_TX_CONFIG_T tx[MAX_PC_LTE_NST_TX_NUM];        

} PC_LTE_NST_ARFCN_CONFIG_T;

typedef struct
{
    uint16 arfcn_num;                
    uint16 Ant;
    PC_LTE_NST_ARFCN_CONFIG_T arfcn[MAX_PC_LTE_NST_ARFCN_NUM];

} PC_LTE_NST_CONFIG_T;

// Lmt V2 [9/2/2016 jian.zhong]
typedef struct 
{
    uint8   HeaderSize;
    uint8   Version;
    uint8   ChannelSize;
    uint8   ChannelCount;
    uint16  ChannelOffset;
    uint8   TxSize;
    uint8   TxCount;
    uint16  TxOffset;
    uint8   Ant; 
}PC_LTE_NST_V2_HEADER_T;

typedef struct 
{
    uint16  arfcn;                         
    uint16  frame_num;                  
    uint8   tx_count;   
    PC_LTE_NST_RX_CONFIG_T rx;  
}PC_LTE_NST_V2_CHANNEL_T;

typedef struct 
{
    uint8             frame_num;
    uint8             RB_num;
    int8              closeloop_power;
    uint8             MCS;
    LTE_RB_POSITION_E RB_pos;
    LTE_TPC_E         TPC;
    LTE_BW_E          BW;
}PC_LTE_NST_V2_TX_T;

typedef struct 
{
    PC_LTE_NST_V2_HEADER_T Header;
    PC_LTE_NST_V2_CHANNEL_T* pChannel;
    PC_LTE_NST_V2_TX_T* pTxs;
}PC_LTE_NST_CONFIG_V2_T;

/// BLER
typedef struct
{
    uint16 status;
    uint16 arfcn_num;                      
    uint16 BLER10[MAX_PC_LTE_NST_ARFCN_NUM];   

} PC_LTE_NST_SEBLER_T;

/// RSSI
typedef struct
{
    uint16 status;
    uint16 arfcn_num;
    uint16 RSSI[MAX_PC_LTE_NST_ARFCN_NUM];

} PC_LTE_NST_RSSI_T;

typedef struct
{
    unsigned short type; //LTE_SWITCH_ENUM
    unsigned short size;
}PC_LTE_SWITCH_T;

///
SP_EXPORT SPRESULT SP_API SP_lteNST_Init(SP_HANDLE hDiagPhone, BOOL bActive);
SP_EXPORT SPRESULT SP_API SP_lteNST_Sync(SP_HANDLE hDiagPhone, const PC_LTE_NST_SYNC_T* req, LTE_NST_STATUS_E* lpStatus);
SP_EXPORT SPRESULT SP_API SP_lteNST_Sync_V2(SP_HANDLE hDiagPhone, const PC_LTE_NST_SYNC_T* req, LTE_NST_STATUS_E* lpStatus);
SP_EXPORT SPRESULT SP_API SP_lteNST_Start(SP_HANDLE hDiagPhone, const PC_LTE_NST_CONFIG_T* req);
SP_EXPORT SPRESULT SP_API SP_lteNST_Start_V2(SP_HANDLE hDiagPhone, const PC_LTE_NST_CONFIG_T* req);
SP_EXPORT SPRESULT SP_API SP_lteNST_GetBLER(SP_HANDLE hDiagPhone, PC_LTE_NST_SEBLER_T* BLER);
SP_EXPORT SPRESULT SP_API SP_lteNST_GetRSSI(SP_HANDLE hDiagPhone, PC_LTE_NST_RSSI_T*   RSSI);
SP_EXPORT SPRESULT SP_API SP_LTEContinousTxRx(SP_HANDLE hDiagPhone,PC_LTE_CALI_LTE_TRX_ALWAYS_ON *pParam);
SP_EXPORT SPRESULT SP_API SP_LTEContinousTxRx_V2(SP_HANDLE hDiagPhone,PC_LTE_CALI_LTE_TRX_ALWAYS_ON *pParam);
SP_EXPORT SPRESULT SP_API SP_lteNST_GetContinousTRX_RSSI(SP_HANDLE hDiagPhone, PC_LTE_TRX_RSSI_T *pParam);
SP_EXPORT SPRESULT SP_API SP_LTEULAFC(SP_HANDLE hDiagPhone, PC_LTE_CALI_UL_AFC_T * pParam);
SP_EXPORT SPRESULT SP_API SP_LTESPI(SP_HANDLE hDiagPhone, PC_LTE_SPI * pParam);

#if _MSC_VER > 1000
#pragma endregion
#endif

#if _MSC_VER > 1000
#pragma region DMR_API
#endif
//////////////////////////////////////////////////////////////////////////
///
///                             DMR 
///
///
#define DMR_MAX_ARFCN   (14)
typedef enum
{
	DMR_SIGNAL_CW = 0,
	DMR_SIGNAL_MODULATION,
	DMR_SIGNAL_ARB,
	MAX_DMR_SIGNAL_TYPE
} DMR_SIGNAL_TYPE;


SP_EXPORT SPRESULT SP_API SP_dmrLoadRegister(SP_HANDLE hDiagPhone, UINT32 nAddr, UINT32* pValue);
SP_EXPORT SPRESULT SP_API SP_dmrSaveRegister(SP_HANDLE hDiagPhone, UINT32 nAddr, UINT32  nValue);
SP_EXPORT SPRESULT SP_API SP_dmrSetAfcTable(SP_HANDLE hDiagPhone, UINT32 nFreq, uint16 nDac0, uint16 nRate);
SP_EXPORT SPRESULT SP_API SP_dmrSetAgcTable(SP_HANDLE hDiagPhone, UINT32 nFreq, int16 nAgc);
SP_EXPORT SPRESULT SP_API SP_dmrSetApcTable(SP_HANDLE hDiagPhone, UINT32 nFreq, uint16 nPwrLv, int16 nApc);
SP_EXPORT SPRESULT SP_API SP_dmrSetBias(SP_HANDLE hDiagPhone, UINT32 nFreq, uint16 nPwrLv, int16 nBias);
SP_EXPORT SPRESULT SP_API SP_dmrGetRxPwrLv(SP_HANDLE hDiagPhone, uint16 &nValue);
SP_EXPORT SPRESULT SP_API SP_dmrGetRxBer(SP_HANDLE hDiagPhone, uint16 &nValue);
SP_EXPORT SPRESULT SP_API SP_dmrSetMode(SP_HANDLE hDiagPhone, UINT32 nMode);
SP_EXPORT SPRESULT SP_API SP_dmrSetAdMode(SP_HANDLE hDiagPhone, uint16 nMode);
SP_EXPORT SPRESULT SP_API SP_dmrSetAfcGain(SP_HANDLE hDiagPhone, INT nHz);
SP_EXPORT SPRESULT SP_API SP_dmrStartTxRx(SP_HANDLE hDiagPhone, BOOL bTX, BOOL bStart, DMR_SIGNAL_TYPE eSignal, UINT Freq, UINT nLv);
SP_EXPORT SPRESULT SP_API SP_dmrUploadArb(SP_HANDLE hDiagPhone, LPCWSTR lpszArbPath);
SP_EXPORT SPRESULT SP_API SP_dmrDownloadIQ(SP_HANDLE hDiagPhone, LPCWSTR lpszIqPath);
SP_EXPORT SPRESULT SP_API SP_dmrSaveToFlash(SP_HANDLE hDiagPhone);

#define DMR_AFC_FLAG (0X0001)
#define DMR_APC_FLAG (0X0010)
#define DMR_AGC_FLAG (0X0100)
#define DMR_FT_FLAG  (0X1000)

SP_EXPORT SPRESULT SP_API SP_dmrSaveFlag(SP_HANDLE hDiagPhone, uint16 nFlag);
SP_EXPORT SPRESULT SP_API SP_dmrLoadFlag(SP_HANDLE hDiagPhone, uint16 &nFlag);

#if _MSC_VER > 1000
#pragma endregion
#endif

//simlock 2017/4/12
SP_EXPORT SPRESULT SP_API SP_simlockHashSign(SP_HANDLE hDiagPhone, LPBYTE lpSendBuffer, UINT32 nSendLen);
SP_EXPORT SPRESULT SP_API SP_simlockGetHash(SP_HANDLE hDiagPhone, LPBYTE lpRecvBuffer, UINT32 *pRecvLen);

// Security [5/27/2017 jian.zhong]


// SecureBoot分为三个版本：
// V1: ENGPC方式，适用于SC7731C、SC9820A
// V2: UBOOT方式
// V3: TEE方案，在安全部署中一并完成熔丝
SP_EXPORT SPRESULT SP_API SP_SecureBootProgramV1(SP_HANDLE hDiagPhone);
enum
{
    STATE_DISABLE = 0,
    STATE_ENABLED = 1
};
SP_EXPORT SPRESULT SP_API SP_LoadSecureBootState(SP_HANDLE hDiagPhone, UINT32* pu32State);


// Security Provision[10/02/2017 polo.jiang]
SP_EXPORT SPRESULT SP_API SP_teeLoadDeployState(SP_HANDLE hDiagPhone, UINT32* pu32State);
SP_EXPORT SPRESULT SP_API SP_teeSendDeployCmd(SP_HANDLE hDiagPhone, LPBYTE lpSendBuffer, UINT32 u32SendLen, LPBYTE lpRecvBuffer, UINT32 u32RecvLen, UINT32 *pu32RecvLen);

// Bug963345 
SP_EXPORT SPRESULT SP_API SP_GetWidevineKeyboxDeviceID(SP_HANDLE hDiagPhone, CHAR* lpBuff, UINT32 u32BufSize);
//
#if _MSC_VER > 1000
#pragma region MGB_API
#endif
typedef struct  
{
	unsigned short flag;
	unsigned short link_path;
	unsigned short gainIndex_TX;
	unsigned short gainIndex_RX;
	unsigned short reg_273;
	unsigned short reg_274;
	unsigned short LNA;
	unsigned short reserved;
}CALI_LO_PARAM_REQ_T;
typedef enum 
{
	OUTDOOR = 0,	
	INDOOR,
	LNA_ON,
	LNA_OFF
}RFIC_STATE;
SP_EXPORT SPRESULT SP_API SP_mgbGsmRFICSWitch(SP_HANDLE hDiagPhone, SP_BAND_INFO eBand,unsigned int nRFIC );
SP_EXPORT SPRESULT SP_API SP_mgbGsmLoCalInit(SP_HANDLE hDiagPhone);
SP_EXPORT SPRESULT SP_API SP_mgbGsmLoCal(SP_HANDLE hDiagPhone, const  CALI_LO_PARAM_REQ_T* pLoCalparam);
SP_EXPORT SPRESULT SP_API SP_mgbGsmLoCalEnd(SP_HANDLE hDiagPhone);
SP_EXPORT SPRESULT SP_API SP_mgbGsmReadPDValue(SP_HANDLE hDiagPhone, SP_BAND_INFO eBand, uint16* pPdValue);

typedef struct
{
	unsigned short type;		//0:上行 ,1:下行
	unsigned short nswitch;		// 0:off; 1: on
	unsigned int indoor_freq;
	unsigned int outdoor_freq;
	unsigned int bandwidth;
	unsigned int gain;
	unsigned int power;
} MGB_LTE_EG_SET_T;

SP_EXPORT SPRESULT SP_API SP_mgbLTEEGSet(SP_HANDLE hDiagPhone, MGB_LTE_EG_SET_T *pParam);

SP_EXPORT SPRESULT SP_API SP_mgbLTELoCalInit(SP_HANDLE hDiagPhone ); 
SP_EXPORT SPRESULT SP_API SP_mgbLTELoCalEnd(SP_HANDLE hDiagPhone); 
SP_EXPORT SPRESULT SP_API SP_mgbLTELoCal(SP_HANDLE hDiagPhone, const CALI_LO_PARAM_REQ_T *pLoCalparam);

typedef struct _wifi_register_req_t
{
	char szType[8];
	unsigned int nRegAddr;
	unsigned int nCount;
	unsigned int nUnit;
}WIFI_REGISTER_REQ_T;
typedef struct _wifi_configure_ip_t
{
	char szSSID[16];
	char szIPSetting[32];
	char szIPAddress[16];
	char szGateway[16];
	char szDNS[16];
	char szSubnet[16];
}WIFI_CONFIGURE_IP_T;

#define MAX_WIFI_REGISTER_BUFF_SIZE 0x1000

SP_EXPORT SPRESULT SP_API SP_wifiSetConfigureIP (SP_HANDLE hDiagPhone, WIFI_CONFIGURE_IP_T *pCfgIP);
SP_EXPORT SPRESULT SP_API SP_wifiLoadRegister(SP_HANDLE hDiagPhone, WIFI_REGISTER_REQ_T *pRegisterReq, void *lpBuff);
SP_EXPORT SPRESULT SP_API SP_wifiSaveRegister(SP_HANDLE hDiagPhone, WIFI_REGISTER_REQ_T *pRegisterReq, void *lpBuff);
typedef struct
{
	uint16 CDAC;
	uint16 HP_Mode_Amp_26M;
	uint16 LP_Mode_Amp_26M;
	uint16 LP_Mode_Drift_32K;
	uint16 reserved[4];
}PMIC_AFC_CALI_DATA_T;

typedef enum
{
	PMIC_LOW_MODE,
	PMIC_HIGH_MODE
}PMIC_POWER_MODE;

SP_EXPORT SPRESULT SP_API SP_apSetPowerMode(SP_HANDLE hDiagPhone,PMIC_POWER_MODE mode);
SP_EXPORT SPRESULT SP_API SP_apSetCDAC(SP_HANDLE hDiagPhone,uint16 CDAC);
SP_EXPORT SPRESULT SP_API SP_apAMPSelfCalibration(SP_HANDLE hDiagPhone,uint16& Amp_26M);
SP_EXPORT SPRESULT SP_API SP_apLoadPMICAFCData(SP_HANDLE hDiagPhone,PMIC_AFC_CALI_DATA_T &data);
SP_EXPORT SPRESULT SP_API SP_apSavePIMICAFCData(SP_HANDLE hDiagPhone,PMIC_AFC_CALI_DATA_T data);

#if _MSC_VER > 1000
#pragma region NR
#endif
#pragma pack(push, 4)
// NR_VERSION
typedef struct
{
    uint32 CAL_NR_TRX_REQ : 1;
    uint32 CAL_NR_TRX_RLT : 1;
    uint32 CAL_NR_AFC_REQ : 1;
    uint32 CAL_NR_FDT_TX_REQ : 1;
    uint32 CAL_NR_FDT_TX_RLT_REQ : 1;
    uint32 CAL_NR_FDT_RX_REQ : 1;
    uint32 CAL_NR_FDT_FDIQ_REQ : 1;
    uint32 CAL_NR_FDT_PaDroop_REQ : 1;
} NR_VERSION_T;

// CAL_NR_TRX
// Input
typedef struct
{
    NR_BAND_IDENT_E Band;
    NR_CHANNEL_E Channel;
    NR_BW_E BW;
    NR_ANT_FLAG_E ANT;
    NR_OFDM_E OFDM;
    NR_MODULATION_E Modulation;
    NR_SCS_E SCS;
    uint32 Arfcn;
    int16  Power;       // 指定的发射功率
    uint16 Voltage;
    uint16 TxMode;      //Pa mode
    uint16 TxWord;
    uint16 RbNumber;
    uint16 RbOffset;    // 为数字，不为枚举
    uint16 Continuous;  //和下一个Channle是否是连续的， 1表示连续
} NR_CAL_TRX_REQ_TX_T;

typedef struct
{
    NR_BAND_IDENT_E Band;
    NR_CHANNEL_E Channel;
    NR_BW_E BW;
    NR_ANT_FLAG_E ANT;
    uint32 Arfcn;
    uint16 GainIndex;
    uint16 Continuous; //和下一个Channle是否是连续的， 1表示连续
} NR_CAL_TRX_REQ_RX_T;

typedef struct
{
    uint16 OnOff;     // 0表示Off， 1表示On
    uint16 PowerMode; // 0表示指定参数  1表示指定功率大小，DSP需读取NV发射出来
    uint16 TxChannleNumber;
    uint16 RxChannleNumber;
    NR_CAL_TRX_REQ_TX_T TX[4];
    NR_CAL_TRX_REQ_RX_T RX[4];
} NR_CAL_TRX_REQ_T;

// CAL_NR_TRX_INFO
// Input
typedef struct
{
    uint16 Rssi;
    uint16 Pdet;
    uint16 Freq;
} NR_CAL_TRX_RLT_REQ_T;

// Output
typedef struct
{
    uint16  Rssi[4][4];
    uint16  Pdet[4][4];
    uint16  Freq[4][4];
} NR_CAL_TRX_RLT_RLT_T;

// CAL_NR_AFC
// Input
typedef struct
{
    uint32 CDAC;
    uint32 CAFC;
    uint32 Auto;   // 是否使用NV里的值, 0表示用接口里的值, 1表示用NV里的值
} NR_CAL_AFC_T;

// CAL_NR_FDT_TX
// Input
typedef struct // 4bytes
{
    uint32 Arfcn;
    uint16 Band;
    uint16 PowerNumber;
} NR_CAL_FDT_TX_REQ_ARFCN_T;

typedef struct // 2bytes
{
    uint16 APT : 6;
    uint16 BeginWord : 10;
    uint16 StepNumber : 6;
    uint16 StepLength : 5;
    uint16 TxMode : 4;
    uint16 Pdet : 1;
} NR_CAL_FDT_TX_REQ_POWER_T;

typedef struct
{
    uint16 Continuous;
    uint16 Channel;
    uint16 InternalUsed[2];
    uint16 ArfcnNumber;
    uint16 PowerNumber;
} NR_CAL_FDT_TX_REQ_CHANNEL_T;

typedef struct
{
    uint16 Size;
    uint16 Version;
    uint16 ArfcnSize;
    uint16 PowerSize;
    NR_BW_E BW;
    NR_ANT_FLAG_E ANT;
    NR_OFDM_E OFDM;
    NR_MODULATION_E Modulation;
    uint16 ChannelNumber;
    NR_CAL_FDT_TX_REQ_CHANNEL_T Channel[MAX_NR_CHANNEL];
} NR_CAL_FDT_TX_REQ_CONFIG_T;

// CAL_NR_FDT_RX
// Input
typedef struct // 4bytes
{
    uint32 Arfcn;
    uint16 Band;
    uint16 GainNumber;
} NR_CAL_FDT_RX_REQ_ARFCN_T;

typedef struct // 2bytes
{
    uint16 GainIndex;
} NR_CAL_FDT_RX_REQ_GAIN_T;

typedef struct
{
    uint16 Continuous;
    uint16 Channel;
    uint16 InternalUsed[2];
    uint16 ArfcnNumber;
    uint16 GainNumber;
} NR_CAL_FDT_RX_REQ_CHANNEL_T;

typedef struct
{
    NR_BAND_IDENT_E Band;
    uint32 Arfcn;
    NR_TX_MODE_E TxMode;
    NR_CHANNEL_E Channel;
    NR_ANT_E ANT;
    uint16 APT;
    uint16 TxWord;
} NR_CAL_FDT_RX_REQ_TRIGGER_T;

typedef struct
{
    uint16 Size;
    uint16 Version;
    uint16 ArfcnSize;
    uint16 GainSize;
    NR_BW_E BW;
    NR_ANT_FLAG_E ANT;
    uint16 ChannelNumber;
    uint16 InternalUsed;
    NR_CAL_FDT_RX_REQ_CHANNEL_T Channel[MAX_NR_CHANNEL];
    NR_CAL_FDT_RX_REQ_TRIGGER_T Trigger;
} NR_CAL_FDT_RX_REQ_CONFIG_T;

// CAL_NR_FDT_FDIQ
// Input
typedef struct // 4bytes
{
    uint32 Arfcn;
    uint16 Band;
    uint16 Channel : 8;
    uint16 GainIndex : 8;
} NR_CAL_FDT_FDIQ_REQ_ARFCN_T;

typedef struct
{
    uint16 Size;
    uint16 Version;
    NR_BW_E BW;
    NR_ANT_E ANT;
    uint16 ArfcnSize;
    uint16 ArfcnNumber;
    uint16 ArfcnOffset;
} NR_CAL_FDT_FDIQ_REQ_CONFIG_T;

typedef struct
{
    NR_CAL_FDT_FDIQ_REQ_CONFIG_T Config;
    uint16 Data;
} NR_CAL_FDT_FDIQ_REQ_T;

// Output
typedef struct
{
    int16 P;
    int16 G;
    int16 K;
    int16 C_11[9]; // 9个滤波器系数
} NR_CAL_FDT_FDIQ_RLT_ARFCN_T;

typedef struct
{
    NR_CAL_FDT_FDIQ_RLT_ARFCN_T Data;
} NR_CAL_FDT_FDIQ_RLT_T;

#pragma pack(pop)

SP_EXPORT SPRESULT SP_API SP_NR_CAL_Active(SP_HANDLE hDiagPhone);
SP_EXPORT SPRESULT SP_API SP_NR_CAL_Deactive(SP_HANDLE hDiagPhone);
SP_EXPORT SPRESULT SP_API SP_NR_CAL_SupportBand(SP_HANDLE hDiagPhone, BOOL SupportBand[MAX_NR_BAND]);
SP_EXPORT SPRESULT SP_API SP_NR_COMMOM_GetVersion(SP_HANDLE hDiagPhone, NR_VERSION_T* pVersion);
SP_EXPORT SPRESULT SP_API SP_NR_CAL_SetTrx(SP_HANDLE hDiagPhone, NR_CAL_TRX_REQ_T* pTrx);
SP_EXPORT SPRESULT SP_API SP_NR_CAL_SetTrxAfc(SP_HANDLE hDiagPhone, NR_CAL_AFC_T* pAfc);
SP_EXPORT SPRESULT SP_API SP_NR_CAL_GetTrxInfo(SP_HANDLE hDiagPhone, NR_CAL_TRX_RLT_REQ_T* pSetting, NR_CAL_TRX_RLT_RLT_T* pInfo);

SP_EXPORT SPRESULT SP_API SP_NR_CAL_FDT_Tx(SP_HANDLE hDiagPhone, 
    NR_CAL_FDT_TX_REQ_CONFIG_T* pConfig,
    NR_CAL_FDT_TX_REQ_ARFCN_T* pArfcn,
    NR_CAL_FDT_TX_REQ_POWER_T* pPower);
SP_EXPORT SPRESULT SP_API SP_NR_CAL_FDT_GetTxInfo(SP_HANDLE hDiagPhone,
    uint16 Size,
    uint16* pTotal,
    uint16* pSize,
    int16* pData);
SP_EXPORT SPRESULT SP_API SP_NR_CAL_FDT_Rx(SP_HANDLE hDiagPhone, 
    NR_CAL_FDT_RX_REQ_CONFIG_T* pConfig, 
    NR_CAL_FDT_RX_REQ_ARFCN_T* pArfcn,
    NR_CAL_FDT_RX_REQ_GAIN_T* pGain,
    uint16 Size, 
    uint16* pTotal,
    uint16* pRSSI);


#if _MSC_VER > 1000
#pragma endregion
#endif

//////////////////////////////////////////////////////////////////////////
//LTE Modem V3

//Modem V3
#define MAX_PC_MODEM_V3_LTE_RF_UL_CHAIN_CNT (2)
#define MAX_PC_MODEM_V3_LTE_RF_DL_CHAIN_CNT (3)
#define MAX_PC_MODEM_V3_RF_TRX_CHAIN_CNT	(4)
#define	MAX_PC_MODEM_V3_PDET_RANGE			(3)

typedef enum
{
	NV_RF_SAVE_BY_MODE = 0,
	NV_RF_SAVE_BY_ID,
}MODEM_V3_NV_RF_SAVE_TYPE_E;
typedef enum
{
	INFOR_QUERY_FDD_BAND_LIST,
	INFOR_QUERY_TDD_BAND_LIST,
	INFOR_QUERY_SUPPORT_BAND_LIST,
	INFOR_QUERY_BAND_LIST_MAS
}M0DEM_V3_INFOR_TYPE_T;

typedef enum
{
	SUCCESS							= 0,
	FAIL_UNKNOW						= 1,
	FAIL_LEN_INVALID				= 2,
	FAIL_NV_TYPE_UNSUPPORT			= 3,
	FAIL_NV_OPERATION_LEN_MISMATCH	= 4,
	FAIL_AMP_OVER_RANGE				= 5,
	FAIL_PATH_UNSUPORT				= 6,
	FAIL_IRR_CAL					= 7,
	FAIL_BAND_BITMAP_ZERO			= 8,
	FAIL_FNST_STATUS_INVALID		= 9,
	FAIL_TPC_CONFIG_INVALID			= 10,
	FAIL_RECONFIG_PWR_TYPE_INVALID	= 11,
	FAIL_READ_CAPTURE_DATA_POINTER_NULL

}RF_OP_STATUS_E;

typedef enum
{
	LTE_RF_CHAIN_CC0,
	LTE_RF_CHAIN_CC1,
	LTE_RF_CHAIN_CC2,
	MAX_LTE_RF_CHAIN

} MODEM_V3_LTE_RF_CHAIN_E;

typedef enum
{
	LTE_NON_CA,
	LTE_CA_CONTINUOUS,
	LTE_CA_NON_CONTINUOUS,
	LTE_CA_3CC,
	MAX_LTE_CA_FLAG

} MODEM_V3_LTE_CA_FLAG_E;
typedef enum	   
{
	NVM_LTE_CAL_DATA_NO_BASE			= 0xB000,
	NVM_LTE_CAL_DATA_CAL_VERSION,	
	NVM_LTE_CAL_DATA_CAL_FLAG,
	NVM_LTE_CAL_DATA_AGC_PRI_CHX_BANDX,
	NVM_LTE_CAL_DATA_AGC_DIV_CHX_BANDX,
	NVM_LTE_CAL_DATA_APC_CHX_BANDX,
	NVM_LTE_CAL_DATA_PDET_CONTROL_BANDX,
	NVM_LTE_CAL_DATA_TUNER_CHX_BANDX,
	NVM_LTE_CAL_DATA_RX_FDIQ_PRI_BANDX,
	NVM_LTE_CAL_DATA_RX_FDIA_DIV_BANDX,
	NVM_LTE_CAL_DATA_PA_DROOP_CHX_BANDX,
	NVM_LTE_CAL_DATA_ET_DELAY_CHX_BANDX,
	NVM_LTE_CAL_DATA_ET_APC_CHX_BANDX,
	NVM_LTE_CAL_DATA_APT_POWER_CONFIG_CHX_BANDX,
	NVM_LTE_CAL_DATA_POWER_CONFIG_CHX_BANDX,
	NVM_LTE_DOWNLOAD_PLATFORM_NO_BASE	= 0xB100,
	NVM_LTE_DOWNLOAD_BAND_INFOR,
	NVM_LTE_DOWNLOAD_COMMON_CONFIG,
	NVM_LTE_DOWNLOAD_ATENNA_SWITCH_CHX_BANDX,
	NVM_LTE_DOWNLOAD_PA_CONFIG_CHX_BANDX,
	NVM_LTE_DOWNLOAD_APT_CONIG_CHX_BANDX	= 0xB10F,
	NVM_LTE_DOWNLOAD_FLAG_CONFIG_CHX		= 0xB112,
	NVM_LTE_DOWNLOAD_AGC_SPEC_CHX_BANDX		= 0xB113,
	NVM_LTE_DOWNLOAD_AGC_BW_COMP_CHX_BANDX,
	NVM_LTE_DOWNLOAD_RSRP_TUNNING_CHX_BANDX,
} LTE_MOD_V3_NV_TYPE_E;


#pragma pack(push, 4)
typedef struct
{
	uint16 eNvType;        //data type
	uint8 BandId;
	uint8 HwChanID;
	uint8 AntId;
	uint8 FreqId;
	uint8 Reserved[2];
	uint32 Params[2];
} PC_MODEM_RF_V3_DATA_REQ_CMD_T; //L1_MODEM_RF_V3_NV_READ_REQ_T

typedef struct
{
	uint32    DataSize;
	uint8  nData[MAX_PC_LTE_NV_LEN_V3];    //buffer
} PC_MODEM_RF_V3_DATA_PARAM_T; //L1_MODEM_RF_V3_NV_READ_REQ_T

typedef struct
{
	PC_MODEM_RF_V3_DATA_REQ_CMD_T stReq;
	PC_MODEM_RF_V3_DATA_PARAM_T stParam;
} PC_MODEM_RF_V3_DATA_T; //L1_MODEM_RF_V3_NV_READ_REQ_T
typedef struct
{
	uint16 eNvType;        //data type
	uint16 eType;
	uint16 id_cnt;
	uint16 id_list[11];
} PC_MODEM_RF_V3_NV_SAVE_REQ_CMD_T; //L1_MODEM_RF_V3_NV_READ_REQ_T
typedef struct
{
	uint32 status;
	uint32 result;
}PC_MODEM_RF_V3_NV_SAVE_RSP_RLST_T;
//lte modem v3 afc
typedef struct
{
	uint32 CDAC;
	uint32 CAFC;
//	uint32 AfcFlag;		//0:ulafc 1:dlafc
}PC_MODEM_RF_V3_LTE_AFC_REQ_CMD_T;

typedef struct
{
	uint32 status;
}PC_MODEM_RF_V3_LTE_AFC_RSP_T;

//lte modem v3 apc
typedef struct  
{
	uint32 Arfcn;
	uint32 PwrCtrlNum;
}CALI_APC_ARFCN_T;

typedef struct  
{
	uint16 APT;
	uint16 PaMode;
	uint16 StepNum;
	uint16 StepLength;
	uint16 BeginWord;
	uint16 RbNum;
	uint16 RbPosition;
	uint16 PdetFlag;
}CALI_APC_APT_CONFIG_T;

typedef struct
{
	uint32 ArfcnOffset;
	uint32 AptOffset;
	uint16 ArfcnNum;
	uint16 BW;
	uint16 Ant;
	uint16 RfChain;
	uint32 PdetNum;
}CALI_APC_RF_CHAIN_CTRL;

typedef struct
{
	uint8 HeaderSize;
	uint8 version;
	uint8 CaFlag;  //CA flag: 0:NonCa 1:Continuous-CA 2:NonContinuous-CA 
	uint8 ArfcnSize;
	uint32 AptSize;
	uint32 APCPara;
	CALI_APC_RF_CHAIN_CTRL ApcRfChainCtrl[MAX_PC_MODEM_V3_LTE_RF_UL_CHAIN_CNT];
}CALI_APC_CTRL_HEADER_T;

typedef struct
{
	uint32 status;
	uint16 PdtRlstCnt;
	uint16 *pPdetRlst;
}PC_MODEM_RF_V3_LTE_APC_RSP_T;

typedef struct  
{
	uint16 nAptNum[MAX_PC_MODEM_V3_LTE_RF_UL_CHAIN_CNT];
	CALI_APC_CTRL_HEADER_T stReqHeader;
	CALI_APC_ARFCN_T *pArfcnConfChian0;
	CALI_APC_APT_CONFIG_T *pAptConfChain0;
	CALI_APC_ARFCN_T *pArfcnConfChian1;
	CALI_APC_APT_CONFIG_T *pAptConfChain1;
}PC_MODEM_RF_V3_LTE_APC_REQ_CMD_T;

//modem V3 AGC
typedef struct
{
	uint32 Arfcn;
	uint32 RxGainNum;
}PC_MODEM_RF_V3_LTE_AGC_CHANNEL_T;

typedef struct
{
	uint16 AgcIndex;
	uint16 reserved;
}PC_MODEM_RF_V3_LTE_AGC_GAIN_T;

typedef struct
{
	uint32 Arfcn;
	uint8 Apt;
	uint8 PaMode;
	uint8 RfChain;
	uint8 Ant;
	uint16 ApcCtrlWord;
	uint16 Reserved;
}PC_MODEM_RF_V3_LTE_AGC_TRIGGER_T;

typedef struct
{
	uint32 ArfcnOffset;
	uint32 RxGainOffset;
	uint32 TrigOffset;
	uint16 Bw;
	uint16 Ant;
	uint16 RfChain;
	uint16 ArfcnNum;
	uint16 RxGainNum;
	uint16 Reserved;
}PC_MODEM_RF_V3_LTE_AGC_RF_CHAIN_T;

typedef struct
{
	uint8 HeaderSize;
	uint8 Version;
	uint8 ArfcnSize;
	uint8 RxGainSize;
	uint8 TrigSize;
	uint8 CaFlag;
	PC_MODEM_RF_V3_LTE_AGC_RF_CHAIN_T AgcRfChain[MAX_PC_MODEM_V3_LTE_RF_DL_CHAIN_CNT];
}PC_MODEM_RF_V3_LTE_AGC_HEADER_T;

typedef struct
{
	PC_MODEM_RF_V3_LTE_AGC_HEADER_T Header;
	PC_MODEM_RF_V3_LTE_AGC_TRIGGER_T Trigger;
	PC_MODEM_RF_V3_LTE_AGC_CHANNEL_T* ChannelsChian0;
	PC_MODEM_RF_V3_LTE_AGC_GAIN_T* PointsChain0;
	PC_MODEM_RF_V3_LTE_AGC_CHANNEL_T* ChannelsChian1;
	PC_MODEM_RF_V3_LTE_AGC_GAIN_T* PointsChain1;
	PC_MODEM_RF_V3_LTE_AGC_CHANNEL_T* ChannelsChian2;
	PC_MODEM_RF_V3_LTE_AGC_GAIN_T* PointsChain2;
}PC_MODEM_RF_V3_LTE_AGC_PARAM;

//Modem V3 Power detect
typedef struct
{
	uint32 Arfcn;
	uint16 PaMode;
	uint16 AptNum;	
	uint16 RbPos;
	uint16 RbNum;
}PC_MODEM_RF_V3_LTE_PDT_ARFCN_T;

typedef struct
{
	uint16 Apt;
	uint16 ApcCtrlWord;
}PC_MODEM_RF_V3_LTE_PDT_APT_T;

typedef struct
{
	uint8 Bw;
	uint8 Ant;
	uint8 RfChain;
	uint8 ArfcnNum;
	uint16 ArfcnOffset;
	uint16 AptNum;
	uint16 AptOffset;   
	uint16 PdtRlstNum;
}PC_MODEM_RF_V3_LTE_PDT_RF_CHAIN_T;

typedef struct
{
	uint8 HeaderSize;
	uint8 ArfcnSize;
	uint8 AptSize;
	uint8 CAFlag;
	PC_MODEM_RF_V3_LTE_PDT_RF_CHAIN_T PdetRfChain[MAX_PC_MODEM_V3_LTE_RF_UL_CHAIN_CNT];
}PC_MODEM_RF_V3_LTE_PDT_HEADER_T;

typedef struct
{
	PC_MODEM_RF_V3_LTE_PDT_HEADER_T Header;
	PC_MODEM_RF_V3_LTE_PDT_ARFCN_T *pChannelsChain0;
	PC_MODEM_RF_V3_LTE_PDT_APT_T* pAptsChain0;
	PC_MODEM_RF_V3_LTE_PDT_ARFCN_T *pChannelsChain1;
	PC_MODEM_RF_V3_LTE_PDT_APT_T* pAptsChain1;
}PC_MODEM_RF_V3_LTE_PDET_PARAM;

//LTE modem V3 Fdiq
typedef struct
{
	uint16 agc_index[4];
	uint32 bw;
}PC_MODEM_RF_V3_LTE_FDIQ_BW_T;

typedef struct
{
	uint32 arfcn;
	PC_MODEM_RF_V3_LTE_FDIQ_BW_T fdiq_bw[6];
}PC_MODEM_RF_V3_LTE_FDIQ_BAND_T;

typedef struct
{
	uint32 band_offset;
	uint16 band_num;
	uint16 band_size;
	uint16 change_band_time;
	uint16 ch;
}PC_MODEM_RF_V3_LTE_FDIQ_CH_CTRL;

typedef struct
{
	uint8 ant;
	uint8 ca_flag;
	uint8 lna_num;
	uint8 bw_num;
	PC_MODEM_RF_V3_LTE_FDIQ_CH_CTRL fdiq_ch_ctrl[MAX_PC_MODEM_V3_LTE_RF_DL_CHAIN_CNT];
}PC_MODEM_RF_V3_LTE_FDIQ_HEADER_T;

typedef struct
{
	PC_MODEM_RF_V3_LTE_FDIQ_HEADER_T Header;
	PC_MODEM_RF_V3_LTE_FDIQ_BAND_T *pChannelsChain0;
	PC_MODEM_RF_V3_LTE_FDIQ_BAND_T *pChannelsChain1;
	PC_MODEM_RF_V3_LTE_FDIQ_BAND_T *pChannelsChain2;
}PC_MODEM_RF_V3_LTE_FDIQ_PARAM;

typedef struct
{
	int16 P;
	int16 G;
	int16 K;
	int16 C_11[9];
}PC_MODEM_RF_V3_LTE_FDIQ_PGK_RET;

typedef struct
{
	uint32 status;
	uint16 band_num;
	uint16 data;
}PC_MODEM_RF_V3_LTE_FDIQ_RSP_T;

//LTE modem V3 PADROOP
typedef struct
{
	uint16 band;
	uint16 arfcn_num;
}PC_MODEM_RF_V3_LTE_PADROOP_BAND_T;

typedef struct
{
	uint32 arfcn;
	uint32 apt_value;
	uint16 pa_mode;
	uint16 apc_gain;
}PC_MODEM_RF_V3_LTE_PADROOP_ARFCN_T;

typedef struct
{
	uint8 bw;
	uint8 ch;
	uint8 band_num;
	uint8 version;
	uint16 band_size;
	uint16 arfcn_size;
	uint32 band_offset;
	uint32 arfcn_offset;
	uint32 change_band_sf;
}PC_MODEM_RF_V3_LTE_PADROOP_HEADER_T;

typedef struct
{
	uint32 padroop_arfcn_count;
	PC_MODEM_RF_V3_LTE_PADROOP_HEADER_T Header;
	PC_MODEM_RF_V3_LTE_PADROOP_BAND_T* padroop_band;
	PC_MODEM_RF_V3_LTE_PADROOP_ARFCN_T* padroop_arfcn;
}PC_MODEM_RF_V3_LTE_PADROOP_PARAM;

typedef struct
{
	uint32 status;
	uint16 data_num;
	uint16 data;
}PC_MODEM_RF_V3_LTE_PADROOP_RSP_T;

//LTE Modem V3 TRX debug command
typedef struct
{
	uint32	Arfcn;
	uint16	RfChain;
	uint16	Bw;
	uint16	Ant;
	uint16	TxPwr;
	uint16	AptVal;
	uint16	PaMode;
	uint16	ApcCtrlWord;
	uint16	Modulation;
	uint16	RbNum;
	uint16	RbPos;
	uint16	ConNexRfChain;
	uint16	Reserved;
}PC_MODEM_RF_V3_LTE_TRX_TX_PARAM_T;

typedef struct
{
	uint32	Arfcn;
	uint16	RfChain;
	uint16	Bw;
	uint16	Ant;
	uint16	AgcGainIndex;
	uint16	ConNexRfChain;
	uint16	Reserved;
}PC_MODEM_RF_V3_LTE_TRX_RX_PARAM_T;

typedef struct
{
	uint16	bEnable;
	uint16	PowerVal;
	uint16	RfChain_TxNum;
	uint16	RfChain_RxNum;
	PC_MODEM_RF_V3_LTE_TRX_TX_PARAM_T	stTxParam[MAX_PC_MODEM_V3_RF_TRX_CHAIN_CNT];
	PC_MODEM_RF_V3_LTE_TRX_RX_PARAM_T	stRxParam[MAX_PC_MODEM_V3_RF_TRX_CHAIN_CNT];
}PC_MODEM_RF_V3_LTE_TRX_REQ_T;

typedef struct
{
	uint16	BandNum;
	uint16	Reserved;
	uint8	BandList[24];
}PC_MODEM_RF_V3_LTE_RFCHAIN_REQ_T;

typedef struct
{
	uint8	RxRfChainNum;
	uint8	RxRfChain[MAX_PC_MODEM_V3_LTE_RF_DL_CHAIN_CNT];
	uint8	TxRfChainNum;
	uint8	TxRfChain[MAX_PC_MODEM_V3_LTE_RF_UL_CHAIN_CNT];
	uint8	Reserved;
}PC_MODEM_RF_V3_LTE_RFCHAIN_RLST_T;

typedef struct
{
	uint32	status;
	PC_MODEM_RF_V3_LTE_RFCHAIN_RLST_T	RfChain[24];
}PC_MODEM_RF_V3_LTE_RFCHAIN_RSP_T;
//Modem V3 Nonsignaling Sync

typedef enum Duplexingmodes_e
{
	DUPLEXING_MODES_TDD,
	DUPLEXING_MODES_FDD,
	DUPLEXING_MODES_HD_FDD,
}Duplexingmodes_e;

typedef struct
{
	uint8	RbNum;
	uint8	RbPos;
	uint8	Bw;
	uint8	MCS;
	uint8	TDDFrameConf;
	uint8	Ant;
	uint8	CellId;
	uint8	RxRfChain;
	uint16	CellPwr;
	uint16	RTNI;
	uint16	RedundancyVer;
	uint16	PreCodInfo;
	Duplexingmodes_e DuplexMode;
	uint32	Arfcn;
}PC_MODEM_RF_V3_LTE_SYNC_REQ_T;

typedef struct
{
	uint32 nBandCnt;
	uint32 *pBand;
}PC_MODEM_RF_V3_LTE_BANDLIST_RSP_T;

typedef struct
{
	uint16   frame_num;    
	float   CellPower;      
} PC_MODEM_RF_V3_LTE_NST_RX_CONFIG_T;
typedef struct _tagPC_MODEM_RF_V3_LTE_NST_TX_CONFIG_T
{
	uint8             frame_num;          
	uint8             RB_num;           
	LTE_RB_POSITION_E RB_pos;            
	LTE_TPC_E         TPC;              
	int8              closeloop_power;    
	LTE_BW_E          BW;               
	uint8             MCS;               
	uint8             reserved; // LMT温度补偿最大功率校准时，TDD需要将PA设置成常发;
	STRUCT_INITIALIZE(_tagPC_MODEM_RF_V3_LTE_NST_TX_CONFIG_T)
} PC_MODEM_RF_V3_LTE_NST_TX_CONFIG_T;
typedef struct
{
	uint32 arfcn;                         
	uint16 frame_num;                  
	uint8  tx_count;                    
	PC_MODEM_RF_V3_LTE_NST_RX_CONFIG_T rx;                          
	PC_MODEM_RF_V3_LTE_NST_TX_CONFIG_T tx[MAX_PC_LTE_NST_TX_NUM];        
} PC_MODEM_RF_V3_LTE_NST_ARFCN_CONFIG_T;
typedef struct
{
	uint16 arfcn_num;                
	uint16 Ant;
	PC_MODEM_RF_V3_LTE_NST_ARFCN_CONFIG_T arfcn[MAX_PC_LTE_NST_ARFCN_NUM];
} PC_MODEM_RF_V3_LTE_NST_CONFIG_T;
/// BLER
typedef struct
{
	uint16 status;
	uint16 arfcn_num;                      
	uint16 BLER10[MAX_PC_LTE_NST_ARFCN_NUM];   

} PC_MODEM_RF_V3_NST_SEBLER_T;

/// RSSI
typedef struct
{
	uint16 status;
	uint16 arfcn_num;
	uint16 RSSI[MAX_PC_LTE_NST_ARFCN_NUM];

} PC_MODEM_RF_V3_NST_RSSI_T;
#pragma pack(pop)

SP_EXPORT SPRESULT SP_API SP_ModemV3_Nv_Read( SP_HANDLE hDiagPhone, const PC_MODEM_RF_V3_DATA_REQ_CMD_T* nv, PC_MODEM_RF_V3_DATA_PARAM_T* pNvRlst );
SP_EXPORT SPRESULT SP_API SP_ModemV3_Nv_Write( SP_HANDLE hDiagPhone, const PC_MODEM_RF_V3_DATA_REQ_CMD_T* pNvReq, PC_MODEM_RF_V3_DATA_PARAM_T* pNvData );
SP_EXPORT SPRESULT SP_API SP_ModemV3_Nv_Save2Flash( SP_HANDLE hDiagPhone, const PC_MODEM_RF_V3_NV_SAVE_REQ_CMD_T* nv, PC_MODEM_RF_V3_NV_SAVE_RSP_RLST_T* pNvRlst );
SP_EXPORT SPRESULT SP_API SP_ModemV3_LTE_Active( SP_HANDLE hDiagPhone, BOOL bActive );
SP_EXPORT SPRESULT SP_API SP_ModemV3_LTE_ApcCal( SP_HANDLE hDiagPhone, const PC_MODEM_RF_V3_LTE_APC_REQ_CMD_T *pApcReq, PC_MODEM_RF_V3_LTE_APC_RSP_T* pApcRlst, uint32 RspSize );
SP_EXPORT SPRESULT SP_API SP_ModemV3_LTE_AfcCal( SP_HANDLE hDiagPhone, const PC_MODEM_RF_V3_LTE_AFC_REQ_CMD_T *pAfcReq, PC_MODEM_RF_V3_LTE_AFC_RSP_T* pAfcRlst );
SP_EXPORT SPRESULT SP_API SP_ModemV3_LTE_AgcCal( SP_HANDLE hDiagPhone,const PC_MODEM_RF_V3_LTE_AGC_PARAM *pAgcReq, unsigned short* pAgcRlst );
SP_EXPORT SPRESULT SP_API SP_ModemV3_LTE_PdetCal( SP_HANDLE hDiagPhone, const PC_MODEM_RF_V3_LTE_PDET_PARAM *PdetReq, PC_MODEM_RF_V3_LTE_APC_RSP_T *PdetRlst);
SP_EXPORT SPRESULT SP_API SP_ModemV3_LTE_FdiqCal( SP_HANDLE hDiagPhone, const PC_MODEM_RF_V3_LTE_FDIQ_PARAM *pFdiqReq, PC_MODEM_RF_V3_LTE_FDIQ_RSP_T *pFdiqRlst);
SP_EXPORT SPRESULT SP_API SP_ModemV3_LTE_PADroopCal( SP_HANDLE hDiagPhone, const PC_MODEM_RF_V3_LTE_PADROOP_PARAM *pPadroopReq, PC_MODEM_RF_V3_LTE_PADROOP_RSP_T *pPadroopRlst);
SP_EXPORT SPRESULT SP_API SP_ModemV3_LTE_TRX_Tune( SP_HANDLE hDiagPhone, const PC_MODEM_RF_V3_LTE_TRX_REQ_T *pTRXReq );
SP_EXPORT SPRESULT SP_API SP_ModemV3_LTE_TRX_Tune_RlstQuery(SP_HANDLE hDiagPhone, uint16 RssiEn, uint16 PdetEn, uint16 FreqEn, uint16 RssiRlst[MAX_PC_MODEM_V3_RF_TRX_CHAIN_CNT][4], uint16 PdetRlst[4][4], uint16 FreqRlst[4][4]);
SP_EXPORT SPRESULT SP_API SP_ModemV3_LTE_NSTSync(SP_HANDLE hDiagPhone, const PC_MODEM_RF_V3_LTE_SYNC_REQ_T* pSyncReq, RF_OP_STATUS_E* pStatus);
SP_EXPORT SPRESULT SP_API SP_ModemV3_LTE_Infor_Query( SP_HANDLE hDiagPhone, PC_MODEM_RF_V3_LTE_BANDLIST_RSP_T *pBandListRlst, uint32 nBandCntSize );
SP_EXPORT SPRESULT SP_API SP_ModemV3_LTE_RfChain_Query( SP_HANDLE hDiagPhone, const PC_MODEM_RF_V3_LTE_RFCHAIN_REQ_T *pRfChainReq, PC_MODEM_RF_V3_LTE_RFCHAIN_RLST_T *pRfChainRlst);
SP_EXPORT SPRESULT SP_API SP_ModemV3_LTE_NST_Start(SP_HANDLE hDiagPhone, const PC_MODEM_RF_V3_LTE_NST_CONFIG_T* req);
SP_EXPORT SPRESULT SP_API SP_ModemV3_LTE_NST_GetRSSI( SP_HANDLE hDiagPhone, PC_MODEM_RF_V3_NST_RSSI_T* RSSI);
SP_EXPORT SPRESULT SP_API SP_ModemV3_LTE_NST_GetBLER( SP_HANDLE hDiagPhone, PC_MODEM_RF_V3_NST_SEBLER_T* BLER);
SP_EXPORT SPRESULT SP_API SP_ModemV3_LTE_NSTActive( SP_HANDLE hDiagPhone, BOOL bActive);
//LTE Modem V3 End
//////////////////////////////////////////////////////////////////////////
//CDMA2000
//////////////////////////////////////////////////////////////////////////
#define MAX_PC_MODEM_V3_CDMA_DL_CHAIN_CNT	(3)
#define MAX_PC_MODEM_V3_CDMA_UL_CHAIN_CNT	(2)
#define MAX_PC_CDMA_CAL_CHANNEL_NUM			(16) 

typedef enum
{
	RF_C2K_OP_OFF,
	RF_C2K_OP_ON,
	RF_C2K_SET_GAIN,
	RF_C2K_READ_PDET,
	RF_C2K_READ_RSSI
}RF_C2K_OP_TYPE_E;

enum CDMA_TX_CAL_CMD_MASK
{
    TX_CMD_MASK_ENABLE_PDET = 0x01,
    TX_CMD_MASK_ENABLE_PA_DCDC = 0x02,
    TX_CMD_MASK_DCDC_CTRL_TYPE = 0x04,
    TX_CMD_MASK_DAC_OUTPUT_DC = 0x08,
    TX_CMD_MASK_ENABLE_INTERCAL= 0x10,
    TX_CMD_MASK_MAX
};

typedef enum
{
	TXRX_SEQ_RLT_PDET = 0,
	TXRX_SEQ_RLT_RX_RSSI,
	TXRX_SEQ_RLT_TX_RSSI,
	TXRX_SEQ_RLT_TX_RSSI_DBG
	
}CAL_C2K_TXRX_SEQ_RLT_TYPE_E;

typedef enum	   
{
    NVM_WCD_NO_BASE     = 0xA000,
    NVM_WCD_DOWNLOAD_NO_BASE    = NVM_WCD_NO_BASE,
    NVM_WCD_DOWNLOAD_VERSION,
    NVM_WCD_DOWNLOAD_BAND_INFOR,
    NVM_WCD_DOWNLOAD_RF_PORT_BANDX,
    NVM_WCD_DOWNLOAD_PA_DCDC,
    NVM_WCD_DOWNLOAD_TEMP_INDICATOR,
    NVM_WCD_DOWNLOAD_TEMP_COMP_BANDX,
    NVM_WCD_DOWNLOAD_VOL_COMP_BANDX,
    NVM_WCD_DOWNLOAD_TS_COMP_BANDX,
    NVM_WCD_DOWNLOAD_PHASE_COMP_BANDX,
    NVM_WCD_DOWNLOAD_PA_TIMING_BANDX,
    NVM_WCD_DOWNLOAD_HW_DELAY_BANDX,
    NVM_WCD_DOWNLOAD_PWR_BACKOFF_COM,
    NVM_WCD_DOWNLOAD_PWR_BACKOFF_BANDX,
    NVM_WCD_DOWNLOAD_HDT_TEMP_COMP_BANDX,
    NVM_WCD_DOWNLOAD_RSCP_TEMP_COMP_BANDX,
    NVM_WCD_DOWNLOAD_IQ_SETTING,
    NVM_WCD_DOWNLOAD_COMMON_SETTING,
    NVM_WCD_DOWNLOAD_SUBTEST_COMP_BANDX,
    NVM_WCD_DOWNLOAD_DEEPCHANNEL_CFG_BANDX,
    NVM_WCD_DOWNLOAD_RSSI_LIMIT_BANDX,
    NVM_WCD_DOWNLOAD_HARMONIC_CFG,
    NVM_WCD_DOWNLOAD_HSPA_DCDC_CFG_BANDX,
    NVM_WCD_DOWNLOAD_RX_GAINTBL_COMP_BANDX,
    NVM_WCD_DOWNLOAD_HDET_PWR_CORRECT_BANDX,
    NVM_WCD_CAL_CONFIG_NO_BASE  = NVM_WCD_NO_BASE+0x100,
    NVM_WCD_CAL_CONFIG_VERSION,
    NVM_WCD_CAL_CONFIG_TX_COM_CFG_COM,
    NVM_WCD_CAL_CONFIG_TX_COM_CFG_BANDX,
    NVM_WCD_CAL_CONFIG_TX_PA_SW_POINT_BANDX,
    NVM_WCD_CAL_CONFIG_TX_PA_DCDC_CFG_BANDX,
    NVM_WCD_CAL_CONFIG_TX_DCDC_CONTINUOUS_BANDX,
    NVM_WCD_CAL_CONFIG_RX_CFG_BANDX,
    NVM_WCD_CAL_DATA_NO_BASE    = NVM_WCD_NO_BASE+0x400,
    NVM_WCD_CAL_DATA_VERSION,
    NVM_WCD_CAL_DATA_CAL_FLAG,
    NVM_WCD_CAL_DATA_BAND_INFOR,
    NVM_WCD_CAL_DATA_AGC_RSSI_PRI_BANDX,
    NVM_WCD_CAL_DATA_AGC_RSSI_DIV_BANDX,
    NVM_WCD_CAL_DATA_AGC_SLOPE_COMP_BANDX,
    NVM_WCD_CAL_DATA_APC_BANDX,
    NVM_WCD_CAL_DATA_IRR_PRI_BANDX,
    NVM_WCD_CAL_DATA_IRR_DIV_BANDX,
    NVM_NR_NO_BASE = 0xC000,
    NVM_NR_CAL_DATA_NO_BASE = NVM_NR_NO_BASE,
    NVM_NR_CAL_DATA_VERSION,
    NVM_NR_CAL_DATA_CAL_FLAG_CHX_BANDX,
    NVM_NR_CAL_DATA_AGC_ANTX_CHX_BANDX,
    NVM_NR_CAL_DATA_APC_ANTX_CHX_BANDX,
    NVM_NR_CAL_DATA_PDET_CHX_BANDX,
    NVM_NR_CAL_DATA_FDIQ_ANTX_BANDX,
    NVM_NR_CAL_DATA_PA_DROOP_CHX_BANDX,

    NVM_NR_DOWNLOAD_NO_BASE = NVM_NR_NO_BASE + 0x100,
    NVM_NR_DOWNLOAD_BAND_INFO,
    NVM_NR_DOWNLOAD_APT_CHX_BANDX,
    NVM_NR_DOWNLOAD_RX_CHX_BANDX,

	NVM_C2K_CAL_DATA_NO_BASE			= 0xD000,
	NVM_C2K_CAL_DATA_CAL_VERSION		= 0xD001,
	NVM_C2K_CAL_DATA_CAL_FLAG,
	NVM_C2K_CAL_DATA_PRIM_AGC_BANDX,
	NVM_C2K_CAL_DATA_DIV_AGC_BANDX,
	NVM_C2K_CAL_DATA_APC_BANDX,
	NVM_C2K_CAL_DATA_CAL_INFO_BANDX,

	NVM_C2K_DOWNLOAD_PLATFORM_NO_BASE	= 0xD100,
	NVM_C2K_DOWNLOAD_PLATFORM_RFIC_TEMP,
	NVM_C2K_DOWNLOAD_PLATFORM_IQ_SETTING,
	NVM_C2K_DOWNLOAD_PLATFORM_COMMON_SETTING,
	NVM_C2K_DOWNLOAD_PLATFORM_SETTING2_BANDX,
	NVM_C2K_DOWNLOAD_PLATFORM_SETTING3_BANDX,
	NVM_C2K_DOWNLOAD_PLATFORM_RX_GAIN_TABLE_CFG,
	NVM_C2K_DOWNLOAD_PLATFORM_RSSI_LIMIT_CFG_BANDX,
	NVM_C2K_DOWNLOAD_PLATFORM_HARMONIC_CANCEL_CFG,

	NVM_C2K_DOWNLOAD_OPTIMIZE_NO_BASE		= 0xD500,
	NVM_C2K_DOWNLOAD_OPTIMIZE_PA_DCDC_CFG,
	NVM_C2K_DOWNLOAD_OPTIMIZE_TEMP_INDICATOR,
	NVM_C2K_DOWNLOAD_OPTIMIZE_TX_COMPEN_BANDX,
	NVM_C2K_DOWNLOAD_OPTIMIZE_APC_TEMP_COMP_BANDX,
	NVM_C2K_DOWNLOAD_OPTIMIZE_APC_VOLTAGE_COMP_BANDX,
	NVM_C2K_DOWNLOAD_OPTIMIZE_PWR_TS_COMP_BANDX,
	NVM_C2K_DOWNLOAD_OPTIMIZE_PHASE_COMP_BANDX,
	NVM_C2K_DOWNLOAD_OPTIMIZE_PAEN_TIME_ADJUST_BANDX,
	NVM_C2K_DOWNLOAD_OPTIMIZE_TRX_PATH_CFG,
	NVM_C2K_DOWNLOAD_OPTIMIZE_CAL_CONFIG,
	NVM_C2K_DOWNLOAD_OPTIMIZE_TX_DELAY_BANDX,
	NVM_C2K_DOWNLOAD_OPTIMIZE_DCXO_CFG,
	NVM_C2K_DOWNLOAD_OPTIMIZE_POWER_BACKOPFF_SETTING,
	NVM_C2K_DOWNLOAD_OPTIMIZE_HDT_TEMP_COMP_BANDX,
	NVM_C2K_DOWNLOAD_OPTIMIZE_RSCP_TEMP_COMP_BANDX,
	NVM_C2K_DOWNLOAD_OPTIMIZE_CALI_SETTING_BANDX,
	NVM_C2K_DOWNLOAD_OPTIMIZE_TX_SUBTEST_COMP_BANDX,
	NVM_C2K_DOWNLOAD_OPTIMIZE_CALI_CFG2,
	NVM_C2K_DOWNLOAD_OPTIMIZE_DCDC_CONTINUE_CFG_BAND1,
	NVM_C2K_DOWNLOAD_OPTIMIZE_DCDC_CONTINUE_CFG_BAND2,
	NVM_C2K_DOWNLOAD_OPTIMIZE_DEEP_CHANNEL_CFG_BANDX,
	NVM_C2K_DOWNLOAD_OPTIMIZE_HSPA_DCDC_CFG
} NV_OP_TYPE;
//Modem V3 CDMA
typedef struct
{
	uint32 CDAC;
	uint32 CAFC;
	uint32 Reserved[4];
}PC_C2K_CAL_AFC_REQ_CMD_T;
typedef struct
{
	uint32 status;
	uint32 Result[2];
}PC_C2K_CAL_AFC_RSP_T;
typedef struct
{
	uint16	Band;
	uint8	RfChain;
	uint8	Ant;
	uint16	OpType;
	uint16	Arfcn;
	uint16	PaMode;
	uint16	CmdMask;
	uint16	AptVal;
	uint16	TxGainIndex;
	uint16	IQOption;
	uint16	Reserved[3];
}PC_C2K_CAL_TX_TUNE_REQ_T;

typedef struct
{
	uint32	status;
	uint32	TxGainIndex;
	uint32	PdetVal[MAX_PC_MODEM_V3_PDET_RANGE];
	uint32	AptVal;
	uint32	Reserved[4];
}PC_C2K_CAL_TX_TUNE_RSP_T;

typedef struct
{
	uint16	Band;
	uint8	RfChain;
	uint8	Ant;
	uint16	OpType;
	uint16	Arfcn;
	uint16	PriRxGainIndex;
	uint16	DivRxGainIndex;
	uint16	Reserved[4];
}PC_C2K_CAL_RX_TUNE_REQ_T;

typedef struct
{
	int8 DigiBitSel;
	int8 DigiGain;
}PC_C2K_CAL_RX_POINT_T;
typedef struct
{
	uint32	status;
	uint32	PriGainCode;
	uint32	DivGainCode;
	uint32	PriRfIcRssi;
	uint32	DivRfIcRssi;
	PC_C2K_CAL_RX_POINT_T	PriDgain;
	PC_C2K_CAL_RX_POINT_T	DivDgain;
	uint32	Reserved[4];
}PC_C2K_CAL_RX_TUNE_RSP_T;
//Modem V3 CDMA TXRX
typedef struct
{
	uint16	PriAgcGainIndex;
	uint16	DivAgcGainIndex;
}PC_C2K_CAL_RX_GAIN_CONF;

typedef struct
{
	uint16	ApcCtrlWdBgn;
	uint16	ApcCtrlStep;
	uint8	StepNum;
	uint8	PaMode;
	uint16	AptVal;
}PC_C2K_CAL_TX_APT_CONF;

typedef struct
{
	uint8	Band;
	uint8	RfRxChain;
	uint8	RfTxChain;
	uint8	Reserved;
	uint16	RxGainConfCnt;
	uint16	TxAptConfCnt;
	uint16	DlArfcn;
	uint16	UlArfcn;
}PC_C2K_CAL_ARFCN_CONF;

typedef struct
{
	uint8	StepIntval;
	uint8	RfChainChangeIntval;
	uint8	Ver;
	uint8	Reserved;
	uint8	Ant;
	uint8	PriRxGainIndex;
	uint8	DivRxGainIndex;
	uint8	TrigPaMode;
	uint16	TrigApcCtrlWord;
	uint16	TrigAptVal;
	uint32	TrigArfcn;
	uint16	CmdMask;
	uint16	FreqCnt;
	uint16	AgcGainCnt;
	uint16	AptCnt;
}PC_C2K_CAL_TRX_FDT_HEADER_T;

typedef struct
{
	PC_C2K_CAL_TRX_FDT_HEADER_T	Header;
	PC_C2K_CAL_ARFCN_CONF	*pFreqConf;
	PC_C2K_CAL_RX_GAIN_CONF	*pRxConf;
	PC_C2K_CAL_TX_APT_CONF	*pTxConf;
}PC_C2K_CAL_TRX_FDT_REQ_T;

typedef struct
{
	uint32	status;
	uint32	results[2];
}PC_C2K_CAL_TRX_FDT_RSP_T;

//
typedef struct
{
	uint32	FuncType;
	uint32	Reserved[2];
}PC_C2K_CAL_TRX_FDT_RSLT_REQ_T;

typedef struct
{
	uint32	status;
	void	*pData;
}PC_C2K_CAL_TRX_FDT_RSLT_RSP_T;

typedef struct
{
	uint16 PdetVal[MAX_PC_MODEM_V3_PDET_RANGE];
}PC_C2K_CAL_PDET_T;

typedef struct
{
	uint32	PdtCnt;
	PC_C2K_CAL_PDET_T	*pPdetRlst;	
}PC_C2K_CAL_TRX_FDT_PDT_RLST_T;

typedef struct
{
	PC_C2K_CAL_RX_POINT_T	PriDgain;
	PC_C2K_CAL_RX_POINT_T	DivDgain;
}PC_C2K_CAL_RX_T;

typedef struct
{
	uint32 RssiCnt;
	PC_C2K_CAL_RX_T	*pRssiRslt;
}PC_C2K_CAL_TRX_FDT_RX_RLST_T;

typedef struct
{
	uint16 IQRlst[4];
}PC_C2K_CAL_IQ_IMB_T;
//RF chain query
typedef struct
{
	uint16	BandNum;
	uint16	Reserved;
	uint8	BandList[24];
}PC_C2K_CAL_RFCHAIN_REQ_T;

typedef struct
{
	uint8	RxChainNum;
	uint8	RxChain[MAX_PC_MODEM_V3_CDMA_DL_CHAIN_CNT];
	uint8	TxChainNum;
	uint8	TxChain[MAX_PC_MODEM_V3_CDMA_UL_CHAIN_CNT];
	uint8	Reserved;
}PC_C2K_CAL_RFCHAIN_RSP_T;
//Band list query
typedef struct
{
	uint32	BC0En : 1;
	uint32	BC1En : 1;
	uint32	BC2En : 1;
	uint32	BC3En : 1;
	uint32	BC4En : 1;
	uint32	BC5En : 1;
	uint32	BC6En : 1;
	uint32	BC7En : 1;

	uint32	BC8En : 1;
	uint32	BC9En : 1;
	uint32	BC10En : 1;
	uint32	BC11En : 1;
	uint32	BC12En : 1;
	uint32	BC13En : 1;
	uint32	BC14En : 1;
	uint32	BC15En : 1;

	uint32	BC16En : 1;
	uint32	BC17En : 1;
	uint32	BC18En : 1;
	uint32	BC19En : 1;
	uint32	BC20En : 1;
	uint32	BC21AEn : 1;
	uint32	BC21BEn : 1;

	uint32	BandReserv : 9;
}PC_C2K_CAL_BANDLIST_RSP_T;

SP_EXPORT SPRESULT SP_API SP_C2K_CAL_Active( SP_HANDLE hDiagPhone,BOOL bActive);
SP_EXPORT SPRESULT SP_API SP_C2K_CAL_TxTune( SP_HANDLE hDiagPhone,const PC_C2K_CAL_TX_TUNE_REQ_T *pTxReq, PC_C2K_CAL_TX_TUNE_RSP_T *pTxRlst);
SP_EXPORT SPRESULT SP_API SP_C2K_CAL_RxTune( SP_HANDLE hDiagPhone,const PC_C2K_CAL_RX_TUNE_REQ_T *pRxReq, PC_C2K_CAL_RX_TUNE_RSP_T* pRxRlst);
SP_EXPORT SPRESULT SP_API SP_C2K_CAL_TRX_FDT( SP_HANDLE hDiagPhone,const PC_C2K_CAL_TRX_FDT_REQ_T *pTRXReq, PC_C2K_CAL_TRX_FDT_RSP_T *pTRXRlst);
SP_EXPORT SPRESULT SP_API SP_C2K_CAL_TRX_FDT_Rlst_Query( SP_HANDLE hDiagPhone,const PC_C2K_CAL_TRX_FDT_RSLT_REQ_T *pTRXRlstReq, void *pTRXRlst);
SP_EXPORT SPRESULT SP_API SP_C2K_CAL_IQ_Imbalance( SP_HANDLE hDiagPhone,const uint32 AlgoVer, PC_C2K_CAL_IQ_IMB_T *pIQRlst);
SP_EXPORT SPRESULT SP_API SP_C2K_CAL_BandList_Query( SP_HANDLE hDiagPhone, PC_C2K_CAL_BANDLIST_RSP_T *pBandListRlst );
SP_EXPORT SPRESULT SP_API SP_C2K_CAL_AfcCal( SP_HANDLE hDiagPhone, const PC_C2K_CAL_AFC_REQ_CMD_T *pAfcReq, PC_C2K_CAL_AFC_RSP_T* pAfcRlst);
SP_EXPORT SPRESULT SP_API SP_C2K_CAL_Save2Flash(SP_HANDLE hDiagPhone);
//////////////////////////////////////////////////////////////////////////
typedef enum
{
	NST_C2K_RLT_INVALID		= 0,
	NST_C2K_RLT_RX_LEVLE	= 1,
	NST_C2K_RLT_RX_FER		= 2,
	NST_C2K_RLT_END
}NST_C2K_RLT_TYPE_E;
typedef enum
{
	NST_C2K_CTRL_TPC_EXT		= 0,
	NST_C2K_CTRL_PWR_MAXP		= 1,
	NST_C2K_CTRL_PWR_MINP		= 2,
	NST_C2K_CTRL_PWR_CONFIG		= 3,
	NST_C2K_CTRL_END
}NST_C2K_TPC_CTRL_E;
typedef enum
{
	INVALID_C2K_NST_RC = 0,
	NST_C2K_RC1,
	NST_C2K_RC2,
	NST_C2K_RC3,
	NST_C2K_RC4,
	NST_C2K_RC5,
	NST_C2K_RC6,
	NST_C2K_RC7,
	NST_C2K_RC8,
	NST_C2K_RC9,
	NST_C2K_RC10,
	NST_C2K_RC11,
	MAX_C2K_NST_RC
}NST_C2K_RC_E;
typedef struct
{
	uint32           DL_UARFCN;
	SP_BAND_INFO          band;
	uint32			   Rx_Chnl;
	uint32			   Tx_Chnl;
	uint16			       ant;
	uint16			 enableAFC;
	uint16		   RadioConfig;
	uint16		     WalshCode;
	uint32			  TPC_Algo;
	uint32		 TPC_Step_Size;
	uint32			Power_Type;
	uint32		   Power_Value;
	uint32			  FER_type; //0, FER; 1, SER
	uint32	   total_frame_num;
	uint32		  reserved[20];
} PC_C2K_NST_START_TEST_T, *LPPC_C2K_NST_START_TEST_T;
typedef struct
{
	uint16			       ant;
	uint16			 enableAFC;
	uint16		   RadioConfig;
	uint16		     WalshCode;
	uint32			  TPC_Algo;
	uint32		 TPC_Step_Size;
	uint32			Power_Type;
	uint32		   Power_Value;
	uint32			  FER_type; //0, FER; 1, SER
	uint32	   total_frame_num;
	uint32		  reserved[20];
} PC_C2K_NST_RECONFIG_T;
typedef struct
{
	uint16								 ant;
	uint16							 padding;
	uint32							FER_type; //0, FER; 1, SER
	uint32					 total_frame_num;
	uint32						 reserved[2];
}PC_C2K_NST_START_FER_T;
typedef struct
{
	uint16								type;
	uint16								 ant;
	uint32						 reserved[2];
}PC_C2K_NST_GET_RLT_T;
typedef struct
{
	int32							pri_rscp;
	int32							pri_rssi;
	int32							div_rscp;
	int32							div_rssi;
}PC_C2K_NST_GET_RLT_RSCP_T;
typedef struct
{
	uint32					  bad_frames_num;
	uint32			        total_frames_num;
	uint32					          status;				//0, done; 1, testing
}PC_C2K_NST_GET_RLT_FER_T;
SP_EXPORT SPRESULT SP_API SP_C2K_NST_Active( SP_HANDLE hDiagPhone );
SP_EXPORT SPRESULT SP_API SP_C2K_NST_Start( SP_HANDLE hDiagPhone, const PC_C2K_NST_START_TEST_T* req );
SP_EXPORT SPRESULT SP_API SP_C2K_NST_ReConfig( SP_HANDLE hDiagPhone, const PC_C2K_NST_RECONFIG_T* req );
SP_EXPORT SPRESULT SP_API SP_C2K_NST_StartFER( SP_HANDLE hDiagPhone, const PC_C2K_NST_START_FER_T* req );
SP_EXPORT SPRESULT SP_API SP_C2K_NST_GetRlt( SP_HANDLE hDiagPhone, const PC_C2K_NST_GET_RLT_T *req, void* rlt );
SP_EXPORT SPRESULT SP_API SP_C2K_NST_Stop( SP_HANDLE hDiagPhone );
SP_EXPORT SPRESULT SP_API SP_C2K_NST_DeActive( SP_HANDLE hDiagPhone );
#if _MSC_VER > 1000
#pragma endregion
#endif
#endif /* _PHONECOMMAND_H_2B41BCAA_1B96_409C_A2F5_ED05EF4ABDD5_*/
