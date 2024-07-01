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
#include "DutOpr.h"
#include "OptionHelpper.h"
#include "PhaseCheckExport.h"
extern COptionHelpper g_cOHObject;

#define MAX_LOG_LEN             1024

#define LOG_OPR		 if(NULL != m_pLogFile)LogOpr
#define LOG_OPR_FMT  if(NULL != m_pLogFile)LogOprFmt

CDutOpr::CDutOpr(void)
{
	m_hDiagPhone = INVALID_HANDLE_VALUE;
	m_bOpened	 = FALSE;
	m_pOutData	 = NULL;
	m_lpReceiveBuffer = NULL;
	m_dwReceiveLen = 0;
	m_dwBufferSize = 0;
	::InitializeCriticalSection( &m_csRecvBbuffer );
	::InitializeCriticalSection(&m_csOprDut);
	
}

CDutOpr::~CDutOpr(void)
{
	Close();
	if(INVALID_HANDLE_VALUE != m_hDiagPhone)
	{
		SP_ReleasePhone(m_hDiagPhone);
		m_hDiagPhone = INVALID_HANDLE_VALUE;
	}
	SAFE_DELETE_ARRAY(m_pOutData);
	FreeRecvBuffer();
	::DeleteCriticalSection( &m_csRecvBbuffer );
	::DeleteCriticalSection(&m_csOprDut);
}

BOOL CDutOpr::Open(DWORD m_nConnectionType, DWORD dwPort, DWORD dwBaudrate, DWORD dwSocketIP, DWORD dwSocketPort)
{
	BOOL bRet = FALSE;
	CHANNEL_ATTRIBUTE ca;
	memset(&ca, 0, sizeof(CHANNEL_ATTRIBUTE));

	if (m_nConnectionType == UART_TYPE)
	{
		ca.ChannelType = CHANNEL_TYPE_COM;
		ca.Com.dwPortNum = dwPort;
		ca.Com.dwBaudRate = dwBaudrate;
		LOG_OPR_FMT(TRUE, _T("UART Port: %d, BaudRate: %d."), dwPort,dwBaudrate);
	}
	else if (m_nConnectionType == ETHERNET_TYPE)
	{
		ca.ChannelType = CHANNEL_TYPE_SOCKET;
		ca.Socket.dwIP = dwSocketIP;
		ca.Socket.dwPort = dwSocketPort;
		ca.Socket.dwFlag = SC_TYPE_CLIENT;
		LOG_OPR_FMT(TRUE, _T("Socket IP:%d, Port:%d."), dwSocketIP,dwSocketPort);
	}
	else if (m_nConnectionType == USB_TYPE)
	{
		ca.ChannelType = CHANNEL_TYPE_USBMON;
		ca.Com.dwPortNum = 0;
		ca.Com.dwBaudRate = dwBaudrate;
	}
	do 
	{
		Close();
		if (INVALID_HANDLE_VALUE == m_hDiagPhone)
		{
			m_hDiagPhone = SP_CreatePhone(NULL);
			if (INVALID_HANDLE_VALUE == m_hDiagPhone)
			{
				//LogOpr( _T("SP_CreatePhone") );
				break;
			}
			//SP_SetProperty(m_hDiagPhone, SP_ATTR_ENDIAN, 1,(const void* )0/*Little*/);
		}

		if (NULL == m_pOutData)
		{
			m_pOutData = new BYTE[MAX_PQ_PKG_SIZE];
			if (NULL == m_pOutData)
			{
				//LogOpr( _T("SP_CreatePhone") );
				break;
			}
		}

		if (NULL == m_lpReceiveBuffer)
		{
			m_lpReceiveBuffer = new BYTE[MAX_PQ_PKG_SIZE];
			if (NULL == m_lpReceiveBuffer)
			{
				//LogOpr( _T("SP_CreatePhone") );
				break;
			}
		}
		LOG_OPR_FMT(TRUE, _T("Start to SP_BeginPhoneTest"));
		if (SP_OK == SP_BeginPhoneTest(m_hDiagPhone, &ca))
		{
			CHAR szSN[64] = {0};
			SPRESULT nRet = SP_LoadSN(m_hDiagPhone, SN1, szSN, sizeof(szSN));
			if (nRet == SP_OK)
			{
				OpenLogFile(szSN);
			}
			else
			{
				OpenLogFile("SnUnknown");
			}
			bRet = TRUE;
		}
		//else
		//{
		//    LogOpr( _T("SP_BeginPhoneTest Failed ") );	
		//}

	} while (0);

	m_bOpened = bRet;
	LogOpr( _T("Open DUT"),bRet );	
	return bRet;
}

void CDutOpr::Close()
{
	if (m_bOpened)
	{
		SP_EndPhoneTest(m_hDiagPhone);
		m_bOpened = FALSE;
	}
	
	LogOpr( _T("Close DUT"),TRUE );		
}

int CDutOpr::CheckPreStation(LPCSTR lpszCurrStation, LPCSTR lpszPrevStation)
{
    PHASECHECK_RESULT iRet = CheckPhase(m_hDiagPhone, lpszPrevStation);
    if (PHASECHECK_PASS != iRet)
    {

        LOG_OPR_FMT(FALSE, _T("CheckPreStation %s Failed. Error code: %d"), CString(lpszPrevStation).GetBuffer(0), iRet);
        return iRet;
    }
    LOG_OPR_FMT(TRUE, _T("CheckPreStation pass."));
    return iRet;

    //return 0;
}

