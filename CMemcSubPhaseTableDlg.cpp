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
// CMemcSubPhaseTableDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CMemcSubPhaseTableDlg.h"
#include <vector>
#include <string>
#include <io.h>
#include <fcntl.h>
using namespace std;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define MEMC_PHASE_TABLE_GRID_COLUMN_COUNT  256+1
#define MEMC_PHASE_TABLE_GRID_ROW_COUNT  21+1
#define MEMC_FILM_INFO_GRID_COLUMN_COUNT 64+1
#define MEMC_FILM_INFO_GRID_ROW_COUNT 5+1
#define MEMC_KPHASE_METER_GRID_COLUMN_COUNT 12+1
#define MEMC_KPHASE_METER_GRID_ROW_COUNT 19+1

extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CMemcSubPhaseTableDlg dialog

CMemcSubPhaseTableDlg::CMemcSubPhaseTableDlg(CWnd* pParent /*=NULL*/)
: CDialog(CMemcSubPhaseTableDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMemcSubPhaseTableDlg)
	kphase_lut_sel = 0;
	for (int i =0;  i <= 255; i++)
	{
		lsb[i] = 0;
		msb[i] = 0;
	}

	memset(&m_PhaseTableData, 0, sizeof(m_PhaseTableData));
	memset(&m_FilmInfoData, 0, sizeof(m_FilmInfoData));
	memset(&m_KphaseMeterData, 0, sizeof(m_KphaseMeterData));
	m_StartPhaseTable = 0;
	m_EndPhaseTable = 255;
	//}}AFX_DATA_INIT
}

void CMemcSubPhaseTableDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMemcSubPhaseTableDlg)
	DDX_GridControl(pDX, IDC_GRID_MEMC_PHASE_TABLE, m_PhaseTableGrid);
	DDX_GridControl(pDX, IDC_GRID_MEMC_FILM_INFO, m_FilmInfoGrid);
	DDX_GridControl(pDX, IDC_GRID_MEMC_KPHASE_METER, m_KPhaseMeterGrid);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CMemcSubPhaseTableDlg, CDialog)
	//{{AFX_MSG_MAP(CMemcSubPhaseTableDlg)
	ON_BN_CLICKED(IDC_BUTTON_MEMC_WRITE_PHASE_TABLE, OnBtnWritePhaseTable)
	ON_BN_CLICKED(IDC_BUTTON_MEMC_READ_PHASE_TABLE, OnBtnReadPhaseTable)
	ON_BN_CLICKED(IDC_BUTTON_MEMC_READ_FILM_INFO, OnBtnReadFilmInfo)
	ON_BN_CLICKED(IDC_BUTTON_MEMC_READ_KPHASE_METER, OnBtnReadKPhaseMeter)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_GRID_MEMC_PHASE_TABLE, OnEndInPlaceEdit)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BUTTON_MEMC_LOAD_PHASE_TABLE, &CMemcSubPhaseTableDlg::onLoadPhaseTable)
	ON_BN_CLICKED(IDC_BUTTON_MEMC_SAVE_PHASE_TABLE, &CMemcSubPhaseTableDlg::onSavePhaseTable)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMemcSubPhaseTableDlg message handlers

BOOL CMemcSubPhaseTableDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	InitPhaseTableGridUI();
	InitFilmInfoGridUI();
	InitKPhaseMeterGridUI();

	((CComboBox *)GetDlgItem(IDC_COMBO_MEMC_LUT_SELECT))->SetCurSel(kphase_lut_sel);
	SetDlgItemInt(IDC_EDIT_MEMC_START_PHASE_TABLE, m_StartPhaseTable);
	SetDlgItemInt(IDC_EDIT_MEMC_END_PHASE_TABLE, m_EndPhaseTable);

	SetPhaseTableGridItem();
	SetFilmInfoGridItem();
	SetKPhaseMeterGridItem();
	SetKPhaseMeterItem();
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CMemcSubPhaseTableDlg::PreTranslateMessage(MSG* pMsg)
{
	return CDialog::PreTranslateMessage(pMsg);
}

void CMemcSubPhaseTableDlg::InitPhaseTableGridUI()
{
	vector<CString> clRowName;  // title
	//msb
	clRowName.push_back("out_3d_enable");
	clRowName.push_back("film_mode");
	clRowName.push_back("out_phase");
	clRowName.push_back("film_phase");
	clRowName.push_back("me2_ppfv_buf_idx");
	clRowName.push_back("me2_lbme_p_index_offset");
	clRowName.push_back("me2_lbme_i_index_offset");
	clRowName.push_back("me2_phase");
	clRowName.push_back("me2_first_phase");
	clRowName.push_back("crtc_mc_hf_index");
	//lsb
	clRowName.push_back("crtc_mc_lf_index");
	clRowName.push_back("me_last_phase");
	clRowName.push_back("me_dts_p_offset");
	clRowName.push_back("me_dts_i_offset");
	clRowName.push_back("mc_mode_hf_updata");
	clRowName.push_back("mc_mode_lf_updata");
	clRowName.push_back("mc_cts_p_offset");
	clRowName.push_back("mc_cts_i_offset");
	clRowName.push_back("mc_phase");
	clRowName.push_back("mc_hf_index");
	clRowName.push_back("mc_lf_index");

	CString clColName;

	m_PhaseTableGrid.SetColumnCount(MEMC_PHASE_TABLE_GRID_COLUMN_COUNT);  // grid
	m_PhaseTableGrid.SetRowCount(MEMC_PHASE_TABLE_GRID_ROW_COUNT);
	m_PhaseTableGrid.SetFixedColumnCount(1);
	m_PhaseTableGrid.SetFixedRowCount(1);
	m_PhaseTableGrid.SetRowResize(FALSE);
	m_PhaseTableGrid.SetColumnResize(FALSE); 
	m_PhaseTableGrid.SetFont(GetFont());
	m_PhaseTableGrid.SetRowHeight(0, 25);  
	m_PhaseTableGrid.SetColumnWidth(0, 180);

	for (UINT c = 1; c < MEMC_PHASE_TABLE_GRID_COLUMN_COUNT; c++)  // col
	{ 
		m_PhaseTableGrid.SetColumnWidth(c, 40);
		clColName.Format("%d", c-1);
		m_PhaseTableGrid.SetItemText(0, c, clColName); 
	}
	for (UINT r = 1; r < MEMC_PHASE_TABLE_GRID_ROW_COUNT; r++)  // row
	{
		m_PhaseTableGrid.SetRowHeight(r, 30);
		m_PhaseTableGrid.SetItemText(r, 0, clRowName[r - 1]);
	}
	m_PhaseTableGrid.EnableSelection(FALSE);

	//m_PhaseTableGrid.ExpandColumnsToFit();
	m_PhaseTableGrid.ExpandRowsToFit();
	m_PhaseTableGrid.Refresh();
}

