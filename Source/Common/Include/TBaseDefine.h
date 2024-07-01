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
#ifndef _TBASEDEFINE_H_
#define _TBASEDEFINE_H_


/////////////////////////////////////////////////////////////////////////////


#include <WTypes.h>
#include <TChar.h>
#include <Windows.h>
#include "TDllDefine.h"


/////////////////////////////////////////////////////////////////////////////


#ifndef CONST

/// CONST 关键字
#define CONST                                                               const

#endif


#ifndef VOLATILE

/// VOLATILE 关键字
#define VOLATILE                                                            volatile

#endif


#ifndef overload

/// 重载关键字
#define overload

#endif


#ifndef override

/// 覆盖关键字
#define override                                                            virtual

#endif


#ifndef renew

/// 重写关键字
#define renew

#endif


#ifndef sealed

#if (_MSC_VER <= 1200)          /// VC6.0-

/// 密封关键字
#define sealed

#else                           /// VC7.0+

/// 密封关键字
#define sealed                                                              sealed

#endif

#endif


/////////////////////////////////////////////////////////////////////////////


/// BOOL 类型
typedef int                                                                 BOOL;

/// ASCII 字符类型
typedef char                                                                CHAR;

/// UNICODE 字符类型
typedef wchar_t                                                             WCHAR;


#ifdef UNICODE

/// 字符类型
typedef WCHAR                                                               TCHAR;

#else

/// 字符类型
typedef CHAR                                                                TCHAR;

#endif


/// ASCII 无符号字符类型
typedef unsigned char                                                       UCHAR;

/// UNICODE 无符号字符类型
typedef wchar_t                                                             UWCHAR;


#ifdef UNICODE

/// 无符号字符类型
typedef UWCHAR                                                              UTCHAR;

#else

/// 无符号字符类型
typedef UCHAR                                                               UTCHAR;

#endif


/// BYTE 类型
typedef unsigned char                                                       BYTE;

/// SHORT 类型
typedef short                                                               SHORT;

/// USHORT 类型
typedef unsigned short                                                      USHORT;

/// WORD 类型
typedef unsigned short                                                      WORD;

/// INT 类型
typedef int                                                                 INT;

/// UINT 类型
typedef unsigned int                                                        UINT;

/// LONG 类型
typedef long                                                                LONG;

/// ULONG 类型
typedef unsigned long                                                       ULONG;

/// DWORD 类型
typedef unsigned long                                                       DWORD;

/// LONGLONG 类型
typedef __int64                                                             LONGLONG;

/// INT64 类型
typedef signed __int64                                                      INT64;

/// ULONGLONG 类型
typedef unsigned __int64                                                    ULONGLONG;

/// UINT64 类型
typedef unsigned __int64                                                    UINT64;

/// FLOAT 类型
typedef float                                                               FLOAT;

/// DOUBLE 类型
typedef double                                                              DOUBLE;


#ifndef VOID

/// 空类型
typedef void                                                                VOID;

#endif


/////////////////////////////////////////////////////////////////////////////


/// BOOL 指针类型
typedef BOOL *                                                              PBOOL;

/// ASCII 字符指针类型
typedef CHAR *                                                              PCHAR;

/// UNICODE 字符指针类型
typedef WCHAR *                                                             PWCHAR;

/// 字符指针类型
typedef TCHAR *                                                             PTCHAR;

/// ASCII 无符号字符指针类型
typedef UCHAR *                                                             PUCHAR;

/// UNICODE 无符号字符指针类型
typedef UWCHAR *                                                            PUWCHAR;

/// 无符号字符指针类型
typedef UTCHAR *                                                            PUTCHAR;

/// BYTE 指针类型
typedef BYTE *                                                              PBYTE;

/// SHORT 指针类型
typedef SHORT *                                                             PSHORT;

/// USHORT 指针类型
typedef USHORT *                                                            PUSHORT;

/// WORD 指针类型
typedef WORD *                                                              PWORD;

/// INT 指针类型
typedef INT *                                                               PINT;

/// UINT 指针类型
typedef UINT *                                                              PUINT;

/// LONG 指针类型
typedef LONG *                                                              PLONG;

/// ULONG 指针类型
typedef ULONG *                                                             PULONG;

/// DWORD 指针类型
typedef DWORD *                                                             PDWORD;

/// LONGLONG 指针类型
typedef LONGLONG *                                                          PLONGLONG;

/// INT64 指针类型
typedef INT64 *                                                             PINT64;

/// ULONGLONG 指针类型
typedef ULONGLONG *                                                         PULONGLONG;

/// UINT64 指针类型
typedef UINT64 *                                                            PUINT64;

/// FLOAT 指针类型
typedef FLOAT *                                                             PFLOAT;

/// DOUBLE 指针类型
typedef DOUBLE *                                                            PDOUBLE;

/// 空指针类型
typedef VOID *                                                              PVOID;


/////////////////////////////////////////////////////////////////////////////


/// 双 BOOL 指针类型
typedef BOOL **                                                             PPBOOL;

/// 双 ASCII 字符指针类型
typedef CHAR **                                                             PPCHAR;

/// 双 UNICODE 字符指针类型
typedef WCHAR **                                                            PPWCHAR;

/// 双字符指针类型
typedef TCHAR **                                                            PPTCHAR;

/// 双 ASCII 无符号字符指针类型
typedef UCHAR **                                                            PPUCHAR;

/// 双 UNICODE 无符号字符指针类型
typedef UWCHAR **                                                           PPUWCHAR;

