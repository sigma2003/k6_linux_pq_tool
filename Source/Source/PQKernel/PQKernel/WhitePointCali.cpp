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
#include "PQTuningParmDefine.h"
#include "WhitePointCali.h"
#include "OptionHelpper.h"
#include <algorithm>    // std::sort

extern "C"
{
#include "AWB_CCT_DE_cal_dll_data.h"
#include "AWB_CCT_DE_cal_dll.h"
}

#include <vector>
#include <math.h>

using namespace std;

extern COptionHelpper g_cOHObject;

#define RGB10Bit(r,g,b)          ((((r)|((WORD)((g))<<10))|(((DWORD)(b))<<20)))
#define Get10BitRValue(rgb)      (LOWORD(rgb)&0x03FF)
#define Get10BitGValue(rgb)      (LOWORD((rgb)>>10)&0x03FF)
#define Get10BitBValue(rgb)      (LOWORD((rgb)>>20)&0x03FF)

CWhitePointCali::CWhitePointCali(void)
{
	m_fMinLv = 0.0;
	m_fMaxLV = 0.0;
    m_fTargetLv = 0.0;
}

CWhitePointCali::~CWhitePointCali(void)
{
}

BOOL CWhitePointCali::StartImp(LPVOID lpPara)
{
	if (NULL == m_pObserver || NULL == m_pObserver->m_pCAOprHelper || NULL == m_pObserver->m_pDutOprHelper || NULL == lpPara)
	{
		if (m_pObserver)
		{
			m_pObserver->Text_Output(_T("Invalid parameter."), eUI_TEXT_ERROR);
		}
		return FALSE;
	}

	if (m_pObserver->m_pCAOprHelper && !m_pObserver->m_bCAInitOK)
	{
		m_pObserver->m_bCAInitOK = m_pObserver->m_pCAOprHelper->InitCA();
		if (!m_pObserver->m_bCAInitOK)
		{
			m_pObserver->Text_Output(_T("Unable to access CA equipment."), eUI_TEXT_ERROR);
			return FALSE;
		}
		
	}

	if (lpPara)
	{
        m_tCaliPara = *(LUT_CALI_PARAM*)lpPara;
	}

    m_nDelayTimeMsr       = g_cOHObject.GetSettingsInt(_T("DelayTime"), _T("Measure"));
    m_nDelayTimePar       = g_cOHObject.GetSettingsInt(_T("DelayTime"), _T("SetPattern"));
    m_nSeparator          = g_cOHObject.GetSettingsInt(_T("LUT"), _T("cali.GraySeparator"));
    m_nLGrayStep          = g_cOHObject.GetSettingsInt(_T("LUT"), _T("cali.LGrayStep"));
    m_nHGrayStep          = g_cOHObject.GetSettingsInt(_T("LUT"), _T("cali.HGrayStep"));
    m_strPatternOrigAddr  = g_cOHObject.GetSettingsStr(_T("RegAddr"), _T("PatternOrigAddr"));
    m_strPatternMapAddr   = g_cOHObject.GetSettingsStr(_T("RegAddr"), _T("PatternMapAddr"));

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

void CWhitePointCali::run(void)
{
    TCHAR szInfo[MAX_PATH] = {0};
    LUT_TEST_DATA tCaliData;
    m_pObserver->Progress_Update(PROG_BEGIN, eUI_PROGRESS_WHITEPOINT_CALI);
    m_pObserver->Text_Output(_T("Begin LUT Calibration."), eUI_TEXT_INFO);
    OpenLogFile(_T("LUTCali.csv"));
    Log(_T("Gray,R,G,B,Ry,Gy,By\n"), FALSE);

    // 1. measure min max LV.
    if (!measureMaxLv())
    {
        m_pObserver->Text_Output(_T("Measure MinMaxLv failed."), eUI_TEXT_ERROR);
        goto _ENDLUTCALI;
    }

    // 2. set gamma enable, Make write 304 register valid (Important, please attention!!!!).
    if (!enableGamma())
    {
        goto _ENDLUTCALI;
    }

    // 3. calculate max LV.
    DWORD dwOutMaxLvGray = 0;
    m_pObserver->Progress_Update(1, eUI_PROGRESS_WHITEPOINT_CALI);
    if (!calculateMaxLv(dwOutMaxLvGray))
    {
        m_pObserver->Text_Output(_T("Calcalate Max LV failed."), eUI_TEXT_ERROR);
        goto _ENDLUTCALI;
    }

    // 4. loop : calibrate LUT with gray(index,index,index)
    int  nIndex = 0;
    int  nCount = m_grayArray.GetSize();
    m_agLutData.RemoveAll();
    while(!m_bStopThread && nIndex < nCount && m_pObserver->m_pDutOprHelper->IsOpened())
    {
        DWORD dwGray        = RGB(m_grayArray[nIndex], m_grayArray[nIndex], m_grayArray[nIndex]);
        DWORD dwFittingGray = dwGray;     

        _stprintf(szInfo,_T("Start to LUT Calibrate Gray(%3d,%3d,%3d)"), m_grayArray[nIndex], m_grayArray[nIndex], m_grayArray[nIndex]);
        m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO);
        m_pObserver->m_pDutOprHelper->Log(szInfo);
        if(0 != calibrateLUT(m_grayArray[nIndex], dwGray/*IN*/, dwFittingGray/*OUT*/))
        {
            _stprintf(szInfo,_T("LUT Calibration Gray(%3d,%3d,%3d) Failed."), 
                m_grayArray[nIndex], m_grayArray[nIndex], m_grayArray[nIndex]);
            m_pObserver->Text_Output(szInfo, ERR_CAlILUT);
            m_pObserver->m_pDutOprHelper->LogOprFmt(FALSE, szInfo);
        }

        LUT_TEST_DATA tCaliData;
        tCaliData.fPointX = (float)m_grayArray[nIndex];
        tCaliData.fRed    = Get10BitRValue(dwFittingGray);
        tCaliData.fGreen  = Get10BitGValue(dwFittingGray);
        tCaliData.fBlue   = Get10BitBValue(dwFittingGray);
        m_agLutData.Add(tCaliData);

        LogOprFmt(_T("%d,%d,%d,%d,%d,%d,%d\n"), 
            m_grayArray[nIndex], 
            Get10BitRValue(dwFittingGray), Get10BitGValue(dwFittingGray), Get10BitBValue(dwFittingGray),
            (int)tCaliData.fRed, (int)tCaliData.fGreen, (int)tCaliData.fBlue);

        _stprintf(szInfo,_T("Finsh to LUT Calibration Gray(%3d,%3d,%3d) : %d,%d,%d"), 
            m_grayArray[nIndex], m_grayArray[nIndex], m_grayArray[nIndex],
            (int)tCaliData.fRed, (int)tCaliData.fGreen, (int)tCaliData.fBlue);
        m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO);
        m_pObserver->m_pDutOprHelper->Log(szInfo);

        UINT nProcess = ((nIndex + 1)/nCount)*100;
        m_pObserver->Progress_Update(nProcess, eUI_PROGRESS_WHITEPOINT_CALI);
        nIndex++;
    }

    // 255 
    tCaliData.fPointX = 255.0;
    tCaliData.fRed    = Get10BitRValue(dwOutMaxLvGray);
    tCaliData.fGreen  = Get10BitGValue(dwOutMaxLvGray);
    tCaliData.fBlue   = Get10BitBValue(dwOutMaxLvGray);
    m_agLutData.Add(tCaliData);
    
    if (!m_bStopThread && m_pObserver->m_pDutOprHelper->IsOpened())
    {
        DWORD dwBufSize = sizeof(LUT_TEST_DATA)*m_agLutData.GetSize();
        LPBYTE lpBuf = (LPBYTE) (m_pObserver->m_pDutOprHelper->GetMemory(dwBufSize));

        if (lpBuf)
        {
            for (int i = 0; i < m_agLutData.GetSize(); ++i)
            {
                memcpy(lpBuf + i*sizeof(LUT_TEST_DATA), &m_agLutData[i], sizeof(LUT_TEST_DATA)); 
            }
            m_pObserver->Transfer_Data((WPARAM)lpBuf, dwBufSize, eUI_DATA_LUT_CALI_RESULT);
        }
    }

