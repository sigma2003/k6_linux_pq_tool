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

#if !defined(AFX_MEMORYMGR_H__5906FA6F_2A7A_46A7_9F58_9D045DABB64E__INCLUDED_)
#define AFX_MEMORYMGR_H__5906FA6F_2A7A_46A7_9F58_9D045DABB64E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CMemoryMgr  
{
public:
	CMemoryMgr();
	virtual ~CMemoryMgr();
public:
	BOOL 	Init( BOOL bUseMempool = TRUE );
	LPVOID	GetMemory( ULONG ulSize, ULONG *pRealSize = NULL);
	void 	FreeMemory( LPVOID lpMemBlock );
private:
	BOOL  m_bUseMempool;
};

#endif // !defined(AFX_MEMORYMGR_H__5906FA6F_2A7A_46A7_9F58_9D045DABB64E__INCLUDED_)
