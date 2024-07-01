/*
*SPDX-FileContributor:  Connect implementation, modify the read/write register function.
*/
#include "StdAfx.h"
#include "ColorAdjustTool.h"
#include "Connect.h"
#include "math.h"
//extern CMainFrame *g_pMainFrame;

CFrmConnect *g_CFrmConnect = NULL;

CFrmConnect::CFrmConnect(void)
{
	g_CFrmConnect = (CFrmConnect *)this;
	memset(&m_nConnectionCfg, 0, sizeof(CONNECTION_CONFIG));
	m_bTvConnect = FALSE;
}

CFrmConnect::~CFrmConnect(void)
{

}

BOOL CFrmConnect::LoadPQKernelLib()
{
	char szPath[MAX_PATH] = {0};
	#ifdef _DEBUG
		GetExeFilePath(szPath, "PQKernelD.dll", MAX_PATH);
	#else
		GetExeFilePath(szPath, "PQKernel.dll", MAX_PATH);
	#endif
	pKernel = LoadLibrary(szPath);
	if(NULL == pKernel)
	{
		CString strErr;
		strErr.Format(_T("Cannot load Channel DLL (%s),ErrorCode=0x%X."), szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfInitialize = (pfInitialize)GetProcAddress(pKernel,"Initialize");
	if (!m_pfInitialize)
	{
		CString strErr;
		strErr.Format(_T("Cannot load Initialize function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfUnInitialize = (pfUnInitialize)GetProcAddress(pKernel,"UnInitialize");
	if (!m_pfUnInitialize)
	{
		CString strErr;
		strErr.Format(_T("Cannot load UnInitialize function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfConnectDut = (pfConnectDut)GetProcAddress(pKernel,"ConnectDut");
	if (!m_pfConnectDut)
	{
		CString strErr;
	
		strErr.Format(_T("Cannot load ConnectDut function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfConnectCa = (pfConnectCa)GetProcAddress(pKernel,"ConnectCa");
	if (!m_pfConnectCa)
	{
		CString strErr;
		strErr.Format(_T("Cannot load ConnectCa function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfDisConnectDut = (pfDisConnectDut)GetProcAddress(pKernel,"DisConnectDut");
	if (!m_pfDisConnectDut)
	{
		CString strErr;
		strErr.Format(_T("Cannot load DisConnectDut function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfDisConnectCa = (pfDisConnectCa)GetProcAddress(pKernel,"DisConnectCa");
	if (!m_pfDisConnectCa)
	{
		CString strErr;
		strErr.Format(_T("Cannot load DisConnectCa function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfGetDutInfo = (pfGetDutInfo)GetProcAddress(pKernel,"GetDutInfo");
	if (!m_pfGetDutInfo)
	{
		CString strErr;
		strErr.Format(_T("Cannot load GetDutInfo function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfReadTuningModule = (pfReadTuningModule)GetProcAddress(pKernel,"ReadTuningModule");
	if (!m_pfReadTuningModule)
	{
		CString strErr;
		strErr.Format(_T("Cannot load ReadTuningModule function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfWriteTuningModule = (pfWriteTuningModule)GetProcAddress(pKernel,"WriteTuningModule");
	if (!m_pfWriteTuningModule)
	{
		CString strErr;
		strErr.Format(_T("Cannot load WriteTuningModule function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfReadTuningModule = (pfReadTuningModule)GetProcAddress(pKernel,"ReadTuningModule");
	if (!m_pfReadTuningModule)
	{
		CString strErr;
		strErr.Format(_T("Cannot load ReadTuningModule function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfReadRegByAddr = (pfReadRegByAddr)GetProcAddress(pKernel,"ReadRegByAddr");
	if (!m_pfReadRegByAddr)
	{
		CString strErr;
		strErr.Format(_T("Cannot load ReadRegByAddr function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfWriteRegByAddr = (pfWriteRegByAddr)GetProcAddress(pKernel,"WriteRegByAddr");
	if (!m_pfWriteRegByAddr)
	{
		CString strErr;
		strErr.Format(_T("Cannot load WriteRegByAddr function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfWriteTuningXML = (pfWriteTuningXML)GetProcAddress(pKernel,"WriteTuningXML");
	if (!m_pfWriteTuningXML)
	{
		CString strErr;
		strErr.Format(_T("Cannot load WriteTuningXML function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfCali = (pfCali)GetProcAddress(pKernel,"Cali");
	if (!m_pfCali)
	{
		CString strErr;
		strErr.Format(_T("Cannot load Cali function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}
// 	m_pfkeystoeSwTop = (pfkeystoeSwTop)GetProcAddress(pKernel,"keystoeSwTop");
// 	if (!m_pfkeystoeSwTop)
// 	{
// 		CString strErr;
// 		strErr.Format(_T("Cannot load keystoeSwTop function (%s),ErrorCode=0x%X."),szPath,GetLastError());
// 		AfxMessageBox(strErr);
// 		return FALSE;
// 	}
	return TRUE;
}

void CFrmConnect::InitPQKernel()
{
	m_pfInitialize();
}

void CFrmConnect::UnInitPQKernel()
{
	m_pfUnInitialize();	
}

void CFrmConnect::FreePQKernelLib()
{
	if(!pKernel)
	{
		FreeLibrary(pKernel);
	}
	return;
}

BOOL CFrmConnect::ConnectTV(DWORD ConnectionType, DWORD Port, DWORD Baudrate, DWORD SocketIP, DWORD SocketPort)
{
	m_nConnectionCfg.m_nConnectionType = ConnectionType;
	m_nConnectionCfg.dwPort = Port;
	m_nConnectionCfg.dwBaudrate = Baudrate;
	m_nConnectionCfg.dwSocketIP = SocketIP;
	m_nConnectionCfg.dwSocketPort = SocketPort;

	BOOL bRet = m_pfConnectDut(&m_nConnectionCfg);
    return bRet;
}

BOOL CFrmConnect::GetDutInfo(DUT_INFO* pRcv)
{
	BOOL ret_dut = m_pfGetDutInfo(pRcv);//TRUE for success
	return ret_dut;
}

VOID CFrmConnect::WriteRegByAddr(DWORD dwRegAddr, DWORD dwRegData)
{
	DebugLogPrint("WriteRegByAddr(0x%08x, 0x%08x)\r\n", dwRegAddr, dwRegData);
	CString stInfo;
	BOOL bRet = m_pfWriteRegByAddr(dwRegAddr, dwRegData);
	stInfo.Format(_T("WriteRegByAddr( RegData:%u, RegAddr:0x%08X)"), dwRegData, dwRegAddr);
	if(!bRet) 
	{
		AfxMessageBox(stInfo, MB_ICONERROR);
	}
}

DWORD CFrmConnect::ReadRegByAddr(DWORD dwRegAddr)
{
	CString stInfo;
	DWORD  dwRegData = 0;
	BOOL bRet = m_pfReadRegByAddr(dwRegAddr, &dwRegData);
	stInfo.Format(_T("ReadRegByAddr( RegAddr:0x%08X)"), dwRegAddr);
	DebugLogPrint("ReadRegByAddr(0x%08x, 0x%08x)\r\n", dwRegAddr, dwRegData);
	if(!bRet)
	{
		AfxMessageBox(stInfo, MB_ICONERROR);
	}
	return dwRegData;
}

DWORD CFrmConnect::ReadByteByAddr(DWORD dwRegAddr)
{
	unsigned char remainder = dwRegAddr%4;
	unsigned long tempAdr = dwRegAddr-remainder;
	DWORD dwMask = 0xffffffff;
	BYTE startBit = remainder*8, endBit = startBit+7;

	dwMask = (dwMask >> startBit) << startBit;
	dwMask = (dwMask << (31-endBit)) >> (31-endBit);

	DWORD dwRegData = 0;
	dwRegData = ReadRegByAddr(tempAdr);
	DebugLogPrint("ReadByteByAddr(0x%08x, 0x%08x)\r\n", dwRegAddr, dwRegData);
	return (dwRegData & dwMask);
}

DWORD CFrmConnect::ReadMaskByAddr(DWORD dwRegAddr, int nStartBit, int nEndBit)
{
	DebugLogPrint("ReadMaskByAddr(0x%08x, %d %d)\r\n", dwRegAddr, nStartBit, nEndBit);
	DWORD dwMask = 0xffffffff;
	dwMask = (dwMask >> nStartBit) << nStartBit;
	dwMask = (dwMask << (31-nEndBit)) >> (31-nEndBit); 
	return ReadRegByAddr(dwRegAddr)&dwMask;
}

void CFrmConnect::WriteByteByAddr(DWORD dwRegAddr, DWORD dwRegData)
{
	DebugLogPrint("WriteRegByAddr(0x%08x, 0x%08x)\r\n", dwRegAddr, dwRegData);
	unsigned long tempAdr, tempData;
	unsigned char remainder = dwRegAddr%4;
	DWORD dwMask = 0xffffffff;
	BYTE startBit = remainder*8, endBit = startBit+7;

	dwMask = (dwMask >> startBit) << startBit;
	dwMask = (dwMask << (31-endBit)) >> (31-endBit);

	tempAdr = dwRegAddr-remainder;
	tempData = ReadRegByAddr(tempAdr);
	WriteRegByAddr(tempAdr,(tempData & (~dwMask))+(dwRegData<<startBit));
}

DWORD CFrmConnect::ReadMaskByAddrInverse(DWORD ulAddress, int nStartBit, int nEndBit)
{
	DebugLogPrint("ReadMaskByAddrInverse(0x%08x, %d %d)\r\n", ulAddress, nStartBit, nEndBit);
	DWORD dwMask = 0xffffffff;
	dwMask = (dwMask >> nStartBit) << nStartBit;
	dwMask = (dwMask << (31-nEndBit)) >> (31-nEndBit); 
	return ReadRegByAddr(ulAddress)&(~dwMask);
}

DWORD CFrmConnect::ReadByteMaskByAddr(DWORD ulAddress, int nStartBit, int nEndBit)
{
	DebugLogPrint("ReadByteMaskByAddr(0x%08x, %d %d)\r\n", ulAddress, nStartBit, nEndBit);
	DWORD dwMask = 0xff;
	dwMask = (dwMask >> nStartBit) << nStartBit;
	dwMask = (dwMask << (7-nEndBit)) >> (7-nEndBit);
	return ReadByteByAddr(ulAddress)&dwMask;
}

DWORD CFrmConnect::ReadByteMaskByAddrInverse(DWORD ulAddress, int nStartBit, int nEndBit)
{
	DebugLogPrint("ReadByteMaskByAddrInverse(0x%08x, %d %d)\r\n", ulAddress, nStartBit, nEndBit);
	DWORD dwMask = 0xff;
	dwMask = (dwMask >> nStartBit) << nStartBit;
	dwMask = ((dwMask << (7-nEndBit))& 0x000000ff) >> (7-nEndBit);
	return ReadByteByAddr(ulAddress)&(~dwMask);
}