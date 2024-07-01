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
#include "LutCali.h"
#include "OptionHelpper.h"
#include <algorithm>    // std::sort

#include <vector>
#include <math.h>

using namespace std;
extern "C"
{
#include "numerical_gamma_correction_dll_data.h"
#include "numerical_gamma_correction_dll.h"
}
extern COptionHelpper g_cOHObject;

#define RGB10Bit(r,g,b)          ((((r)|((WORD)((g))<<10))|(((DWORD)(b))<<20)))
#define Get10BitRValue(rgb)      (LOWORD(rgb)&0x03FF)
#define Get10BitGValue(rgb)      (LOWORD((rgb)>>10)&0x03FF)
#define Get10BitBValue(rgb)      (LOWORD((rgb)>>20)&0x03FF)

//const double MeasureRes[37][3] = {
//    {0.6564,0.3095,111.3338},
//    {0.2637,0.6511,304.9996},
//    {0.1537,0.0508,31.0438},
//    {0.3149,0.3111,450.7172},
//    {0.2459,0.2288,0.3556},
//    {0.3199,0.3197,0.7699},
//    {0.3126,0.3079,1.4828},
//    {0.3205,0.3166,2.7781},
//    {0.3168,0.3117,5.0013},
//    {0.3146,0.3056,7.7555},
//    {0.3190,0.3110,11.4865},
//    {0.3168,0.3103,16.2157},
//    {0.3151,0.3085,21.6953},
//    {0.3165,0.3112,28.0326},
//    {0.3159,0.3080,34.7600},
//    {0.3153,0.3073,43.1826},
//    {0.3161,0.3102,52.3267},
//    {0.3151,0.3105,62.6275},
//    {0.3145,0.3096,74.0676},
//    {0.3159,0.3085,85.0889},
//    {0.3151,0.3102,98.2973},
//    {0.3139,0.3085,112.6150},
//    {0.3157,0.3114,128.0150},
//    {0.3148,0.3095,144.2868},
//    {0.3141,0.3081,160.0839},
//    {0.3156,0.3103,179.1500},
//    {0.3147,0.3098,198.8760},
//    {0.3143,0.3101,219.9668},
//    {0.3151,0.3115,241.7505},
//    {0.3142,0.3101,262.2083},
//    {0.3147,0.3100,287.0217},
//    {0.3148,0.3114,312.4061},
//    {0.3144,0.3114,338.5779},
//    {0.3143,0.3111,366.3693},
//    {0.3152,0.3119,393.0934},
//    {0.3144,0.3112,422.7438},
//    {0.3149,0.3113,451.2083}};

CLutCali::CLutCali(void)
{
	m_fMinLv = 0.0;
	m_fMaxLV = 0.0;
    m_fTargetLv = 0.0;
}

CLutCali::~CLutCali(void)
{
}

BOOL CLutCali::StartImp(LPVOID lpPara)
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
void CLutCali::run(void)
{
    if (m_tCaliPara.nVerifyCnt != 0)
    {
        runcali0();
    }
    else
    {
        runcali1();
    }
}


