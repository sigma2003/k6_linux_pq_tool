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
#ifndef _TSTRINGDEFINE_H_
#define _TSTRINGDEFINE_H_


/////////////////////////////////////////////////////////////////////////////


#if (_MSC_VER <= 1200)          /// VC6.0-

/// 禁止警告：VC6.0 中 BUG
#pragma warning (disable: 4018)
#pragma warning (disable: 4097)
#pragma warning (disable: 4100)
#pragma warning (disable: 4127)
#pragma warning (disable: 4146)
#pragma warning (disable: 4211)
#pragma warning (disable: 4244)
#pragma warning (disable: 4245)
#pragma warning (disable: 4284)
#pragma warning (disable: 4511)
#pragma warning (disable: 4512)
#pragma warning (disable: 4514)
#pragma warning (disable: 4652)
#pragma warning (disable: 4663)
#pragma warning (disable: 4710)
#pragma warning (disable: 4786)

/// 禁止警告：VC6.0 中 BUG
#pragma warning(push, 3)
#include <string>
#pragma warning( pop)

#else                           /// VC7.0+

#include <string>

#endif


/////////////////////////////////////////////////////////////////////////////


#include <typeinfo>
#include "TBaseDefine.h"


/////////////////////////////////////////////////////////////////////////////


using namespace std;


/////////////////////////////////////////////////////////////////////////////


#ifdef UNICODE

/// 字符串标志
#define STRING_FLAG                                         UNICODE_FLAG

/// 字符串
typedef wstring                                             String;

#else

/// 字符串标志
#define STRING_FLAG                                         ASCII_FLAG

/// 字符串
typedef string                                              String;

#endif


/////////////////////////////////////////////////////////////////////////////


/// 检查小数类型
/// @param TValue - 值类型
#define _CheckDecimalType(TValue)                                           \
    ((string(typeid(TValue).name()).find("float") != string.npos)           \
        || (string(typeid(TValue).name()).find("double") != string.npos))


/////////////////////////////////////////////////////////////////////////////


/// 扩展类型：非线程安全
typedef struct TExtend
{
public:

    /// ID
    String strId;

    /// TAG
    String strTag;

    /// TAG
    TReserved unTag;


    /// 构造函数
    TExtend(VOID)
    {
        unTag.pValue = NULL;
    }


    /// 析构函数
    virtual ~TExtend(VOID)
    {
        unTag.pValue = NULL;
    }
}*TExtendPtr;


/////////////////////////////////////////////////////////////////////////////


#endif