_ENDLUTCALI:
    CloseLogFile();
    m_bStopThread = TRUE;
    m_pObserver->m_pDutOprHelper->SetPattern(0xFFFFFFFF);
    m_pObserver->Text_Output(_T("End LUT Calibration."), eUI_TEXT_INFO);
    m_pObserver->Progress_Update(PROG_END, eUI_PROGRESS_GAMMA_CALI);
}

// TestProcess : 300Reg->Loop:304Reg->SetPattern->Measure
static bool cmp_xy(TXYLv i, TXYLv j) 
{ 
    float tmp_i = abs(i.x - i.t_x) + abs(i.y - i.t_y);
    float tmp_j = abs(j.x - j.t_x) + abs(j.y - j.t_y);
    return (tmp_i < tmp_j); 
} 

static bool cmp_lv(TXYLv i, TXYLv j) 
{ 
    float tmp_i = abs(i.lv - i.t_lv);
    float tmp_j = abs(j.lv - j.t_lv);
    return (tmp_i < tmp_j); 
} 

int CWhitePointCali::calibrateLUT(DWORD dwIndex, DWORD dwInGray, DWORD& dwOutGray, BOOL bReCalTargetLv /*= TRUE*/)
{
    TCHAR szInfo[MAX_PATH] = {0};

    int nRet = 2; // failed

    // 1. calculate target lv, while calibration.
    float fTargetLv = 0.0f;
    if (bReCalTargetLv)
    {
        fTargetLv = calculateTargetLV(dwIndex);
    }
    else
    {
        fTargetLv = m_fMaxLV;
        CString strLog;
        strLog.Format(_T("Calculate Target LV parameter: dwIndex=%d, m_fMaxLV=%f, TargetLv=%f"), 
            dwIndex, m_fMaxLV, fTargetLv);
        m_pObserver->m_pDutOprHelper->Log(strLog.GetBuffer(0));
    }
    m_fTargetLv = fTargetLv;

    // 2. write original reg 0x00000300 
    DWORD dw8BitVal = dwIndex;
    DWORD dw8BitAdd = Utils::GetDigit(m_strPatternOrigAddr.GetBuffer(0));
    if (!m_pObserver->m_pDutOprHelper->WriteRegByAddr(dw8BitAdd, dw8BitVal))
    {
        // failed.
        return nRet;
    }

    // measure LUT and LUT fitting
    int  nCount            = 0;
    int  nMaxFittingNumber = g_cOHObject.GetFittingNumber();
    BOOL bGetMostFitting   = FALSE;
    
    vector<TXYLv> vecXYlvList;
    vector<DWORD> vecGrayList;

    int index = 0;
    DWORD dw10BitGray   = dwIndex<<2;
    DWORD dwFittingGray = RGB10Bit(dw10BitGray, dw10BitGray, dw10BitGray);
    DWORD dwGray        = RGB10Bit(dw10BitGray, dw10BitGray, dw10BitGray);
    while(1 && m_pObserver->m_pDutOprHelper->IsOpened())
    {
        _stprintf(szInfo, _T("GrayMsr index=%d:%d %d %d"), dwIndex, Get10BitRValue(dwGray), Get10BitGValue(dwGray), Get10BitBValue(dwGray));
        m_pObserver->m_pDutOprHelper->Log(szInfo);

        CMSRArray agMsr;
        vecGrayList.push_back(dwGray);
        if (measureMatrixGray10Bit(dwIndex, dwInGray, dwGray, agMsr))
        {
            int nSumOffset = 0;
            OFFSET_INFO tOffset = {0};
            BOOL bRet = fittingLUT(fTargetLv, agMsr, tOffset);
            TXYLv stItem;
            stItem.index = index++;
            stItem.x     = agMsr[0].sx;
            stItem.y     = agMsr[0].sy;
            stItem.lv    = agMsr[0].Lv;
            stItem.t_x   = m_tCaliPara.fTargetX;
            stItem.t_y   = m_tCaliPara.fTargetY;
            stItem.t_lv  = fTargetLv;
            vecXYlvList.push_back(stItem);

            // if verify pass, break.
            if (bRet)
            {
                dwFittingGray = dwGray;
                _stprintf(szInfo, _T("Fitting Pass (Verify) : Number:%d, 10bit_val:0x%08X"), nCount + 1, dwFittingGray);
                nRet = 0;
                break;
            }

            // if offset 0, break.
            if (0 == tOffset.offset[0] && 0 == tOffset.offset[1] && 0 == tOffset.offset[2])
            {
                dwFittingGray = dwGray;
                _stprintf(szInfo, _T("Fitting Pass (Offset Zero) : Number:%d, 10bit_val:0x%08X"), nCount + 1, dwFittingGray);
                nRet = 0;
                break;
            }
            else if (nMaxFittingNumber && nCount == nMaxFittingNumber - 1)
            {
                bGetMostFitting = TRUE;
                nRet = 0;
                break;
            }
            else 
            {
                DWORD r = Get10BitRValue(dwGray) + tOffset.offset[0];
                DWORD g = Get10BitGValue(dwGray) + tOffset.offset[1];
                DWORD b = Get10BitBValue(dwGray) + tOffset.offset[2];
                if (r >= 1024 || g >= 1024 || b >= 1024)
                {
                    nRet = 1;
                    _stprintf(szInfo, _T("10BitRGB out of range : rgb=(%d, %d, %d)"), r, g, b);
                    m_pObserver->m_pDutOprHelper->Log(szInfo);
                    break;
                }
                dwGray = RGB10Bit(r, g, b);
                vecGrayList.push_back(dwGray);

            }
        }
        else
        {
            break;
        }

        nCount++;
    }

    if (bGetMostFitting)
    {
        TCHAR szInfoOut[MAX_PATH] = {0};
        m_pObserver->m_pDutOprHelper->Log(_T("Start get most fitting gray"));

        float fMinXY       = 1000.0;
        float fMinLv       = 1000.0;
        float fMinXYLv     = 1000.0;
        int   nGrayOutIndex1 = -1;
        int   nGrayOutIndex2 = -1;
        for (UINT i = 0; i < vecXYlvList.size() && i < vecGrayList.size(); i++)
        {
            TXYLv &stItem = vecXYlvList[i];

            _stprintf(szInfoOut, _T("=======> index = %d"), i);
            m_pObserver->m_pDutOprHelper->Log(szInfoOut);

            _stprintf(szInfoOut, _T("VerifyX: |%.4f-%.4f|(%.4f)<=%.4f"), stItem.x, m_tCaliPara.fTargetX, abs(stItem.x - m_tCaliPara.fTargetX), m_tCaliPara.fVerifyX);
            m_pObserver->m_pDutOprHelper->Log(szInfoOut);

            _stprintf(szInfoOut, _T("VerifyY: |%.4f-%.4f|(%.4f)<=%.4f"), stItem.y, m_tCaliPara.fTargetY, abs(stItem.y - m_tCaliPara.fTargetY), m_tCaliPara.fVerifyY);
            m_pObserver->m_pDutOprHelper->Log(szInfoOut);

            _stprintf(szInfoOut, _T("VerifyLv: |%.4f-%.4f|(%.4f)<=%.4f"), stItem.lv, fTargetLv, abs(stItem.lv - fTargetLv), m_tCaliPara.fVerifyLv);
            m_pObserver->m_pDutOprHelper->Log(szInfoOut);

            _stprintf(szInfoOut, _T("MinXYLV: |%.4f-%.4f|(%.4f), |%.4f-%.4f|(%.4f), |%.4f-%.4f|(%.4f)"), 
                                stItem.x, m_tCaliPara.fTargetX, abs(stItem.x - m_tCaliPara.fTargetX),
                                stItem.y, m_tCaliPara.fTargetY, abs(stItem.y - m_tCaliPara.fTargetY),
                                stItem.lv, fTargetLv, abs(stItem.lv - fTargetLv));
            m_pObserver->m_pDutOprHelper->Log(szInfoOut);

            if (abs(stItem.x - m_tCaliPara.fTargetX)    <= m_tCaliPara.fVerifyX 
                && abs(stItem.y - m_tCaliPara.fTargetY) <= m_tCaliPara.fVerifyY 
                && abs(stItem.lv - fTargetLv)            <= m_tCaliPara.fVerifyLv)  
            {
                nGrayOutIndex1 = stItem.index;
                break;
            }  
        }

        // 1. min XY 2. min Lv
        std::sort(vecXYlvList.begin(), vecXYlvList.end(), cmp_lv); 
        std::sort(vecXYlvList.begin(), vecXYlvList.end(), cmp_xy); 
        nGrayOutIndex2 = vecXYlvList[0].index;
        m_pObserver->m_pDutOprHelper->Log(_T("End get most fitting gray"));

        int index = nGrayOutIndex1 == -1 ? nGrayOutIndex2 : nGrayOutIndex1;
        dwFittingGray = vecGrayList[index];
        if (nGrayOutIndex1 == -1)
        {
            _stprintf(szInfo, _T("Fitting Pass (Min->XY->Lv) : index=%d, RGB=0x%08X"), index, dwFittingGray);
        }
        else
        {
            _stprintf(szInfo, _T("Fitting Pass (VerifyXYLv) : index=%d, RGB=0x%08X"), index, dwFittingGray);
        }
    }

    if (0 == nRet)
    {
        m_pObserver->m_pDutOprHelper->Log(szInfo);
        m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO);
    }
    dwOutGray = dwFittingGray;	
    return nRet;
}


