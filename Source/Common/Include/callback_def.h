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
#if !defined(AFX_CALLBACK_DEF_H__3C71714E_9156_4801_B01D_E4079A65C17A__INCLUDED_)
#define AFX_CALLBACK_DEF_H__3C71714E_9156_4801_B01D_E4079A65C17A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "global_err.h"
#include "IDevMonitor.h"

/// Callback data type
typedef enum
{
    CALLBACK_TEST_STATUS = 0,    
    CALLBACK_TEST_ITEM   = 1,
    CALLBACK_DUT_INFO    = 2,  
    CALLBACK_TEST_RESULT = 3, 
    CALLBACK_HTML_VIEW   = 4,
    CALLBACK_DUT_ASSERT  = 5,
    CALLBACK_USB_STATE   = 6,
    CALLBACK_LOSS_UPDATE = 7,
    CALLBACK_COMMON_MESSAGE = 8,
    CALLBACK_CUSTOMIZED_DATA = 9,       // 2018/03/21 JXP 客户可以处理的数据，比如SimLock解锁码，SOTER Key等

    MAX_CALLBACK_DATA
} CALLBACKDATA_TYPE;

typedef struct
{
    CALLBACKDATA_TYPE eType;
    /*
        eType          |            lpData
    CALLBACK_TEST_STATUS       Pointer to structure "CALLBACKDATA_TEST_STATUS" which is defined in "FrameworkExport.h"
    CALLBACK_TEST_ITEM         Pointer to structure "CALLBACKDATA_TEST_ITEM"   which is defined in "SpatLibExport.h"
    CALLBACK_DUT_INFO          Pointer to structure "CALLBACKDATA_DUT_INFO"    which is defined in "SpatLibExport.h"
    CALLBACK_TEST_RESULT       Pointer to structure "CALLBACKDATA_TEST_RESULT" which is defined in "FrameworkExport.h"
    CALLBACK_HTML_VIEW         Pointer to structure "CALLBACKDATA_HTML_VIEW"   which is defined in "SpatLibExport.h"
    CALLBACK_DUT_ASSERT        Pointer to structure "CALLBACKDATA_DUT_ASSERT"  which is defined in "FrameworkExport.h"
    CALLBACK_USB_STATE         Pointer to structure "CALLBACKDATA_USB_STATE"   which is defined in "FrameworkExport.h"
    CALLBACK_CUSTOMIZED_DATA   Pointer to structure "CALLBACKDATA_CUSTOMIZED_DATA"   which is defined in "ISIMLockMgr.h"   
    */
    LPCVOID lpData;

} SPCALLBACK_DATA, *LPSPCALLBACK_DATA;
typedef const SPCALLBACK_DATA* LPCSPCALLBACK_DATA; 

/// Action callback parameter definition
typedef BOOL (CALLBACK *LPSPDATACALLBACK)(LPCSPCALLBACK_DATA lpcbData, LPCVOID pParam); 
typedef struct _tagSPCALLBACK_PARAM
{
    LPSPDATACALLBACK pFunc;       
    LPCVOID pParam;

    STRUCT_INITIALIZE(_tagSPCALLBACK_PARAM);
} SPCALLBACK_PARAM, *LPSPCALLBACK_PARAM;
typedef const SPCALLBACK_PARAM* LPCSPCALLBACK_PARAM;

typedef struct  
{
    LPCWSTR lpMessage;
    LPCWSTR lpActionName;
} CALLBACKDATA_DUT_COMMON_MESSAGE;

/// 
/*  You can combine options listed below by using the bitwise-OR (|) operator.
   
   SPAT_LEVEL is divided by two parts:
   - Part1 (bit24 - bit31): Specifies whether the item is only for display, save into report file or both.
   - Part2 (bit0  - bit23): Specifies the item category. 
   31           23           15            7            0 (bit)   
    |            |            |            |            |
*/
#define LEVEL_MAX_BITS      (32)
#define LEVEL_HOST_OFFSET   (24)
#define LEVEL_DATA_OFFSET   ( 0)
typedef enum
{	
    LEVEL_UI      = 0x01 << LEVEL_HOST_OFFSET,
    LEVEL_REPORT  = 0x02 << LEVEL_HOST_OFFSET,
    LEVEL_ITEM    = (LEVEL_UI | LEVEL_REPORT),
    
/*
// From Wei.Song
;         //  0x00：不上传任何测试数据
;         //  0x01：基础数据（SN、手机版本等）
;         //  0x02：综测、CurrentTest数据
;         //  0x04：校准中间数据（从仪器或手机获取的测试数据）
;         //  0x08：校准NV、校准差值计算数据
;         //  0x10：其他没有明确定义的数据
*/
    LEVEL_NONE    = 0x000000 << LEVEL_DATA_OFFSET,
    LEVEL_INFO    = 0x000001 << LEVEL_DATA_OFFSET,
    LEVEL_FT      = 0x000002 << LEVEL_DATA_OFFSET,
    LEVEL_CURRENT = 0x000002 << LEVEL_DATA_OFFSET, 
    LEVEL_CAL     = 0x000004 << LEVEL_DATA_OFFSET,
    LEVEL_NV      = 0x000008 << LEVEL_DATA_OFFSET,
    LEVEL_MISC    = 0x000010 << LEVEL_DATA_OFFSET,

    LEVEL_DEBUG   = 0x000010 << LEVEL_DATA_OFFSET

} SPAT_LEVEL;
#define ISLEVELNONE(lv) ((((lv)<<(LEVEL_MAX_BITS-LEVEL_HOST_OFFSET)) >> (LEVEL_MAX_BITS-LEVEL_HOST_OFFSET)) == LEVEL_NONE)

