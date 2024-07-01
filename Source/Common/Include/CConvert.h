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
#ifndef _CCONVERT_H_
#define _CCONVERT_H_


/////////////////////////////////////////////////////////////////////////////


#include "TStringDefine.h"
#include <sstream>


/////////////////////////////////////////////////////////////////////////////


/// 进制类型
struct FRAMEWORK_CORE_API TRadix
{  
public:
    
    /// 进制类型枚举
    enum E
    {           
        /// 二进制
        Binary = 2,
        
        /// 八进制
        Octal = 8,
        
        /// 十进制：默认值
        Decimal = 10,
        
        /// 十六进制
        Hex = 16,
        
        /// 三十二进制
        Duotricenary = 32,
        
        /// 三十六进制
        ThirtySix = 36
    };


    /// 取得进制名
    /// @param eRadix - 进制
    /// @return 空字符串=无效；非空字符串=进制名
    static String GetRadixName(TRadix::E eRadix);

    /// 取得进制
    /// @param strRadixName - 进制名，非空字符串
    /// @param eDefaultValue - 默认值，默认值=TRadix::Decimal
    /// @return 进制
    static TRadix::E GetRadix(CONST String &strRadixName,
        TRadix::E eDefaultValue = TRadix::Decimal);

private:

    /// 构造函数：屏蔽外部构造操作
    TRadix(VOID);
};


/////////////////////////////////////////////////////////////////////////////


/// 默认转换值
#define DEFAULT_CONVERT_VALUE                                           0


/////////////////////////////////////////////////////////////////////////////


/// 转换类：静态类、线程安全
class FRAMEWORK_CORE_API CConvert
{
public:
    
    /// 转换成 ASCII 字符串
    /// @param nValue - 数值
    /// @param eRadix - 进制，默认值=TRadix::Decimal
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return ASCII 字符串，非空字符串，不包含进制头（例如 0x）
    static string ToAscii(INT nValue, TRadix::E eRadix = TRadix::Decimal, BOOL bUpperOrLower = TRUE);

    /// 转换成 UNICODE 字符串
    /// @param nValue - 数值
    /// @param eRadix - 进制，默认值=TRadix::Decimal
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return UNICODE 字符串，非空字符串，不包含进制头（例如 0x）
    static wstring ToUnicode(INT nValue, TRadix::E eRadix = TRadix::Decimal, BOOL bUpperOrLower = TRUE);

    /// 转换成字符串
    /// @param nValue - 数值
    /// @param eRadix - 进制，默认值=TRadix::Decimal
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 字符串，非空字符串，不包含进制头（例如 0x）
    static String ToString(INT nValue, TRadix::E eRadix = TRadix::Decimal, BOOL bUpperOrLower = TRUE);

    /// 转换成 ASCII 字符串
    /// @param nValue - 数值
    /// @param eRadix - 进制，默认值=TRadix::Decimal
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return ASCII 字符串，非空字符串，不包含进制头（例如 0x）
    static string ToAscii(UINT nValue, TRadix::E eRadix = TRadix::Decimal, BOOL bUpperOrLower = TRUE);
    
    /// 转换成 UNICODE 字符串
    /// @param nValue - 数值
    /// @param eRadix - 进制，默认值=TRadix::Decimal
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return UNICODE 字符串，非空字符串，不包含进制头（例如 0x）
    static wstring ToUnicode(UINT nValue, TRadix::E eRadix = TRadix::Decimal, BOOL bUpperOrLower = TRUE);
    
    /// 转换成字符串
    /// @param nValue - 数值
    /// @param eRadix - 进制，默认值=TRadix::Decimal
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 字符串，非空字符串，不包含进制头（例如 0x）
    static String ToString(UINT nValue, TRadix::E eRadix = TRadix::Decimal, BOOL bUpperOrLower = TRUE);

    /// 转换成 ASCII 字符串
    /// @param nValue - 数值
    /// @param eRadix - 进制，默认值=TRadix::Decimal
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return ASCII 字符串，非空字符串，不包含进制头（例如 0x）
    static string ToAscii(LONG nValue, TRadix::E eRadix = TRadix::Decimal, BOOL bUpperOrLower = TRUE);

    /// 转换成 UNICODE 字符串
    /// @param nValue - 数值
    /// @param eRadix - 进制，默认值=TRadix::Decimal
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return UNICODE 字符串，非空字符串，不包含进制头（例如 0x）
    static wstring ToUnicode(LONG nValue, TRadix::E eRadix = TRadix::Decimal, BOOL bUpperOrLower = TRUE);

    /// 转换成字符串
    /// @param nValue - 数值
    /// @param eRadix - 进制，默认值=TRadix::Decimal
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 字符串，非空字符串，不包含进制头（例如 0x）
    static String ToString(LONG nValue, TRadix::E eRadix = TRadix::Decimal, BOOL bUpperOrLower = TRUE);

    /// 转换成 ASCII 字符串
    /// @param nValue - 数值
    /// @param eRadix - 进制，默认值=TRadix::Decimal
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return ASCII 字符串，非空字符串，不包含进制头（例如 0x）
    static string ToAscii(ULONG nValue, TRadix::E eRadix = TRadix::Decimal, BOOL bUpperOrLower = TRUE);
    
    /// 转换成 UNICODE 字符串
    /// @param nValue - 数值
    /// @param eRadix - 进制，默认值=TRadix::Decimal
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return UNICODE 字符串，非空字符串，不包含进制头（例如 0x）
    static wstring ToUnicode(ULONG nValue, TRadix::E eRadix = TRadix::Decimal, BOOL bUpperOrLower = TRUE);
    