/// 双无符号字符指针类型
typedef UTCHAR **                                                           PPUTCHAR;

/// 双 BYTE 指针类型
typedef BYTE **                                                             PPBYTE;

/// 双 SHORT 指针类型
typedef SHORT **                                                            PPSHORT;

/// 双 USHORT 指针类型
typedef USHORT **                                                           PPUSHORT;

/// 双 WORD 指针类型
typedef WORD **                                                             PPWORD;

/// 双 INT 指针类型
typedef INT **                                                              PPINT;

/// 双 UINT 指针类型
typedef UINT **                                                             PPUINT;

/// 双 LONG 指针类型
typedef LONG **                                                             PPLONG;

/// 双 ULONG 指针类型
typedef ULONG **                                                            PPULONG;

/// 双 DWORD 指针类型
typedef DWORD **                                                            PPDWORD;

/// 双 LONGLONG 指针类型
typedef LONGLONG **                                                         PPLONGLONG;

///  INT64 指针类型
typedef INT64 **                                                            PPINT64;

/// 双 ULONGLONG 指针类型
typedef ULONGLONG **                                                        PPULONGLONG;

///  UINT64 指针类型
typedef UINT64 **                                                           PPUINT64;

/// 双 FLOAT 指针类型
typedef FLOAT **                                                            PPFLOAT;

/// 双 DOUBLE 指针类型
typedef DOUBLE **                                                           PPDOUBLE;

/// 双空指针类型
typedef VOID **                                                             PPVOID;


/////////////////////////////////////////////////////////////////////////////


/// 只读 BOOL 指针类型
typedef CONST BOOL *                                                        PCBOOL;

/// 只读 ASCII 字符指针类型
typedef CONST CHAR *                                                        PCCHAR;

/// 只读 UNICODE 字符指针类型
typedef CONST WCHAR *                                                       PCWCHAR;

/// 只读字符指针类型
typedef CONST TCHAR *                                                       PCTCHAR;

/// 只读 ASCII 无符号字符指针类型
typedef CONST UCHAR *                                                       PCUCHAR;

/// 只读 UNICODE 无符号字符指针类型
typedef CONST UWCHAR *                                                      PCUWCHAR;

/// 只读无符号字符指针类型
typedef CONST UTCHAR *                                                      PCUTCHAR;

/// 只读 BYTE 指针类型
typedef CONST BYTE *                                                        PCBYTE;

/// 只读 SHORT 指针类型
typedef CONST SHORT *                                                       PCSHORT;

/// 只读 USHORT 指针类型
typedef CONST USHORT *                                                      PCUSHORT;

/// 只读 WORD 指针类型
typedef CONST WORD *                                                        PCWORD;

/// 只读 INT 指针类型
typedef CONST INT *                                                         PCINT;

/// 只读 UINT 指针类型
typedef CONST UINT *                                                        PCUINT;

/// 只读 LONG 指针类型
typedef CONST LONG *                                                        PCLONG;

/// 只读 ULONG 指针类型
typedef CONST ULONG *                                                       PCULONG;

/// 只读 DWORD 指针类型
typedef CONST DWORD *                                                       PCDWORD;

/// 只读 LONGLONG 指针类型
typedef CONST LONGLONG *                                                    PCLONGLONG;

/// 只读 INT64 指针类型
typedef CONST INT64 *                                                       PCINT64;

/// 只读 ULONGLONG 指针类型
typedef CONST ULONGLONG *                                                   PCULONGLONG;

/// 只读 UINT64 指针类型
typedef CONST UINT64 *                                                      PCUINT64;

/// 只读 FLOAT 指针类型
typedef CONST FLOAT *                                                       PCFLOAT;

/// 只读 DOUBLE 指针类型
typedef CONST DOUBLE *                                                      PCDOUBLE;

/// 只读空指针类型
typedef CONST VOID *                                                        PCVOID;


/////////////////////////////////////////////////////////////////////////////


/// 双只读 BOOL 指针类型
typedef CONST BOOL * CONST                                                  PCCBOOL;

/// 双只读 ASCII 字符指针类型
typedef CONST CHAR * CONST                                                  PCCCHAR;

/// 双只读 UNICODE 字符指针类型
typedef CONST WCHAR * CONST                                                 PCCWCHAR;

/// 双只读字符指针类型
typedef CONST TCHAR * CONST                                                 PCCTCHAR;

/// 双只读 ASCII 无符号字符指针类型
typedef CONST UCHAR * CONST                                                 PCCUCHAR;

/// 双只读 UNICODE 无符号字符指针类型
typedef CONST UWCHAR * CONST                                                PCCUWCHAR;

/// 双只读无符号字符指针类型
typedef CONST UTCHAR * CONST                                                PCCUTCHAR;

/// 双只读 BYTE 指针类型
typedef CONST BYTE * CONST                                                  PCCBYTE;

/// 双只读 SHORT 指针类型
typedef CONST SHORT * CONST                                                 PCCSHORT;

/// 双只读 USHORT 指针类型
typedef CONST USHORT * CONST                                                PCCUSHORT;

/// 双只读 WORD 指针类型
typedef CONST WORD * CONST                                                  PCCWORD;

/// 双只读 INT 指针类型
typedef CONST INT * CONST                                                   PCCINT;

/// 双只读 UINT 指针类型
typedef CONST UINT * CONST                                                  PCCUINT;

/// 双只读 LONG 指针类型
typedef CONST LONG * CONST                                                  PCCLONG;