void CMemcSubPhaseTableDlg::InitFilmInfoGridUI()
{
	vector<CString> clRowName;  // title
	clRowName.push_back("mc_index");
	clRowName.push_back("mc_final_phase");
	clRowName.push_back("me_index");
	clRowName.push_back("logo_en");
	clRowName.push_back("me2_index");

	CString clColName;

	m_FilmInfoGrid.SetColumnCount(MEMC_FILM_INFO_GRID_COLUMN_COUNT);  // grid
	m_FilmInfoGrid.SetRowCount(MEMC_FILM_INFO_GRID_ROW_COUNT);
	m_FilmInfoGrid.SetFixedColumnCount(1);
	m_FilmInfoGrid.SetFixedRowCount(1);
	m_FilmInfoGrid.SetRowResize(FALSE);
	m_FilmInfoGrid.SetColumnResize(FALSE); 
	m_FilmInfoGrid.SetFont(GetFont());
	m_FilmInfoGrid.SetRowHeight(0, 25);  
	m_FilmInfoGrid.SetColumnWidth(0, 150);

	for (UINT c = 1; c < MEMC_FILM_INFO_GRID_COLUMN_COUNT; c++)  // col
	{ 
		m_FilmInfoGrid.SetColumnWidth(c, 45);
		clColName.Format("%d", c-1);
		m_FilmInfoGrid.SetItemText(0, c, clColName); 
	}
	for (UINT r = 1; r < MEMC_FILM_INFO_GRID_ROW_COUNT; r++)  // row
	{
		m_FilmInfoGrid.SetRowHeight(r, 30);
		m_FilmInfoGrid.SetItemText(r, 0, clRowName[r - 1]);
	}
	m_FilmInfoGrid.EnableSelection(FALSE);
	m_FilmInfoGrid.ExpandRowsToFit();
	m_FilmInfoGrid.Refresh();
}

void CMemcSubPhaseTableDlg::InitKPhaseMeterGridUI()
{
	vector<CString> clRowName;  // title
	clRowName.push_back("in_phase");
	clRowName.push_back("out_phase");
	clRowName.push_back("out_film_phase");
	clRowName.push_back("in_me_index");
	clRowName.push_back("in_mc_index");
	clRowName.push_back("in_final_phase");
	clRowName.push_back("me_dts_i_index");
	clRowName.push_back("me_dts_p_index");
	clRowName.push_back("me2_phase");
	clRowName.push_back("me2_first_phase");
	clRowName.push_back("mc_cts_i_index");
	clRowName.push_back("mc_cts_p_index");
	clRowName.push_back("mc_phase");
	clRowName.push_back("in_me2_index");
	clRowName.push_back("me2_ppfv_buf_idx");
	clRowName.push_back("me2_lbme_p_index");
	//clRowName.push_back("mc_lr");
	//clRowName.push_back("me_lr");
	clRowName.push_back("out_lr");
	//clRowName.push_back("osd_lr");
	clRowName.push_back("me2_lbme_i_index");
	clRowName.push_back("me_last_phase");

	CString clColName;

	m_KPhaseMeterGrid.SetColumnCount(MEMC_KPHASE_METER_GRID_COLUMN_COUNT);  // grid
	m_KPhaseMeterGrid.SetRowCount(MEMC_KPHASE_METER_GRID_ROW_COUNT);
	m_KPhaseMeterGrid.SetFixedColumnCount(1);
	m_KPhaseMeterGrid.SetFixedRowCount(1);
	m_KPhaseMeterGrid.SetRowResize(FALSE);
	m_KPhaseMeterGrid.SetColumnResize(FALSE); 
	m_KPhaseMeterGrid.SetFont(GetFont());
	m_KPhaseMeterGrid.SetRowHeight(0, 25);  
	m_KPhaseMeterGrid.SetColumnWidth(0, 150);

	for (UINT c = 1; c < MEMC_KPHASE_METER_GRID_COLUMN_COUNT; c++)  // col
	{ 
		m_KPhaseMeterGrid.SetColumnWidth(c, 45);
		clColName.Format("%d", c-1);
		m_KPhaseMeterGrid.SetItemText(0, c, clColName); 
	}
	for (UINT r = 1; r < MEMC_KPHASE_METER_GRID_ROW_COUNT; r++)  // row
	{
		m_KPhaseMeterGrid.SetRowHeight(r, 30);
		m_KPhaseMeterGrid.SetItemText(r, 0, clRowName[r - 1]);
	}
	m_KPhaseMeterGrid.EnableSelection(FALSE);
	m_KPhaseMeterGrid.ExpandRowsToFit();
	m_KPhaseMeterGrid.ExpandColumnsToFit();
	m_KPhaseMeterGrid.Invalidate();
}

