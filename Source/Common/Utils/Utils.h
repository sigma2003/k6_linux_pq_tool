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
#define _GetArrayCount(tArray)                                              (sizeof(tArray) / sizeof(tArray[0]))
#define RELEASE_HANDLE(p) do{\
	if(INVALID_HANDLE_VALUE!=p)\
{\
	CloseHandle(p);\
	p = INVALID_HANDLE_VALUE;\
}\
}while(0)

#define FREE_HANDLE(p) do{\
	if(p)\
{\
	CloseHandle(p);\
	p = NULL;\
}\
}while(0)

#define SAFE_FREE(p) do{\
	if(p)\
{\
	free(p);\
	p = NULL;\
}\
}while(0)

#define SAFE_DELETE(p)  \
	do \
{\
	if (p != NULL) \
	{\
	delete p; \
	p=NULL;\
	}\
} while(0) 

#define SAFE_DELETE_ARRAY(p)  \
	do \
{\
	if (p != NULL) {\
	delete []p; \
	p=NULL;\
	}\
} while(0) 

#define KILL_TIMER(p) do{\
	if(p)\
{\
	KillTimer(p);\
	p = 0;\
}\
}while(0)

class Utils
{
public:
	static CString	GetModuleDir(BOOL bPostfix = TRUE);
	static DWORD	GetFileSize( LPCTSTR lpFileName);
	static LARGE_INTEGER GetFileSizeEx( LPCTSTR lpFileName);
	static BOOL		IsExistFile(LPCTSTR lpFile);
	static BOOL		IsProcessRunAsAdmin();
	static CString	ByteToString(LARGE_INTEGER liSize);
	static BOOL		DeleteFile(LPCTSTR lpFile);
	static void		RemoveSpecifiedFile(LPCTSTR lpszDirName, LPCTSTR lpszPostfix=_T("bat"));
	static BOOL		DeleteDirectory(LPCTSTR lpszDirName,BOOL bRmFolder = TRUE);

	static BOOL		EnumFilesInDir(LPCTSTR lpSrcPath,CStringArray& agFiles);

	static int		EnumKeys(LPCTSTR pSection,CStringArray* pKeys);
	static long		GetDigit(LPCTSTR lpszText);

	static CString	GetStrFileTitle(LPCTSTR lpFile,BOOL bPostfix = FALSE, BOOL bMakeUpper =FALSE);
	static CString	GetStrFilePath(LPCTSTR lpFile,BOOL bPostfix = TRUE,BOOL bMakeUpper =FALSE);

	static BOOL		LoadFileFromLocal(LPCTSTR pszFileName, LPBYTE &pBuf,DWORD &dwSize);
	static int		SplitStr(LPCTSTR lpszStr,CStringArray &agStrs,TCHAR chSeparate = _T(','));
    static CString  GetAbsolutePath(LPCTSTR lpszFilePath );
    static CString  GetModulePath();
    static BOOL     GetFilePathInfo(LPCTSTR lpszFile, CStringArray &agInfo);
    static BOOL     CreateDeepDirectory(LPCTSTR lpszDir);

    static void     GetVersionEnabled(int nModuleInfo, int& nVersion, int& nEnabled);
    static int      GetTuningModuleInfo(int nVersion, int nEnabled);

    static BOOL     CheckStringIsIntNumber(LPCTSTR strCheck);
    static BOOL     CheckValue(int value, int min, int max);

    static double   Round(double r);

    static void CharToTchar(const char * _char, TCHAR * _tchar);  
    static void TCharTochar(const TCHAR * tchar, char * _char);

    static CString SelectFolder();
    static int GetCurrentDateTime();

    static void GetConfigFile(TCHAR szPath[MAX_PATH]);
    static float GetFloatConfigValue(CString strSection, CString strKey, float fDefVal, TCHAR szPath[_MAX_PATH]);


     
private:
	Utils(void);
	virtual ~Utils(void);

};
HMODULE GetCurrentModule();
