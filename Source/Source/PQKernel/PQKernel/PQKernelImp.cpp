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
#include "PQKernelImp.h"
#include "OptionHelpper.h"

extern COptionHelpper g_cOHObject;

CPQKernelImp::CPQKernelImp(void)//:m_cGammaOpr(&m_cDutOpr)
{
    m_pCA                = NULL;
    //m_pfUIInterface        = NULL;
    m_bStopOpr            = FALSE;
    m_bCAInitOK            = FALSE;
}

CPQKernelImp::~CPQKernelImp(void)
{
    if (m_pCA)
    {
        ReleaseCAManager(m_pCA);
    }
}

LPVOID    CPQKernelImp::GetMemory( ULONG ulSize)
{
    return m_cDutOpr.GetMemory(ulSize);
}
void CPQKernelImp::FreeData(LPVOID lpData)
{
    m_cDutOpr.FreeData(lpData);
}

UINT CPQKernelImp::InitializeCa(UINT uPortType /*= 0*/, int nCaType /*= E_CA_210*/)
{
    if (m_bCAInitOK)
        return E_SUCCEED;

    UINT nRet = E_UNDEFINE_ERR;
    do 
    {
        if (NULL == m_pCA)
        {
            if (!CreateCAManager(&m_pCA, (CA_TYPE)nCaType))
            {
                nRet = ERR_CREAT_CA_OBJ;
                m_cDutOpr.LogOprFmt(FALSE, _T("InitializeCa : %d"), nRet);
                break;
            }
        }

        m_bCAInitOK = m_pCA->InitCA(uPortType);
        m_cObserver.m_pCAOprHelper = m_pCA;
        m_cObserver.m_bCAInitOK    = m_bCAInitOK;
        if (!m_bCAInitOK)
        {
            nRet = ERR_INI_CA_OBJ;
            m_cDutOpr.LogOprFmt(FALSE, _T("InitializeCa : %d"), nRet);
            break;
        }
        nRet = E_SUCCEED;
        m_cDutOpr.LogOprFmt(TRUE, _T("InitializeCa : %d"), nRet);
    } while (0);
	m_cDutOpr.LogOprFmt(TRUE,_T("m_bCAInitOK: %d"),m_bCAInitOK);
    return nRet;    
}

UINT CPQKernelImp::InitializeDut(LPVOID pDutArgument)
{
	UINT nRet = E_UNDEFINE_ERR;

	do 
	{
		m_bStopOpr = FALSE;
		if (NULL == pDutArgument)
		{
			nRet = ERR_INVALID_PARAMENTER;
		}

		// dut
		DWORD m_nConnectionType = *((DWORD*)(LPBYTE)pDutArgument);
		DWORD dwPort = *((DWORD*)((LPBYTE)pDutArgument + 1*sizeof(DWORD)));
		DWORD dwBaud = *((DWORD*)((LPBYTE)pDutArgument + 2*sizeof(DWORD)));
		DWORD dwSocKetIP = *((DWORD*)((LPBYTE)pDutArgument + 3*sizeof(DWORD)));
		DWORD dwSocKetPort = *((DWORD*)((LPBYTE)pDutArgument + 4 * sizeof(DWORD)));

		//m_cObserver.m_pfUIOprHelper = m_pfUIInterface;
		m_cObserver.m_pDutOprHelper = &m_cDutOpr;

		if (m_cDutOpr.Open(m_nConnectionType, dwPort, dwBaud, dwSocKetIP, dwSocKetPort))
		{
			m_cGammaCali.m_pObserver    = &m_cObserver;
			nRet = E_SUCCEED;
		}   
		else
		{
			m_cGammaCali.m_pObserver    = &m_cObserver;
			nRet = E_SUCCEED;//vanda todo
		}

	} while (0);

	return nRet;
}

UINT CPQKernelImp::Initialize(LPVOID pDutArgument, BOOL bConnectCa /*= TRUE*/)//, BOOL bRcvThread, LPCVOID pReceiver)
{
    if (bConnectCa)
    {
        InitializeCa(0);
    }

    return InitializeDut(pDutArgument);
}

void CPQKernelImp::Uninitialize()
{
    m_bStopOpr = TRUE;
    m_cDutOpr.Close();
}

void CPQKernelImp::UninitializeCa()
{
//	if (m_pCA)
//	{
//		ReleaseCAManager(m_pCA);
//	}
}

void CPQKernelImp::Log(LPCTSTR lpszLog)
{
    m_cDutOpr.Log(lpszLog);
}

int CPQKernelImp::UpdateCurStation(LPCSTR lpszCurrStation, BOOL bPASS, LPCSTR lpszFailDescription)
{
    return m_cDutOpr.UpdateCurStation(lpszCurrStation, bPASS, lpszFailDescription);
}

int CPQKernelImp::CheckPreStation(LPCSTR lpszCurrStation, LPCSTR lpszPrevStation)
{
    return m_cDutOpr.CheckPreStation(lpszCurrStation, lpszPrevStation);
}

BOOL CPQKernelImp::GetDutInfo(BUF_INFO* pRcv)
{
    return m_cDutOpr.GetDutInfo(pRcv);
}

