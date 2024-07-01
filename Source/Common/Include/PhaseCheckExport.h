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
#ifndef _PHASECHECKEXPORT_DC66B9E5_CD1F_4838_9DCE_1A7CC79564E1_H_
#define _PHASECHECKEXPORT_DC66B9E5_CD1F_4838_9DCE_1A7CC79564E1_H_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef PHASECHECK_EXPORT
#undef PHASECHECK_EXPORT
#endif
#ifdef __cplusplus
    #ifdef _PHASECHECK_EXPORTS
        #define PHASECHECK_EXPORT extern "C" __declspec (dllexport)
    #else
        #define PHASECHECK_EXPORT extern "C" __declspec (dllimport)
    #endif
#else
    #ifdef _SPHASECHECK_EXPORTS
        #define PHASECHECK_EXPORT __declspec (dllexport)
    #else
        #define PHASECHECK_EXPORT __declspec (dllimport)
    #endif
#endif


typedef enum
{
    PHASECHECK_PASS = 0,
    PHASECHECK_INVALID_CONFIG_FILE,     // PhaseCheck.ini文件中内容不正确
    PHASECHECK_INVALID_PARAMETER,       // 无效的输入参数，比如空指针
    PHASECHECK_INVALID_MAGIC_NUMBER,    // 无效的PhaseCheck数据结构
    PHASHCHECK_STATION_NOT_EXIST,       // 站位不存在
    PHASHCHECK_STATION_NOT_TEST,        // 站位未测试
    PHASHCHECK_STATION_NOT_PASS,        // 站位未通过     
    PHASHCHECK_SAVE_FAIL,               // 更新站位信息失败
    PHASECHECK_LOAD_FAIL                // 读取站位信息失败

} PHASECHECK_RESULT;


/*
    Initialize PhaseCheck of miscdata according to PhaseCheck.ini 根据PhaseCheck.INI文件中配置初始化PhaseCheck数据
    @param  - [IN ] hDiagPhone:  PhoneCommand句柄
    @param  - [IN ] lpszSN1/lpszSN2: 指定SN1和SN2，可为空
    @return - 函数执行结果
*/
PHASECHECK_EXPORT PHASECHECK_RESULT  InitPhase(SP_HANDLE hDiagPhone, LPCSTR lpszSN1, LPCSTR lpszSN2);
typedef PHASECHECK_RESULT (*pfInitPhase)(SP_HANDLE, LPCSTR, LPCSTR);


/*
    Check whether previous station pass or not 检查上个站位测试是否通过
    @param  - [IN ] hDiagPhone:  PhoneCommand句柄
    @param  - [IN ] lpszPrevStation: 指定上一个站位的站名
    @return - 函数执行结果
*/
PHASECHECK_EXPORT PHASECHECK_RESULT  CheckPhase(SP_HANDLE hDiagPhone, LPCSTR lpszPrevStation);
typedef PHASECHECK_RESULT (*pfCheckPhase)(SP_HANDLE, LPCSTR);

/*
    Update station result 更新当前站位测试结果
    @param  - [IN ] hDiagPhone:  PhoneCommand句柄
    @param  - [IN ] lpszCurrStation: 指定当前测试站位的站名
    @param  - [IN ] bPASS: 当前站位测试PASS还是FAIL
    @param  - [IN ] lpszFailDescription: 测试失败的具体原因
    @return -函数执行结果
*/
PHASECHECK_EXPORT PHASECHECK_RESULT UpdatePhase(
    SP_HANDLE hDiagPhone, 
    LPCSTR lpszCurrStation, 
    BOOL bPASS, 
    LPCSTR lpszFailDescription
);
typedef PHASECHECK_RESULT (*pfUpdatePhase)(SP_HANDLE, LPCSTR, BOOL, LPCSTR);

/*
    Check all stations result 检查所有站位的测试结果
    @param  - [IN ] hDiagPhone:  PhoneCommand句柄
    @param  - [OUT] pbAllPass: 只有当所有的站位都PASS的前提下才返回TRUE，否则返回FALSE
    @param  - [OUT] pResult: 每个站位的测试结果
    @return - 函数执行结果
*/
typedef struct  
{
    CHAR name[32];
    PHASECHECK_RESULT result;
} STATION_RESULT;

typedef struct _tagSTATION_RESULTS
{
    UINT32 count;
    STATION_RESULT station[32];

#ifdef __cplusplus
    _tagSTATION_RESULTS(void) {
        ZeroMemory(this, sizeof(*this));
    }
#endif

} STATION_RESULTS;

PHASECHECK_EXPORT PHASECHECK_RESULT CheckAllStations(SP_HANDLE hDiagPhone, BOOL* pbAllPass, STATION_RESULTS* pResult);
typedef PHASECHECK_RESULT (*pfCheckAllStations)(SP_HANDLE, BOOL*, STATION_RESULTS*);

#endif /* _PHASECHECKEXPORT_DC66B9E5_CD1F_4838_9DCE_1A7CC79564E1_H_ */