/// 双只读 ULONG 指针类型
typedef CONST ULONG * CONST                                                 PCCULONG;

/// 双只读 DWORD 指针类型
typedef CONST DWORD * CONST                                                 PCCDWORD;

/// 双只读 LONGLONG 指针类型
typedef CONST LONGLONG * CONST                                              PCCLONGLONG;

/// 只读 INT64 指针类型
typedef CONST INT64 * CONST                                                 PCCINT64;

/// 双只读 ULONGLONG 指针类型
typedef CONST ULONGLONG * CONST                                             PCCULONGLONG;

/// 只读 UINT64 指针类型
typedef CONST UINT64 * CONST                                                PCCUINT64;

/// 双只读 FLOAT 指针类型
typedef CONST FLOAT * CONST                                                 PCCFLOAT;

/// 双只读 DOUBLE 指针类型
typedef CONST DOUBLE * CONST                                                PCCDOUBLE;

/// 双只读空指针类型
typedef CONST VOID * CONST                                                  PCCVOID;


/////////////////////////////////////////////////////////////////////////////


/// 最小 BOOL
#define MIN_BOOL                                                            ((BOOL)0)

/// 最大 BOOL
#define MAX_BOOL                                                            ((BOOL)1)

/// 0 BOOL
#define ZERO_BOOL                                                           ((BOOL)0)


/////////////////////////////////////////////////////////////////////////////


/// 最小 UCHAR
#define MIN_UCHAR                                                           ((UCHAR)0)

/// 最大 UCHAR
#define MAX_UCHAR                                                           ((UCHAR)-1)

/// 0 UCHAR
#define ZERO_UCHAR                                                          ((UCHAR)0)

/// 最小 CHAR
#define MIN_CHAR                                                            ((CHAR)((MAX_UCHAR / 2) + 1))

/// 最大 CHAR
#define MAX_CHAR                                                            ((CHAR)(MAX_UCHAR / 2))

/// 0 CHAR
#define ZERO_CHAR                                                           ((CHAR)0)


/////////////////////////////////////////////////////////////////////////////


/// 最小 BYTE
#define MIN_BYTE                                                            MIN_UCHAR

/// 最大 BYTE
#define MAX_BYTE                                                            MAX_UCHAR

/// 0 BYTE
#define ZERO_BYTE                                                           ((BYTE)0)


/////////////////////////////////////////////////////////////////////////////


/// 最小 USHORT
#define MIN_USHORT                                                          ((USHORT)0)

/// 最大 USHORT
#define MAX_USHORT                                                          ((USHORT)-1)

/// 0 USHORT
#define ZERO_USHORT                                                         ((USHORT)0)

/// 最小 SHORT
#define MIN_SHORT                                                           ((SHORT)((MAX_USHORT / 2) + 1))

/// 最大 SHORT
#define MAX_SHORT                                                           ((SHORT)(MAX_USHORT / 2))

/// 0 SHORT
#define ZERO_SHORT                                                          ((SHORT)0)


/////////////////////////////////////////////////////////////////////////////


/// 最小 WORD
#define MIN_WORD                                                            MIN_USHORT

/// 最大 WORD
#define MAX_WORD                                                            MAX_USHORT

/// 0 WORD
#define ZERO_WORD                                                           ((WORD)0)


/////////////////////////////////////////////////////////////////////////////


/// 最小 UINT
#define MIN_UINT                                                            ((UINT)0)

/// 最大 UINT
#define MAX_UINT                                                            ((UINT)-1)

/// 0 UINT
#define ZERO_UINT                                                           ((UINT)0)

/// 最小 INT
#define MIN_INT                                                             ((INT)((MAX_UINT / 2) + 1))

/// 最大 INT
#define MAX_INT                                                             ((INT)(MAX_UINT / 2))

/// 0 INT
#define ZERO_INT                                                            ((INT)0)


/////////////////////////////////////////////////////////////////////////////


/// 最小 ULONG
#define MIN_ULONG                                                           ((ULONG)0)

/// 最大 ULONG
#define MAX_ULONG                                                           ((ULONG)-1)

/// 0 ULONG
#define ZERO_ULONG                                                          ((ULONG)0)

/// 最小 LONG
#define MIN_LONG                                                            ((LONG)((MAX_ULONG / 2) + 1))

/// 最大 LONG
#define MAX_LONG                                                            ((LONG)(MAX_ULONG / 2))

/// 0 LONG
#define ZERO_LONG                                                           ((LONG)0)


/////////////////////////////////////////////////////////////////////////////


/// 最小 DWORD
#define MIN_DWORD                                                           MIN_ULONG

/// 最大 DWORD
#define MAX_DWORD                                                           MAX_ULONG

/// 0 DWORD
#define ZERO_DWORD                                                          ((DWORD)0)


/////////////////////////////////////////////////////////////////////////////


/// 最小 ULONGLONG
#define MIN_ULONGLONG                                                       ((ULONGLONG)0)

/// 最大 ULONGLONG
#define MAX_ULONGLONG                                                       ((ULONGLONG)-1)

/// 0 ULONGLONG
#define ZERO_ULONGLONG                                                      ((ULONGLONG)0)

/// 最小 LONGLONG
#define MIN_LONGLONG                                                        ((LONGLONG)((MAX_ULONGLONG / 2) + 1))

/// 最大 LONGLONG
#define MAX_LONGLONG                                                        ((LONGLONG)(MAX_ULONGLONG / 2))

/// 0 LONGLONG
#define ZERO_LONGLONG                                                       ((LONGLONG)0)