int CDutOpr::UpdateCurStation(LPCSTR lpszCurrStation, BOOL bPASS, LPCSTR lpszFailDescription)
{
    PHASECHECK_RESULT iRet = UpdatePhase(m_hDiagPhone, lpszCurrStation, bPASS, lpszFailDescription);
    if (PHASECHECK_PASS != iRet)
    {

        LOG_OPR_FMT(FALSE, _T("UpdateCurStation %s Failed. Error code: %d"), CString(lpszCurrStation).GetBuffer(0), iRet);
        return iRet;
    }
    LOG_OPR_FMT(TRUE, _T("UpdateCurStation success."));
    return iRet;
}


BOOL CDutOpr::GetDutInfo(BUF_INFO* pRcv)
{
	LOG_OPR_FMT(TRUE, _T("Start to GetDutInfo"));
	BOOL bRet = FALSE;
	t_cmd nCmdType = (t_cmd)BSL_CMD_GET_DUTINFO;
	DWORD dwTimeout = g_cOHObject.GetTimeout( _T("GetDutInfo") );
	DeclarePcmdPkg(tPkg, DIAG_TOOL_CMD, DIAG_PQTOOL_SUBCMD );

	do 
	{
		ZeroMemory(m_pOutData, MAX_PQ_PKG_SIZE);
		memcpy(m_pOutData, &nCmdType, PQTOOL_TYPE_LEN);
		tPkg.tTxInfo.pBuf = m_pOutData;
		tPkg.tTxInfo.dwBufSize = PQTOOL_TYPE_LEN;

		tPkg.tRxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		if (NULL == tPkg.tRxInfo.pBuf)	
            break;
		tPkg.tRxInfo.dwBufSize = MAX_PQ_PKG_SIZE;
		
        CAutoCS cs(m_csOprDut);
		bRet = SendData(&tPkg, dwTimeout);
		if (bRet)
		{
			memcpy(pRcv,&(tPkg.tRxInfo),sizeof(BUF_INFO));
		}
		else
		{
			m_cMemMgr.FreeMemory(tPkg.tRxInfo.pBuf);
		}

	} while (0);
	LOG_OPR_FMT( bRet,_T("GetDutInfo")); 
	return bRet;
}

BOOL CDutOpr::ReadAmbientLight(BUF_INFO* pRcv)
{
    BOOL bRet = FALSE;
    t_cmd nCmdType = (t_cmd)BSL_CMD_READ_AMBIENTLIGHT;
    DWORD dwTimeout = g_cOHObject.GetTimeout( _T("ReadAmbientLight") );
    DeclarePcmdPkg(tPkg, DIAG_TOOL_CMD, DIAG_PQTOOL_SUBCMD );

    do 
    {
        ZeroMemory(m_pOutData, MAX_PQ_PKG_SIZE);
        memcpy(m_pOutData, &nCmdType, PQTOOL_TYPE_LEN);
        tPkg.tTxInfo.pBuf = m_pOutData;
        tPkg.tTxInfo.dwBufSize = PQTOOL_TYPE_LEN;

        tPkg.tRxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
        if (NULL == tPkg.tRxInfo.pBuf)	
            break;
        tPkg.tRxInfo.dwBufSize = MAX_PQ_PKG_SIZE;

        CAutoCS cs(m_csOprDut);
        bRet = SendData(&tPkg,dwTimeout);
        if (bRet)
        {
            memcpy(pRcv,&(tPkg.tRxInfo),sizeof(BUF_INFO));
        }
        else
        {
            m_cMemMgr.FreeMemory(tPkg.tRxInfo.pBuf);
        }

    } while (0);

    LOG_OPR_FMT(bRet, _T("ReadAmbientLight")); 
    return bRet;
}

BOOL CDutOpr::SetPattern(DWORD dwGray)
{
    DWORD dwRGB = dwGray;
    //–Ë  ≈‰TV≤‡RGB∑÷¡øÀ≥–Ú
    if(dwGray != 0xFFFFFFFF)
    {
        //dwRGB = RGB(GetBValue(dwGray),GetGValue(dwGray), GetRValue(dwGray));
		dwRGB = RGB(GetRValue(dwGray),GetGValue(dwGray), GetBValue(dwGray));
    }

	BOOL bRet = FALSE;
	t_cmd nCmdType = (t_cmd)BSL_CMD_SET_PATTERN;
	DWORD dwTimeout = g_cOHObject.GetTimeout( _T("SetPattern") );
	DeclarePcmdPkg(tPkg, DIAG_TOOL_CMD, DIAG_PQTOOL_SUBCMD );

	do 
	{
		tPkg.tTxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		if (NULL == tPkg.tTxInfo.pBuf)	
            break;
		ZeroMemory(tPkg.tTxInfo.pBuf, MAX_PQ_PKG_SIZE);
		memcpy(tPkg.tTxInfo.pBuf,                   &nCmdType, PQTOOL_TYPE_LEN);
		memcpy(tPkg.tTxInfo.pBuf + PQTOOL_TYPE_LEN, &dwRGB,   4);
		tPkg.tTxInfo.dwBufSize = PQTOOL_TYPE_LEN + 4;

		tPkg.tRxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		if (NULL == tPkg.tRxInfo.pBuf)	
            break;
		tPkg.tRxInfo.dwBufSize = MAX_PQ_PKG_SIZE;
		
        CAutoCS cs(m_csOprDut);
		if (SendData(&tPkg,dwTimeout) && 4 == tPkg.tRxInfo.dwReturned)
		{
			if (0  == (*(DWORD*)(tPkg.tRxInfo.pBuf)))
			{
				bRet = TRUE;
			}	
		}

	} while (0);
	m_cMemMgr.FreeMemory(tPkg.tTxInfo.pBuf);
	m_cMemMgr.FreeMemory(tPkg.tRxInfo.pBuf);
	if (dwGray == 0xFFFFFFFF)
	{
		LOG_OPR_FMT(bRet, _T("Reset RGB Pattern (0xFFFFFFFF)"));
	}
	else
	{
	
		LOG_OPR_FMT( bRet,_T("SetPattern (R:%d, G:%d, B:%d)"),GetRValue(dwGray),GetGValue(dwGray),GetBValue(dwGray)); 
	}
	return bRet;
}

