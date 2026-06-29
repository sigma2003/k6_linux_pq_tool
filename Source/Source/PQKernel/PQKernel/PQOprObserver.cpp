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
#include "PQOprObserver.h"

CPQOprObserver::CPQOprObserver(void)
{
	m_bCAInitOK		= FALSE;
    m_dwCookie      = 0;
	m_pDutOprHelper = NULL;
	m_pCAOprHelper	= NULL;
	m_pfUIOprHelper = NULL;
}

CPQOprObserver::~CPQOprObserver(void)
{
}

void CPQOprObserver::Transfer_Data(WPARAM wparam, LPARAM lparam, EUI_DATA_ID eUIDataID)
{
	if (NULL == m_pfUIOprHelper)
	{
		return;
	}
    if (m_pfUIOprHelper->pPyTransferData)
    {
        OutputDebugString(_T("Transfer_Data"));
        m_pfUIOprHelper->pPyTransferData((LPBYTE)wparam, (UINT)lparam, m_dwCookie, eUIDataID);
    }
    else if (m_pfUIOprHelper->pIUI_Transfer_Data)
	{
		m_pfUIOprHelper->pIUI_Transfer_Data(wparam, lparam, m_dwCookie, eUIDataID, m_pfUIOprHelper->pUserData);
	}
}
void CPQOprObserver::Progress_Update(UINT nProgress,EUI_PROCESS_ID eUIProcessID)
{
	if (NULL == m_pfUIOprHelper)
	{
		return;
	}

    if (m_pfUIOprHelper->pPyUpdateProgress)
    {
        m_pfUIOprHelper->pPyUpdateProgress(nProgress, m_dwCookie, eUIProcessID);
    }
    else if (m_pfUIOprHelper->pIUI_Update_Progress)
	{
		m_pfUIOprHelper->pIUI_Update_Progress(nProgress, m_dwCookie, eUIProcessID, m_pfUIOprHelper->pUserData);
	}
}

void CPQOprObserver::Text_Output(LPCTSTR lpszStr, EUI_TEXT_ID eUITextID)
{
    if (NULL == m_pfUIOprHelper)
	{
        return;
	}

    if (m_pfUIOprHelper->pPyOutputText)
    {
        m_pfUIOprHelper->pPyOutputText(lpszStr, m_dwCookie, eUITextID);
    }
    else if (m_pfUIOprHelper->pIUI_Output_Text)
	{
		m_pfUIOprHelper->pIUI_Output_Text(lpszStr, m_dwCookie, eUITextID, m_pfUIOprHelper->pUserData);
    }
}