/////////////////////////////////////////////////////////////////////////////


/// 最小 UINT64
#define MIN_UINT64                                                          ((UINT64)0)

/// 最大 UINT64
#define MAX_UINT64                                                          ((UINT64)-1)

/// 0 UINT64
#define ZERO_UINT64                                                         ((UINT64)0)

/// 最小 INT64
#define MIN_INT64                                                           ((INT64)((MAX_UINT64 / 2) + 1))

/// 最大 INT64
#define MAX_INT64                                                           ((INT64)(MAX_UINT64 / 2))

/// 0 INT64
#define ZERO_INT64                                                          ((INT64)0)


/////////////////////////////////////////////////////////////////////////////


/// 最小 UFLOAT
#define MIN_UFLOAT                                                          ((FLOAT)0.0)

/// 最大 UFLOAT
#define MAX_UFLOAT                                                          ((FLOAT)+3.40282e+38)

/// 0 UFLOAT
#define ZERO_UFLOAT                                                         ((FLOAT)0.0)

/// 最小 FLOAT
#define MIN_FLOAT                                                           ((FLOAT)-3.40282e+38)

/// 最大 FLOAT
#define MAX_FLOAT                                                           MAX_UFLOAT

/// 0 FLOAT
#define ZERO_FLOAT                                                          ((FLOAT)0.0)

/// 大于 0 的最小 FLOAT
#define EPSILON_FLOAT                                                       (1.4013e-45)

/// 最大以 10 为底的 FLOAT 指数
#define MAX_FLOAT_EXPONENT_10                                               38

/// 最大以 e 为底的 FLOAT 指数
#define MAX_FLOAT_EXPONENT_E                                                88

/// 最小 FLOAT 精度位
#define MIN_FLOAT_DIGITS                                                    0

/// 最大 FLOAT 精度位
#define MAX_FLOAT_DIGITS                                                    7

/// 默认 FLOAT 精度位
#define DEFAULT_FLOAT_DIGITS                                                2

/// 无效 FLOAT 精度位
#define INVALID_FLOAT_DIGITS                                                -1


/////////////////////////////////////////////////////////////////////////////


/// 最小 UDOUBLE
#define MIN_UDOUBLE                                                         ((DOUBLE)0.0)

/// 最大 UDOUBLE
#define MAX_UDOUBLE                                                         (+1.79769e+308)

/// 0 UDOUBLE
#define ZERO_UDOUBLE                                                        ((DOUBLE)0.0)

/// 最小 DOUBLE
#define MIN_DOUBLE                                                          (-1.79769e+308)

/// 最大 DOUBLE
#define MAX_DOUBLE                                                          MAX_UDOUBLE

/// 0 DOUBLE
#define ZERO_DOUBLE                                                         ((DOUBLE)0.0)

/// 大于 0 的最小 DOUBLE
#define EPSILON_DOUBLE                                                      (4.94066e-324)

/// 最大以 10 为底的 DOUBLE 指数
#define MAX_DOUBLE_EXPONENT_10                                              308

/// 最大以 e 为底的 DOUBLE 指数
#define MAX_DOUBLE_EXPONENT_E                                               709

/// 最小 DOUBLE 精度位
#define MIN_DOUBLE_DIGITS                                                   0

/// 最大 DOUBLE 精度位
#define MAX_DOUBLE_DIGITS                                                   15

/// 默认 DOUBLE 精度位
#define DEFAULT_DOUBLE_DIGITS                                               2

/// 无效 DOUBLE 精度位
#define INVALID_DOUBLE_DIGITS                                              -1


/////////////////////////////////////////////////////////////////////////////


/// 空标志
#define EMPTY_FLAG

/// ASCII 字符串标志
#define ASCII_FLAG                                                          ""

/// UNICODE 字符串标志
#define UNICODE_FLAG                                                        L


/////////////////////////////////////////////////////////////////////////////


/// 空字符
#define EMPTY_CHAR                                                          '\0'

/// 空 ASCII 字符串
#define EMPTY_ASCII                                                         ""

/// 空 UNICODE 字符串
#define EMPTY_UNICODE                                                       L""

/// 空字符串
#define EMPTY_STRING                                                        _T("")

/// 空字符串长度：字节或字
#define EMPTY_STRING_LENGTH                                                 0


/////////////////////////////////////////////////////////////////////////////

/// 空格字符
#define SPACE_CHAR                                                          ' '

/// 空格 ASCII 字符串
#define SPACE_ASCII                                                         " "

/// 空格 UNICODE 字符串
#define SPACE_UNICODE                                                       L" "

/// 空格字符串
#define SPACE_STRING                                                        _T(" ")

/// 空格字符串长度：字节或字
#define SPACE_STRING_LENGTH                                                 1


/////////////////////////////////////////////////////////////////////////////


/// 转义空格 ASCII 字符串
#define TRANSFERRED_MEANING_SPACE_ASCII                                     "\ "

/// 转义空格 UNICODE 字符串
#define TRANSFERRED_MEANING_SPACE_UNICODE                                   L"\ "

/// 转义空格字符串
#define TRANSFERRED_MEANING_SPACE_STRING                                    _T("\ ")

/// 转义空格字符串长度：字节或字
#define TRANSFERRED_MEANING_SPACE_STRING_LENGTH                             2


/////////////////////////////////////////////////////////////////////////////


/// 跳格字符
#define TAB_CHAR                                                            '\t'

/// 跳格 ASCII 字符串
#define TAB_ASCII                                                           "\t"