BOOL CDutOpr::SetBackLight(DWORD dwBL)
{
    BOOL bRet = FALSE;
    t_cmd nCmdType = (t_cmd)BSL_CMD_SET_BACKLIGHT;
    DWORD dwTimeout = g_cOHObject.GetTimeout( _T("SetBackLight") );
    DeclarePcmdPkg(tPkg, DIAG_TOOL_CMD, DIAG_PQTOOL_SUBCMD );

    do 
    {
        tPkg.tTxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
        if (NULL == tPkg.tTxInfo.pBuf)
            break;
        ZeroMemory(tPkg.tTxInfo.pBuf, MAX_PQ_PKG_SIZE);
        memcpy(tPkg.tTxInfo.pBuf,                   &nCmdType, PQTOOL_TYPE_LEN);
        memcpy(tPkg.tTxInfo.pBuf + PQTOOL_TYPE_LEN, &dwBL,   4);
        tPkg.tTxInfo.dwBufSize = PQTOOL_TYPE_LEN + 4;

        tPkg.tRxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
        if (NULL == tPkg.tRxInfo.pBuf)
            break;
        tPkg.tRxInfo.dwBufSize = MAX_PQ_PKG_SIZE;

        CAutoCS cs(m_csOprDut);
        if (SendData(&tPkg,dwTimeout) && 4 == tPkg.tRxInfo.dwReturned)
        {
            if (0  == (*(DWORD*)(tPkg.tRxInfo.pBuf)))
            {
                bRet = TRUE;
            }	
        }

    } while (0);
    m_cMemMgr.FreeMemory(tPkg.tTxInfo.pBuf);
    m_cMemMgr.FreeMemory(tPkg.tRxInfo.pBuf);
	if (dwBL == 0xFFFFFFFF)
	{
		LOG_OPR_FMT(bRet, _T("Reset BL Pattern (0xFFFFFFFF)"));
	}
	else
	{
		LOG_OPR_FMT( bRet,_T("SetBackLight (%d)"),dwBL); 
	}
    return bRet;
}

BOOL CDutOpr::ReadRegByAddr(BUF_INFO* pRcv,DWORD dwRegAddr,DWORD dwCount/* = 1*/)
{
	BOOL bRet = FALSE;
	t_cmd nCmdType = (t_cmd)BSL_CMD_READ_REG_BYADDR;
	DWORD dwTimeout = g_cOHObject.GetTimeout( _T("ReadRegByAddr") );
	DeclarePcmdPkg(tPkg, DIAG_TOOL_CMD, DIAG_PQTOOL_SUBCMD );
	do 
	{	
		tPkg.tTxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		if (NULL == tPkg.tTxInfo.pBuf)	
            break;
		ZeroMemory(tPkg.tTxInfo.pBuf, MAX_PQ_PKG_SIZE);
		memcpy(tPkg.tTxInfo.pBuf,                       &nCmdType,  PQTOOL_TYPE_LEN);
		memcpy(tPkg.tTxInfo.pBuf + PQTOOL_TYPE_LEN,     &dwCount,   4);
		memcpy(tPkg.tTxInfo.pBuf + PQTOOL_TYPE_LEN + 4, &dwRegAddr, 4);
        tPkg.tTxInfo.dwBufSize = PQTOOL_TYPE_LEN + 4 + 4;

		tPkg.tRxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		tPkg.tRxInfo.dwBufSize = MAX_PQ_PKG_SIZE;
		if (NULL == tPkg.tRxInfo.pBuf)			
            break;
		
        CAutoCS cs(m_csOprDut);
		bRet = SendData(&tPkg,dwTimeout);
		if (bRet)
		{
			memcpy(pRcv,&(tPkg.tRxInfo),sizeof(BUF_INFO));
		}
		else
		{
			m_cMemMgr.FreeMemory(tPkg.tRxInfo.pBuf);
		}

	} while (0);

	m_cMemMgr.FreeMemory(tPkg.tTxInfo.pBuf);
	LOG_OPR_FMT( bRet,_T("ReadRegByAddr (RegAddr:\"0x%08X\", Count:0x%08X)"),dwRegAddr,dwCount );
	return bRet;
}

