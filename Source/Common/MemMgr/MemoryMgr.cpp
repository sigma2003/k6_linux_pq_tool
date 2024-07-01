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
#include "stdafx.h"
#include "MemoryMgr.h"
#include "dlmalloc.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMemoryMgr::CMemoryMgr()
{
	m_bUseMempool = TRUE;
}

CMemoryMgr::~CMemoryMgr()
{
}

BOOL CMemoryMgr::Init( BOOL bUseMempool)
{
	m_bUseMempool = bUseMempool;
	return TRUE;
}
LPVOID	CMemoryMgr::GetMemory( ULONG ulSize, ULONG *pRealSize)
{
	if( ulSize == 0)
	{
		return NULL;
	}
	if(pRealSize != NULL)
	{
		*pRealSize = ulSize;
	}
	if(m_bUseMempool)
	{
		return dlmalloc((size_t)ulSize);	
	}
	else
	{
		return (LPVOID)new BYTE[ulSize];
	}

}

void 	CMemoryMgr::FreeMemory( LPVOID lpMemBlock )
{
	if(lpMemBlock != NULL)
	{
		if(m_bUseMempool)
		{
			dlfree(lpMemBlock);
		}
		else
		{
			delete [] lpMemBlock;
		}
		lpMemBlock = NULL;
	}
}