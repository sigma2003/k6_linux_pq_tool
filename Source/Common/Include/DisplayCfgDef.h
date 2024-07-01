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
#ifndef _DISPLAY_CFG_DEF_H_
#define _DISPLAY_CFG_DEF_H_

typedef struct _GRAY_T_
{
	int nR;
	int nG;
	int nB;
	_GRAY_T_()
	{
		memset(this,0, sizeof(_GRAY_T_));
	}

}GRAY_T;

namespace LUT_V0
{
	const UINT MAX_COUNT = 256;
	typedef struct _LUT_DATA_T_
	{
		int		nVersion;  //enable = nVersion & 0x01
		GRAY_T	agData[MAX_COUNT];
		_LUT_DATA_T_()
		{
			memset(this,0, sizeof(_LUT_DATA_T_));
		}
	} LUT_DATA_T;
}

#endif  /* _DISPLAY_CFG_DEF_H_ */