BOOL CDutOpr::WriteRegByAddr(LPBYTE lpRegBuf,DWORD dwLen,DWORD dwCount/* = 1*/)
{
	BOOL bRet = FALSE;
	if (NULL == lpRegBuf || 0 == dwLen || dwLen%4 || dwCount <=0 )
	{
		LOG_OPR_FMT( bRet,_T("WriteRegByAddr( Invalid parameter, RegCount:\"%d\", Size:0x%08X)"),dwCount,dwLen ); 
		return FALSE;
	}
	t_cmd nCmdType = (t_cmd)BSL_CMD_WRITE_REG_BYADDR;
	DWORD dwTimeout = g_cOHObject.GetTimeout( _T("WriteRegByAddr") );
	DeclarePcmdPkg(tPkg, DIAG_TOOL_CMD, DIAG_PQTOOL_SUBCMD );
	do 
	{	
		tPkg.tTxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		if (NULL == tPkg.tTxInfo.pBuf)	
            break;
		ZeroMemory(tPkg.tTxInfo.pBuf, MAX_PQ_PKG_SIZE);
		memcpy(tPkg.tTxInfo.pBuf,                       &nCmdType, PQTOOL_TYPE_LEN);
		memcpy(tPkg.tTxInfo.pBuf + PQTOOL_TYPE_LEN,     &dwCount,  4);
		memcpy(tPkg.tTxInfo.pBuf + PQTOOL_TYPE_LEN + 4, lpRegBuf,  dwLen);
		tPkg.tTxInfo.dwBufSize = PQTOOL_TYPE_LEN + 4 + dwLen;

		tPkg.tRxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		tPkg.tRxInfo.dwBufSize = MAX_PQ_PKG_SIZE;
		if (NULL == tPkg.tRxInfo.pBuf)			
            break;
		
        CAutoCS cs(m_csOprDut);
		if (SendData(&tPkg,dwTimeout) && 4 == tPkg.tRxInfo.dwReturned)
		{
			if (0  == (*(DWORD*)(tPkg.tRxInfo.pBuf)))
			{
				bRet = TRUE;
			}	
		}

	} while (0);

	m_cMemMgr.FreeMemory(tPkg.tTxInfo.pBuf);
	m_cMemMgr.FreeMemory(tPkg.tRxInfo.pBuf);
	LOG_OPR_FMT( bRet,_T("WriteRegByAddr( RegCount:\"%d\", Size:0x%08X)"),dwCount,dwLen ); 
	return bRet;
}

BOOL CDutOpr::ReadRegByAddr(DWORD dwRegAddr,DWORD* pRegData)
{
	if (NULL == pRegData)
	{
		LOG_OPR_FMT( FALSE,_T("ReadRegByAddr( Invalid parameter, RegAddr:\"0x%08X\")"),dwRegAddr ); 
		return FALSE;
	}
	BUF_INFO tBufRcv;
	BOOL bRet = FALSE;
	bRet = ReadRegByAddr(&tBufRcv, dwRegAddr);
	if(bRet)
	{
		*pRegData = *(DWORD*)(tBufRcv.pBuf+8);
		LOG_OPR_FMT( bRet,_T("ReadRegByAddr( RegAddr:0x%08X, RegData:0x%08X )"),dwRegAddr,*pRegData ); 
	}
	else
	{
		LOG_OPR_FMT( bRet,_T("ReadRegByAddr( RegAddr:0x%08X )"),dwRegAddr ); 
	}

	m_cMemMgr.FreeMemory(tBufRcv.pBuf);
	
	return bRet;
}

BOOL CDutOpr::WriteRegByAddr(DWORD dwRegAddr,DWORD dwRegData)
{
	BYTE byteBuf[8] = {0};
	memcpy(&byteBuf[0], &dwRegAddr, 4);
	memcpy(&byteBuf[4], &dwRegData, 4);
	BOOL bRet = WriteRegByAddr(&byteBuf[0], 8, 1);
	LOG_OPR_FMT( bRet,_T("WriteRegByAddr( RegAddr:\"0x%08X\", RegData:0x%08X)"),dwRegAddr,dwRegData ); 
	return bRet;
}

