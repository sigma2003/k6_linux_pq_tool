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
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CMemcSubMe11Dlg.h : header file
//
#include "CMe11SubRmvUnconfDlg.h"
#include "CMe11SubGmvUnconfDlg.h"

#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

#define ME1_RMV_UNCONF_SHIFT_BIT                 4                  //RMV UNCONF
#define ME1_GMV_UNCONF_SHIFT_BIT                 4                  //GMV UNCONF

#define SELECT_TYPE_XY1            1
#define SELECT_TYPE_XY2            2
#define SELECT_TYPE_XY3            3
#define SELECT_TYPE_XY4            4
#define SELECT_TYPE_XY5            5

#define POINT_SIZE		                   3

typedef struct _MEMC_ME11_PARAM
{
	//Adpt Coring Thr
	INT32 ip_adpt_cor_mode;   //Addr:0xC0003414 [3:0] 0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-HF-AVG / 5: Detail-DR-AVG
	INT32 pi_adpt_cor_mode;   //Addr:0xC0003454 [3:0] 0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-HF-AVG / 5: Detail-DR-AVG
	INT32 ip_adpt_cor_gain0;				 //Addr:0xC0003410 [7:0]  
	INT32 pi_adpt_cor_gain0;				 //Addr:0xC0003450 [7:0]  
	INT32 ip_adpt_cor_gain1;				 //Addr:0xC0003410 [15:8]
	INT32 pi_adpt_cor_gain1;				 //Addr:0xC0003450 [15:8]
	INT32 ip_adpt_cor_gain2;              //Addr:0xC0003410 [23:16]
	INT32 pi_adpt_cor_gain2;				 //Addr:0xC0003450 [23:16]
	INT32 ip_adpt_cor_limt;				//Addr:0xC0003414 [13:4]
	INT32 pi_adpt_cor_limt;				//Addr:0xC0003454 [13:4]
	INT32 vbuf_ip_dc_obme_mode;							//Addr:0xC000228C [19:18]
	INT32 vbuf_pi_dc_obme_mode;							//Addr:0xC000228C [21:20]
	INT32 vbuf_ip_dc_obme_mode_sel;					//Addr:0xC000228C [22]
	INT32 vbuf_pi_dc_obme_mode_sel;					//Addr:0xC000228C [23]
	INT32 vbuf_ip_ac_obme_mode;							//Addr:0xC000228C [25:24]
	INT32 vbuf_pi_ac_obme_mode;							//Addr:0xC000228C [27:26]

	//DTL
	INT32 dtl_hf_mode;                              //Addr:0xC0003480 [0]  0: 3*3  1: 5*5
	INT32 dtl_hf_shft;								//Addr:0xC0003480 [7:4]  						
	INT32 dtl_hf_cor;							//Addr:0xC0003480 [15:8] 
	INT32 dtl_hf_limt;									//Addr:0xC0003480 [23:16] 
	INT32 dtl_dr_mode;								//Addr:0xC0003484 [0]  0: 4*4  1: 8*8
	INT32 dtl_dr_shft;								//Addr:0xC0003484 [7:4] 
	INT32 dtl_dr_cor;							//Addr:0xC0003484 [15:8]
	INT32 dtl_dr_limt;									//Addr:0xC0003484 [23:16] 

	//RMV
	BOOL me1_gmv_sel;						//Addr:0xC0002300 [0] 
	BOOL me2_gmv_sel;						//Addr:0xC0002300 [2] 
	BOOL me1_gmvd_sel;						//Addr:0xC0002300 [1] 
	BOOL me2_gmvd_sel;						//Addr:0xC0002300 [3] 
	INT32 me1_rmv_hact;						//Addr:0xC0002304 [8: 0] 
	INT32 me1_rmv_vact;						//Addr:0xC0002304 [17: 9]
	BOOL me1_rmv_init_mode;			//Addr:0xC0002308 [0]
	BOOL me1_rmv_init_sel;				//Addr:0xC0002308 [1]
	INT32 me1_rmv_sad_thd;				//Addr:0xC0002308 [28: 16]
	INT32 me1_rmv_mvd_cor_thd;				//Addr:0xC000230C [7: 0]
	INT32 me1_rmv_mvd_merge_thd;		//Addr:0xC000230C [19: 8]
	INT32 me1_rmv_cnt_alpha;						//Addr:0xC0002318	[14:10]
	//RMV UNCONF
	INT32 me1_rmv_unconf_x1;   //Addr:0xC0002310 [11:0] 
	INT32 me1_rmv_unconf_x2;   //Addr:0xC0002310 [27:16] 
	INT32 me1_rmv_unconf_y1;   //Addr:0xC0002314 [11:0] 
	INT32 me1_rmv_unconf_y2;   //Addr:0xC0002314 [27:16] 
	INT32 me1_rmv_unconf_slope;   //Addr:0xC0002318 [9:0] 

	//GMV
	BOOL me1_gmv_init_mode;					//Addr:0xC000231C [0]
	INT32 me1_gmv_mvd_cor_thd;			//Addr:0xC0002320 [7: 0]
	INT32 me1_gmv_mvd_merge_thd;	//Addr:0xC0002320 [19: 8]
	INT32 me1_gmv_cnt_alpha;					//Addr:0xC000232C [14: 10]
	//GMV UNCONF
	INT32 me1_gmv_unconf_x1;   //Addr:0xC0002324 [11:0] 
	INT32 me1_gmv_unconf_x2;   //Addr:0xC0002324 [27:16] 
	INT32 me1_gmv_unconf_y1;   //Addr:0xC0002328 [11:0] 
	INT32 me1_gmv_unconf_y2;   //Addr:0xC0002328 [27:16] 
	INT32 me1_gmv_unconf_slope;   //Addr:0xC000232C [9:0] 

}MEMC_ME11_PARAM;

/////////////////////////////////////////////////////////////////////////////
// MEMC ME1_1 dialog

class CMemcSubMe11Dlg : public CDialog
{
	// Construction
private:
	void SetDlgItem();
public:
	CMemcSubMe11Dlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CMemcSubMe11Dlg();
	friend class CMe11SubRmvUnconfDlg;
	friend class CMe11SubGmvUnconfDlg;

	MEMC_ME11_PARAM m_MemcMe11Param;
	void UpDataUI();

	// Dialog Data
	//{{AFX_DATA(CMemcSubMe11Dlg)
	enum { IDD = IDD_DIALOG_MEMC_ME1_1};
	//}}AFX_DATA

	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMemcSubMe11Dlg)
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	CMe11SubRmvUnconfDlg m_dlgRmvUnconf;
	CMe11SubGmvUnconfDlg m_dlgGmvUnconf;

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

protected:

	// Generated message map functions
	//{{AFX_MSG(CMemcSubMe11Dlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnRmvUnconf();
	afx_msg void OnGmvUnconf();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

