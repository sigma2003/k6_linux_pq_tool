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
#include "ICAManager.h"
#import "../../../../Doc/Debug/casdk/ca310/CA200Srvr.dll" no_namespace no_implementation 
#include "LogImp.h"
typedef HRESULT (_stdcall *pfDllGetClassObject) (REFCLSID , REFIID , LPVOID*); 
typedef HRESULT (_stdcall *pfDllCanUnloadNow)(void);


class CCA310Imp;
class CCaEvent : public CCmdTarget
{
	DECLARE_DYNAMIC(CCaEvent)

public:
	CCaEvent();
	virtual ~CCaEvent();

	virtual void OnFinalRelease();

protected:
	DECLARE_MESSAGE_MAP()
	DECLARE_DISPATCH_MAP()
	DECLARE_INTERFACE_MAP()
public:
	void ExeCalZero(void);
	CCA310Imp* pCAOpr;
};

class CCA310Imp : public ICAManager
{
public:
	CCA310Imp(int nCaType);
	virtual ~CCA310Imp(void);
	virtual void ExeCalZero();
	virtual BOOL InitCA(UINT uPortType = 0);
	virtual BOOL Measure(CA_MSR_RET_T& stMsrRet);
    virtual LPCTSTR GetLastErrorMsg();
private:
    int m_nCaType;
	HMODULE		m_hCASrvLib;
	pfDllGetClassObject		m_pfDllGetClassObject; 
	pfDllCanUnloadNow		m_pfDllCanUnloadNow;
	CLogImp m_logImp;
	ICa200Ptr	m_pCa200Obj;	
	ICaPtr		m_pCaObj;
	IMemoryPtr	m_pMemoryObj;
	IProbePtr	m_pProbeObj;

	IProbesPtr	m_pProbesObj;
	ICasPtr		m_pCasObj;
	IDispatch*	m_pIDispatch;
	IOutputProbesPtr m_pOutputProbesObj;
	
    CString m_strLastErrorMsg;
	
	CCaEvent	m_xCAObserver;
	friend class CCaEvent;
	
private:
	BOOL InitCALib();
	void FreeLib();
	BOOL InitComInterface();
};
