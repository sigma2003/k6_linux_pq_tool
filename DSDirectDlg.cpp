/*
*SPDX-FileContributor:  DSDirect selection implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "DSSharpnessDlg.h"
#include "DSDirectDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CDSSharpnessDlg *g_pDSSharpness;
/////////////////////////////////////////////////////////////////////////////
// CDSDirectDlg dialog


CDSDirectDlg::CDSDirectDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDSDirectDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDSDirectDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CDSDirectDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDSDirectDlg)
	DDX_Control(pDX, IDC_COMBO_SD_HV_SEL, m_cmbSDHVSel);
	DDX_Control(pDX, IDC_COMBO_MD_HV_SEL, m_cmbMDHVSel);
	DDX_Control(pDX, IDC_COMBO_HD_HV_SEL, m_cmbHDHVSel);
	DDX_Control(pDX, IDC_COMBO_HD_SEL, m_cmbHDSel);
	DDX_Control(pDX, IDC_COMBO_MD_SEL, m_cmbMDSel);
	DDX_Control(pDX, IDC_COMBO_SD_SEL, m_cmbSDSel);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDSDirectDlg, CDialog)
	//{{AFX_MSG_MAP(CDSDirectDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDSDirectDlg message handlers

BOOL CDSDirectDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	DSSHRP_DATA *pDSSharpData = &g_pDSSharpness->m_dsshrpData[g_pDSSharpness->m_nDSSharpSrcIdxSel];

	m_cmbSDSel.SetCurSel(pDSSharpData->nDSDirectSel[SD_SEL]);
	m_cmbMDSel.SetCurSel(pDSSharpData->nDSDirectSel[MD_SEL]);
	m_cmbHDSel.SetCurSel(pDSSharpData->nDSDirectSel[HD_SEL]);

	m_cmbSDHVSel.SetCurSel(pDSSharpData->nDSHVDirectSel[SD_SEL]);
	m_cmbMDHVSel.SetCurSel(pDSSharpData->nDSHVDirectSel[MD_SEL]);
	m_cmbHDHVSel.SetCurSel(pDSSharpData->nDSHVDirectSel[HD_SEL]);
	
	m_cmbSDHVSel.EnableWindow((pDSSharpData->nDSDirectSel[SD_SEL] == 1));
	m_cmbMDHVSel.EnableWindow((pDSSharpData->nDSDirectSel[MD_SEL] == 1));
	m_cmbHDHVSel.EnableWindow((pDSSharpData->nDSDirectSel[HD_SEL] == 1));

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CDSDirectDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	int *pnDSDirectSel = g_pDSSharpness->m_dsshrpData[g_pDSSharpness->m_nDSSharpSrcIdxSel].nDSDirectSel;
	int *pnDSHVDirectSel = g_pDSSharpness->m_dsshrpData[g_pDSSharpness->m_nDSSharpSrcIdxSel].nDSHVDirectSel;
	
	switch (wNotify)
	{
		case CBN_SELCHANGE:
			if (nCtrlID == IDC_COMBO_SD_SEL)
			{
				pnDSDirectSel[SD_SEL] = m_cmbSDSel.GetCurSel();
				m_cmbSDHVSel.EnableWindow(pnDSDirectSel[SD_SEL] == 1);
			}
			else if (nCtrlID == IDC_COMBO_MD_SEL)
			{
				pnDSDirectSel[MD_SEL] = m_cmbMDSel.GetCurSel();
				m_cmbMDHVSel.EnableWindow(pnDSDirectSel[MD_SEL] == 1);
			}
			else if (nCtrlID == IDC_COMBO_HD_SEL)
			{
				pnDSDirectSel[HD_SEL] = m_cmbHDSel.GetCurSel();
				m_cmbHDHVSel.EnableWindow(pnDSDirectSel[HD_SEL] == 1);
			}
			else if (nCtrlID == IDC_COMBO_SD_HV_SEL)
			{
				pnDSHVDirectSel[SD_SEL] = m_cmbSDHVSel.GetCurSel();
			}
			else if (nCtrlID == IDC_COMBO_MD_HV_SEL)
			{
				pnDSHVDirectSel[MD_SEL] = m_cmbMDHVSel.GetCurSel();
			}
			else if (nCtrlID == IDC_COMBO_HD_HV_SEL)
			{
				pnDSHVDirectSel[HD_SEL] = m_cmbHDHVSel.GetCurSel();
				
			}
			//if (Connect && g_pDSSharpness->m_bSync) g_pDSSharpness->SetValue();
			break;
	}
	return CDialog::OnCommand(wParam, lParam);
}