//////////////////////////////////////////////////////////////////////////
BOOL CWhitePointCali::calculateMaxLv(DWORD& dwOutMaxLvGray)
{
    BOOL bRet = FALSE;
    TCHAR szInfo[MAX_PATH] = {0};
    // calibration
    float fMaxLv = m_fMaxLV;
    m_fMaxLV = fMaxLv*(100.0 - m_tCaliPara.fRInitPct)/100.0;
    _stprintf(szInfo, _T("Calculate init_MaxLv : %.4f*(100 - %.4f)/100 = %.4f"), fMaxLv, m_tCaliPara.fRInitPct, m_fMaxLV);
    m_pObserver->m_pDutOprHelper->Log(szInfo);
    m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO);

    int nRet = 0;
    DWORD dwFittingGray = 0;
    for (int index = 0; index < m_tCaliPara.nRTimes; index++)
    {
        nRet = calibrateLUT(249, RGB(249,249,249)/*IN*/, dwFittingGray/*OUT*/, FALSE);
        if(2 == nRet)
        {
            m_pObserver->m_pDutOprHelper->LogOprFmt(FALSE, _T("Calculate step_%d_MaxLv Failed."), index);
        }
        else if (1 == nRet)
        {
            float fMaxLv = m_fMaxLV;
            m_fMaxLV = m_fMaxLV*(100.0 - m_tCaliPara.fRStepPct)/100.0;
            m_pObserver->m_pDutOprHelper->LogOprFmt(TRUE, _T("Calculate step_%d_MaxLv : %.4f*(100 - %.4f)/100 = %.4f"),
                index, fMaxLv, m_tCaliPara.fRStepPct, m_fMaxLV);

        }
        else if (0 == nRet)
        {
            float fR = Get10BitRValue(dwFittingGray);
            float fG = Get10BitGValue(dwFittingGray);
            float fB = Get10BitBValue(dwFittingGray);
            m_pObserver->m_pDutOprHelper->LogOprFmt(TRUE, _T("Calculate step_%d_MaxLv : RGB(%d, %d, %d)"), 
                                                              index, (int)fR, (int)fG, (int)fB);
            if (fR <= 1023 && fG <= 1023 && fB <= 1023)
            {
                bRet = TRUE;
                dwOutMaxLvGray = dwFittingGray;
                _stprintf(szInfo, _T("Calculate step_%d_MaxLv Success: RGB(%d, %d, %d) max_lv=%.4f"), 
                                  index, (int)fR, (int)fG, (int)fB, m_fMaxLV);
                m_pObserver->m_pDutOprHelper->Log(szInfo);
                m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO);
                break;
            }

            float fMaxLv = m_fMaxLV;
            m_fMaxLV = (float)(m_fMaxLV*(100.0 - m_tCaliPara.fRStepPct)/100.0);
            m_pObserver->m_pDutOprHelper->LogOprFmt(TRUE, _T("Calculate step_%d_MaxLv : %.4f*(100 - %.4f)/100 = %.4f"),
                index, fMaxLv, m_tCaliPara.fRStepPct, m_fMaxLV);
        }
    }

    if (!bRet)
        m_pObserver->m_pDutOprHelper->LogOprFmt(FALSE, _T("Calculate MaxLv Failed."));

    return bRet;
}