    /// 转换成字符串
    /// @param nValue - 数值
    /// @param eRadix - 进制，默认值=TRadix::Decimal
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 字符串，非空字符串，不包含进制头（例如 0x）
    static String ToString(ULONG nValue, TRadix::E eRadix = TRadix::Decimal, BOOL bUpperOrLower = TRUE);

    /// 转换成 ASCII 字符串
    /// @param nValue - 数值
    /// @param eRadix - 进制，默认值=TRadix::Decimal
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return ASCII 字符串，非空字符串，不包含进制头（例如 0x）
    static string ToAscii(LONGLONG nValue, TRadix::E eRadix = TRadix::Decimal, BOOL bUpperOrLower = TRUE);

    /// 转换成 UNICODE 字符串
    /// @param nValue - 数值
    /// @param eRadix - 进制，默认值=TRadix::Decimal
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return UNICODE 字符串，非空字符串，不包含进制头（例如 0x）
    static wstring ToUnicode(LONGLONG nValue, TRadix::E eRadix = TRadix::Decimal, BOOL bUpperOrLower = TRUE);

    /// 转换成字符串
    /// @param nValue - 数值
    /// @param eRadix - 进制，默认值=TRadix::Decimal
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 字符串，非空字符串，不包含进制头（例如 0x）
    static String ToString(LONGLONG nValue, TRadix::E eRadix = TRadix::Decimal, BOOL bUpperOrLower = TRUE);

    /// 转换成 ASCII 字符串
    /// @param nValue - 数值
    /// @param eRadix - 进制，默认值=TRadix::Decimal
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return ASCII 字符串，非空字符串，不包含进制头（例如 0x）
    static string ToAscii(ULONGLONG nValue, TRadix::E eRadix = TRadix::Decimal, BOOL bUpperOrLower = TRUE);
    
    /// 转换成 UNICODE 字符串
    /// @param nValue - 数值
    /// @param eRadix - 进制，默认值=TRadix::Decimal
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return UNICODE 字符串，非空字符串，不包含进制头（例如 0x）
    static wstring ToUnicode(ULONGLONG nValue, TRadix::E eRadix = TRadix::Decimal, BOOL bUpperOrLower = TRUE);
    
    /// 转换成字符串
    /// @param nValue - 数值
    /// @param eRadix - 进制，默认值=TRadix::Decimal
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 字符串，非空字符串，不包含进制头（例如 0x）
    static String ToString(ULONGLONG nValue, TRadix::E eRadix = TRadix::Decimal, BOOL bUpperOrLower = TRUE);

    /// 转换成 ASCII 字符串
    /// @param fValue - 数值
    /// @param uDigits - 精度位，＞＝0（大于 MAX_FLOAT_DIGITS 时精度无效），默认值=DEFAULT_FLOAT_DIGITS
    /// @return ASCII 字符串，非空字符串，不包含进制头（例如 0x）
    static string ToAscii(FLOAT fValue, UINT uDigits = DEFAULT_FLOAT_DIGITS);

    /// 转换成 UNICODE 字符串
    /// @param fValue - 数值
    /// @param uDigits - 精度位，＞＝0（大于 MAX_FLOAT_DIGITS 时精度无效），默认值=DEFAULT_FLOAT_DIGITS
    /// @return UNICODE 字符串，非空字符串，不包含进制头（例如 0x）
    static wstring ToUnicode(FLOAT fValue, UINT uDigits = DEFAULT_FLOAT_DIGITS);

    /// 转换成字符串
    /// @param fValue - 数值
    /// @param uDigits - 精度位，＞＝0（大于 MAX_FLOAT_DIGITS 时精度无效），默认值=DEFAULT_FLOAT_DIGITS
    /// @return 字符串，非空字符串，不包含进制头（例如 0x）
    static String ToString(FLOAT fValue, UINT uDigits = DEFAULT_FLOAT_DIGITS);

    /// 转换成 ASCII 字符串
    /// @param dValue - 数值
    /// @param uDigits - 精度位，＞＝0（大于 MAX_DOUBLE_DIGITS 时精度无效），默认值=DEFAULT_DOUBLE_DIGITS
    /// @return ASCII 字符串，非空字符串，不包含进制头（例如 0x）
    static string ToAscii(DOUBLE dValue, UINT uDigits = DEFAULT_DOUBLE_DIGITS);

    /// 转换成 UNICODE 字符串
    /// @param dValue - 数值
    /// @param uDigits - 精度位，＞＝0（大于 MAX_DOUBLE_DIGITS 时精度无效），默认值=DEFAULT_DOUBLE_DIGITS
    /// @return UNICODE 字符串，非空字符串，不包含进制头（例如 0x）
    static wstring ToUnicode(DOUBLE dValue, UINT uDigits = DEFAULT_DOUBLE_DIGITS);

    /// 转换成字符串
    /// @param dValue - 数值
    /// @param uDigits - 精度位，＞＝0（大于 MAX_DOUBLE_DIGITS 时精度无效），默认值=DEFAULT_DOUBLE_DIGITS
    /// @return 字符串，非空字符串，不包含进制头（例如 0x）
    static String ToString(DOUBLE dValue, UINT uDigits = DEFAULT_DOUBLE_DIGITS);

    /// 转换成十六进制 ASCII 字符串
    /// @param nValue - 数值
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(INT)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制 ASCII 字符串，非空字符串，包含 0x
    static string ToHexAscii(INT nValue, BOOL bFullHex = FALSE,
        UINT uDataTypeSize = sizeof(INT), BOOL bUpperOrLower = TRUE);
    
