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
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif
#define  BMOPR_ERROR_CODE_LIMIT (4999)
CString ErrorToString(int status);
typedef enum
{
    E_SUCCEED   = 0,
    // Common error code (5000~9999)
	ERR_INVALID_PARAMENTER		= 5000,
    ERR_INSUFFICIENT_MEMORY     = 5001,             
	ERR_CREATE_FILE				= 5002,        
	ERR_OPEN_FILE				= 5003,  
	ERR_EMPTY_FILE				= 5004,  



    //DUT Opr       error code (10000+ ~14999) 
	E_READ_LCD_TUNING			= 10000,

	//CA Opr       error code (20000+ ~20999) 
    ERR_CREAT_CA_OBJ			= 20000,
    ERR_INI_CA_OBJ			    = 20001,

    E_UNDEFINE_ERR
};
