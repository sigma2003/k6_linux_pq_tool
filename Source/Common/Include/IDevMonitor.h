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
#pragma once 


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///
/// Device plug or remove event
///
#define SPDBT_DEVICEARRIVAL     (0x0001)        /// plugged
#define SPDBT_DEVICEREMOVE      (0x0002)        /// removed

typedef enum 
{
    SPDBT_UNKNOWN = 0,     
    SPDBT_PORT,             /// Serial port
    SPDBT_MODEM,            /// Modem

    SPDBT_MAX_TYPE
} SPDBT_TYPE;

///
#define SPDBT_NAME_MAX_LEN      (256)
typedef struct
{
    SPDBT_TYPE  eType;                        /// Device type
    UINT  nPortNum;                           /// Port number
    WCHAR szPortName[SPDBT_NAME_MAX_LEN];     /// Short name for the port,in format like "COM X"
    WCHAR szFriendlyName[SPDBT_NAME_MAX_LEN]; /// Friendly name for the port device
    WCHAR szDescription[SPDBT_NAME_MAX_LEN];  /// Description of the port
    UINT  bExist;

} SPDBT_INFO;

///
enum DUT_ASSERT_STATE
{
    INVALID_STATE   = 0,
    /*
      @param  - lpData: LPCSTR to the assert file & line information string
      @return, TRUE : Start to dump memory (t); 
               FALSE: No dump action, *.ass file will be created, and assert information will be written into *.ass file.
    Example: 
        File:  atc_basic_cmd.c
        Line:  18095
        PASSERT(FALSE)
    */
    ASSERT_INFO     = 1,
    /*
        Start to dump memory
        @param  - lpData: NULL
    */
    MEM_DUMP_START  = 2,
    /*  
        Indicates memory dump is finished.
        @param  - lpData: LPCWSTR to path of the assert file (*.logel)
    */
    MEM_DUMP_END    = 3,
    /*
        Error happens while memory dumping and meantime the dump process will abort immediately.
        @param  - lpData: UINT indicates the error code
    */
    MEM_DUMP_ERROR  = 4
};

enum DUMP_ERROR 
{
    DUMP_TIMEOUT          = 0x01,
    DUMP_INTERVAL_TIMEOUT = 0x02,
    DUMP_VCOM_PLUGGED_OUT = 0x03,
};

//////////////////////////////////////////////////////////////////////////
/// DUT Monitor Virtual Interface 
///
class IDevMonitor
{
public:
    virtual ~IDevMonitor(void) { };

    ///
    /// USB plugged or removed state notification
    /// @param nEvent - SPDBT_DEVICEARRIVAL or SPDBT_DEVICEREMOVE
    /// @param lpData - Pointer to 'SPDBT_INFO' structure.
    ///
    virtual void OnDevChange(INT nEvent, LPCVOID lpData) = 0;

    ///
    /// DUT assert notification 
    /// 
    virtual BOOL OnDevAssert(DUT_ASSERT_STATE eState, LPCVOID lpData) = 0;
};