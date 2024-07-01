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
#include "StdAfx.h"
#include "LogImp.h"
#include "OptionHelpper.h"
#define MAX_LOG_LEN             1024
extern COptionHelpper g_cOHObject;

CLogImp::CLogImp(void)
{
	m_pLogFile		= NULL;
}

CLogImp::~CLogImp(void)
{
	CloseLogFile();
}

BOOL CLogImp::OpenLogFile(LPSTR  lpSN)
{
	CloseLogFile();

	int nLogFlag = g_cOHObject.GetLogFlag();
	if(0 == nLogFlag)
	{
		m_pLogFile = NULL;
		return TRUE;
	}

	_TCHAR szLogFileName[ MAX_PATH ] = {0};
	_stprintf(szLogFileName,Utils::GetModuleDir(FALSE));

	_tcscat( szLogFileName, _T("\\Log"));
	CreateDirectory(szLogFileName,NULL);



	TCHAR Name[100];
	MultiByteToWideChar(CP_ACP, 0, lpSN, -1, Name, 100);


	SYSTEMTIME  currentTime ;
	GetLocalTime( &currentTime);
	_stprintf( szLogFileName, _T("%s\\CA_%s_%04d-%02d-%02d.log"), 
		szLogFileName,
		Name,
		currentTime.wYear,
		currentTime.wMonth,
		currentTime.wDay );

	m_pLogFile = _tfopen( szLogFileName, _T("a+") );  
	if( m_pLogFile != NULL )
	{
		GetModuleFileName(NULL, szLogFileName, MAX_PATH );
		_ftprintf( m_pLogFile, _T("===============================%s\n"), szLogFileName );   
		return TRUE;
	}
	return FALSE;
}

void   CLogImp::CloseLogFile()
{
	if( m_pLogFile != NULL )
	{
		fflush( m_pLogFile);
		fclose( m_pLogFile );
		m_pLogFile = NULL;
	} 
}
void CLogImp::LogOpr( LPCTSTR lpszOperation, BOOL bSuccess )
{
	if( m_pLogFile != NULL)
	{
		_TCHAR szLog[ MAX_LOG_LEN ] = {0};
		_tcscpy( szLog, lpszOperation );
		_tcscat( szLog, bSuccess ? _T(": Success.") : _T(": Fail.") );
		Log( szLog );
	}    
}
void   CLogImp::LogOprFmt( BOOL bSuccess,LPCTSTR lpszFmt, ... )
{
	if( m_pLogFile != NULL)
	{
		_TCHAR szLog[ MAX_LOG_LEN ] = {0};

		va_list  args;
		va_start(args, lpszFmt);
		_vsntprintf(szLog, sizeof(szLog), lpszFmt, args);
		va_end(args);

		LogOpr( szLog, bSuccess );
	}
}
void   CLogImp::Log( LPTSTR lpszLog, BOOL bAddTime/* = TRUE*/ )
{
	if( m_pLogFile != NULL )
	{
		if (bAddTime)
		{
			SYSTEMTIME  currentTime;
			GetLocalTime( &currentTime);
			_ftprintf( m_pLogFile, _T("%02d:%02d:%02d:%03d  %s\n"),  
				currentTime.wHour,
				currentTime.wMinute,
				currentTime.wSecond,
				currentTime.wMilliseconds,
				lpszLog );

		}
		else
		{
			_ftprintf( m_pLogFile, _T("%s"), lpszLog );

		}

		fflush(m_pLogFile);
	}

}
