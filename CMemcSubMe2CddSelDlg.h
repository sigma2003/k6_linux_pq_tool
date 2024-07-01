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

typedef struct _ME2_CDD_SEL_PARAM
{
	BOOL vbuf_pf_cand_en[16];
	INT8 vbuf_candi_x_offset[16];
	INT8 vbuf_candi_y_offset[16];
	UINT8 me2_pnt[16];
	UINT8 vbuf_ph_candi_nums;
	UINT8 vbuf_pfv_candi_nums;
	UINT8 vbuf_ppfv_candi_nums;
}ME2_CDD_SEL_PARAM;

class CMemcSubMe2CddSelDlg : public CDialog
{
	// Construction
private:
	BOOL FindId(int id, int ctrlIds[][5]);
	void SetDlgItem();
public:
	CMemcSubMe2CddSelDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CMemcSubMe2CddSelDlg();
	void UpDataUI();
	ME2_CDD_SEL_PARAM m_Me2CddSelParam;
	enum { IDD = IDD_DIALOG_MEMC_ME2_CDD_SEL};
	UINT8 m_TotalCheckedNum;
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	BOOL m_bCheckState;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);


protected:


	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
};