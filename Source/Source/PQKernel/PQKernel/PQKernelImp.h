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
#include "IPQKernel.h"
#include "PQOprObserver.h"
#include "GammaCalibration.h"
#include "MeasureProc.h"
#include "PQTuningParmDefine.h"

class CPQKernelImp : public IPQKernel
{
public:
	CPQKernelImp(void);
	virtual ~CPQKernelImp(void);
	virtual void	RegisterUIInterface(IUIInterface* pUIInterface);
	//virtual UINT	Initialize(LPVOID pDutArgument, BOOL bRcvThread, LPCVOID pReceiver);
	virtual UINT	Initialize(LPVOID pDutArgument, BOOL bConnectCa = TRUE);
    virtual UINT    InitializeCa(UINT uPortType = 0, int nCaType = E_CA_310);
    virtual UINT    InitializeDut(LPVOID pDutArgument);
    virtual LPVOID	GetMemory( ULONG ulSize);
	virtual void	FreeData(LPVOID lpData);
	
    virtual int     UpdateCurStation(LPCSTR lpszCurrStation, BOOL bPASS, LPCSTR lpszFailDescription);
    virtual int     CheckPreStation(LPCSTR lpszCurrStation, LPCSTR lpszPrevStation);
    virtual BOOL	GetDutInfo(BUF_INFO* pRcv);
	virtual BOOL	SetPattern(DWORD dwGray);
	virtual BOOL	ReadRegByAddr(DWORD dwRegAddr,DWORD* pRegData);
	virtual BOOL	WriteRegByAddr(DWORD dwRegAddr,DWORD dwRegData);

	/* Tuning file operation */
	virtual UINT	ReadTuningFile(LPCTSTR lpFile);
	virtual UINT	WriteTuningFile(LPCTSTR lpFile);

	///* LUT operation */
	//virtual BOOL	ReadLUT(BUF_INFO* pRcv);
	//virtual BOOL	WriteLUT(LPBYTE lpBuf,DWORD dwLen);

	///* HSV operation */
	//virtual BOOL	ReadHSV(BUF_INFO* pRcv);
	//virtual BOOL	WriteHSV(LPBYTE lpBuf,DWORD dwLen);

	/* Common Tuning Module operation */
	virtual BOOL ReadTuningModule(TUNING_MODULE_E e_module, BUF_INFO* pRcv, CMD_PKT_TYPE eCmdKptType = BSL_CMD_READ_TUNING_MODULE);
	virtual BOOL WriteTuningModule(TUNING_MODULE_E e_module, LPBYTE lpBuf, DWORD dwLen, CMD_PKT_TYPE eCmdKptType = BSL_CMD_WRITE_TUNING_MODULE);
    
    /* Ambient Light */
    virtual BOOL ReadAmbientLight(BUF_INFO* pRcv);

	//Calibration 
	virtual void Cali(int eCaliType, DWORD dwGray, float* pdx, float* pdy, float* pdY, long*lT);
	virtual void	SetPonit(CALI_TYPE eCaliType, DWORD* pPionts, DWORD dwPointCount);
	virtual BOOL	StartCali(CALI_TYPE eCaliType, LPVOID lpPara = NULL);
	virtual void	StopCali(CALI_TYPE eCaliType);

	virtual void	Uninitialize();

	virtual void	UninitializeCa();

    void Log(LPCTSTR lpszLog);



private:
	ICAManager*		m_pCA;
	CDutOpr			m_cDutOpr;
	IUIInterface*   m_pfUIInterface;
	volatile BOOL	m_bStopOpr;

	CGammaCalibration	m_cGammaCali;
    CMeasureProc		m_clMeasureProc;

	CMemoryMgr		m_cMemMgr;
	CPQOprObserver	m_cObserver;
	BOOL			m_bCAInitOK;

private:
	BOOL ReadCfgDataToFile(HANDLE hFile);
	BOOL WriteCfgDataToDut(HANDLE hFile);
};
