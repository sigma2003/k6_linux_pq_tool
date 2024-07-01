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
#ifndef _CSTRINGS_H_
#define _CSTRINGS_H_


/////////////////////////////////////////////////////////////////////////////


#include "TStringDefine.h"
#include <vector>
#include <list>


/////////////////////////////////////////////////////////////////////////////


/// ASCII 类型分隔符
#define ASCII_TYPE_DELIMITER                                        "::"

/// UNICODE 类型分隔符
#define UNICODE_TYPE_DELIMITER                                      L"::"

/// 类型分隔符
#define TYPE_DELIMITER                                              _T("::")

/// 默认 ASCII 分隔符
#define DEFAULT_ASCII_DELIMITER                                     ","

/// 默认 UNICODE 分隔符
#define DEFAULT_UNICODE_DELIMITER                                   L","

/// 默认分隔符
#define DEFAULT_DELIMITER                                           _T(",")

/// 默认最大字符串格式化长度：字节或字
#define DEFAULT_MAX_STRING_FORMAT_LENGTH                            256


/////////////////////////////////////////////////////////////////////////////


/// 字符串类：静态类、线程安全
class FRAMEWORK_CORE_API CStrings
{
public:

    /// 宽字符串转换成多字节字符串
    /// @param pString - 宽字符串，非 NULL
    /// @param uLength - 长度，字，0=取字符串长度，＞0=取此长度，默认值=0
    /// @return 共享指针对象；共享指针为 NULL=转换失败；共享指针为非 NULL=转换成功
    static auto_ptr<CHAR> WideCharToMultiByte(PCWCHAR pString, UINT uLength = 0);
    
    /// 转换成多字节字符串
    /// @param pString - 字符串，非 NULL
    /// @param uLength - 长度，字节或字，0=取字符串长度，＞0=取此长度，默认值=0
    /// @return 共享指针对象；共享指针为 NULL=转换失败；共享指针为非 NULL=转换成功
    static auto_ptr<CHAR> ToMultiByte(PCTCHAR pString, UINT uLength = 0);
    
    /// 多字节字符串转换成宽字符串
    /// @param pString - 多字节字符串，非 NULL
    /// @param uLength - 长度，字节，0=取字符串长度，＞0=取此长度，默认值=0
    /// @return 共享指针对象；共享指针为 NULL=转换失败；共享指针为非 NULL=转换成功
    static auto_ptr<WCHAR> MultiByteToWideChar(PCCHAR pString, UINT uLength = 0);
    
    /// 转换成宽字符串
    /// @param pString - 字符串，非 NULL
    /// @param uLength - 长度，字节或字，0=取字符串长度，＞0=取此长度，默认值=0
    /// @return 共享指针对象；共享指针为 NULL=转换失败；共享指针为非 NULL=转换成功
    static auto_ptr<WCHAR> ToWideChar(PCTCHAR pString, UINT uLength = 0);

    /// ASCII 字符串转换成 UNICODE 字符串
    /// @param strSourceString - 原始 ASCII 字符串，非空字符串
    /// @param strTargetString - 目标 UNICODE 字符串
    static VOID AsciiToUnicode(CONST string &strSourceString, wstring &strTargetString);

    /// ASCII 字符串转换成 UNICODE 字符串
    /// @param strString - ASCII 字符串，非空字符串
    /// @return UNICODE 字符串
    static wstring AsciiToUnicode(CONST string &strString);

    /// String 字符串转换成 UNICODE 字符串
    /// @param strSourceString - 原始字符串，非空字符串
    /// @param strTargetString - 目标 UNICODE 字符串
    static VOID StringToUnicode(CONST String &strSourceString, wstring &strTargetString);

    /// String 字符串转换成 UNICODE 字符串
    /// @param strString - 字符串，非空字符串
    /// @return UNICODE 字符串
    static wstring StringToUnicode(CONST String &strString);

    /// UNICODE 字符串转换成 ASCII 字符串
    /// @param strSourceString - 原始 UNICODE 字符串，非空字符串
    /// @param strTargetString - 目标 ASCII 字符串
    static VOID UnicodeToAscii(CONST wstring &strSourceString, string &strTargetString);

    /// UNICODE 字符串转换成 ASCII 字符串
    /// @param strString - UNICODE 字符串，非空字符串
    /// @return ASCII 字符串
    static string UnicodeToAscii(CONST wstring &strString);

    /// String 字符串转换成 ASCII 字符串
    /// @param strSourceString - 原始字符串，非空字符串
    /// @param strTargetString - 目标 ASCII 字符串
    static VOID StringToAscii(CONST String &strSourceString, string &strTargetString);

    /// String 字符串转换成 ASCII 字符串
    /// @param strString - 字符串，非空字符串
    /// @return ASCII 字符串
    static string StringToAscii(CONST String &strString);

    /// ASCII 字符串转换成 String 字符串
    /// @param strSourceString - 原始 ASCII 字符串，非空字符串
    /// @param strTargetString - 目标字符串
    static VOID AsciiToString(CONST string &strSourceString, String &strTargetString);

    /// ASCII 字符串转换成 String 字符串
    /// @param strString - 字符串，非空字符串
    /// @return 字符串
    static String AsciiToString(CONST string &strString);

    /// UNICODE 字符串转换成 String 字符串
    /// @param strSourceString - 原始 UNICODE 字符串，非空字符串
    /// @param strTargetString - 目标字符串
    static VOID UnicodeToString(CONST wstring &strSourceString, String &strTargetString);

    /// UNICODE 字符串转换成 String 字符串
    /// @param strString - 字符串，非空字符串
    /// @return 字符串
    static String UnicodeToString(CONST wstring &strString);

    /// 是否是数字 ASCII 字符串：包含正、负号、数字，十进制或十六进制，十六进制时包含 0x、a-f、A-F
    /// @param strString - ASCII 字符串，非空字符串
    /// @param bNumberOnly - TRUE=仅含数字；FALSE=含字母、符号（默认值）
    /// @return TRUE=数字 ASCII 字符串；FALSE=非数字 ASCII 字符串
    static BOOL IsNumberAscii(CONST string &strString, BOOL bNumberOnly = FALSE);

    /// 是否是数字 UNICODE 字符串：包含正、负号、数字，十进制或十六进制，十六进制时包含 0x、a-f、A-F
    /// @param strString - UNICODE 字符串，非空字符串
    /// @param bNumberOnly - TRUE=仅含数字；FALSE=含字母、符号（默认值）
    /// @return TRUE=数字 UNICODE 字符串；FALSE=非数字 UNICODE 字符串
    static BOOL IsNumberUnicode(CONST wstring &strString, BOOL bNumberOnly = FALSE);

    /// 是否是数字 String 字符串：包含正、负号、数字，十进制或十六进制，十六进制时包含 0x、a-f、A-F
    /// @param strString - 字符串，非空字符串
    /// @param bNumberOnly - TRUE=仅含数字；FALSE=含字母、符号（默认值）
    /// @return TRUE=数字 String 字符串；FALSE=非数字 String 字符串
    static BOOL IsNumberString(CONST String &strString, BOOL bNumberOnly = FALSE);

    /// 是否是小数 ASCII 字符串：包含正、负号、数字、小数点
    /// @param strString - ASCII 字符串，非空字符串
    /// @return TRUE=小数 ASCII 字符串；FALSE=非小数 ASCII 字符串
    static BOOL IsDecimalAscii(CONST string &strString);

    /// 是否是小数 UNICODE 字符串：包含正、负号、数字、小数点
    /// @param strString - UNICODE 字符串，非空字符串
    /// @return TRUE=小数 UNICODE 字符串；FALSE=非小数 UNICODE 字符串
    static BOOL IsDecimalUnicode(CONST wstring &strString);