    /// 转换成十六进制 UNICODE 字符串
    /// @param nValue - 数值
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(INT)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制 UNICODE 字符串，非空字符串，包含 0x
    static wstring ToHexUnicode(INT nValue, BOOL bFullHex = FALSE,
        UINT uDataTypeSize = sizeof(INT), BOOL bUpperOrLower = TRUE);
    
    /// 转换成十六进制字符串
    /// @param nValue - 数值
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(INT)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制字符串，非空字符串，包含 0x
    static String ToHexString(INT nValue, BOOL bFullHex = FALSE,
        UINT uDataTypeSize = sizeof(INT), BOOL bUpperOrLower = TRUE);

    /// 转换成十六进制 ASCII 字符串
    /// @param nValue - 数值
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(UINT)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制 ASCII 字符串，非空字符串，包含 0x
    static string ToHexAscii(UINT nValue, BOOL bFullHex = FALSE,
        UINT uDataTypeSize = sizeof(UINT), BOOL bUpperOrLower = TRUE);
    
    /// 转换成十六进制 UNICODE 字符串
    /// @param nValue - 数值
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(UINT)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制 UNICODE 字符串，非空字符串，包含 0x
    static wstring ToHexUnicode(UINT nValue, BOOL bFullHex = FALSE,
        UINT uDataTypeSize = sizeof(UINT), BOOL bUpperOrLower = TRUE);
    
    /// 转换成十六进制字符串
    /// @param nValue - 数值
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(UINT)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制字符串，非空字符串，包含 0x
    static String ToHexString(UINT nValue, BOOL bFullHex = FALSE,
        UINT uDataTypeSize = sizeof(UINT), BOOL bUpperOrLower = TRUE);
    
    /// 转换成十六进制 ASCII 字符串
    /// @param nValue - 数值
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(LONG)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制 ASCII 字符串，非空字符串，包含 0x
    static string ToHexAscii(LONG nValue, BOOL bFullHex = FALSE,
        UINT uDataTypeSize = sizeof(LONG), BOOL bUpperOrLower = TRUE);
    
    /// 转换成十六进制 UNICODE 字符串
    /// @param nValue - 数值
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(LONG)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制 UNICODE 字符串，非空字符串，包含 0x
    static wstring ToHexUnicode(LONG nValue, BOOL bFullHex = FALSE,
        UINT uDataTypeSize = sizeof(LONG), BOOL bUpperOrLower = TRUE);
    
    /// 转换成十六进制字符串
    /// @param nValue - 数值
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(LONG)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制字符串，非空字符串，包含 0x
    static String ToHexString(LONG nValue, BOOL bFullHex = FALSE,
        UINT uDataTypeSize = sizeof(LONG), BOOL bUpperOrLower = TRUE);

    /// 转换成十六进制 ASCII 字符串
    /// @param nValue - 数值
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(ULONG)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制 ASCII 字符串，非空字符串，包含 0x
    static string ToHexAscii(ULONG nValue, BOOL bFullHex = FALSE,
        UINT uDataTypeSize = sizeof(ULONG), BOOL bUpperOrLower = TRUE);
    
    /// 转换成十六进制 UNICODE 字符串
    /// @param nValue - 数值
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(ULONG)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制 UNICODE 字符串，非空字符串，包含 0x
    static wstring ToHexUnicode(ULONG nValue, BOOL bFullHex = FALSE,
        UINT uDataTypeSize = sizeof(ULONG), BOOL bUpperOrLower = TRUE);
    
    /// 转换成十六进制字符串
    /// @param nValue - 数值
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(ULONG)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制字符串，非空字符串，包含 0x
    static String ToHexString(ULONG nValue, BOOL bFullHex = FALSE,
        UINT uDataTypeSize = sizeof(ULONG), BOOL bUpperOrLower = TRUE);
    
    /// 转换成十六进制 ASCII 字符串
    /// @param nValue - 数值
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(LONGLONG)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制 ASCII 字符串，非空字符串，包含 0x
    static string ToHexAscii(LONGLONG nValue, BOOL bFullHex = FALSE,
        UINT uDataTypeSize = sizeof(LONGLONG), BOOL bUpperOrLower = TRUE);
    
    /// 转换成十六进制 UNICODE 字符串
    /// @param nValue - 数值
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(LONGLONG)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制 UNICODE 字符串，非空字符串，包含 0x
    static wstring ToHexUnicode(LONGLONG nValue, BOOL bFullHex = FALSE,
        UINT uDataTypeSize = sizeof(LONGLONG), BOOL bUpperOrLower = TRUE);
    
    /// 转换成十六进制字符串
    /// @param nValue - 数值
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(LONGLONG)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制字符串，非空字符串，包含 0x
    static String ToHexString(LONGLONG nValue, BOOL bFullHex = FALSE,
        UINT uDataTypeSize = sizeof(LONGLONG), BOOL bUpperOrLower = TRUE);

    /// 转换成十六进制 ASCII 字符串
    /// @param nValue - 数值
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(ULONGLONG)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制 ASCII 字符串，非空字符串，包含 0x
    static string ToHexAscii(ULONGLONG nValue, BOOL bFullHex = FALSE,
        UINT uDataTypeSize = sizeof(ULONGLONG), BOOL bUpperOrLower = TRUE);
    
    /// 转换成十六进制 UNICODE 字符串
    /// @param nValue - 数值
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(ULONGLONG)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制 UNICODE 字符串，非空字符串，包含 0x
    static wstring ToHexUnicode(ULONGLONG nValue, BOOL bFullHex = FALSE,
        UINT uDataTypeSize = sizeof(ULONGLONG), BOOL bUpperOrLower = TRUE);
    
