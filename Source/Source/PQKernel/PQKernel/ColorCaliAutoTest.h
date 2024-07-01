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
#include "color_calibration_auto_test_data.h"
#include "color_calibration_auto_test_dll.h"
}

class CColorCaliAutoTest : public CGammaCalibration
{
public:
	CColorCaliAutoTest(void);
	virtual ~CColorCaliAutoTest(void);
	virtual BOOL StartImp(LPVOID lpPara = NULL);

protected:
	virtual void run(void);


private:
    int m_nRegrassionCnt;
    int m_nMeasureDelay;
    int m_nPatternDelay;
    COLOR_CALIB_PARA_T m_stCaliPara;
    BOOL _colorCalibrationRegression(int nIndex, COLOR_CALIB_PARA_T *para);
    BOOL _measureData(COLORREF cr, CA_MSR_RET_T& tMsrT);

};
