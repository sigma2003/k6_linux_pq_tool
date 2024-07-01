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
#include "CAManager.h"
#include "CA310Imp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
ICAManager::~ICAManager(void)
{

}
//
//TODO: 如果此 DLL 相对于 MFC DLL 是动态链接的，
//		则从此 DLL 导出的任何调入
//		MFC 的函数必须将 AFX_MANAGE_STATE 宏添加到
//		该函数的最前面。
//
//		例如:
//
//		extern "C" BOOL PASCAL EXPORT ExportedFunction()
//		{
//			AFX_MANAGE_STATE(AfxGetStaticModuleState());
//			// 此处为普通函数体
//		}
//
//		此宏先于任何 MFC 调用
//		出现在每个函数中十分重要。这意味着
//		它必须作为函数中的第一个语句
//		出现，甚至先于所有对象变量声明，
//		这是因为它们的构造函数可能生成 MFC
//		DLL 调用。
//
//		有关其他详细信息，
//		请参阅 MFC 技术说明 33 和 58。
//

// CCAManagerApp

BEGIN_MESSAGE_MAP(CCAManagerApp, CWinApp)
END_MESSAGE_MAP()


// CCAManagerApp 构造

CCAManagerApp::CCAManagerApp()
{
	// TODO: 在此处添加构造代码，
	// 将所有重要的初始化放置在 InitInstance 中
}


// 唯一的一个 CCAManagerApp 对象

CCAManagerApp g_theApp;


// CCAManagerApp 初始化

BOOL CCAManagerApp::InitInstance()
{
	CWinApp::InitInstance();
	::CoInitialize(NULL);
	AfxOleInit();

	return TRUE;
}

int CCAManagerApp::ExitInstance()
{
	// TODO: 在此添加专用代码和/或调用基类
	::CoUninitialize();
	return CWinApp::ExitInstance();
}

CA_MANAGER_API BOOL CreateCAManager( ICAManager** pCA, CA_TYPE eCaType )
{
	BOOL bRet = FALSE;
    *pCA = new CCA310Imp(eCaType);
    if( *pCA )
    {
        bRet = TRUE;
    }
	return bRet;
}

CA_MANAGER_API void ReleaseCAManager( ICAManager* pCA )
{
	if(NULL != pCA)
	{
		delete pCA;
	}
}