BOOL   CDutOpr::StartReadTuningFile(DWORD& dwFileSize)
{
	BOOL bRet = FALSE;
	t_cmd nCmdType = (t_cmd)BSL_CMD_START_READ_TUNING_FILE_DATA;
	DWORD dwTimeout = g_cOHObject.GetTimeout( _T("StartReadTuningFile") );
	DeclarePcmdPkg(tPkg, DIAG_TOOL_CMD, DIAG_PQTOOL_SUBCMD );
	dwFileSize = 0;
	do 
	{	
		tPkg.tTxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		if (NULL == tPkg.tTxInfo.pBuf)			
            break;
		
        ZeroMemory(tPkg.tTxInfo.pBuf, MAX_PQ_PKG_SIZE);
		memcpy(tPkg.tTxInfo.pBuf, &nCmdType, PQTOOL_TYPE_LEN);
        tPkg.tTxInfo.dwBufSize = PQTOOL_TYPE_LEN;

		tPkg.tRxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		tPkg.tRxInfo.dwBufSize = MAX_PQ_PKG_SIZE;
		if (NULL == tPkg.tRxInfo.pBuf)			
            break;

		CAutoCS cs(m_csOprDut);
		if (SendData(&tPkg,dwTimeout) && 4 == tPkg.tRxInfo.dwReturned)
		{
			dwFileSize = *(DWORD*)(tPkg.tRxInfo.pBuf);
			bRet = TRUE;
		}

	} while (0);

	m_cMemMgr.FreeMemory(tPkg.tTxInfo.pBuf);
	m_cMemMgr.FreeMemory(tPkg.tRxInfo.pBuf);
	LOG_OPR_FMT( bRet,_T("StartReadTuningFile (Tuning file size :\"0x%08X\""),dwFileSize );
	return bRet;
}
BOOL   CDutOpr::MidstReadTuningFile(DWORD dwLength,DWORD dwOffset,BUF_INFO* pRcv)
{
	BOOL bRet = FALSE;
	t_cmd nCmdType = (t_cmd)BSL_CMD_MIDST_READ_TUNING_FILE_DATA;
	DWORD dwTimeout = g_cOHObject.GetTimeout( _T("MidstReadTuningFile") );
	DeclarePcmdPkg(tPkg, DIAG_TOOL_CMD, DIAG_PQTOOL_SUBCMD );

	do 
	{
		tPkg.tTxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		if (NULL == tPkg.tTxInfo.pBuf)	
            break;
		
        ZeroMemory(tPkg.tTxInfo.pBuf, MAX_PQ_PKG_SIZE);
		memcpy(tPkg.tTxInfo.pBuf,                       &nCmdType, PQTOOL_TYPE_LEN);
		memcpy(tPkg.tTxInfo.pBuf + PQTOOL_TYPE_LEN,     &dwLength, 4);
		memcpy(tPkg.tTxInfo.pBuf + PQTOOL_TYPE_LEN + 4, &dwOffset, 4);
		tPkg.tTxInfo.dwBufSize = PQTOOL_TYPE_LEN + 4 + 4;

		tPkg.tRxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		if (NULL == tPkg.tRxInfo.pBuf)	break;
		tPkg.tRxInfo.dwBufSize = MAX_PQ_PKG_SIZE;
		CAutoCS cs(m_csOprDut);
		if (SendData(&tPkg,dwTimeout) && 2 <= tPkg.tRxInfo.dwReturned && 0 == *(unsigned short*)tPkg.tRxInfo.pBuf )
		{
			tPkg.tRxInfo.dwReturned -= 2;// remove result 0: true; !0 : fail
			memmove(tPkg.tRxInfo.pBuf,tPkg.tRxInfo.pBuf +2,tPkg.tRxInfo.dwReturned);
			memcpy(pRcv,&(tPkg.tRxInfo),sizeof(BUF_INFO));
			bRet = TRUE;
		}

	} while (0);
	if (!bRet)
	{
		m_cMemMgr.FreeMemory(tPkg.tRxInfo.pBuf);
	}
	m_cMemMgr.FreeMemory(tPkg.tTxInfo.pBuf);
	LOG_OPR_FMT( bRet,_T("MidstReadTuningFile (Size:0x%08X, Offset:0x%08X )"), dwLength,dwOffset );	
 
	return bRet;
}
BOOL   CDutOpr::EndReadTuningFile()
{
	BOOL bRet = FALSE;
	t_cmd nCmdType = (t_cmd)BSL_CMD_END_READ_TUNING_FILE_DATA;
	DWORD dwTimeout = g_cOHObject.GetTimeout( _T("EndReadTuningFile") );
	DeclarePcmdPkg(tPkg, DIAG_TOOL_CMD, DIAG_PQTOOL_SUBCMD );

	do 
	{
		tPkg.tTxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		if (NULL == tPkg.tTxInfo.pBuf)	
            break;
		ZeroMemory(m_pOutData,MAX_PQ_PKG_SIZE);
		memcpy(tPkg.tTxInfo.pBuf, &nCmdType, PQTOOL_TYPE_LEN);
		tPkg.tTxInfo.dwBufSize = PQTOOL_TYPE_LEN;

		tPkg.tRxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		if (NULL == tPkg.tRxInfo.pBuf)	break;
		tPkg.tRxInfo.dwBufSize = MAX_PQ_PKG_SIZE;
		CAutoCS cs(m_csOprDut);
		if (SendData(&tPkg,dwTimeout) && 4 == tPkg.tRxInfo.dwReturned)
		{
			if (0  == (*(DWORD*)(tPkg.tRxInfo.pBuf)))
			{
				bRet = TRUE;
			}	
		}

	} while (0);
	m_cMemMgr.FreeMemory(tPkg.tTxInfo.pBuf);
	m_cMemMgr.FreeMemory(tPkg.tRxInfo.pBuf);
	LOG_OPR_FMT( bRet,_T("EndReadTuningFile") );	

	return bRet;
}

