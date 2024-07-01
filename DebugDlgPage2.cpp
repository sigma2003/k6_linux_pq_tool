/*
*SPDX-FileContributor:  DebugPage2 implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "DebugDlgPage2.h"
#include "VirtualPanelDlg.h"
#include "Connect.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CVirtualPanelDlg* g_pVirtualPanelDlg;
extern CFrmConnect *g_CFrmConnect;
int nLowAngleDebugIndex[11] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 20};

/////////////////////////////////////////////////////////////////////////////
// CDebugDlgPage2 dialog


CDebugDlgPage2::CDebugDlgPage2(CWnd* pParent /*=NULL*/)
	: CDialog(CDebugDlgPage2::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDebugDlgPage2)
	m_bMeshAll			= FALSE;
	m_bBobAll			= FALSE;
	m_bMad				= FALSE;
	m_bLowAngle			= FALSE;
	m_bMPEG				= FALSE;
	m_bMeshF			= FALSE;
	m_bPullDown			= FALSE;
	m_bDebugVDI			= FALSE;
	m_bMBWSlr			= FALSE;
	m_bMBWVdi			= FALSE;
	m_bDebugMBW			= FALSE;
	m_bDebugMBWTPW		= FALSE;
	m_bDebugLowAngle	= FALSE;
	m_bLowAngleAll		= FALSE;
	m_bDebugLowAngleSet	= FALSE;
	m_bGME 				= FALSE;
	m_bHME 				= FALSE;
	m_bDebugGME 		= FALSE;
	m_bDebugHMEReg 		= FALSE;
	m_bDebugHMEGmv 		= FALSE;
	m_bRG0				= FALSE;
	m_bRG1				= FALSE;
	m_bRG2				= FALSE;
	m_bRG3				= FALSE;
	m_bRG4				= FALSE;
	m_bRG5				= FALSE;
	m_bFL				= FALSE;
	m_bSync				= FALSE;
	m_nVdiMode			= -1;
	m_nDebugAngleSel	= -1;
	m_nLowAngleLRSel	= -1;
	m_nAngleSelFrom		= -1;
	m_nAngleSelTo		= -1;
	m_nSlrConfig		= -1;
	m_nSlr4H			= 0;
	m_nSlrH				= 0;
	m_nSlrV				= 0;
	m_strSlr4H			= _T("");
	m_strSlrH			= _T("");
	m_strSlrV			= _T("");
	//}}AFX_DATA_INIT

	m_bDoInit 		= FALSE;
	m_bInited 		= FALSE;
	memset(m_LowAngleSet, 0, sizeof(m_LowAngleSet));
}


void CDebugDlgPage2::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDebugDlgPage2)
	DDX_Control(pDX, IDC_COMBO_DEBUG_LOW_ANGLE_SEL, m_cmbLowAngleSetSel);
	DDX_Control(pDX, IDC_COMBO_ANGLE_SEL_FROM, m_cmbAngleSelFrom);
	DDX_Control(pDX, IDC_COMBO_ANGLE_SEL_TO, m_cmbAngleSelTo);
	DDX_Check(pDX, IDC_CHECK_MESH_ALL, m_bMeshAll);
	DDX_Check(pDX, IDC_CHECK_BOB_ALL, m_bBobAll);
	DDX_Check(pDX, IDC_CHECK_MAD, m_bMad);
	DDX_Check(pDX, IDC_CHECK_LOW_ANGLE, m_bLowAngle);
	DDX_Check(pDX, IDC_CHECK_MPEG, m_bMPEG);
	DDX_Check(pDX, IDC_CHECK_MESH_F, m_bMeshF);
	DDX_Check(pDX, IDC_CHECK_PULL_DOWN, m_bPullDown);
	DDX_Check(pDX, IDC_CHECK_DEBUG_VDI, m_bDebugVDI);
	DDX_Check(pDX, IDC_CHECK_MBW_SLR, m_bMBWSlr);
	DDX_Check(pDX, IDC_CHECK_MBW_VDI, m_bMBWVdi);
	DDX_Check(pDX, IDC_CHECK_DEBUG_MBW, m_bDebugMBW);
	DDX_Check(pDX, IDC_CHECK_DEBUG_MBW_TPW, m_bDebugMBWTPW);
	DDX_Check(pDX, IDC_CHECK_DEBUG_LOW_ANGLE, m_bDebugLowAngle);
	DDX_Check(pDX, IDC_CHECK_LOW_ANGLE_ALL, m_bLowAngleAll);
	DDX_Check(pDX, IDC_CHECK_DEBUG_LOW_ANGLE_SET_ENABLE, m_bDebugLowAngleSet);
	DDX_Check(pDX, IDC_CHECK_GME, m_bGME);
	DDX_Check(pDX, IDC_CHECK_HME, m_bHME);
	DDX_Check(pDX, IDC_CHECK_DEBUG_GME, m_bDebugGME);
	DDX_Check(pDX, IDC_CHECK_DEBUG_HME_REG, m_bDebugHMEReg);
	DDX_Check(pDX, IDC_CHECK_DEBUG_HME_GMV, m_bDebugHMEGmv);
	DDX_Check(pDX, IDC_CHECK_RG0, m_bRG0);
	DDX_Check(pDX, IDC_CHECK_RG1, m_bRG1);
	DDX_Check(pDX, IDC_CHECK_RG2, m_bRG2);
	DDX_Check(pDX, IDC_CHECK_RG3, m_bRG3);
	DDX_Check(pDX, IDC_CHECK_RG4, m_bRG4);
	DDX_Check(pDX, IDC_CHECK_RG5, m_bRG5);
	DDX_Check(pDX, IDC_CHECK_FL, m_bFL);
	DDX_CBIndex(pDX, IDC_COMBO_VDI_MODE, m_nVdiMode);
	DDX_CBIndex(pDX, IDC_COMBO_DEBUG_LOW_ANGLE_SEL, m_nDebugAngleSel);
	DDX_CBIndex(pDX, IDC_COMBO_LOW_ANGLE_LR_SEL, m_nLowAngleLRSel);
	DDX_CBIndex(pDX, IDC_COMBO_ANGLE_SEL_FROM, m_nAngleSelFrom);
	DDX_CBIndex(pDX, IDC_COMBO_ANGLE_SEL_TO, m_nAngleSelTo);
	DDX_CBIndex(pDX, IDC_COMBO_SLR_CONFIG, m_nSlrConfig);
	DDX_Text(pDX, IDC_EDIT_SLR_4H, m_strSlr4H);
	DDX_Text(pDX, IDC_EDIT_SLR_H, m_strSlrH);
	DDX_Text(pDX, IDC_EDIT_SLR_V, m_strSlrV);
	DDX_Scroll(pDX, IDC_SCROLLBAR_SLR_4H, m_nSlr4H);
	DDX_Scroll(pDX, IDC_SCROLLBAR_SLR_H, m_nSlrH);
	DDX_Scroll(pDX, IDC_SCROLLBAR_SLR_V, m_nSlrV);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDebugDlgPage2, CDialog)
	//{{AFX_MSG_MAP(CDebugDlgPage2)
	ON_WM_HSCROLL()
	ON_NOTIFY(EN_MSGFILTER, IDC_RICHEDIT_DEBUG_LOW_ANGLE_COLOR, OnMsgfilterRicheditDebugLowAngleColor)
	ON_CBN_DROPDOWN(IDC_COMBO_SLR_CONFIG, OnDropdownComboSlrConfig)
	ON_BN_CLICKED(IDC_BTN_VIRTUAL_PANEL, OnVirtualPanel)
	ON_BN_CLICKED(IDC_BTN_SET_WINDOW, OnSetWindow)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDebugDlgPage2 message handlers

