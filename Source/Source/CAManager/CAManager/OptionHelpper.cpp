  /*
   * SPDX-FileCopyrightText: 2016-2022 Unisoc (Shanghai) Technologies Co., Ltd
   * SPDX-License-Identifier: LicenseRef-Unisoc-General-1.0
   *
   * Copyright 2016-2022 Unisoc (Shanghai) Technologies Co., Ltd.
   * Licensed under the Unisoc General Software License, version 1.0 (the License);
   * you may not use this file except in compliance with the License.
   * You may obtain a copy of the License at
   * https://www.unisoc.com/en_us/license/UNISOC_GENERAL_LICENSE_V1.0-EN_US
   * Software distributed under the License is distributed on an "AS IS" BASIS,
   * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
   * See the Unisoc General Software License, version 1.0 for more details.
   */
// OptionHelpper.cpp: implementation of the COptionHelpper class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "OptionHelpper.h"

COptionHelpper g_cOHObject;

#define DEFAULT_CHECK_BAUDRATE_TIMES 3
#define DEFAULT_MAX_LENGTH 0x3000
#define INVALID_OPTION_VALUE -1
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

#define GetCfgFile(_szCfgFile)													\
	_TCHAR _szCfgFile[MAX_PATH] = {0};											\
	_stprintf(_szCfgFile,_T("%s\\PQKernel.ini"),Utils::GetModuleDir( FALSE ));	\


COptionHelpper::COptionHelpper()
{
	m_strProduct = _T("");
}

COptionHelpper::~COptionHelpper()
{

}

float COptionHelpper::GetSettingsFloat(LPCTSTR lpAppName, LPCTSTR lpKeyName)
{
    float fDefValue = 0.0;
    TCHAR szBuf[_MAX_PATH] = {0};
    GetCfgFile(szConfigIniFile);
    GetPrivateProfileString(lpAppName, lpKeyName, _T(""), szBuf, _MAX_PATH, szConfigIniFile);
    if (CString(szBuf).IsEmpty())
        return fDefValue;

    return _wtof(szBuf);    
}

int COptionHelpper::GetSettingsInt(LPCTSTR lpAppName, LPCTSTR lpKeyName, int default /*= 3000*/)
{
    int nDefValue = 0;
    GetCfgFile(szConfigIniFile);
    nDefValue = GetPrivateProfileInt(lpAppName, lpKeyName, default, szConfigIniFile);    
    if(!m_strProduct.IsEmpty())
    {
        nDefValue = GetPrivateProfileInt(m_strProduct , lpKeyName, nDefValue, szConfigIniFile); 
    }

    return nDefValue;    
}

int COptionHelpper::GetTimeout( LPCTSTR lpszOperation )
{
	int nTimeout = 1000;
	GetCfgFile(szConfigIniFile);
	nTimeout = GetPrivateProfileInt( _T("Timeout") , lpszOperation, 3000, szConfigIniFile);    
	if(!m_strProduct.IsEmpty())
	{
		nTimeout = GetPrivateProfileInt( m_strProduct , lpszOperation, nTimeout, szConfigIniFile); 
	}
    
    return nTimeout;    
}


// Format of pSection
// "Key1 = data1\0Key2 = data2\0....Keyn = datan\0\0"
int COptionHelpper::EnumKeys(_TCHAR* pSection,CStringArray* pKeys)
{
    ASSERT(pSection != NULL);
    ASSERT(pKeys != NULL);
    
    int number = 0;
    while(1)
    {
        CString strLine = pSection;
        int nLen = strLine.GetLength();
        if(0 == nLen)
        {
            // All keys are read
            break;
        }
        
        int nIndex = strLine.Find('=');
        if(-1 == nIndex)
        {
            // Not a valid key
            continue;
        }
        CString strKey = strLine.Left(nIndex);
        strKey.TrimLeft();
        strKey.TrimRight();
        pKeys->Add(strKey);
        
        CString strData = strLine.Right(nLen - nIndex - 1);
        strData.TrimLeft();
        strData.TrimRight();
        pKeys->Add(strData);
        
        number++;
        
        pSection += nLen + 1;        
    }
    
    return number;
}

int COptionHelpper::GetLogFlag()
{
	GetCfgFile(szConfigIniFile);
    return GetPrivateProfileInt( _T("Log"), _T("Enable"), 0x0, szConfigIniFile); 
}

int COptionHelpper::GetPacketLength( _TCHAR* lpszFileType )
{
	GetCfgFile(szConfigIniFile);
	CString strSection = _T("Max Length");
	int nLen =  GetPrivateProfileInt( strSection, lpszFileType,DEFAULT_MAX_LENGTH, szConfigIniFile);
	return nLen;
}

int COptionHelpper::GetFittingNumber()
{
	GetCfgFile(szConfigIniFile);
	return GetPrivateProfileInt( _T("LUT"), _T("MaxFittingNumber"),0, szConfigIniFile);;
}

int COptionHelpper::GetRegrassionCnt()
{
    GetCfgFile(szConfigIniFile);
    return GetPrivateProfileInt( _T("ColorCali"), _T("RegrassionCnt"),0, szConfigIniFile);;
}

CString COptionHelpper::GetSettingsStr(LPCTSTR lpAppName, LPCTSTR lpKeyName)
{
    GetCfgFile(szConfigIniFile);
    TCHAR szBuf[_MAX_PATH] = {0};
    GetPrivateProfileString(lpAppName, lpKeyName, _T(""), szBuf, _MAX_PATH, szConfigIniFile);
    if(!m_strProduct.IsEmpty())
    {
        GetPrivateProfileString(m_strProduct , lpKeyName, _T(""), szBuf, _MAX_PATH, szConfigIniFile);
    }
    return CString(szBuf); 
}