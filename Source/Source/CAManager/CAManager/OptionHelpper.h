  /*
   * SPDX-FileCopyrightText: 2016-2022 Unisoc (Shanghai) Technologies Co., Ltd
   * SPDX-License-Identifier: LicenseRef-Unisoc-General-1.0
   *
   * Copyright 2016-2022 Unisoc (Shanghai) Technologies Co., Ltd.
   * Licensed under the Unisoc General Software License, version 1.0 (the License);
   * you may not use this file except in compliance with the License.
   * You may obtain a copy of the License at
   * https://www.unisoc.com/en_us/license/UNISOC_GENERAL_LICENSE_V1.0-EN_US
   * Software distributed under the License is distributed on an "AS IS" BASIS,
   * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
   * See the Unisoc General Software License, version 1.0 for more details.
   */
// OptionHelpper.h: interface for the COptionHelpper class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_OPTIONHELPPER_H__CBDB797D_51F4_445D_AF7B_6DFD23D35CB4__INCLUDED_)
#define AFX_OPTIONHELPPER_H__CBDB797D_51F4_445D_AF7B_6DFD23D35CB4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class COptionHelpper  
{
public:
	COptionHelpper();
	virtual ~COptionHelpper();
public:
	int GetLogFlag();
	int GetTimeout( LPCTSTR lpszOperation );
    float GetSettingsFloat(LPCTSTR lpAppName, LPCTSTR lpKeyName);
    int GetSettingsInt(LPCTSTR lpAppName, LPCTSTR lpKeyName, int default = 3000);
    int GetPacketLength( _TCHAR* lpszFileType );
	int GetFittingNumber();
    int GetRegrassionCnt();
    CString GetSettingsStr(LPCTSTR lpAppName, LPCTSTR lpKeyName);

protected:
	CString m_strProduct;
protected:
    int EnumKeys(_TCHAR* pSection,CStringArray* pKeys);

};

#endif // !defined(AFX_OPTIONHELPPER_H__CBDB797D_51F4_445D_AF7B_6DFD23D35CB4__INCLUDED_)
