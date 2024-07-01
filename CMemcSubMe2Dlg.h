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
#include "resource.h"
#include "CMe2SubMvdBldDlg.h"
#include "CMe2SubMvdDlg.h"
#include "CMe2SubMvdDtlGainDlg.h"
#include "CMe2SubMvdSadGainDlg.h"
#include "CMe2SubGmvdCntDlg.h"
#include "CMe2SubGmvdUcfDlg.h"
#include "CMe2SubPfvDiffDlg.h"

#define SELECT_TYPE_XY1            1
#define SELECT_TYPE_XY2            2
#define SELECT_TYPE_XY3            3
#define SELECT_TYPE_XY4            4
#define SELECT_TYPE_XY5            5
#define POINT_SIZE		                   3
#define ME2_MVDIFF_CURVE_SHIFT_BIT              6					//MVD
#define ME2_MVDIFF_DTL_GAIN_SHIFT_BIT       5					//MVD DTL GAIN
#define ME2_MVDIFF_SAD_GAIN_SHIFT_BIT       4					//MVD PSAD GAIN
#define ME2_GMVD_CNT_SHIFT_BIT          4					//GMVD CNT GAIN
#define ME2_GMVD_UCF_SHIFT_BIT          4                  //GMVD UNCONF GAIN
#define ME2_PFVDIFF_SHIFT_BIT          4                  //PFVDIFF