    /// 是否是数字 String 字符串：包含正、负号、数字、小数点
    /// @param strString - 字符串，非空字符串
    /// @return TRUE=数字 String 字符串；FALSE=非数字 String 字符串
    static BOOL IsDecimalString(CONST String &strString);

    /// 是否是字母 ASCII 字符串
    /// @param strString - ASCII 字符串，非空字符串
    /// @return TRUE=字母 ASCII 字符串；FALSE=非字母 ASCII 字符串
    static BOOL IsLetterAscii(CONST string &strString);

    /// 是否是字母 UNICODE 字符串
    /// @param strString - UNICODE 字符串，非空字符串
    /// @return TRUE=字母 UNICODE 字符串；FALSE=非字母 UNICODE 字符串
    static BOOL IsLetterUnicode(CONST wstring &strString);

    /// 是否是字母 String 字符串
    /// @param strString - 字符串，非空字符串
    /// @return TRUE=字母 String 字符串；FALSE=非字母 String 字符串
    static BOOL IsLetterString(CONST String &strString);

    /// 是否是小写字母 ASCII 字符串
    /// @param strString - ASCII 字符串，非空字符串
    /// @return TRUE=小写字母 ASCII 字符串；FALSE=非小写字母 ASCII 字符串
    static BOOL IsLowerLetterAscii(CONST string &strString);

    /// 是否是字母 UNICODE 字符串
    /// @param strString - UNICODE 字符串，非空字符串
    /// @return TRUE=小写字母 UNICODE 字符串；FALSE=非小写字母 UNICODE 字符串
    static BOOL IsLowerLetterUnicode(CONST wstring &strString);

    /// 是否是字母 String 字符串
    /// @param strString - 字符串，非空字符串
    /// @return TRUE=小写字母 String 字符串；FALSE=非小写字母 String 字符串
    static BOOL IsLowerLetterString(CONST String &strString);

    /// 是否是大写字母 ASCII 字符串
    /// @param strString - ASCII 字符串，非空字符串
    /// @return TRUE=大写字母 ASCII 字符串；FALSE=非大写字母 ASCII 字符串
    static BOOL IsUpperLetterAscii(CONST string &strString);

    /// 是否是字母 UNICODE 字符串
    /// @param strString - UNICODE 字符串，非空字符串
    /// @return TRUE=大写字母 UNICODE 字符串；FALSE=非大写字母 UNICODE 字符串
    static BOOL IsUpperLetterUnicode(CONST wstring &strString);

    /// 是否是字母 String 字符串
    /// @param strString - 字符串，非空字符串
    /// @return TRUE=大写字母 String 字符串；FALSE=非大写字母 String 字符串
    static BOOL IsUpperLetterString(CONST String &strString);

    /// 转换 ASCII 小写字符串
    /// @param strString - ASCII 字符串，非空字符串
    static VOID ToLowerAscii(string &strString);
    
    /// 转换 UNICODE 小写字符串
    /// @param strString - UNICODE 字符串，非空字符串
    static VOID ToLowerUnicode(wstring &strString);
    
    /// 转换小写字符串
    /// @param strString - 字符串，非空字符串
    static VOID ToLowerString(String &strString);

    /// 转换 ASCII 大写字符串
    /// @param strString - ASCII 字符串，非空字符串
    static VOID ToUpperAscii(string &strString);
    
    /// 转换 UNICODE 大写字符串
    /// @param strString - UNICODE 字符串，非空字符串
    static VOID ToUpperUnicode(wstring &strString);
    
    /// 转换大写字符串
    /// @param strString - 字符串，非空字符串
    static VOID ToUpperString(String &strString);

    /// 取得 ASCII 小写字符串
    /// @param strString - ASCII 字符串，非空字符串
    /// @return ASCII 小写字符串
    static string GetLowerAscii(CONST string &strString);
    
    /// 取得 UNICODE 小写字符串
    /// @param strString - UNICODE 字符串，非空字符串
    /// @return UNICODE 小写字符串
    static wstring GetLowerUnicode(CONST wstring &strString);
    
    /// 取得小写字符串
    /// @param strString - 字符串，非空字符串
    /// @return 小写字符串
    static String GetLowerString(CONST String &strString);
    
    /// 取得 ASCII 大写字符串
    /// @param strString - ASCII 字符串，非空字符串
    /// @return ASCII 大写字符串
    static string GetUpperAscii(CONST string &strString);
    
    /// 取得 UNICODE 大写字符串
    /// @param strString - UNICODE 字符串，非空字符串
    /// @return UNICODE 大写字符串
    static wstring GetUpperUnicode(CONST wstring &strString);
    
    /// 取得大写字符串
    /// @param strString - 字符串，非空字符串
    /// @return 大写字符串
    static String GetUpperString(CONST String &strString);

    /// 查找 ASCII 字符串
    /// @param strString - ASCII 字符串，非空字符串
    /// @param strFindString - ASCII 查找字符串，非空字符串
    /// @param bMatchCase - TRUE=匹配大小写；FALSE=不匹配大小写（默认值）
    /// @return -1=未找到；＞＝0=索引号
    static INT FindAscii(CONST string &strString, CONST string &strFindString, BOOL bMatchCase = FALSE);
    
    /// 查找 UNICODE 字符串
    /// @param strString - UNICODE 字符串，非空字符串
    /// @param strFindString - UNICODE 查找字符串，非空字符串
    /// @param bMatchCase - TRUE=匹配大小写；FALSE=不匹配大小写（默认值）
    /// @return -1=未找到；＞＝0=索引号
    static INT FindUnicode(CONST wstring &strString, CONST wstring &strFindString, BOOL bMatchCase = FALSE);
    
    /// 查找字符串
    /// @param strString - 字符串，非空字符串
    /// @param strFindString - 查找字符串，非空字符串
    /// @param bMatchCase - TRUE=匹配大小写；FALSE=不匹配大小写（默认值）
    /// @return -1=未找到；＞＝0=索引号
    static INT FindString(CONST String &strString, CONST String &strFindString, BOOL bMatchCase = FALSE);

    /// 查找 ASCII 字符串
    /// @param uSourceStringLength - 原始字符串长度，字节
    /// @param pSourceString - 原始字符串，非 NULL
    /// @param uSubStringLength - 子字符串长度，字节
    /// @param pSubString - 子字符串，不匹配大小写或匹配整词时大写，否则为原始子字符串，非 NULL
    /// @param pLowerSubString - 小写子字符串，匹配大小写、不匹配整词时可为 NULL，否则非 NULL
    /// @param bMatchCase - TRUE=匹配大小写；FALSE=不匹配大小写（默认值）
    /// @param bMatchWholeWord - TRUE=匹配整词；FALSE=不匹配整词（默认值）
    /// @param bCheckValid - TRUE=检查入参有效性；FALSE=不检查入参有效性（默认值）
    /// @return -1=未找到；＞＝0=索引号
    static INT FindAscii(UINT uSourceStringLength, PCCHAR pSourceString,
        UINT uSubStringLength, PCCHAR pSubString, PCCHAR pLowerSubString,
        BOOL bMatchCase = FALSE, BOOL bMatchWholeWord = FALSE, BOOL bCheckValid = FALSE);