/// 跳格 UNICODE 字符串
#define TAB_UNICODE                                                         L"\t"

/// 跳格字符串
#define TAB_STRING                                                          _T("\t")

/// 跳格字符串长度：字节或字
#define TAB_STRING_LENGTH                                                   1


/////////////////////////////////////////////////////////////////////////////


/// 转义跳格 ASCII 字符串
#define TRANSFERRED_TAB_ASCII                                               "\\t"

/// 转义跳格 UNICODE 字符串
#define TRANSFERRED_TAB_UNICODE                                             L"\\t"

/// 转义跳格字符串
#define TRANSFERRED_TAB_STRING                                              _T("\\t")

/// 转义跳格字符串长度：字节或字
#define TRANSFERRED_TAB_STRING_LENGTH                                       2


/////////////////////////////////////////////////////////////////////////////


/// 默认去首尾 ASCII 字符串
#define DEFAULT_TRIM_ASCII                                                  "\t \r\n"

/// 默认去首尾 UNICODE 字符串
#define DEFAULT_TRIM_UNICODE                                                L"\t \r\n"

/// 默认去首尾字符串
#define DEFAULT_TRIM_STRING                                                 _T("\t \r\n")

/// 默认去首尾字符串长度：字节或字
#define DEFAULT_TRIM_STRING_LENGTH                                          4


/////////////////////////////////////////////////////////////////////////////


/// 默认去数字首尾 ASCII 字符串
#define DEFAULT_TRIM_NUMBER_ASCII                                           "\t ,;\r\n"

/// 默认去数字首尾 UNICODE 字符串
#define DEFAULT_TRIM_NUMBER_UNICODE                                         L"\t ,;\r\n"

/// 默认去数字首尾字符串
#define DEFAULT_TRIM_NUMBER_STRING                                          _T("\t ,;\r\n")

/// 默认去数字首尾字符串长度：字节或字
#define DEFAULT_TRIM_NUMBER_STRING_LENGTH                                   6


/////////////////////////////////////////////////////////////////////////////


/// 回车字符
#define RETURN_CHAR                                                         '\r'

/// 回车 ASCII 字符串
#define RETURN_ASCII                                                        "\r"

/// 回车 UNICODE 字符串
#define RETURN_UNICODE                                                      L"\r"

/// 回车字符串
#define RETURN_STRING                                                       _T("\r")

/// 回车字符串长度：字节或字
#define RETURN_STRING_LENGTH                                                1


/////////////////////////////////////////////////////////////////////////////


/// 转义回车 ASCII 字符串
#define TRANSFERRED_MEANING_RETURN_ASCII                                    "\\r"

/// 转义回车 UNICODE 字符串
#define TRANSFERRED_MEANING_RETURN_UNICODE                                  L"\\r"

/// 转义回车字符串
#define TRANSFERRED_MEANING_RETURN_STRING                                   _T("\\r")

/// 转义回车字符串长度：字节或字
#define TRANSFERRED_MEANING_RETURN_STRING_LENGTH                            2


/////////////////////////////////////////////////////////////////////////////


/// 换行字符
#define LINE_CHAR                                                           '\n'

/// 换行 ASCII 字符串
#define LINE_ASCII                                                          "\n"

/// 换行 UNICODE 字符串
#define LINE_UNICODE                                                        L"\n"

/// 换行字符串
#define LINE_STRING                                                         _T("\n")

/// 换行字符串长度：字节或字
#define LINE_STRING_LENGTH                                                  1


/////////////////////////////////////////////////////////////////////////////


/// 转义换行 ASCII 字符串
#define TRANSFERRED_MEANING_LINE_ASCII                                      "\\n"

/// 转义换行 UNICODE 字符串
#define TRANSFERRED_MEANING_LINE_UNICODE                                    L"\\n"

/// 转义换行字符串
#define TRANSFERRED_MEANING_LINE_STRING                                     _T("\\n")

/// 转义换行字符串长度：字节或字
#define TRANSFERRED_MEANING_LINE_STRING_LENGTH                              2


/////////////////////////////////////////////////////////////////////////////


/// 回车换行 ASCII 字符串
#define RETURN_LINE_ASCII                                                   "\r\n"

/// 回车换行 UNICODE 字符串
#define RETURN_LINE_UNICODE                                                 L"\r\n"

/// 回车换行字符串
#define RETURN_LINE_STRING                                                  _T("\r\n")

/// 回车换行字符串长度：字节或字
#define RETURN_LINE_STRING_LENGTH                                           2


/////////////////////////////////////////////////////////////////////////////


/// 转义回车换行 ASCII 字符串
#define TRANSFERRED_MEANING_RETURN_LINE_ASCII                               "\\r\\n"

/// 转义回车换行 UNICODE 字符串
#define TRANSFERRED_MEANING_RETURN_LINE_UNICODE                             L"\\r\\n"

/// 转义回车换行字符串
#define TRANSFERRED_MEANING_RETURN_LINE_STRING                              _T("\\r\\n")

/// 转义回车换行字符串长度：字节或字
#define TRANSFERRED_MEANING_RETURN_LINE_STRING_LENGTH                       4


/////////////////////////////////////////////////////////////////////////////


/// 路径字符
#define PATH_CHAR                                                           '\\'

/// 路径 ASCII 字符串
#define PATH_ASCII                                                          "\\"

/// 路径 UNICODE 字符串
#define PATH_UNICODE                                                        L"\\"

/// 路径字符串
#define PATH_STRING                                                         _T("\\")