BOOL CDebugDlgPage2::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	g_pVirtualPanelDlg->AttachCallbackWnd(VP_DEBUG_SLR_WND, GetDataCall, this);
		
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLR_H))->SetScrollRange(0, 4096, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLR_V))->SetScrollRange(0, 4096, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLR_4H))->SetScrollRange(0, 4096, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLR_H))->SetScrollPos(m_nSlrH, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLR_V))->SetScrollPos(m_nSlrV, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLR_4H))->SetScrollPos(m_nSlr4H, TRUE);

	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_LOW_ANGLE_COLOR))->SetEventMask(((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_LOW_ANGLE_COLOR))->GetEventMask() | ENM_MOUSEEVENTS);
	int nSel = m_cmbLowAngleSetSel.GetCurSel();
	if (nSel >= 0) ((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_LOW_ANGLE_COLOR))->SetBackgroundColor(FALSE, m_LowAngleSet[nSel].crColor);

	//((CButton*)GetDlgItem(IDC_CHECK_DEBUG_GME))->EnableWindow(FALSE);
	((CButton*)GetDlgItem(IDC_CHECK_DEBUG_HME_REG))->EnableWindow(FALSE);
	((CButton*)GetDlgItem(IDC_CHECK_DEBUG_HME_GMV))->EnableWindow(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CDebugDlgPage2::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	char szText[MAX_PATH];
	int nValue;

	switch (wNotify)
	{
		case CBN_SELCHANGE:
			if (nCtrlID == IDC_COMBO_SLR_CONFIG)
			{
				nValue = ((CComboBox*)GetDlgItem(IDC_COMBO_SLR_CONFIG))->GetCurSel();
				((CComboBox*)GetDlgItem(IDC_COMBO_SLR_CONFIG))->GetLBText(nValue, szText);
				nValue = _tcstoul(szText, 0, 16);
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(reg_slr_config, nValue);
			}
			else if (nCtrlID == IDC_COMBO_VDI_MODE)
			{
				nValue = ((CComboBox*)GetDlgItem(IDC_COMBO_VDI_MODE))->GetCurSel();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(reg_vdi_mode, (g_CFrmConnect->ReadRegByAddr(reg_vdi_mode)&0xfffffff8)+nValue);
			}
			else if (nCtrlID == IDC_COMBO_LOW_ANGLE_LR_SEL)
			{
				nValue = ((CComboBox*)GetDlgItem(IDC_COMBO_LOW_ANGLE_LR_SEL))->GetCurSel();
				int nSel = m_cmbLowAngleSetSel.GetCurSel();
				if (nSel >= 0)
				{
					m_LowAngleSet[nSel].bLeftRight = nValue;
					if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x5840d154+nSel*4, (g_CFrmConnect->ReadRegByAddr(0x5840d154+nSel*4)&0xfffffbff)+(nValue<<10));
				}
			}
			else if (nCtrlID == IDC_COMBO_ANGLE_SEL_FROM)
			{
				nValue = m_cmbAngleSelFrom.GetCurSel();
				int nValueAnother = m_cmbAngleSelTo.GetCurSel();
				if (nValue >=0 && nValueAnother >=0)
				{
					int nSel = m_cmbLowAngleSetSel.GetCurSel();
					if (nSel >= 0) 
					{
						m_LowAngleSet[nSel].nAngleFrom = nValue;
						if (g_CFrmConnect->m_bTvConnect && m_bSync)
						{
							if (nValue >= nValueAnother)
								g_CFrmConnect->WriteRegByAddr(0x5840d154+nSel*4, (g_CFrmConnect->ReadRegByAddr(0x5840d154+nSel*4)&0xfffffc00)+(nLowAngleDebugIndex[nValue]<<5)+nLowAngleDebugIndex[nValueAnother]);
							else
								g_CFrmConnect->WriteRegByAddr(0x5840d154+nSel*4, (g_CFrmConnect->ReadRegByAddr(0x5840d154+nSel*4)&0xfffffc00)+(nLowAngleDebugIndex[nValueAnother]<<5)+nLowAngleDebugIndex[nValue]);
						}

					}
				}
			}
			else if (nCtrlID == IDC_COMBO_ANGLE_SEL_TO)
			{
				nValue = m_cmbAngleSelTo.GetCurSel();
				int nValueAnother = m_cmbAngleSelFrom.GetCurSel();
				if (nValue >=0 && nValueAnother >=0)
				{
					int nSel = m_cmbLowAngleSetSel.GetCurSel();
					if (g_CFrmConnect->m_bTvConnect && m_bSync && nSel >= 0) 
					{
						m_LowAngleSet[nSel].nAngleTo = nValue;
						if (g_CFrmConnect->m_bTvConnect && m_bSync)
						{
							if (nValue >= nValueAnother)
								g_CFrmConnect->WriteRegByAddr(0x5840d154+nSel*4, (g_CFrmConnect->ReadRegByAddr(0x5840d154+nSel*4)&0xfffffc00)+(nLowAngleDebugIndex[nValue]<<5)+nLowAngleDebugIndex[nValueAnother]);
							else
								g_CFrmConnect->WriteRegByAddr(0x5840d154+nSel*4, (g_CFrmConnect->ReadRegByAddr(0x5840d154+nSel*4)&0xfffffc00)+(nLowAngleDebugIndex[nValueAnother]<<5)+nLowAngleDebugIndex[nValue]);
						}
					}
				}
			}
			else if (nCtrlID == IDC_COMBO_DEBUG_LOW_ANGLE_SEL)
			{
				nValue = m_cmbLowAngleSetSel.GetCurSel();
				if (nValue >= 0)
				{
					SetLowAngleSelDlgItem(nValue);
				}
			}
			break;
		case EN_CHANGE:
			if (nCtrlID == IDC_EDIT_SLR_H)
			{
				GetDlgItemText(nCtrlID, szText, 32);
				nValue = _tcstoul(szText, 0,szText[1] == 'x'?16:10);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLR_H))->SetScrollPos(nValue);
			}
			else if (nCtrlID == IDC_EDIT_SLR_4H)
			{
				GetDlgItemText(nCtrlID, szText, 32);
				nValue = _tcstoul(szText, 0,szText[1] == 'x'?16:10);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLR_4H))->SetScrollPos(nValue);
			}
			else if (nCtrlID == IDC_EDIT_SLR_V)
			{
				GetDlgItemText(nCtrlID, szText, 32);
				nValue = _tcstoul(szText, 0,szText[1] == 'x'?16:10);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLR_V))->SetScrollPos(nValue);
			}
			break;
		case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
			if (nCtrlID == 1)
				return TRUE;
			else if (nCtrlID == IDC_CHECK_RG0)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_RG0))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x5840c6a3, (g_CFrmConnect->ReadRegByAddr(0x5840c6a3)&0xfffffffe)+nValue);
			}
			else if (nCtrlID == IDC_CHECK_RG1)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_RG1))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x5840c6a4, (g_CFrmConnect->ReadRegByAddr(0x5840c6a4)&0xfffffffe)+nValue);
			}
			else if (nCtrlID == IDC_CHECK_RG2)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_RG2))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x5840c6a5, (g_CFrmConnect->ReadRegByAddr(0x5840c6a5)&0xfffffffe)+nValue);
			}
			else if (nCtrlID == IDC_CHECK_RG3)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_RG3))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x5840c6a6, (g_CFrmConnect->ReadRegByAddr(0x5840c6a6)&0xfffffffe)+nValue);
			}
			else if (nCtrlID == IDC_CHECK_RG4)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_RG4))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x5840c6a7, (g_CFrmConnect->ReadRegByAddr(0x5840c6a7)&0xfffffffe)+nValue);
			}
			else if (nCtrlID == IDC_CHECK_RG5)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_RG5))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x5840c6a8, (g_CFrmConnect->ReadRegByAddr(0x5840c6a8)&0xfffffffe)+nValue);
			}
			else if (nCtrlID == IDC_CHECK_FL)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_FL))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x5840c6ac, (g_CFrmConnect->ReadRegByAddr(0x5840c6ac)&0xfffffffe)+nValue);
			}
			else if (nCtrlID == IDC_CHECK_MAD)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_MAD))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(reg_vdi_mode, (g_CFrmConnect->ReadRegByAddr(reg_vdi_mode)&0xfffffff7)+(nValue<<3));
			}
			else if (nCtrlID == IDC_CHECK_LOW_ANGLE)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_LOW_ANGLE))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(reg_vdi_mode, (g_CFrmConnect->ReadRegByAddr(reg_vdi_mode)&0xffffffef)+(nValue<<4));
			}
			else if (nCtrlID == IDC_CHECK_MPEG)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_MPEG))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(reg_vdi_mode, (g_CFrmConnect->ReadRegByAddr(reg_vdi_mode)&0xffffff9f)+(nValue<<6)+(nValue<<5));
			}
			else if (nCtrlID == IDC_CHECK_MESH_ALL)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_MESH_ALL))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(reg_slr_mesh_all, (g_CFrmConnect->ReadRegByAddr(reg_slr_mesh_all)&0xfffffffe)+nValue);
			}
			else if (nCtrlID == IDC_CHECK_BOB_ALL)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_BOB_ALL))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(reg_slr_bob_all, (g_CFrmConnect->ReadRegByAddr(reg_slr_bob_all)&0xfffffffe)+nValue);
			}
			else if (nCtrlID == IDC_CHECK_MESH_F)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_MESH_F))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(reg_slr_mesh_filter_en, (g_CFrmConnect->ReadRegByAddr(reg_slr_mesh_filter_en)&0xfffffffe)+nValue);
			}
			else if (nCtrlID == IDC_CHECK_PULL_DOWN)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_PULL_DOWN))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					if (nValue)
					{
						g_CFrmConnect->WriteRegByAddr(reg_vdi_mad_pixel32_thd, (g_CFrmConnect->ReadRegByAddr(reg_vdi_mad_pixel32_thd)&0xfffffc00));
					}
					else
					{
						g_CFrmConnect->WriteRegByAddr(reg_vdi_mad_pixel32_thd, (g_CFrmConnect->ReadRegByAddr(reg_vdi_mad_pixel32_thd)&0xfffffc00)+m_nPullDownTh);
					}
				}
			}
			else if (nCtrlID == IDC_CHECK_DEBUG_VDI)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_DEBUG_VDI))->GetCheck();
				if (nValue)
				{
					ClearDebugModeDlgItem();
					((CButton*)GetDlgItem(IDC_CHECK_DEBUG_VDI))->SetCheck(TRUE);
				}
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					if (nValue)
					{
						nValue = g_CFrmConnect->ReadRegByAddr(0x5840d0b8)&0xffffff00;
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0xff);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x7);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x9);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x2);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x9);
					}
					else
					{
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, (g_CFrmConnect->ReadRegByAddr(0x5840d0b8)&0xffffff00)+0xff);
					}
				}
			}
			else if (nCtrlID == IDC_CHECK_MBW_VDI)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_MBW_VDI))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x58406070, (g_CFrmConnect->ReadRegByAddr(0x58406070)&0xffffffef)+(nValue<<4));
			}
			else if (nCtrlID == IDC_CHECK_MBW_SLR)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_MBW_SLR))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x5840d0bc, (g_CFrmConnect->ReadRegByAddr(0x5840d0bc)&0xfffffffe)+nValue);
			}
			else if (nCtrlID == IDC_CHECK_DEBUG_MBW)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_DEBUG_MBW))->GetCheck();
				if (nValue)
				{
					ClearDebugModeDlgItem();
					((CButton*)GetDlgItem(IDC_CHECK_DEBUG_MBW))->SetCheck(TRUE);
				}
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					if (nValue)
					{
						nValue = g_CFrmConnect->ReadRegByAddr(0x5840d0b8)&0xffffff00;
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0xff);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x7);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x9);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x1);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x5);
					}
					else
					{
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, (g_CFrmConnect->ReadRegByAddr(0x5840d0b8)&0xffffff00)+0xff);
					}
				}
			}
			else if (nCtrlID == IDC_CHECK_DEBUG_MBW_TPW)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_DEBUG_MBW_TPW))->GetCheck();
				if (nValue)
				{
					ClearDebugModeDlgItem();
					((CButton*)GetDlgItem(IDC_CHECK_DEBUG_MBW_TPW))->SetCheck(TRUE);
				}
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					if (nValue)
					{
						nValue = g_CFrmConnect->ReadRegByAddr(0x5840d0b8)&0xffffff00;
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0xff);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x7);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x9);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x3);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x2);
					}
					else
					{
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, (g_CFrmConnect->ReadRegByAddr(0x5840d0b8)&0xffffff00)+0xff);
					}
				}
			}
			else if (nCtrlID == IDC_CHECK_DEBUG_LOW_ANGLE)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_DEBUG_LOW_ANGLE))->GetCheck();
				if (nValue)
				{
					ClearDebugModeDlgItem();
					((CButton*)GetDlgItem(IDC_CHECK_DEBUG_LOW_ANGLE))->SetCheck(TRUE);
				}
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					if (nValue)
					{
						nValue = g_CFrmConnect->ReadRegByAddr(0x5840d0b8)&0xffffff00;
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0xff);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x7);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x9);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x0);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x7);
					}
					else
					{
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, (g_CFrmConnect->ReadRegByAddr(0x5840d0b8)&0xffffff00)+0xff);
					}
				}
			}
			else if (nCtrlID == IDC_CHECK_LOW_ANGLE_ALL)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_LOW_ANGLE_ALL))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x5840d05a, (g_CFrmConnect->ReadRegByAddr(0x5840d05a)&0xfffffffe)+nValue);
			}
			else if (nCtrlID == IDC_CHECK_DEBUG_LOW_ANGLE_SET_ENABLE)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_DEBUG_LOW_ANGLE_SET_ENABLE))->GetCheck();
				int nSel = m_cmbLowAngleSetSel.GetCurSel();
				if (nSel >= 0)
				{
					m_LowAngleSet[nSel].bEnable = nValue;
					if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x5840d154+nSel*4, (g_CFrmConnect->ReadRegByAddr(0x5840d154+nSel*4)&0xfffff7ff)+(nValue<<11));
				}
			}
			else if (nCtrlID == IDC_CHECK_GME)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_GME))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					int regValue = g_CFrmConnect->ReadByteByAddr(0x584066b0);
					if(nValue)
					{	
						g_CFrmConnect->WriteByteByAddr(0x5840dc80, 1);
						g_CFrmConnect->WriteByteByAddr(0x584066b0, regValue|0x1);
						//g_CFrmConnect->WriteByteByAddr(0x58406002, 0x11);
						//g_CFrmConnect->WriteByteByAddr(0x584066b0, 0x13);
						//g_CFrmConnect->WriteByteByAddr(0x5840dc81, 0);
						//((CButton*)GetDlgItem(IDC_CHECK_DEBUG_GME))->EnableWindow(TRUE);
						//((CButton*)GetDlgItem(IDC_CHECK_DEBUG_GME))->SetCheck(FALSE);
					}
					else
					{	
						g_CFrmConnect->WriteByteByAddr(0x5840dc80, 0);
						g_CFrmConnect->WriteByteByAddr(0x584066b0, (regValue>>1)<<1);
						//g_CFrmConnect->WriteByteByAddr(0x58406002, 0x10);
						//g_CFrmConnect->WriteByteByAddr(0x584066b0, 0x12);
						//g_CFrmConnect->WriteByteByAddr(0x5840dc81, 0);
						//((CButton*)GetDlgItem(IDC_CHECK_DEBUG_GME))->EnableWindow(FALSE);
						//((CButton*)GetDlgItem(IDC_CHECK_DEBUG_GME))->SetCheck(FALSE);
					}
				}
			}
			else if (nCtrlID == IDC_CHECK_DEBUG_GME)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_DEBUG_GME))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					if(nValue)
					{	
						g_CFrmConnect->WriteByteByAddr(0x5840dc81, 1);
					}
					else
					{	
						g_CFrmConnect->WriteByteByAddr(0x5840dc81, 0);
					}
				}
			}
			else if (nCtrlID == IDC_CHECK_HME)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_HME))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					if(nValue)
					{	
						g_CFrmConnect->WriteByteByAddr(0x5840d602, 1);
						g_CFrmConnect->WriteByteByAddr(0x58406590, 3);
						g_CFrmConnect->WriteByteByAddr(0x5840d600, 0);
						g_CFrmConnect->WriteByteByAddr(0x5840d601, 0);
						((CButton*)GetDlgItem(IDC_CHECK_DEBUG_HME_REG))->EnableWindow(TRUE);
						((CButton*)GetDlgItem(IDC_CHECK_DEBUG_HME_REG))->SetCheck(FALSE);
						((CButton*)GetDlgItem(IDC_CHECK_DEBUG_HME_GMV))->EnableWindow(TRUE);
						((CButton*)GetDlgItem(IDC_CHECK_DEBUG_HME_GMV))->SetCheck(FALSE);
					}
					else
					{	
						g_CFrmConnect->WriteByteByAddr(0x5840d602, 0);
						g_CFrmConnect->WriteByteByAddr(0x58406590, 2);
						g_CFrmConnect->WriteByteByAddr(0x5840d600, 0);
						g_CFrmConnect->WriteByteByAddr(0x5840d601, 0);
						((CButton*)GetDlgItem(IDC_CHECK_DEBUG_HME_REG))->EnableWindow(FALSE);
						((CButton*)GetDlgItem(IDC_CHECK_DEBUG_HME_REG))->SetCheck(FALSE);
						((CButton*)GetDlgItem(IDC_CHECK_DEBUG_HME_GMV))->EnableWindow(FALSE);
						((CButton*)GetDlgItem(IDC_CHECK_DEBUG_HME_GMV))->SetCheck(FALSE);
					}
				}
			}
			else if (nCtrlID == IDC_CHECK_DEBUG_HME_REG)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_DEBUG_HME_REG))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					if(nValue)
					{	
						g_CFrmConnect->WriteByteByAddr(0x5840d600, 1);
						g_CFrmConnect->WriteByteByAddr(0x5840d601, 0);
						((CButton*)GetDlgItem(IDC_CHECK_DEBUG_HME_GMV))->SetCheck(FALSE);
					}
					else
					{	
						g_CFrmConnect->WriteByteByAddr(0x5840d600, 0);
						g_CFrmConnect->WriteByteByAddr(0x5840d601, 0);
						((CButton*)GetDlgItem(IDC_CHECK_DEBUG_HME_GMV))->SetCheck(FALSE);
					}
				}
			}
			else if (nCtrlID == IDC_CHECK_DEBUG_HME_GMV)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_DEBUG_HME_GMV))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					if(nValue)
					{	
						g_CFrmConnect->WriteByteByAddr(0x5840d600, 0);
						g_CFrmConnect->WriteByteByAddr(0x5840d601, 1);
						((CButton*)GetDlgItem(IDC_CHECK_DEBUG_HME_REG))->SetCheck(FALSE);
					}
					else
					{	
						g_CFrmConnect->WriteByteByAddr(0x5840d600, 0);
						g_CFrmConnect->WriteByteByAddr(0x5840d601, 0);
						((CButton*)GetDlgItem(IDC_CHECK_DEBUG_HME_REG))->SetCheck(FALSE);
					}
				}
			}
			break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CDebugDlgPage2::ClearDebugModeDlgItem()
{
	int nID[] = {
		IDC_CHECK_DEBUG_VDI,
		IDC_CHECK_DEBUG_MBW,
		IDC_CHECK_DEBUG_MBW_TPW,
		IDC_CHECK_DEBUG_LOW_ANGLE
	};

	int i;
	for (i = 0; i < sizeof(nID)/sizeof(nID[0]); i++)
	{
		((CButton*)GetDlgItem(nID[i]))->SetCheck(FALSE);
	}
}

