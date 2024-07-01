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
#include "MeasureProc.h"
#include "OptionHelpper.h"
#include <math.h>
#include <vector>

//int g_measureindex = 0;
//float x[] = {0.1979f,
//             0.3053f,
//             0.5328f,
//             0.4448f,
//             0.3687f,
//             0.3158f};
//float y[] = {0.1290f,
//             0.5052f,
//             0.3253f,
//             0.4954f,
//             0.2411f,
//             0.3324f};
//float lv[] = {27.851f,
//              111.598f,
//              57.608f,
//              277.159f,
//              92.846f,
//              414.647f};

using namespace std;

extern COptionHelpper g_cOHObject;

CMeasureProc::CMeasureProc(void)
            : m_nDelayTimeMeasure(300)
            , m_nDelayTimeSetPattern(300)
{
	m_blArray.RemoveAll();
}

CMeasureProc::~CMeasureProc(void)
{
}

BOOL CMeasureProc::StartImp(LPVOID /*lpPara*/)
{
	if (NULL == m_pObserver || NULL == m_pObserver->m_pCAOprHelper || NULL == m_pObserver->m_pDutOprHelper)
	{
		return FALSE;
	}

	if (m_pObserver->m_pCAOprHelper && !m_pObserver->m_bCAInitOK)
	{
		m_pObserver->m_bCAInitOK = m_pObserver->m_pCAOprHelper->InitCA();
		if (!m_pObserver->m_bCAInitOK)
		{
			m_pObserver->Text_Output(_T("Unable to access CA equipment."),eUI_TEXT_ERROR);
			return FALSE;
		}
	}

    m_nDelayTimeMeasure    = g_cOHObject.GetSettingsInt(_T("DelayTime"), _T("Measure"));
    m_nDelayTimeSetPattern = g_cOHObject.GetSettingsInt(_T("DelayTime"), _T("SetPattern"));

	StopImp();
	m_bStopThread = FALSE;
	if (!CThread::start())
	{
		m_bStopThread = TRUE;
		return FALSE;
	}
	else
	{
		return TRUE;
	}
}

void CMeasureProc::run(void)
{
    //g_measureindex = 0;

    TCHAR szInfo[MAX_PATH] = {0};

    doTextOut(_T("Measure Start"));
    m_pObserver->Progress_Update(PROG_BEGIN, eUI_PROGRESS_MEASURE);
    
    int nIndex = 0;
    int nCount = m_grayArray.GetSize();
    m_pObserver->Progress_Update(1, eUI_PROGRESS_MEASURE);
    DWORD dwBufSize = sizeof(MSR_TEST_DATA);
    LPBYTE lpBuf = (LPBYTE)(m_pObserver->m_pDutOprHelper->GetMemory(dwBufSize));
    while(!m_bStopThread && nIndex < nCount && m_pObserver->m_pDutOprHelper->IsOpened())
    {
        MSR_TEST_DATA tMsrData;
        tMsrData.dwColor = m_grayArray[nIndex];

        CA_MSR_RET_T tMsrT;
        if (!MsrCAData(tMsrT, m_grayArray[nIndex], m_blArray.GetSize() > 0 ? &m_blArray[nIndex] : NULL))
        {
            m_pObserver->m_pDutOprHelper->Log(_T("Measure fail."));
            _stprintf(szInfo, _T("Measure fail."), m_grayArray[nIndex]); 
            m_pObserver->Text_Output(szInfo, eUI_TEXT_ERROR);
        }
        tMsrData.index = nIndex;
        tMsrData.fX  = tMsrT.sx;
        tMsrData.fY  = tMsrT.sy;
        tMsrData.fLv = tMsrT.Lv;
        if (lpBuf)
        {
            CString strOut;
            strOut.Format(_T("measure:R=%d G=%d B=%d Result:x=%.3f y=%.3f lv=%.4f"), 
                GetRValue(m_grayArray[nIndex]), 
                GetGValue(m_grayArray[nIndex]), 
                GetBValue(m_grayArray[nIndex]), 
                tMsrData.fX,
                tMsrData.fY,
                tMsrData.fLv);
            doTextOut(strOut);
            memcpy(lpBuf, &tMsrData, sizeof(MSR_TEST_DATA)); 
            m_pObserver->Transfer_Data((WPARAM)lpBuf, dwBufSize, eUI_DATA_MEASURE_RESULT);
        }
        UINT nProcess = (float)nIndex/(float)nCount*100 - 1;
        m_pObserver->Progress_Update(nProcess, eUI_PROGRESS_MEASURE);
        ++nIndex;
        Sleep(m_nDelayTimeMeasure);
    }

    doTextOut(_T("Measure End"));
    CloseLogFile();

    m_pObserver->Progress_Update(PROG_END, eUI_PROGRESS_MEASURE);
    m_pObserver->m_pDutOprHelper->SetPattern(0xFFFFFFFF); //Reset RGB pattern
	if (m_blArray.GetSize() > 0)
	{
		m_pObserver->m_pDutOprHelper->SetBackLight(0xFFFFFFFF); //Reset BL pattern
		m_blArray.RemoveAll();
	}
	
    m_bStopThread = TRUE;
}

