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
#include "PhoneCommand.h"
#include "MemoryMgr.h"
#include "LogImp.h"

#define DIAG_TOOL_CMD			(0x5D)
#define DIAG_PQTOOL_SUBCMD		(0x01)

#define	DIAG_WAIT_TIME			(3000)
#define MAX_PQ_PKG_SIZE			(0x10000)  // 64K
#define PQTOOL_TYPE_LEN			(4)
#define PQTOOL_MODULETYPE_LEN   (2)

enum
{
	UART_TYPE = 0,
	ETHERNET_TYPE = 1,
	USB_TYPE = 2,
};

struct PHCMD_PACKAGE
{
	unsigned char type;
	unsigned char subtype;
	BUF_INFO tTxInfo;	// Send Package data
	BUF_INFO tRxInfo;	// Rev data
};

#define DeclarePcmdPkg(_tPkg, _cmd, _subcmd)     \
	PHCMD_PACKAGE _tPkg;			\
	_tPkg.type		= _cmd;        \
	_tPkg.subtype	= _subcmd;  

class CDutOpr : public CLogImp
{
public:
	CDutOpr(void);
	virtual ~CDutOpr(void);
	BOOL Open(DWORD m_nConnectionType, DWORD dwPort, DWORD dwBaudrate, DWORD dwSocketIP, DWORD dwSocketPort);
    int     CheckPreStation(LPCSTR lpszCurrStation, LPCSTR lpszPrevStation);
    int     UpdateCurStation(LPCSTR lpszCurrStation, BOOL bPASS, LPCSTR lpszFailDescription);
    BOOL	GetDutInfo(BUF_INFO* pRcv);
	BOOL	SetPattern(DWORD dwGray);
    BOOL	SetBackLight(DWORD dwBL);
	BOOL	ReadRegByAddr(DWORD dwRegAddr,DWORD* pRegData);
	BOOL	WriteRegByAddr(DWORD dwRegAddr,DWORD dwRegData);
	BOOL	ReadRegByAddr(BUF_INFO* pRcv,DWORD dwRegAddr,DWORD dwCount = 1);
	BOOL	WriteRegByAddr(LPBYTE lpRegBuf,DWORD dwLen,DWORD dwCount = 1);
	
	/* Tuning file operation */
	BOOL	StartReadTuningFile(DWORD& dwFileSize);
	BOOL	MidstReadTuningFile(DWORD dwLength,DWORD dwOffset,BUF_INFO* pRcv);
	BOOL	EndReadTuningFile();

	BOOL	StartWriteTuningFile(DWORD dwFileSize);
	BOOL	MidstWriteTuningFile(LPBYTE lpBuf,DWORD dwLen);
	BOOL	EndWriteTuningFile();

	/* LUT operation */
	BOOL	ReadLUT(BUF_INFO* pRcv);
	BOOL	WriteLUT(LPBYTE lpBuf,DWORD dwLen);

	/* HSV operation */
	//virtual BOOL	ReadHSV(BUF_INFO* pRcv);
	//virtual BOOL	WriteHSV(LPBYTE lpBuf,DWORD dwLen);

	/* Common Tuning Module operation */
	virtual BOOL	ReadTuningModule(TUNING_MODULE_E e_module,BUF_INFO* pRcv, CMD_PKT_TYPE eCmdKptType);
	virtual BOOL	WriteTuningModule(TUNING_MODULE_E e_module,LPBYTE lpBuf,DWORD dwLen, CMD_PKT_TYPE eCmdKptType);

    virtual BOOL	ReadAmbientLight(BUF_INFO* pRcv);
    void	Close();
	BOOL    IsOpened(){ return m_bOpened;}

	LPVOID	GetMemory( ULONG ulSize);
	void	FreeData(LPVOID lpData);

	BOOL   AllocRecvBuffer( DWORD dwSize );
	LPBYTE GetRecvBuffer( ); 
	DWORD  GetRecvBufferSize();
	void   FreeRecvBuffer();  

	void	LogOprFmt(BOOL bSuccess,LPCTSTR lpszFmt, ...); 
protected:
 	virtual BOOL   OpenLogFile(LPSTR  lpSN);    
	void   LogOpr( LPCTSTR lpszOperation, BOOL bSuccess = FALSE );
	
private:
	SP_HANDLE   m_hDiagPhone;
	BOOL		m_bOpened;
	LPBYTE      m_pOutData;
	LPBYTE      m_lpReceiveBuffer;
	DWORD       m_dwReceiveLen;
	DWORD       m_dwBufferSize;

	CMemoryMgr	  m_cMemMgr;

	CRITICAL_SECTION    m_csRecvBbuffer;
	CRITICAL_SECTION    m_csOprDut;

private:
	BOOL ReadByType(BUF_INFO* pRcv,LPCTSTR lpOprName,unsigned short nModuleType, t_cmd nCmdKptType);
	BOOL WriteByType(LPBYTE lpBuf,DWORD dwLen,LPCTSTR lpOprName,unsigned short nModuleType, t_cmd nCmdKptType);
	BOOL SendData( PHCMD_PACKAGE* lpPkg,DWORD dwTimeout = 1000);
};
