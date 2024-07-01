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
#pragma once
#include "RangeDlg.h"

typedef enum
{
	MAP_SCENE_DEFAULT, // 0
	MAP_SCENE_BLUESKY, // 1
	MAP_SCENE_SUNRISE,
	MAP_SCENE_SNOW,
	MAP_SCENE_NIGHT,
	MAP_SCENE_FIREWORK, // 5
	MAP_SCENE_GREENPLANT,
	MAP_SCENE_FLOWER,
	MAP_SCENE_FOOD,
	MAP_SCENE_BUILDING,
	MAP_SCENE_ANIMAL,   //10
	MAP_SCENE_TEXT,
	MAP_SCENE_CARTOON,
	MAP_SCENE_PEOPLE,//13
	MAP_SCENE_NUM
}MapScene;
// CAIPQDlg dialog
typedef struct
{
	int nBrightness;
	int nContrast;
	int nSaturation;
	int nSharpness;
	int nRGain;
	int nGGain;
	int nBGain;
	int nROffset;
	int nGOffset;
	int nBOffset;
} AIPQ_SET;

typedef struct
{
	UINT32 nMajorVersion;
	UINT32 version;
	BYTE input_mapping[MAP_SCENE_NUM];
	AIPQ_SET aipq_set[MAP_SCENE_NUM];
}AIPQ_Common;

typedef struct aipq_reg
{
	cm_reg cm_out;
	AIPQ_SET aipq_set;//without hue
	GAMMA_DATA gamma_out;
	SHARPNESS_DATA sharpness_out;
}AIPQ_REG;

class CAIPQDlg : public CDialog
{
	DECLARE_DYNAMIC(CAIPQDlg)

public:
	CAIPQDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CAIPQDlg();
	BOOL CAIPQDlg::OnInitDialog();
// Dialog Data
	enum { IDD = IDD_DIALOG_AIPQ };
	BYTE m_bySceneIndex[MAP_SCENE_NUM];
	UINT32 m_nAIPQSceneIdxSel;
	int m_nAIPQSceneSel;
	AIPQ_Common m_AIPQData;
	AIPQ_REG m_AIPQReg;
	int m_nOSDGainBitSystem;
protected:
	COLORMATRIX_BUFF m_CmData;
	SHARPNESS_BUFF m_SharpnessData;
	BOOL m_bSync;
	RANGE_DATA defaultRange;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void InitialValue();
	void UpdateUI();
	void UpdateUIState(bool enable);
	void InitialMapSceneIndex(BYTE *pSceneIndex);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBtnAIPQImportValue();
	afx_msg void OnBtnAIPQExportValue();
	afx_msg void OnSetValue();
	afx_msg void OnGetValue();
	afx_msg void OnBtnAIPQSetIndex();
};
