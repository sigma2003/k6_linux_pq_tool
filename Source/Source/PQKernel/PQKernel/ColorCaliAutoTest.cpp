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
#include "ColorCaliAutoTest.h"

#include "OptionHelpper.h"

#include <math.h>
#include <vector>
using namespace std;

extern COptionHelpper g_cOHObject;

CColorCaliAutoTest::CColorCaliAutoTest(void)
{
}

CColorCaliAutoTest::~CColorCaliAutoTest(void)
{
}

BOOL CColorCaliAutoTest::StartImp(LPVOID lpPara)
{
	if (NULL == m_pObserver 
        || NULL == m_pObserver->m_pCAOprHelper 
        || NULL == m_pObserver->m_pDutOprHelper 
        || NULL == lpPara)
	{
		if (m_pObserver)
		{
			m_pObserver->Text_Output(_T("Invalid parameter."), eUI_TEXT_ERROR_CCAT);
		}
		return FALSE;
	}

	if (m_pObserver->m_pCAOprHelper && !m_pObserver->m_bCAInitOK)
	{
		m_pObserver->m_bCAInitOK = m_pObserver->m_pCAOprHelper->InitCA();
		if (!m_pObserver->m_bCAInitOK)
		{
			m_pObserver->Text_Output(_T("Unable to access CA equipment."), eUI_TEXT_ERROR_CCAT);
			return FALSE;
		}
	}

    // 
    m_nRegrassionCnt      = g_cOHObject.GetRegrassionCnt();
    m_nMeasureDelay       = g_cOHObject.GetSettingsInt(_T("DelayTime"), _T("Measure"));
    m_nPatternDelay       = g_cOHObject.GetSettingsInt(_T("DelayTime"), _T("SetPattern"));

    if (lpPara)
    {
        ZeroMemory(&m_stCaliPara, sizeof(COLOR_CALIB_PARA_T));
        m_stCaliPara = *(COLOR_CALIB_PARA_T*)lpPara;
    }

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


void CColorCaliAutoTest::run(void)
{
    // log and output
    m_pObserver->Progress_Update(PROG_BEGIN, eUI_PROGRESS_COLORCALI);
    m_pObserver->m_pDutOprHelper->Log(_T("Start Color Calibration Auto Test."));
    m_pObserver->Text_Output(_T("Start Color Calibration Auto Test."), eUI_TEXT_INFO_CCAT);

    int   nIndex           = 0;
    int   nCount           = m_grayArray.GetSize();
    TCHAR szInfo[MAX_PATH] = {0};
    while (!m_bStopThread && nIndex < nCount && m_pObserver->m_pDutOprHelper->IsOpened())
    {
        m_stCaliPara.rgb_target.R = GetRValue(m_grayArray[nIndex]);
        m_stCaliPara.rgb_target.G = GetGValue(m_grayArray[nIndex]);
        m_stCaliPara.rgb_target.B = GetBValue(m_grayArray[nIndex]);

        // log and output
        _stprintf(szInfo, _T("%03d Start Color Calibration Regression (%3d,%3d,%3d)."), 
                          nIndex, m_stCaliPara.rgb_target.R, m_stCaliPara.rgb_target.G, m_stCaliPara.rgb_target.B);
        m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO_CCAT);
        m_pObserver->m_pDutOprHelper->Log(szInfo);

        // COLOR_CALIBRATION_REGRESSION
        if (!_colorCalibrationRegression(nIndex, &m_stCaliPara))
        {
            _stprintf(szInfo, _T("%03d Color Calibration Regression Failed (%3d,%3d,%3d)."), 
                                nIndex, m_stCaliPara.rgb_target.R, m_stCaliPara.rgb_target.G, m_stCaliPara.rgb_target.B);
            m_pObserver->Text_Output(szInfo, eUI_TEXT_ERROR_CCAT);
            m_pObserver->m_pDutOprHelper->Log(szInfo);
            break;
        }

        // log and output
        _stprintf(szInfo, _T("%03d End Color Calibration Regression (%3d,%3d,%3d)."), 
                             nIndex, m_stCaliPara.rgb_target.R, m_stCaliPara.rgb_target.G, m_stCaliPara.rgb_target.B);
        m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO_CCAT);
        m_pObserver->m_pDutOprHelper->Log(szInfo);

        nIndex++;
    }
    
    m_bStopThread = TRUE;
    m_pObserver->Text_Output(_T("Complete Color Calibration Auto Test."), eUI_TEXT_INFO_CCAT);
    m_pObserver->m_pDutOprHelper->Log(_T("Complete Color Calibration Auto Test."));
    m_pObserver->m_pDutOprHelper->SetPattern(0xFFFFFFFF); // Reset pattern
    m_pObserver->Progress_Update(PROG_END, eUI_PROGRESS_COLORCALI);
}