    /// 查找 UNICODE 字符串
    /// @param uSourceStringLength - 原始字符串长度，字
    /// @param pSourceString - 原始字符串，非 NULL
    /// @param uSubStringLength - 子字符串长度，字
    /// @param pSubString - 子字符串，不匹配大小写或匹配整词时大写，否则为原始子字符串，非 NULL
    /// @param pLowerSubString - 小写子字符串，匹配大小写、不匹配整词时可为 NULL，否则非 NULL
    /// @param bMatchCase - TRUE=匹配大小写；FALSE=不匹配大小写（默认值）
    /// @param bMatchWholeWord - TRUE=匹配整词；FALSE=不匹配整词（默认值）
    /// @param bCheckValid - TRUE=检查入参有效性；FALSE=不检查入参有效性（默认值）
    /// @return -1=未找到；＞＝0=索引号
    static INT FindUnicode(UINT uSourceStringLength, PCWCHAR pSourceString,
        UINT uSubStringLength, PCWCHAR pSubString, PCWCHAR pLowerSubString,
        BOOL bMatchCase = FALSE, BOOL bMatchWholeWord = FALSE, BOOL bCheckValid = FALSE);

    /// 查找字符串
    /// @param uSourceStringLength - 原始字符串长度，字节或字
    /// @param pSourceString - 原始字符串，非 NULL
    /// @param uSubStringLength - 子字符串长度，字节或字
    /// @param pSubString - 子字符串，不匹配大小写或匹配整词时大写，否则为原始子字符串，非 NULL
    /// @param pLowerSubString - 小写子字符串，匹配大小写、不匹配整词时可为 NULL，否则非 NULL
    /// @param bMatchCase - TRUE=匹配大小写；FALSE=不匹配大小写（默认值）
    /// @param bMatchWholeWord - TRUE=匹配整词；FALSE=不匹配整词（默认值）
    /// @param bCheckValid - TRUE=检查入参有效性；FALSE=不检查入参有效性（默认值）
    /// @return -1=未找到；＞＝0=索引号
    static INT FindString(UINT uSourceStringLength, PCTCHAR pSourceString,
        UINT uSubStringLength, PCTCHAR pSubString, PCTCHAR pLowerSubString,
        BOOL bMatchCase = FALSE, BOOL bMatchWholeWord = FALSE, BOOL bCheckValid = FALSE);

    /// 查找 ASCII 字符串
    /// @param uSourceStringLength - 原始字符串长度，字节
    /// @param pSourceString - 原始字符串，非 NULL
    /// @param uSubStringLength - 子字符串长度，字节
    /// @param pSubString - 子字符串，不匹配大小写或匹配整词时大写，否则为原始子字符串，非 NULL
    /// @param pLowerSubString - 小写子字符串，匹配大小写、不匹配整词时可为 NULL，否则非 NULL
    /// @param nDelimiterIndex - -1=没有分隔符；＞＝0=分隔符索引号
    /// @param nDelimiter - 分隔字符，默认值=LINE_CHAR
    /// @param bMatchCase - TRUE=匹配大小写；FALSE=不匹配大小写（默认值）
    /// @param bMatchWholeWord - TRUE=匹配整词；FALSE=不匹配整词（默认值）
    /// @param bCheckValid - TRUE=检查入参有效性；FALSE=不检查入参有效性（默认值）
    /// @return -1=未找到；＞＝0=索引号
    static INT FindAscii(UINT uSourceStringLength, PCCHAR pSourceString,
        UINT uSubStringLength, PCCHAR pSubString, PCCHAR pLowerSubString,
        INT &nDelimiterIndex, CHAR nDelimiter = LINE_CHAR,
        BOOL bMatchCase = FALSE, BOOL bMatchWholeWord = FALSE, BOOL bCheckValid = FALSE);

    /// 查找 UNICODE 字符串
    /// @param uSourceStringLength - 原始字符串长度，字
    /// @param pSourceString - 原始字符串，非 NULL
    /// @param uSubStringLength - 子字符串长度，字
    /// @param pSubString - 子字符串，不匹配大小写或匹配整词时大写，否则为原始子字符串，非 NULL
    /// @param pLowerSubString - 小写子字符串，匹配大小写、不匹配整词时可为 NULL，否则非 NULL
    /// @param nDelimiterIndex - -1=没有分隔符；＞＝0=分隔符索引号
    /// @param nDelimiter - 分隔字符，默认值=LINE_CHAR
    /// @param bMatchCase - TRUE=匹配大小写；FALSE=不匹配大小写（默认值）
    /// @param bMatchWholeWord - TRUE=匹配整词；FALSE=不匹配整词（默认值）
    /// @param bCheckValid - TRUE=检查入参有效性；FALSE=不检查入参有效性（默认值）
    /// @return -1=未找到；＞＝0=索引号
    static INT FindUnicode(UINT uSourceStringLength, PCWCHAR pSourceString,
        UINT uSubStringLength, PCWCHAR pSubString, PCWCHAR pLowerSubString,
        INT &nDelimiterIndex, WCHAR nDelimiter = LINE_CHAR,
        BOOL bMatchCase = FALSE, BOOL bMatchWholeWord = FALSE, BOOL bCheckValid = FALSE);

    /// 查找字符串
    /// @param uSourceStringLength - 原始字符串长度，字节或字
    /// @param pSourceString - 原始字符串，非 NULL
    /// @param uSubStringLength - 子字符串长度，字节或字
    /// @param pSubString - 子字符串，不匹配大小写或匹配整词时大写，否则为原始子字符串，非 NULL
    /// @param pLowerSubString - 小写子字符串，匹配大小写、不匹配整词时可为 NULL，否则非 NULL
    /// @param nDelimiterIndex - -1=没有分隔符；＞＝0=分隔符索引号
    /// @param nDelimiter - 分隔字符，默认值=LINE_CHAR
    /// @param bMatchCase - TRUE=匹配大小写；FALSE=不匹配大小写（默认值）
    /// @param bMatchWholeWord - TRUE=匹配整词；FALSE=不匹配整词（默认值）
    /// @param bCheckValid - TRUE=检查入参有效性；FALSE=不检查入参有效性（默认值）
    /// @return -1=未找到；＞＝0=索引号
    static INT FindString(UINT uSourceStringLength, PCTCHAR pSourceString,
        UINT uSubStringLength, PCTCHAR pSubString, PCTCHAR pLowerSubString,
        INT &nDelimiterIndex, TCHAR nDelimiter = LINE_CHAR,
        BOOL bMatchCase = FALSE, BOOL bMatchWholeWord = FALSE, BOOL bCheckValid = FALSE);

    /// 替换 ASCII 字符串
    /// @param strSourceString - 原始 ASCII 字符串，非空字符串
    /// @param strTargetString - 目标 ASCII 字符串
    /// @param strOldString - 旧 ASCII 字符串，非空字符串
    /// @param strNewString - 新 ASCII 字符串
    static VOID ReplaceAscii(CONST string &strSourceString, string &strTargetString, CONST string &strOldString, CONST string &strNewString);

    /// 替换 ASCII 字符串
    /// @param strSourceString - 原始 ASCII 字符串，非空字符串
    /// @param strOldString - 旧 ASCII 字符串，非空字符串
    /// @param strNewString - 新 ASCII 字符串
    /// @return 替换后的 ASCII 字符串
    static string ReplaceAscii(CONST string &strSourceString, CONST string &strOldString, CONST string &strNewString);

    /// 替换 UNICODE 字符串
    /// @param strSourceString - 原始 UNICODE 字符串，非空字符串
    /// @param strTargetString - 目标 UNICODE 字符串
    /// @param strOldString - 旧 UNICODE 字符串，非空字符串
    /// @param strNewString - 新 UNICODE 字符串
    static VOID ReplaceUnicode(CONST wstring &strSourceString, wstring &strTargetString, CONST wstring &strOldString, CONST wstring &strNewString);

