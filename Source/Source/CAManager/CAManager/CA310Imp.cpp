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
#include "CA310Imp.h"
#include "Const.h"
#import "../../../../Doc/Debug/casdk/ca310/CA200Srvr.dll" no_namespace implementation_only  
#include <atlconv.h>

CCA310Imp::CCA310Imp(int nCaType)
{
	m_nCaType               = nCaType;
	m_hCASrvLib				= NULL;
	m_pfDllGetClassObject	= NULL; 
	m_pfDllCanUnloadNow		= NULL;
	m_pCa200Obj				= NULL;
	m_pCaObj				= NULL;
	m_pMemoryObj			= NULL;
	m_pProbeObj				= NULL;
	//m_xCAObserver.pCAOpr	= this;
	char strBuff[256];
	itoa(m_nCaType,strBuff,10);
	m_logImp.OpenLogFile(strBuff);
	InitCALib();
	InitComInterface();
}

CCA310Imp::~CCA310Imp(void)
{
	 	//if (m_pCa200Obj)
	 	//{
			//m_pCa200Obj.AutoDisconnect();
	 	//	m_pCa200Obj = NULL;
	 	//}
 	//if(m_pfDllCanUnloadNow && SUCCEEDED(m_pfDllCanUnloadNow()))
 	//{
 	//	FreeLib();
		//m_pfDllGetClassObject	= NULL; 
		//m_pfDllCanUnloadNow		= NULL;
 	//}	

}