BOOL CWhitePointCali::measureMaxLv()
{
    BOOL bRet = FALSE;
    do 
    {
        /*{
            CA_MSR_RET_T stMsrResult;
            if (!measureGray08Bit(stMsrResult, RGB(0, 0, 0)))
            {
                break;
            }
            m_fMinLv = stMsrResult.Lv;
            m_pObserver->m_pDutOprHelper->LogOprFmt(TRUE, _T("Measure MinLv COLORREF:RGB(%d,%d,%d), lv=%.4f"),
                GetRValue(RGB(0,0,0)), GetGValue(RGB(0,0,0)), GetBValue(RGB(0,0,0)), stMsrResult.Lv);
        }*/
        
        // measure max gray lv
        CA_MSR_RET_T stMsrResult;
        if (!measureGray08Bit(stMsrResult, RGB(255, 255, 255)))
        {
            break;
        }
        m_fMaxLV = stMsrResult.Lv;
        m_pObserver->m_pDutOprHelper->LogOprFmt(TRUE, _T("Measure MaxLv COLORREF:RGB(%d,%d,%d), lv=%.4f"),
            GetRValue(RGB(255,255,255)), GetGValue(RGB(255,255,255)), GetBValue(RGB(255,255,255)), stMsrResult.Lv);
        bRet = TRUE;


        //if (0 != m_fMaxLV - m_fMinLv)
        //{
        //    bRet = TRUE;
        //}

    } while (0);

    /*if (!bRet)
        m_pObserver->m_pDutOprHelper->LogOprFmt(FALSE, _T("Invalidate min max lv Failed. min=%.4f max=%.4f"), m_fMinLv, m_fMaxLV);*/

    return bRet;
}