    /// 转换成十六进制字符串
    /// @param nValue - 数值
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(ULONGLONG)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制字符串，非空字符串，包含 0x
    static String ToHexString(ULONGLONG nValue, BOOL bFullHex = FALSE,
        UINT uDataTypeSize = sizeof(ULONGLONG), BOOL bUpperOrLower = TRUE);

    /// 转换十六进制 ASCII 字符串
    /// @param strString - ASCII 字符串，非空字符串，可以包含或不包含 0x
    /// @param bZeroOnFail - TRUE=转换失败即为 0x00（默认值）；FALSE=转换失败即为空字符串
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(INT)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制 ASCII 字符串，包含 0x
    static string ToHexAscii(CONST string &strString, BOOL bZeroOnFail = TRUE,
        BOOL bFullHex = FALSE, UINT uDataTypeSize = sizeof(INT), BOOL bUpperOrLower = TRUE);
    
    /// 转换十六进制 UNICODE 字符串
    /// @param strString - UNICODE 字符串，非空字符串，可以包含或不包含 0x
    /// @param bZeroOnFail - TRUE=转换失败即为 0x00（默认值）；FALSE=转换失败即为空字符串
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(INT)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制 UNICODE 字符串，包含 0x
    static wstring ToHexUnicode(CONST wstring &strString, BOOL bZeroOnFail = TRUE,
        BOOL bFullHex = FALSE, UINT uDataTypeSize = sizeof(INT), BOOL bUpperOrLower = TRUE);
    
    /// 转换十六进制 String 字符串
    /// @param strString - 字符串，非空字符串，可以包含或不包含 0x
    /// @param bZeroOnFail - TRUE=转换失败即为 0x00（默认值）；FALSE=转换失败即为空字符串
    /// @param bFullHex - TRUE=全十六进制；FALSE=非全十六进制（默认值）
    /// @param uDataTypeSize - 数据类型大小，字节，默认值=sizeof(INT)
    /// @param bUpperOrLower - TRUE=大写（默认值）；FALSE=小写
    /// @return 十六进制 String 字符串，包含 0x
    static String ToHexString(CONST String &strString, BOOL bZeroOnFail = TRUE,
        BOOL bFullHex = FALSE, UINT uDataTypeSize = sizeof(INT), BOOL bUpperOrLower = TRUE);

    /// ASCII 字符串转换成整型数值
    /// @param strString - ASCII 字符串，非空字符串，不包含进制头（例如 0x）
    /// @param nDefaultValue - 默认值
    /// @param eRadix - 进制，仅限八、十、十六进制，默认值=TRadix::Decimal
    /// @return 整型数值，转换失败即为默认值
    static INT AsciiToInteger(CONST string &strString,
        INT nDefaultValue, TRadix::E eRadix = TRadix::Decimal);

    /// UNICODE 字符串转换成整型数值
    /// @param strString - UNICODE 字符串，非空字符串，不包含进制头（例如 0x）
    /// @param nDefaultValue - 默认值
    /// @param eRadix - 进制，仅限八、十、十六进制，默认值=TRadix::Decimal
    /// @return 整型数值，转换失败即为默认值
    static INT UnicodeToInteger(CONST wstring &strString,
        INT nDefaultValue, TRadix::E eRadix = TRadix::Decimal);

    /// String 字符串转换成整型数值
    /// @param strString - 字符串，非空字符串，不包含进制头（例如 0x）
    /// @param nDefaultValue - 默认值
    /// @param eRadix - 进制，仅限八、十、十六进制，默认值=TRadix::Decimal
    /// @return 整型数值，转换失败即为默认值
    static INT StringToInteger(CONST String &strString,
        INT nDefaultValue, TRadix::E eRadix = TRadix::Decimal);

    /// ASCII 字符串转换成整型数值
    /// @param strString - ASCII 字符串，非空字符串，不包含进制头（例如 0x）
    /// @param nDefaultValue - 默认值
    /// @param eRadix - 进制，仅限八、十、十六进制，默认值=TRadix::Decimal
    /// @return 整型数值，转换失败即为默认值
    static UINT AsciiToInteger(CONST string &strString,
        UINT nDefaultValue, TRadix::E eRadix = TRadix::Decimal);
    
    /// UNICODE 字符串转换成整型数值
    /// @param strString - UNICODE 字符串，非空字符串，不包含进制头（例如 0x）
    /// @param nDefaultValue - 默认值
    /// @param eRadix - 进制，仅限八、十、十六进制，默认值=TRadix::Decimal
    /// @return 整型数值，转换失败即为默认值
    static UINT UnicodeToInteger(CONST wstring &strString,
        UINT nDefaultValue, TRadix::E eRadix = TRadix::Decimal);
    
    /// String 字符串转换成整型数值
    /// @param strString - 字符串，非空字符串，不包含进制头（例如 0x）
    /// @param nDefaultValue - 默认值
    /// @param eRadix - 进制，仅限八、十、十六进制，默认值=TRadix::Decimal
    /// @return 整型数值，转换失败即为默认值
    static UINT StringToInteger(CONST String &strString,
        UINT nDefaultValue = 0, TRadix::E eRadix = TRadix::Decimal);

    /// ASCII 字符串转换长整型数值
    /// @param strString - ASCII 字符串，非空字符串，不包含进制头（例如 0x）
    /// @param nDefaultValue - 默认值
    /// @param eRadix - 进制，仅限八、十、十六进制，默认值=TRadix::Decimal
    /// @return 长整型数值，转换失败即为默认值
    static LONG AsciiToLong(CONST string &strString,
        LONG nDefaultValue, TRadix::E eRadix = TRadix::Decimal);