BOOL CMeasureProc::MsrCAData(CA_MSR_RET_T& tMsrT, COLORREF cr, LPDWORD lpblData /*= NULL*/)
{
	BOOL bRet = FALSE;
	do 
	{
        //rgb > 255; break;
        if (GetRValue(cr)>255 || GetGValue(cr)>255 || GetBValue(cr)>255)
        {
            m_pObserver->m_pDutOprHelper->Log(_T("LUT Calibration SetPattern R/G/B Offset > 255."));
            break;
        }

        // set pattern
		if (!m_pObserver->m_pDutOprHelper->SetPattern(cr))
		{
			m_pObserver->m_pDutOprHelper->Log(_T("LUT Calibration SetPattern fail."));
			break;
		}

        // set backlight
        if (lpblData)
        {
            if (!m_pObserver->m_pDutOprHelper->SetBackLight(*lpblData))
            {
                m_pObserver->m_pDutOprHelper->Log(_T("LUT Calibration set backlight fail."));
                break;
            }
        }

        // delay then measure
		Sleep(m_nDelayTimeSetPattern);

        // measure
		if (m_pObserver->m_pCAOprHelper != NULL && !m_pObserver->m_pCAOprHelper->Measure(tMsrT))
		{
			m_pObserver->m_pDutOprHelper->LogOprFmt(FALSE, _T("CA msr COLORREF:RGB(%d,%d,%d)"),
                GetRValue(cr), GetGValue(cr), GetBValue(cr));
			break;
		}
		else
		{
			m_pObserver->m_pDutOprHelper->LogOprFmt(TRUE, _T("CA msr COLORREF:RGB(%d,%d,%d), x=%.4f, y=%.4f, lv=%.3f"),
				GetRValue(cr), GetGValue(cr), GetBValue(cr), tMsrT.sx, tMsrT.sy, tMsrT.Lv);
		}
        
        //tMsrT.sx = x[g_measureindex];
        //tMsrT.sy = y[g_measureindex];
        //tMsrT.Lv = lv[g_measureindex];
        //g_measureindex++;

		bRet = TRUE;


	} while (0);

	return bRet;
}

void CMeasureProc::doTextOut(CString strOut)
{
    CTime clTime;
    clTime = CTime::GetCurrentTime();
    CString strTextOut;
    strTextOut.Format(_T("[%s]%s"), clTime.Format(_T("%c")), strOut.GetBuffer(0));
    m_pObserver->Text_Output(strTextOut.GetBuffer(0), eUI_TEXT_INFO);
}

void CMeasureProc::SetBackLightArray(DWORD* pExData, DWORD dwSize)
{
    m_blArray.RemoveAll();
    for (DWORD dwIndex = 0;dwIndex < dwSize;dwIndex++, pExData++)
    {
        m_blArray.Add(*pExData);
    }
}