typedef struct _MEMC_ME2_PARAM
{
	//dtl
	INT32 dtl_hf_mode; //Addr:0xC0003800 [0]
	INT32 dtl_hf_shft; //Addr:0xC0003800 [4:1]
	INT32 dtl_hf_cor;  //Addr:0xC0003800 [12:5]
	INT32 dtl_hf_limt; //Addr:0xC0003800 [20:13]
	INT32 dtl_dr_mode;		//Addr:0xC0003804 [0]
	INT32 dtl_dr_shft;		//Addr:0xC0003804 [4:1]
	INT32 dtl_dr_cor;		//Addr:0xC0003804 [12:5]
	INT32 dtl_dr_limt;		//Addr:0xC0003804 [20:13]

	INT32 ph_mvd_cost_limt; //Addr:0xC0003874 [12:0]
	INT32 ph_gmvd_cost_limt; //Addr:0xC0003878 [27:15]

	INT32 ph_mvd_alp_mode; //Addr:0xC0003878 [14:11]
	INT32 ph_mvd_dgain_mode; //Addr:0xC0003820  [16:13]

	INT32 ph_norm_mode; //Addr:0xC0003800 [23:22]
	INT32 calc_mon_mode; //Addr:0xC0003800 [29:24]

	INT32 rmv_hact;//Addr:0xC0003874 [21:13]
	INT32 rmv_vact;//Addr:0xC0003874 [30:22]
	INT32 ph_bv2_ofst_sel; //Addr:0xC0003878 [2:0]

	INT32 ph_dc_pix_ad_data; //Addr:0xC0003878 [10:3]
	INT32 dbg_cdd_option; //Addr:0xC0003860 [3:0]
	INT32 dbg_offset_option; //Addr:0xC0003860 [6:4]

	//MVD BLD
	INT32 mvd_alp_x1;   //Addr:0xC0003804 [28:21] 
	INT32 mvd_alp_x2;   //Addr:0xC0003808 [7:0]
	INT32 mvd_alp_x3;   //Addr:0xC0003808 [15:8]
	INT32 mvd_alp_x4;   //Addr:0xC0003808 [23:16]
	INT32 mvd_alp_x5;   //Addr:0xC0003808 [31:24]
	INT32 mvd_alp_y1;   //Addr:0xC000380C [5:0]
	INT32 mvd_alp_y2;   //Addr:0xC000380C [11:6]
	INT32 mvd_alp_y3;   //Addr:0xC000380C [17:12]
	INT32 mvd_alp_y4;   //Addr:0xC000380C [23:18]
	INT32 mvd_alp_y5;   //Addr:0xC000380C [29:24]
	INT32 mvd_alp_slope1;   //Addr:0xC0003810  [8:0]
	INT32 mvd_alp_slope2;   //Addr:0xC0003810  [17:9]
	INT32 mvd_alp_slope3;   //Addr:0xC0003810  [26:18]
	INT32 mvd_alp_slope4;   //Addr:0xC0003814  [8:0]

	//MVD
	INT32 mvd_cuv_x1;   //Addr:0xC0003814  [18:9]
	INT32 mvd_cuv_x2;   //Addr:0xC0003814  [28:19]
	INT32 mvd_cuv_x3;   //Addr:0xC0003818  [9:0]
	INT32 mvd_cuv_y1;   //Addr:0xC0003818  [19:10]
	INT32 mvd_cuv_y2;   //Addr:0xC0003818  [29:20]
	INT32 mvd_cuv_y3;   //Addr:0xC000381C  [9:0]
	INT32 mvd_cuv_slope1;   //Addr:0xC000381C  [22:10]
	INT32 mvd_cuv_slope2;   //Addr:0xC0003820  [12:0]

	//MVD DTL GAIN
	INT32 mvd_dgain_x1;   //Addr:0xC0003824  [7:0]
	INT32 mvd_dgain_x2;   //Addr:0xC0003824  [15:8]
	INT32 mvd_dgain_x3;   //Addr:0xC0003824  [23:16]
	INT32 mvd_dgain_x4;   //Addr:0xC0003824  [31:24]
	INT32 mvd_dgain_x5;   //Addr:0xC0003828  [7:0]
	INT32 mvd_dgain_y1;   //Addr:0xC0003828  [17:8]
	INT32 mvd_dgain_y2;   //Addr:0xC0003828  [27:18]
	INT32 mvd_dgain_y3;   //Addr:0xC000382C  [9:0]
	INT32 mvd_dgain_y4;   //Addr:0xC000382C  [19:10]
	INT32 mvd_dgain_y5;   //Addr:0xC000382C  [29:20]
	INT32 mvd_dgain_slope1;   //Addr:0xC0003830  [15:0]
	INT32 mvd_dgain_slope2;   //Addr:0xC0003830  [31:16]
	INT32 mvd_dgain_slope3;   //Addr:0xC0003834  [15:0]
	INT32 mvd_dgain_slope4;   //Addr:0xC0003834  [31:16]

	//MVD SAD GAIN
	INT32 mvd_pgain_x1;   //Addr:0xC0003838 [9:0] 
	INT32 mvd_pgain_x2;   //Addr:0xC0003838 [19:10] 
	INT32 mvd_pgain_x3;   //Addr:0xC0003838 [29:20] 
	INT32 mvd_pgain_y1;   //Addr:0xC000383C [5:0] 
	INT32 mvd_pgain_y2;   //Addr:0xC000383C [11:6] 
	INT32 mvd_pgain_y3;   //Addr:0xC000383C [17:12] 
	INT32 mvd_pgain_slope1;   //Addr:0xC000383C [26:18] 
	INT32 mvd_pgain_slope2;   //Addr:0xC0003840 [8:0]

	//GMVD CNT
	INT32 gmvd_cnt_x1;   //Addr:0xC0003840 [20:9]
	INT32 gmvd_cnt_x2;   //Addr:0xC0003844 [11:0]
	INT32 gmvd_cnt_x3;   //Addr:0xC0003844 [23:12]
	INT32 gmvd_cnt_y1;   //Addr:0xC0003848 [7:0]
	INT32 gmvd_cnt_y2;   //Addr:0xC0003848 [15:8]
	INT32 gmvd_cnt_y3;   //Addr:0xC0003848 [23:16]
	INT32 gmvd_cnt_slope1;   //Addr:0xC000384C [10:0]
	INT32 gmvd_cnt_slope2;   //Addr:0xC000384C [21:11]

	//GMVD UCF
	INT32 gmvd_ucf_x1;   //Addr:0xC0003868 [9:0] 
	INT32 gmvd_ucf_x2;   //Addr:0xC0003868 [19:10] 
	INT32 gmvd_ucf_x3;   //Addr:0xC0003868 [29:20]
	INT32 gmvd_ucf_y1;   //Addr:0xC000386C [7:0]
	INT32 gmvd_ucf_y2;   //Addr:0xC000386C [15:8]
	INT32 gmvd_ucf_y3;   //Addr:0xC000386C [23:16]
	INT32 gmvd_ucf_slope1;   //Addr:0xC0003870 [10:0]
	INT32 gmvd_ucf_slope2;   //Addr:0xC0003870 [21:11]

	//PVFDIFF
	INT32 pfvgain_curve_x1;   //Addr:0xC0003884 [17:8]
	INT32 pfvgain_curve_x2;   //Addr:0xC0003884 [27:18]
	INT32 pfvgain_curve_x3;   //Addr:0xC0003884 [9:0]
	INT32 pfvgain_curve_y1;   //Addr:0xC0003888 [19:10]
	INT32 pfvgain_curve_y2;   //Addr:0xC0003888 [29:20]
	INT32 pfvgain_curve_y3;   //Addr:0xC000388C [9:0]
	INT32 pfvgain_slope1;//Addr:0xC000388C [20:10]
	INT32 pfvgain_slope2;//Addr:0xC000388C [31:21]

	//SEL
	INT32 bv_sel;//Addr:0xC0003800 [21]
	INT32 ph_invalid_sel;//Addr:0xC0003890 [22:21]

	//ADAPT COR
	INT32 ph_adpt_cor_mode;//Addr:0xC000387C [3:0]
	INT32 ph_adpt_cor_gain0;//Addr:0xC000387C [11:4]
	INT32 ph_adpt_cor_gain1;//Addr:0xC000387C [19:12]
	INT32 ph_adpt_cor_gain2;//Addr:0xC000387C [27:20]
	INT32 ph_adpt_cor_gain3;//Addr:0xC0003880 [7:0]
	INT32 ph_adpt_cor_limt; //Addr:0xC0003880 [17:8]

	INT32 ph_dc_pix_cor_thd; //Addr:0xC0003880 [25:18]
	INT32 ph_dc_pix_sad_limt; //Addr:0xC0003884 [7:0]
	INT32 phme_pfvdiff_limit; //Addr:0xC0003890 [12:0]
	INT32 ofst_pfvdiff_gain; //Addr:0xC0003890 [20:13]

	//DH_PH
	INT32 vbuf_phase_gain0; //Addr:0xC0003734 [5:0]
	INT32 vbuf_phase_gain1; //Addr:0xC0003734 [11:6]
	INT32 vbuf_phase_gain2; //Addr:0xC0003734 [17:12]
	INT32 vbuf_phase_gain3; //Addr:0xC0003734 [23:18]
	INT32 vbuf_phase_gain4; //Addr:0xC0003734 [29:24]
	INT32 vbuf_phase_offset0; //Addr:0xC0003730 [7:1]
	INT32 vbuf_phase_offset1; //Addr:0xC0003730 [14:8]
	INT32 vbuf_phase_offset2; //Addr:0xC0003730 [21:15]
	INT32 vbuf_phase_offset3; //Addr:0xC0003730 [28:22]
	INT32 vbuf_phase_offset4; //Addr:0xC0003738 [6:0]

	INT32 vbuf_pi_obme_mode;  //Addr:0xC000374C [10:9]

}MEMC_ME2_PARAM;