BOOL	CDutOpr::StartWriteTuningFile(DWORD dwFileSize)
{
	BOOL bRet = FALSE;
	t_cmd nCmdType = (t_cmd)BSL_CMD_START_WRITE_TUNING_FILE_DATA;
	DWORD dwTimeout = g_cOHObject.GetTimeout( _T("StartWriteTuningFile") );
	DeclarePcmdPkg(tPkg, DIAG_TOOL_CMD, DIAG_PQTOOL_SUBCMD );

	do 
	{
		tPkg.tTxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		if (NULL == tPkg.tTxInfo.pBuf)	
            break;
		ZeroMemory(m_pOutData, MAX_PQ_PKG_SIZE);
		memcpy(tPkg.tTxInfo.pBuf,                   &nCmdType,   PQTOOL_TYPE_LEN);
		memcpy(tPkg.tTxInfo.pBuf + PQTOOL_TYPE_LEN, &dwFileSize, 4);
		tPkg.tTxInfo.dwBufSize = PQTOOL_TYPE_LEN + 4;

		tPkg.tRxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		if (NULL == tPkg.tRxInfo.pBuf)	
            break;
		tPkg.tRxInfo.dwBufSize = MAX_PQ_PKG_SIZE;
		CAutoCS cs(m_csOprDut);
		if (SendData(&tPkg,dwTimeout) && 4 == tPkg.tRxInfo.dwReturned)
		{
			if (0  == (*(DWORD*)(tPkg.tRxInfo.pBuf)))
			{
				bRet = TRUE;
			}	
		}

	} while (0);
	m_cMemMgr.FreeMemory(tPkg.tTxInfo.pBuf);
	m_cMemMgr.FreeMemory(tPkg.tRxInfo.pBuf);
	LOG_OPR_FMT( bRet,_T("StartWriteTuningFile Data size : 0x%08X"),dwFileSize );	
	return bRet;
}

BOOL CDutOpr::MidstWriteTuningFile(LPBYTE lpBuf,DWORD dwLen)
{
	BOOL bRet = FALSE;
	t_cmd nCmdType = (t_cmd)BSL_CMD_MIDST_WRITE_TUNING_FILE_DATA;
	DWORD dwTimeout = g_cOHObject.GetTimeout( _T("MidstWriteTuningFile") );
	DeclarePcmdPkg(tPkg, DIAG_TOOL_CMD, DIAG_PQTOOL_SUBCMD );

	do 
	{
		tPkg.tTxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		if (NULL == tPkg.tTxInfo.pBuf)	
            break;
		memcpy(tPkg.tTxInfo.pBuf,                   &nCmdType, PQTOOL_TYPE_LEN);
		memcpy(tPkg.tTxInfo.pBuf + PQTOOL_TYPE_LEN, lpBuf,     dwLen);
		tPkg.tTxInfo.dwBufSize = PQTOOL_TYPE_LEN + dwLen;

		tPkg.tRxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		if (NULL == tPkg.tRxInfo.pBuf)	
            break;
		tPkg.tRxInfo.dwBufSize = MAX_PQ_PKG_SIZE;
		CAutoCS cs(m_csOprDut);
		if (SendData(&tPkg,dwTimeout) && 4 == tPkg.tRxInfo.dwReturned)
		{
			if (0  == (*(DWORD*)(tPkg.tRxInfo.pBuf)))
			{
				bRet = TRUE;
			}	
		}

	} while (0);
	m_cMemMgr.FreeMemory(tPkg.tTxInfo.pBuf);
	m_cMemMgr.FreeMemory(tPkg.tRxInfo.pBuf);
	LOG_OPR_FMT( bRet,_T("EndReadTuningFile Data size : 0x%08X"),dwLen );	
	return bRet;
}

BOOL	CDutOpr::EndWriteTuningFile()
{
	BOOL bRet = FALSE;
	t_cmd nCmdType = (t_cmd)BSL_CMD_END_WRITE_TUNING_FILE_DATA;
	DWORD dwTimeout = g_cOHObject.GetTimeout( _T("EndWriteTuningFile") );
	DeclarePcmdPkg(tPkg, DIAG_TOOL_CMD, DIAG_PQTOOL_SUBCMD );

	do 
	{
		tPkg.tTxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		if (NULL == tPkg.tTxInfo.pBuf)	
            break;
		ZeroMemory(m_pOutData,MAX_PQ_PKG_SIZE);
		memcpy(tPkg.tTxInfo.pBuf, &nCmdType, PQTOOL_TYPE_LEN);
		tPkg.tTxInfo.dwBufSize = PQTOOL_TYPE_LEN;

		tPkg.tRxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		if (NULL == tPkg.tRxInfo.pBuf)	
            break;
		tPkg.tRxInfo.dwBufSize = MAX_PQ_PKG_SIZE;
		CAutoCS cs(m_csOprDut);
		if (SendData(&tPkg,dwTimeout) && 4 == tPkg.tRxInfo.dwReturned)
		{
			if (0  == (*(DWORD*)(tPkg.tRxInfo.pBuf)))
			{
				bRet = TRUE;
			}	
		}

	} while (0);
	m_cMemMgr.FreeMemory(tPkg.tTxInfo.pBuf);
	m_cMemMgr.FreeMemory(tPkg.tRxInfo.pBuf);
	LOG_OPR_FMT( bRet,_T("EndWriteTuningFile") );	
	return bRet;
}