/// 路径字符串长度：字节或字
#define PATH_STRING_LENGTH                                                  1


/////////////////////////////////////////////////////////////////////////////


/// 正号字符
#define PLUS_CHAR                                                           '+'

/// 正号 ASCII 字符串
#define PLUS_ASCII                                                          "+"

/// 正号 UNICODE 字符串
#define PLUS_UNICODE                                                        L"+"

/// 正号字符串
#define PLUS_STRING                                                         _T("+")

/// 正号字符串长度：字节或字
#define PLUS_STRING_LENGTH                                                  1


/////////////////////////////////////////////////////////////////////////////


/// 负号字符
#define MINUS_CHAR                                                          '-'

/// 负号 ASCII 字符串
#define MINUS_ASCII                                                         "-"

/// 负号 UNICODE 字符串
#define MINUS_UNICODE                                                       L"-"

/// 负号字符串
#define MINUS_STRING                                                        _T("-")

/// 负号字符串长度：字节或字
#define MINUS_STRING_LENGTH                                                 1


/////////////////////////////////////////////////////////////////////////////


/// 十六进制标志 ASCII 字符串
#define HEX_FLAG_ASCII                                                      "0x"

/// 十六进制标志 UNICODE 字符串
#define HEX_FLAG_UNICODE                                                    L"0x"

/// 十六进制标志字符串
#define HEX_FLAG_STRING                                                     _T("0x")

/// 十六进制标志字符串长度：字节或字
#define HEX_FLAG_STRING_LENGTH                                              2

/// 十六进制单个字节字符串长度：字节或字
#define HEX_ONE_BYTE_STRING_LENGTH                                          2


/////////////////////////////////////////////////////////////////////////////


/// 转换 ASCII 字符串
/// @param tValue - 值
#define _ToAscii(tValue)                                                    #tValue

/// 转换 UNICODE 字符串
/// @param tValue - 值
#define _ToUnicode(tValue)                                                  L#tValue

/// 转换字符串
/// @param tValue - 值
#define _ToString(tValue)                                                   _T(#tValue)


/////////////////////////////////////////////////////////////////////////////


#ifdef UNICODE

/// 内存比较
#define _MemoryCompare                                                      wmemcmp

/// 内存拷贝
#define _MemoryCopy                                                         wmemcpy

/// 内存设置
#define _MemorySet                                                          wmemset

/// 内存置为 0
/// @param pDestination - 目标指针，非 NULL
/// @param nLength - 长度，字
#define _ZeroMemory(pDestination, nLength)                                  wmemset((pDestination), 0, (nLength))

/// 字符串标志
#define STRING_FLAG                                                         UNICODE_FLAG

/// 字符串长度
#define _StringLength                                                       wcslen

/// 字符串比较
#define _StringCompare                                                      wcscmp

/// 字符串比较
#define _StringNCompare                                                     wcsncmp

/// 字符串查找
#define _StringFind                                                         wcsstr

/// 字符串拷贝
#define _StringCopy                                                         wcscpy

/// 字符串拷贝
#define _StringNCopy                                                        wcsncpy

/// 字符串输入
#define _StringScanf                                                        swscanf

/// 字符串输出
#define _StringPrintf                                                       swprintf

/// 字符串输出
#define _VStringPrintf                                                      vswprintf

#else

/// 内存比较
#define _MemoryCompare                                                      memcmp

/// 内存拷贝
#define _MemoryCopy                                                         memcpy

/// 内存设置
#define _MemorySet                                                          memset

/// 内存置为 0
#define _ZeroMemory                                                         ZeroMemory

/// 字符串标志
#define STRING_FLAG                                                         ASCII_FLAG

/// 字符串长度
#define _StringLength                                                       strlen

/// 字符串比较
#define _StringCompare                                                      strcmp

/// 字符串比较
#define _StringNCompare                                                     strncmp

/// 字符串查找
#define _StringFind                                                         strstr

/// 字符串拷贝
#define _StringCopy                                                         strcpy

/// 字符串拷贝
#define _StringNCopy                                                        strncpy

/// 字符串输入
#define _StringScanf                                                        sscanf

/// 字符串输出
#define _StringPrintf                                                       sprintf

/// 字符串输出
#define _VStringPrintf                                                      vsprintf

#endif


/////////////////////////////////////////////////////////////////////////////


/// 默认小数精度偏移量
#define DEFAULT_DECIMAL_DIGITS_OFFSET                                       0.00001


/// 整数相等比较
/// @param nValue1 - 值 1
/// @param nValue2 - 值 2
#define _EqualInteger(nValue1, nValue2)                                     \
    ((nValue1) == (nValue2))


/// 小数相等比较
/// @param nValue1 - 值 1
/// @param nValue2 - 值 2
#define _EqualDecimal(nValue1, nValue2)                                     \
    (((nValue1) == (nValue2))                                               \
        || (((nValue1) >= ((nValue2) - DEFAULT_DECIMAL_DIGITS_OFFSET))      \
            && ((nValue1) <= ((nValue2) + DEFAULT_DECIMAL_DIGITS_OFFSET))))


/// 数值区间比较
/// @param nValue - 值
/// @param nValue1 - 区间值 1
/// @param nValue2 - 区间值 2
#define _InnerNumber(nValue, nValue1, nValue2)                              \
    (((nValue) >= min((nValue1), (nValue2)))                                \
        && ((nValue) <= max((nValue1), (nValue2))))