BOOL CDebugDlgPage2::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	if(pMsg->message==WM_KEYDOWN)
	{
//		char szText[32];
//		sprintf(szText, "%d = 0x%x\n", pMsg->wParam, pMsg->wParam);
//		TRACE(szText);
		if (pMsg->wParam == VK_RETURN && m_bSync && g_CFrmConnect->m_bTvConnect)
		{
			char szText[MAX_PATH] = "";
			UINT nValue = 0;
			if (pMsg->hwnd == GetDlgItem(IDC_EDIT_SLR_H)->Detach())
			{
				GetDlgItemText(IDC_EDIT_SLR_H, szText, 32);
				nValue = _tcstoul(szText, 0,szText[1] == 'x'?16:10);
				g_CFrmConnect->WriteRegByAddr(reg_slr_hfactor, nValue);
			}
			else if (pMsg->hwnd == GetDlgItem(IDC_EDIT_SLR_4H)->Detach())
			{
				GetDlgItemText(IDC_EDIT_SLR_4H, szText, 32);
				nValue = _tcstoul(szText, 0,szText[1] == 'x'?16:10);
				g_CFrmConnect->WriteRegByAddr(reg_slr_hfactor_4w, nValue);
			}
			else if (pMsg->hwnd == GetDlgItem(IDC_EDIT_SLR_V)->Detach())
			{
				GetDlgItemText(IDC_EDIT_SLR_V, szText, 32);
				nValue = _tcstoul(szText, 0,szText[1] == 'x'?16:10);
				g_CFrmConnect->WriteRegByAddr(reg_slr_vfactor, nValue);
			}
		}
		else if (pMsg->wParam==VK_ESCAPE) return TRUE;
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CDebugDlgPage2::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// TODO: Add your message handler code here and/or call default
	char szText[32];
	UINT nValue = 0;
	UINT iPos = pScrollBar->GetScrollPos();

	switch(nSBCode)
	{
		case SB_LINERIGHT:
		case SB_PAGERIGHT:
			iPos+=1;
			break;
		case SB_LINELEFT:
		case SB_PAGELEFT:
			iPos-=1;
			break;
		case SB_THUMBTRACK:
			//iPos=nPos;
			{
				SCROLLINFO si;
				memset(&si, 0, sizeof(SCROLLINFO));
				si.cbSize = sizeof(SCROLLINFO);
				pScrollBar->GetScrollInfo(&si);
				iPos = si.nTrackPos;
			}
			break;
		case SB_ENDSCROLL:
			break;
		default:
			;
	}
	pScrollBar->SetScrollPos(iPos);

	switch(pScrollBar->GetDlgCtrlID())
	{
	case IDC_SCROLLBAR_SLR_H:
		nValue = pScrollBar->GetScrollPos();
		sprintf(szText, "0x%x", nValue);
		SetDlgItemText(IDC_EDIT_SLR_H, szText);
		if (g_CFrmConnect->m_bTvConnect && m_bSync && nSBCode == SB_ENDSCROLL)
			g_CFrmConnect->WriteRegByAddr(reg_slr_hfactor, nValue);
		break;
	case IDC_SCROLLBAR_SLR_4H:
		nValue = pScrollBar->GetScrollPos();
		sprintf(szText, "0x%x", nValue);
		SetDlgItemText(IDC_EDIT_SLR_4H, szText);
		if (g_CFrmConnect->m_bTvConnect && m_bSync && nSBCode == SB_ENDSCROLL)
			g_CFrmConnect->WriteRegByAddr(reg_slr_hfactor_4w, nValue);
		break;
	case IDC_SCROLLBAR_SLR_V:
		nValue = pScrollBar->GetScrollPos();
		sprintf(szText, "0x%x", nValue);
		SetDlgItemText(IDC_EDIT_SLR_V, szText);
		if (g_CFrmConnect->m_bTvConnect && m_bSync && nSBCode == SB_ENDSCROLL)
			g_CFrmConnect->WriteRegByAddr(reg_slr_vfactor, nValue);
		break;
	}
	
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CDebugDlgPage2::SetWindow()
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first!!");
		return;
	}

	UINT nChipID;
	UINT nWidthSRC = 0,nHeightSRC = 0,nWidthADI = 0,nHeightADI = 0,nWidthMMC = 0,nHeightMMC = 0;
	UINT nWidthDPY = 0,nHeightDPY = 0,nWidthPNL = 0,nHeightPNL = 0;
	UINT nStartDPYH = 0, nEndDPYH = 0, nStartDPYV = 0, nEndDPYV = 0;
	UINT nStartPNLH = 0, nEndPNLH = 0, nStartPNLV = 0, nEndPNLV = 0;
	UINT nAddr, nValue;
	UINT nColorSpaceADI,nInputSource;
	bool bInterlace;
	
	bInterlace= false;

	// Chip ID
	if( !RegReadWord(0xbe000000, &nChipID) )
	{
		AfxMessageBox("Reading Register value has error!");
		return;
	}

	// SRC
	if( RegReadWord(sta_xp_hvalid_cnt, &nWidthSRC) && RegReadWord(sta_xp_vvalid_cnt, &nHeightSRC) )
	{
		nWidthSRC&= 0xfff;
		nHeightSRC&= 0x7ff;
	}

	// ADI
	if( !RegReadByte(reg_adix_src_sel, (byte*)&nValue) )
	{
		AfxMessageBox("Reading Register value has error!");
		return;
	}
	
	nValue&= 0x7;
	nInputSource= nValue;
	if( nValue==VIP_SOURCE_EXTS )
	{
		RegReadWord(reg_adi_exts_vid_in, &nValue);
		if( (nValue&0x100)==0 )
		{
			nColorSpaceADI= VIP_COLOR_SPACE_RGB;
		}
		else
		{
			RegReadWord(reg_adi_exts_vid601, &nValue);
			nValue = nValue>>8;
			nColorSpaceADI= (nValue&0x2) ? VIP_COLOR_SPACE_YUV422 : VIP_COLOR_SPACE_YUV444;
		}
	}
	else if( nValue==VIP_SOURCE_MPEG )
	{
		nColorSpaceADI= VIP_COLOR_SPACE_YUV422;
	}
	else if( nValue==VIP_SOURCE_CVD2 )
	{
		RegReadWord(reg_adi_cvd2_vid601, &nValue);
		nColorSpaceADI= (nValue&0x4) ? VIP_COLOR_SPACE_YUV422 : VIP_COLOR_SPACE_YUV444;
	}
	else if( nValue==VIP_SOURCE_HDMI )
	{
		RegReadWord(reg_adi_hdmi_vid_in, &nValue);	
		nValue = nValue>>24;
		if( (nValue&0x1)==0 )
		{
			nColorSpaceADI= VIP_COLOR_SPACE_RGB;
		}
		else
		{
			RegReadWord(reg_adi_hdmi_vid601, &nValue);
			nValue = nValue>>24;
			nColorSpaceADI= (nValue&0x2) ? VIP_COLOR_SPACE_YUV422 : VIP_COLOR_SPACE_YUV444;
		}
	}
	else if( nValue==VIP_SOURCE_PATN )
	{
		nColorSpaceADI= VIP_COLOR_SPACE_RGB;
	}	
	else
	{
		AfxMessageBox("Wrong vip source!");
		return;
	}

	if( RegReadWord(reg_adix_che, &nWidthADI) && RegReadWord(reg_adix_chs, &nValue) )
	{
		nWidthADI&= 0xfff;
		nWidthADI-= nValue&0xfff;
		if (nColorSpaceADI == VIP_COLOR_SPACE_YUV422) nWidthSRC+= nValue&0xfff;
	}
	if( RegReadWord(reg_adix_cve, &nHeightADI) && RegReadWord(reg_adix_cvs, &nValue) )
	{
		nHeightADI&= 0x7ff;
		nHeightADI-= nValue&0x7ff;
	}

	if( RegReadWord(reg_vdi_6000, &nValue) )
	{
		bInterlace= (nValue & 0x8)?TRUE:FALSE;
		nAddr= Reg_adi_sch_top;
		if( RegReadWord(nAddr, &nValue) )
		{
			if( bInterlace==false )
				nValue|= 0x100;
			else
				nValue&= ~0x100;
			RegWriteWord(nAddr, &nValue);
		}
	}

	// DPY
	if( RegReadWord(reg_dpy_hde, &nWidthDPY) && RegReadWord(reg_dpy_hds, &nValue) )
	{
		nWidthDPY&= 0x7ff;
		nEndDPYH = nWidthDPY;
		nStartDPYH = nValue&0x1ff;
		nWidthDPY-= nValue&0x1ff;
		nWidthDPY<<= 1;
	}	
	
	if( RegReadWord(reg_dpy_vde, &nHeightDPY) && RegReadWord(reg_dpy_vds, &nValue) )
	{
		nHeightDPY&= 0x7ff;
		nEndDPYV = nHeightDPY;
		nStartDPYV = nValue&0x1ff;
		nHeightDPY-= nValue&0x1ff;
	}
	if( RegReadWord(reg_pnl_hde, &nWidthPNL) && RegReadWord(reg_pnl_hds, &nValue) )
	{
		nWidthPNL&= 0xffff;
		nEndPNLH = nWidthPNL;
		nStartPNLH = nValue&0xffff;
		nWidthPNL-= nValue&0xffff;
		//nWidthPNL<<= 1;
	}	
	
	if( RegReadWord(reg_pnl_vde, &nHeightPNL) && RegReadWord(reg_pnl_vds, &nValue) )
	{
		nHeightPNL&= 0xffff;
		nEndPNLV = nHeightPNL;
		nStartPNLV = nValue&0xffff;
		nHeightPNL-= nValue&0xffff;
	}
	
	// MMC
	UINT nGfxVdiAddr= 0;
	if( !RegReadWord(reg_gfx_vdi_addr, &nGfxVdiAddr) )
	{
		AfxMessageBox("Reading Register value has error!");
		return;
	}
	nGfxVdiAddr&= 0xff;

	if( nGfxVdiAddr==0 )
	{
		RegReadWord(reg_gfx_line, &nHeightMMC);
		RegReadByte(reg_gfx_y_size, (byte*)&nWidthMMC);
	}
	else
	{
		//RegReadWord(reg_vdi_line, &nHeightMMC);
		RegReadWord(reg_picx_line, &nHeightMMC);
		RegReadByte(reg_vdi_y_size, (byte*)&nWidthMMC);
	}
	
	nWidthMMC= nWidthADI>nWidthDPY ? nWidthDPY : nWidthADI;
	if (nGfxVdiAddr&&bInterlace) nHeightMMC <<= 1;
	nHeightMMC= nHeightADI>nHeightDPY ? nHeightDPY : nHeightADI;

	// SLR
	BOOL bAddOffset = FALSE;
	UINT nSlrConfig;
	UINT nSlrH, nSlrV, nSlrH4W;
	double dSlrH, dSlrV, dSlrH4W;
	nSlrConfig = g_CFrmConnect->ReadRegByAddr(reg_slr_config)&0xffff;
	nSlrH = g_CFrmConnect->ReadRegByAddr(reg_slr_hfactor)&0xffff;
	nSlrV = g_CFrmConnect->ReadRegByAddr(reg_slr_vfactor)&0xffff;
	nSlrH4W = g_CFrmConnect->ReadRegByAddr(reg_slr_hfactor_4w)&0xffff;
	dSlrH = (double)nSlrH/2048;
	dSlrV = (double)nSlrV/2048;
	dSlrH4W = (double)nSlrH4W/2048;
	if ((nWidthADI-nWidthDPY*dSlrH4W*dSlrH+1) > 7 && (nWidthADI-nWidthDPY*dSlrH4W*dSlrH+1) < 9)
	{
		nWidthADI -= 8;
		if (nWidthADI == nWidthMMC-8)
		{
			nWidthMMC -= 8;
			bAddOffset = TRUE;
		}
	}

	UINT nHHStart, nHHEnd, nHVStart, nHVEnd;
	switch(nSlrConfig)
	{
	case 0xdffc: // No scaling
		nHHStart = ((nStartDPYH+nEndDPYH)-nWidthADI/2)/2;
		nHHEnd = ((nStartDPYH+nEndDPYH)+nWidthADI-nWidthADI/2)/2;
		nHVStart = ((nStartDPYV+nEndDPYV)/2-nHeightADI/2);
		nHVEnd = ((nStartDPYV+nEndDPYV)/2+nHeightADI-nHeightADI/2);
		g_CFrmConnect->WriteRegByAddr(reg_dpy_hds, nHHStart);
		g_CFrmConnect->WriteRegByAddr(reg_dpy_hde, nHHEnd);
		g_CFrmConnect->WriteRegByAddr(reg_dpy_vds, nHVStart);
		g_CFrmConnect->WriteRegByAddr(reg_dpy_vde, nHVEnd);

		g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_hds, nHHStart);
		g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_hde, nHHEnd);
		g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_vds, nHVStart);
		g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_vde, nHVEnd);
		break;
	case 0x4762: // pre H, post [4H + V]
		{
			if (g_pVirtualPanelDlg->m_dptStart.x > g_pVirtualPanelDlg->m_dptEnd.x)
			{
				nHHStart = (unsigned int)(nStartPNLH+g_pVirtualPanelDlg->m_dptEnd.x/100*(nEndPNLH-nStartPNLH));
				nHHEnd = (unsigned int)(nStartPNLH+g_pVirtualPanelDlg->m_dptStart.x/100*(nEndPNLH-nStartPNLH));
			}
			else
			{
				nHHStart = (unsigned int)(nStartPNLH+g_pVirtualPanelDlg->m_dptStart.x/100*(nEndPNLH-nStartPNLH));
				nHHEnd = (unsigned int)(nStartPNLH+g_pVirtualPanelDlg->m_dptEnd.x/100*(nEndPNLH-nStartPNLH));
			}

			if (g_pVirtualPanelDlg->m_dptStart.y > g_pVirtualPanelDlg->m_dptEnd.y)
			{
				nHVStart = (unsigned int)(nStartPNLV+g_pVirtualPanelDlg->m_dptEnd.y/100*(nEndPNLV-nStartPNLV));
				nHVEnd = (unsigned int)(nStartPNLV+g_pVirtualPanelDlg->m_dptStart.y/100*(nEndPNLV-nStartPNLV));
			}
			else
			{
				nHVStart = (unsigned int)(nStartPNLV+g_pVirtualPanelDlg->m_dptStart.y/100*(nEndPNLV-nStartPNLV));
				nHVEnd = (unsigned int)(nStartPNLV+g_pVirtualPanelDlg->m_dptEnd.y/100*(nEndPNLV-nStartPNLV));
			}

			if (nHHStart == nHHEnd) nHHEnd = nHHStart+1;
			if (nHVStart == nHVEnd) nHVEnd = nHVStart+1;

			nSlrV = nHeightADI*(bInterlace+1)*2048/(nHVEnd-nHVStart);

			if (SLR_TYPE_POST == g_pVirtualPanelDlg->GetSlrType())
			{
				nSlrH4W = nWidthADI*2048/nSlrH*2048/((nHHEnd-nHHStart)*2);
				if (nSlrH4W > 0xffff) nSlrH4W = 0xffff;
			}
			else
			{
				nSlrH = nWidthADI*2048/nSlrH4W*2048/((nHHEnd-nHHStart)*2);
				if (nSlrH > 0xffff) nSlrH = 0xffff;
			}

			g_CFrmConnect->WriteRegByAddr(reg_slr_vfactor, nSlrV&0xffff);
			g_CFrmConnect->WriteRegByAddr(reg_slr_hfactor, nSlrH&0xffff);
			g_CFrmConnect->WriteRegByAddr(reg_slr_hfactor_4w, nSlrH4W&0xffff);

			g_CFrmConnect->WriteRegByAddr(reg_dpy_hds, nHHStart);
			g_CFrmConnect->WriteRegByAddr(reg_dpy_hde, nHHEnd);
			g_CFrmConnect->WriteRegByAddr(reg_dpy_vds, nHVStart);
			g_CFrmConnect->WriteRegByAddr(reg_dpy_vde, nHVEnd);

			g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_hds, nHHStart);
			g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_hde, nHHEnd);
			g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_vds, nHVStart);
			g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_vde, nHVEnd);
		}
		break;
	case 0x0f2d: // pre [4H + V], post H
		{
			if (g_pVirtualPanelDlg->m_dptStart.x > g_pVirtualPanelDlg->m_dptEnd.x)
			{
				nHHStart = (unsigned int)(nStartPNLH+g_pVirtualPanelDlg->m_dptEnd.x/100*(nEndPNLH-nStartPNLH));
				nHHEnd = (unsigned int)(nStartPNLH+g_pVirtualPanelDlg->m_dptStart.x/100*(nEndPNLH-nStartPNLH));
			}
			else
			{
				nHHStart = (unsigned int)(nStartPNLH+g_pVirtualPanelDlg->m_dptStart.x/100*(nEndPNLH-nStartPNLH));
				nHHEnd = (unsigned int)(nStartPNLH+g_pVirtualPanelDlg->m_dptEnd.x/100*(nEndPNLH-nStartPNLH));
			}

			if (g_pVirtualPanelDlg->m_dptStart.y > g_pVirtualPanelDlg->m_dptEnd.y)
			{
				nHVStart = (unsigned int)(nStartPNLV+g_pVirtualPanelDlg->m_dptEnd.y/100*(nEndPNLV-nStartPNLV));
				nHVEnd = (unsigned int)(nStartPNLV+g_pVirtualPanelDlg->m_dptStart.y/100*(nEndPNLV-nStartPNLV));
			}
			else
			{
				nHVStart = (unsigned int)(nStartPNLV+g_pVirtualPanelDlg->m_dptStart.y/100*(nEndPNLV-nStartPNLV));
				nHVEnd = (unsigned int)(nStartPNLV+g_pVirtualPanelDlg->m_dptEnd.y/100*(nEndPNLV-nStartPNLV));
			}

			if (nHHStart == nHHEnd) nHHEnd = nHHStart+1;
			if (nHVStart == nHVEnd) nHVEnd = nHVStart+1;

			nSlrV = nHeightADI*(bInterlace+1)*2048/(nHVEnd-nHVStart);

			if (SLR_TYPE_PRE == g_pVirtualPanelDlg->GetSlrType())
			{
				nSlrH4W = nWidthADI*2048/nSlrH*2048/((nHHEnd-nHHStart)*2);
				if (nSlrH4W > 0xffff) nSlrH4W = 0xffff;
			}
			else
			{
				nSlrH = nWidthADI*2048/nSlrH4W*2048/((nHHEnd-nHHStart)*2);
				if (nSlrH > 0xffff) nSlrH = 0xffff;
			}

			g_CFrmConnect->WriteRegByAddr(reg_slr_vfactor, nSlrV&0xffff);
			g_CFrmConnect->WriteRegByAddr(reg_slr_hfactor, nSlrH&0xffff);
			g_CFrmConnect->WriteRegByAddr(reg_slr_hfactor_4w, nSlrH4W&0xffff);

			g_CFrmConnect->WriteRegByAddr(reg_dpy_hds, nHHStart);
			g_CFrmConnect->WriteRegByAddr(reg_dpy_hde, nHHEnd);
			g_CFrmConnect->WriteRegByAddr(reg_dpy_vds, nHVStart);
			g_CFrmConnect->WriteRegByAddr(reg_dpy_vde, nHVEnd);

			g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_hds, nHHStart);
			g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_hde, nHHEnd);
			g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_vds, nHVStart);
			g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_vde, nHVEnd);
		}
		break;
	case 0xcf00: // pre H / [4H + V]
	case 0xc724: // pre [4H + V] / H
	case 0x5f0f: // post H / [4H + V]
	case 0x1f67: // post [4H + V] / H
	case 0xc7e0: // pre H
	case 0xcf3c: // pre [4H + V]
	case 0x1fef: // post H
	case 0x5f7f: // post [4H + V]
		AfxMessageBox("Error!!Do not support this mode now.");
		break;
	}

	GetDebugFunc();
}