    /// UNICODE 字符串转换长整型数值
    /// @param strString - UNICODE 字符串，非空字符串，不包含进制头（例如 0x）
    /// @param nDefaultValue - 默认值
    /// @param eRadix - 进制，仅限八、十、十六进制，默认值=TRadix::Decimal
    /// @return 长整型数值，转换失败即为默认值
    static LONG UnicodeToLong(CONST wstring &strString,
        LONG nDefaultValue, TRadix::E eRadix = TRadix::Decimal);

    /// String 字符串转换长整型数值
    /// @param strString - 字符串，非空字符串，不包含进制头（例如 0x）
    /// @param nDefaultValue - 默认值
    /// @param eRadix - 进制，仅限八、十、十六进制，默认值=TRadix::Decimal
    /// @return 长整型数值，转换失败即为默认值
    static LONG StringToLong(CONST String &strString,
        LONG nDefaultValue, TRadix::E eRadix = TRadix::Decimal);

    /// ASCII 字符串转换长整型数值
    /// @param strString - ASCII 字符串，非空字符串，不包含进制头（例如 0x）
    /// @param nDefaultValue - 默认值
    /// @param eRadix - 进制，仅限八、十、十六进制，默认值=TRadix::Decimal
    /// @return 长整型数值，转换失败即为默认值
    static ULONG AsciiToLong(CONST string &strString,
        ULONG nDefaultValue, TRadix::E eRadix = TRadix::Decimal);
    
    /// UNICODE 字符串转换长整型数值
    /// @param strString - UNICODE 字符串，非空字符串，不包含进制头（例如 0x）
    /// @param nDefaultValue - 默认值
    /// @param eRadix - 进制，仅限八、十、十六进制，默认值=TRadix::Decimal
    /// @return 长整型数值，转换失败即为默认值
    static ULONG UnicodeToLong(CONST wstring &strString,
        ULONG nDefaultValue, TRadix::E eRadix = TRadix::Decimal);
    
    /// String 字符串转换长整型数值
    /// @param strString - 字符串，非空字符串，不包含进制头（例如 0x）
    /// @param nDefaultValue - 默认值
    /// @param eRadix - 进制，仅限八、十、十六进制，默认值=TRadix::Decimal
    /// @return 长整型数值，转换失败即为默认值
    static ULONG StringToLong(CONST String &strString,
        ULONG nDefaultValue, TRadix::E eRadix = TRadix::Decimal);

    /// ASCII 字符串转换成 64 位整型数值
    /// @param strString - ASCII 字符串，非空字符串，不包含进制头（例如 0x）
    /// @param nDefaultValue - 默认值
    /// @param eRadix - 进制，仅限十、十六进制，默认值=TRadix::Decimal
    /// @return 64 位整型数值，转换失败即为默认值
    static LONGLONG AsciiToInteger64(CONST string &strString,
        LONGLONG nDefaultValue, TRadix::E eRadix = TRadix::Decimal);

    /// UNICODE 字符串转换成 64 位整型数值
    /// @param strString - UNICODE 字符串，非空字符串，不包含进制头（例如 0x）
    /// @param nDefaultValue - 默认值
    /// @param eRadix - 进制，仅限十、十六进制，默认值=TRadix::Decimal
    /// @return 64 位整型数值，转换失败即为默认值
    static LONGLONG UnicodeToInteger64(CONST wstring &strString,
        LONGLONG nDefaultValue, TRadix::E eRadix = TRadix::Decimal);

    /// String 字符串转换成 64 位整型数值
    /// @param strString - 字符串，非空字符串，不包含进制头（例如 0x）
    /// @param nDefaultValue - 默认值
    /// @param eRadix - 进制，仅限十、十六进制，默认值=TRadix::Decimal
    /// @return 64 位整型数值，转换失败即为默认值
    static LONGLONG StringToInteger64(CONST String &strString,
        LONGLONG nDefaultValue, TRadix::E eRadix = TRadix::Decimal);

    /// ASCII 字符串转换成 64 位整型数值
    /// @param strString - ASCII 字符串，非空字符串，不包含进制头（例如 0x）
    /// @param nDefaultValue - 默认值
    /// @param eRadix - 进制，仅限十、十六进制，默认值=TRadix::Decimal
    /// @return 64 位整型数值，转换失败即为默认值
    static ULONGLONG AsciiToInteger64(CONST string &strString,
        ULONGLONG nDefaultValue, TRadix::E eRadix = TRadix::Decimal);
    
    /// UNICODE 字符串转换成 64 位整型数值
    /// @param strString - UNICODE 字符串，非空字符串，不包含进制头（例如 0x）
    /// @param nDefaultValue - 默认值
    /// @param eRadix - 进制，仅限十、十六进制，默认值=TRadix::Decimal
    /// @return 64 位整型数值，转换失败即为默认值
    static ULONGLONG UnicodeToInteger64(CONST wstring &strString,
        ULONGLONG nDefaultValue, TRadix::E eRadix = TRadix::Decimal);
    
    /// String 字符串转换成 64 位整型数值
    /// @param strString - 字符串，非空字符串，不包含进制头（例如 0x）
    /// @param nDefaultValue - 默认值
    /// @param eRadix - 进制，仅限十、十六进制，默认值=TRadix::Decimal
    /// @return 64 位整型数值，转换失败即为默认值
    static ULONGLONG StringToInteger64(CONST String &strString,
        ULONGLONG nDefaultValue, TRadix::E eRadix = TRadix::Decimal);

