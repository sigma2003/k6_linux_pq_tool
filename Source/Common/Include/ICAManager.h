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
#ifndef _ICA_MANAGER_H_
#define _ICA_MANAGER_H_

#ifdef  CAMANAGER_EXPORTS
	#define CA_MANAGER_API extern "C" __declspec(dllexport)
#else
	#define CA_MANAGER_API extern "C" __declspec(dllimport)
#endif

typedef enum CA_TYPE
{
    E_CA_210  = 0,
    E_CA_310  = 1,
    E_CA_410  = 2,
    E_CA_COUNT
};


typedef struct _CA_MSR_RET_T
{
	float sy;
	float sx;
	float Lv;
	long lT;
	_CA_MSR_RET_T ()
	{
		memset(this,0, sizeof(_CA_MSR_RET_T));
	}
} CA_MSR_RET_T;

class ICAManager
{
public:  
    virtual~ICAManager() = 0;
	virtual BOOL InitCA(UINT uPortType = 0) = 0;
	virtual void ExeCalZero() = 0;
	virtual BOOL Measure(CA_MSR_RET_T& stMsrRet) = 0;
    virtual LPCTSTR GetLastErrorMsg() = 0;

};

CA_MANAGER_API BOOL CreateCAManager( ICAManager** pCA, CA_TYPE eCaType );

CA_MANAGER_API void ReleaseCAManager( ICAManager* pCA);

#endif // _ICA_MANAGER_H__