BOOL CWhitePointCali::enableGamma()
{
    BOOL bRet            = FALSE;
    gamma_common stGamma = {0};
    BUF_INFO stRecv;
    bRet = m_pObserver->m_pDutOprHelper->ReadTuningModule(E_AWB, &stRecv, BSL_CMD_READ_TUNING_MODULE_XML);
    if (bRet)
    {
        memcpy(&stGamma, stRecv.pBuf, sizeof(gamma_common));
        m_pObserver->m_pDutOprHelper->FreeData(stRecv.pBuf);

        stGamma.version.enable  = 1;
        DWORD dwBufSize         = sizeof(gamma_common);
        LPBYTE lpBuf            = (LPBYTE)m_pObserver->m_pDutOprHelper->GetMemory(dwBufSize);
        bRet = m_pObserver->m_pDutOprHelper->WriteTuningModule(E_AWB, lpBuf, dwBufSize, BSL_CMD_WRITE_TUNING_MODULE);
        m_pObserver->m_pDutOprHelper->FreeData(lpBuf);
    }
    m_pObserver->m_pDutOprHelper->LogOprFmt(bRet, bRet ? _T("Enable Gamma LUT Success.") : _T("Enable Gamma LUT Failed."));
    return bRet;
}

float CWhitePointCali::calculateTargetLV(DWORD dwIndex)
{
    float fTmp      = (float)dwIndex/255.0;
    float fData     = pow(fTmp, (float)m_tCaliPara.fTargetGamma);
    float fTargetLv = fData * m_fMaxLV;

    CString strLog;
    strLog.Format(_T("Calculate Target LV parameter: dwIndex=%d, dTmp=%f, fTargetGamma=%f, dData=%f, m_fMaxLV=%f, TargetLv=%f"), 
        dwIndex, fTmp, 
        m_tCaliPara.fTargetGamma, 
        fData, m_fMaxLV, fTargetLv);
    m_pObserver->m_pDutOprHelper->Log(strLog.GetBuffer(0));

    return fTargetLv;
}