#define NOLOWLMT        (INVALID_NEGATIVE_DOUBLE_VALUE)
#define NOUPPLMT        (INVALID_POSITIVE_DOUBLE_VALUE)

typedef struct _tagSPAT_VALUE
{
    double low;
    double val;
    double upp;  

#ifdef __cplusplus
    _tagSPAT_VALUE(void)
    {
        low = 0.0;
        upp = 0.0;
        val = INVALID_NEGATIVE_DOUBLE_VALUE;
    }

    operator bool()const {
        if (IS_EQUAL(low, INVALID_NEGATIVE_DOUBLE_VALUE))
        {
            return val <= upp;
        }
        else if (IS_EQUAL(upp, INVALID_POSITIVE_DOUBLE_VALUE))
        {
            return val >= low;
        }
        else
        {
            return IN_RANGE(low, val, upp);
        }
    };
#endif

} SPAT_VALUE;

/*
SPCALLBACK_DATA:: eType = CALLBACK_TEST_ITEM;
SPCALLBACK_DATA::lpData = CALLBACKDATA_TEST_ITEM;
*/

typedef struct _tagCALLBACKDATA_TEST_ITEM
{ 
    /*
        SPCALLBACK_DATA::eType = CALLBACK_TEST_ITEM
        Modify history:
        - nMagic(0x01): Draft release
        - nMagic(0x02): 20180905 by Xiaoping Divide nLevel into 2 parts.

    */
    UINT32             nMagic;      /// Structure version
    UINT32             nLevel;	    /// SPAT_LEVEL
    LPCSTR             lpName;      /// Test item name
    LPCSTR             lpBand;      /// Test band,  if NULL, no band information
    INT32            nChannel;      /// Channel, if < 0, invalid channel
    LPCSTR             lpUnit;      /// Unit 
    LPCSTR             lpCond;      /// Test condition separated by ';', if NULL, no condition
                                    /// For example:
                                    /// "CellPower = -70.0; PCL = 5; GainValue = 0x51DE" 
    SPAT_VALUE          Value;      /// Test value
    UINT8              result;      /// pass or fail
    LPCWSTR      lpActionName;      /// Action name

#ifdef __cplusplus
    _tagCALLBACKDATA_TEST_ITEM(void)
    {
        nMagic   = 0x02;
        nLevel   = LEVEL_UI|LEVEL_DEBUG;
        lpName   = "Unknown";
        lpBand   = NULL;
        nChannel = -1;
        lpUnit   = "-";
        lpCond   = NULL;
        result   = FAIL;
        lpActionName = NULL;
    }
#endif

} CALLBACKDATA_TEST_ITEM, *LPCALLBACKDATA_TEST_ITEM;
typedef const CALLBACKDATA_TEST_ITEM* LPCCALLBACKDATA_TEST_ITEM;

//////////////////////////////////////////////////////////////////////////
/// CALLBACKDATA_DUT_INFO::lpName 
#define DUT_INFO_UID            ("UID"     )
#define DUT_INFO_SN1            ("SN1"     ) 
#define DUT_INFO_SN2            ("SN2"     )
#define DUT_INFO_IMEI1          ("IMEI1"   )
#define DUT_INFO_IMEI2          ("IMEI2"   )
#define DUT_INFO_CP             ("CP"      )
#define DUT_INFO_AP             ("AP"      )
#define DUT_INFO_BT             ("BT"      )
#define DUT_INFO_WIFI           ("WIFI"    )
#define DUT_INFO_MES            ("MES"     )
#define DUT_INFO_ICCID          ("ICCID"   )
#define DUT_INFO_IMSI           ("IMSI"    )
#define DUT_INFO_EID            ("EID"     )

/*
SPCALLBACK_DATA:: eType = CALLBACK_DUT_INFO;
SPCALLBACK_DATA::lpData = CALLBACKDATA_DUT_INFO;
*/
typedef struct _tagCALLBACKDATA_DUT_INFO
{
    /*
        SPCALLBACK_DATA::eType = CALLBACK_DUT_INFO
    */
    LPCSTR lpName;
    LPCSTR lpInfo;

#ifdef __cplusplus
    _tagCALLBACKDATA_DUT_INFO(void)
    {
        lpName = NULL;
        lpInfo = NULL;
    }
#endif

} CALLBACKDATA_DUT_INFO, *LPCALLBACKDATA_DUT_INFO;