void CLutCali::runcali0(void)
{
    TCHAR szInfo[MAX_PATH] = {0};
    EUI_TEXT_ID errorid = eUI_TEXT_INFO_PASS;

    LUT_TEST_DATA tCaliData;
    m_pObserver->Progress_Update(PROG_BEGIN, eUI_PROGRESS_WHITEPOINT_CALI);
    m_pObserver->Text_Output(_T("Begin LUT Calibration."), eUI_TEXT_INFO);

    int nCount = m_grayArray.GetSize();

    BOOL bError = TRUE;
    CA_MSR_RET_T tMsrT;
    DWORD dw08BitColor;
    vector<CA_MSR_RET_T> vecInputMsrList;
    do 
    {
        // R
        dw08BitColor = RGB(255, 0, 0);
        if (!measureGray08Bit(tMsrT, dw08BitColor))
        {
            bError = FALSE;
            errorid = ERR_MEASURE;
            break;
        }
        _stprintf(szInfo,_T("Measure Gray(%d, %d, %d) %.4f,%.4f,%.4f)"), 
            GetRValue(dw08BitColor), GetGValue(dw08BitColor), GetBValue(dw08BitColor),
            tMsrT.sx, tMsrT.sy, tMsrT.Lv);
        m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO);
        m_pObserver->m_pDutOprHelper->Log(szInfo);
        vecInputMsrList.push_back(tMsrT);
        
        // G
        dw08BitColor = RGB(0, 255, 0);
        if (!measureGray08Bit(tMsrT, dw08BitColor))
        {
            bError = FALSE;
            errorid = ERR_MEASURE;
            break;
        }
        _stprintf(szInfo,_T("Measure Gray(%d, %d, %d) %.4f,%.4f,%.4f)"), 
            GetRValue(dw08BitColor), GetGValue(dw08BitColor), GetBValue(dw08BitColor),
            tMsrT.sx, tMsrT.sy, tMsrT.Lv);
        m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO);
        m_pObserver->m_pDutOprHelper->Log(szInfo);
        vecInputMsrList.push_back(tMsrT);

        // B
        dw08BitColor = RGB(0, 0, 255);
        if (!measureGray08Bit(tMsrT, dw08BitColor))
        {
            bError = FALSE;
            errorid = ERR_MEASURE;
            break;
        }
        _stprintf(szInfo,_T("Measure Gray(%d, %d, %d) %.4f,%.4f,%.4f)"), 
            GetRValue(dw08BitColor), GetGValue(dw08BitColor), GetBValue(dw08BitColor),
            tMsrT.sx, tMsrT.sy, tMsrT.Lv);
        m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO);
        m_pObserver->m_pDutOprHelper->Log(szInfo);
        vecInputMsrList.push_back(tMsrT);

        // W
        dw08BitColor = RGB(255, 255, 255);
        if (!measureGray08Bit(tMsrT, dw08BitColor))
        {
            bError = FALSE;
            errorid = ERR_MEASURE;
            break;
        }
        _stprintf(szInfo,_T("Measure Gray(%d, %d, %d) %.4f,%.4f,%.4f)"), 
            GetRValue(dw08BitColor), GetGValue(dw08BitColor), GetBValue(dw08BitColor),
            tMsrT.sx, tMsrT.sy, tMsrT.Lv);
        m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO);
        m_pObserver->m_pDutOprHelper->Log(szInfo);
        vecInputMsrList.push_back(tMsrT);

        m_pObserver->Progress_Update(15, eUI_PROGRESS_GAMMA_CALI);

        // measure
        int nIndex = 0;
        while(!m_bStopThread && nIndex < nCount && m_pObserver->m_pDutOprHelper->IsOpened())
        {    
            DWORD dwColor = m_grayArray[nIndex];
            dw08BitColor = RGB(dwColor, dwColor, dwColor);
            if (!measureGray08Bit(tMsrT, dw08BitColor))
            {
                bError = FALSE;
                errorid = ERR_MEASURE;
                break;
            }
            _stprintf(szInfo,_T("Measure Gray(%d, %d, %d) %.4f,%.4f,%.4f)"), 
                GetRValue(dw08BitColor), GetGValue(dw08BitColor), GetBValue(dw08BitColor),
                tMsrT.sx, tMsrT.sy, tMsrT.Lv);
            m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO);
            m_pObserver->m_pDutOprHelper->Log(szInfo);
            vecInputMsrList.push_back(tMsrT);

            UINT nProcess = ((float)nIndex/(float)nCount)*80 + 15;
            nIndex++;
            m_pObserver->Progress_Update(nProcess, eUI_PROGRESS_GAMMA_CALI);
        }

    } while (0);

    do
    {
        if (bError)
        {
            // test
            //for (UINT i = 0; i < 37; i++)
            //{
            //    tMsrT.sx = MeasureRes[i][0];
            //    tMsrT.sy = MeasureRes[i][1];
            //    tMsrT.Lv = MeasureRes[i][2];
            //    vecInputMsrList.push_back(tMsrT);
            //}

            int lut_num         = m_tCaliPara.nLutNum;
            int sample_num      = nCount;
            int sample_interval = 8;
            switch(sample_num)
            {
            case 33:
                sample_interval = 8;
                break;
            case 65:
                sample_interval = 4;
                break;
            case 129:
                sample_interval = 2;
                break;
            case 256:
                sample_interval = 1;
                break;
            }
            double target_gamma = m_tCaliPara.fTargetGamma;
            double flag_auto_target_Lv  = m_tCaliPara.nAutoTargrtLv;
            if (m_tCaliPara.fTargetX != -1.0)
            {
                m_agLutData.RemoveAll();
                GammaCoreection(lut_num, sample_num, sample_interval, 
                    target_gamma, flag_auto_target_Lv, m_tCaliPara.fTargetX, m_tCaliPara.fTargetY, vecInputMsrList, nCount);
            }
            else
            {
                m_agLutData.RemoveAll();
                GammaCoreection(lut_num, sample_num, sample_interval, 
                    target_gamma, flag_auto_target_Lv, m_tCaliPara.fTargetXDef, m_tCaliPara.fTargetYDef, vecInputMsrList, nCount);
                GammaCoreection(lut_num, sample_num, sample_interval, 
                    target_gamma, flag_auto_target_Lv, m_tCaliPara.fTargetXStd, m_tCaliPara.fTargetYStd, vecInputMsrList, nCount);
            }
            m_pObserver->m_pDutOprHelper->SetPattern(0xFFFFFFFF);
            m_pObserver->Text_Output(_T("End LUT Calibration."), eUI_TEXT_INFO);

            if (!m_bStopThread && m_pObserver->m_pDutOprHelper->IsOpened())
            {
                m_pObserver->Text_Output(_T("Start LUT Write."), eUI_TEXT_INFO);
                gamma_common_sharkl5 stGammaParm = {0};
                BUF_INFO stRecv;
                if (m_pObserver->m_pDutOprHelper->ReadTuningModule(E_AWB, &stRecv, BSL_CMD_READ_TUNING_MODULE_XML))
                {
                    memcpy(&stGammaParm, stRecv.pBuf, sizeof(gamma_common_sharkl5));
                    m_pObserver->m_pDutOprHelper->FreeData(stRecv.pBuf);
                }
                else
                {
                    m_pObserver->Text_Output(_T("Read XML failed."), eUI_TEXT_INFO);
                    bError = FALSE;
                    errorid = ERR_ENABLEGAMMA;
                    break;
                }

                stGammaParm.version.enable = TRUE;
                stGammaParm.version.version = Utils::GetCurrentDateTime();
                for (int i = 0; i < m_agLutData.GetSize(); ++i)
                {
                    if (i < 256)
                    {
                        stGammaParm.gamma[0].r[i] = m_agLutData.GetAt(i).fRed;
                        stGammaParm.gamma[0].g[i] = m_agLutData.GetAt(i).fGreen;
                        stGammaParm.gamma[0].b[i] = m_agLutData.GetAt(i).fBlue;
                    }
                    else if (i > 255 &&i < 512)
                    {
                        stGammaParm.gamma[1].r[i - 256] = m_agLutData.GetAt(i).fRed;
                        stGammaParm.gamma[1].g[i - 256] = m_agLutData.GetAt(i).fGreen;
                        stGammaParm.gamma[1].b[i - 256] = m_agLutData.GetAt(i).fBlue;
                    }
                }

                DWORD dwBufSize = sizeof(gamma_common_sharkl5);
                LPBYTE lpBuf = (LPBYTE)m_pObserver->m_pDutOprHelper->GetMemory(dwBufSize);
                memcpy(lpBuf, &stGammaParm, dwBufSize);
                if (m_pObserver->m_pDutOprHelper->WriteTuningModule(E_AWB, lpBuf, dwBufSize, BSL_CMD_WRITE_TUNING_MODULE))
                {
                    m_pObserver->Text_Output(_T("Write Reg success."), eUI_TEXT_INFO);
                }
                else
                {
                    m_pObserver->Text_Output(_T("Write Reg failed."), eUI_TEXT_INFO);
                    bError = FALSE;
                    errorid = ERR_WRITEGAMMA;
                    break;
                }

                if (m_pObserver->m_pDutOprHelper->WriteTuningModule(E_AWB, lpBuf, dwBufSize, BSL_CMD_WRITE_TUNING_MODULE_XML))
                {
                    m_pObserver->Text_Output(_T("Write Xml success."), eUI_TEXT_INFO);
                }
                else
                {
                    m_pObserver->Text_Output(_T("Write Xml failed."), eUI_TEXT_INFO);
                    bError = FALSE;
                    errorid = ERR_WRITEGAMMA;
                    break;
                }
                m_pObserver->m_pDutOprHelper->FreeData(lpBuf);


                // verify
                m_pObserver->Text_Output(_T("Start LUT Verify."), eUI_TEXT_INFO);
                for (UINT i = 0; i < m_tCaliPara.nVerifyCnt; i ++)
                {
                    LUT_CALI_VERIFY_T item = m_tCaliPara.szVerify[i];
                    DWORD dw08BitColor = RGB(item.pattern, item.pattern, item.pattern);
                    if (!measureGray08Bit(tMsrT, dw08BitColor))
                    {
                        bError = FALSE;
                        errorid = ERR_MEASURE;
                        break;
                    }
                    _stprintf(szInfo,_T("Measure Gray(%d, %d, %d) %.4f,%.4f,%.4f)"), 
                        GetRValue(dw08BitColor), GetGValue(dw08BitColor), GetBValue(dw08BitColor),
                        tMsrT.sx, tMsrT.sy, tMsrT.Lv);
                    m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO);
                    m_pObserver->m_pDutOprHelper->Log(szInfo);

                    double offsetX = fabs(m_tCaliPara.fTargetXDef - tMsrT.sx);
                    double offsetY = fabs(m_tCaliPara.fTargetYDef - tMsrT.sy);
                    
                    if (offsetX > item.x || offsetY > item.y)
                    {
                        _stprintf(szInfo,_T("Verify Gray Failed(%d, %d, %d) %.4f,%.4f"), 
                            GetRValue(dw08BitColor), GetGValue(dw08BitColor), GetBValue(dw08BitColor),
                            offsetX, offsetY);

                        bError = FALSE;
                        errorid = ERR_CAlILUT;
                        break;
                    }
                    else
                    {
                        _stprintf(szInfo,_T("Verify Gray Pass(%d, %d, %d) %.4f,%.4f"), 
                            GetRValue(dw08BitColor), GetGValue(dw08BitColor), GetBValue(dw08BitColor),
                            offsetX, offsetY);
                    }
                    m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO);
                    m_pObserver->m_pDutOprHelper->Log(szInfo);
                }

                m_pObserver->m_pDutOprHelper->SetPattern(0xFFFFFFFF);

            }
        }

    } while (0);

    
    CloseLogFile();
    m_bStopThread = TRUE;
    if (!bError)
    {
        m_pObserver->m_pDutOprHelper->SetPattern(0xFFFFFFFF);
        m_pObserver->Text_Output(_T("LUT Calibration Failed."), errorid);
        m_pObserver->Progress_Update(PROG_END, eUI_PROGRESS_GAMMA_CALI);
    }  
    else
    {
        m_pObserver->Progress_Update(PROG_END, eUI_PROGRESS_GAMMA_CALI);
        m_pObserver->Text_Output(_T("Pass"),   eUI_TEXT_INFO_PASS);
    }
}