void CMemcSubPhaseTableDlg::SetPhaseTableGridItem()
{
	CString valStr;
	///Phase Table
	for (UINT c = 1; c < MEMC_PHASE_TABLE_GRID_COLUMN_COUNT; c++)  // col
	{
		//msb
		m_PhaseTableData[kphase_lut_sel].msb_crtc_mc_hf_index[c -1] = msb[c -1] & 0x3; //2bit
		m_PhaseTableData[kphase_lut_sel].msb_me2_fisrt_phase[c -1] = (msb[c -1]>>2) & 0x1; //1bit
		m_PhaseTableData[kphase_lut_sel].msb_me2_phase[c -1] = (msb[c -1]>>3) & 0x3f; //6bit
		m_PhaseTableData[kphase_lut_sel].msb_me2_lbme_i_index_offset[c -1] = (msb[c -1]>>9) & 0x7; //3bit
		m_PhaseTableData[kphase_lut_sel].msb_me2_lbme_p_index_offset[c -1] = (msb[c -1]>>12) & 0x7; //3bit
		m_PhaseTableData[kphase_lut_sel].msb_me2_ppfv_buf_idx[c -1] = (msb[c -1]>>15) & 0x3; //2bit
		m_PhaseTableData[kphase_lut_sel].msb_film_phase[c -1] = (msb[c -1]>>17) & 0x3f; //6bit
		m_PhaseTableData[kphase_lut_sel].msb_out_phase[c -1] = (msb[c -1]>>23) & 0x3f; //6bit
		m_PhaseTableData[kphase_lut_sel].msb_film_mode[c -1] = (msb[c -1]>>29) & 0x3; //2bit
		m_PhaseTableData[kphase_lut_sel].msb_out_3d_enable[c -1] = (msb[c -1]>>31) & 0x1; //1bit
		
		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].msb_out_3d_enable[c -1]);
		m_PhaseTableGrid.SetItemText(1, c, valStr);

		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].msb_film_mode[c -1]);
		m_PhaseTableGrid.SetItemText(2, c, valStr);

		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].msb_out_phase[c -1]);
		m_PhaseTableGrid.SetItemText(3, c, valStr);

		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].msb_film_phase[c -1]);
		m_PhaseTableGrid.SetItemText(4, c, valStr);

		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].msb_me2_ppfv_buf_idx[c -1]);
		m_PhaseTableGrid.SetItemText(5, c, valStr);

		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].msb_me2_lbme_p_index_offset[c -1]);
		m_PhaseTableGrid.SetItemText(6, c, valStr);

		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].msb_me2_lbme_i_index_offset[c -1]);
		m_PhaseTableGrid.SetItemText(7, c, valStr);

		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].msb_me2_phase[c -1]);
		m_PhaseTableGrid.SetItemText(8, c, valStr);

		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].msb_me2_fisrt_phase[c -1]);
		m_PhaseTableGrid.SetItemText(9, c, valStr);

		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].msb_crtc_mc_hf_index[c -1]);
		m_PhaseTableGrid.SetItemText(10, c, valStr);
		
		//lsb  32bit
		m_PhaseTableData[kphase_lut_sel].lsb_mc_lf_index[c -1] = lsb[c -1] & 0xf;		//4bit
		m_PhaseTableData[kphase_lut_sel].lsb_mc_hf_index[c -1] = (lsb[c -1]>>4) & 0x3;			//2bit
		m_PhaseTableData[kphase_lut_sel].lsb_mc_phase[c -1] = (lsb[c -1]>>6) & 0x7f;		//7bit
		m_PhaseTableData[kphase_lut_sel].lsb_mc_cts_i_index[c -1] = (lsb[c -1]>>13) & 0x7;	//3bit
		m_PhaseTableData[kphase_lut_sel].lsb_mc_cts_p_index[c -1] = (lsb[c -1]>>16) & 0x7; //3bit
		m_PhaseTableData[kphase_lut_sel].lsb_mc_mode_lf_update[c -1] = (lsb[c -1]>>19) & 0x1;	//1bit
		m_PhaseTableData[kphase_lut_sel].lsb_mc_mode_hf_update[c -1] = (lsb[c -1]>>20) & 0x1;			//1bit
		m_PhaseTableData[kphase_lut_sel].lsb_me_dts_i_index[c -1] = (lsb[c -1]>>21) & 0x7;			//3bit
		m_PhaseTableData[kphase_lut_sel].lsb_me_dts_p_index[c -1] = (lsb[c -1]>>24) & 0x7;				//3bit
		m_PhaseTableData[kphase_lut_sel].lsb_me_last_phase[c -1] = (lsb[c -1]>>27) & 0x1;				//1bit
		m_PhaseTableData[kphase_lut_sel].lsb_crtc_mc_lf_index[c -1] = (lsb[c -1]>>28) & 0xf;				//4bit

		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].lsb_crtc_mc_lf_index[c -1]);
		m_PhaseTableGrid.SetItemText(11, c, valStr);

		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].lsb_me_last_phase[c -1]);
		m_PhaseTableGrid.SetItemText(12, c, valStr);

		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].lsb_me_dts_p_index[c -1]);
		m_PhaseTableGrid.SetItemText(13, c, valStr);

		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].lsb_me_dts_i_index[c -1]);
		m_PhaseTableGrid.SetItemText(14, c, valStr);

		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].lsb_mc_mode_hf_update[c -1]);
		m_PhaseTableGrid.SetItemText(15, c, valStr);
		DebugLogPrint("SetPhaseTableGridItem index=%d , 0x%08x,lsb_mc_mode_hf_update=%s)\r\n", c, lsb[c - 1], valStr);
		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].lsb_mc_mode_lf_update[c -1]);
		m_PhaseTableGrid.SetItemText(16, c, valStr);
		DebugLogPrint("SetPhaseTableGridItem index=%d , 0x%08x,lsb_mc_mode_lf_update=%s)\r\n", c, lsb[c - 1], valStr);
		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].lsb_mc_cts_p_index[c -1]);
		m_PhaseTableGrid.SetItemText(17, c, valStr);

		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].lsb_mc_cts_i_index[c -1]);
		m_PhaseTableGrid.SetItemText(18, c, valStr);

		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].lsb_mc_phase[c -1]);
		m_PhaseTableGrid.SetItemText(19, c, valStr);

		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].lsb_mc_hf_index[c -1]);
		m_PhaseTableGrid.SetItemText(20, c, valStr);

		valStr.Format(_T("%d"), m_PhaseTableData[kphase_lut_sel].lsb_mc_lf_index[c -1]);
		m_PhaseTableGrid.SetItemText(21, c, valStr);
		if (c == 1) {
			CString msgTemp;
			msgTemp.Format(_T("msb[0]:0x%8x,outphase:%d,msb_me2_ppfv_buf_idx:%d,msb_me2_lbme_p_index_offset:%d,msb_me2_fisrt_phase:%d"),msb[c-1],
				m_PhaseTableData[kphase_lut_sel].msb_out_phase[c - 1],
				m_PhaseTableData[kphase_lut_sel].msb_me2_ppfv_buf_idx[c - 1],
				m_PhaseTableData[kphase_lut_sel].msb_me2_lbme_p_index_offset[c - 1],
				m_PhaseTableData[kphase_lut_sel].msb_me2_fisrt_phase[c - 1]);
			//AfxMessageBox(msgTemp);
		}

	}
	m_PhaseTableGrid.Invalidate();
}

void CMemcSubPhaseTableDlg::UpDataUI()
{
	((CComboBox *)GetDlgItem(IDC_COMBO_MEMC_LUT_SELECT))->SetCurSel(kphase_lut_sel);
	SetFilmInfoGridItem();
}

void CMemcSubPhaseTableDlg::SetFilmInfoGridItem()
{
	((CButton *)GetDlgItem(IDC_CHECK_MEMC_KPHASE_METER_ENABLE))->SetCheck(m_FilmInfoData.kphase_meter_enable);
	///Film Info
	CString valStr;
	for (UINT c = 1; c < MEMC_FILM_INFO_GRID_COLUMN_COUNT; c++)  // col
	{
		valStr.Format(_T("%d"), m_FilmInfoData.mc_in_idx[c -1]);
		m_FilmInfoGrid.SetItemText(1, c, valStr);

		valStr.Format(_T("%d"), m_FilmInfoData.mc_finalPhase[c -1]);
		m_FilmInfoGrid.SetItemText(2, c, valStr);

		valStr.Format(_T("%d"), m_FilmInfoData.me1_in_idx[c -1]);
		m_FilmInfoGrid.SetItemText(3, c, valStr);

		valStr.Format(_T("%d"), m_FilmInfoData.logo_en[c -1]);
		m_FilmInfoGrid.SetItemText(4, c, valStr);

		valStr.Format(_T("%d"), m_FilmInfoData.me2_index[c -1]);
		m_FilmInfoGrid.SetItemText(5, c, valStr);
	}
	m_FilmInfoGrid.Invalidate();
}