class CMemcSubMe2Dlg : public CDialog
{
private:
	void SetDlgItem();
public:
	CMemcSubMe2Dlg(CWnd* pParent = NULL);   // standard constructor
	friend class CMe2SubMvdBldDlg;
	friend class CMe2SubMvdDlg;
	friend class CMe2SubMvdDtlGainDlg;
	friend class CMe2SubGmvdCntDlg;
	friend class CMe2SubGmvdUcfDlg;
	friend class CMe2SubPfvDiffDlg;

	virtual ~CMemcSubMe2Dlg();
	void UpDataUI();
	MEMC_ME2_PARAM m_MemcMe2Param;
	enum { IDD = IDD_DIALOG_MEMC_ME2};
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	CMe2SubMvdBldDlg m_me2DlgMvdBld;
	CMe2SubMvdDlg m_me2DlgMvd;
	CMe2SubMvdDtlGainDlg m_me2DlgMvdDtlGain;
	CMe2SubMvdSadGainDlg m_me2DlgMvdSadGain;
	CMe2SubGmvdCntDlg m_me2DlgGmvdCnt;
	CMe2SubGmvdUcfDlg m_me2DlgGmvdUcf;
	CMe2SubPfvDiffDlg m_me2DlgPfvDiff;
protected:
	DECLARE_MESSAGE_MAP()
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void OnME2MvdBld();
	void OnME2Mvd();
	void OnME2MvdDtlGain();
	void OnME2MvdSadGain();
	void OnME2GmvdCnt();
	void OnME2GmvdUcf();
	void OnME2PfvDiff();
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);

};