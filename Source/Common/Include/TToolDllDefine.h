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
#ifndef _TTOOLDLLDEFINE_H_
#define _TTOOLDLLDEFINE_H_


/////////////////////////////////////////////////////////////////////////////


/// 禁止警告：模板未导出
#pragma warning (disable: 4251)

/// 禁止警告：MFC 基类未导出
#pragma warning (disable: 4275)


/////////////////////////////////////////////////////////////////////////////


/// 工具核心框架导出、导入定义
#ifdef FRAMEWORK_TOOL_CORE_EXPORTS

#define FRAMEWORK_TOOL_CORE_API __declspec(dllexport)

#elif defined(FRAMEWORK_TOOL_CORE_IMPORTS)

#define FRAMEWORK_TOOL_CORE_API __declspec(dllimport)

#else

#define FRAMEWORK_TOOL_CORE_API

#endif


/////////////////////////////////////////////////////////////////////////////


/// 工具界面框架导出、导入定义
#ifdef FRAMEWORK_TOOL_GUI_EXPORTS

#define FRAMEWORK_TOOL_GUI_API __declspec(dllexport)

#elif defined(FRAMEWORK_TOOL_GUI_IMPORTS)

#define FRAMEWORK_TOOL_GUI_API __declspec(dllimport)

#else

#define FRAMEWORK_TOOL_GUI_API

#endif


/////////////////////////////////////////////////////////////////////////////


#endif