//BOOL	CDutOpr::ReadLUT(BUF_INFO* pRcv)
//{
//	return ReadByType(pRcv,_T("ReadLUT"),E_LUT, BSL_CMD_READ_TUNING_MODULE);
//}
//
//BOOL	CDutOpr::WriteLUT(LPBYTE lpBuf,DWORD dwLen)
//{
//	return WriteByType(lpBuf, dwLen,_T("WriteLUT"), E_LUT, BSL_CMD_WRITE_TUNING_MODULE);
//}
//
//BOOL	CDutOpr::ReadHSV(BUF_INFO* pRcv)
//{
//	return ReadByType(pRcv,_T("ReadHSV"), E_HSV, BSL_CMD_READ_TUNING_MODULE);
//}
//
//BOOL	CDutOpr::WriteHSV(LPBYTE lpBuf,DWORD dwLen)
//{
//	return WriteByType(lpBuf, dwLen,_T("WriteHSV"),E_HSV, BSL_CMD_WRITE_TUNING_MODULE);
//}

BOOL	CDutOpr::ReadTuningModule(TUNING_MODULE_E eModule,BUF_INFO* pRcv, CMD_PKT_TYPE eCmdKptType)
{
	return ReadByType(pRcv,_T("ReadTuningModule"), (unsigned short)eModule, (t_cmd)eCmdKptType);
}

BOOL	CDutOpr::WriteTuningModule(TUNING_MODULE_E eModule,LPBYTE lpBuf,DWORD dwLen, CMD_PKT_TYPE eCmdKptType)
{
	return WriteByType(lpBuf, dwLen,_T("WriteTuningModule"), (unsigned short)eModule, (t_cmd)eCmdKptType);
}

BOOL CDutOpr::SendData( PHCMD_PACKAGE* lpPkg,DWORD dwTimeout )
{
	if( NULL == lpPkg || INVALID_HANDLE_VALUE == m_hDiagPhone || FALSE == m_bOpened)
	{
		return FALSE;
	}
	BOOL bRet = FALSE;

	int nRet = SP_SendAndRecvDiagPackage(m_hDiagPhone,
										lpPkg->type,
										lpPkg->subtype,
                                        lpPkg->tTxInfo.pBuf,
                                        lpPkg->tTxInfo.dwBufSize,
                                        lpPkg->type,
                                        lpPkg->subtype,
										lpPkg->tRxInfo.pBuf,
										lpPkg->tRxInfo.dwBufSize,
										(uint32*)&lpPkg->tRxInfo.dwReturned,
										dwTimeout);
	if (SP_OK == nRet 
        && lpPkg->tRxInfo.dwReturned >= PQTOOL_TYPE_LEN 
        && (*(WORD*)(lpPkg->tRxInfo.pBuf)) == (*(WORD*)(lpPkg->tRxInfo.pBuf)))
	{
		lpPkg->tRxInfo.dwReturned -= PQTOOL_TYPE_LEN;
        memmove(lpPkg->tRxInfo.pBuf, lpPkg->tRxInfo.pBuf + PQTOOL_TYPE_LEN, lpPkg->tRxInfo.dwReturned);
		bRet = TRUE;
	}
	return bRet;
}

