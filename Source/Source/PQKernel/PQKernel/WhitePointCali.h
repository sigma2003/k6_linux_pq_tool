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
#include "GammaCalibration.h"

extern "C"
{
#include "Lut.h"
}

#define MAX_MSRARRAY_SIZE (7)

typedef CArray<CA_MSR_RET_T,CA_MSR_RET_T>	CMSRArray;
typedef CArray<LUT_TEST_DATA,LUT_TEST_DATA>	CLutDataT;
typedef struct 
{
    int index;
    float x;
    float y;
    float lv;
    float t_x;
    float t_y;
    float t_lv;
} TXYLv;

class CWhitePointCali : public CGammaCalibration
{


public:
	CWhitePointCali(void);
	virtual ~CWhitePointCali(void);
	virtual BOOL StartImp(LPVOID lpPara = NULL);

protected:
	virtual void run(void);
	
protected:
    BOOL m_bEnableGammaDo;
    int m_nDelayTimeMsr;
    int m_nDelayTimePar;
    int m_nSeparator;   
    int m_nLGrayStep;   
    int m_nHGrayStep;   
    int m_nStep;
    CString m_strPatternOrigAddr;
    CString m_strPatternMapAddr;

	LUT_CALI_PARAM  m_tCaliPara;
	CLutDataT		m_agLutData;
	float           m_fMinLv;
	float           m_fMaxLV;
    float           m_fTargetLv;

    // 1. measure min max LV with CA310
    BOOL measureMaxLv();
    // 2. enable gamma LUT before LUT calibration
    BOOL enableGamma();
    // 3. calculate Max LV.
    BOOL calculateMaxLv(DWORD& dwOutMaxLvGray);
    // 4. LOOP : 
    // calibrate LUT with gray points(index)
    // return: 0-Success 1-rgb>=1024 2-failed
    int calibrateLUT(DWORD dwIndex, DWORD dwInGray, DWORD& dwOutGray, BOOL bReCalTargetLv = TRUE);
    // 4-1. calculate Target LV with gray(index)
    float calculateTargetLV(DWORD dwIndex);
    // 4-2. write original reg 0x00000300 
    // 4-3. LOOP : 
    // measure Matrix Gray10Bit 
    BOOL measureMatrixGray10Bit(DWORD dwIndex, DWORD dwInGray, DWORD dwRgb, CMSRArray& agMsr);
    void getMatrixStep(DWORD dwIndex);
    BOOL measureGray10Bit(CA_MSR_RET_T& stMsrResult, DWORD dwInGray, DWORD cr);
    BOOL setOriginalPattern(DWORD dwInGray);
    // fitting LUT after measureMatrixGray10Bit
    BOOL fittingLUT(float fTargetLv, const CMSRArray& agMsr, OFFSET_INFO& tOffset);

    void calculateTempDeltaE(float x, float y, float lv, float targetLv);
    BOOL measureGray08Bit(CA_MSR_RET_T &stMsrResult, DWORD dwGray);

};