void CDebugDlgPage2::SetLowAngleSelDlgItem(int nSel)
{
	((CButton*)GetDlgItem(IDC_CHECK_DEBUG_LOW_ANGLE_SET_ENABLE))->SetCheck(m_LowAngleSet[nSel].bEnable);
	((CComboBox*)GetDlgItem(IDC_COMBO_LOW_ANGLE_LR_SEL))->SetCurSel(m_LowAngleSet[nSel].bLeftRight);
	m_cmbAngleSelFrom.SetCurSel(m_LowAngleSet[nSel].nAngleFrom);
	m_cmbAngleSelTo.SetCurSel(m_LowAngleSet[nSel].nAngleTo);
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_LOW_ANGLE_COLOR))->SetBackgroundColor(FALSE, m_LowAngleSet[nSel].crColor);

	if (g_CFrmConnect->m_bTvConnect && m_bSync)
	{
		BOOL bEnable = m_LowAngleSet[nSel].bEnable;
		BOOL bLRSel = m_LowAngleSet[nSel].bLeftRight;
		int nValueFrom = m_LowAngleSet[nSel].nAngleFrom;
		int nValueTo = m_LowAngleSet[nSel].nAngleTo;
		if (nValueFrom >= nValueTo)
			g_CFrmConnect->WriteRegByAddr(0x5840d154+nSel*4, (g_CFrmConnect->ReadRegByAddr(0x5840d154+nSel*4)&0xfffff000)+(bEnable<<11)+(bLRSel<<10)+(nLowAngleDebugIndex[nValueFrom]<<5)+nLowAngleDebugIndex[nValueTo]);
		else
			g_CFrmConnect->WriteRegByAddr(0x5840d154+nSel*4, (g_CFrmConnect->ReadRegByAddr(0x5840d154+nSel*4)&0xfffff000)+(bEnable<<11)+(bLRSel<<10)+(nLowAngleDebugIndex[nValueTo]<<5)+nLowAngleDebugIndex[nValueFrom]);


		COLORYUV yuv;
		COLORRGB rgb;
		rgb.dR = GetRValue(m_LowAngleSet[nSel].crColor);
		rgb.dG = GetGValue(m_LowAngleSet[nSel].crColor);
		rgb.dB = GetBValue(m_LowAngleSet[nSel].crColor);
		ConvertYCbCr(&rgb, &yuv, TRUE, FALSE);
		int nY = (int)(yuv.dY/16);
		int nU = (int)(yuv.dU/16);
		int nV = (int)(yuv.dV/16);
		g_CFrmConnect->WriteRegByAddr(0x5840d140+nSel*4, (g_CFrmConnect->ReadRegByAddr(0x5840d140+nSel*4)&0xfffff000)+(nY<<8)+(nU<<4)+nV);
	}
}