/// 整数交换
/// @param nValue1 - 值 1
/// @param nValue2 - 值 2
#define _ChangeInteger(nValue1, nValue2)                                    \
    {                                                                       \
        (nValue1) ^= (nValue2);                                             \
        (nValue2) ^= (nValue1);                                             \
        (nValue1) ^= (nValue2);                                             \
    }


/// 检查整数最小值、最大值
/// @param nMinValue - 最小值
/// @param nMaxValue - 最大值
#define _CheckIntegerMinMax(nMinValue, nMaxValue)                           \
    if ((nMinValue) > (nMaxValue))                                          \
    {                                                                       \
        _ChangeInteger(nMinValue, nMaxValue);                               \
    }


/// 值交换
/// @param tValueType - 值类型
/// @param nValue1 - 值 1
/// @param nValue2 - 值 2
#define _ChangeValue(tValueType, nValue1, nValue2)                          \
    {                                                                       \
        tValueType nTemp = nValue1;                                         \
        nValue1 = nValue2;                                                  \
        nValue2 = nTemp;                                                    \
    }


/// 检查浮点数数最小值、最大值
/// @param nMinValue - 最小值
/// @param nMaxValue - 最大值
#define _CheckFloatMinMax(nMinValue, nMaxValue)                             \
    if ((nMinValue) > (nMaxValue))                                          \
    {                                                                       \
        _ChangeValue(FLOAT, nMinValue, nMaxValue);                          \
    }


/// 检查双精度浮点数最小值、最大值
/// @param nMinValue - 最小值
/// @param nMaxValue - 最大值
#define _CheckDoubleMinMax(nMinValue, nMaxValue)                            \
    if ((nMinValue) > (nMaxValue))                                          \
    {                                                                       \
        _ChangeValue(DOUBLE, nMinValue, nMaxValue);                         \
    }


/// 检查小数最小值、最大值
/// @param nMinValue - 最小值
/// @param nMaxValue - 最大值
#define _CheckDecimalMinMax(nMinValue, nMaxValue)                           \
    _CheckDoubleMinMax(nMinValue, nMaxValue);


/// 检查范围：遇小取小，遇大取大
/// @param nValue - 值
/// @param nMinValue - 最小值
/// @param nMaxValue - 最大值
#define _CheckRange(nValue, nMinValue, nMaxValue)                           \
    if ((nMinValue) > (nMaxValue))                                          \
    {                                                                       \
        if ((nValue) > (nMinValue))                                         \
        {                                                                   \
            nValue = nMinValue;                                             \
        }                                                                   \
        else if ((nValue) < (nMaxValue))                                    \
        {                                                                   \
            nValue = nMaxValue;                                             \
        }                                                                   \
    }                                                                       \
    else                                                                    \
    {                                                                       \
        if ((nValue) > (nMaxValue))                                         \
        {                                                                   \
            nValue = nMaxValue;                                             \
        }                                                                   \
        else if ((nValue) < (nMinValue))                                    \
        {                                                                   \
            nValue = nMinValue;                                             \
        }                                                                   \
    }


/////////////////////////////////////////////////////////////////////////////


/// 低整除
/// @param nDividend - 被除数
/// @param nDivisor - 除数，不能为 0
#define _FloorDivisibility(nDividend, nDivisor)                             \
    ((nDividend) / (nDivisor))


/// 高整除
/// @param nDividend - 被除数
/// @param nDivisor - 除数，不能为 0
#define _CeilDivisibility(nDividend, nDivisor)                              \
    ((nDividend) / (nDivisor) + ((((nDividend) % (nDivisor)) > 0) ? 1 : 0))


/////////////////////////////////////////////////////////////////////////////


/// 默认无效比特位
#define DEFAULT_INVALID_BIT                                                 -1

/// 根据字节数取得比特位
/// @param uBytes - 字节数
#define _GetBitByByte(uBytes)                                               (uBytes * 8 - 1)

/// 根据类型取得比特位
/// @param tType - 类型
#define _GetBitByType(tType)                                                (sizeof(tType) * 8 - 1)

/// 取得数组数量
/// @param tArray - 数组
#define _GetArrayCount(tArray)                                              (sizeof(tArray) / sizeof(tArray[0]))


/////////////////////////////////////////////////////////////////////////////


#ifndef RGB

/// RGB
/// @param r - R 分量
/// @param g - G 分量
/// @param b - B 分量
#define RGB(r, g, b)                                                        ((DWORD)(((BYTE)(r)|((WORD)((BYTE)(g))<<8))|(((DWORD)(BYTE)(b))<<16)))

#endif


/// 默认黑色
#define DEFAULT_BLACK_COLOR                                                 RGB(0, 0, 0)

/// 默认白色
#define DEFAULT_WHITE_COLOR                                                 RGB(255, 255, 255)

/// 默认红色
#define DEFAULT_RED_COLOR                                                   RGB(255, 0, 0)

/// 默认绿色
#define DEFAULT_GREEN_COLOR                                                 RGB(0, 255, 0)

/// 默认紫色
#define DEFAULT_PURPLE_COLOR                                                RGB(255, 0, 255)

/// 默认蓝色
#define DEFAULT_BLUE_COLOR                                                  RGB(0, 0, 255)

/// 默认背景色
#define DEFAULT_BACKGROUND_COLOR                                            RGB(192, 192, 192)

/// 默认无效颜色
#define DEFAULT_INVALID_COLOR                                               DEFAULT_BLACK_COLOR

/// 默认透明度
#define DEFAULT_TRANSPARENT                                                 255


/////////////////////////////////////////////////////////////////////////////


