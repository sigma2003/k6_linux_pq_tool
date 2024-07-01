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

/////////////////////////////////////////////////////////////////////////////


#ifndef _CPP_PARSER_API_H_
#define _CPP_PARSER_API_H_


/////////////////////////////////////////////////////////////////////////////


//#include <Windows.h>
#include "stdafx.h"
#include <string>


/////////////////////////////////////////////////////////////////////////////


using namespace std;


/////////////////////////////////////////////////////////////////////////////


/// 定义 CPP PARSER 导出宏

#define CPP_PARSER_CLASS AFX_EXT_CLASS

/////////////////////////////////////////////////////////////////////////////


/// CPP PARSER：默认每行最大数量
#define CPP_PARSER_DEFAULT_MAX_COUNT_PER_LINE                           16

/// CPP PARSER：默认精度位
#define CPP_PARSER_DEFAULT_DECIMAL_DIGITS                               2

/// CPP PARSER：最大精度位
#define CPP_PARSER_MAX_DECIMAL_DIGITS                                   8


/////////////////////////////////////////////////////////////////////////////


/// 二进制转换成文本类型
typedef struct TBinToText
{
public:
    
    /// 待处理的结构体名
    string strStructName;

    /// 二进制数据长度：字节
    UINT uBinLength;

    /// 二进制数据
    PCHAR pBinData;

    /// 是否是十六进制整数：TRUE=整数时输出 0x 开头全十六进制（默认值）；FALSE=整数时输出十进制，此时需要按最小、最大值长度对齐，不足补空格；如果是字符串默认按字节使用十六进制
    BOOL bHexInteger;

    /// 是否是大写十六进制：TRUE=大写十六进制（默认值）；FALSE=小写十六进制
    BOOL bUpperHex;

    /// 小数精度位：0 ～ CPP_PARSER_MAX_DECIMAL_DIGITS，超过时取 CPP_PARSER_MAX_DECIMAL_DIGITS；小数按各自范围、精度对齐，不足补空格
    UINT uDecimalDigits;

    /// 是否有字段注释：TRUE=有（默认值）；FALSE=无；将字段名以 /* 字段名 */ 形式注解
    BOOL bFieldComment;

    /// 每行最大数量：为 0 时使用 CPP_PARSER_DEFAULT_MAX_COUNT_PER_LINE；数组时需要按行输出，每行最多 uMaxCountPerLine 个数据
    UINT uMaxCountPerLine;   

    /// 前缀格式：非空字符串时每行的前面加前缀；数组时需要按 uMaxCountPerLine 分行，格式中可能存在 %d-%d，即每行中数组的起始、终止下标
    string strPrefixFormat;

    /// 后缀格式：非空字符串时每行的后面加后缀；数组时需要按 uMaxCountPerLine 分行，格式中可能存在 %d-%d，即每行中数组的起始、终止下标
    string strSuffixFormat;


    /// 构造函数
    TBinToText(VOID)
        : uBinLength(0)
        , pBinData(NULL)
        , bHexInteger(TRUE)
        , bUpperHex(TRUE)
        , uDecimalDigits(CPP_PARSER_DEFAULT_DECIMAL_DIGITS)
        , bFieldComment(TRUE)
        , uMaxCountPerLine(CPP_PARSER_DEFAULT_MAX_COUNT_PER_LINE)
    {
        ///
    }
}*TBinToTextPtr;


/////////////////////////////////////////////////////////////////////////////


/// 文本转换成二进制类型
typedef struct TTextToBin
{
public:

    /// 待处理的结构体名
    string strStructName;

    /// 待处理的结构体数据文本
    string strStructText;
}*TTextToBinPtr;


/////////////////////////////////////////////////////////////////////////////


/// 二进制类型
typedef struct TBin
{
public:

    /// 二进制数据长度：字节
    UINT uBinLength;

    /// 二进制数据
    PCHAR pBinData;


    /// 构造函数
    TBin(VOID)
        : uBinLength(0)
        , pBinData(NULL)
    {
        ///
    }


    /// 析构函数
    ~TBin(VOID)
    {
        if (pBinData)
        {
            delete pBinData;
            pBinData = NULL;
        }
    }
}*TBinPtr;


/////////////////////////////////////////////////////////////////////////////


/// CPP PARSER 类：静态类、线程安全
class CPP_PARSER_CLASS CCppParser
{  
public:
    
    /// 初始化，必须先调用这个函数之后，才能调用BinToText和TextToBin
    /// @param lpszStructDefineFile - 结构定义文件
    /// @return TRUE=成功；FALSE=失败
    static BOOL Init(LPCTSTR lpszStructDefineFile, BOOL bIni = TRUE);

    /// 退出解析，调用者在结束进程时调用即可，与结构定义文件无关
    static void Exit();

    /// 二进制转换成文本
    /// @param stBinToTextInput - 二进制转换成文本输入参数
    /// @param strTextOutput - 文本输出参数
    /// @return TRUE=成功；FALSE=失败
    static BOOL BinToText(CONST TBinToText &stBinToTextInput, string &strTextOutput);

    /// 文本转换成二进制
    /// @param stTextToBinInput - 文本转换成二进制输入参数
    /// @param strBinOutput - 二进制输出参数
    /// @return TRUE=成功；FALSE=失败
    static BOOL TextToBin(CONST TTextToBin &stTextToBinInput, TBin &strBinOutput);

private:

    /// 构造函数：屏蔽外部构造操作
    CCppParser(VOID);

    PVOID DecodeStruct;
};


/////////////////////////////////////////////////////////////////////////////


#endif