void CLutCali::runcali1(void)
{
    TCHAR szInfo[MAX_PATH] = {0};

    LUT_TEST_DATA tCaliData;
    m_pObserver->Progress_Update(PROG_BEGIN, eUI_PROGRESS_WHITEPOINT_CALI);
    m_pObserver->Text_Output(_T("Begin LUT Calibration."), eUI_TEXT_INFO);

    int nCount = m_grayArray.GetSize();

    BOOL bError = TRUE;
    CA_MSR_RET_T tMsrT;
    DWORD dw08BitColor;
    vector<CA_MSR_RET_T> vecInputMsrList;
    do 
    {
        // R
        dw08BitColor = RGB(255, 0, 0);
        if (!measureGray08Bit(tMsrT, dw08BitColor))
        {
            bError = FALSE;
            break;
        }
        _stprintf(szInfo,_T("Measure Gray(%d, %d, %d) %.4f,%.4f,%.4f)"), 
            GetRValue(dw08BitColor), GetGValue(dw08BitColor), GetBValue(dw08BitColor),
            tMsrT.sx, tMsrT.sy, tMsrT.Lv);
        m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO);
        m_pObserver->m_pDutOprHelper->Log(szInfo);
        vecInputMsrList.push_back(tMsrT);

        // G
        dw08BitColor = RGB(0, 255, 0);
        if (!measureGray08Bit(tMsrT, dw08BitColor))
        {
            bError = FALSE;
            break;
        }
        _stprintf(szInfo,_T("Measure Gray(%d, %d, %d) %.4f,%.4f,%.4f)"), 
            GetRValue(dw08BitColor), GetGValue(dw08BitColor), GetBValue(dw08BitColor),
            tMsrT.sx, tMsrT.sy, tMsrT.Lv);
        m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO);
        m_pObserver->m_pDutOprHelper->Log(szInfo);
        vecInputMsrList.push_back(tMsrT);

        // B
        dw08BitColor = RGB(0, 0, 255);
        if (!measureGray08Bit(tMsrT, dw08BitColor))
        {
            bError = FALSE;
            break;
        }
        _stprintf(szInfo,_T("Measure Gray(%d, %d, %d) %.4f,%.4f,%.4f)"), 
            GetRValue(dw08BitColor), GetGValue(dw08BitColor), GetBValue(dw08BitColor),
            tMsrT.sx, tMsrT.sy, tMsrT.Lv);
        m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO);
        m_pObserver->m_pDutOprHelper->Log(szInfo);
        vecInputMsrList.push_back(tMsrT);

        // W
        dw08BitColor = RGB(255, 255, 255);
        if (!measureGray08Bit(tMsrT, dw08BitColor))
        {
            bError = FALSE;
            break;
        }
        _stprintf(szInfo,_T("Measure Gray(%d, %d, %d) %.4f,%.4f,%.4f)"), 
            GetRValue(dw08BitColor), GetGValue(dw08BitColor), GetBValue(dw08BitColor),
            tMsrT.sx, tMsrT.sy, tMsrT.Lv);
        m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO);
        m_pObserver->m_pDutOprHelper->Log(szInfo);
        vecInputMsrList.push_back(tMsrT);

        m_pObserver->Progress_Update(15, eUI_PROGRESS_GAMMA_CALI);

        // measure
        int nIndex = 0;
        while(!m_bStopThread && nIndex < nCount && m_pObserver->m_pDutOprHelper->IsOpened())
        {    
            DWORD dwColor = m_grayArray[nIndex];
            dw08BitColor = RGB(dwColor, dwColor, dwColor);
            if (!measureGray08Bit(tMsrT, dw08BitColor))
            {
                bError = FALSE;
                break;
            }
            _stprintf(szInfo,_T("Measure Gray(%d, %d, %d) %.4f,%.4f,%.4f)"), 
                GetRValue(dw08BitColor), GetGValue(dw08BitColor), GetBValue(dw08BitColor),
                tMsrT.sx, tMsrT.sy, tMsrT.Lv);
            m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO);
            m_pObserver->m_pDutOprHelper->Log(szInfo);
            vecInputMsrList.push_back(tMsrT);

            UINT nProcess = ((float)nIndex/(float)nCount)*80 + 15;
            nIndex++;
            m_pObserver->Progress_Update(nProcess, eUI_PROGRESS_GAMMA_CALI);
        }

    } while (0);

    if (bError)
    {
        int lut_num         = m_tCaliPara.nLutNum;
        int sample_num      = nCount;
        int sample_interval = 8;
        switch(sample_num)
        {
        case 33:
            sample_interval = 8;
            break;
        case 65:
            sample_interval = 4;
            break;
        case 129:
            sample_interval = 2;
            break;
        case 256:
            sample_interval = 1;
            break;
        }
        double target_gamma         = m_tCaliPara.fTargetGamma;
        double flag_auto_target_Lv  = m_tCaliPara.nAutoTargrtLv;
        if (m_tCaliPara.fTargetX != -1.0)
        {
            m_agLutData.RemoveAll();
            GammaCoreection(lut_num, sample_num, sample_interval, 
                target_gamma, flag_auto_target_Lv, m_tCaliPara.fTargetX, m_tCaliPara.fTargetY, vecInputMsrList, nCount);
        }
        else
        {
            m_agLutData.RemoveAll();
            GammaCoreection(lut_num, sample_num, sample_interval, 
                target_gamma, flag_auto_target_Lv, m_tCaliPara.fTargetXDef, m_tCaliPara.fTargetYDef, vecInputMsrList, nCount);
            if (m_tCaliPara.fTargetXStd != -1.0 && m_tCaliPara.fTargetYStd != -1.0)
                GammaCoreection(lut_num, sample_num, sample_interval, 
                    target_gamma, flag_auto_target_Lv, m_tCaliPara.fTargetXStd, m_tCaliPara.fTargetYStd, vecInputMsrList, nCount);
        }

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

        CloseLogFile();
        m_bStopThread = TRUE;
        m_pObserver->m_pDutOprHelper->SetPattern(0xFFFFFFFF);
        m_pObserver->Text_Output(_T("End LUT Calibration."), eUI_TEXT_INFO);
        m_pObserver->Text_Output(_T("Pass"),   eUI_TEXT_INFO_PASS);
        m_pObserver->Progress_Update(PROG_END, eUI_PROGRESS_GAMMA_CALI);
    }
    else
    {
        CloseLogFile();
        m_bStopThread = TRUE;
        m_pObserver->m_pDutOprHelper->SetPattern(0xFFFFFFFF);
        m_pObserver->Text_Output(_T("LUT Calibration Failed."), ERR_CAlILUT);
        m_pObserver->Progress_Update(PROG_END, eUI_PROGRESS_GAMMA_CALI);
    }
}

