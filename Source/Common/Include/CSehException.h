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
#ifndef _CSEHEXCEPTION_H_
#define _CSEHEXCEPTION_H_


/////////////////////////////////////////////////////////////////////////////

#include <exception>
#include <new.h>
#include <StdLib.h>
#include <Windows.h>
#include "TBaseDefine.h"


/////////////////////////////////////////////////////////////////////////////


/// 异常编号：new 操作符
#define EXCEPTION_NEW_OPERATOR                          ((DWORD)0xE0000000L)

/// 异常编号：纯虚函数
#define EXCEPTION_PURE_CALL                             ((DWORD)0xE0000001L)

/// 异常编号：无效参数
#define EXCEPTION_INVALID_PARAMETER                     ((DWORD)0xE0000002L)

/// 异常编号：终止异常
#define EXCEPTION_TERMINATE                             ((DWORD)0xE0000003L)

/// 异常编号：未知异常
#define EXCEPTION_UNKNOWN                               ((DWORD)0xE0000004L)

/// 异常编号：起始信号异常
#define EXCEPTION_START_SIGNAL                          ((DWORD)0xF0000000L)


/////////////////////////////////////////////////////////////////////////////


#if (_MSC_VER <= 1200)          /// VC6.0-

/// SEH 异常类：非线程安全
class CSehException

#else                           /// VC7.0+

/// SEH 异常类：非线程安全
class CSehException sealed      /// 密封类

#endif