void CMemcSubPhaseTableDlg::SetKPhaseMeterGridItem()
{

	CString valStr;
	for (UINT c = 1; c < MEMC_KPHASE_METER_GRID_COLUMN_COUNT; c++)  // col
	{
		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_in_phase[c -1]);
		m_KPhaseMeterGrid.SetItemText(1, c, valStr);

		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_out_phase[c -1]);
		m_KPhaseMeterGrid.SetItemText(2, c, valStr);

		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_out_film_phase[c -1]);
		m_KPhaseMeterGrid.SetItemText(3, c, valStr);

		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_in_me_index[c -1]);
		m_KPhaseMeterGrid.SetItemText(4, c, valStr);

		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_in_mc_index[c -1]);
		m_KPhaseMeterGrid.SetItemText(5, c, valStr);

		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_in_final_phase[c -1]);
		m_KPhaseMeterGrid.SetItemText(6, c, valStr);

		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_me_dts_i_index[c -1]);
		m_KPhaseMeterGrid.SetItemText(7, c, valStr);

		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_me_dts_p_index[c -1]);
		m_KPhaseMeterGrid.SetItemText(8, c, valStr);

		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_me2_phase[c -1]);
		m_KPhaseMeterGrid.SetItemText(9, c, valStr);

		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_me2_first_phase[c -1]);
		m_KPhaseMeterGrid.SetItemText(10, c, valStr);

		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_mc_cts_i_index[c -1]);
		m_KPhaseMeterGrid.SetItemText(11, c, valStr);

		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_mc_cts_p_index[c -1]);
		m_KPhaseMeterGrid.SetItemText(12, c, valStr);

		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_mc_phase[c -1]);
		m_KPhaseMeterGrid.SetItemText(13, c, valStr);

		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_in_me2_index[c -1]);
		m_KPhaseMeterGrid.SetItemText(14, c, valStr);

		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_me2_ppfv_buf_idx[c -1]);
		m_KPhaseMeterGrid.SetItemText(15, c, valStr);

		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_me2_lbme_p_index[c -1]);
		m_KPhaseMeterGrid.SetItemText(16, c, valStr);

// 		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_mc_lr[c -1]);
// 		m_KPhaseMeterGrid.SetItemText(16, c, valStr);
// 
// 		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_me_lr[c -1]);
// 		m_KPhaseMeterGrid.SetItemText(17, c, valStr);

		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_out_lr[c -1]);
		m_KPhaseMeterGrid.SetItemText(17, c, valStr);

// 		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_osd_lr[c -1]);
// 		m_KPhaseMeterGrid.SetItemText(19, c, valStr);

		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_me2_lbme_i_index[c -1]);
		m_KPhaseMeterGrid.SetItemText(18, c, valStr);

		valStr.Format(_T("%d"), m_KphaseMeterData.kphase_g_me_last_phase[c -1]);
		m_KPhaseMeterGrid.SetItemText(19, c, valStr);
	}
	m_KPhaseMeterGrid.Invalidate();
}

void CMemcSubPhaseTableDlg::SetKPhaseMeterItem()
{
	SetDlgItemInt(IDC_EDIT_MEMC_KPHASE_OUT_PHASE, m_KphaseMeterData.kphase_out_phase);
	SetDlgItemInt(IDC_EDIT_MEMC_KPHASE_OUT_FILM_PHASE, m_KphaseMeterData.kphase_out_film_phase);
	SetDlgItemInt(IDC_EDIT_MEMC_KPHASE_IN_PHASE, m_KphaseMeterData.kphase_in_phase);
	SetDlgItemInt(IDC_EDIT_MEMC_KPHASE_IN_FILM_PHASE, m_KphaseMeterData.kphase_in_film_phase);
	SetDlgItemInt(IDC_EDIT_MEMC_KPHASE_DEC_NO_MATCH, m_KphaseMeterData.kphase_dec_no_match);
	SetDlgItemInt(IDC_EDIT_MEMC_KPHASE_IN_LR, m_KphaseMeterData.kphase_in_lr);
}

BOOL CMemcSubPhaseTableDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	switch (wNotify)
	{	
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_MEMC_LUT_SELECT)
		{
			kphase_lut_sel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			SetPhaseTableGridItem();
		}
		break;	
	case BN_CLICKED:
		if (nCtrlID == IDC_CHECK_MEMC_KPHASE_METER_ENABLE)
		{
			m_FilmInfoData.kphase_meter_enable = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		break;
	case EN_CHANGE:	
		if (nCtrlID == IDC_EDIT_MEMC_START_PHASE_TABLE)
		{
			m_StartPhaseTable = GetDlgItemInt(IDC_EDIT_MEMC_START_PHASE_TABLE);
			if(m_StartPhaseTable < 0 || (m_StartPhaseTable > m_EndPhaseTable))
			{
				AfxMessageBox("StartPhaseTable is in range of [0, EndPhaseTable]");
				m_StartPhaseTable = m_EndPhaseTable;
				SetDlgItemInt(nCtrlID, m_StartPhaseTable);
			}
		}
		else if (nCtrlID == IDC_EDIT_MEMC_END_PHASE_TABLE)
		{
			m_EndPhaseTable = GetDlgItemInt(IDC_EDIT_MEMC_END_PHASE_TABLE);
			if(m_EndPhaseTable >255 || (m_StartPhaseTable > m_EndPhaseTable))
			{
				AfxMessageBox("EndPhaseTable is in range of [StartPhaseTable, 9]");
				m_EndPhaseTable = m_StartPhaseTable;
				SetDlgItemInt(nCtrlID, m_EndPhaseTable);
			}
		}
		break;	
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CMemcSubPhaseTableDlg::GetPhaseTableGridItem()
{
	for (UINT c = 1; c <= m_EndPhaseTable +1; c++)  // col
	{
		m_PhaseTableData[kphase_lut_sel].msb_out_3d_enable[c -1] = atoi(m_PhaseTableGrid.GetItemText(1, c));
		m_PhaseTableData[kphase_lut_sel].msb_film_mode[c -1]  = atoi(m_PhaseTableGrid.GetItemText(2, c));
		m_PhaseTableData[kphase_lut_sel].msb_out_phase[c -1] = atoi(m_PhaseTableGrid.GetItemText(3, c));
		m_PhaseTableData[kphase_lut_sel].msb_film_phase[c -1] = atoi(m_PhaseTableGrid.GetItemText(4, c));
		m_PhaseTableData[kphase_lut_sel].msb_me2_ppfv_buf_idx[c -1]  = atoi(m_PhaseTableGrid.GetItemText(5, c));
		m_PhaseTableData[kphase_lut_sel].msb_me2_lbme_p_index_offset[c -1] = atoi(m_PhaseTableGrid.GetItemText(6, c));
		m_PhaseTableData[kphase_lut_sel].msb_me2_lbme_i_index_offset[c -1] = atoi(m_PhaseTableGrid.GetItemText(7, c));
		m_PhaseTableData[kphase_lut_sel].msb_me2_phase[c -1] = atoi(m_PhaseTableGrid.GetItemText(8, c));
		m_PhaseTableData[kphase_lut_sel].msb_me2_fisrt_phase[c -1] = atoi(m_PhaseTableGrid.GetItemText(9, c));
		m_PhaseTableData[kphase_lut_sel].msb_crtc_mc_hf_index[c -1] = atoi(m_PhaseTableGrid.GetItemText(10, c));

		msb[c -1] = m_PhaseTableData[kphase_lut_sel].msb_crtc_mc_hf_index[c -1]
			+ (m_PhaseTableData[kphase_lut_sel].msb_me2_fisrt_phase[c -1]<<2)
			+ (m_PhaseTableData[kphase_lut_sel].msb_me2_phase[c -1]<<3)
			+ (m_PhaseTableData[kphase_lut_sel].msb_me2_lbme_i_index_offset[c -1]<<9)
			+ (m_PhaseTableData[kphase_lut_sel].msb_me2_lbme_p_index_offset[c -1] << 12)
			+ (m_PhaseTableData[kphase_lut_sel].msb_me2_ppfv_buf_idx[c -1]<<15)
			+ (m_PhaseTableData[kphase_lut_sel].msb_film_phase[c -1]<<17)
			+ (m_PhaseTableData[kphase_lut_sel].msb_out_phase[c -1]<<23)
			+ (m_PhaseTableData[kphase_lut_sel].msb_film_mode[c -1]<<29)
			+( m_PhaseTableData[kphase_lut_sel].msb_out_3d_enable[c -1]<<31);

		m_PhaseTableData[kphase_lut_sel].lsb_crtc_mc_lf_index[c -1] = atoi(m_PhaseTableGrid.GetItemText(11, c));
		m_PhaseTableData[kphase_lut_sel].lsb_me_last_phase[c -1] = atoi(m_PhaseTableGrid.GetItemText(12, c));
		m_PhaseTableData[kphase_lut_sel].lsb_me_dts_p_index[c -1] = atoi(m_PhaseTableGrid.GetItemText(13, c));
		m_PhaseTableData[kphase_lut_sel].lsb_me_dts_i_index[c -1] = atoi(m_PhaseTableGrid.GetItemText(14, c));
		m_PhaseTableData[kphase_lut_sel].lsb_mc_mode_hf_update[c -1] = atoi(m_PhaseTableGrid.GetItemText(15, c));
		m_PhaseTableData[kphase_lut_sel].lsb_mc_mode_lf_update[c -1] = atoi(m_PhaseTableGrid.GetItemText(16, c));
		m_PhaseTableData[kphase_lut_sel].lsb_mc_cts_p_index[c -1] = atoi(m_PhaseTableGrid.GetItemText(17, c));
		m_PhaseTableData[kphase_lut_sel].lsb_mc_cts_i_index[c -1] = atoi(m_PhaseTableGrid.GetItemText(18, c));
		m_PhaseTableData[kphase_lut_sel].lsb_mc_phase[c -1] = atoi(m_PhaseTableGrid.GetItemText(19, c));
		m_PhaseTableData[kphase_lut_sel].lsb_mc_hf_index[c -1] = atoi(m_PhaseTableGrid.GetItemText(20, c));
		m_PhaseTableData[kphase_lut_sel].lsb_mc_lf_index[c -1] = atoi(m_PhaseTableGrid.GetItemText(21, c));
		
		lsb[c -1] = m_PhaseTableData[kphase_lut_sel].lsb_mc_lf_index[c -1]
			+ (m_PhaseTableData[kphase_lut_sel].lsb_mc_hf_index[c -1] << 4)
			+ (m_PhaseTableData[kphase_lut_sel].lsb_mc_phase[c -1] << 6)
			+ (m_PhaseTableData[kphase_lut_sel].lsb_mc_cts_i_index[c -1] << 13)
			+ (m_PhaseTableData[kphase_lut_sel].lsb_mc_cts_p_index[c -1] << 16)
			+ (m_PhaseTableData[kphase_lut_sel].lsb_mc_mode_lf_update[c -1] << 19)
			+ (m_PhaseTableData[kphase_lut_sel].lsb_mc_mode_hf_update[c -1] << 20)
			+ (m_PhaseTableData[kphase_lut_sel].lsb_me_dts_i_index[c -1] << 21)
			+ (m_PhaseTableData[kphase_lut_sel].lsb_me_dts_p_index[c -1] << 24)
			+ (m_PhaseTableData[kphase_lut_sel].lsb_me_last_phase[c -1] << 27)
			+ ((m_PhaseTableData[kphase_lut_sel].lsb_crtc_mc_lf_index[c -1]) << 28);
	}
}

void CMemcSubPhaseTableDlg::OnBtnWritePhaseTable()
{
	if (g_CFrmConnect->m_bTvConnect ) 
	{
		GetPhaseTableGridItem();

		g_CFrmConnect->WriteRegByAddr(0x58104f00, 0);
	
		for (int index = m_StartPhaseTable; index <= m_EndPhaseTable; index++)
		{
			// write 4f00 (0x80000000+index)
			g_CFrmConnect->WriteRegByAddr(0x58104f00, 0x80000000+index);
			// write 4f04(lsb)  4f08(msb)
			g_CFrmConnect->WriteRegByAddr(0x58104f04, lsb[index]);
			g_CFrmConnect->WriteRegByAddr(0x58104f08, msb[index]);
		}

		//exchange lut_sel
		UINT32 u32_Temp;
		u32_Temp = g_CFrmConnect->ReadRegByAddr(kphase_in_dec_index);
		kphase_lut_sel = (((u32_Temp >> 16 ) & 0x0001) == 1) ? 0 : 1;
		u32_Temp = (u32_Temp & 0xfffeffff) + (kphase_lut_sel << 16);
		g_CFrmConnect->WriteRegByAddr(kphase_in_dec_index, u32_Temp);

		((CComboBox*)GetDlgItem(IDC_COMBO_MEMC_LUT_SELECT))->SetCurSel(kphase_lut_sel);
		SetPhaseTableGridItem();
		AfxMessageBox("Write Phasetable Success!");
	}
	else
	{
		AfxMessageBox("Please Connect TV!", MB_ICONERROR);
	}

}

void CMemcSubPhaseTableDlg::OnBtnReadPhaseTable()
{
	//set lut_sel
	UINT32 u32_Temp;

	u32_Temp = g_CFrmConnect->ReadRegByAddr(kphase_in_dec_index);

	kphase_lut_sel = ((CComboBox*)GetDlgItem(IDC_COMBO_MEMC_LUT_SELECT))->GetCurSel();
	u32_Temp = (u32_Temp & 0xfffeffff) + (kphase_lut_sel << 16);
	g_CFrmConnect->WriteRegByAddr(kphase_in_dec_index, u32_Temp);

	g_CFrmConnect->WriteRegByAddr(0x58104f00, 0);
	for (int index = m_StartPhaseTable; index <= m_EndPhaseTable; index++)
	{
		// write 4f00 (0x80000000+index)
		g_CFrmConnect->WriteRegByAddr(0x58104f00, 0x80000000 + index);
		// write 4f04(lsb)  4f08(msb)
		lsb[index] = g_CFrmConnect->ReadRegByAddr(0x58104f04);
		msb[index] = g_CFrmConnect->ReadRegByAddr(0x58104f08);
		DebugLogPrint("ReadPhaseIndex(0x58104f04, 0x%08x)\r\n", index, lsb[index]);
		DebugLogPrint("ReadPhaseIndex(0x58104f08, 0x%08x)\r\n", index, msb[index]);
	}
	
	AfxMessageBox(_T("Read Phase table success"));
	SetPhaseTableGridItem();
}

void CMemcSubPhaseTableDlg::OnBtnReadFilmInfo()
{
	DWORD u32_Temp;
	int idx = 0;
	for (unsigned long addr = kphase_in_phase_p00; addr <= kphase_in_phase_p63; addr = addr + 4)
	{
		u32_Temp = g_CFrmConnect->ReadRegByAddr(addr);

		for (int i = 0;i < 4;i++)
		{
			DWORD u32_Temp1 = (u32_Temp >>( 8 * i)) & 0xff;
			m_FilmInfoData.mc_in_idx[idx] = (u32_Temp1 >> 5) & 0x7;
			m_FilmInfoData.mc_finalPhase[idx] = (u32_Temp1 >> 4) & 0x1;
			m_FilmInfoData.me1_in_idx[idx] = (u32_Temp1 >> 1) & 0x7;
			m_FilmInfoData.logo_en[idx] = (u32_Temp1) & 0x1;
			idx++;
		}
	}

	idx=0;
	for (unsigned long addr = kphase_me2_filed0; addr <= kphase_me2_filed7; addr = addr + 4)
	{
		u32_Temp =  g_CFrmConnect->ReadRegByAddr(addr);
		m_FilmInfoData.me2_index[8*idx] = (u32_Temp) & 0xf; 
		m_FilmInfoData.me2_index[8*idx + 1] = (u32_Temp >> 4) & 0xf;
		m_FilmInfoData.me2_index[8*idx + 2] = (u32_Temp >> 8) & 0xf;
		m_FilmInfoData.me2_index[8*idx + 3] = (u32_Temp >> 12) & 0xf;
		m_FilmInfoData.me2_index[8*idx + 4] = (u32_Temp >> 16) & 0xf;
		m_FilmInfoData.me2_index[8*idx + 5] = (u32_Temp >> 20) & 0xf;
		m_FilmInfoData.me2_index[8*idx + 6] = (u32_Temp >> 24) & 0xf;
		m_FilmInfoData.me2_index[8*idx + 7] = (u32_Temp >> 28) & 0xf;
		idx++;
	}
	SetFilmInfoGridItem();
	AfxMessageBox(_T("Read File info success"));
}

void CMemcSubPhaseTableDlg::OnBtnReadKPhaseMeter()
{
	//set lut_sel
	DWORD u32_Temp;
	u32_Temp = g_CFrmConnect->ReadRegByAddr(kphase_inphase_readback0);
	m_KphaseMeterData.kphase_g_in_phase[0] = u32_Temp & 0xf;
	m_KphaseMeterData.kphase_g_in_phase[1] = (u32_Temp & 0xf0) >> 4;
	m_KphaseMeterData.kphase_g_in_phase[2] = (u32_Temp & 0xf00) >> 8;
	m_KphaseMeterData.kphase_g_in_phase[3] = (u32_Temp & 0xf000) >> 12;
	m_KphaseMeterData.kphase_g_in_phase[4] = (u32_Temp & 0xf0000) >> 16;
	m_KphaseMeterData.kphase_g_in_phase[5] = (u32_Temp & 0xf00000) >> 20;
	m_KphaseMeterData.kphase_g_in_phase[6] = (u32_Temp & 0xf000000) >> 24;
	m_KphaseMeterData.kphase_g_in_phase[7] = (u32_Temp & 0xf0000000) >> 28;

	u32_Temp = g_CFrmConnect->ReadRegByAddr(kphase_inphase_readback1);
	m_KphaseMeterData.kphase_g_in_phase[8] = u32_Temp & 0xf;
	m_KphaseMeterData.kphase_g_in_phase[9] = (u32_Temp & 0xf0) >> 4;
	m_KphaseMeterData.kphase_g_in_phase[10] = (u32_Temp & 0xf00) >> 8;
	m_KphaseMeterData.kphase_g_in_phase[11] = (u32_Temp & 0xf000) >> 12;

	u32_Temp = g_CFrmConnect->ReadRegByAddr(kphase_phase_readback);
	m_KphaseMeterData.kphase_out_phase = u32_Temp & 0x3f;
	m_KphaseMeterData.kphase_out_film_phase = (u32_Temp >> 6) & 0x3f;
	m_KphaseMeterData.kphase_in_phase = (u32_Temp >> 12) & 0xf;
	m_KphaseMeterData.kphase_in_film_phase = (u32_Temp >> 16) & 0x3f;
	m_KphaseMeterData.kphase_dec_no_match = (u32_Temp >> 22) & 0x1;
	m_KphaseMeterData.kphase_in_lr = (u32_Temp >> 23) & 0x1;

	int idx = 0;
	for (DWORD addr = kphase_meter_g0_a; addr <= kphase_meter_g11_a; addr = addr+8)
	{
		u32_Temp = g_CFrmConnect->ReadRegByAddr(addr);
		m_KphaseMeterData.kphase_g_out_phase[idx] = u32_Temp & 0x3f;
		m_KphaseMeterData.kphase_g_out_film_phase[idx] = (u32_Temp >>6) & 0x3f;
		m_KphaseMeterData.kphase_g_in_me_index[idx] = (u32_Temp >>12) & 0x7;
		m_KphaseMeterData.kphase_g_in_mc_index[idx] = (u32_Temp >>15) & 0x7;
		m_KphaseMeterData.kphase_g_in_final_phase[idx] = (u32_Temp >>18) & 0x1;
		m_KphaseMeterData.kphase_g_me_dts_i_index[idx] = (u32_Temp >>19) & 0x7;
		m_KphaseMeterData.kphase_g_me_dts_p_index[idx] = (u32_Temp >>22) & 0x7;
		m_KphaseMeterData.kphase_g_me2_phase[idx] = (u32_Temp >>25) & 0x3f;
		m_KphaseMeterData.kphase_g_me2_first_phase[idx] = (u32_Temp >>31) & 0x1;
		u32_Temp = g_CFrmConnect->ReadRegByAddr(addr + 4);
		m_KphaseMeterData.kphase_g_mc_cts_i_index[idx] = u32_Temp & 0x7;
		m_KphaseMeterData.kphase_g_mc_cts_p_index[idx] = (u32_Temp >> 3) & 0x7;
		m_KphaseMeterData.kphase_g_mc_phase[idx] = (u32_Temp >> 6) & 0x7f;
		m_KphaseMeterData.kphase_g_in_me2_index[idx] = (u32_Temp >> 13) & 0x7;
		m_KphaseMeterData.kphase_g_me2_ppfv_buf_idx[idx] = (u32_Temp >> 17) & 0x3;
		m_KphaseMeterData.kphase_g_me2_lbme_p_index[idx] = (u32_Temp >> 19) & 0x7;
		m_KphaseMeterData.kphase_g_out_lr[idx] = (u32_Temp >> 24) & 0x1;
		m_KphaseMeterData.kphase_g_me2_lbme_i_index[idx] = (u32_Temp >> 26) & 0x7;
		m_KphaseMeterData.kphase_g_me_last_phase[idx] = (u32_Temp >> 29) & 0x1;
		idx++;
	}
	SetKPhaseMeterGridItem();
	SetKPhaseMeterItem();
	AfxMessageBox(_T("Read KPhaseMeter success"));
	return;
}


VOID CMemcSubPhaseTableDlg::OnEndInPlaceEdit(NMHDR* pNMHDR, LRESULT* /*pResult*/)
{
	GV_DISPINFO *pgvDispInfo = (GV_DISPINFO *)pNMHDR;
	GV_ITEM     *pgvItem = &pgvDispInfo->item;

	if(pgvItem->row > 0 || pgvItem->row < 22)
	{
		CString stCount = m_PhaseTableGrid.GetItemText(pgvItem->row, pgvItem->col).GetString();
		INT nCount = atoi(stCount);  
		if (pgvItem->row == 1)
		{
			if (nCount < 0 || nCount > 1)
			{
				m_PhaseTableGrid.SetFocusCell(pgvItem->row, pgvItem->col);
				AfxMessageBox(_T("Output 3d enable should be in range [0, 1]!"));
				m_PhaseTableGrid.SetItemText(pgvItem->row, pgvItem->col, _T("0"));
				return;
			}
		}
		else if (pgvItem->row == 2)
		{
			if (nCount < 0 || nCount > 3)
			{
				m_PhaseTableGrid.SetFocusCell(pgvItem->row, pgvItem->col);
				AfxMessageBox(_T("Film mode should be in range [0, 3]!"));
				m_PhaseTableGrid.SetItemText(pgvItem->row, pgvItem->col, _T("0"));
				return;
			}
		}
		else if (pgvItem->row == 3)
		{
			if (nCount < 0 || nCount > 63)
			{
				m_PhaseTableGrid.SetFocusCell(pgvItem->row, pgvItem->col);
				AfxMessageBox(_T("Out phase should be in range [0, 63]!"));
				m_PhaseTableGrid.SetItemText(pgvItem->row, pgvItem->col, _T("0"));
				return;
			}
		}
		else if (pgvItem->row == 4)
		{
			if (nCount < 0 || nCount > 63)
			{
				m_PhaseTableGrid.SetFocusCell(pgvItem->row, pgvItem->col);
				AfxMessageBox(_T("Film phase should be in range [0, 63]!"));
				m_PhaseTableGrid.SetItemText(pgvItem->row, pgvItem->col, _T("0"));
				return;
			}
		}
		else if (pgvItem->row == 5)
		{
			if (nCount < 0 || nCount > 3)
			{
				m_PhaseTableGrid.SetFocusCell(pgvItem->row, pgvItem->col);
				AfxMessageBox(_T("me2 ppfv buf idx should be in range [0, 3]!"));
				m_PhaseTableGrid.SetItemText(pgvItem->row, pgvItem->col, _T("0"));
				return;
			}
		}
		else if (pgvItem->row == 6 || pgvItem->row == 7)
		{
			if (nCount < 0 || nCount > 7)
			{
				m_PhaseTableGrid.SetFocusCell(pgvItem->row, pgvItem->col);
				AfxMessageBox(_T("me2 lbme p/i index offset should be in range [0, 8]!"));
				m_PhaseTableGrid.SetItemText(pgvItem->row, pgvItem->col, _T("0"));
				return;
			}
		}
		else if (pgvItem->row == 8)
		{
			if (nCount < 0 || nCount > 63)
			{
				m_PhaseTableGrid.SetFocusCell(pgvItem->row, pgvItem->col);
				AfxMessageBox(_T("me2 phase should be in range [0, 63]!"));
				m_PhaseTableGrid.SetItemText(pgvItem->row, pgvItem->col, _T("0"));
				return;
			}
		}
		else if (pgvItem->row == 9)
		{
			if (nCount < 0 || nCount > 1)
			{
				m_PhaseTableGrid.SetFocusCell(pgvItem->row, pgvItem->col);
				AfxMessageBox(_T("me2 first phase should be in range [0, 1]!"));
				m_PhaseTableGrid.SetItemText(pgvItem->row, pgvItem->col, _T("0"));
				return;
			}
		}
		else if (pgvItem->row == 10)
		{
			if (nCount < 0 || nCount > 3)
			{
				m_PhaseTableGrid.SetFocusCell(pgvItem->row, pgvItem->col);
				AfxMessageBox(_T("crct mc hf index should be in range [0, 3]!"));
				m_PhaseTableGrid.SetItemText(pgvItem->row, pgvItem->col, _T("0"));
				return;
			}
		}
		
		//lsb
		else if (pgvItem->row == 11)
		{
			if (nCount < 0 || nCount > 15)
			{
				m_PhaseTableGrid.SetFocusCell(pgvItem->row, pgvItem->col);
				AfxMessageBox(_T("crct mc lf index should be in range [0, 15]!"));
				m_PhaseTableGrid.SetItemText(pgvItem->row, pgvItem->col, _T("0"));
				return;
			}
		}
		else if (pgvItem->row == 12)
		{
			if (nCount < 0 || nCount > 1)
			{
				m_PhaseTableGrid.SetFocusCell(pgvItem->row, pgvItem->col);
				AfxMessageBox(_T("me last phase should be in range [0, 1]!"));
				m_PhaseTableGrid.SetItemText(pgvItem->row, pgvItem->col, _T("0"));
				return;
			}
		}
		else if (pgvItem->row == 13 || pgvItem->row == 14)
		{
			if (nCount < 0 || nCount > 7)
			{
				m_PhaseTableGrid.SetFocusCell(pgvItem->row, pgvItem->col);
				AfxMessageBox(_T("me dts p/i offset should be in range [0, 7]!"));
				m_PhaseTableGrid.SetItemText(pgvItem->row, pgvItem->col, _T("0"));
				return;
			}
		}
		else if (pgvItem->row == 15 || pgvItem->row == 16)
		{
			if (nCount < 0 || nCount > 1)
			{
				m_PhaseTableGrid.SetFocusCell(pgvItem->row, pgvItem->col);
				AfxMessageBox(_T("mc mode hf/lf updata should be in range [0, 1]!"));
				m_PhaseTableGrid.SetItemText(pgvItem->row, pgvItem->col, _T("0"));
				return;
			}
		}
		else if (pgvItem->row == 17 || pgvItem->row == 18)
		{
			if (nCount < 0 || nCount > 7)
			{
				m_PhaseTableGrid.SetFocusCell(pgvItem->row, pgvItem->col);
				AfxMessageBox(_T("mc cts p/i offset should be in range [0, 7]!"));
				m_PhaseTableGrid.SetItemText(pgvItem->row, pgvItem->col, _T("0"));
				return;
			}
		}
		else if (pgvItem->row == 19)
		{
			if (nCount < 0 || nCount > 127)
			{
				m_PhaseTableGrid.SetFocusCell(pgvItem->row, pgvItem->col);
				AfxMessageBox(_T("mc phase should be in range [0, 127]!"));
				m_PhaseTableGrid.SetItemText(pgvItem->row, pgvItem->col, _T("0"));
				return;
			}
		}
		else if (pgvItem->row == 20)
		{
			if (nCount < 0 || nCount > 3)
			{
				m_PhaseTableGrid.SetFocusCell(pgvItem->row, pgvItem->col);
				AfxMessageBox(_T("mc hf index should be in range [0, 3]!"));
				m_PhaseTableGrid.SetItemText(pgvItem->row, pgvItem->col, _T("0"));
				return;
			}
		}
		else if (pgvItem->row == 21)
		{
			if (nCount < 0 || nCount > 15)
			{
				m_PhaseTableGrid.SetFocusCell(pgvItem->row, pgvItem->col);
				AfxMessageBox(_T("mc lf index should be in range [0, 15]!"));
				m_PhaseTableGrid.SetItemText(pgvItem->row, pgvItem->col, _T("0"));
				return;
			}
		}
		CString valStr;
		valStr.Format(_T("%d"),nCount);
		m_PhaseTableGrid.SetItemText(pgvItem->row, pgvItem->col, valStr);
	}
}

void CMemcSubPhaseTableDlg::onLoadPhaseTable()
{
	CString fileName;

	CFileDialog dlg(TRUE, _T("txt"),_T("phaseTable.txt"), OFN_EXPLORER|OFN_HIDEREADONLY|OFN_FILEMUSTEXIST,_T("Text Files(*.txt)|*.txt|All Files (*.*)|*.*||"),this);
	if(dlg.DoModal() != IDOK )
	{
		AfxMessageBox(_T("Load txt Fail!"));
		return;
	}
	fileName=dlg.GetPathName();

	CStdioFile file;
	CString strText=_T("");
	if (file.Open(_T(fileName), CFile::modeRead))
	{
		//file.SeekToBegin();
		int rownumber = 0;
		while (file.ReadString(strText))
		{
			rownumber++;
			UINT32 iValue = strtoul(strText,NULL,16);
			if (rownumber>512 || iValue < 0 || iValue > 4294967295) {
				AfxMessageBox(_T("Read txt fail! (Invalid Input)"));
				file.Close();
				return;
			}
			if(rownumber % 2 == 0)
			{
				msbBackUp[rownumber/2-1] = iValue;
			}
			else
			{
				lsbBackUp[rownumber/2] = iValue;
			}
		}
		if(rownumber % 2 == 0)
		{
			for (int i = 0;  i < rownumber/2; i++)
			{
				msb[i] = msbBackUp[i];
				lsb[i] = lsbBackUp[i];
			}
			if(rownumber < 20)
			{
				for (int i = rownumber/2;  i < 255; i++)
				{
					msb[i] = 0;
					lsb[i] = 0;
				}
			}
			m_EndPhaseTable = rownumber/2 - 1;
			SetDlgItemInt(IDC_EDIT_MEMC_END_PHASE_TABLE, m_EndPhaseTable);
			SetPhaseTableGridItem();
		}
		else
		{
			AfxMessageBox(_T("Read txt fail! (Invalid row numbers)"));
		}
		file.Close();
	}
	else
		AfxMessageBox(_T("Open txt fail"));
}


void CMemcSubPhaseTableDlg::onSavePhaseTable()
{
	GetPhaseTableGridItem();
	CString fileName;
	CFileDialog dlg(FALSE, _T("txt"),_T("phaseTable.txt"), OFN_EXPLORER|OFN_HIDEREADONLY|OFN_FILEMUSTEXIST,_T("Text Files(*.txt)|*.txt|All Files (*.*)|*.*||"),this);
	if(dlg.DoModal() != IDOK )
	{
		AfxMessageBox(_T("Write txt Fail!"));
		return;
	}
	fileName=dlg.GetPathName();

	CStdioFile file;
	CStringArray listString;
	CFileException mExcept;
	
	for (int i = 0;  i < m_EndPhaseTable + 1; i++)
	{
		CString strInput;
		strInput.Format("0x%x", lsb[i]);
		listString.Add(strInput);
		CString strInput1;
		strInput1.Format("0x%x",msb[i]);
		listString.Add(strInput1);
	}
	if (file.Open(_T(fileName), CFile::modeWrite|CFile::modeCreate),&mExcept)
	{
		//file.Seek(0,CFile::end);
		for(int j = 0;  j < listString.GetSize(); j++)
		{
			CString strInput;
			file.WriteString(listString.GetAt(j));
			file.WriteString("\n");
		}
		file.Close();
	}
}