void CLutCali::GammaCoreection(int lut_num, int sample_num, int sample_interval, 
                               double target_gamma, int flag_auto_target_Lv, double fTargetX, double fTargetY, 
                               vector<CA_MSR_RET_T> &vecInputMsrList, int nCount)
{
    TCHAR szInfo[MAX_PATH] = {0};
    GAMMA_CORRECTION_DATA_T gamma_data;
    gamma_data.lut_num              = lut_num;
    gamma_data.sample_num           = sample_num;
    gamma_data.sample_interval      = sample_interval;
    gamma_data.target_gamma         = target_gamma;
    gamma_data.target_white_point.x = fTargetX;
    gamma_data.target_white_point.y = fTargetY;
    gamma_data.flag_auto_target_Lv  = flag_auto_target_Lv;
    Gamma_Coreection_mem_init(&gamma_data);

    int nIndex = 0;
    for (UINT i = 0; i < vecInputMsrList.size(); i++)
    {
        CA_MSR_RET_T &tMsrT = vecInputMsrList[i];
        if (0 == i)
        {
            gamma_data.R.x  = (double)tMsrT.sx;
            gamma_data.R.y  = (double)tMsrT.sy;
            gamma_data.R.CY = (double)tMsrT.Lv;
        }

        if (1 == i)
        {
            gamma_data.G.x  = (double)tMsrT.sx;
            gamma_data.G.y  = (double)tMsrT.sy;
            gamma_data.G.CY = (double)tMsrT.Lv;
        }

        if (2 == i)
        {
            gamma_data.B.x  = (double)tMsrT.sx;
            gamma_data.B.y  = (double)tMsrT.sy;
            gamma_data.B.CY = (double)tMsrT.Lv;
        }

        if (3 == i)
        {
            gamma_data.W.x  = (double)tMsrT.sx;
            gamma_data.W.y  = (double)tMsrT.sy;
            gamma_data.W.CY = (double)tMsrT.Lv;
        }
        
        if (i > 3)
        {
            gamma_data.pt_xyY_sample[nIndex].x  = (double)tMsrT.sx;
            gamma_data.pt_xyY_sample[nIndex].y  = (double)tMsrT.sy;
            gamma_data.pt_xyY_sample[nIndex].CY = (double)tMsrT.Lv;	
            nIndex ++;
        }
    }
    Gamma_Coreection_process(&gamma_data);

    for (int i = 0; i < gamma_data.lut_num; i++)
    {
        LUT_TEST_DATA tCaliData;
        tCaliData.fPointX = (float)i;
        tCaliData.fRed   = (int)floor(gamma_data.pt_rgb_gamma_out[i].r*1023.0);
        tCaliData.fGreen = (int)floor(gamma_data.pt_rgb_gamma_out[i].g*1023.0);
        tCaliData.fBlue  = (int)floor(gamma_data.pt_rgb_gamma_out[i].b*1023.0);
        m_agLutData.Add(tCaliData);

        _stprintf(szInfo,_T("Gamma_Coreection_process Out[%03d] : %.4f\t%.4f\t%.4f"), i,
            gamma_data.pt_rgb_gamma_out[i].r, gamma_data.pt_rgb_gamma_out[i].g, gamma_data.pt_rgb_gamma_out[i].b);
        m_pObserver->m_pDutOprHelper->Log(szInfo);
    }

    for (int i = 0; i < gamma_data.sample_num && i < vecInputMsrList.size() - 4; i++)
    {
        _stprintf(szInfo,_T("Gamma_Coreection_process Sample In[%03d] : %.4f\t%.4f\t%.4f\t%.4f\t%.4f\t%.4f"), i,
            gamma_data.pt_xyY_sample[i].x, gamma_data.pt_xyY_sample[i].y, gamma_data.pt_xyY_sample[i].CY,
            vecInputMsrList[i + 4].sx, vecInputMsrList[i + 4].sy, vecInputMsrList[i + 4].Lv);
        m_pObserver->m_pDutOprHelper->Log(szInfo);
    }

    Gamma_Coreection_mem_free(&gamma_data);
}