BOOL CPQKernelImp::ReadAmbientLight(BUF_INFO* pRcv)
{
    return m_cDutOpr.ReadAmbientLight(pRcv);
}


BOOL CPQKernelImp::SetPattern(DWORD dwGray)
{
    return m_cDutOpr.SetPattern(dwGray);
}

void CPQKernelImp::RegisterUIInterface(IUIInterface* pUIInterface)
{
    m_pfUIInterface = pUIInterface;
    m_cObserver.m_pfUIOprHelper = m_pfUIInterface;
}

BOOL CPQKernelImp::ReadRegByAddr(DWORD dwRegAddr,DWORD* pRegData)
{
    return m_cDutOpr.ReadRegByAddr(dwRegAddr,pRegData);
}

BOOL CPQKernelImp::WriteRegByAddr(DWORD dwRegAddr,DWORD dwRegData)
{
    return m_cDutOpr.WriteRegByAddr(dwRegAddr,dwRegData);
}

UINT CPQKernelImp::ReadTuningFile(LPCTSTR lpFile)
{
    UINT nRet = E_UNDEFINE_ERR;
    if(NULL == lpFile|| 0 == _tcslen(lpFile))
    {
        return ERR_INVALID_PARAMENTER;
    }

    HANDLE hFile = CreateFile(lpFile,
        GENERIC_WRITE,
        FILE_SHARE_READ,           //Exclusive Open
        NULL,                      //Can't Be inherited
        CREATE_ALWAYS,             //Create always
        FILE_ATTRIBUTE_NORMAL,     
        NULL);
    if( hFile == INVALID_HANDLE_VALUE )
    {
        m_cDutOpr.LogOprFmt(FALSE,_T("Create file [%s] failed, [ErrorCode:0x%X]."),lpFile,::GetLastError());
        return ERR_CREATE_FILE;
    }    

    BOOL bOK = FALSE;
    bOK = ReadCfgDataToFile(hFile);
    CloseHandle(hFile);    
    hFile = INVALID_HANDLE_VALUE;
    if(bOK)
    {        
        nRet = E_SUCCEED;
        m_cDutOpr.Log(_T("Save readed data success."));
    }
    else
    {
        nRet = E_READ_LCD_TUNING;
        ::DeleteFile(lpFile);
        m_cDutOpr.Log(_T("Save readed data failed."));
        
    }    

    return nRet;
}

BOOL CPQKernelImp::ReadCfgDataToFile(HANDLE hFile)
{
    DWORD dwFileSize = 0;
    if(!m_cDutOpr.StartReadTuningFile(dwFileSize) || 0 == dwFileSize || NULL == hFile)
    {
        return FALSE;
    }
    UINT nProcess = 0;
    m_cObserver.Progress_Update(nProcess,eUI_PROGRESS_READ_TUNING_FILE);

    DWORD dwMaxLength = g_cOHObject.GetPacketLength( _T("TuningData") );
    DWORD dwSize = dwMaxLength;   
    DWORD dwOffset = 0;
    DWORD dwLeft = dwFileSize;
    while(dwLeft > 0)
    {            
        if (m_bStopOpr)
        {
            m_cDutOpr.Log(_T("User cancel."));    
            return FALSE;
        }
        if(dwLeft > dwMaxLength )
        {
            dwSize = dwMaxLength ;                
        }
        else
        {
            dwSize = dwLeft;
        }
        BUF_INFO tRcvInfo;
        if (!m_cDutOpr.MidstReadTuningFile(dwSize,dwOffset,&tRcvInfo) )
        {
            return FALSE;
        }

        dwOffset += dwSize;
        dwLeft -= dwSize;

        //write to file
        DWORD dwWrite = 0;
        BOOL bOK = WriteFile(hFile,tRcvInfo.pBuf,tRcvInfo.dwReturned,&dwWrite,NULL);
        FreeData(tRcvInfo.pBuf);
        if(!bOK)
        {
            _TCHAR szTmp[MAX_PATH]={0};
            _stprintf(szTmp,_T("Read flash data to write file failed, [ErrorCode:0x%X]."),::GetLastError());
            m_cDutOpr.Log(szTmp);    
            return FALSE;
        }
        nProcess = (dwOffset*100)/dwFileSize;
        m_cObserver.Progress_Update(nProcess,eUI_PROGRESS_READ_TUNING_FILE);
    }
    
    m_cDutOpr.EndReadTuningFile();

    return TRUE;
}



