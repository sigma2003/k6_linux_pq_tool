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
#include "PQKernel.h"
#include "PQKernelImp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IPQKernel::~IPQKernel(void)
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

// CPQKernelApp

BEGIN_MESSAGE_MAP(CPQKernelApp, CWinApp)
END_MESSAGE_MAP()


// CPQKernelApp 构造

CPQKernelApp::CPQKernelApp()
{
	// TODO: 在此处添加构造代码，
	// 将所有重要的初始化放置在 InitInstance 中
}


// 唯一的一个 CPQKernelApp 对象

CPQKernelApp g_theApp;


// CPQKernelApp 初始化

BOOL CPQKernelApp::InitInstance()
{
	CWinApp::InitInstance();

	return TRUE;
}

int CPQKernelApp::ExitInstance()
{
	// TODO: 在此添加专用代码和/或调用基类

	return CWinApp::ExitInstance();
}


PQKERNEL_API BOOL CreateKernel( IPQKernel** pKernel)
{
	BOOL bRet = FALSE;

	*pKernel = new CPQKernelImp;
	if( *pKernel )
	{
		bRet = TRUE;
	}
	return bRet;
}

PQKERNEL_API void ReleaseKernel( IPQKernel* pKernel)
{
	if(NULL != pKernel)
	{
		delete pKernel;
	}
}