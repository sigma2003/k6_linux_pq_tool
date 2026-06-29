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
#include "GammaCalibration.h"
#include "OptionHelpper.h"
#include <math.h>

extern COptionHelpper g_cOHObject;

CGammaCalibration::CGammaCalibration(void) 
{
	m_agGammaData.RemoveAll();
}

CGammaCalibration::~CGammaCalibration(void)
{
}

void CGammaCalibration::Cali(int eCaliType, DWORD dwGray, float* pdx, float* pdy, float* pdY, long*lT)
{
    TCHAR szInfo[MAX_PATH] = {0};
	if (NULL == m_pObserver || NULL == m_pObserver->m_pCAOprHelper || NULL == m_pObserver->m_pDutOprHelper)
	{
		if (m_pObserver)
		{
			//m_pObserver->Text_Output(_T("Invalid parameter."), eUI_TEXT_ERROR);
			_stprintf(szInfo,_T("Invalid parameter."));
			m_pObserver->m_pDutOprHelper->Log(szInfo);
		}
		return;		
	}

	if(m_pObserver->m_pCAOprHelper && !m_pObserver->m_bCAInitOK)
	{
		m_pObserver->m_bCAInitOK = m_pObserver->m_pCAOprHelper->InitCA();
		if (!m_pObserver->m_bCAInitOK)
		{
			_stprintf(szInfo,_T("Unable to access CA equipment."));
			m_pObserver->m_pDutOprHelper->Log(szInfo);
			return;
		}
	}

    if (m_pObserver->m_pDutOprHelper->IsOpened())
	{
		TCHAR szInfo[MAX_PATH] = {0};
		CA_MSR_RET_T stMsrResult;
		if (measureGray(stMsrResult,dwGray))
		{
			*pdx = stMsrResult.sx;
			*pdy = stMsrResult.sy;
			*pdY = stMsrResult.Lv;
			*lT = stMsrResult.lT;
		}
	}
}

BOOL CGammaCalibration::measureGray(CA_MSR_RET_T &stMsrResult,DWORD dwGray)
{
	CString strMsg;
    TCHAR szInfo[MAX_PATH] = {0};
	//if (!m_pObserver->m_pDutOprHelper->SetPattern(dwGray))
	//{
	//	_stprintf(szInfo,_T("Set Pattern Failed"));
	//	m_pObserver->m_pDutOprHelper->Log(szInfo);
	//	return FALSE;
	//}
	/*Sleep(100);*/
	if (!m_pObserver->m_pCAOprHelper->Measure(stMsrResult))
	{
		_stprintf(szInfo,_T("Measure Failed"));
		m_pObserver->m_pDutOprHelper->Log(szInfo);
		return FALSE;
	}
	_stprintf(szInfo,_T("Measure Gray(%d, %d, %d) %.4f,%.4f,%.4f,%.4f"), 
		GetRValue(dwGray), GetGValue(dwGray), GetBValue(dwGray),stMsrResult.sx, stMsrResult.sy, stMsrResult.Lv,stMsrResult.lT);
	m_pObserver->m_pDutOprHelper->Log(szInfo);
	return TRUE;
}

void CGammaCalibration::SetPonit(DWORD* pPionts, DWORD dwPointCount)
{
	m_grayArray.RemoveAll();
	if (pPionts)
	{
		for (unsigned int i = 0; i < dwPointCount; ++i)
		{
			DWORD dwGray = *(DWORD*)(pPionts + i);
			m_grayArray.Add(dwGray);
		}
	}
}