void CWhitePointCali::getMatrixStep(DWORD dwInGray)
{
    if (dwInGray <= (DWORD)m_nSeparator)
    {
        m_nStep = m_nLGrayStep;
        return;  
    }
    m_nStep = m_nHGrayStep;
}

BOOL CWhitePointCali::measureMatrixGray10Bit(DWORD dwIndex, DWORD dwInGray, DWORD dwRgb, CMSRArray& agMsr)
{
    getMatrixStep(dwIndex);

    BOOL bRet = TRUE;
    DWORD r = Get10BitRValue(dwRgb);
    DWORD g = Get10BitGValue(dwRgb);
    DWORD b = Get10BitBValue(dwRgb);
    DWORD agGray[] = 
    { 
        RGB10Bit(r          , g          , b          ),
        RGB10Bit(r + m_nStep, g          , b          ),
        RGB10Bit(r          , g + m_nStep, b          ),
        RGB10Bit(r          , g          , b + m_nStep),
        RGB10Bit(r - m_nStep, g          , b          ),
        RGB10Bit(r          , g - m_nStep, b          ),
        RGB10Bit(r          , g          , b - m_nStep)
    };
    CA_MSR_RET_T tMsr[7];

    agMsr.RemoveAll();
    for (int i = 0; i < MAX_MSRARRAY_SIZE; ++i)
    {
        CA_MSR_RET_T tMsrT;
        if (!measureGray10Bit(tMsrT, dwInGray, agGray[i]))
        {
            bRet = FALSE;
            break;
        }
        tMsr[i] = tMsrT;
        agMsr.Add(tMsrT);
    }

    return bRet;
}

