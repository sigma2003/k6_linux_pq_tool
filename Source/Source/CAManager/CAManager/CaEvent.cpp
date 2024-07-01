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
#include "CA310Imp.h"

// CCaEvent

IMPLEMENT_DYNAMIC(CCaEvent, CCmdTarget)


CCaEvent::CCaEvent()
{
	pCAOpr = NULL;
	EnableAutomation();
}

CCaEvent::~CCaEvent()
{
}


void CCaEvent::OnFinalRelease()
{
	// 释放了对自动化对象的最后一个引用后，将调用
	// OnFinalRelease。基类将自动
	// 删除该对象。在调用该基类之前，请添加您的
	// 对象所需的附加清理代码。

	CCmdTarget::OnFinalRelease();
}


BEGIN_MESSAGE_MAP(CCaEvent, CCmdTarget)
END_MESSAGE_MAP()


BEGIN_DISPATCH_MAP(CCaEvent, CCmdTarget)
	DISP_FUNCTION(CCaEvent, "ExeCalZero", ExeCalZero, VT_EMPTY, VTS_NONE)
END_DISPATCH_MAP()

// 注意: 我们添加 IID_ICaEvent 支持
//  以支持来自 VBA 的类型安全绑定。此 IID 必须同附加到 .IDL 文件中的
//  调度接口的 GUID 匹配。

// {46222DD8-1F74-4CFC-98BA-1436B86B8D1B}
static const IID IID_ICaEvent =
{0xf7663750,0x5900,0x45eb,{0x90,0x5f,0x78,0xc5,0xd5,0x37,0x84,0x81}};

BEGIN_INTERFACE_MAP(CCaEvent, CCmdTarget)
	INTERFACE_PART(CCaEvent, IID_ICaEvent, Dispatch)
END_INTERFACE_MAP()


// CCaEvent 消息处理程序

void CCaEvent::ExeCalZero(void)
{
	if (pCAOpr)
	{
		pCAOpr->ExeCalZero();
	}
}