/*
SPCALLBACK_DATA:: eType = CALLBACK_HTML_VIEW;
SPCALLBACK_DATA::lpData = CALLBACKDATA_HTML_VIEW;
*/
#define POPUP_WINDOW_CENTER     (0x00000001)
typedef struct  
{
    LPCWSTR   lpszTitle;
    UINT32  u32WndStyle;
    INT32    x;
    INT32    y;
    INT32   cx;
    INT32   cy;
    
} WINDOW_PROPERTY;

typedef struct  
{
    LPCWSTR lpszHtmlFile;  // Specifies the <.html> file path
    LPCWSTR lpszJsonFile;
    WINDOW_PROPERTY  Wnd;

} CALLBACKDATA_HTML_VIEW;

 
/// Framework CallBack
typedef enum
{
    START   = 0,
    RETRY   = 1,
    STOP    = 2,
    WORK    = 3
} SPAT_STATE_E;

/*
SPCALLBACK_DATA:: eType = CALLBACK_TEST_STATUS;
SPCALLBACK_DATA::lpData = CALLBACKDATA_TEST_STATUS;
*/
typedef struct 
{
    /*
        SPCALLBACK_DATA::eType = CALLBACK_TEST_STATUS
    */
    SPAT_STATE_E    eState;
    LPCWSTR   lpActionName;
    CHAR      szRepeat[30];   // already repeated count / total repeat count, Example: 8/15  
    SPRESULT       resCode;
    CHAR  szRepairCode[20];
    UINT32      u32Elapsed;
    UINT32     u32CurrStep;
    UINT32    u32TotalStep;
 
} CALLBACKDATA_TEST_STATUS, *LPCALLBACKDATA_TEST_STATUS;
typedef const CALLBACKDATA_TEST_STATUS* LPCCALLBACKDATA_TEST_STATUS;

/*
SPCALLBACK_DATA:: eType = CALLBACK_TEST_RESULT;
SPCALLBACK_DATA::lpData = CALLBACKDATA_TEST_RESULT;
*/
typedef struct _tagCALLBACKDATA_TEST_RESULT
{
    /*
        SPCALLBACK_DATA::eType = CALLBACK_TEST_RESULT
    */
    SPRESULT       errCode; 
    CHAR  szRepairCode[20];
    LPCWSTR   lpActionName;

    STRUCT_INITIALIZE(_tagCALLBACKDATA_TEST_RESULT);
} CALLBACKDATA_TEST_RESULT, *LPCALLBACKDATA_TEST_RESULT;
typedef const CALLBACKDATA_TEST_RESULT* LPCCALLBACKDATA_TEST_RESULT;


/*
SPCALLBACK_DATA:: eType = CALLBACK_USB_STATE;
SPCALLBACK_DATA::lpData = CALLBACKDATA_USB_STATE;
*/
typedef struct  
{
    UINT32  nPlugState;   // 1 : plugged in,  2: plugged out
    UINT32  nPort;
    LPCWSTR lpName;
    LPVOID  lpData;       // No use, reserved

} CALLBACKDATA_USB_STATE;


/*
SPCALLBACK_DATA:: eType = CALLBACK_DUT_ASSERT;
SPCALLBACK_DATA::lpData = CALLBACKDATA_DUT_ASSERT;
*/
typedef struct  
{
    DUT_ASSERT_STATE eState;       
    LPVOID lpData;

} CALLBACKDATA_DUT_ASSERT;

#define  CUSTOMIZED_DATA_SIMLOCKKEY         (LPCSTR)("SimLockKey")
#define  CUSTOMIZED_DATA_SOTER_ATTK         (LPCSTR)("SoterATTK")
typedef struct _tagCALLBACKDATA_CUSTOMIZED_DATA
{
    /*
        SPCALLBACK_DATA::eType = CALLBACK_CUSTOMIZED_DATA
    */
    LPCSTR  lpName;
    LPCVOID lpData;  // 根据lpName不同，定义也不同
    /*
                     lpName                |           lpData                   |            .h
      1#     CUSTOMIZED_DATA_SIMLOCKKEY          Pointer of SIMLOCKKEY_INFO            Common\Include\ISIMLockMgr.h
      2#     CUSTOMIZED_DATA_SOTER_ATTK    |     Pointer of SOTER_INFO_T        |      Common\Include\IDataBaseMgr.h
    */

#ifdef __cplusplus
    _tagCALLBACKDATA_CUSTOMIZED_DATA(void)
    {
        lpName = NULL;
        lpData = NULL;
    }
#endif
} CALLBACKDATA_CUSTOMIZED_DATA, *LPCALLBACKDATA_CUSTOMIZED_DATA;


#endif /* AFX_CALLBACK_DEF_H__3C71714E_9156_4801_B01D_E4079A65C17A__INCLUDED_ */