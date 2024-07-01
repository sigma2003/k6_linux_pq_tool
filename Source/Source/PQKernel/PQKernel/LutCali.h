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
#include "WhitePointCali.h"
#include <vector>

using namespace std;
extern "C"
{
    #include "Lut.h"
}

#define MAX_MSRARRAY_SIZE (7)

class CLutCali : public CWhitePointCali
{


public:
	CLutCali(void);
	virtual ~CLutCali(void);
	virtual BOOL StartImp(LPVOID lpPara = NULL);

protected:
	virtual void run(void);
    void GammaCoreection(int lut_num, int sample_num, int sample_interval, double target_gamma, int flag_auto_target_Lv, double fTargetX, double fTargetY, vector<CA_MSR_RET_T> &vecInputMsrList, int nCount);
    void runcali0(void);
    void runcali1(void);
};
