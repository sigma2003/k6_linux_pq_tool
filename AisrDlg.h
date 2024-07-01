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
// Aisr.h : header file
//

// #include "pugixml.hpp"
// #include "pugiconfig.hpp"
// using namespace pugi;

#pragma warning(disable : 4786) 
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

//static int scalesel[7] = {0, 0, 1, 2, 3, 0, 4};
//
//static int scale[5] = {1, 2, 3, 4, 6};

static int scaleIndex[7] = {0/*empty*/,0,1,2,3,0/*empty*/,4};

static int mode4k_info[4][21] = {{1,2,3,4,6,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},//scale
								{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//lite_en
								{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//postScale
								{0,1,2,3,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//bicu2346
								};
static int mode8k_info[4][21] = {{1,2,3,4,6,4,4,6,6,2,1,1,1,1,1,1,1,1,1,1,1},//scale
								{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//lite_en
								{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//postScale
								{0,1,2,3,4,3,3,4,4,1,0,0,0,0,0,0,0,0,0,0,0},//bicu2346
								};

static int bicu2346[5][24] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,},
							{-9, 67, 225, -27, -27, 225, 67, -9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,},
							{-14, 94, 204, -28, 0, 255, 1, 0, -28, 204, 94, -14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,},
							{-17, 109, 192, -28, -3, 29, 248, -18, -18, 248, 29, -3, -28, 192, 109, -17, 0, 0, 0, 0, 0, 0, 0, 0},
							{-19, 124, 178, -27, -8, 66, 224, -26, -1, 18, 252, -13, -13, 252, 18, -1, -26, 224, 66, -8, -27, 178, 124, -19}};

static int rowSize[31] = {2,2,2,2,2,24,288,160,512,80,512,160/*Layer5*/,512,80,512,160,512,80,512,160,512,80/*Layer15*/,512,160,512,80,512,288,1024,288,1152};

static CString panelType[2] = { "4k","8k" };
static CString sourceType[6] = { "HDMI_DVI", "HDMI_VIDEO", "DTV", "HDMI_VIDEO_MEMC_ON", "DTV_MEMC_ON", "HDMI_DVI_MEMC_ON" };
static CString resoType[7] = { "480i/576i", "480p/576p", "720p", "1080i", "1080p", "4k", "others"};
static CString modeName4K[21] = { "x1_0_normal", "x2_0_normal", "x3_0_normal", "x4_0_normal", "x6_0_normal", "预留模式0", "预留模式1",
								"预留模式2", "预留模式3", "预留模式4", "预留模式5", "预留模式6", "预留模式7", "预留模式8", "预留模式9",
								"预留模式10", "预留模式11", "预留模式12", "预留模式13", "预留模式14", "预留模式15" };
static CString modeName8K[21] = { "x1_0_normal", "x2_0_normal", "x3_0_normal", "x4_0_normal", "x6_0_normal", "x4_1_nr", "x4_2_usm",
								"x6_1_nr", "x6_2_usm", "x2_1_MEMC_on_usm", "预留模式0", "预留模式1", "预留模式2", "预留模式3", "预留模式4",
								"预留模式5", "预留模式6", "预留模式7", "预留模式8", "预留模式9", "预留模式10" };

typedef struct _AISR_CNN_WEIGHT
{
	INT16 CnnWeightsLayer0[288];
	INT16 CnnWeightsLayer1[160];
	INT16 CnnWeightsLayer2[512];
	INT16 CnnWeightsLayer3[80];
	INT16 CnnWeightsLayer4[512];
	INT16 CnnWeightsLayer5[160];
	INT16 CnnWeightsLayer6[512];
	INT16 CnnWeightsLayer7[80];
	INT16 CnnWeightsLayer8[512];
	INT16 CnnWeightsLayer9[160];
	INT16 CnnWeightsLayer10[512];
	INT16 CnnWeightsLayer11[80];
	INT16 CnnWeightsLayer12[512];
	INT16 CnnWeightsLayer13[160];
	INT16 CnnWeightsLayer14[512];
	INT16 CnnWeightsLayer15[80];
	INT16 CnnWeightsLayer16[512];
	INT16 CnnWeightsLayer17[160];
	INT16 CnnWeightsLayer18[512];
	INT16 CnnWeightsLayer19[80];
	INT16 CnnWeightsLayer20[512];
	INT16 CnnWeightsLayer21[288];
	INT16 CnnWeightsLayer22[1024];
	INT16 CnnWeightsLayer23[288];
	INT16 CnnWeightsLayer24[1152];
}AISR_CNN_WEIGHT;

typedef struct _REF_PARAM
{
	UINT16 CnnInWidth;
	UINT16 CnnInHeight;
	UINT16 CnnOutWidth;
	UINT16 CnnOutHeight;
	UINT16 BicubicInWidth;
	UINT16 BicubicInHeight;
}REF_PARAM;

typedef struct _AISR_DATA
{
	UINT16 modeidx;
	UINT16 AisrScale;
	UINT16 LiteEnable;
	UINT16 BlendEnable;
	UINT16 BlendWeight;
	INT16 Bicu2346[24];
	AISR_CNN_WEIGHT CnnWeight;
} AISR_DATA, *LPAISR_DATA;

typedef struct
{
	INT modeidx;
	UINT16 AisrScale;
	UINT16 LiteEnable;
	UINT16 BlendEnable;
	UINT16 BlendWeight;
	INT16 Bicu2346[24];
	AISR_CNN_WEIGHT CnnWeight;
} AISR_REG;

typedef struct
{
	AISR_DATA aisrData[21];
} AISR_BIN;

typedef struct
{
	char header[6];
} AISR_HEADER;

typedef struct
{
	UINT16 mode_index;
	UINT16 panel_type;
	UINT16 source_type;
	UINT16 reso_type;
} AISR_HEAD;

typedef struct
{
	int panel_type;
	int source_type;
	int reso_type;
	char mode_name[64];
	int length;
}SCENE_INFO;

typedef struct
{
	AISR_HEAD head[64];
} AISR_ALL_HEAD;

typedef struct
{
	int mode_rel[21];
} MODE_INDEX_REL;


/////////////////////////////////////////////////////////////////////////////
// AISR dialog

class CAisrDlg : public CDialog
{
	// Construction
public:
	CAisrDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CAisrDlg();
	void UpdateUI();
	void UpdateHeadMode(int panel, bool init);
	void UpdateMode(int panel);
	void UpdateModeInfo(int panel);
	void ViewHeadTable();
	AISR_BIN m_aisrBin;
	AISR_ALL_HEAD m_allHead;
	CListCtrl m_myList;
	MODE_INDEX_REL m_4kmode;
	MODE_INDEX_REL m_8kmode;
	int m_headIndex;
	SCENE_INFO m_sceneInfo;
	AISR_HEADER m_aisrHeader;
	REF_PARAM m_refParam;
	AISR_REG m_aisrReg;
	BOOL m_postScale;
	// Dialog Data
	//{{AFX_DATA(AISR)
	enum { IDD = IDD_DIALOG_AISR };

	BOOL m_bAisr_Sync;
	BOOL m_table_view;
	//}}AFX_DATA
    UINT16 m_modeIndex;
	
	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(AISR)
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL
	void Split(const string& s,vector<string>& sv,const char flag = ' ');
	string format(const char *pszFmt, ...);
	void InitialAisrData();
	void SetCnnItem();
	void SetRefItem();
	void SetHeadItem();
	
protected:	
	//int m_nCurScale;

	BOOL m_bSync;
	BOOL readReg(CMD_PKT_TYPE eCmdPktType, BOOL bShowMsg);
	BOOL writeReg(CMD_PKT_TYPE eCmdPktType, BOOL bShowMsg);
	// Generated message map functions
	//{{AFX_MSG(CAisrDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnAisrLoadCSV();
	afx_msg void OnBtnAisrSaveCSV();
	afx_msg void OnBtnAisrLoadParam();
	afx_msg void OnBtnAisrSaveParam();
	afx_msg void OnBTNGetValue();
	afx_msg void OnBTNSetValue();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	
	
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnAisrGetRefinfo();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.