    /// ASCII 字符串转换浮点型数值
    /// @param strString - ASCII 字符串，非空字符串
    /// @param fDefaultValue - 默认值，默认值=DEFAULT_CONVERT_VALUE
    /// @return 浮点型数值，转换失败即为默认值
    static FLOAT AsciiToFloat(CONST string &strString, FLOAT fDefaultValue = DEFAULT_CONVERT_VALUE);

    /// UNICODE 字符串转换浮点型数值
    /// @param strString - UNICODE 字符串，非空字符串
    /// @param fDefaultValue - 默认值，默认值=DEFAULT_CONVERT_VALUE
    /// @return 浮点型数值，转换失败即为默认值
    static FLOAT UnicodeToFloat(CONST wstring &strString, FLOAT fDefaultValue = DEFAULT_CONVERT_VALUE);

    /// String 字符串转换浮点型数值
    /// @param strString - 字符串，非空字符串
    /// @param fDefaultValue - 默认值，默认值=DEFAULT_CONVERT_VALUE
    /// @return 浮点型数值，转换失败即为默认值
    static FLOAT StringToFloat(CONST String &strString, FLOAT fDefaultValue = DEFAULT_CONVERT_VALUE);

    /// ASCII 字符串转换双精度浮点型数值
    /// @param strString - ASCII 字符串，非空字符串
    /// @param dDefaultValue - 默认值，默认值=DEFAULT_CONVERT_VALUE
    /// @return 双精度浮点型数值，转换失败即为默认值
    static DOUBLE AsciiToDouble(CONST string &strString, DOUBLE dDefaultValue = DEFAULT_CONVERT_VALUE);

    /// UNICODE 字符串转换双精度浮点型数值
    /// @param strString - UNICODE 字符串，非空字符串
    /// @param dDefaultValue - 默认值，默认值=DEFAULT_CONVERT_VALUE
    /// @return 双精度浮点型数值，转换失败即为默认值
    static DOUBLE UnicodeToDouble(CONST wstring &strString, DOUBLE dDefaultValue = DEFAULT_CONVERT_VALUE);

    /// String 字符串转换双精度浮点型数值
    /// @param strString - 字符串，非空字符串
    /// @param dDefaultValue - 默认值，默认值=DEFAULT_CONVERT_VALUE
    /// @return 双精度浮点型数值，转换失败即为默认值
    static DOUBLE StringToDouble(CONST String &strString, DOUBLE dDefaultValue = DEFAULT_CONVERT_VALUE);

    /// 十六进制 ASCII 字符串转换成整型数值
    /// @param strString - 十六进制 ASCII 字符串，非空字符串，可以包含或不包含 0x
    /// @param nDefaultValue - 默认值
    /// @return 整型数值，转换失败即为默认值
    static INT HexAsciiToInteger(CONST string &strString, INT nDefaultValue);
    
    /// 十六进制 UNICODE 字符串转换成整型数值
    /// @param strString - 十六进制 UNICODE 字符串，非空字符串，可以包含或不包含 0x
    /// @param nDefaultValue - 默认值
    /// @return 整型数值，转换失败即为默认值
    static INT HexUnicodeToInteger(CONST wstring &strString, INT nDefaultValue);
    
    /// 十六进制 String 字符串转换成整型数值
    /// @param strString - 十六进制字符串，非空字符串，可以包含或不包含 0x
    /// @param nDefaultValue - 默认值
    /// @return 整型数值，转换失败即为默认值
    static INT HexStringToInteger(CONST String &strString, INT nDefaultValue);

    /// 十六进制 ASCII 字符串转换成整型数值
    /// @param strString - 十六进制 ASCII 字符串，非空字符串，可以包含或不包含 0x
    /// @param nDefaultValue - 默认值
    /// @return 整型数值，转换失败即为默认值
    static UINT HexAsciiToInteger(CONST string &strString, UINT nDefaultValue);
    
    /// 十六进制 UNICODE 字符串转换成整型数值
    /// @param strString - 十六进制 UNICODE 字符串，非空字符串，可以包含或不包含 0x
    /// @param nDefaultValue - 默认值
    /// @return 整型数值，转换失败即为默认值
    static UINT HexUnicodeToInteger(CONST wstring &strString, UINT nDefaultValue);
    
    /// 十六进制 String 字符串转换成整型数值
    /// @param strString - 十六进制字符串，非空字符串，可以包含或不包含 0x
    /// @param nDefaultValue - 默认值
    /// @return 整型数值，转换失败即为默认值
    static UINT HexStringToInteger(CONST String &strString, UINT nDefaultValue);
    
    /// 十六进制 ASCII 字符串转换长整型数值
    /// @param strString - 十六进制 ASCII 字符串，非空字符串，可以包含或不包含 0x
    /// @param nDefaultValue - 默认值
    /// @return 长整型数值，转换失败即为默认值
    static LONG HexAsciiToLong(CONST string &strString, LONG nDefaultValue);
    
    /// 十六进制 UNICODE 字符串转换长整型数值
    /// @param strString - 十六进制 UNICODE 字符串，非空字符串，可以包含或不包含 0x
    /// @param nDefaultValue - 默认值
    /// @return 长整型数值，转换失败即为默认值
    static LONG HexUnicodeToLong(CONST wstring &strString, LONG nDefaultValue);
    
    /// 十六进制 String 字符串转换长整型数值
    /// @param strString - 十六进制字符串，非空字符串，可以包含或不包含 0x
    /// @param nDefaultValue - 默认值
    /// @return 长整型数值，转换失败即为默认值
    static LONG HexStringToLong(CONST String &strString, LONG nDefaultValue);