    /// 替换 UNICODE 字符串
    /// @param strSourceString - 原始 UNICODE 字符串，非空字符串
    /// @param strOldString - 旧 UNICODE 字符串，非空字符串
    /// @param strNewString - 新 UNICODE 字符串
    /// @return 替换后的 UNICODE 字符串
    static wstring ReplaceUnicode(CONST wstring &strSourceString, CONST wstring &strOldString, CONST wstring &strNewString);

    /// 替换字符串
    /// @param strSourceString - 原始字符串，非空字符串
    /// @param strTargetString - 目标字符串
    /// @param strOldString - 旧字符串，非空字符串
    /// @param strNewString - 新字符串
    static VOID ReplaceString(CONST String &strSourceString, String &strTargetString, CONST String &strOldString, CONST String &strNewString);

    /// 替换字符串
    /// @param strSourceString - 原始字符串，非空字符串
    /// @param strOldString - 旧字符串，非空字符串
    /// @param strNewString - 新字符串
    /// @return 替换后的字符串
    static String ReplaceString(CONST String &strSourceString, CONST String &strOldString, CONST String &strNewString);

    /// 替换 ASCII 转义字符："\\ "->" "，"\\t"->"\t"，"\\r"->"\r"，"\\n"->"\n"
    /// @param strSourceString - 原始字符串，非空字符串
    static VOID ReplaceAsciiTransferredMeaning(string &strSourceString);

    /// 替换 UNICODE 转义字符："\\ "->" "，"\\t"->"\t"，"\\r"->"\r"，"\\n"->"\n"
    /// @param strSourceString - 原始字符串，非空字符串
    static VOID ReplaceUnicodeTransferredMeaning(wstring &strSourceString);

    /// 替换字符串转义字符："\\ "->" "，"\\t"->"\t"，"\\r"->"\r"，"\\n"->"\n"
    /// @param strSourceString - 原始字符串，非空字符串
    static VOID ReplaceStringTransferredMeaning(String &strSourceString);

    /// 替换 ASCII 转义字符：" "->"\ "，"\t"->"\\t"，"\r"->"\\r"，"\n"->"\\n"
    /// @param strSourceString - 原始字符串，非空字符串
    static VOID ReverseReplaceAsciiTransferredMeaning(string &strSourceString);

    /// 替换 UNICODE 转义字符：" "->"\ "，"\t"->"\\t"，"\r"->"\\r"，"\n"->"\\n"
    /// @param strSourceString - 原始字符串，非空字符串
    static VOID ReverseReplaceUnicodeTransferredMeaning(wstring &strSourceString);

    /// 替换字符串转义字符：" "->"\ "，"\t"->"\\t"，"\r"->"\\r"，"\n"->"\\n"
    /// @param strSourceString - 原始字符串，非空字符串
    static VOID ReverseReplaceStringTransferredMeaning(String &strSourceString);

    /// 删除 ASCII 字符串首尾字符
    /// @param strSourceString - 原始 ASCII 字符串，非空字符串
    /// @param strTargetString - 目标 ASCII 字符串
    /// @param strTrimChars - 被删 ASCII 字符集，非空字符串
    static VOID TrimAscii(CONST string &strSourceString, string &strTargetString, CONST string &strTrimChars);

    /// 删除 ASCII 字符串首尾字符
    /// @param strSourceString - 原始 ASCII 字符串，非空字符串
    /// @param strTrimChars - 被删 ASCII 字符集，非空字符串
    /// @return 删除后的 ASCII 字符串
    static string TrimAscii(CONST string &strSourceString, CONST string &strTrimChars);
    
    /// 删除 UNICODE 字符串首尾字符
    /// @param strSourceString - 原始 UNICODE 字符串，非空字符串
    /// @param strTargetString - 目标 UNICODE 字符串
    /// @param strTrimChars - 被删 UNICODE 字符集，非空字符串
    static VOID TrimUnicode(CONST wstring &strSourceString, wstring &strTargetString, CONST wstring &strTrimChars);

    /// 删除 UNICODE 字符串首尾字符
    /// @param strSourceString - 原始 UNICODE 字符串，非空字符串
    /// @param strTrimChars - 被删 UNICODE 字符集，非空字符串
    /// @return 删除后的 UNICODE 字符串
    static wstring TrimUnicode(CONST wstring &strSourceString, CONST wstring &strTrimChars);
    
    /// 删除字符串首尾字符
    /// @param strSourceString - 原始字符串，非空字符串
    /// @param strTargetString - 目标字符串
    /// @param strTrimChars - 被删字符集，非空字符串
    /// @return 删除后的字符串
    static VOID TrimString(CONST String &strSourceString, String &strTargetString, CONST String &strTrimChars);

    /// 删除字符串首尾字符
    /// @param strSourceString - 原始字符串，非空字符串
    /// @param strTrimChars - 被删字符集，非空字符串
    /// @return 删除后的字符串
    static String TrimString(CONST String &strSourceString, CONST String &strTrimChars);

    /// 删除 ASCII 类型分隔符：删除 ASCII_TYPE_DELIMITER 及之前的字符
    /// @param strSourceString - 原始 ASCII 字符串，非空字符串
    /// @return 删除后的 ASCII 字符串
    static string TrimAsciiTypeDelimiter(CONST string &strSourceString);

    /// 删除 UNICODE 类型分隔符：删除 UNICODE_TYPE_DELIMITER 及之前的字符
    /// @param strSourceString - 原始 UNICODE 字符串，非空字符串
    /// @return 删除后的 UNICODE 字符串
    static wstring TrimUnicodeTypeDelimiter(CONST wstring &strSourceString);

    /// 删除字符串类型分隔符：删除 TYPE_DELIMITER 及之前的字符
    /// @param strSourceString - 原始字符串，非空字符串
    /// @return 删除后的字符串
    static String TrimStringTypeDelimiter(CONST String &strSourceString);

    /// 删除 ASCII 分隔符中间字符串
    /// @param pSourceString - 原始 ASCII 字符串，非空字符串
    /// @param pFirstDelimiter - 第一分隔符，非空字符串
    /// @param pSecondDelimiter - 第二分隔符，非空字符串
    /// @param bRemoveFirstDelimiter - TRUE=删除第一分隔符（默认值）；FALSE=不删除第一分隔符
    /// @param bRemoveSecondDelimiter - TRUE=删除第二分隔符；FALSE=不删除第二分隔符（默认值）
    /// @return 删除后的 ASCII 字符串长度，字节
    static UINT RemoveAsciiBetweenDelimiter(PCHAR pSourceString, PCCHAR pFirstDelimiter,
        PCCHAR pSecondDelimiter, BOOL bRemoveFirstDelimiter = TRUE, BOOL bRemoveSecondDelimiter = FALSE);

    /// 删除 ASCII 分隔符中间字符串
    /// @param strSourceString - 原始 ASCII 字符串，非空字符串
    /// @param strFirstDelimiter - 第一分隔符，非空字符串
    /// @param strSecondDelimiter - 第二分隔符，非空字符串
    /// @param bRemoveFirstDelimiter - TRUE=删除第一分隔符（默认值）；FALSE=不删除第一分隔符
    /// @param bRemoveSecondDelimiter - TRUE=删除第二分隔符；FALSE=不删除第二分隔符（默认值）
    /// @return 删除后的 ASCII 字符串
    static string RemoveAsciiBetweenDelimiter(CONST string &strSourceString, CONST string &strFirstDelimiter,
        CONST string &strSecondDelimiter, BOOL bRemoveFirstDelimiter = TRUE, BOOL bRemoveSecondDelimiter = FALSE);