void CDebugDlgPage2::OnMsgfilterRicheditDebugLowAngleColor(NMHDR* pNMHDR, LRESULT* pResult) 
{
	MSGFILTER *pMsgFilter = reinterpret_cast<MSGFILTER *>(pNMHDR);
	// TODO: The control will not send this notification unless you override the
	// CDialog::OnInitDialog() function to send the EM_SETEVENTMASK message
	// to the control with either the ENM_KEYEVENTS or ENM_MOUSEEVENTS flag 
	// ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	if (pMsgFilter->wParam == MK_LBUTTON && pMsgFilter->msg == WM_LBUTTONDOWN)
	{
		CColorDialog cdlg(CC_FULLOPEN);
		if(cdlg.DoModal() == IDOK)
		{
			int nSel = m_cmbLowAngleSetSel.GetCurSel();
			if (nSel >= 0)
			{
				COLORREF crColor = cdlg.GetColor();
				COLORYUV yuv;
				COLORRGB rgb;
				rgb.dR = GetRValue(crColor);
				rgb.dG = GetGValue(crColor);
				rgb.dB = GetBValue(crColor);
				ConvertYCbCr(&rgb, &yuv, TRUE, FALSE);
				int nY = yuv.dY = (int)(yuv.dY/16);
				int nU = yuv.dU = (int)(yuv.dU/16);
				int nV = yuv.dV = (int)(yuv.dV/16);
				yuv.dY *= 16;
				yuv.dU *= 16;
				yuv.dV *= 16;
				ConvertYRGB(&yuv, &rgb, TRUE, FALSE);
				rgb.dR = rgb.dR<0?0:(rgb.dR>255?255:rgb.dR);
				rgb.dG = rgb.dG<0?0:(rgb.dG>255?255:rgb.dG);
				rgb.dB = rgb.dB<0?0:(rgb.dB>255?255:rgb.dB);
				
				m_LowAngleSet[nSel].crColor = RGB((int)rgb.dR, (int)rgb.dG, (int)rgb.dB);
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x5840d140+nSel*4, (g_CFrmConnect->ReadRegByAddr(0x5840d140+nSel*4)&0xfffff000)+(nY<<8)+(nU<<4)+nV);
				
				((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_LOW_ANGLE_COLOR))->SetBackgroundColor(FALSE, m_LowAngleSet[nSel].crColor);
			}
		}
	}
	
	*pResult = 0;
}

