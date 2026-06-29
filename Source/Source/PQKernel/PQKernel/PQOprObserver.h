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

#include "DutOpr.h"
#include "ICAManager.h"
class CPQOprObserver
{
public:
	CPQOprObserver(void);
	virtual ~CPQOprObserver(void);

public:
	void Transfer_Data(WPARAM wparam,LPARAM lparam, EUI_DATA_ID eUIDataID);
	void Progress_Update(UINT nProgress,EUI_PROCESS_ID eUIProcessID);
	void Text_Output(LPCTSTR lpszStr, EUI_TEXT_ID eUITextID);
    //void Text_Output(EUI_TEXT_ID eUITextID, LPCTSTR lpszFmt, ... )
public:
	BOOL			m_bCAInitOK;
	DWORD			m_dwCookie;
	CDutOpr*		m_pDutOprHelper;
	ICAManager*		m_pCAOprHelper;
	IUIInterface*   m_pfUIOprHelper;
};