    /// 删除 UNICODE 分隔符中间字符串
    /// @param pSourceString - 原始 UNICODE 字符串，非空字符串
    /// @param pFirstDelimiter - 第一分隔符，非空字符串
    /// @param pSecondDelimiter - 第二分隔符，非空字符串
    /// @param bRemoveFirstDelimiter - TRUE=删除第一分隔符（默认值）；FALSE=不删除第一分隔符
    /// @param bRemoveSecondDelimiter - TRUE=删除第二分隔符；FALSE=不删除第二分隔符（默认值）
    /// @return 删除后的 UNICODE 字符串长度，字
    static UINT RemoveUnicodeBetweenDelimiter(PWCHAR pSourceString, PCWCHAR pFirstDelimiter,
        PCWCHAR pSecondDelimiter, BOOL bRemoveFirstDelimiter = TRUE, BOOL bRemoveSecondDelimiter = FALSE);

    /// 删除 UNICODE 分隔符中间字符串
    /// @param strSourceString - 原始 UNICODE 字符串，非空字符串
    /// @param strFirstDelimiter - 第一分隔符，非空字符串
    /// @param strSecondDelimiter - 第二分隔符，非空字符串
    /// @param bRemoveFirstDelimiter - TRUE=删除第一分隔符（默认值）；FALSE=不删除第一分隔符
    /// @param bRemoveSecondDelimiter - TRUE=删除第二分隔符；FALSE=不删除第二分隔符（默认值）
    /// @return 删除后的 UNICODE 字符串
    static wstring RemoveUnicodeBetweenDelimiter(CONST wstring &strSourceString, CONST wstring &strFirstDelimiter,
        CONST wstring &strSecondDelimiter, BOOL bRemoveFirstDelimiter = TRUE, BOOL bRemoveSecondDelimiter = FALSE);

    /// 删除分隔符中间字符串
    /// @param pSourceString - 原始字符串，非空字符串
    /// @param pFirstDelimiter - 第一分隔符，非空字符串
    /// @param pSecondDelimiter - 第二分隔符，非空字符串
    /// @param bRemoveFirstDelimiter - TRUE=删除第一分隔符（默认值）；FALSE=不删除第一分隔符
    /// @param bRemoveSecondDelimiter - TRUE=删除第二分隔符；FALSE=不删除第二分隔符（默认值）
    /// @return 删除后的字符串长度，字节或字
    static UINT RemoveStringBetweenDelimiter(PTCHAR pSourceString, PCTCHAR pFirstDelimiter,
        PCTCHAR pSecondDelimiter, BOOL bRemoveFirstDelimiter = TRUE, BOOL bRemoveSecondDelimiter = FALSE);

    /// 删除分隔符中间字符串
    /// @param strSourceString - 原始字符串，非空字符串
    /// @param strFirstDelimiter - 第一分隔符，非空字符串
    /// @param strSecondDelimiter - 第二分隔符，非空字符串
    /// @param bRemoveFirstDelimiter - TRUE=删除第一分隔符（默认值）；FALSE=不删除第一分隔符
    /// @param bRemoveSecondDelimiter - TRUE=删除第二分隔符；FALSE=不删除第二分隔符（默认值）
    /// @return 删除后的字符串
    static String RemoveStringBetweenDelimiter(CONST String &strSourceString, CONST String &strFirstDelimiter,
        CONST String &strSecondDelimiter, BOOL bRemoveFirstDelimiter = TRUE, BOOL bRemoveSecondDelimiter = FALSE);

    /// 分隔 ASCII 左字符串
    /// @param strSourceString - 原始 ASCII 字符串，非空字符串
    /// @param strDelimiter - ASCII 分隔符，非空字符串，默认值=DEFAULT_ASCII_DELIMITER
    /// @return 分隔后的左字符串
    static string SplitAsciiLeft(CONST string &strSourceString,
        CONST string &strDelimiter = DEFAULT_ASCII_DELIMITER);

    /// 分隔 UNICODE 左字符串
    /// @param strSourceString - 原始 UNICODE 字符串，非空字符串
    /// @param strDelimiter - ASCII 分隔符，非空字符串，默认值=DEFAULT_UNICODE_DELIMITER
    /// @return 分隔后的左字符串
    static wstring SplitUnicodeLeft(CONST wstring &strSourceString,
        CONST wstring &strDelimiter = DEFAULT_UNICODE_DELIMITER);

    /// 分隔左字符串
    /// @param strSourceString - 原始字符串，非空字符串
    /// @param strDelimiter - ASCII 分隔符，非空字符串，默认值=DEFAULT_DELIMITER
    /// @return 分隔后的左字符串
    static String SplitStringLeft(CONST String &strSourceString,
        CONST String &strDelimiter = DEFAULT_DELIMITER);

    /// 分隔 ASCII 右字符串
    /// @param strSourceString - 原始 ASCII 字符串，非空字符串
    /// @param strDelimiter - ASCII 分隔符，非空字符串，默认值=DEFAULT_ASCII_DELIMITER
    /// @return 分隔后的右字符串
    static string SplitAsciiRight(CONST string &strSourceString,
        CONST string &strDelimiter = DEFAULT_ASCII_DELIMITER);

    /// 分隔 UNICODE 右字符串
    /// @param strSourceString - 原始 UNICODE 字符串，非空字符串
    /// @param strDelimiter - ASCII 分隔符，非空字符串，默认值=DEFAULT_UNICODE_DELIMITER
    /// @return 分隔后的右字符串
    static wstring SplitUnicodeRight(CONST wstring &strSourceString,
        CONST wstring &strDelimiter = DEFAULT_UNICODE_DELIMITER);

    /// 分隔右字符串
    /// @param strSourceString - 原始字符串，非空字符串
    /// @param strDelimiter - ASCII 分隔符，非空字符串，默认值=DEFAULT_DELIMITER
    /// @return 分隔后的右字符串
    static String SplitStringRight(CONST String &strSourceString,
        CONST String &strDelimiter = DEFAULT_DELIMITER);

    /// 分隔 ASCII 字符串数组
    /// @param clSplitStringArray - 分隔字符串数组，出参；String=字符串
    /// @param strUnionString - ASCII 联合字符串，非空字符串
    /// @param strDelimiter - ASCII 分隔符，非空字符串，默认值=DEFAULT_ASCII_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @param bClearOldData - TRUE=清空旧数据（默认值）；FALSE=不清空旧数据
    static VOID SplitAsciiArray(vector<string> &clSplitStringArray, CONST string &strUnionString,
        CONST string &strDelimiter = DEFAULT_ASCII_DELIMITER,
        BOOL bDeleteEmptyString = TRUE, BOOL bClearOldData = TRUE);

    /// 分隔 ASCII 字符串数组
    /// @param strUnionString - ASCII 联合字符串，非空字符串
    /// @param strDelimiter - ASCII 分隔符，非空字符串，默认值=DEFAULT_ASCII_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @return ASCII 分隔字符串数组；string=ASCII 字符串
    static vector<string> SplitAsciiArray(CONST string &strUnionString,
        CONST string &strDelimiter = DEFAULT_ASCII_DELIMITER, BOOL bDeleteEmptyString = TRUE);

    /// 分隔 ASCII 字符串列表
    /// @param clSplitStringList - 分隔字符串列表，出参；String=字符串
    /// @param strUnionString - ASCII 联合字符串，非空字符串
    /// @param strDelimiter - ASCII 分隔符，非空字符串，默认值=DEFAULT_ASCII_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @param bClearOldData - TRUE=清空旧数据（默认值）；FALSE=不清空旧数据
    static VOID SplitAsciiList(list<string> &clSplitStringList, CONST string &strUnionString,
        CONST string &strDelimiter = DEFAULT_ASCII_DELIMITER,
        BOOL bDeleteEmptyString = TRUE, BOOL bClearOldData = TRUE);

