/*
 * SPDX-FileCopyrightText: 2022 Unisoc (Shanghai) Technologies Co., Ltd
 * SPDX-License-Identifier: LicenseRef-Unisoc-General-1.0
 *
 * Copyright 2022 Unisoc (Shanghai) Technologies Co., Ltd.
 * Licensed under the Unisoc General Software License, version 1.0 (the License);
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 * https://www.unisoc.com/en_us/license/UNISOC_GENERAL_LICENSE_V1.0-EN_US
 * Software distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
 * See the Unisoc General Software License, version 1.0 for more details.
 */
////////////////////////////////////////////////////////////////
// VCKBASE -- August 2000
// Compiles with Visual C++ 6.0, runs on Windows 98 and probably NT too.
//
#pragma once

#include "subclass.h"

//////////////////
// Generic auto-completion object you can use to do auto-completion
// for edit and combobox controls
//
// To use:
// - instantiate one of these for each edit/combobox you want to hook
// - add some strings to the string array
// - call Init
//
class CAutoComplete : public CSubclassWnd {
protected:
	CStringArray m_arStrings;	 // list (array) of strings
	CString		 m_sPrevious;	 // previous content
	int	m_bIgnoreChangeMsg;	 // ignore EN_CHANGE message?
	UINT	m_idMyControl;			 // ID of control I am subclassing
	int	m_iType;					 // type of control (edit/combo)
	int	m_iCurString;			 // index to current string
	enum { Edit=1,ComboBox };

	// hook fn
	virtual LRESULT WindowProc(UINT msg, WPARAM wp, LPARAM lp);

	// helper fns you can override but shouldn't need to
	virtual UINT GetMatches(LPCTSTR pszText, CStringArray& arMatches,
		BOOL bFirstOnly=FALSE);
	virtual void OnFirstString();
	virtual BOOL OnNextString(CString& sNext);
	virtual BOOL OnMatchString(const CString& s, const CString& sMatch);
	virtual BOOL IgnoreCompletion(CString s);
	virtual void OnComplete(CWnd* pWnd, CString s);
	virtual void DoCompletion(CWnd* pWnd, CString s,
		const CStringArray& arMatches);

public:
	CAutoComplete();
	~CAutoComplete();
	void Init(CWnd* pWnd);
	CStringArray& GetStringList() { return m_arStrings; }
};
