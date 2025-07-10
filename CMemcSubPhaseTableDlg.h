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
#include "GridCtrl_src\GridCtrl.h" 
#endif // _MSC_VER > 1000
// CMemcSubPhaseTableDlg.h : header file

#define kphase_in_dec_index 0x58104410

#define kphase_in_phase_p00 0x58104414
#define kphase_in_phase_p63 0x58104453
#define kphase_me2_filed0 0x58104458
#define kphase_me2_filed7 0x58104474

#define kphase_inphase_readback0 0x58104494
#define kphase_inphase_readback1 0x58104498
#define kphase_phase_readback 0x5810449c
#define kphase_meter_g0_a 0x581044a0
#define kphase_meter_g0_b 0x581044a4
#define kphase_meter_g1_a 0x581044a8
#define kphase_meter_g1_b 0x581044ac
#define kphase_meter_g2_a 0x581044b0
#define kphase_meter_g2_b 0x581044b4
#define kphase_meter_g3_a 0x581044b8
#define kphase_meter_g3_b 0x581044bc
#define kphase_meter_g4_a 0x581044c9
#define kphase_meter_g4_b 0x581044c4
#define kphase_meter_g5_a 0x581044c8
#define kphase_meter_g5_b 0x581044cc
#define kphase_meter_g6_a 0x581044d0
#define kphase_meter_g6_b 0x581044d4
#define kphase_meter_g7_a 0x581044d8
#define kphase_meter_g7_b 0x581044dc
#define kphase_meter_g8_a 0x581044e0
#define kphase_meter_g8_b 0x581044e4
#define kphase_meter_g9_a 0x581044e8
#define kphase_meter_g9_b 0x581044ec
#define kphase_meter_g10_a 0x581044f0
#define kphase_meter_g10_b 0x581044f4
#define kphase_meter_g11_a 0x581044f8
#define kphase_meter_g11_b 0x581044fc


typedef struct _PHASE_TABLE    
{
	//msb  32bit  
	UINT32 msb_out_3d_enable[255];   //1bit
	UINT32 msb_film_mode[255];         //2bit
	UINT32 msb_out_phase[255];         //6bit
	UINT32 msb_film_phase[255];        //6bit
	UINT32 msb_me2_ppfv_buf_idx[255];          //2bit
	UINT32 msb_me2_lbme_p_index_offset[255];       //3bit
	UINT32 msb_me2_lbme_i_index_offset[255];        //3bit
	UINT32 msb_me2_phase[255];                //6bit         
	UINT32 msb_me2_fisrt_phase[255];         //1bit
	UINT32 msb_crtc_mc_hf_index[255];       //2bit

	//lsb  32bit
	UINT32 lsb_crtc_mc_lf_index[255];     //4bit
	UINT32 lsb_me_last_phase[255];			//1bit
	UINT32 lsb_me_dts_p_index[255];        //3bit
	UINT32 lsb_me_dts_i_index[255];          //3bit
	UINT32 lsb_mc_mode_hf_update[255];   //1bit
	UINT32 lsb_mc_mode_lf_update[255];    //1bit
	UINT32 lsb_mc_cts_p_index[255];         //3bit
	UINT32 lsb_mc_cts_i_index[255];          //3bit
	UINT32 lsb_mc_phase[255];                  //7bit
	UINT32 lsb_mc_hf_index[255];              //2bit
	UINT32 lsb_mc_lf_index[255];               //4bit
}PHASE_TABLE;

typedef struct _FILM_INFO    
{
	BOOL kphase_meter_enable;
	UINT8 mc_in_idx[64];    //3bit
	UINT8 mc_finalPhase[64];   //1bit
	UINT8 me1_in_idx[64];  //3bit
	BOOL logo_en[64];        //1bit
	UINT8 me2_index[64];  //4bit
}FILM_INFO;

typedef struct _KPHASE_METER    
{
	UINT8 kphase_out_phase;
	UINT8 kphase_out_film_phase;
	UINT8 kphase_in_phase;
	UINT8 kphase_in_film_phase;
	BOOL kphase_dec_no_match;
	BOOL kphase_in_lr;
	
	UINT8 kphase_g_in_phase[12];
	UINT8 kphase_g_out_phase[12];
	UINT8 kphase_g_out_film_phase[12];
	UINT8 kphase_g_in_me_index[12];
	UINT8 kphase_g_in_mc_index[12];
	BOOL kphase_g_in_final_phase[12];
	UINT8 kphase_g_me_dts_i_index[12];
	UINT8 kphase_g_me_dts_p_index[12];
	UINT8 kphase_g_me2_phase[12];
	BOOL kphase_g_me2_first_phase[12];
	UINT8 kphase_g_mc_cts_i_index[12];
	UINT8 kphase_g_mc_cts_p_index[12];
	UINT8 kphase_g_mc_phase[12];
	UINT8 kphase_g_in_me2_index[12];
	UINT8 kphase_g_me2_ppfv_buf_idx[12];
	UINT8 kphase_g_me2_lbme_p_index[12];
	//BOOL kphase_g_mc_lr[12];
	//BOOL kphase_g_me_lr[12];
	BOOL kphase_g_out_lr[12];
	//BOOL kphase_g_osd_lr[12];
	UINT8 kphase_g_me2_lbme_i_index[12];
	BOOL kphase_g_me_last_phase[12];
	//BOOL kphase_g_in_lr[12];
}KPHASE_METER ;

/////////////////////////////////////////////////////////////////////////////
// CMemcSubPhaseTableDlg dialog

class CMemcSubPhaseTableDlg : public CDialog
{
private:
	//void SetGridItem();
	void SetPhaseTableGridItem();
	void SetFilmInfoGridItem();
	void SetKPhaseMeterGridItem();
	void GetPhaseTableGridItem();
	void GetFilmInfoGridItem();
	void GetKPhaseMeterGridItem();

	void SetKPhaseMeterItem();
public:
	CMemcSubPhaseTableDlg(CWnd* pParent = NULL);   // standard constructor
	BOOL kphase_lut_sel; 

	PHASE_TABLE m_PhaseTableData[2];
	UINT32 lsb[256], msb[256], lsbBackUp[256], msbBackUp[256];

	FILM_INFO m_FilmInfoData;
	KPHASE_METER m_KphaseMeterData;
	INT m_StartPhaseTable, m_EndPhaseTable;
	void UpDataUI();


	// Dialog Data
	//{{AFX_DATA(CMemcSubPhaseTableDlg)
	enum { IDD = IDD_DIALOG_MEMC_PHASE_TABLE};

	//}}AFX_DATA
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMemcSubPhaseTableDlg)
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

	// Implementation
protected:
	CGridCtrl m_PhaseTableGrid, m_FilmInfoGrid, m_KPhaseMeterGrid;
	CEdit m_OutPhaseEdit, m_OutFilmPhaseEdit, m_InPhaseEdit, m_InFilmPhaseEdit, m_DecNoMatchEdit, m_InLrEdit;
	BOOL m_bFirstInitial;
	LONG m_lLastScollPos;

	void InitPhaseTableGridUI();
	void InitFilmInfoGridUI();
	void InitKPhaseMeterGridUI();
	// Generated message map functions
	//{{AFX_MSG(CMemcSubPhaseTableDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnWritePhaseTable();
	afx_msg void OnBtnReadPhaseTable();
	afx_msg void OnBtnReadKPhaseMeter();
	afx_msg void OnBtnReadFilmInfo();
	afx_msg VOID OnEndInPlaceEdit(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void onLoadPhaseTable();
	afx_msg void onSavePhaseTable();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.