    /// 分隔 ASCII 字符串列表
    /// @param strUnionString - ASCII 联合字符串，非空字符串
    /// @param strDelimiter - ASCII 分隔符，非空字符串，默认值=DEFAULT_ASCII_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @return ASCII 分隔字符串列表；string=ASCII 字符串
    static list<string> SplitAsciiList(CONST string &strUnionString,
        CONST string &strDelimiter = DEFAULT_ASCII_DELIMITER, BOOL bDeleteEmptyString = TRUE);

    /// 分隔 UNICODE 字符串数组
    /// @param clSplitStringArray - 分隔字符串数组，出参；String=字符串
    /// @param strUnionString - UNICODE 联合字符串，非空字符串
    /// @param strDelimiter - UNICODE 分隔符，非空字符串，默认值=DEFAULT_UNICODE_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @param bClearOldData - TRUE=清空旧数据（默认值）；FALSE=不清空旧数据
    static VOID SplitUnicodeArray(vector<wstring> &clSplitStringArray, CONST wstring &strUnionString,
        CONST wstring &strDelimiter = DEFAULT_UNICODE_DELIMITER,
        BOOL bDeleteEmptyString = TRUE, BOOL bClearOldData = TRUE);

    /// 分隔 UNICODE 字符串数组
    /// @param strUnionString - UNICODE 联合字符串，非空字符串
    /// @param strDelimiter - UNICODE 分隔符，非空字符串，默认值=DEFAULT_UNICODE_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @return UNICODE 分隔字符串数组；wstring=UNICODE 字符串
    static vector<wstring> SplitUnicodeArray(CONST wstring &strUnionString,
        CONST wstring &strDelimiter = DEFAULT_UNICODE_DELIMITER, BOOL bDeleteEmptyString = TRUE);

    /// 分隔 UNICODE 字符串列表
    /// @param clSplitStringList - 分隔字符串列表，出参；String=字符串
    /// @param strUnionString - UNICODE 联合字符串，非空字符串
    /// @param strDelimiter - UNICODE 分隔符，非空字符串，默认值=DEFAULT_UNICODE_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @param bClearOldData - TRUE=清空旧数据（默认值）；FALSE=不清空旧数据
    static VOID SplitUnicodeList(list<wstring> &clSplitStringList, CONST wstring &strUnionString,
        CONST wstring &strDelimiter = DEFAULT_UNICODE_DELIMITER,
        BOOL bDeleteEmptyString = TRUE, BOOL bClearOldData = TRUE);

    /// 分隔 UNICODE 字符串列表
    /// @param strUnionString - UNICODE 联合字符串，非空字符串
    /// @param strDelimiter - UNICODE 分隔符，非空字符串，默认值=DEFAULT_UNICODE_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @return UNICODE 分隔字符串列表；wstring=UNICODE 字符串
    static list<wstring> SplitUnicodeList(CONST wstring &strUnionString,
        CONST wstring &strDelimiter = DEFAULT_UNICODE_DELIMITER, BOOL bDeleteEmptyString = TRUE);

    /// 分隔字符串数组
    /// @param clSplitStringArray - 分隔字符串数组，出参；String=字符串
    /// @param strUnionString - 联合字符串，非空字符串
    /// @param strDelimiter - 分隔符，非空字符串，默认值=DEFAULT_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @param bClearOldData - TRUE=清空旧数据（默认值）；FALSE=不清空旧数据
    static VOID SplitStringArray(vector<String> &clSplitStringArray, CONST String &strUnionString,
        CONST String &strDelimiter = DEFAULT_DELIMITER,
        BOOL bDeleteEmptyString = TRUE, BOOL bClearOldData = TRUE);

    /// 分隔字符串数组
    /// @param strUnionString - 联合字符串，非空字符串
    /// @param strDelimiter - 分隔符，非空字符串，默认值=DEFAULT_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @return 分隔字符串数组；String=字符串
    static vector<String> SplitStringArray(CONST String &strUnionString,
        CONST String &strDelimiter = DEFAULT_DELIMITER, BOOL bDeleteEmptyString = TRUE);

    /// 分隔字符串列表
    /// @param clSplitStringList - 分隔字符串列表，出参；String=字符串
    /// @param strUnionString - 联合字符串，非空字符串
    /// @param strDelimiter - 分隔符，非空字符串，默认值=DEFAULT_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @param bClearOldData - TRUE=清空旧数据（默认值）；FALSE=不清空旧数据
    static VOID SplitStringList(list<String> &clSplitStringList, CONST String &strUnionString,
        CONST String &strDelimiter = DEFAULT_DELIMITER,
        BOOL bDeleteEmptyString = TRUE, BOOL bClearOldData = TRUE);

    /// 分隔字符串列表
    /// @param strUnionString - 联合字符串，非空字符串
    /// @param strDelimiter - 分隔符，非空字符串，默认值=DEFAULT_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @return 分隔字符串列表；String=字符串
    static list<String> SplitStringList(CONST String &strUnionString,
        CONST String &strDelimiter = DEFAULT_DELIMITER, BOOL bDeleteEmptyString = TRUE);

    /// 联合 ASCII 字符串数组
    /// @param clSplitStringArray - ASCII 分隔字符串数组；string=ASCII 字符串
    /// @param strUnionString - ASCII 联合字符串，出参
    /// @param strDelimiter - ASCII 分隔符，非空字符串，默认值=DEFAULT_ASCII_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @param bClearOldData - TRUE=清空旧数据（默认值）；FALSE=不清空旧数据
    static VOID UnionAsciiArray(CONST vector<string> &clSplitStringArray, string &strUnionString,
        CONST string &strDelimiter = DEFAULT_ASCII_DELIMITER,
        BOOL bDeleteEmptyString = TRUE, BOOL bClearOldData = TRUE);

    /// 联合 ASCII 字符串数组
    /// @param clSplitStringArray - ASCII 分隔字符串数组；string=ASCII 字符串
    /// @param strDelimiter - ASCII 分隔符，非空字符串，默认值=DEFAULT_ASCII_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @return ASCII 联合字符串
    static string UnionAsciiArray(CONST vector<string> &clSplitStringArray,
        CONST string &strDelimiter = DEFAULT_ASCII_DELIMITER, BOOL bDeleteEmptyString = TRUE);

    /// 联合 ASCII 字符串列表
    /// @param clSplitStringList - ASCII 分隔字符串列表；string=ASCII 字符串
    /// @param strUnionString - ASCII 联合字符串，出参
    /// @param strDelimiter - ASCII 分隔符，非空字符串，默认值=DEFAULT_ASCII_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @param bClearOldData - TRUE=清空旧数据（默认值）；FALSE=不清空旧数据
    static VOID UnionAsciiList(CONST list<string> &clSplitStringList, string &strUnionString,
        CONST string &strDelimiter = DEFAULT_ASCII_DELIMITER,
        BOOL bDeleteEmptyString = TRUE, BOOL bClearOldData = TRUE);

    /// 联合 ASCII 字符串列表
    /// @param clSplitStringList - ASCII 分隔字符串列表；string=ASCII 字符串
    /// @param strDelimiter - ASCII 分隔符，非空字符串，默认值=DEFAULT_ASCII_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @return ASCII 联合字符串
    static string UnionAsciiList(CONST list<string> &clSplitStringList,
        CONST string &strDelimiter = DEFAULT_ASCII_DELIMITER, BOOL bDeleteEmptyString = TRUE);

