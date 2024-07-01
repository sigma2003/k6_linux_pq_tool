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
#include "ErrorToString.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CString ErrorToString(int status)
{
	CString s;
	switch (status)
	{
    case E_SUCCEED:
        s = _T("SUCCEED");
        break;
    // Common error code (5000~9999)
	case ERR_INVALID_PARAMENTER://     = 5000,              /* Invalid paramente */
		s = _T("Invalid paramenter. ");
		break;
    case ERR_INSUFFICIENT_MEMORY://     = 5001,              /* Insufficient memory */
        s = _T("Insufficient memory. ");
        break;
	case ERR_CREATE_FILE:		//     = 5002,              /* Create file fail. */
		s = _T("Create file fail. ");
		break;
	case ERR_OPEN_FILE:			//     = 5003,              /* Open file fail. */
		s = _T("Open file fail. ");
		break;
	case ERR_EMPTY_FILE:		//     = 5004,              /* File size is zero. */
		s = _T("File size is zero. ");
		break;

		
		

	//DUT Opr       error code (10000+ ~14999) 
	case E_READ_LCD_TUNING:		//     = 10000,              /* Read LCD Tuning file fail. */
		s = _T("Read LCD Tuning file fail. ");
		break;

	default:
        s = _T("Unknow error. ");
		break;
	}
	CString t;
	t.Format(_T(" (Error code = %d)"), status);
	s = s + t;
	return s;
}