BOOL CDutOpr::OpenLogFile(LPSTR  lpSN)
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
	_stprintf( szLogFileName, _T("%s\\DutOpr_%s_COM_%04d-%02d-%02d.log"), 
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

void CDutOpr::LogOpr( LPCTSTR lpszOperation, BOOL bSuccess )
{
	if( m_pLogFile != NULL)
	{
		_TCHAR szLog[ MAX_LOG_LEN ] = {0};
		_tcscpy( szLog, lpszOperation );
		_tcscat( szLog, bSuccess ? _T(": Success.") : _T(": Fail.") );
		Log( szLog );
	}    
}

void CDutOpr::LogOprFmt( BOOL bSuccess,LPCTSTR lpszFmt, ... )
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
LPVOID	CDutOpr::GetMemory( ULONG ulSize)
{
	return m_cMemMgr.GetMemory(ulSize);
}
void CDutOpr::FreeData(LPVOID lpData)
{
	m_cMemMgr.FreeMemory(lpData);
}
BOOL CDutOpr::AllocRecvBuffer( DWORD dwSize )
{
	CAutoCS cs(m_csRecvBbuffer);
	if( m_lpReceiveBuffer != NULL )
	{
		if( m_dwBufferSize == dwSize )
		{
			ZeroMemory( m_lpReceiveBuffer, m_dwBufferSize );
			m_dwReceiveLen = 0;
		}
		else
		{
			m_cMemMgr.FreeMemory(m_lpReceiveBuffer);
			m_lpReceiveBuffer = NULL;
			m_dwReceiveLen = 0;
			m_dwBufferSize = 0;            
		}
	}

	if( m_lpReceiveBuffer == NULL )
	{
		m_lpReceiveBuffer = (LPBYTE)m_cMemMgr.GetMemory(dwSize);
		if( m_lpReceiveBuffer == NULL )
			return FALSE;
		m_dwReceiveLen = 0;
		m_dwBufferSize = dwSize;
	}

	return TRUE;
}

LPBYTE CDutOpr::GetRecvBuffer()
{
	return m_lpReceiveBuffer;
}

DWORD CDutOpr::GetRecvBufferSize()
{
	return m_dwReceiveLen;
}

void CDutOpr::FreeRecvBuffer()
{
	CAutoCS cs(m_csRecvBbuffer);
	if( m_lpReceiveBuffer != NULL )
	{
		delete[] m_lpReceiveBuffer;
		m_lpReceiveBuffer = NULL;
		m_dwReceiveLen = 0;    
		m_dwBufferSize = 0;
	}

}

BOOL CDutOpr::ReadByType(BUF_INFO* pRcv,LPCTSTR lpOprName,unsigned short nModuleType, t_cmd nCmdKptType)
{
	BOOL bRet = FALSE;
	DWORD dwTimeout = g_cOHObject.GetTimeout(lpOprName);
	//unsigned short nCmdType = (unsigned short)nCmdKptType;
	DeclarePcmdPkg(tPkg, DIAG_TOOL_CMD, DIAG_PQTOOL_SUBCMD );
	do 
	{	
		tPkg.tTxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		if (NULL == tPkg.tTxInfo.pBuf)	
            break;
		ZeroMemory(tPkg.tTxInfo.pBuf, MAX_PQ_PKG_SIZE);
		
        memcpy(tPkg.tTxInfo.pBuf,                   &nCmdKptType, PQTOOL_TYPE_LEN);
		memcpy(tPkg.tTxInfo.pBuf + PQTOOL_TYPE_LEN, &nModuleType, PQTOOL_MODULETYPE_LEN);
		tPkg.tTxInfo.dwBufSize = PQTOOL_TYPE_LEN + PQTOOL_MODULETYPE_LEN;

		tPkg.tRxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		tPkg.tRxInfo.dwBufSize = MAX_PQ_PKG_SIZE;
		if (NULL == tPkg.tRxInfo.pBuf)			
            break;
		bRet = SendData(&tPkg, dwTimeout);
		if (bRet)
		{
			tPkg.tRxInfo.dwReturned -= PQTOOL_MODULETYPE_LEN;// remove module type
			memmove(tPkg.tRxInfo.pBuf, tPkg.tRxInfo.pBuf + 2, tPkg.tRxInfo.dwReturned);
			memcpy(pRcv,&(tPkg.tRxInfo),sizeof(BUF_INFO));
		}
		else
		{
			m_cMemMgr.FreeMemory(tPkg.tRxInfo.pBuf);
		}

	} while (0);

	m_cMemMgr.FreeMemory(tPkg.tTxInfo.pBuf);
	LOG_OPR_FMT( bRet,_T("ReadByType ( CmdType:%d, OprName: %s, ReadType:%d )"), nCmdKptType, lpOprName,nModuleType );
	return bRet;
}

BOOL CDutOpr::WriteByType(LPBYTE lpBuf,DWORD dwLen,LPCTSTR lpOprName, unsigned short nModuleType, t_cmd nCmdKptType)
{
	BOOL bRet = FALSE;
	LOG_OPR_FMT( TRUE,_T("WriteByType length is %0x"),dwLen); 
	if (NULL == lpBuf || 0 == dwLen || dwLen%4 || dwLen>0x10000 )
	{
		LOG_OPR_FMT( bRet,_T("WriteByType( Invalid parameter) %0x"),dwLen); 
		return FALSE;
	}

	DWORD dwTimeout = g_cOHObject.GetTimeout( lpOprName );
	//unsigned short nCmdType = (unsigned short)BSL_CMD_WRITE_TUNING_MODULE;
	DeclarePcmdPkg(tPkg, DIAG_TOOL_CMD, DIAG_PQTOOL_SUBCMD );
	do 
	{	
		tPkg.tTxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		if (NULL == tPkg.tTxInfo.pBuf)	
            break;
		ZeroMemory(tPkg.tTxInfo.pBuf, MAX_PQ_PKG_SIZE);
		memcpy(tPkg.tTxInfo.pBuf,                                           &nCmdKptType, PQTOOL_TYPE_LEN);
		memcpy(tPkg.tTxInfo.pBuf + PQTOOL_TYPE_LEN,                         &nModuleType, PQTOOL_MODULETYPE_LEN);
		memcpy(tPkg.tTxInfo.pBuf + PQTOOL_TYPE_LEN + PQTOOL_MODULETYPE_LEN, lpBuf,        dwLen);
		tPkg.tTxInfo.dwBufSize = PQTOOL_TYPE_LEN + PQTOOL_MODULETYPE_LEN + dwLen;

		tPkg.tRxInfo.pBuf = (LPBYTE)m_cMemMgr.GetMemory(MAX_PQ_PKG_SIZE);
		tPkg.tRxInfo.dwBufSize = MAX_PQ_PKG_SIZE;
		if (NULL == tPkg.tRxInfo.pBuf)			
            break;

		if (SendData(&tPkg,dwTimeout) && 4 == tPkg.tRxInfo.dwReturned)
		{
			if (0  == (*(DWORD*)(tPkg.tRxInfo.pBuf)))
			{
				bRet = TRUE;
			}	
		}

	} while (0);

	m_cMemMgr.FreeMemory(tPkg.tTxInfo.pBuf);
	m_cMemMgr.FreeMemory(tPkg.tRxInfo.pBuf);
	LOG_OPR_FMT( bRet,_T("WriteByType ( CmdType:%d, OprName: %s, WriteType:%d )"), nCmdKptType, lpOprName, nModuleType );
	return bRet;
}