UINT    CPQKernelImp::WriteTuningFile(LPCTSTR lpFile)
{
    UINT nRet = E_UNDEFINE_ERR;
    if(NULL == lpFile|| 0 == _tcslen(lpFile))
    {
        return ERR_INVALID_PARAMENTER;
    }

    HANDLE hFile = CreateFile(lpFile,
        GENERIC_READ,
        FILE_SHARE_READ,           //Exclusive Open
        NULL,                      //Can't Be inherited
        OPEN_EXISTING,             //If not existing then failed
        FILE_ATTRIBUTE_READONLY,   //Read Only
        NULL);
    if( hFile == INVALID_HANDLE_VALUE)
    {   
        m_cDutOpr.LogOprFmt(FALSE,_T("Open file [%s] failed, [ErrorCode:0x%X]."),lpFile,::GetLastError());
        return ERR_OPEN_FILE;
    }
    BOOL bOK = WriteCfgDataToDut(hFile);

    if(bOK)
    {        
        nRet = E_SUCCEED;
        m_cDutOpr.Log(_T("WriteTuningFile success."));
    }
    else
    {
        nRet = E_READ_LCD_TUNING;
        ::DeleteFile(lpFile);
        m_cDutOpr.Log(_T("WriteTuningFile failed."));

    }    
    CloseHandle(hFile);

    return nRet;
}
BOOL CPQKernelImp::WriteCfgDataToDut(HANDLE hFile)
{
    if(NULL == hFile)
    {
        return FALSE;
    }
    DWORD dwFileSize = GetFileSize(hFile,NULL);
    if(0 == dwFileSize)
    {
        m_cDutOpr.LogOprFmt(FALSE,_T("File is empty."));
        return FALSE;
    }
    if(!m_cDutOpr.StartWriteTuningFile(dwFileSize))
    {
        m_cDutOpr.LogOprFmt(FALSE,_T("StartWriteTuningFile fail."));
        return FALSE;
    }

    UINT nProcess = 0;
    m_cObserver.Progress_Update(nProcess,eUI_PROGRESS_READ_TUNING_FILE);
    LPBYTE lpBuf = (LPBYTE)m_cMemMgr.GetMemory(1024*1024);
    if (NULL == lpBuf)
    {
        m_cDutOpr.LogOprFmt(FALSE,_T("Insufficient memory."));
        return FALSE;
    }
    BOOL bOK = TRUE;
    DWORD dwMaxLength = g_cOHObject.GetPacketLength( _T("TuningData") );
    DWORD dwSize = dwMaxLength;   
    DWORD dwOffset = 0;
    DWORD dwLeft = dwFileSize;

    while(dwLeft > 0)
    {            
        if (m_bStopOpr)
        {
            m_cDutOpr.Log(_T("User cancel."));    
            return FALSE;
        }
        if(dwLeft > dwMaxLength )
        {
            dwSize = dwMaxLength ;                
        }
        else
        {
            dwSize = dwLeft;
        }
        DWORD dwReaded = 0;
        if(!::ReadFile(hFile,lpBuf,dwSize,&dwReaded,NULL) || dwReaded != dwSize)
        {
            m_cDutOpr.LogOprFmt(FALSE,_T("Read file fail,ErrorCode = 0x%08X."),GetLastError());
            bOK = FALSE;
            break;
        }
        if(!m_cDutOpr.MidstWriteTuningFile(lpBuf,dwSize))
        {
            m_cDutOpr.LogOprFmt(FALSE,_T("Read file fail,ErrorCode = 0x%08X."),GetLastError());
            bOK = FALSE;
            break;
        }
        dwOffset += dwSize;
        dwLeft -= dwSize;
    }
    if (bOK)
    {
        bOK = m_cDutOpr.EndWriteTuningFile();
    }
    m_cMemMgr.FreeMemory(lpBuf);
    return bOK;
}

BOOL CPQKernelImp::ReadTuningModule(TUNING_MODULE_E e_module, BUF_INFO* pRcv, CMD_PKT_TYPE eCmdKptType)
{
    return m_cDutOpr.ReadTuningModule(e_module, pRcv, eCmdKptType);
}

BOOL CPQKernelImp::WriteTuningModule(TUNING_MODULE_E e_module, LPBYTE lpBuf, DWORD dwLen, CMD_PKT_TYPE eCmdKptType)
{
    return m_cDutOpr.WriteTuningModule(e_module, lpBuf, dwLen, eCmdKptType);
}

void CPQKernelImp::Cali(int eCaliType, DWORD dwGray, float* pdx, float* pdy, float* pdY, long*lT)
{
    switch(eCaliType)
    {
    case E_GAMMA_CALI:
        m_cGammaCali.Cali(eCaliType,dwGray,pdx,pdy,pdY,lT);
        break;
    default:
        break;
    }
}

void CPQKernelImp::SetPonit(CALI_TYPE eCaliType, DWORD* pPionts, DWORD dwPointCount)
{
    switch (eCaliType)
    {
    case E_MEASURE:
        m_clMeasureProc.SetPonit(pPionts, dwPointCount);
        break;
    default:
        break;
    }
}

BOOL CPQKernelImp::StartCali(CALI_TYPE eCaliType, LPVOID lpPara/* = NULL*/)
{
    BOOL bRet = FALSE;
    switch (eCaliType)
    {
    case E_MEASURE:
        bRet = m_clMeasureProc.StartImp();
        break;
    default:
        break;
    }
    return bRet;
}

void CPQKernelImp::StopCali(CALI_TYPE eCaliType)
{
    switch (eCaliType)
    {
    case E_MEASURE:
        m_clMeasureProc.StopImp();
        break;
    default:
        break;
    }
}