    /// 联合 UNICODE 字符串数组
    /// @param clSplitStringArray - UNICODE 分隔字符串数组；wstring=UNICODE 字符串
    /// @param strUnionString - UNICODE 联合字符串，出参
    /// @param strDelimiter - UNICODE 分隔符，非空字符串，默认值=DEFAULT_UNICODE_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @param bClearOldData - TRUE=清空旧数据（默认值）；FALSE=不清空旧数据
    static VOID UnionUnicodeArray(CONST vector<wstring> &clSplitStringArray, wstring &strUnionString,
        CONST wstring &strDelimiter = DEFAULT_UNICODE_DELIMITER,
        BOOL bDeleteEmptyString = TRUE, BOOL bClearOldData = TRUE);

    /// 联合 UNICODE 字符串数组
    /// @param clSplitStringArray - UNICODE 分隔字符串数组；wstring=UNICODE 字符串
    /// @param strDelimiter - UNICODE 分隔符，非空字符串，默认值=DEFAULT_UNICODE_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @return UNICODE 联合字符串
    static wstring UnionUnicodeArray(CONST vector<wstring> &clSplitStringArray,
        CONST wstring &strDelimiter = DEFAULT_UNICODE_DELIMITER, BOOL bDeleteEmptyString = TRUE);

    /// 联合 UNICODE 字符串列表
    /// @param clSplitStringList - UNICODE 分隔字符串列表；wstring=UNICODE 字符串
    /// @param strUnionString - UNICODE 联合字符串，出参
    /// @param strDelimiter - UNICODE 分隔符，非空字符串，默认值=DEFAULT_UNICODE_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @param bClearOldData - TRUE=清空旧数据（默认值）；FALSE=不清空旧数据
    static VOID UnionUnicodeList(CONST list<wstring> &clSplitStringList, wstring &strUnionString,
        CONST wstring &strDelimiter = DEFAULT_UNICODE_DELIMITER,
        BOOL bDeleteEmptyString = TRUE, BOOL bClearOldData = TRUE);

    /// 联合 UNICODE 字符串列表
    /// @param clSplitStringList - UNICODE 分隔字符串列表；wstring=UNICODE 字符串
    /// @param strDelimiter - UNICODE 分隔符，非空字符串，默认值=DEFAULT_UNICODE_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @return UNICODE 联合字符串
    static wstring UnionUnicodeList(CONST list<wstring> &clSplitStringList,
        CONST wstring &strDelimiter = DEFAULT_UNICODE_DELIMITER, BOOL bDeleteEmptyString = TRUE);

    /// 联合字符串数组
    /// @param clSplitStringArray - 分隔字符串数组；String=字符串
    /// @param strUnionString - 联合字符串，出参
    /// @param strDelimiter - 分隔符，非空字符串，默认值=DEFAULT_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @param bClearOldData - TRUE=清空旧数据（默认值）；FALSE=不清空旧数据
    static VOID UnionStringArray(CONST vector<String> &clSplitStringArray, String &strUnionString,
        CONST String &strDelimiter = DEFAULT_DELIMITER,
        BOOL bDeleteEmptyString = TRUE, BOOL bClearOldData = TRUE);

    /// 联合字符串数组
    /// @param clSplitStringArray - 分隔字符串数组；String=字符串
    /// @param strDelimiter - 分隔符，非空字符串，默认值=DEFAULT_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @return 联合字符串
    static String UnionStringArray(CONST vector<String> &clSplitStringArray,
        CONST String &strDelimiter = DEFAULT_DELIMITER, BOOL bDeleteEmptyString = TRUE);

    /// 联合字符串列表
    /// @param clSplitStringList - 分隔字符串列表；String=字符串
    /// @param strUnionString - 联合字符串，出参
    /// @param strDelimiter - 分隔符，非空字符串，默认值=DEFAULT_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @param bClearOldData - TRUE=清空旧数据（默认值）；FALSE=不清空旧数据
    static VOID UnionStringList(CONST list<String> &clSplitStringList, String &strUnionString,
        CONST String &strDelimiter = DEFAULT_DELIMITER,
        BOOL bDeleteEmptyString = TRUE, BOOL bClearOldData = TRUE);

    /// 联合字符串列表
    /// @param clSplitStringList - 分隔字符串列表；String=字符串
    /// @param strDelimiter - 分隔符，非空字符串，默认值=DEFAULT_DELIMITER
    /// @param bDeleteEmptyString - TRUE=删除空字符串（默认值）；FALSE=不删除空字符串
    /// @return 联合字符串
    static String UnionStringList(CONST list<String> &clSplitStringList,
        CONST String &strDelimiter = DEFAULT_DELIMITER, BOOL bDeleteEmptyString = TRUE);

    /// 格式化 ASCII 字符串：格式化的字符串长度不超过 uMaxStringLength 字节
    /// @param strString - ASCII 字符串，非空字符串
    /// @param uMaxStringLength - 最大字符串长度，字节
    /// @param pFormat - 格式，非 NULL
    /// @param ... - 参数列表
    /// @return TRUE=成功；FALSE=失败
    static BOOL FormatAscii(string &strString, UINT uMaxStringLength, PCCHAR pFormat, ...);  

    /// 格式化 ASCII 字符串：格式化的字符串长度不超过 DEFAULT_MAX_STRING_FORMAT_LENGTH 字节
    /// @param strString - ASCII 字符串，非空字符串
    /// @param pFormat - 格式，非 NULL
    /// @param ... - 参数列表
    /// @return TRUE=成功；FALSE=失败
    static BOOL FormatAscii(string &strString, PCCHAR pFormat, ...);

    /// 格式化 ASCII 字符串：格式化的字符串长度不超过 uMaxStringLength 字节
    /// @param uMaxStringLength - 最大字符串长度，字节
    /// @param pFormat - 格式，非 NULL
    /// @param ... - 参数列表
    /// @return 格式化的 ASCII 字符串
    static string FormatAscii(UINT uMaxStringLength, PCCHAR pFormat, ...);

    /// 格式化 ASCII 字符串：格式化的字符串长度不超过 DEFAULT_MAX_STRING_FORMAT_LENGTH 字节
    /// @param pFormat - 格式，非 NULL
    /// @param ... - 参数列表
    /// @return 格式化的 ASCII 字符串
    static string FormatAscii(PCCHAR pFormat, ...);

    /// 格式化 ASCII 字符串：格式化的字符串长度不超过 uMaxStringLength 字节
    /// @param strString - ASCII 字符串，非空字符串
    /// @param uMaxStringLength - 最大字符串长度，字节
    /// @param pFormat - 格式，非 NULL
    /// @param pFormatList - 格式化参数列表，非 NULL
    /// @return TRUE=成功；FALSE=失败
    static BOOL FormatAsciiList(string &strString, UINT uMaxStringLength, PCCHAR pFormat, CONST va_list pFormatList);

    /// 格式化 ASCII 字符串：格式化的字符串长度不超过 DEFAULT_MAX_STRING_FORMAT_LENGTH 字节
    /// @param strString - ASCII 字符串，非空字符串
    /// @param pFormat - 格式，非 NULL
    /// @param pFormatList - 格式化参数列表，非 NULL
    /// @return TRUE=成功；FALSE=失败
    static BOOL FormatAsciiList(string &strString, PCCHAR pFormat, CONST va_list pFormatList);

    /// 格式化 ASCII 字符串：格式化的字符串长度不超过 uMaxStringLength 字节
    /// @param uMaxStringLength - 最大字符串长度，字节
    /// @param pFormat - 格式，非 NULL
    /// @param pFormatList - 格式化参数列表，非 NULL
    /// @return 格式化的 ASCII 字符串
    static string FormatAsciiList(UINT uMaxStringLength, PCCHAR pFormat, CONST va_list pFormatList);

