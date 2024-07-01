/*
*SPDX-FileContributor:  DCC sub2 implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "UserCurveDlg.h"
#include "DCSceneDetSub2Dlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CFrmConnect *g_CFrmConnect;
extern CUserCurveDlg *g_pUserCurve;
extern CDynamicContrastSceneDetectDlg *g_pDCSceneDetectDlg;
/////////////////////////////////////////////////////////////////////////////
// CDCSceneDetSub2Dlg dialog


CDCSceneDetSub2Dlg::CDCSceneDetSub2Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDCSceneDetSub2Dlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDCSceneDetSub2Dlg)
	m_bVarCondEn0 = 1;
	m_bVarCondEn1 = 1;
	m_bVarCondEn2 = 1;
	m_bVarCondEn3 = 1;
	m_bVarCondEn4 = 1;
	m_bVarCondEn5 = 1;
	m_bVarCondEn6 = 1;
	m_bVarCondEn7 = 1;
	m_nDCSceneAlpha = 254;
	m_nDCSceneVF0 = 200;
	m_nDCSceneVF1 = 200;
	m_nDCSceneVF2 = 200;
	m_nDCSceneVF3 = 512;
	m_nDCSceneVF4 = 512;
	m_nDCSceneVR0 = 358;
	m_nDCSceneVR1 = 154;
	m_nDCSceneVR2 = 307;
	m_nDCSceneVR3 = 205;
	m_nDCSceneVR4 = 282;
	m_nDCSceneVR5 = 282;
	//}}AFX_DATA_INIT
	m_bSpinInitied = FALSE;
	m_pToolTip = NULL;

	
}


void CDCSceneDetSub2Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDCSceneDetSub2Dlg)
	DDX_Check(pDX, IDC_CHECK_VAR_COND_EN_0, m_bVarCondEn0);
	DDX_Check(pDX, IDC_CHECK_VAR_COND_EN_1, m_bVarCondEn1);
	DDX_Check(pDX, IDC_CHECK_VAR_COND_EN_2, m_bVarCondEn2);
	DDX_Check(pDX, IDC_CHECK_VAR_COND_EN_3, m_bVarCondEn3);
	DDX_Check(pDX, IDC_CHECK_VAR_COND_EN_4, m_bVarCondEn4);
	DDX_Check(pDX, IDC_CHECK_VAR_COND_EN_5, m_bVarCondEn5);
	DDX_Check(pDX, IDC_CHECK_VAR_COND_EN_6, m_bVarCondEn6);
	DDX_Check(pDX, IDC_CHECK_VAR_COND_EN_7, m_bVarCondEn7);
	DDX_Text(pDX, IDC_EDIT_DC_SCENE_ALPHA, m_nDCSceneAlpha);
	DDX_Text(pDX, IDC_EDIT_DC_SCENE_VF_0, m_nDCSceneVF0);
	DDX_Text(pDX, IDC_EDIT_DC_SCENE_VF_1, m_nDCSceneVF1);
	DDX_Text(pDX, IDC_EDIT_DC_SCENE_VF_2, m_nDCSceneVF2);
	DDX_Text(pDX, IDC_EDIT_DC_SCENE_VF_3, m_nDCSceneVF3);
	DDX_Text(pDX, IDC_EDIT_DC_SCENE_VF_4, m_nDCSceneVF4);
	DDX_Text(pDX, IDC_EDIT_DC_SCENE_VR_0, m_nDCSceneVR0);
	DDX_Text(pDX, IDC_EDIT_DC_SCENE_VR_1, m_nDCSceneVR1);
	DDX_Text(pDX, IDC_EDIT_DC_SCENE_VR_2, m_nDCSceneVR2);
	DDX_Text(pDX, IDC_EDIT_DC_SCENE_VR_3, m_nDCSceneVR3);
	DDX_Text(pDX, IDC_EDIT_DC_SCENE_VR_4, m_nDCSceneVR4);
	DDX_Text(pDX, IDC_EDIT_DC_SCENE_VR_5, m_nDCSceneVR5);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDCSceneDetSub2Dlg, CDialog)
	//{{AFX_MSG_MAP(CDCSceneDetSub2Dlg)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDCSceneDetSub2Dlg message handlers

BOOL CDCSceneDetSub2Dlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	m_bSpinInitied = TRUE;
	UpdateUI();

	m_pToolTip = new CToolTipCtrl;
	if(!m_pToolTip->Create(this))
	{
	   TRACE("Unable To create ToolTip\n");
	   return TRUE;
	}
	m_pToolTip->AddTool(GetDlgItem(IDC_CHECK_VAR_COND_EN_7),"Enable for Expand White");
	m_pToolTip->AddTool(GetDlgItem(IDC_CHECK_VAR_COND_EN_6),"Enable to Prevent Flicker");
	m_pToolTip->AddTool(GetDlgItem(IDC_CHECK_VAR_COND_EN_5),"Enable to Reduce Background Noise Effect");
	m_pToolTip->AddTool(GetDlgItem(IDC_CHECK_VAR_COND_EN_4),"Enable Spacial Case I");
	m_pToolTip->Activate(TRUE);


	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDCSceneDetSub2Dlg::UpdateUI()
{
	general_cfg* pGeneral_config = &(g_pUserCurve->m_dcSWSceneDet.dcc_config[g_pUserCurve->m_nUserCurveSrcIdxSel].dcc_general_cfg);

	m_bVarCondEn0 = (pGeneral_config->var_cond_en)&0x1;
	m_bVarCondEn1 = (pGeneral_config->var_cond_en>>1)&0x1;
	m_bVarCondEn2 = (pGeneral_config->var_cond_en>>2)&0x1;
	m_bVarCondEn3 = (pGeneral_config->var_cond_en>>3)&0x1;
	m_bVarCondEn4 = (pGeneral_config->var_cond_en>>4)&0x1;
	m_bVarCondEn5 = (pGeneral_config->var_cond_en>>5)&0x1;
	m_bVarCondEn6 = (pGeneral_config->var_cond_en>>6)&0x1;
	m_bVarCondEn7 = (pGeneral_config->var_cond_en>>7)&0x1;

	m_nDCSceneAlpha = pGeneral_config->alpha;

	m_nDCSceneVF0 = pGeneral_config->factor_0;
	m_nDCSceneVF1 = pGeneral_config->factor_1;
	m_nDCSceneVF2 = pGeneral_config->factor_2;
	m_nDCSceneVF3 = pGeneral_config->factor_3;
	m_nDCSceneVF4 = pGeneral_config->factor_4;

	m_nDCSceneVR0 = pGeneral_config->ratio_0;
	m_nDCSceneVR1 = pGeneral_config->ratio_1;
	m_nDCSceneVR2 = pGeneral_config->ratio_2;
	m_nDCSceneVR3 = pGeneral_config->ratio_3;
	m_nDCSceneVR4 = pGeneral_config->ratio_4;
	m_nDCSceneVR5 = pGeneral_config->ratio_5;

	UpdateData(FALSE);

	((CButton*)GetDlgItem(IDC_CHECK_DISPLAY_FINAL_CURVE))->SetCheck(g_pUserCurve->m_bShowRealFinalCurve);
}

void CDCSceneDetSub2Dlg::UpdateValue()
{
	general_cfg* pGeneral_config = &(g_pUserCurve->m_dcSWSceneDet.dcc_config[g_pUserCurve->m_nUserCurveSrcIdxSel].dcc_general_cfg);

	UpdateData(TRUE);

	pGeneral_config->var_cond_en = m_bVarCondEn7<<7|m_bVarCondEn6<<6|m_bVarCondEn5<<5|
		m_bVarCondEn4<<4|m_bVarCondEn3<<3|m_bVarCondEn2<<2|m_bVarCondEn1<<1|m_bVarCondEn0<<0;

	TRACE("m_nDCSceneAlpha=%d",m_nDCSceneAlpha);

	pGeneral_config->alpha = m_nDCSceneAlpha;
	
	pGeneral_config->factor_0 = m_nDCSceneVF0;
	pGeneral_config->factor_1 = m_nDCSceneVF1;
	pGeneral_config->factor_2 = m_nDCSceneVF2;
	pGeneral_config->factor_3 = m_nDCSceneVF3;
	pGeneral_config->factor_4 = m_nDCSceneVF4;
	
	pGeneral_config->ratio_0 = m_nDCSceneVR0;
	pGeneral_config->ratio_1 = m_nDCSceneVR1;
	pGeneral_config->ratio_2 = m_nDCSceneVR2;
	pGeneral_config->ratio_3 = m_nDCSceneVR3;
	pGeneral_config->ratio_4 = m_nDCSceneVR4;
	pGeneral_config->ratio_5 = m_nDCSceneVR5;
}

void CDCSceneDetSub2Dlg::ResetAlphaValue()
{
	general_cfg* pGeneral_config = &(g_pUserCurve->m_dcSWSceneDet.dcc_config[g_pUserCurve->m_nUserCurveSrcIdxSel].dcc_general_cfg);
	
	pGeneral_config->alpha = 254;
	
	SetDlgItemInt(IDC_EDIT_DC_SCENE_ALPHA,254);
	
	//SetParam();
}

void CDCSceneDetSub2Dlg::SetParam()
{
	general_cfg* pGeneral_config = &(g_pUserCurve->m_dcSWSceneDet.dcc_config[g_pUserCurve->m_nUserCurveSrcIdxSel].dcc_general_cfg);
	UpdateValue();

	BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_DCC_Param, BSL_CMD_WRITE_TUNING_MODULE, pGeneral_config, sizeof(general_cfg));
	if (!bRet)
		AfxMessageBox("Set DCC Param Fail!", MB_ICONERROR);
	else
		AfxMessageBox("Set DCC Param Succeed!");
}

BOOL CDCSceneDetSub2Dlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	general_cfg* pGeneral_config = &(g_pUserCurve->m_dcSWSceneDet.dcc_config[g_pUserCurve->m_nUserCurveSrcIdxSel].dcc_general_cfg);

	switch (wNotify)
	{
	case EN_CHANGE:
		if (m_bSpinInitied)
		{
			switch(nCtrlID)
			{
				case IDC_EDIT_DC_SCENE_ALPHA:
					pGeneral_config->alpha = GetDlgItemInt(IDC_EDIT_DC_SCENE_ALPHA)&0xff;
					if(g_pUserCurve->dlc_sync == TRUE)
					{
						SetParam();
					}
					break;
				case IDC_EDIT_DC_SCENE_VF_0:
					pGeneral_config->factor_0 = GetDlgItemInt(IDC_EDIT_DC_SCENE_VF_0);
					if(g_pUserCurve->dlc_sync == TRUE)
					{
						SetParam();
					}
					break;
				case IDC_EDIT_DC_SCENE_VF_1:
					pGeneral_config->factor_1 = GetDlgItemInt(IDC_EDIT_DC_SCENE_VF_1);
					if(g_pUserCurve->dlc_sync == TRUE)
					{
						SetParam();
					}
					break;
				case IDC_EDIT_DC_SCENE_VF_2:
					pGeneral_config->factor_2 = GetDlgItemInt(IDC_EDIT_DC_SCENE_VF_2);
					if(g_pUserCurve->dlc_sync == TRUE)
					{
						SetParam();
					}
					break;
				case IDC_EDIT_DC_SCENE_VF_3:
					pGeneral_config->factor_3 = GetDlgItemInt(IDC_EDIT_DC_SCENE_VF_3);
					if(g_pUserCurve->dlc_sync == TRUE)
					{
						SetParam();
					}
					break;
				case IDC_EDIT_DC_SCENE_VF_4:
					pGeneral_config->factor_4 = GetDlgItemInt(IDC_EDIT_DC_SCENE_VF_4);
					if(g_pUserCurve->dlc_sync == TRUE)
					{
						SetParam();
					}
					break;
				case IDC_EDIT_DC_SCENE_VR_0:
					pGeneral_config->ratio_0 = GetDlgItemInt(IDC_EDIT_DC_SCENE_VR_0);
					if(g_pUserCurve->dlc_sync == TRUE)
					{
						SetParam();
					}
					break;
				case IDC_EDIT_DC_SCENE_VR_1:
					pGeneral_config->ratio_1 = GetDlgItemInt(IDC_EDIT_DC_SCENE_VR_1);
					if(g_pUserCurve->dlc_sync == TRUE)
					{
						SetParam();
					}
					break;
				case IDC_EDIT_DC_SCENE_VR_2:
					pGeneral_config->ratio_2 = GetDlgItemInt(IDC_EDIT_DC_SCENE_VR_2);
					if(g_pUserCurve->dlc_sync == TRUE)
					{
						SetParam();
					}
					break;
				case IDC_EDIT_DC_SCENE_VR_3:
					pGeneral_config->ratio_3 = GetDlgItemInt(IDC_EDIT_DC_SCENE_VR_3);
					if(g_pUserCurve->dlc_sync == TRUE)
					{
						SetParam();
					}
					break;
				case IDC_EDIT_DC_SCENE_VR_4:
					pGeneral_config->ratio_4 = GetDlgItemInt(IDC_EDIT_DC_SCENE_VR_4);
					if(g_pUserCurve->dlc_sync == TRUE)
					{
						SetParam();
					}
					break;
				case IDC_EDIT_DC_SCENE_VR_5:
					pGeneral_config->ratio_5 = GetDlgItemInt(IDC_EDIT_DC_SCENE_VR_5);
					if(g_pUserCurve->dlc_sync == TRUE)
					{
						SetParam();
					}
					break;
			}
		}
		break;
	case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
		UpdateValue();

		if (nCtrlID == 1)
			return TRUE;
		else if (IDC_CHECK_DISPLAY_FINAL_CURVE == nCtrlID)
		{
			g_pUserCurve->m_bShowRealFinalCurve = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
			g_pUserCurve->DrawUserCurve();
		}
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

BOOL CDCSceneDetSub2Dlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN)
	{
		if (pMsg->wParam==VK_ESCAPE) return TRUE;
	}
	
	if (NULL != m_pToolTip)
	{
            m_pToolTip->RelayEvent(pMsg);
	}
	return  CDialog::PreTranslateMessage(pMsg);
}
void CDCSceneDetSub2Dlg::OnDestroy() 
{
	CDialog::OnDestroy();
	m_bSpinInitied = FALSE;
	UpdateData(TRUE);	
	// TODO: Add your message handler code here
	
}