BOOL CWhitePointCali::measureGray08Bit(CA_MSR_RET_T &stMsrResult, DWORD dwGray)
{
    if(GetRValue(dwGray) > 255 || GetGValue(dwGray) > 255 || GetBValue(dwGray) > 255)
    {
        m_pObserver->m_pDutOprHelper->Log(_T("LUT Calibration SetPattern R/G/B Offset(8Bit) > 255."));
        return FALSE;
    }

    if (!m_pObserver->m_pDutOprHelper->SetPattern(dwGray))
    {
        m_pObserver->Text_Output(_T("LUT Calibration SetPattern Failed"), ERR_SETPATTERN);
        return FALSE;
    }
    Sleep(m_nDelayTimePar);

    if (m_pObserver->m_pCAOprHelper)
    {
        if (!m_pObserver->m_pCAOprHelper->Measure(stMsrResult))
        {
            m_pObserver->Text_Output(_T("LUT Calibration Measure Failed"), ERR_MEASURE);
            return FALSE;
        }
    }

    Sleep(m_nDelayTimeMsr);
    return TRUE;
}

BOOL CWhitePointCali::measureGray10Bit(CA_MSR_RET_T& stMsrResult, DWORD dwInGray, DWORD cr)
{
    if(Get10BitRValue(cr) > 1023 || Get10BitGValue(cr) > 1023 || Get10BitBValue(cr) > 1023)
    {
        m_pObserver->m_pDutOprHelper->Log(_T("LUT Calibration SetPattern R/G/B Offset(10Bit) > 1023."));
        return FALSE;
    }

    // set LUT mapping
    DWORD dw10BitAdd = Utils::GetDigit(m_strPatternMapAddr);
    // 适配手机侧RGB分量顺序
    DWORD dutCr = RGB10Bit(Get10BitBValue(cr), Get10BitGValue(cr), Get10BitRValue(cr));
    if (!m_pObserver->m_pDutOprHelper->WriteRegByAddr(dw10BitAdd, dutCr))
    {
        return FALSE;
    }

    // set pattern
    if (!setOriginalPattern(dwInGray))
    {
        return FALSE;
    }

    // measure
    if (!m_pObserver->m_pCAOprHelper->Measure(stMsrResult))
    {
        m_pObserver->m_pDutOprHelper->LogOprFmt(FALSE, _T("LUT Calibration Measure :10bitValue(%d,%d,%d)"),
            Get10BitRValue(cr), Get10BitGValue(cr), Get10BitBValue(cr));
        return FALSE;
    }
    else
    {
        m_pObserver->m_pDutOprHelper->LogOprFmt(TRUE, _T("CA msr :10bitValue(%d,%d,%d), x=%.4f, y=%.4f, lv=%.4f"),
            Get10BitRValue(cr), Get10BitGValue(cr), Get10BitBValue(cr), stMsrResult.sx, stMsrResult.sy, stMsrResult.Lv);
    }
    Sleep(m_nDelayTimeMsr);

    calculateTempDeltaE(stMsrResult.sx, stMsrResult.sy, stMsrResult.Lv, m_fTargetLv);

    return TRUE;
}

BOOL CWhitePointCali::setOriginalPattern(DWORD dwInGray)
{
    if (m_pObserver->m_pDutOprHelper->IsOpened())
    {
        //rgb > 255; break;
        if(GetRValue(dwInGray) > 255 || GetGValue(dwInGray) > 255 || GetBValue(dwInGray) > 255)
        {
            m_pObserver->m_pDutOprHelper->Log(_T("LUT Calibration set original pattern R/G/B Offset(8bit) > 255."));
            return FALSE;
        }

        // set pattern
        if (!m_pObserver->m_pDutOprHelper->SetPattern(dwInGray))
        {
            m_pObserver->m_pDutOprHelper->Log(_T("LUT calibration set original pattern fail."));
            return FALSE;
        }
        Sleep(m_nDelayTimePar);
    }

    return TRUE;
}