void CDebugDlgPage2::OnDropdownComboSlrConfig() 
{
	// TODO: Add your control notification handler code here
	// Reset the dropped width
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_SLR_CONFIG);
    int nNumEntries = pCombo->GetCount();
    int nWidth = 0;
    CString str;

    CClientDC dc(this);
    int nSave = dc.SaveDC();
    dc.SelectObject(GetFont());

    int nScrollWidth = ::GetSystemMetrics(SM_CXVSCROLL);
    for (int i = 0; i < nNumEntries; i++)
    {
        pCombo->GetLBText(i, str);
        int nLength = dc.GetTextExtent(str).cx + nScrollWidth;
        nWidth = max(nWidth, nLength);
    }
    
    // Add margin space to the calculations
    nWidth += dc.GetTextExtent("0").cx;

    dc.RestoreDC(nSave);
    pCombo->SetDroppedWidth(nWidth);
}

void CDebugDlgPage2::OnVirtualPanel() 
{
	// TODO: Add your control notification handler code here
	g_pVirtualPanelDlg->ShowWindow(!g_pVirtualPanelDlg->IsWindowVisible());
	g_pVirtualPanelDlg->EnableBorder(g_pVirtualPanelDlg->IsWindowVisible());
}

void CDebugDlgPage2::OnSetWindow() 
{
	// TODO: Add your control notification handler code here
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first!!");
		return;
	}

	UINT nChipID;
	UINT nWidthSRC = 0,nHeightSRC = 0,nWidthADI = 0,nHeightADI = 0,nWidthMMC = 0,nHeightMMC = 0;
	UINT nWidthDPY = 0,nHeightDPY = 0,nWidthPNL = 0,nHeightPNL = 0;
	UINT nStartDPYH = 0, nEndDPYH = 0, nStartDPYV = 0, nEndDPYV = 0;
	UINT nStartPNLH = 0, nEndPNLH = 0, nStartPNLV = 0, nEndPNLV = 0;
	UINT nAddr, nValue;
	UINT nColorSpaceADI,nInputSource;
	bool bInterlace;
	
	bInterlace= false;

	// Chip ID
	if( !RegReadWord(0xbe000000, &nChipID) )
	{
		AfxMessageBox("Reading Register value has error!");
		return;
	}

	// SRC
	if( RegReadWord(sta_xp_hvalid_cnt, &nWidthSRC) && RegReadWord(sta_xp_vvalid_cnt, &nHeightSRC) )
	{
		nWidthSRC&= 0xfff;
		nHeightSRC&= 0x7ff;
	}
	if( RegReadWord(sta_xp_hvalid_cnt, &nWidthSRC) && RegReadWord(sta_xp_vvalid_cnt, &nHeightSRC) )
	{
		nWidthSRC&= 0xfff;
		nHeightSRC&= 0x7ff;
	}

	// ADI
	if( !RegReadByte(reg_adix_src_sel, (byte*)&nValue) )
	{
		AfxMessageBox("Reading Register value has error!");
		return;
	}
	
	nValue&= 0x7;
	nInputSource= nValue;
	if( nValue==VIP_SOURCE_EXTS )
	{
		RegReadWord(reg_adi_exts_vid_in, &nValue);
		if( (nValue&0x100)==0 )
		{
			nColorSpaceADI= VIP_COLOR_SPACE_RGB;
		}
		else
		{
			RegReadWord(reg_adi_exts_vid601, &nValue);
			nValue = nValue>>8;
			nColorSpaceADI= (nValue&0x2) ? VIP_COLOR_SPACE_YUV422 : VIP_COLOR_SPACE_YUV444;
		}
	}
	else if( nValue==VIP_SOURCE_MPEG )
	{
		nColorSpaceADI= VIP_COLOR_SPACE_YUV422;
	}
	else if( nValue==VIP_SOURCE_CVD2 )
	{
		RegReadWord(reg_adi_cvd2_vid601, &nValue);
		nColorSpaceADI= (nValue&0x4) ? VIP_COLOR_SPACE_YUV422 : VIP_COLOR_SPACE_YUV444;
	}
	else if( nValue==VIP_SOURCE_HDMI )
	{
		RegReadWord(reg_adi_hdmi_vid_in, &nValue);	
		nValue = nValue>>24;
		if( (nValue&0x1)==0 )
		{
			nColorSpaceADI= VIP_COLOR_SPACE_RGB;
		}
		else
		{
			RegReadWord(reg_adi_hdmi_vid601, &nValue);
			nValue = nValue>>24;
			nColorSpaceADI= (nValue&0x2) ? VIP_COLOR_SPACE_YUV422 : VIP_COLOR_SPACE_YUV444;
		}
	}
	else if( nValue==VIP_SOURCE_PATN )
	{
		nColorSpaceADI= VIP_COLOR_SPACE_RGB;
	}	
	else
	{
		AfxMessageBox("Wrong vip source!");
		return;
	}

	if( RegReadWord(reg_adix_che, &nWidthADI) && RegReadWord(reg_adix_chs, &nValue) )
	{
		nWidthADI&= 0xfff;
		nWidthADI-= nValue&0xfff;
		if (nColorSpaceADI == 2) nWidthSRC+= nValue&0xfff;
	}
	if( RegReadWord(reg_adix_cve, &nHeightADI) && RegReadWord(reg_adix_cvs, &nValue) )
	{
		nHeightADI&= 0x7ff;
		nHeightADI-= nValue&0x7ff;
	}

	if( RegReadWord(reg_vdi_6000, &nValue) )
	{
		bInterlace= (nValue & 0x8)?TRUE:FALSE;
		nAddr= Reg_adi_sch_top;
		if( RegReadWord(nAddr, &nValue) )
		{
			if( bInterlace==false )
				nValue|= 0x100;
			else
				nValue&= ~0x100;
			RegWriteWord(nAddr, &nValue);
		}
	}

	// DPY
	if( RegReadWord(reg_dpy_hde, &nWidthDPY) && RegReadWord(reg_dpy_hds, &nValue) )
	{
		nWidthDPY&= 0x7ff;
		nEndDPYH = nWidthDPY;
		nStartDPYH = nValue&0x1ff;
		nWidthDPY-= nValue&0x1ff;
		nWidthDPY<<= 1;
	}	
	
	if( RegReadWord(reg_dpy_vde, &nHeightDPY) && RegReadWord(reg_dpy_vds, &nValue) )
	{
		nHeightDPY&= 0x7ff;
		nEndDPYV = nHeightDPY;
		nStartDPYV = nValue&0x1ff;
		nHeightDPY-= nValue&0x1ff;
	}
	if( RegReadWord(reg_pnl_hde, &nWidthPNL) && RegReadWord(reg_pnl_hds, &nValue) )
	{
		nWidthPNL&= 0xffff;
		nEndPNLH = nWidthPNL;
		nStartPNLH = nValue&0xffff;
		nWidthPNL-= nValue&0xffff;
		//nWidthPNL<<= 1;
	}	
	
	if( RegReadWord(reg_pnl_vde, &nHeightPNL) && RegReadWord(reg_pnl_vds, &nValue) )
	{
		nHeightPNL&= 0xffff;
		nEndPNLV = nHeightPNL;
		nStartPNLV = nValue&0xffff;
		nHeightPNL-= nValue&0xffff;
	}
	
	// MMC
	UINT nGfxVdiAddr= 0;
	if( !RegReadWord(reg_gfx_vdi_addr, &nGfxVdiAddr) )
	{
		AfxMessageBox("Reading Register value has error!");
		return;
	}
	nGfxVdiAddr&= 0xff;
	
	if( nGfxVdiAddr==0 )
	{
		RegReadWord(reg_gfx_line, &nHeightMMC);
		RegReadByte(reg_gfx_y_size, (byte*)&nWidthMMC);
	}
	else
	{
		//RegReadWord(reg_vdi_line, &nHeightMMC);
		RegReadWord(reg_picx_line, &nHeightMMC);
		RegReadByte(reg_vdi_y_size, (byte*)&nWidthMMC);
	}
	
	nWidthMMC= nWidthADI>nWidthDPY ? nWidthDPY : nWidthADI;
	if (nGfxVdiAddr&&bInterlace) nHeightMMC <<= 1;
	nHeightMMC= nHeightADI>nHeightDPY ? nHeightDPY : nHeightADI;

	// SLR
	BOOL bAddOffset = FALSE;
	UINT nSlrConfig;
	UINT nSlrH, nSlrV, nSlrH4W;
	double dSlrH, dSlrV, dSlrH4W;
	nSlrConfig = g_CFrmConnect->ReadRegByAddr(reg_slr_config)&0xffff;
	nSlrH = g_CFrmConnect->ReadRegByAddr(reg_slr_hfactor)&0xffff;
	nSlrV = g_CFrmConnect->ReadRegByAddr(reg_slr_vfactor)&0xffff;
	nSlrH4W = g_CFrmConnect->ReadRegByAddr(reg_slr_hfactor_4w)&0xffff;
	dSlrH = (double)nSlrH/2048;
	dSlrV = (double)nSlrV/2048;
	dSlrH4W = (double)nSlrH4W/2048;
	if ((nWidthADI-nWidthDPY*dSlrH4W*dSlrH+1) > 7 && (nWidthADI-nWidthDPY*dSlrH4W*dSlrH+1) < 9)
	{
		nWidthADI -= 8;
		if (nWidthADI == nWidthMMC-8)
		{
			nWidthMMC -= 8;
			bAddOffset = TRUE;
		}
	}

	UINT nHStart, nHEnd, nVStart, nVEnd;
	switch(nSlrConfig)
	{
	case 0xdffc: // No scaling
		nHStart = ((nStartPNLH+nEndPNLH)-nWidthADI/2)/2;
		nHEnd = ((nStartPNLH+nEndPNLH)+nWidthADI-nWidthADI/2)/2;
		nVStart = ((nStartPNLV+nEndPNLV)/2-nHeightADI/2);
		nVEnd = ((nStartPNLV+nEndPNLV)/2+nHeightADI-nHeightADI/2);

		g_CFrmConnect->WriteRegByAddr(reg_dpy_hds, nHStart);
		g_CFrmConnect->WriteRegByAddr(reg_dpy_hde, nHEnd);
		g_CFrmConnect->WriteRegByAddr(reg_dpy_vds, nVStart);
		g_CFrmConnect->WriteRegByAddr(reg_dpy_vde, nVEnd);

		g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_hds, nHStart);
		g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_hde, nHEnd);
		g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_vds, nVStart);
		g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_vde, nVEnd);
		break;
	case 0x4762: // pre H, post [4H + V]
	case 0x0f2d: // pre [4H + V], post H
		{
			UINT nWidth, nHeight;

			nHeight = nHeightADI*(bInterlace+1)*2048/nSlrV;
			nVStart = (nStartPNLV+nEndPNLV)/2-nHeight/2;
			nVEnd = nVStart+nHeight;

			nWidth = nWidthADI*2048/nSlrH*2048/nSlrH4W;
			nHStart = (nStartPNLH+nEndPNLH)/2-nWidth/4;
			nHEnd = nHStart+nWidth/2;

			g_CFrmConnect->WriteRegByAddr(reg_dpy_hds, nHStart);
			g_CFrmConnect->WriteRegByAddr(reg_dpy_hde, nHEnd);
			g_CFrmConnect->WriteRegByAddr(reg_dpy_vds, nVStart);
			g_CFrmConnect->WriteRegByAddr(reg_dpy_vde, nVEnd);

			g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_hds, nHStart);
			g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_hde, nHEnd);
			g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_vds, nVStart);
			g_CFrmConnect->WriteRegByAddr(reg_slr_fetch_vde, nVEnd);
		}
		break;
	case 0xcf00: // pre H / [4H + V]
	case 0xc724: // pre [4H + V] / H
	case 0x5f0f: // post H / [4H + V]
	case 0x1f67: // post [4H + V] / H
	case 0xc7e0: // pre H
	case 0xcf3c: // pre [4H + V]
	case 0x1fef: // post H
	case 0x5f7f: // post [4H + V]
		AfxMessageBox("Error!!Do not support this mode now.");
		break;
	}
}