    /// 格式化 ASCII 字符串：格式化的字符串长度不超过 DEFAULT_MAX_STRING_FORMAT_LENGTH 字节
    /// @param pFormat - 格式，非 NULL
    /// @param pFormatList - 格式化参数列表，非 NULL
    /// @return 格式化的 ASCII 字符串
    static string FormatAsciiList(PCCHAR pFormat, CONST va_list pFormatList);

    /// 格式化 UNICODE 字符串：格式化的字符串长度不超过 uMaxStringLength 字
    /// @param strString - UNICODE 字符串，非空字符串
    /// @param uMaxStringLength - 最大字符串长度，字
    /// @param pFormat - 格式，非 NULL
    /// @param ... - 参数列表
    /// @return TRUE=成功；FALSE=失败
    static BOOL FormatUnicode(wstring &strString, UINT uMaxStringLength, PCWCHAR pFormat, ...);

    /// 格式化 UNICODE 字符串：格式化的字符串长度不超过 DEFAULT_MAX_STRING_FORMAT_LENGTH 字
    /// @param strString - UNICODE 字符串，非空字符串
    /// @param pFormat - 格式，非 NULL
    /// @param ... - 参数列表
    /// @return TRUE=成功；FALSE=失败
    static BOOL FormatUnicode(wstring &strString, PCWCHAR pFormat, ...);

    /// 格式化 UNICODE 字符串：格式化的字符串长度不超过 uMaxStringLength 字
    /// @param uMaxStringLength - 最大字符串长度，字
    /// @param pFormat - 格式，非 NULL
    /// @param ... - 参数列表
    /// @return 格式化的 UNICODE 字符串
    static wstring FormatUnicode(UINT uMaxStringLength, PCWCHAR pFormat, ...);

    /// 格式化 UNICODE 字符串：格式化的字符串长度不超过 DEFAULT_MAX_STRING_FORMAT_LENGTH 字
    /// @param pFormat - 格式，非 NULL
    /// @param ... - 参数列表
    /// @return 格式化的 UNICODE 字符串
    static wstring FormatUnicode(PCWCHAR pFormat, ...);

    /// 格式化 UNICODE 字符串：格式化的字符串长度不超过 uMaxStringLength 字
    /// @param strString - UNICODE 字符串，非空字符串
    /// @param uMaxStringLength - 最大字符串长度，字
    /// @param pFormat - 格式，非 NULL
    /// @param pFormatList - 格式化参数列表，非 NULL
    /// @return TRUE=成功；FALSE=失败
    static BOOL FormatUnicodeList(wstring &strString, UINT uMaxStringLength, PCWCHAR pFormat, CONST va_list pFormatList);

    /// 格式化 UNICODE 字符串：格式化的字符串长度不超过 DEFAULT_MAX_STRING_FORMAT_LENGTH 字
    /// @param strString - UNICODE 字符串，非空字符串
    /// @param pFormat - 格式，非 NULL
    /// @param pFormatList - 格式化参数列表，非 NULL
    /// @return TRUE=成功；FALSE=失败
    static BOOL FormatUnicodeList(wstring &strString, PCWCHAR pFormat, CONST va_list pFormatList);

    /// 格式化 UNICODE 字符串：格式化的字符串长度不超过 uMaxStringLength 字
    /// @param uMaxStringLength - 最大字符串长度，字
    /// @param pFormat - 格式，非 NULL
    /// @param pFormatList - 格式化参数列表，非 NULL
    /// @return 格式化的 UNICODE 字符串
    static wstring FormatUnicodeList(UINT uMaxStringLength, PCWCHAR pFormat, CONST va_list pFormatList);

    /// 格式化 UNICODE 字符串：格式化的字符串长度不超过 DEFAULT_MAX_STRING_FORMAT_LENGTH 字
    /// @param pFormat - 格式，非 NULL
    /// @param pFormatList - 格式化参数列表，非 NULL
    /// @return 格式化的 UNICODE 字符串
    static wstring FormatUnicodeList(PCWCHAR pFormat, CONST va_list pFormatList);

    /// 格式化字符串：格式化的字符串长度不超过 uMaxStringLength 字或字节
    /// @param strString - 字符串，非空字符串
    /// @param uMaxStringLength - 最大字符串长度，字或字节
    /// @param pFormat - 格式，非 NULL
    /// @param ... - 参数列表
    /// @return TRUE=成功；FALSE=失败
    static BOOL FormatString(String &strString, UINT uMaxStringLength, PCTCHAR pFormat, ...);

    /// 格式化字符串：格式化的字符串长度不超过 uMaxStringLength 字或字节
    /// @param uMaxStringLength - 最大字符串长度，字或字节
    /// @param pFormat - 格式，非 NULL
    /// @param ... - 参数列表
    /// @return 格式化的字符串
    static String FormatString(UINT uMaxStringLength, PCTCHAR pFormat, ...);

    /// 格式化字符串：格式化的字符串长度不超过 DEFAULT_MAX_STRING_FORMAT_LENGTH 字或字节
    /// @param strString - 字符串，非空字符串
    /// @param pFormat - 格式，非 NULL
    /// @param ... - 参数列表
    /// @return TRUE=成功；FALSE=失败
    static BOOL FormatString(String &strString, PCTCHAR pFormat, ...);

    /// 格式化字符串：格式化的字符串长度不超过 DEFAULT_MAX_STRING_FORMAT_LENGTH 字或字节
    /// @param pFormat - 格式，非 NULL
    /// @param ... - 参数列表
    /// @return 格式化的字符串
    static String FormatString(PCTCHAR pFormat, ...);

    /// 格式化字符串：格式化的字符串长度不超过 uMaxStringLength 字或字节
    /// @param strString - 字符串，非空字符串
    /// @param uMaxStringLength - 最大字符串长度，字或字节
    /// @param pFormat - 格式，非 NULL
    /// @param pFormatList - 格式化参数列表，非 NULL
    /// @return TRUE=成功；FALSE=失败
    static BOOL FormatStringList(String &strString, UINT uMaxStringLength, PCTCHAR pFormat, CONST va_list pFormatList);

    /// 格式化字符串：格式化的字符串长度不超过 DEFAULT_MAX_STRING_FORMAT_LENGTH 字或字节
    /// @param strString - 字符串，非空字符串
    /// @param pFormat - 格式，非 NULL
    /// @param pFormatList - 格式化参数列表，非 NULL
    /// @return TRUE=成功；FALSE=失败
    static BOOL FormatStringList(String &strString, PCTCHAR pFormat, CONST va_list pFormatList);

    /// 格式化字符串：格式化的字符串长度不超过 uMaxStringLength 字或字节
    /// @param uMaxStringLength - 最大字符串长度，字或字节
    /// @param pFormat - 格式，非 NULL
    /// @param pFormatList - 格式化参数列表，非 NULL
    /// @return 格式化的字符串
    static String FormatStringList(UINT uMaxStringLength, PCTCHAR pFormat, CONST va_list pFormatList);

    /// 格式化字符串：格式化的字符串长度不超过 DEFAULT_MAX_STRING_FORMAT_LENGTH 字或字节
    /// @param pFormat - 格式，非 NULL
    /// @param pFormatList - 格式化参数列表，非 NULL
    /// @return 格式化的字符串
    static String FormatStringList(PCTCHAR pFormat, CONST va_list pFormatList);

private:

    /// 构造函数：屏蔽外部构造操作
    CStrings(VOID);
};


/////////////////////////////////////////////////////////////////////////////


#endif