/// 默认无效坐标：像素
#define DEFAULT_INVALID_POS                                                 MIN_INT


/////////////////////////////////////////////////////////////////////////////


/// 最小月值
#define MIN_MONTH_VALUE                                                     1

/// 最大月值
#define MAX_MONTH_VALUE                                                     12

/// 最小日值
#define MIN_DAY_VALUE                                                       1

/// 最大日值
#define MAX_DAY_VALUE                                                       31

/// 最小时值
#define MIN_HOUR_VALUE                                                      0

/// 最大时值
#define MAX_HOUR_VALUE                                                      23

/// 最小分值
#define MIN_MINUTE_VALUE                                                    0

/// 最大分值
#define MAX_MINUTE_VALUE                                                    59

/// 最小秒值
#define MIN_SECOND_VALUE                                                    0

/// 最大秒值
#define MAX_SECOND_VALUE                                                    59

/// 最小毫秒值
#define MIN_MILLISECOND_VALUE                                               0

/// 最大毫秒值
#define MAX_MILLISECOND_VALUE                                               999


/////////////////////////////////////////////////////////////////////////////


/// 默认日期格式
#define DEFAULT_DATE_FORMAT                                                 _T("yyyy-MM-dd")

/// 默认时间格式
#define DEFAULT_TIME_FORMAT                                                 _T("HH:mm:ss")

/// 默认毫秒格式
#define DEFAULT_MILLISECOND_FORMAT                                          _T("fff")

/// 默认日期时间格式
#define DEFAULT_DATE_TIME_FORMAT                                            _T("yyyy-MM-dd HH:mm:ss")

/// 默认短时间戳格式
#define DEFAULT_SHORT_TIME_STAMP_FORMAT                                     _T("HH:mm:ss.fff")

/// 默认长时间戳格式
#define DEFAULT_LONG_TIME_STAMP_FORMAT                                      _T("yyyy-MM-dd HH:mm:ss.fff")


/////////////////////////////////////////////////////////////////////////////


/// 默认日期值格式
#define DEFAULT_DATE_VALUE_FORMAT                                           _T("%d-%d-%d")

/// 默认时间值格式
#define DEFAULT_TIME_VALUE_FORMAT                                           _T("%d:%d:%d")

/// 默认日期时间值格式
#define DEFAULT_DATE_TIME_VALUE_FORMAT                                      _T("%d-%d-%d %d:%d:%d")

/// 默认短时间戳值格式
#define DEFAULT_SHORT_TIME_STAMP_VALUE_FORMAT                               _T("%d:%d:%d.%d")

/// 默认长时间戳值格式
#define DEFAULT_LONG_TIME_STAMP_VALUE_FORMAT                                _T("%d-%d-%d %d:%d:%d.%d")


/////////////////////////////////////////////////////////////////////////////


/// 默认日期字符串格式
#define DEFAULT_DATE_STRING_FORMAT                                          _T("%04d-%02d-%02d")

/// 默认时间字符串格式
#define DEFAULT_TIME_STRING_FORMAT                                          _T("%02d:%02d:%02d")

/// 默认日期时间字符串格式
#define DEFAULT_DATE_TIME_STRING_FORMAT                                     _T("%04d-%02d-%02d %02d:%02d:%02d")

/// 默认短时间戳字符串格式
#define DEFAULT_SHORT_TIME_STAMP_STRING_FORMAT                              _T("%02d:%02d:%02d.%03d")

/// 默认长时间戳字符串格式
#define DEFAULT_LONG_TIME_STAMP_STRING_FORMAT                               _T("%04d-%02d-%02d %02d:%02d:%02d.%03d")


/////////////////////////////////////////////////////////////////////////////


/// 指针类型：非线程安全
typedef struct TPointer sealed
{
public:

    /// 地址
    PVOID pAddress;

    /// 长度：字节
    UINT uLength;


    /// 构造函数
    /// @param lpAddress - 地址，非 NULL
    /// @param nLength - 长度，字节
    TPointer(PVOID lpAddress, UINT nLength)
        : pAddress(lpAddress)
        , uLength(lpAddress ? nLength : 0)
    {
        ///
    }


    /// 构造函数
    TPointer(VOID)
        : pAddress(NULL)
        , uLength(0)
    {
        ///
    }
}*TPointerPtr;


/////////////////////////////////////////////////////////////////////////////


/// 保留值类型
typedef union TReserved
{
#ifdef WIN64

    /// 整数保留值
    typedef LONGLONG TR_INT;

    /// 小数保留值
    typedef DOUBLE TR_DECIMAL;

#else

    /// 整数保留值
    typedef INT TR_INT;

    /// 小数保留值
    typedef FLOAT TR_DECIMAL;

#endif

    /// 整数保留值
    TR_INT nValue;

    /// 小数保留值
    TR_DECIMAL dValue;

    /// 指针保留值
    PVOID pValue;
}*TReservedPtr;


/////////////////////////////////////////////////////////////////////////////


/// 删除对象
/// @param pObject - 对象指针
#define _DeleteObject(pObject)                                              \
    if (pObject)                                                            \
    {                                                                       \
        delete pObject;                                                     \
        pObject = NULL;                                                     \
    }


/// 删除对象数组
/// @param pObjectArray - 对象数组指针
#define _DeleteObjectArray(pObjectArray)                                    \
    if (pObjectArray)                                                       \
    {                                                                       \
        delete []pObjectArray;                                              \
        pObjectArray = NULL;                                                \
    }


/////////////////////////////////////////////////////////////////////////////


#endif