BOOL CColorCaliAutoTest::_measureData(COLORREF cr, CA_MSR_RET_T& tMsrT)
{
    BOOL bRet = FALSE;

    do 
    {
        if (GetRValue(cr) > 255 || GetGValue(cr) > 255 || GetBValue(cr) > 255)
        {
            m_pObserver->m_pDutOprHelper->Log(_T("SetPattern R/G/B Offset > 255."));
            break;
        }

        // set pattern
        if (!m_pObserver->m_pDutOprHelper->SetPattern(cr))
        {
            break;
        }
        Sleep(m_nPatternDelay);

        // measure
        if (NULL == m_pObserver->m_pCAOprHelper || !m_pObserver->m_pCAOprHelper->Measure(tMsrT))
        {
            m_pObserver->m_pDutOprHelper->LogOprFmt(FALSE, _T("CA Measure COLORREF:RGB(%d,%d,%d)"), 
                                                    GetRValue(cr), GetGValue(cr), GetBValue(cr));
            break;
        }
        Sleep(m_nMeasureDelay);

        bRet = TRUE;

    } while (0);

    return bRet;
}

BOOL CColorCaliAutoTest::_colorCalibrationRegression(int nIndex, COLOR_CALIB_PARA_T *para)
{
    TCHAR szInfo[MAX_PATH] = {0};

    COLOR_CALIB_DATA_T               start_point_data  = {0};
    COLOR_CALIB_DATA_FOR_MEASURING_T seq_for_measuring = {0};
    COLOR_CALIB_DATA_MEASURED_T      data_mesuared     = {0};

    // 计算搜索初始点
    _stprintf(szInfo, _T("%03d color_calibration_Calculate_Parameters"), nIndex);
    m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO_CCAT);
    m_pObserver->m_pDutOprHelper->LogOprFmt(TRUE, szInfo);   
    color_calibration_Calculate_Parameters(para, &start_point_data);
    // 将初始点坐标发送给测试平台，在手机屏幕显示对应的RGB pattern
    // 从CA310读取当前的x，y lv值
    //start_point_data.xyY_measured.x  = 0.3068;
    //start_point_data.xyY_measured.y  = 0.2975;
    //start_point_data.xyY_measured.CY = 221.0369;
    DWORD        dwColor = RGB(start_point_data.rgb_input.R, start_point_data.rgb_input.G, start_point_data.rgb_input.B);
    CA_MSR_RET_T tMsrT;
    if (!_measureData(dwColor, tMsrT))
    {
        // log and output
        _stprintf(szInfo, _T("%03d FAILED Measure:start_point_data.rgb_input(%d,%d,%d)"), 
            nIndex, GetRValue(dwColor), GetGValue(dwColor), GetBValue(dwColor));
        m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO_CCAT);
        m_pObserver->m_pDutOprHelper->LogOprFmt(FALSE, szInfo); 
        return FALSE;                                               
    }

    start_point_data.xyY_measured.x  = tMsrT.sx;
    start_point_data.xyY_measured.y  = tMsrT.sy;
    start_point_data.xyY_measured.CY = tMsrT.Lv;
    // log and output
    _stprintf(szInfo, _T("%03d Parameters:start_point_data.rgb_input(%d,%d,%d), x=%.4f, y=%.4f, lv=%.4f"), 
        nIndex, GetRValue(dwColor), GetGValue(dwColor), GetBValue(dwColor), 
        start_point_data.xyY_measured.x, start_point_data.xyY_measured.y, start_point_data.xyY_measured.CY);
    m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO_CCAT);
    m_pObserver->m_pDutOprHelper->LogOprFmt(TRUE, szInfo);  

    _stprintf(szInfo, _T("%03d color_calibration_Calculate_Start_Point"), nIndex);
    m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO_CCAT);
    m_pObserver->m_pDutOprHelper->LogOprFmt(TRUE, szInfo); 
    color_calibration_Calculate_Start_Point(para, &start_point_data, &seq_for_measuring);
    int nRegrassionIndex = 0;
    data_mesuared.regression_cnt = 0; // 搜索计数器置零
    while (!seq_for_measuring.flag_regrassion_stop)
    {
        if (m_bStopThread)
            return TRUE;

        if (nRegrassionIndex == m_nRegrassionCnt)
            break;

        // 更新数据
        // 将生成的rgb数组发送给屏幕，在屏幕上显示对应的pattern。通过CA310将对应的x，y， lv写入data_measured.xyY_array_in中
        // 此处模拟从CA310获得数据
        // 注意，rgb对应的xyLv必须严格对应
        /*if (nRegrassionIndex == 0)
        {
            data_mesuared.xyY_array_in[0].x=0.3076;data_mesuared.xyY_array_in[0].y=0.2990;data_mesuared.xyY_array_in[0].CY=180.994;
            data_mesuared.xyY_array_in[1].x=0.2928;data_mesuared.xyY_array_in[1].y=0.2751;data_mesuared.xyY_array_in[1].CY=184.383;
            data_mesuared.xyY_array_in[2].x=0.2816;data_mesuared.xyY_array_in[2].y=0.2570;data_mesuared.xyY_array_in[2].CY=187.476;
            data_mesuared.xyY_array_in[3].x=0.3049;data_mesuared.xyY_array_in[3].y=0.3214;data_mesuared.xyY_array_in[3].CY=207.881;
            data_mesuared.xyY_array_in[4].x=0.2912;data_mesuared.xyY_array_in[4].y=0.2968;data_mesuared.xyY_array_in[4].CY=211.257;
            data_mesuared.xyY_array_in[5].x=0.2807;data_mesuared.xyY_array_in[5].y=0.2780;data_mesuared.xyY_array_in[5].CY=214.280;
            data_mesuared.xyY_array_in[6].x=0.3025;data_mesuared.xyY_array_in[6].y=0.3416;data_mesuared.xyY_array_in[6].CY=235.380;
            data_mesuared.xyY_array_in[7].x=0.2897;data_mesuared.xyY_array_in[7].y=0.3166;data_mesuared.xyY_array_in[7].CY=238.752;
            data_mesuared.xyY_array_in[8].x=0.2800;data_mesuared.xyY_array_in[8].y=0.2974;data_mesuared.xyY_array_in[8].CY=241.862;
            data_mesuared.xyY_array_in[9].x=0.3249;data_mesuared.xyY_array_in[9].y=0.2997;data_mesuared.xyY_array_in[9].CY=190.864;
            data_mesuared.xyY_array_in[10].x=0.3091;data_mesuared.xyY_array_in[10].y=0.2767;data_mesuared.xyY_array_in[10].CY=194.133;
            data_mesuared.xyY_array_in[11].x=0.2971;data_mesuared.xyY_array_in[11].y=0.2593;data_mesuared.xyY_array_in[11].CY=197.271;
            data_mesuared.xyY_array_in[12].x=0.3213;data_mesuared.xyY_array_in[12].y=0.3210;data_mesuared.xyY_array_in[12].CY=217.570;
            data_mesuared.xyY_array_in[13].x=0.2955;data_mesuared.xyY_array_in[13].y=0.2794;data_mesuared.xyY_array_in[13].CY=224.031;
            data_mesuared.xyY_array_in[14].x=0.3180;data_mesuared.xyY_array_in[14].y=0.3403;data_mesuared.xyY_array_in[14].CY=245.159;
            data_mesuared.xyY_array_in[15].x=0.3045;data_mesuared.xyY_array_in[15].y=0.3164;data_mesuared.xyY_array_in[15].CY=248.509;
            data_mesuared.xyY_array_in[16].x=0.2940;data_mesuared.xyY_array_in[16].y=0.2979;data_mesuared.xyY_array_in[16].CY=251.610;
            data_mesuared.xyY_array_in[17].x=0.3398;data_mesuared.xyY_array_in[17].y=0.3003;data_mesuared.xyY_array_in[17].CY=199.909;
            data_mesuared.xyY_array_in[18].x=0.3233;data_mesuared.xyY_array_in[18].y=0.2782;data_mesuared.xyY_array_in[18].CY=203.386;
            data_mesuared.xyY_array_in[19].x=0.3107;data_mesuared.xyY_array_in[19].y=0.2613;data_mesuared.xyY_array_in[19].CY=206.405;
            data_mesuared.xyY_array_in[20].x=0.3354;data_mesuared.xyY_array_in[20].y=0.3207;data_mesuared.xyY_array_in[20].CY=226.846;
            data_mesuared.xyY_array_in[21].x=0.3202;data_mesuared.xyY_array_in[21].y=0.2980;data_mesuared.xyY_array_in[21].CY=230.161;
            data_mesuared.xyY_array_in[22].x=0.3084;data_mesuared.xyY_array_in[22].y=0.2805;data_mesuared.xyY_array_in[22].CY=233.207;
            data_mesuared.xyY_array_in[23].x=0.3315;data_mesuared.xyY_array_in[23].y=0.3392;data_mesuared.xyY_array_in[23].CY=254.269;
            data_mesuared.xyY_array_in[24].x=0.3174;data_mesuared.xyY_array_in[24].y=0.3163;data_mesuared.xyY_array_in[24].CY=257.583;
            data_mesuared.xyY_array_in[25].x=0.3064;data_mesuared.xyY_array_in[25].y=0.2984;data_mesuared.xyY_array_in[25].CY=260.680;
        }
        else if (nRegrassionIndex == 1)
        {
            data_mesuared.xyY_array_in[0].x=0.3038; data_mesuared.xyY_array_in[0].y=0.3227; data_mesuared.xyY_array_in[0].CY=187.204;
            data_mesuared.xyY_array_in[1].x=0.2968; data_mesuared.xyY_array_in[1].y=0.3100; data_mesuared.xyY_array_in[1].CY=188.582;
            data_mesuared.xyY_array_in[2].x=0.2896; data_mesuared.xyY_array_in[2].y=0.2969; data_mesuared.xyY_array_in[2].CY=190.324;
            data_mesuared.xyY_array_in[3].x=0.3024; data_mesuared.xyY_array_in[3].y=0.3344; data_mesuared.xyY_array_in[3].CY=201.202;
            data_mesuared.xyY_array_in[4].x=0.2957; data_mesuared.xyY_array_in[4].y=0.3216; data_mesuared.xyY_array_in[4].CY=202.647;
            data_mesuared.xyY_array_in[5].x=0.2888; data_mesuared.xyY_array_in[5].y=0.3084; data_mesuared.xyY_array_in[5].CY=204.272;
            data_mesuared.xyY_array_in[6].x=0.3011; data_mesuared.xyY_array_in[6].y=0.3450; data_mesuared.xyY_array_in[6].CY=214.763;
            data_mesuared.xyY_array_in[7].x=0.2947; data_mesuared.xyY_array_in[7].y=0.3322; data_mesuared.xyY_array_in[7].CY=216.289;
            data_mesuared.xyY_array_in[8].x=0.2881; data_mesuared.xyY_array_in[8].y=0.3189; data_mesuared.xyY_array_in[8].CY=217.966;
            data_mesuared.xyY_array_in[9].x=0.3135; data_mesuared.xyY_array_in[9].y=0.3224; data_mesuared.xyY_array_in[9].CY=192.172;
            data_mesuared.xyY_array_in[10].x=0.3062; data_mesuared.xyY_array_in[10].y=0.3101; data_mesuared.xyY_array_in[10].CY=193.658;
            data_mesuared.xyY_array_in[11].x=0.2987; data_mesuared.xyY_array_in[11].y=0.2973; data_mesuared.xyY_array_in[11].CY=195.339;
            data_mesuared.xyY_array_in[12].x=0.3118; data_mesuared.xyY_array_in[12].y=0.3338; data_mesuared.xyY_array_in[12].CY=206.234;
            data_mesuared.xyY_array_in[13].x=0.2977; data_mesuared.xyY_array_in[13].y=0.3085; data_mesuared.xyY_array_in[13].CY=209.337;
            data_mesuared.xyY_array_in[14].x=0.3103; data_mesuared.xyY_array_in[14].y=0.3442; data_mesuared.xyY_array_in[14].CY=219.841;
            data_mesuared.xyY_array_in[15].x=0.3036; data_mesuared.xyY_array_in[15].y=0.3317; data_mesuared.xyY_array_in[15].CY=221.289;
            data_mesuared.xyY_array_in[16].x=0.2967; data_mesuared.xyY_array_in[16].y=0.3187; data_mesuared.xyY_array_in[16].CY=222.967;
            data_mesuared.xyY_array_in[17].x=0.3224; data_mesuared.xyY_array_in[17].y=0.3221; data_mesuared.xyY_array_in[17].CY=197.082;
            data_mesuared.xyY_array_in[18].x=0.3150; data_mesuared.xyY_array_in[18].y=0.3101; data_mesuared.xyY_array_in[18].CY=198.541;
            data_mesuared.xyY_array_in[19].x=0.3072; data_mesuared.xyY_array_in[19].y=0.2976; data_mesuared.xyY_array_in[19].CY=200.294;
            data_mesuared.xyY_array_in[20].x=0.3205; data_mesuared.xyY_array_in[20].y=0.3332; data_mesuared.xyY_array_in[20].CY=211.123;
            data_mesuared.xyY_array_in[21].x=0.3134; data_mesuared.xyY_array_in[21].y=0.3212; data_mesuared.xyY_array_in[21].CY=212.589;
            data_mesuared.xyY_array_in[22].x=0.3059; data_mesuared.xyY_array_in[22].y=0.3085; data_mesuared.xyY_array_in[22].CY=214.239;
            data_mesuared.xyY_array_in[23].x=0.3187; data_mesuared.xyY_array_in[23].y=0.3434; data_mesuared.xyY_array_in[23].CY=224.790;
            data_mesuared.xyY_array_in[24].x=0.3119; data_mesuared.xyY_array_in[24].y=0.3312; data_mesuared.xyY_array_in[24].CY=226.215;
            data_mesuared.xyY_array_in[25].x=0.3047; data_mesuared.xyY_array_in[25].y=0.3185; data_mesuared.xyY_array_in[25].CY=227.934;
        }
        else if (nRegrassionIndex == 2)
        {
            data_mesuared.xyY_array_in[0].x=0.3116;data_mesuared.xyY_array_in[0].y=0.3319;data_mesuared.xyY_array_in[0].CY=221.611;
            data_mesuared.xyY_array_in[1].x=0.3101;data_mesuared.xyY_array_in[1].y=0.3292;data_mesuared.xyY_array_in[1].CY=221.934;
            data_mesuared.xyY_array_in[2].x=0.3082;data_mesuared.xyY_array_in[2].y=0.3259;data_mesuared.xyY_array_in[2].CY=222.302;
            data_mesuared.xyY_array_in[3].x=0.3113;data_mesuared.xyY_array_in[3].y=0.3340;data_mesuared.xyY_array_in[3].CY=224.625;
            data_mesuared.xyY_array_in[4].x=0.3098;data_mesuared.xyY_array_in[4].y=0.3313;data_mesuared.xyY_array_in[4].CY=224.921;
            data_mesuared.xyY_array_in[5].x=0.3080;data_mesuared.xyY_array_in[5].y=0.3281;data_mesuared.xyY_array_in[5].CY=225.254;
            data_mesuared.xyY_array_in[6].x=0.3109;data_mesuared.xyY_array_in[6].y=0.3366;data_mesuared.xyY_array_in[6].CY=228.189;
            data_mesuared.xyY_array_in[7].x=0.3094;data_mesuared.xyY_array_in[7].y=0.3339;data_mesuared.xyY_array_in[7].CY=228.461;
            data_mesuared.xyY_array_in[8].x=0.3076;data_mesuared.xyY_array_in[8].y=0.3306;data_mesuared.xyY_array_in[8].CY=228.911;
            data_mesuared.xyY_array_in[9].x=0.3137;data_mesuared.xyY_array_in[9].y=0.3318;data_mesuared.xyY_array_in[9].CY=222.874;
            data_mesuared.xyY_array_in[10].x=0.3122;data_mesuared.xyY_array_in[10].y=0.3291;data_mesuared.xyY_array_in[10].CY=223.204;
            data_mesuared.xyY_array_in[11].x=0.3103;data_mesuared.xyY_array_in[11].y=0.3258;data_mesuared.xyY_array_in[11].CY=223.629;
            data_mesuared.xyY_array_in[12].x=0.3134;data_mesuared.xyY_array_in[12].y=0.3339;data_mesuared.xyY_array_in[12].CY=225.833;
            data_mesuared.xyY_array_in[13].x=0.3100;data_mesuared.xyY_array_in[13].y=0.3279;data_mesuared.xyY_array_in[13].CY=226.573;
            data_mesuared.xyY_array_in[14].x=0.3130;data_mesuared.xyY_array_in[14].y=0.3365;data_mesuared.xyY_array_in[14].CY=229.412;
            data_mesuared.xyY_array_in[15].x=0.3115;data_mesuared.xyY_array_in[15].y=0.3338;data_mesuared.xyY_array_in[15].CY=229.711;
            data_mesuared.xyY_array_in[16].x=0.3097;data_mesuared.xyY_array_in[16].y=0.3305;data_mesuared.xyY_array_in[16].CY=230.173;
            data_mesuared.xyY_array_in[17].x=0.3158;data_mesuared.xyY_array_in[17].y=0.3316;data_mesuared.xyY_array_in[17].CY=224.145;
            data_mesuared.xyY_array_in[18].x=0.3142;data_mesuared.xyY_array_in[18].y=0.3290;data_mesuared.xyY_array_in[18].CY=224.436;
            data_mesuared.xyY_array_in[19].x=0.3123;data_mesuared.xyY_array_in[19].y=0.3257;data_mesuared.xyY_array_in[19].CY=224.831;
            data_mesuared.xyY_array_in[20].x=0.3154;data_mesuared.xyY_array_in[20].y=0.3338;data_mesuared.xyY_array_in[20].CY=227.017;
            data_mesuared.xyY_array_in[21].x=0.3139;data_mesuared.xyY_array_in[21].y=0.3311;data_mesuared.xyY_array_in[21].CY=227.383;
            data_mesuared.xyY_array_in[22].x=0.3120;data_mesuared.xyY_array_in[22].y=0.3278;data_mesuared.xyY_array_in[22].CY=227.752;
            data_mesuared.xyY_array_in[23].x=0.3150;data_mesuared.xyY_array_in[23].y=0.3363;data_mesuared.xyY_array_in[23].CY=230.642;
            data_mesuared.xyY_array_in[24].x=0.3135;data_mesuared.xyY_array_in[24].y=0.3336;data_mesuared.xyY_array_in[24].CY=230.939;
            data_mesuared.xyY_array_in[25].x=0.3117;data_mesuared.xyY_array_in[25].y=0.3304;data_mesuared.xyY_array_in[25].CY=231.384;
        }*/

        for (int i = 0; i < seq_for_measuring.vec_num; i++)
        {
            if (m_bStopThread)
                return TRUE;

            CA_MSR_RET_T tMsrT;
            DWORD dwColor = RGB(seq_for_measuring.rgb_array_for_test[i].R, 
                                seq_for_measuring.rgb_array_for_test[i].G, 
                                seq_for_measuring.rgb_array_for_test[i].B);
            if (!_measureData(dwColor, tMsrT))
            {
                // log and output
                _stprintf(szInfo, _T("%03d %d/%d %d FAILED Measure:rgb_array_in.rgb(%d,%d,%d)"), 
                    nIndex, nRegrassionIndex, m_nRegrassionCnt, i, 
                    GetRValue(dwColor), GetGValue(dwColor), GetBValue(dwColor));
                m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO_CCAT);
                m_pObserver->m_pDutOprHelper->LogOprFmt(FALSE, szInfo); 
                return FALSE;
            }

            data_mesuared.rgb_array_in[i].R  = seq_for_measuring.rgb_array_for_test[i].R;
            data_mesuared.rgb_array_in[i].G  = seq_for_measuring.rgb_array_for_test[i].G;
            data_mesuared.rgb_array_in[i].B  = seq_for_measuring.rgb_array_for_test[i].B;
            data_mesuared.xyY_array_in[i].x  = tMsrT.sx;
            data_mesuared.xyY_array_in[i].y  = tMsrT.sy;
            data_mesuared.xyY_array_in[i].CY = tMsrT.Lv;

            // log and output
            m_pObserver->m_pDutOprHelper->LogOprFmt(TRUE, _T("CA Measure COLORREF:RGB(%d,%d,%d), x=%.4f, y=%.4f, lv=%.3f"),
                GetRValue(dwColor), GetGValue(dwColor), GetBValue(dwColor), 
                tMsrT.sx, tMsrT.sy, tMsrT.Lv);
        }

        data_mesuared.last_regression_min_delta_e = seq_for_measuring.current_regression_min_delta_e;
        data_mesuared.last_regression_rgb         = seq_for_measuring.current_regression_rgb;
        data_mesuared.step_len                    = seq_for_measuring.step_len;
        data_mesuared.vec_num                     = seq_for_measuring.vec_num;
        data_mesuared.regression_cnt++;

        // 搜索
        _stprintf(szInfo, _T("%03d_%d/%d color_calibration_Neighborhood_Search"), nIndex, nRegrassionIndex, m_nRegrassionCnt);
        m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO_CCAT);
        m_pObserver->m_pDutOprHelper->LogOprFmt(TRUE, szInfo);
        color_calibration_Neighborhood_Search(para, &data_mesuared, &seq_for_measuring);
        _stprintf(szInfo, _T("%03d_%d/%d_Neighborhood_Search:flag=%d final_rgb=%d,%d,%d minDeltae=%.8f"), 
            nIndex, nRegrassionIndex, m_nRegrassionCnt,
            seq_for_measuring.flag_regrassion_stop,
            seq_for_measuring.rgb_final.R, seq_for_measuring.rgb_final.G, seq_for_measuring.rgb_final.B,
            seq_for_measuring.current_regression_min_delta_e);
        m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO_CCAT);
        m_pObserver->m_pDutOprHelper->LogOprFmt(TRUE, szInfo); 

        nRegrassionIndex ++;
    }


    // 搜索完毕，将结果存入log
    COLORCALI_TEST_DATA stColorCaliTestData;
    if (seq_for_measuring.flag_regrassion_stop == SEARCH_STOP_OVERRUN)
    {
        stColorCaliTestData.nIndex      = nIndex;
        stColorCaliTestData.nResultType = 1; // SEARCH_STOP_OVERRUN
        stColorCaliTestData.dwTargetRgb = RGB(para->rgb_target.R, para->rgb_target.G, para->rgb_target.B);
        stColorCaliTestData.dwFinalRgb  = RGB(seq_for_measuring.rgb_final.R, seq_for_measuring.rgb_final.G, seq_for_measuring.rgb_final.B);
        stColorCaliTestData.fMinDeltaE  = seq_for_measuring.current_regression_min_delta_e;

        // log and output
        _stprintf(szInfo, _T("%03d OVERRUN_Neighborhood_Search:flag=%d finalRgb=%d,%d,%d minDeltae=%.8f"), 
            nIndex, 
            seq_for_measuring.flag_regrassion_stop,
            seq_for_measuring.rgb_final.R, seq_for_measuring.rgb_final.G, seq_for_measuring.rgb_final.B,
            seq_for_measuring.current_regression_min_delta_e);
    } 
    else if (seq_for_measuring.flag_regrassion_stop == SEARCH_STOP_FIND_RGB)
    {
        stColorCaliTestData.nIndex      = nIndex;
        stColorCaliTestData.nResultType = 0; // OK
        stColorCaliTestData.dwTargetRgb = RGB(para->rgb_target.R, para->rgb_target.G, para->rgb_target.B);
        stColorCaliTestData.dwFinalRgb  = RGB(seq_for_measuring.rgb_final.R, seq_for_measuring.rgb_final.G, seq_for_measuring.rgb_final.B);
        stColorCaliTestData.fMinDeltaE  = seq_for_measuring.current_regression_min_delta_e;
     
        // log and output
        _stprintf(szInfo, _T("%03d FIND_RGB_Neighborhood_Search:flag=%d finalRgb=%d,%d,%d minDeltae=%.8f"), 
            nIndex,
            seq_for_measuring.flag_regrassion_stop,
            seq_for_measuring.rgb_final.R, seq_for_measuring.rgb_final.G, seq_for_measuring.rgb_final.B,
            seq_for_measuring.current_regression_min_delta_e);
    }
    else if (SEARCH_CONTINUE == seq_for_measuring.flag_regrassion_stop && nIndex == m_nRegrassionCnt)
    {
        stColorCaliTestData.nIndex      = nIndex;
        stColorCaliTestData.nResultType = 2; // out of regression count
        stColorCaliTestData.dwTargetRgb = RGB(para->rgb_target.R, para->rgb_target.G, para->rgb_target.B);
        stColorCaliTestData.dwFinalRgb  = RGB(seq_for_measuring.rgb_final.R, seq_for_measuring.rgb_final.G, seq_for_measuring.rgb_final.B);
        stColorCaliTestData.fMinDeltaE  = seq_for_measuring.current_regression_min_delta_e;

        // log and output
        _stprintf(szInfo, _T("%03d OUT_Neighborhood_Search:flag=%d finalRgb=%d,%d,%d LastDeltae=%.8f"), 
            nIndex,
            seq_for_measuring.flag_regrassion_stop,
            seq_for_measuring.rgb_final.R, seq_for_measuring.rgb_final.G, seq_for_measuring.rgb_final.B,
            seq_for_measuring.current_regression_min_delta_e);

    }
    m_pObserver->Text_Output(szInfo, eUI_TEXT_INFO_CCAT);
    m_pObserver->m_pDutOprHelper->LogOprFmt(TRUE, szInfo); 

    DWORD dwBufSize = sizeof(COLORCALI_TEST_DATA);
    LPBYTE lpBuf    = (LPBYTE)(m_pObserver->m_pDutOprHelper->GetMemory(dwBufSize));
    if (lpBuf)
    {
        memcpy(lpBuf, &stColorCaliTestData, dwBufSize); 
    }
    m_pObserver->Transfer_Data((WPARAM)lpBuf, dwBufSize, eUI_DATA_COLORCALI_RESULT);

    return TRUE;
}