void CDebugDlgPage2::GetDebugFunc()
{
	
	char szText[MAX_PATH];
	UINT nValue;
	// SLR
	UINT nSlrConfig;
	UINT nSlrH, nSlrV, nSlrH4W;
	nSlrConfig = g_CFrmConnect->ReadRegByAddr(reg_slr_config)&0xffff;
	nSlrH = g_CFrmConnect->ReadRegByAddr(reg_slr_hfactor)&0xffff;
	nSlrV = g_CFrmConnect->ReadRegByAddr(reg_slr_vfactor)&0xffff;
	nSlrH4W = g_CFrmConnect->ReadRegByAddr(reg_slr_hfactor_4w)&0xffff;

	switch(nSlrConfig)
	{
	case 0xdffc: // No scaling
		((CComboBox*)GetDlgItem(IDC_COMBO_SLR_CONFIG))->SetCurSel(0);
		break;
	case 0x4762: // pre H, post [4H + V]
		((CComboBox*)GetDlgItem(IDC_COMBO_SLR_CONFIG))->SetCurSel(1);
		break;
	case 0x0f2d: // pre [4H + V], post H
		((CComboBox*)GetDlgItem(IDC_COMBO_SLR_CONFIG))->SetCurSel(2);
		break;
	case 0xcf00: // pre H / [4H + V]
		((CComboBox*)GetDlgItem(IDC_COMBO_SLR_CONFIG))->SetCurSel(3);
		break;
	case 0xc724: // pre [4H + V] / H
		((CComboBox*)GetDlgItem(IDC_COMBO_SLR_CONFIG))->SetCurSel(4);
		break;
	case 0x5f0f: // post H / [4H + V]
		((CComboBox*)GetDlgItem(IDC_COMBO_SLR_CONFIG))->SetCurSel(5);
		break;
	case 0x1f67: // post [4H + V] / H
		((CComboBox*)GetDlgItem(IDC_COMBO_SLR_CONFIG))->SetCurSel(6);
		break;
	case 0xc7e0: // pre H
		((CComboBox*)GetDlgItem(IDC_COMBO_SLR_CONFIG))->SetCurSel(7);
		break;
	case 0xcf3c: // pre [4H + V]
		((CComboBox*)GetDlgItem(IDC_COMBO_SLR_CONFIG))->SetCurSel(8);
		break;
	case 0x1fef: // post H
		((CComboBox*)GetDlgItem(IDC_COMBO_SLR_CONFIG))->SetCurSel(9);
		break;
	case 0x5f7f: // post [4H + V]
		((CComboBox*)GetDlgItem(IDC_COMBO_SLR_CONFIG))->SetCurSel(10);
		break;
	}
	sprintf(szText, "0x%x", nSlrH);
	SetDlgItemText(IDC_EDIT_SLR_H, szText);
	sprintf(szText, "0x%x", nSlrV);
	SetDlgItemText(IDC_EDIT_SLR_V, szText);
	sprintf(szText, "0x%x", nSlrH4W);
	SetDlgItemText(IDC_EDIT_SLR_4H, szText);

	// Region Color
	BOOL nRgnEn[7];
	if( RegReadWord(0x5840c6a3, &nValue))
	{
		nRgnEn[0] = nValue&0x1;
		nRgnEn[1] = (nValue>>8)&0x1;
		nRgnEn[2] = (nValue>>16)&0x1;
		nRgnEn[3] = (nValue>>24)&0x1;
	}
	if( RegReadWord(0x5840c6a7, &nValue))
	{
		nRgnEn[4] = nValue&0x1;
		nRgnEn[5] = (nValue>>8)&0x1;
	}
	if( RegReadByte(0x5840c6ac, (byte*)&nValue))
	{
		nRgnEn[6] = nValue&0x1;
	}

	((CButton*)GetDlgItem(IDC_CHECK_RG0))->SetCheck(nRgnEn[0]);
	((CButton*)GetDlgItem(IDC_CHECK_RG1))->SetCheck(nRgnEn[1]);
	((CButton*)GetDlgItem(IDC_CHECK_RG2))->SetCheck(nRgnEn[2]);
	((CButton*)GetDlgItem(IDC_CHECK_RG3))->SetCheck(nRgnEn[3]);
	((CButton*)GetDlgItem(IDC_CHECK_RG4))->SetCheck(nRgnEn[4]);
	((CButton*)GetDlgItem(IDC_CHECK_RG5))->SetCheck(nRgnEn[5]);
	((CButton*)GetDlgItem(IDC_CHECK_FL))->SetCheck(nRgnEn[6]);

	// Deinterlace
	BOOL bMAD = FALSE, bLowAngle = FALSE, bMPEGFilm = FALSE;
	BOOL bMeshAll = FALSE, bBobAll = FALSE, bDebugVdi = FALSE, bMeshFilter = FALSE;
	BOOL bMBWSlr = FALSE, bMBWVdi = FALSE;
	UINT nPullDownTh = 0;

	nValue = g_CFrmConnect->ReadRegByAddr(reg_vdi_mode);
	bMAD = (nValue>>3)&0x1;
	bLowAngle = (nValue>>4)&0x1;
	bMPEGFilm = ((nValue>>5)&0x3 == 3)?TRUE:FALSE;
	bMeshAll = g_CFrmConnect->ReadRegByAddr(reg_slr_mesh_all)&0x1;
	bBobAll = g_CFrmConnect->ReadRegByAddr(reg_slr_bob_all)&0x1;
	bMeshFilter = g_CFrmConnect->ReadRegByAddr(reg_slr_mesh_filter_en)&0x1;
	nPullDownTh = g_CFrmConnect->ReadRegByAddr(reg_vdi_mad_pixel32_thd)&0x3ff;
	if (m_bDoInit) m_nPullDownTh = nPullDownTh;
	bDebugVdi = ((g_CFrmConnect->ReadRegByAddr(0x5840d0b8)&0xff) == 9)?TRUE:FALSE;
	BOOL bDebugMBW = ((g_CFrmConnect->ReadRegByAddr(0x5840d0b8)&0xff) == 5)?TRUE:FALSE;
	BOOL bDebugMBWTPW = ((g_CFrmConnect->ReadRegByAddr(0x5840d0b8)&0xff) == 2)?TRUE:FALSE;
	BOOL bDebugLowAngle = ((g_CFrmConnect->ReadRegByAddr(0x5840d0b8)&0xff) == 7)?TRUE:FALSE;
	bMBWVdi = (g_CFrmConnect->ReadRegByAddr(0x58406070)>>4)&0x1;
	bMBWSlr = g_CFrmConnect->ReadRegByAddr(0x5840d0bc)&0x1;
	
	((CComboBox*)GetDlgItem(IDC_COMBO_VDI_MODE))->SetCurSel(nValue&0x7);
	((CButton*)GetDlgItem(IDC_CHECK_MAD))->SetCheck(bMAD);
	((CButton*)GetDlgItem(IDC_CHECK_LOW_ANGLE))->SetCheck(bLowAngle);
	((CButton*)GetDlgItem(IDC_CHECK_MPEG))->SetCheck(bMPEGFilm);
	((CButton*)GetDlgItem(IDC_CHECK_MESH_ALL))->SetCheck(bMeshAll);
	((CButton*)GetDlgItem(IDC_CHECK_BOB_ALL))->SetCheck(bBobAll);
	((CButton*)GetDlgItem(IDC_CHECK_MESH_F))->SetCheck(bMeshFilter);
	((CButton*)GetDlgItem(IDC_CHECK_PULL_DOWN))->SetCheck(nPullDownTh>0?FALSE:TRUE);
	((CButton*)GetDlgItem(IDC_CHECK_DEBUG_VDI))->SetCheck(bDebugVdi);
	((CButton*)GetDlgItem(IDC_CHECK_MBW_VDI))->SetCheck(bMBWVdi);
	((CButton*)GetDlgItem(IDC_CHECK_MBW_SLR))->SetCheck(bMBWSlr);
	((CButton*)GetDlgItem(IDC_CHECK_DEBUG_MBW))->SetCheck(bDebugMBW);
	((CButton*)GetDlgItem(IDC_CHECK_DEBUG_MBW_TPW))->SetCheck(bDebugMBWTPW);
	((CButton*)GetDlgItem(IDC_CHECK_DEBUG_LOW_ANGLE))->SetCheck(bDebugLowAngle);
	//((CButton*)GetDlgItem(IDC_CHECK_DEBUG_GME))->EnableWindow(FALSE);
	((CButton*)GetDlgItem(IDC_CHECK_DEBUG_HME_REG))->EnableWindow(FALSE);
	((CButton*)GetDlgItem(IDC_CHECK_DEBUG_HME_GMV))->EnableWindow(FALSE);
	
	// Low Angle Debug
	int i;
	for (i = 0; i < 5; i++)
	{
		nValue = g_CFrmConnect->ReadRegByAddr(0x5840d154+i*4);

		m_LowAngleSet[i].bEnable = (nValue&0x800)?TRUE:FALSE;
		m_LowAngleSet[i].bLeftRight = (nValue&0x400)?TRUE:FALSE;
		m_LowAngleSet[i].nAngleFrom = (nValue&0x3e0)>>5;
		m_LowAngleSet[i].nAngleTo = (nValue&0x1f);

		nValue = g_CFrmConnect->ReadRegByAddr(0x5840d140+i*4);
		COLORYUV yuv;
		COLORRGB rgb;
		yuv.dY = (nValue&0xf00)>>4;
		yuv.dU = (nValue&0xf0);
		yuv.dV = (nValue&0xf)<<4;
		ConvertYRGB(&yuv, &rgb, TRUE, FALSE);
		rgb.dR = rgb.dR<0?0:(rgb.dR>255?255:rgb.dR);
		rgb.dG = rgb.dG<0?0:(rgb.dG>255?255:rgb.dG);
		rgb.dB = rgb.dB<0?0:(rgb.dB>255?255:rgb.dB);
		m_LowAngleSet[i].crColor = RGB((int)rgb.dR, (int)rgb.dG, (int)rgb.dB);
		
	}
	int nSel = m_cmbLowAngleSetSel.GetCurSel();
	if (nSel < 0)
	{
		nSel = 0;
		m_cmbLowAngleSetSel.SetCurSel(nValue);
	}

	nValue = g_CFrmConnect->ReadRegByAddr(0x5840d05a)&0x1;
	((CButton*)GetDlgItem(IDC_CHECK_LOW_ANGLE_ALL))->SetCheck(nValue);
	((CButton*)GetDlgItem(IDC_CHECK_DEBUG_LOW_ANGLE_SET_ENABLE))->SetCheck(m_LowAngleSet[nSel].bEnable);
	((CComboBox*)GetDlgItem(IDC_COMBO_LOW_ANGLE_LR_SEL))->SetCurSel(m_LowAngleSet[nSel].bLeftRight);
	m_cmbAngleSelFrom.SetCurSel(m_LowAngleSet[nSel].nAngleFrom);
	m_cmbAngleSelTo.SetCurSel(m_LowAngleSet[nSel].nAngleTo);
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_LOW_ANGLE_COLOR))->SetBackgroundColor(FALSE, m_LowAngleSet[nSel].crColor);
	
	if(g_CFrmConnect->ReadByteByAddr(0x5840dc80)==1)
	{
		((CButton*)GetDlgItem(IDC_CHECK_GME))->SetCheck(g_CFrmConnect->ReadByteByAddr(0x5840dc80));
	}
	else
	{
		((CButton*)GetDlgItem(IDC_CHECK_GME))->SetCheck(FALSE);
	}

	if(g_CFrmConnect->ReadByteByAddr(0x5840dc81)==1)
	{
		((CButton*)GetDlgItem(IDC_CHECK_DEBUG_GME))->SetCheck(g_CFrmConnect->ReadByteByAddr(0x5840dc80));
	}
	else
	{
		((CButton*)GetDlgItem(IDC_CHECK_DEBUG_GME))->SetCheck(FALSE);
	}

	if((g_CFrmConnect->ReadByteByAddr(0x5840d602)==1)&&
		(g_CFrmConnect->ReadByteByAddr(0x58406590)==3))
	{
		((CButton*)GetDlgItem(IDC_CHECK_HME))->SetCheck(TRUE);
	}
	else
	{
		((CButton*)GetDlgItem(IDC_CHECK_HME))->SetCheck(FALSE);
	}

	m_bDoInit = FALSE;
}

void CDebugDlgPage2::SetInitValue(BOOL DoInit, BOOL Inited)
{
	m_bDoInit = DoInit;
	m_bInited = Inited;
}

void CDebugDlgPage2::SetSync(BOOL sync)
{
	m_bSync = sync;
}

void CALLBACK CDebugDlgPage2::GetDataCall(CWnd* pParentWnd)
{
	CDebugDlgPage2* pThis = (CDebugDlgPage2*)pParentWnd;
	pThis->SetWindow();
}

void CDebugDlgPage2::OnDestroy() 
{
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
	UpdateData(TRUE);
	if (::IsWindow(g_pVirtualPanelDlg->m_hWnd)) g_pVirtualPanelDlg->ShowWindow(SW_HIDE);
}