    /// 十六进制 ASCII 字符串转换长整型数值
    /// @param strString - 十六进制 ASCII 字符串，非空字符串，可以包含或不包含 0x
    /// @param nDefaultValue - 默认值
    /// @return 长整型数值，转换失败即为默认值
    static ULONG HexAsciiToLong(CONST string &strString, ULONG nDefaultValue);
    
    /// 十六进制 UNICODE 字符串转换长整型数值
    /// @param strString - 十六进制 UNICODE 字符串，非空字符串，可以包含或不包含 0x
    /// @param nDefaultValue - 默认值
    /// @return 长整型数值，转换失败即为默认值
    static ULONG HexUnicodeToLong(CONST wstring &strString, ULONG nDefaultValue);
    
    /// 十六进制 String 字符串转换长整型数值
    /// @param strString - 十六进制字符串，非空字符串，可以包含或不包含 0x
    /// @param nDefaultValue - 默认值
    /// @return 长整型数值，转换失败即为默认值
    static ULONG HexStringToLong(CONST String &strString, ULONG nDefaultValue);
    
    /// 十六进制 ASCII 字符串转换成 64 位整型数值
    /// @param strString - 十六进制 ASCII 字符串，非空字符串，可以包含或不包含 0x
    /// @param nDefaultValue - 默认值
    /// @return 64 位整型数值，转换失败即为默认值
    static LONGLONG HexAsciiToInteger64(CONST string &strString, LONGLONG nDefaultValue);
    
    /// 十六进制 UNICODE 字符串转换成 64 位整型数值
    /// @param strString - 十六进制 UNICODE 字符串，非空字符串，可以包含或不包含 0x
    /// @param nDefaultValue - 默认值
    /// @return 64 位整型数值，转换失败即为默认值
    static LONGLONG HexUnicodeToInteger64(CONST wstring &strString, LONGLONG nDefaultValue);
    
    /// 十六进制 String 字符串转换成 64 位整型数值
    /// @param strString - 十六进制字符串，非空字符串，可以包含或不包含 0x
    /// @param nDefaultValue - 默认值
    /// @return 64 位整型数值，转换失败即为默认值
    static LONGLONG HexStringToInteger64(CONST String &strString, LONGLONG nDefaultValue);

    /// 十六进制 ASCII 字符串转换成 64 位整型数值
    /// @param strString - 十六进制 ASCII 字符串，非空字符串，可以包含或不包含 0x
    /// @param nDefaultValue - 默认值
    /// @return 64 位整型数值，转换失败即为默认值
    static ULONGLONG HexAsciiToInteger64(CONST string &strString, ULONGLONG nDefaultValue);
    
    /// 十六进制 UNICODE 字符串转换成 64 位整型数值
    /// @param strString - 十六进制 UNICODE 字符串，非空字符串，可以包含或不包含 0x
    /// @param nDefaultValue - 默认值
    /// @return 64 位整型数值，转换失败即为默认值
    static ULONGLONG HexUnicodeToInteger64(CONST wstring &strString, ULONGLONG nDefaultValue);
    
    /// 十六进制 String 字符串转换成 64 位整型数值
    /// @param strString - 十六进制字符串，非空字符串，可以包含或不包含 0x
    /// @param nDefaultValue - 默认值
    /// @return 64 位整型数值，转换失败即为默认值
    static ULONGLONG HexStringToInteger64(CONST String &strString, ULONGLONG nDefaultValue);

    /// 十六进制 ASCII 字符串转换成十进制 ASCII 字符串
    /// @param strString - 十六进制 ASCII 字符串，非空字符串，可以包含或不包含 0x
    /// @param bZeroOnFail - TRUE=转换失败即为 0x00（默认值）；FALSE=转换失败即为空字符串
    /// @return 十进制 ASCII 字符串
    static string HexAsciiToDecimal(CONST string &strString, BOOL bZeroOnFail = TRUE);
    
    /// 十六进制 UNICODE 字符串转换成十进制 UNICODE 字符串
    /// @param strString - 十六进制 UNICODE 字符串，非空字符串，可以包含或不包含 0x
    /// @param bZeroOnFail - TRUE=转换失败即为 0x00（默认值）；FALSE=转换失败即为空字符串
    /// @return 十进制 UNICODE 字符串
    static wstring HexUnicodeToDecimal(CONST wstring &strString, BOOL bZeroOnFail = TRUE);
    
    /// 十六进制 String 字符串转换成十进制 String 字符串
    /// @param strString - 十六进制字符串，非空字符串，可以包含或不包含 0x
    /// @param bZeroOnFail - TRUE=转换失败即为 0x00（默认值）；FALSE=转换失败即为空字符串
    /// @return 十进制 String 字符串
    static String HexStringToDecimal(CONST String &strString, BOOL bZeroOnFail = TRUE);

    /// 四舍五入整型数值
    /// @param fValue - 值，INT 范围内
    /// @return 四舍五入整型数值
    static INT RoundInteger(FLOAT fValue);

    /// 四舍五入整型数值
    /// @param fValue - 值，UINT 范围内
    /// @return 四舍五入整型数值
    static UINT RoundUInteger(FLOAT fValue);

    /// 四舍五入长整型数值
    /// @param fValue - 值，LONG 范围内
    /// @return 四舍五入长整型数值
    static LONG RoundLong(FLOAT fValue);

    /// 四舍五入长整型数值
    /// @param fValue - 值，ULONG 范围内
    /// @return 四舍五入长整型数值
    static ULONG RoundULong(FLOAT fValue);

    /// 四舍五入
    /// @param fValue - 值，LONGLONG 范围内
    /// @param uDigits - 精度位，＞＝0，默认值=DEFAULT_FLOAT_DIGITS
    /// @return 四舍五入值
    static FLOAT Round(FLOAT fValue, UINT uDigits = DEFAULT_FLOAT_DIGITS);