BOOL CCA310Imp::InitCALib()
{
	TCHAR szPath[MAX_PATH] = {0};
	_tcscpy(szPath,Utils::GetModuleDir(FALSE).operator LPCTSTR());
     if (E_CA_410 == m_nCaType)
    {
        _tcscat(szPath,_T("\\casdk\\ca410\\CA200Srvr.dll"));
    }
     if (E_CA_310 == m_nCaType || E_CA_210 == m_nCaType)
    {
        _tcscat(szPath,_T("\\casdk\\ca310\\CA200Srvr.dll"));
    }
	m_hCASrvLib = LoadLibrary(szPath);
	if(NULL == m_hCASrvLib)
	{
		CString strErr;
		strErr.Format(_T("Cannot load Channel DLL (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}

	m_pfDllGetClassObject = (pfDllGetClassObject)GetProcAddress(m_hCASrvLib,"DllGetClassObject");
	
	m_pfDllCanUnloadNow = (pfDllCanUnloadNow)GetProcAddress(m_hCASrvLib,"DllCanUnloadNow");
	if(NULL == m_pfDllGetClassObject || NULL == m_pfDllCanUnloadNow)
	{
		CString strErr;
		strErr.Format(_T("Cannot load DllGetClassObject function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return FALSE;
	}
	m_logImp.Log(_T("InitCALib Success"));
	return TRUE;
}

void CCA310Imp::FreeLib()
{
	if(m_hCASrvLib)
	{
		FreeLibrary(m_hCASrvLib);
		m_hCASrvLib = NULL;
	}

}

LPCTSTR CCA310Imp::GetLastErrorMsg()
{
    return m_strLastErrorMsg.GetBuffer(0);
}

//BOOL CCA310Imp::InitCA()
//{
//    BOOL bRet = FALSE;
//    if (m_pCa200Obj)
//    {
//
//        try
//        {
//            m_pCa200Obj->AutoConnect();
//        }
//        catch(_com_error e)
//        {
//            char szMsg[MAX_PATH] = {0};
//            strcpy(szMsg,e.Description());
//            ::MessageBoxA(NULL,szMsg,"CA",MB_OK);
//            return FALSE;
//        }
//        m_pCaObj = m_pCa200Obj->GetSingleCa();
//        m_pProbeObj = m_pCaObj->GetSingleProbe();
//        m_pMemoryObj = m_pCaObj->GetMemory();
//        bRet = TRUE;
//
//    }
//    return bRet;
//}

BOOL CCA310Imp::InitCA(UINT uPortType /*= 0*/)
{

	m_logImp.Log(_T("InitCA E"));
	BOOL bRet = FALSE;
	if (m_pCa200Obj)
	{ 
		try
		{
			if (!FAILED(m_pCa200Obj->AutoConnect()))
            {
				m_logImp.Log( _T("InitCA After AutoConnect"));
                m_pCaObj = m_pCa200Obj->GetSingleCa();
                if (m_pCaObj != NULL)
                {
					m_logImp.Log( _T("InitCA After GetSingleCa"));
                    m_pProbeObj  = m_pCaObj->GetSingleProbe();
                    m_pMemoryObj = m_pCaObj->GetMemory();

                    if (E_CA_410 == m_nCaType)
                    {
                        m_pCaObj->CalZero();
						m_logImp.Log( _T("InitCA After CalZero For CA410"));
                    }
                }
		    }
        }
		catch(_com_error e)
		{
			char szMsg[MAX_PATH] = {0};
			strcpy(szMsg, e.Description());
			//::MessageBoxA(NULL,szMsg,"CA",MB_OK);
			m_logImp.LogOprFmt(FALSE,_T("InitCA error: %s"),szMsg);
			return FALSE;
		}
        catch(...)
        {
			m_logImp.Log( _T("InitCA catch others"));
            return FALSE;
        }

        

        /*CString strCnfig;
        strCnfig.Format(_T("%d"), uPortType + 1);
        CString strBid;
        strBid.Format(_T("P%d"), uPortType + 1);

        long lcan = uPortType + 1;
        _bstr_t strcnfig(strCnfig.GetBuffer(0));
        long lprt = uPortType;
        long lbr  = 38400;
        _bstr_t strprbid(strBid.GetBuffer(0));
        _variant_t vprbid(strBid.GetBuffer(0));

        try
        {
            m_pCa200Obj->SetConfiguration(lcan, strcnfig, lprt, lbr);
        }
        catch(_com_error e)
        {
            char  szMsg[MAX_PATH]  = {0};
            TCHAR sztMsg[MAX_PATH] = {0};
            strcpy(szMsg, e.Description());
            Utils::CharToTchar(szMsg, sztMsg);
            m_strLastErrorMsg.Format(_T("HR:0x%08x MSG:%s"), e.Error(), sztMsg);
            return FALSE;
        }

        m_pCasObj          = m_pCa200Obj->Cas;
        m_pCaObj           = m_pCasObj->ItemOfNumber[lcan];
        m_pOutputProbesObj = m_pCaObj->OutputProbes;
        m_pOutputProbesObj->RemoveAll();
        m_pOutputProbesObj->Add(strprbid);
        m_pProbeObj  = m_pOutputProbesObj->Item[vprbid];
        m_pMemoryObj = m_pCaObj->Memory;*/
		bRet = TRUE;
	}
	return bRet;
}

BOOL CCA310Imp::Measure(CA_MSR_RET_T& stMsrRet)
{
	m_logImp.LogOprFmt(TRUE,_T("Measure with m_pCaObj %d - m_pProbeObj %d"),m_pCaObj,m_pProbeObj);
	BOOL bRet = FALSE;
	if (m_pCaObj && m_pProbeObj)
	{
		m_pCaObj->Measure(0);
		
		stMsrRet.sy = m_pProbeObj->sy;
		stMsrRet.sx = m_pProbeObj->sx;
		stMsrRet.Lv = m_pProbeObj->Lv;
		stMsrRet.lT = m_pProbeObj->T;
		bRet = TRUE;
	}
	return bRet;
	
}
BOOL CCA310Imp::InitComInterface()
{
	BOOL bRet = FALSE;
	do 
	{
		if (NULL == m_pfDllGetClassObject)	break;
		IClassFactory* pCf= NULL;   
		HRESULT hr=(m_pfDllGetClassObject)(__uuidof(Ca200), IID_IClassFactory, (void**)&pCf);  

		if (SUCCEEDED(hr) && pCf)   
		{
   
			hr = pCf->CreateInstance(NULL, __uuidof(ICa200), (void**)&m_pCa200Obj); 

			if (SUCCEEDED(hr) && (m_pCa200Obj != NULL))   
			{ 
				Sleep(1000);
				/*long lcan = 1;
				_bstr_t strcnfig(_T("1"));
				long lprt = PORT_USB;
				long lbr = 38400;
				_bstr_t strprbid(_T("P1"));
				_variant_t vprbid(_T("P1"));

				try{
					m_pCa200Obj->SetConfiguration(lcan, strcnfig, lprt, lbr);
				}
				catch(_com_error e){
					CString strerr;
					strerr.Format(_T("HR:0x%08x\nMSG:%s"), e.Error(), (LPCSTR)e.Description());
					//AfxMessageBox((LPCSTR)strerr);
					return FALSE;
				}
				m_pCasObj = m_pCa200Obj->Cas;
				m_pCaObj = m_pCasObj ->ItemOfNumber[lcan];
				m_pOutputProbesObj = m_pCaObj ->OutputProbes;
				m_pOutputProbesObj ->RemoveAll();
				m_pOutputProbesObj ->Add(strprbid);
				m_pProbeObj = m_pOutputProbesObj ->Item[vprbid];
				m_pMemoryObj = m_pCaObj->Memory;

				m_pCaObj->SyncMode = SYNC_NTSC;
				m_pCaObj->AveragingMode = AVRG_FAST;
				m_pCaObj->SetAnalogRange(2.5, 2.5);
				m_pCaObj->DisplayMode = DSP_LXY;
				m_pCaObj->DisplayDigits = DIGT_4;
				m_pMemoryObj->ChannelNO = 0;

				m_dwCk = 0;*/
				bRet = TRUE;
			}
		}
	} while (0);
	m_logImp.LogOpr( _T("InitComInterface"),bRet);
	return bRet;
}

void CCA310Imp::ExeCalZero()
{
	try
	{
		if (m_pCaObj)
		{
			m_pCaObj->CalZero();
		}
	}
	catch(_com_error e)
	{
		CString strerr;
		strerr.Format(_T("HR:0x%08x\nMSG:%s"), e.Error(), (LPCSTR)e.Description());
		// AfxMessageBox(strerr);
		m_logImp.LogOprFmt(FALSE,_T("ExeCalZero error: %s"),strerr);
		return;
	}

}