{
public:
    
    /// 异常记录
    EXCEPTION_RECORD m_stExceptionRecord;
    
    /// 上下文记录
    CONTEXT m_stContextRecord;


    #pragma warning (push)
    #pragma warning (disable: 4201)

    /// 辅助属性
    union
    {
        /// new 操作大小：字节 
        size_t m_uNewSize;

#if (_MSC_VER > 1200)           /// VC7.0+

        /// 无效参数
        struct
        {
            /// 异常
            PCWCHAR m_pExpression;

            /// 函数名
            PCWCHAR m_pFunctionName;

            /// 文件名
            PCWCHAR m_pFileName;

            /// 代码行
            UINT m_uCodeLine;

            /// 保留字
            uintptr_t m_pReserved;
        };

#endif

        /// 信号
        INT m_nSignal;
    };

    #pragma warning (pop)


    /// 构造函数
    CSehException(VOID);

    /// 构造函数
    /// @param stExceptionPointer - 异常指针
    CSehException(CONST EXCEPTION_POINTERS &stExceptionPointer);

    /// 构造函数：创建异常记录 + 上下文记录
    /// @param dwExceptionCode - 异常编号
    CSehException(DWORD dwExceptionCode);

    /// 析构函数
    ~CSehException(VOID);

    /// 取得全局捕获异常
    /// @return TRUE=全局捕获异常；FALSE=局部捕获异常（默认值）
    static BOOL &GetGlobalCatchException(VOID);

    /// 取得全局异常规则值
    /// @return 全局异常规则值，EXCEPTION_EXECUTE_HANDLER、EXCEPTION_CONTINUE_SEARCH、EXCEPTION_CONTINUE_EXECUTION 之一，默认值=EXCEPTION_EXECUTE_HANDLER
    static LONG &GetGlobalExceptionLegalValue(VOID);

    /// 取得异常指针：异常记录 + 上下文记录
    /// @param dwExceptionCode - 异常编号
    VOID GetExceptionPointer(DWORD dwExceptionCode);

    /// 创建 MINI DUMP 文件
    /// @param stExceptionPointer - 异常指针
    /// @param pExceptionName - 异常名，默认值=NULL
    /// @return TRUE=成功；FALSE=失败
    static BOOL CreateMiniDump(CONST EXCEPTION_POINTERS &stExceptionPointer, CONST TCHAR *pExceptionName = NULL);

    /// 创建 MINI DUMP 文件
    /// @param pExceptionName - 异常名，默认值=NULL
    /// @return TRUE=成功；FALSE=失败
    BOOL CreateMiniDump(CONST TCHAR *pExceptionName = NULL);
    
    /// 设置异常转换方法
    static VOID SetExceptionTranslateMethod(VOID);

    /// 恢复默认异常转换方法
    static VOID UndoDefaultExceptionTranslateMethod(VOID);

    /// 设置未捕获的异常过滤方法
    static VOID SetUnhandledExceptionFilterMethod(VOID);

    /// 恢复默认未捕获的异常过滤方法
    static VOID UndoDefaultUnhandledExceptionFilterMethod(VOID);

    /// 设置 new 操作符异常方法
    static VOID SetNewOperatorExceptionMethod(VOID);

    /// 恢复默认 new 操作符异常方法
    static VOID UndoDefaultNewOperatorExceptionMethod(VOID);

#if (_MSC_VER > 1200)           /// VC7.0+

    /// 设置纯虚函数调用异常方法
    static VOID SetPureCallExceptionMethod(VOID);

    /// 恢复默认纯虚函数调用异常方法
    static VOID UndoDefaultPureCallExceptionMethod(VOID);

    /// 设置无效参数异常方法
    static VOID SetInvalidParameterExceptionMethod(VOID);

    /// 恢复默认无效参数异常方法
    static VOID UndoDefaultInvalidParameterExceptionMethod(VOID);

    /// 显示 ABORT 消息
    static VOID ShowAbortMessage(VOID);

    /// 隐藏 ABORT 消息
    static VOID HideAbortMessage(VOID);

#endif

    /// 设置终止异常方法
    static VOID SetTerminateExceptionMethod(VOID);

    /// 恢复默认终止异常方法
    static VOID UndoDefaultTerminateExceptionMethod(VOID);

    /// 设置未知异常方法
    static VOID SetUnknownExceptionMethod(VOID);

    /// 恢复默认未知异常方法
    static VOID UndoDefaultUnknownExceptionMethod(VOID);

    /// 设置信号异常方法
    /// @param nSignal - 信号：SIGINT、SIGILL、SIGFPE、SIGSEGV、SIGTERM、SIGBREAK、SIGABRT、……
    static VOID SetSignalExceptionMethod(INT nSignal);

    /// 恢复默认信号异常方法
    /// @param nSignal - 信号：SIGINT、SIGILL、SIGFPE、SIGSEGV、SIGTERM、SIGBREAK、SIGABRT、……
    static VOID UndoDefaultSignalExceptionMethod(INT nSignal);

    /// 设置常用异常方法：
    ///                   SetExceptionTranslateMethod()
    ///                   SetUnhandledExceptionFilterMethod()
    ///                   SetNewOperatorExceptionMethod()
    ///                   SetPureCallExceptionMethod()（VC7.0+）
    ///                   SetInvalidParameterExceptionMethod()（VC7.0+）
    ///                   SetUnknownExceptionMethod()
    /// @param bSetSignal - TRUE=设置信号异常（SIGINT、SIGILL、SIGFPE、SIGSEGV、SIGTERM、SIGBREAK、SIGABRT）；FALSE=不设置信号异常（默认值）
    static VOID SetCommonExceptionMethod(BOOL bSetSignal = FALSE);

    /// 恢复默认常用异常方法：
    ///                   UndoDefaultExceptionTranslateMethod()
    ///                   UndoDefaultUnhandledExceptionFilterMethod()
    ///                   UndoDefaultNewOperatorExceptionMethod()
    ///                   UndoDefaultPureCallExceptionMethod()（VC7.0+）
    ///                   UndoDefaultInvalidParameterExceptionMethod()（VC7.0+）
    ///                   UndoDefaultUnknownExceptionMethod()
    /// @param bSetSignal - TRUE=设置信号异常（SIGINT、SIGILL、SIGFPE、SIGSEGV、SIGTERM、SIGBREAK、SIGABRT）；FALSE=不设置信号异常（默认值）
    static VOID UndoDefaultCommonExceptionMethod(BOOL bSetSignal = FALSE);

private:

    /// 设置默认值
    VOID SetDefault(VOID);

    /// 创建 MINI 文本临时栈
    /// @param stExceptionPointer - 异常指针
    static VOID CreateMiniTextTempStack(CONST EXCEPTION_POINTERS &stExceptionPointer);

    /// 取得 MINI 文本系统信息
    /// @param pMiniText - MINI 文本，String *，非 NULL
    static VOID GetMiniTextSystemInformation(VOID *pMiniText);

    /// 无异常取得 MINI 文本系统信息
    /// @param pMiniText - MINI 文本，String *，非 NULL
    static VOID GetMiniTextSystemInformationNoCatch(VOID *pMiniText);

    /// 取得 MINI 文本异常描述
    /// @param dwExceptionCode - 异常编号
    /// @return 异常描述
    static CONST TCHAR *GetMiniTextExceptionDescription(DWORD dwExceptionCode);

    /// 取得 MINI 文本寄存器信息
    /// @param stExceptionPointer - 异常指针
    /// @param pMiniText - MINI 文本，String *，非 NULL
    static VOID GetMiniTextRegisterInformation(CONST EXCEPTION_POINTERS &stExceptionPointer, VOID *pMiniText);

    /// 无异常取得 MINI 文本寄存器信息
    /// @param stExceptionPointer - 异常指针
    /// @param pMiniText - MINI 文本，String *，非 NULL
    static VOID GetMiniTextRegisterInformationNoCatch(CONST EXCEPTION_POINTERS &stExceptionPointer, VOID *pMiniText);

    /// 取得 MINI 文本模块信息
    /// @param pReturnedAddress - 返回地址，非 NULL
    /// @param strModuleName - 模块名，非 NULL
    /// @param ppModuleAddress - 模块地址，非 NULL
    /// @return TRUE=成功；FALSE=失败
    static BOOL GetMiniTextModuleInformation(PBYTE pReturnedAddress, PTCHAR strModuleName, PBYTE &ppModuleAddress);

    /// 取得 MINI 文本调用函数信息
    /// @param stExceptionPointer - 异常指针
    /// @param pMiniText - MINI 文本，String *，非 NULL
    static VOID GetMiniTextCallMethodInformation(CONST EXCEPTION_POINTERS &stExceptionPointer, VOID *pMiniText);

    /// 无异常取得 MINI 文本调用函数信息
    /// @param stExceptionPointer - 异常指针
    /// @param pMiniText - MINI 文本，String *，非 NULL
    static VOID GetMiniTextCallMethodInformationNoCatch(CONST EXCEPTION_POINTERS &stExceptionPointer, VOID *pMiniText);

    /// 取得 MINI 文本调用堆栈信息
    /// @param stExceptionPointer - 异常指针
    /// @param pMiniText - MINI 文本，String *，非 NULL
    static VOID GetMiniTextCallStackInformation(CONST EXCEPTION_POINTERS &stExceptionPointer, VOID *pMiniText);

    /// 无异常取得 MINI 文本调用堆栈信息
    /// @param stExceptionPointer - 异常指针
    /// @param pMiniText - MINI 文本，String *，非 NULL
    static VOID GetMiniTextCallStackInformationNoCatch(CONST EXCEPTION_POINTERS &stExceptionPointer, VOID *pMiniText);

    /// 取得 MINI 文本堆栈信息
    /// @param stExceptionPointer - 异常指针
    /// @param pMiniText - MINI 文本，String *，非 NULL
    static VOID GetMiniTextStackInformation(CONST EXCEPTION_POINTERS &stExceptionPointer, VOID *pMiniText);

    /// 无异常取得 MINI 文本堆栈信息
    /// @param stExceptionPointer - 异常指针
    /// @param pMiniText - MINI 文本，String *，非 NULL
    static VOID GetMiniTextStackInformationNoCatch(CONST EXCEPTION_POINTERS &stExceptionPointer, VOID *pMiniText);

    /// 创建 MINI 文本文件
    /// @param stExceptionPointer - 异常指针
    /// @param strFileName - 文件名，非 NULL
    /// @return TRUE=成功；FALSE=失败
    static BOOL CreateMiniTextFile(CONST EXCEPTION_POINTERS &stExceptionPointer, CONST TCHAR *strFileName);

    /// 创建 MINI DUMP 文件
    /// @param stExceptionPointer - 异常指针
    /// @param strFileName - 文件名，非 NULL
    /// @return TRUE=成功；FALSE=失败
    static BOOL CreateMiniDumpFile(CONST EXCEPTION_POINTERS &stExceptionPointer, CONST TCHAR *strFileName);

    /// 取得默认异常转换方法
    /// @return 默认异常转换方法
    static _se_translator_function &GetDefaultExceptionTranslateMethod(VOID);

    /// SEH 异常转换 C++ 异常
    /// @param dwExceptionCode - 异常编号
    /// @param pExceptionPointer - 异常指针，非 NULL
    static VOID __cdecl ExceptionTranslateSehToCppe(UINT dwExceptionCode, PEXCEPTION_POINTERS pExceptionPointer);

    /// 取得未捕获的异常过滤方法
    /// @return 默认未捕获的异常过滤方法
    static LPTOP_LEVEL_EXCEPTION_FILTER &GetUnhandledExceptionFilterMethod(VOID);

    /// 未捕获的异常过滤
    /// @param pExceptionPointer - 异常指针，非 NULL
    /// @return 异常值：EXCEPTION_EXECUTE_HANDLER、EXCEPTION_CONTINUE_SEARCH、EXCEPTION_CONTINUE_EXECUTION 之一
    static LONG WINAPI UnhandledExceptionFilter(PEXCEPTION_POINTERS pExceptionPointer);

    /// 取得 new 操作符异常方法
    /// @return 默认 new 操作符异常方法
    static _PNH &GetNewOperatorExceptionMethod(VOID);

    /// new 操作符异常
    /// @param uSize - 待分配大小，字节
    /// @return 实际分配的大小，字节
    static INT __cdecl NewOperatorException(size_t uSize);

#if (_MSC_VER > 1200)           /// VC7.0+

    /// 取得纯虚函数调用异常方法
    /// @return 默认纯虚函数调用异常方法
    static _purecall_handler &GetPureCallExceptionMethod(VOID);

    /// 纯虚函数调用异常
    static VOID __cdecl PureCallException(VOID);

    /// 取得无效参数异常方法
    /// @return 默认无效参数异常方法
    static _invalid_parameter_handler &GetInvalidParameterExceptionMethod(VOID);

    /// 无效参数异常
    /// @param pExpression - 异常
    /// @param pFunction - 函数名
    /// @param pFileName - 文件名
    /// @param uLine - 行号
    /// @param pReserved - 保留字
    static VOID __cdecl InvalidParameterException(PCWCHAR pExpression, 
        PCWCHAR pFunctionName, PCWCHAR pFileName, UINT uCodeLine, uintptr_t pReserved);

#endif

    /// 取得终止异常方法
    /// @return 默认终止异常方法
    static terminate_function &GetTerminateExceptionMethod(VOID);

    /// 终止异常
    static VOID __cdecl TerminateException(VOID);

    /// 取得未知异常方法
    /// @return 默认未知异常方法
    static unexpected_function &GetUnknownExceptionMethod(VOID);

    /// 未知异常
    static VOID __cdecl UnknownException(VOID);

    /// 信号异常
    /// @param nSignal - 信号：SIGINT、SIGILL、SIGFPE、SIGSEGV、SIGTERM、SIGBREAK、SIGABRT、……
    static VOID __cdecl SignalException(INT nSignal);
};


/////////////////////////////////////////////////////////////////////////////


#endif