BOOL CWhitePointCali::fittingLUT(float fTargetLv, const CMSRArray& agMsr, OFFSET_INFO& tOffset)
{
    if (agMsr.GetSize() != MAX_MSRARRAY_SIZE)
    {
        return FALSE;
    }

    WHITE_POINT tWP;
    tWP.cie_x_initial	    = agMsr[0].sx;
    tWP.cie_y_initial	    = agMsr[0].sy;
    tWP.lv_initial		    = agMsr[0].Lv;

    tWP.cie_x_adjust[0][0]	= agMsr[1].sx;
    tWP.cie_y_adjust[0][0]	= agMsr[1].sy;
    tWP.lv_adjust[0][0]		= agMsr[1].Lv;

    tWP.cie_x_adjust[0][1]	= agMsr[2].sx;
    tWP.cie_y_adjust[0][1]	= agMsr[2].sy;
    tWP.lv_adjust[0][1]		= agMsr[2].Lv;

    tWP.cie_x_adjust[0][2]	= agMsr[3].sx;
    tWP.cie_y_adjust[0][2]	= agMsr[3].sy;
    tWP.lv_adjust[0][2]		= agMsr[3].Lv;

    tWP.cie_x_adjust[1][0]	= agMsr[4].sx;
    tWP.cie_y_adjust[1][0]	= agMsr[4].sy;
    tWP.lv_adjust[1][0]		= agMsr[4].Lv;

    tWP.cie_x_adjust[1][1]	= agMsr[5].sx;
    tWP.cie_y_adjust[1][1]	= agMsr[5].sy;
    tWP.lv_adjust[1][1]		= agMsr[5].Lv;

    tWP.cie_x_adjust[1][2]	= agMsr[6].sx;
    tWP.cie_y_adjust[1][2]	= agMsr[6].sy;
    tWP.lv_adjust[1][2]		= agMsr[6].Lv;

    tWP.cie_x_tar		= m_tCaliPara.fTargetX;
    tWP.cie_y_tar		= m_tCaliPara.fTargetY;
    tWP.lv_tar			= fTargetLv;

    tWP.sita = m_nStep;

    if (m_tCaliPara.bVerify
        && abs(tWP.cie_x_initial - tWP.cie_x_tar) <= m_tCaliPara.fVerifyX 
        && abs(tWP.cie_y_initial - tWP.cie_y_tar) <= m_tCaliPara.fVerifyY 
        && abs(tWP.lv_initial - tWP.lv_tar)       <= m_tCaliPara.fVerifyLv)
    {
        return TRUE;
    }

    caculate_offset(&tWP, &tOffset);  
    m_pObserver->m_pDutOprHelper->LogOprFmt(TRUE, _T("caculate_offset step=%d r=%d g=%d b=%d"), tWP.sita, tOffset.offset[0], tOffset.offset[1], tOffset.offset[2]);
    return FALSE;
}

void CWhitePointCali::calculateTempDeltaE(float x, float y, float lv, float targetLv)
{
    
    TCHAR szInfo[MAX_PATH] = {0};
    _stprintf(szInfo, _T("calculate Temp&DeltaE in:maxLv(%.4f) measure(%.4f, %.4f, %.4f) target(%.4f, %.4f, %.4f)"), 
                      m_fMaxLV, x, y, lv, m_tCaliPara.fTargetX, m_tCaliPara.fTargetY, targetLv);
    m_pObserver->m_pDutOprHelper->Log(szInfo);
    m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO);

    float temp    = 0.0;
    float delta_e = 0.0;

    AWB_DATA_xyY_T stData;
    stData.x  = x;
    stData.y  = y;
    stData.CY = lv/m_fMaxLV;
    if (1 == xyY_to_CorColorTemp(&stData, &temp))
    {
        m_pObserver->m_pDutOprHelper->LogOprFmt(FALSE, _T("calculate Temperature failed"));
    }

    AWB_DATA_xyY_T stDataRef = {0};
    stData.x  = m_tCaliPara.fTargetX;
    stData.y  = m_tCaliPara.fTargetY;
    stData.CY = targetLv/m_fMaxLV;
    White_Point_Cal_Delta_E(&stData, &stDataRef, &delta_e);

    _stprintf(szInfo, _T("calculate Temp&DeltaE out:temp(%.4f) delta_e(%.4f)"), temp, delta_e);
    m_pObserver->m_pDutOprHelper->Log(szInfo);
    m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO);
}