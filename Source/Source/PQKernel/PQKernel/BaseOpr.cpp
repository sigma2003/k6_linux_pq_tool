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
#include "BaseOpr.h"

CBaseOpr::CBaseOpr(void)
{
	m_pObserver		= NULL;
	m_bStopThread	= TRUE;
}

CBaseOpr::~CBaseOpr(void)
{
}

BOOL CBaseOpr::StartImp(LPVOID /*lpPara*/ /*= NULL*/)
{
	if (NULL == m_pObserver || NULL == m_pObserver->m_pDutOprHelper)
	{
		if (m_pObserver)
		{
			m_pObserver->Text_Output(_T("Invalid parameter."),eUI_TEXT_ERROR);
		}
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

void CBaseOpr::StopImp()
{
	if (!m_bStopThread)
	{
		m_bStopThread = TRUE;
		CThread::join();
	}
}

void CBaseOpr::run(void)
{
	while(!m_bStopThread )
	{
		Sleep(1);
	}
	m_bStopThread = TRUE;
}
