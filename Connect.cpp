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

	m_pfCali = (pfCali)GetProcAddress(pKernel, "Cali");
	if (!m_pfCali)
	{
		CString strErr;
		strErr.Format(_T("Cannot load Cali function (%s),ErrorCode=0x%X."), szPath, GetLastError());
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

	m_pfRegisterUIInterface = (pfRegisterUIInterface)GetProcAddress(pKernel, "RegisterUIInterface");
	if (!m_pfRegisterUIInterface)
	{
		CString strErr;
		strErr.Format(_T("Cannot load RegisterUIInterface function (%s),ErrorCode=0x%X."), szPath, GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfSetPonit = (pfSetPonit)GetProcAddress(pKernel, "SetPonit");
	if (!m_pfSetPonit)
	{
		CString strErr;
		strErr.Format(_T("Cannot load SetPonit function (%s),ErrorCode=0x%X."), szPath, GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfStartCali = (pfStartCali)GetProcAddress(pKernel, "StartCali");
	if (!m_pfSetPonit)
	{
		CString strErr;
		strErr.Format(_T("Cannot load StartCali function (%s),ErrorCode=0x%X."), szPath, GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfStopCali = (pfStopCali)GetProcAddress(pKernel, "StopCali");
	if (!m_pfSetPonit)
	{
		CString strErr;
		strErr.Format(_T("Cannot load StopCali function (%s),ErrorCode=0x%X."), szPath, GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfCalibrateHsvRgbLutN6pro = (pfCalibrateHsvRgbLutN6pro)GetProcAddress(pKernel, "CalibrateHsvRgbLutN6pro");
	if (!m_pfCalibrateHsvRgbLutN6pro)
	{
		CString strErr;
		strErr.Format(_T("Cannot load CalibrateHsvRgbLutN6pro function (%s),ErrorCode=0x%X."), szPath, GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfCalibrateHsvRgb = (pfCalibrateHsvRgb)GetProcAddress(pKernel, "CalibrateHsvRgb");
	if (!m_pfCalibrateHsvRgb)
	{
		CString strErr;
		strErr.Format(_T("Cannot load CalibrateHsvRgb function (%s),ErrorCode=0x%X."), szPath, GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfOpenBin = (pfOpenBin)GetProcAddress(pKernel, "Openbin");
	if (!m_pfOpenBin)
	{
		CString strErr;
		strErr.Format(_T("Cannot load Openbin function (%s),ErrorCode=0x%X."), szPath, GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}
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

BOOL CFrmConnect::RegisterUIInterface(PY_OUTPUT_TEXT pPyOutputText, PY_UPDATE_PROGRESS pPyUpdateProgress, PY_TRANSFER_DATA pPyTransferData)
{
	DebugLogPrint("RegisterUIInterface(0x%08x, 0x%08x, 0x%08x)\r\n", pPyOutputText, pPyUpdateProgress, pPyTransferData);
	BOOL bRet = m_pfRegisterUIInterface(pPyOutputText, pPyUpdateProgress, pPyTransferData);
	return bRet;
}

VOID CFrmConnect::SetPoint(int nType, LPVOID lpPoints, int nCount)
{
	DebugLogPrint("SetPoint(%d, 0x%08x, %d)\r\n", nType, lpPoints, nCount);
	m_pfSetPonit(nType, lpPoints, nCount);
}

BOOL CFrmConnect::StartCali(int nType, LPVOID lpPara)
{
	DebugLogPrint("StartCali(%d, 0x%08x)\r\n", nType, lpPara);
	BOOL bRet = m_pfStartCali(nType, lpPara);
	return bRet;
}

VOID CFrmConnect::StopCali(int nType)
{
	DebugLogPrint("StopCali(%d)\r\n", nType);
	m_pfStopCali(nType);
}

VOID CFrmConnect::CalibrateHsvRgb(LPVOID pMeasureBuf, int nMeasureCount, LPVOID pTargetBuf, LPVOID pCheckBuf, LPVOID pDataOut)
{
	DebugLogPrint("CalibrateHsvRgb(0x%08x, %d, 0x%08x, 0x%08x, 0x%08x)\r\n", pMeasureBuf, nMeasureCount, pTargetBuf, pCheckBuf, pDataOut);
	m_pfCalibrateHsvRgb(pMeasureBuf, nMeasureCount, pTargetBuf, pCheckBuf, pDataOut);
}

VOID CFrmConnect::CalibrateHsvRgbLutN6pro(LPVOID pFlag, LPVOID pHSV, LPVOID pCali, LPVOID pSCP, LPVOID pLut)
{
	DebugLogPrint("CalibrateHsvRgbLutN6pro(0x%08x, 0x%08x, 0x%08x, 0x%08x, 0x%08x)\r\n", pFlag, pHSV, pCali, pSCP, pLut);
	m_pfCalibrateHsvRgbLutN6pro(pFlag, pHSV, pCali, pSCP, pLut);
}

VOID CFrmConnect::OpenBin(LPVOID pBuf, int bintype)
{
	DebugLogPrint("OpenBin(0x%08x, %d)\r\n", pBuf, bintype);
	m_pfOpenBin(pBuf, bintype);
}