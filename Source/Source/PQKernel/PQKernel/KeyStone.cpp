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
#include "KeyStone.h"
extern "C"
{
	#include "keystone_dll.h"
	#include "keystone_dll_data.h"
}

CKeyStone::CKeyStone(void)
{
}

CKeyStone::~CKeyStone(void)
{
}

void CKeyStone::keystoeSwTop(LPVOID cfg_keystone, LPVOID reg_out)
{
	CFG_KEYSTONE_T *keystoneIn = (CFG_KEYSTONE_T*)cfg_keystone;
	REG_KEYSTONE_T *KeyStoneOut = (REG_KEYSTONE_T*)reg_out;

	keystoe_sw_top(keystoneIn, KeyStoneOut);
	//OutputDebugString(_T("keystoeSwTop End"));
}