    /// 四舍五入整型数值
    /// @param dValue - 值，INT 范围内
    /// @return 四舍五入整型数值
    static INT RoundInteger(DOUBLE dValue);

    /// 四舍五入整型数值
    /// @param dValue - 值，UINT 范围内
    /// @return 四舍五入整型数值
    static UINT RoundUInteger(DOUBLE dValue);

    /// 四舍五入长整型数值
    /// @param dValue - 值，LONG 范围内
    /// @return 四舍五入长整型数值
    static LONG RoundLong(DOUBLE dValue);

    /// 四舍五入长整型数值
    /// @param dValue - 值，ULONG 范围内
    /// @return 四舍五入长整型数值
    static ULONG RoundULong(DOUBLE dValue);

    /// 四舍五入 64 位整型数值
    /// @param dValue - 值，LONGLONG 范围内
    /// @return 四舍五入 64 位整型数值
    static LONGLONG RoundInteger64(DOUBLE dValue);

    /// 四舍五入 64 位整型数值
    /// @param dValue - 值，ULONGLONG 范围内
    /// @return 四舍五入 64 位整型数值
    static ULONGLONG RoundUInteger64(DOUBLE dValue);

    /// 四舍五入
    /// @param dValue - 值，LONGLONG 范围内
    /// @param uDigits - 精度位，＞＝0，默认值=DEFAULT_DOUBLE_DIGITS
    /// @return 四舍五入值
    static DOUBLE Round(DOUBLE dValue, UINT uDigits = DEFAULT_DOUBLE_DIGITS);


    /// 字符串转换成数值
    /// @param TString - 字符串类型
    /// @param TStream - 流类型
    /// @param TValue - 值类型
    /// @param strString - 字符串，非空字符串
    /// @param nDefaultValue - 默认值，默认值=DEFAULT_CONVERT_VALUE
    /// @return 数值；转换失败即为默认值
    template<typename TString, typename TStream, typename TValue>
    static TValue StringToValue(CONST TString &strString, TValue nDefaultValue = DEFAULT_CONVERT_VALUE)
    {
        TValue tReturned = nDefaultValue;

        try
        {
            TStream strStream;
            strStream << strString;
            strStream >> tReturned;
        }
        catch (...)
        {
            ///
        }

        return tReturned;
    }


    /// ASCII 字符串转换成数值
    /// @param strString - ASCII 字符串，非空字符串
    /// @param nDefaultValue - 默认值，默认值=DEFAULT_CONVERT_VALUE
    /// @return 数值；转换失败即为默认值
    template<typename TValue>
    static TValue AsciiToValue(CONST string &strString, TValue nDefaultValue = DEFAULT_CONVERT_VALUE)
    {
        return StringToValue<string, stringstream, TValue>(strString, nDefaultValue);
    }


    /// UNICODE 字符串转换成数值
    /// @param strString - UNICODE 字符串，非空字符串
    /// @param nDefaultValue - 默认值，默认值=DEFAULT_CONVERT_VALUE
    /// @return 数值；转换失败即为默认值
    template<typename TValue>
    static TValue UnicodeToValue(CONST wstring &strString, TValue nDefaultValue = DEFAULT_CONVERT_VALUE)
    {
        return StringToValue<wstring, wstringstream, TValue>(strString, nDefaultValue);
    }


    /// String 字符串转换成数值
    /// @param strString - 字符串，非空字符串
    /// @param nDefaultValue - 默认值，默认值=DEFAULT_CONVERT_VALUE
    /// @return 数值；转换失败即为默认值
    template<typename TValue>
    static TValue StringToValue(CONST String &strString, TValue nDefaultValue = DEFAULT_CONVERT_VALUE)
    {
#ifdef UNICODE

        return UnicodeToValue<TValue>(strString, nDefaultValue);

#else

        return AsciiToValue<TValue>(strString, nDefaultValue);

#endif
    }


    /// 转换成字符串
    /// @param TString - 字符串类型
    /// @param TStream - 流类型
    /// @param TValue - 值类型
    /// @param nValue - 数值
    /// @return 字符串，非空字符串
    template<typename TString, typename TStream, typename TValue>
    static TString ValueToString(TValue nValue)
    {
        TString tReturned;

        try
        {
            TStream strStream;
            strStream << nValue;
            strStream >> tReturned;
        }
        catch (...)
        {
            ///
        }

        return tReturned;
    }


    /// 数值转换成 ASCII 字符串
    /// @param TValue - 值类型
    /// @param nValue - 数值
    /// @return ASCII 字符串，非空字符串
    template<typename TValue>
    static string ValueToAscii(TValue nValue)
    {
        return ValueToString<string, stringstream, TValue>(nValue);
    }


    /// 数值转换成 UNICODE 字符串
    /// @param TValue - 值类型
    /// @param nValue - 数值
    /// @return UNICODE 字符串，非空字符串
    template<typename TValue>
    static wstring ValueToUnicode(TValue nValue)
    {
        return ValueToString<wstring, wstringstream, TValue>(nValue);
    }


    /// 数值转换成字符串
    /// @param TValue - 值类型
    /// @param nValue - 数值
    /// @return 字符串，非空字符串
    template<typename TValue>
    static String ValueToString(TValue nValue)
    {
#ifdef UNICODE

        return ValueToUnicode<TValue>(nValue);

#else

        return ValueToAscii<TValue>(nValue);

#endif
    }

private:

    /// 构造函数：屏蔽外部构造操作
    CConvert(VOID);
};


/////////////////////////////////////////////////////////////////////////////


#endif