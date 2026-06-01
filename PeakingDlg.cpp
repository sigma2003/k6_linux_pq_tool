/*
*SPDX-FileContributor:  PEAKING implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "PeakingDlg.h"
#include "SLRSharpnessDlg.h"
#include "SharpnessDlg.h"
#include "DSSharpnessDlg.h"
#include "RegDefine.h"
#include "PreDCTI.h"
#include "PostDCTI.h"
#include "PreDLTI.h"
#include "PostDLTI.h"
#include "Post2DSharpness.h"
#include "PEAK_LTI.h"
#include "PEAK_LTI_CB.h"
#include "PEAK_LTI_CR.h"
#include "ProgressDlg.h"
#include "HSharpnessDlg.h"
#include "DPYTopSharpnessDlg.h"

extern CSLRSharpnessDlg *g_pSLRSharpness;
extern CSharpnessDlg *g_pSharpness;
extern CDSSharpnessDlg *g_pDSSharpness;
extern CFrmConnect *g_CFrmConnect;
extern PREDCTI *gPreDCTI;
extern PREDLTI *gPreDLTI;
extern POSTDCTI *gPostDCTI;
extern POSTDLTI *gPostDLTI;
extern POST2DSHARPNESS *gPost2DSharp;
extern PEAK_LTI *gPeakLTI;
extern PEAK_LTI_CB *gPeakLTICb;
extern PEAK_LTI_CR *gPeakLTICr;
extern CHSharpnessDlg *g_pHSharpness;
extern CDPYTopSharpnessDlg *gDpyTop;

#pragma comment(lib,"msimg32.lib")

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif








static int st_nFilter_y_h1[] = { 8, 5, 1, -2,	 -6, -9, -8, -11,5 };
static int st_nFilter_y_h2[] = { 2, 4, 7, 16, 12, 7, 1, 2 ,4 };
static int st_nFilter_y_h3[] = { 0, 3, 2, -2, 2, 6, 6, 7 ,4 };
static int st_nFilter_y_h4[] = { 0, 1, 1, -2, -2, 0, 3, 4 ,4 };
static int st_nFilter_y_h5[] = { 0, 0, 0, 0, 0, 0, 0, 0,0 };
static int st_nFilter_y_h6[] = { 0, 0, 0, 0, 0, 0, 0, 0 ,0 };
static int st_nFilter_y_h7[] = { 0, 0, 0, 0, 0, 0, 0, 0,0 };
static int st_nFilter_y_h8[] = { 0, 0, 0, 0, 0, 0, 0, 0 ,0};
static int st_nFilter_y_h9[] = { 0, 0, 0, 0, 0, 0, 0, 0 ,0};
static int st_nFilter_y_h10[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0};
static int st_nFilter_y_h11[] = { 0, 0, 0, 0, 0, 0, 0, 0 ,0};
static int st_nFilter_y_h12[] = { 0, 0, 0, 0, 0, 0, 0, 0 ,0};
CPeakingDlg *g_pPeaking;
/////////////////////////////////////////////////////////////////////////////
// CPeakingDlg dialog


CPeakingDlg::CPeakingDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPeakingDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CPeakingDlg)
	//}}AFX_DATA_INIT
	g_pPeaking = (CPeakingDlg *)this;

	m_nRes = RES_SD;
	m_nPanelRes = 1920;
	m_bSync = FALSE;
	m_bAutoSet = TRUE;
	m_bCheckSrcMatch = FALSE;
	m_nResSel = RES_SD;
	memset(m_bAlphaEnable, 0, sizeof(BOOL)*MAP_SRCINDEX_MAX_NUM*8*4);
	memset(m_dAlpha, 0, sizeof(double)*MAP_SRCINDEX_MAX_NUM*8*4);
#ifdef K6
	nDataSize = sizeof(PEAKING_K6);
#else
	nDataSize = sizeof(PEAKING);
#endif // K6

	InitialValue();
	
	int i;
	for (i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
	{
		m_nFilter[0][i] = 7;
		m_nFilter[1][i] = 3;
		m_nFilter[2][i] = 2;
		
		m_pk[0][i].nH1 = st_nFilter_y_h1[7];
		m_pk[0][i].nH2 = st_nFilter_y_h2[7];
		m_pk[0][i].nH3 = st_nFilter_y_h3[7];
		m_pk[0][i].nH4 = st_nFilter_y_h4[7];
		m_pk[0][i].nH5 = st_nFilter_y_h5[7];
		m_pk[0][i].nH6 = st_nFilter_y_h6[7];


		
		m_pk[1][i].nH1 = st_nFilter_y_h1[3];
		m_pk[1][i].nH2 = st_nFilter_y_h2[3];
		m_pk[1][i].nH3 = st_nFilter_y_h3[3];
		m_pk[1][i].nH4 = st_nFilter_y_h4[3];
		m_pk[1][i].nH5 = st_nFilter_y_h5[3];
		m_pk[1][i].nH6 = st_nFilter_y_h6[3];


		
		m_pk[2][i].nH1 = st_nFilter_y_h1[2];
		m_pk[2][i].nH2 = st_nFilter_y_h2[2];
		m_pk[2][i].nH3 = st_nFilter_y_h3[2];
		m_pk[2][i].nH4 = st_nFilter_y_h4[2];
		m_pk[2][i].nH5 = st_nFilter_y_h5[2];
		m_pk[2][i].nH6 = st_nFilter_y_h6[2];
		


		m_pk[3][i].nH1 = 0;
		m_pk[3][i].nH2 = 0;
		m_pk[3][i].nH3 = 0;
		m_pk[3][i].nH4 = 0;
		m_pk[3][i].nH5 = 0;
		m_pk[3][i].nH6 = 0;
#ifdef K6
		m_pk[0][i].nH7 = st_nFilter_y_h1[7];
		m_pk[0][i].nH8 = st_nFilter_y_h2[7];
		m_pk[0][i].nH9 = st_nFilter_y_h3[7];
		m_pk[0][i].nH10 = st_nFilter_y_h4[7];
		m_pk[0][i].nH11 = st_nFilter_y_h5[7];
		m_pk[0][i].nH12 = st_nFilter_y_h6[7];

		m_pk[1][i].nH7 = st_nFilter_y_h1[7];
		m_pk[1][i].nH8 = st_nFilter_y_h2[7];
		m_pk[1][i].nH9 = st_nFilter_y_h3[7];
		m_pk[1][i].nH10 = st_nFilter_y_h4[7];
		m_pk[1][i].nH11 = st_nFilter_y_h5[7];
		m_pk[1][i].nH12 = st_nFilter_y_h6[7];

		m_pk[2][i].nH7 = st_nFilter_y_h1[7];
		m_pk[2][i].nH8 = st_nFilter_y_h2[7];
		m_pk[2][i].nH9 = st_nFilter_y_h3[7];
		m_pk[2][i].nH10 = st_nFilter_y_h4[7];
		m_pk[2][i].nH11 = st_nFilter_y_h5[7];
		m_pk[2][i].nH12 = st_nFilter_y_h6[7];

		m_pk[3][i].nH7 = 0;
		m_pk[3][i].nH8 = 0;
		m_pk[3][i].nH9 = 0;
		m_pk[3][i].nH10 = 0;
		m_pk[3][i].nH11 = 0;
		m_pk[3][i].nH12 = 0;

		m_pk[0][i].nSpareH1 = -195;
		m_pk[0][i].nSpareH2 = 387;
		m_pk[0][i].nSpareH3 = 373;
		m_pk[0][i].nSpareH4 = 328;
		m_pk[0][i].nSpareH5 = -210;
		m_pk[0][i].nSpareH6 = 315;
		m_pk[1][i].nSpareH1 = -195;

		m_pk[1][i].nSpareH2 = 387;
		m_pk[1][i].nSpareH3 = 373;
		m_pk[1][i].nSpareH4 = 328;
		m_pk[1][i].nSpareH5 = -210;
		m_pk[1][i].nSpareH6 = 315;

		m_pk[2][i].nSpareH1 = -195;
		m_pk[2][i].nSpareH2 = 387;
		m_pk[2][i].nSpareH3 = 373;
		m_pk[2][i].nSpareH4 = 328;
		m_pk[2][i].nSpareH5 = -210;
		m_pk[2][i].nSpareH6 = 315;

		m_pk[3][i].nSpareH1 = -195;
		m_pk[3][i].nSpareH2 = 387;
		m_pk[3][i].nSpareH3 = 373;
		m_pk[3][i].nSpareH4 = 328;
		m_pk[3][i].nSpareH5 = -210;
		m_pk[3][i].nSpareH6 = 315;


		m_pk[0][i].two_filter = 0;
		m_pk[0][i].shoot_ctrl_mode = 0;
		m_pk[0][i].two_coeff_th = 0;


		m_pk[1][i].two_filter = 0;
		m_pk[1][i].shoot_ctrl_mode = 0;
		m_pk[1][i].two_coeff_th = 0;


		m_pk[2][i].two_filter = 0;
		m_pk[2][i].shoot_ctrl_mode = 0;
		m_pk[2][i].two_coeff_th = 0;

		m_pk[3][i].two_filter = 0;
        m_pk[3][i].shoot_ctrl_mode = 0;
        m_pk[3][i].two_coeff_th = 0;

#endif
	}

	memcpy(&m_pkCur, &m_pk[0][0], nDataSize);
	memset(&m_pkCustom, 0, nDataSize);
	InitialMapSrcIndex(m_bySrcIndex);
	m_nPeakingSrcSel = MAP_SRC_DTV_SD;
	m_nPeakingSrcIdxSel = m_bySrcIndex[m_nPeakingSrcSel];
}


void CPeakingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPeakingDlg)
	DDX_Control(pDX, IDC_CHECK_P_F_10, m_ctrlCheckFilter10);
	DDX_Control(pDX, IDC_CHECK_P_F_20, m_ctrlCheckFilter20);
	DDX_Control(pDX, IDC_CHECK_P_F_30, m_ctrlCheckFilter30);
	DDX_Control(pDX, IDC_CHECK_P_F_40, m_ctrlCheckFilter40);
	DDX_Control(pDX, IDC_CHECK_P_F_50, m_ctrlCheckFilter50);
	DDX_Control(pDX, IDC_CHECK_P_F_60, m_ctrlCheckFilter60);
	DDX_Control(pDX, IDC_CHECK_P_F_70, m_ctrlCheckFilter70);
	DDX_Control(pDX, IDC_CHECK_P_F_80, m_ctrlCheckFilter80);
	DDX_Control(pDX, IDC_RADIO_P_F_10, m_ctrlRadioFilter10);
	DDX_Control(pDX, IDC_RADIO_P_F_20, m_ctrlRadioFilter20);
	DDX_Control(pDX, IDC_RADIO_P_F_30, m_ctrlRadioFilter30);
	DDX_Control(pDX, IDC_RADIO_P_F_40, m_ctrlRadioFilter40);
	DDX_Control(pDX, IDC_RADIO_P_F_50, m_ctrlRadioFilter50);
	DDX_Control(pDX, IDC_RADIO_P_F_60, m_ctrlRadioFilter60);
	DDX_Control(pDX, IDC_RADIO_P_F_70, m_ctrlRadioFilter70);
	DDX_Control(pDX, IDC_RADIO_P_F_80, m_ctrlRadioFilter80);
	DDX_Control(pDX, IDC_RADIO_P_F_90, m_ctrlRadioFilter90);
	DDX_Control(pDX, IDC_EDIT_F_10, m_ctrlEditFilter10);
	DDX_Control(pDX, IDC_EDIT_F_20, m_ctrlEditFilter20);
	DDX_Control(pDX, IDC_EDIT_F_30, m_ctrlEditFilter30);
	DDX_Control(pDX, IDC_EDIT_F_40, m_ctrlEditFilter40);
	DDX_Control(pDX, IDC_EDIT_F_50, m_ctrlEditFilter50);
	DDX_Control(pDX, IDC_EDIT_F_60, m_ctrlEditFilter60);
	DDX_Control(pDX, IDC_EDIT_F_70, m_ctrlEditFilter70);
	DDX_Control(pDX, IDC_EDIT_F_80, m_ctrlEditFilter80);
	DDX_Control(pDX, IDC_RADIO_CUSTOM, m_ctrlRadioFilterCustom);
	DDX_Control(pDX, IDC_RADIO_ALPHA, m_ctrlRadioFilterAlpha);
	DDX_Control(pDX, IDC_RADIO_P_F_LP, m_ctrlRadioFilterLowPass);
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_COMBO_SHOOT_CTRL_MODE, m_cmbShootMode);
	DDX_Control(pDX, IDC_CHECK_TWO_FILTER, m_chkTwoFilter);

	DDX_Control(pDX, IDC_EDIT_F_90, m_ctrlEditFilter90);
	DDX_Control(pDX, IDC_CHECK_P_F_90, m_ctrlCheckFilter90);
}


BEGIN_MESSAGE_MAP(CPeakingDlg, CDialog)
	//{{AFX_MSG_MAP(CPeakingDlg)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_RADIO_P_F_10, OnRadioPF)
	ON_BN_CLICKED(IDC_BTN_SET_VALUE, OnSetValue)
	ON_BN_CLICKED(IDC_BTN_GET_VALUE, OnGetValue)
	ON_BN_CLICKED(IDC_BTN_APPLY_ALL, OnApplyAll)
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_RADIO_CUSTOM, OnRadioCustom)
	ON_BN_CLICKED(IDC_RADIO_ALPHA, OnRadioAlpha)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_F_10, OnDeltaposSpinF10)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_F_20, OnDeltaposSpinF20)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_F_30, OnDeltaposSpinF30)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_F_40, OnDeltaposSpinF40)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_F_50, OnDeltaposSpinF50)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_F_60, OnDeltaposSpinF60)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_F_70, OnDeltaposSpinF70)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_F_80, OnDeltaposSpinF80)

	ON_BN_CLICKED(IDC_BTN_SAVE_ALPHA, OnSaveAlpha)
	ON_BN_CLICKED(IDC_BTN_LOAD_ALPHA, OnLoadAlpha)
	ON_BN_CLICKED(IDC_BTN_RESET, OnReset)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO, OnApplyTo)
	ON_BN_CLICKED(IDC_BTN_SAVE, OnSave)
	ON_BN_CLICKED(IDC_BTN_LOAD, OnLoad)
	ON_BN_CLICKED(IDC_RADIO_P_F_LP, OnRadioPFLp)
	ON_BN_CLICKED(IDC_RADIO_P_F_20, OnRadioPF)
	ON_BN_CLICKED(IDC_RADIO_P_F_30, OnRadioPF)
	ON_BN_CLICKED(IDC_RADIO_P_F_40, OnRadioPF)
	ON_BN_CLICKED(IDC_RADIO_P_F_50, OnRadioPF)
	ON_BN_CLICKED(IDC_RADIO_P_F_60, OnRadioPF)
	ON_BN_CLICKED(IDC_RADIO_P_F_70, OnRadioPF)
	ON_BN_CLICKED(IDC_RADIO_P_F_80, OnRadioPF)
	ON_BN_CLICKED(IDC_RADIO_P_F_90, OnRadioPF)
	ON_BN_CLICKED(IDC_BTN_PEAKING_SET_INDEX, OnBtnPeakingSetIndex)
	ON_BN_CLICKED(IDC_BTN_DPYPEAKING_ImportValue, OnBTNDPYPEAKINGImportValue)
	ON_BN_CLICKED(IDC_BTN_DPYPEAKING_ExportValue, OnBTNDPYPEAKINGExportValue)
	//}}AFX_MSG_MAP
	ON_CBN_SELCHANGE(IDC_COMBO_SHOOT_CTRL_MODE, &CPeakingDlg::OnCbnSelchangeComboShootCtrlMode)
	ON_BN_CLICKED(IDC_CHECK_TWO_FILTER, &CPeakingDlg::OnBnClickedCheckTwoFilter)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_F_90, &CPeakingDlg::OnDeltaposSpinF90)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPeakingDlg message handlers

BOOL CPeakingDlg::OnInitDialog() 
{
	CComboBox *pComboSrc = (CComboBox *)GetDlgItem(IDC_COMBO_PEAKING_SRC);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_PEAKING_SRC_INDEX);
	int i;

	CDialog::OnInitDialog();

	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_RANGE_CHECK))->SetEventMask(((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_RANGE_CHECK))->GetEventMask() | ENM_MOUSEEVENTS);

	m_btnFilter[0] = &m_ctrlRadioFilter10;
	m_btnFilter[1] = &m_ctrlRadioFilter20;
	m_btnFilter[2] = &m_ctrlRadioFilter30;
	m_btnFilter[3] = &m_ctrlRadioFilter40;
	m_btnFilter[4] = &m_ctrlRadioFilter50;
	m_btnFilter[5] = &m_ctrlRadioFilter60;
	m_btnFilter[6] = &m_ctrlRadioFilter70;
	m_btnFilter[7] = &m_ctrlRadioFilter80;
	m_btnFilter[8] = &m_ctrlRadioFilter90;

	m_chkFilter[0] = &m_ctrlCheckFilter10;
	m_chkFilter[1] = &m_ctrlCheckFilter20;
	m_chkFilter[2] = &m_ctrlCheckFilter30;
	m_chkFilter[3] = &m_ctrlCheckFilter40;
	m_chkFilter[4] = &m_ctrlCheckFilter50;
	m_chkFilter[5] = &m_ctrlCheckFilter60;
	m_chkFilter[6] = &m_ctrlCheckFilter70;
	m_chkFilter[7] = &m_ctrlCheckFilter80;
	m_chkFilter[8] = &m_ctrlCheckFilter90;

	m_edtFilter[0] = &m_ctrlEditFilter10;
	m_edtFilter[1] = &m_ctrlEditFilter20;
	m_edtFilter[2] = &m_ctrlEditFilter30;
	m_edtFilter[3] = &m_ctrlEditFilter40;
	m_edtFilter[4] = &m_ctrlEditFilter50;
	m_edtFilter[5] = &m_ctrlEditFilter60;
	m_edtFilter[6] = &m_ctrlEditFilter70;
	m_edtFilter[7] = &m_ctrlEditFilter80;
	m_edtFilter[8] = &m_ctrlEditFilter90;
	((CButton*)GetDlgItem(IDC_CHECK_AUTO_SET))->SetCheck(m_bAutoSet);
	((CButton*)GetDlgItem(IDC_RADIO_SD))->SetCheck(RES_SD == m_nRes);
	((CButton*)GetDlgItem(IDC_RADIO_MD))->SetCheck(RES_MD == m_nRes);
	((CButton*)GetDlgItem(IDC_RADIO_HD))->SetCheck(RES_HD == m_nRes);
	((CButton*)GetDlgItem(IDC_RADIO_CURRENT))->SetCheck(RES_CUR == m_nRes);
	((CButton*)GetDlgItem(IDC_CHECK_SYNC))->SetCheck(m_bSync);

	InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
	pComboSrcIndex->SetCurSel(m_nPeakingSrcIdxSel);
	InitialComboMapSrc(pComboSrc, m_bySrcIndex, TRUE);
	pComboSrc->SetCurSel(m_nPeakingSrcSel);
	SetDlgItemInt(IDC_EDIT_PEAKING_SRC_INDEX, m_bySrcIndex[m_nPeakingSrcSel]);
	m_cmbShootMode.AddString("0");
	m_cmbShootMode.AddString("1");
	m_cmbShootMode.SetCurSel(0);
	

	char szText[32];
	for (i = 0; i < 9; i++)
	{
		sprintf_s(szText, "%.1lf", m_dAlpha[m_nRes][m_nPeakingSrcIdxSel][i]);
		m_edtFilter[i]->SetWindowText(szText);
	}
	SetDlgItem();
	SetPeakingRange();
	SetPeakingScroll();
	DrawMemDC();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPeakingDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	DrawPeaking();
	
	// Do not call CDialog::OnPaint() for painting messages
}

BOOL CPeakingDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_PEAKING_SRC_INDEX);

	switch (wNotify)
	{
		case CBN_SELCHANGE:
			if (nCtrlID == IDC_COMBO_PEAKING_SRC_INDEX)
			{
				int nSel = pComboSrcIndex->GetCurSel();
				if (m_nPeakingSrcIdxSel == nSel) break;
				m_nPeakingSrcIdxSel = nSel;
				memcpy(&m_pkCur, &m_pk[m_nRes][nSel], nDataSize);
				SetDlgItem();
				SetPeakingScroll();

				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
			}
			else if (nCtrlID == IDC_COMBO_PEAKING_SRC)
			{
				m_nPeakingSrcSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
				SetDlgItemInt(IDC_EDIT_PEAKING_SRC_INDEX, m_bySrcIndex[m_nPeakingSrcSel]);
			}
			break;
		case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
			if (nCtrlID == 1)
				return TRUE;
			else if (nCtrlID == IDC_CHECK_SYNC)
			{
				m_bSync = ((CButton*)GetDlgItem(IDC_CHECK_SYNC))->GetCheck()?TRUE:FALSE;
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					int nPHStart = (g_CFrmConnect->ReadRegByAddr(reg_dpy_hds)) & 0x0000ffff;
					int nPHEnd = (g_CFrmConnect->ReadRegByAddr(reg_dpy_vds)) & 0x0000ffff;
					m_nPanelRes = (nPHEnd-nPHStart)*2;
					DrawMemDC();
					DrawPeaking();
					SetValue();
				}
			}
			else if (nCtrlID == IDC_CHECK_AUTO_SET)
			{
				m_bAutoSet = ((CButton*)GetDlgItem(IDC_CHECK_AUTO_SET))->GetCheck()?TRUE:FALSE;
			}
			else if (nCtrlID == IDC_RADIO_SD)
			{
				m_nRes = RES_SD;
				memcpy(&m_pkCur, &m_pk[m_nRes][m_nPeakingSrcIdxSel], nDataSize);
				SetDlgItem();
				SetPeakingScroll();

				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
			}
			else if (nCtrlID == IDC_RADIO_MD)
			{
				m_nRes = RES_MD;
				memcpy(&m_pkCur, &m_pk[m_nRes][m_nPeakingSrcIdxSel], nDataSize);
				SetDlgItem();
				SetPeakingScroll();

				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
			}
			else if (nCtrlID == IDC_RADIO_HD)
			{
				m_nRes = RES_HD;
				memcpy(&m_pkCur, &m_pk[m_nRes][m_nPeakingSrcIdxSel], nDataSize);
				SetDlgItem();
				SetPeakingScroll();

				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
			}
			else if (nCtrlID == IDC_RADIO_CURRENT)
			{
				m_nRes = RES_CUR;
				memcpy(&m_pkCur, &m_pk[m_nRes][m_nPeakingSrcIdxSel], nDataSize);
				SetDlgItem();
				SetPeakingScroll();
				
				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
			}
			else if (nCtrlID == IDC_CHECK_P_F_10 || nCtrlID == IDC_CHECK_P_F_20 || nCtrlID == IDC_CHECK_P_F_30 || nCtrlID == IDC_CHECK_P_F_40 ||
					nCtrlID == IDC_CHECK_P_F_50 || nCtrlID == IDC_CHECK_P_F_60 || nCtrlID == IDC_CHECK_P_F_70 || nCtrlID == IDC_CHECK_P_F_80|| nCtrlID == IDC_CHECK_P_F_90)
			{
				CalcPeakingAlpha();
			}
			else if (nCtrlID == IDC_BTN_SET_TO_CUSTOM)
			{
				memcpy(&m_pkCustom, &m_pkCur, nDataSize);
				memcpy(&m_pk[m_nRes][m_nPeakingSrcIdxSel], &m_pkCustom, nDataSize);
				for (int i = 0; i < 9; i++)
				{
					m_btnFilter[i]->SetCheck(0);
				}
				m_ctrlRadioFilterAlpha.SetCheck(0);
				m_ctrlRadioFilterLowPass.SetCheck(0);
				m_ctrlRadioFilterCustom.SetCheck(1);
				SetPeakingScroll();
			}
			else if (nCtrlID == IDC_BTN_SET_GETDATA_TO_CUSTOM)
			{
				memcpy(&m_pkCur, &m_pk[3][m_nPeakingSrcIdxSel], nDataSize);
				memcpy(&m_pkCustom, &m_pkCur, sizeof(PEAKING));
				memcpy(&m_pk[m_nRes][m_nPeakingSrcIdxSel], &m_pkCustom, nDataSize);
				for (int i = 0; i < 9; i++)
				{
					m_btnFilter[i]->SetCheck(0);
				}
				m_ctrlRadioFilterAlpha.SetCheck(0);
				m_ctrlRadioFilterLowPass.SetCheck(0);
				m_ctrlRadioFilterCustom.SetCheck(1);
				SetPeakingScroll();
			}
			break;
		case EN_CHANGE:
			break;
		case CBN_DROPDOWN:
			if (nCtrlID == IDC_COMBO_PEAKING_SRC_INDEX)
			{
				InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, TRUE);
				pComboSrcIndex->SetCurSel(m_nPeakingSrcIdxSel);
				AutoSetComboWidth(pComboSrcIndex, this);
			}
			break;
		case CBN_CLOSEUP:
			if (nCtrlID == IDC_COMBO_PEAKING_SRC_INDEX)
			{
				int nIndex = pComboSrcIndex->GetCurSel();
				InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
				pComboSrcIndex->SetCurSel(nIndex);
			}
			break;
	}

	return CDialog::OnCommand(wParam, lParam);
}

BOOL CPeakingDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;
	else
	return CDialog::PreTranslateMessage(pMsg);
}

void CPeakingDlg::DrawMemDC()
{
	int i;
	char szText[32];
	CRect rect, rectText, rectCenter;
	GetDlgItem(IDC_PEAKING)->GetClientRect(&rect);
	CDC* pDC=GetDlgItem(IDC_PEAKING)->GetDC();
	m_MemDC.DeleteDC();
	m_MemDC.CreateCompatibleDC(pDC);
	m_MemBitmap.DeleteObject();
	m_MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	m_pOldBit = m_MemDC.SelectObject(&m_MemBitmap);
	m_MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));

	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CBrush brushBlack(RGB(0,0,0));
	CPen penStength[3];

	penStength[0].CreatePen(PS_SOLID, 2, RGB(255,0,255));
	penStength[1].CreatePen(PS_SOLID, 2, RGB(0,255,255));
	penStength[2].CreatePen(PS_SOLID, 2, RGB(255,255,0));

	CPen* ppenOld;
	CBrush* pbrushOld;

	ppenOld = m_MemDC.SelectObject(&penSys);
	pbrushOld = m_MemDC.SelectObject(&brushBlack);

	m_MemDC.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

	m_MemDC.SelectObject(pbrushOld);
	m_MemDC.SelectObject(ppenOld);

	m_MemDC.SetBkMode(TRANSPARENT);

	// Set Font
	m_MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));

	rectCenter.SetRect(rect.right/10, rect.bottom/8, rect.right*9/10, rect.bottom*7/8);
	// Draw Reference Line
	ppenOld = m_MemDC.SelectObject(&penSys);
	for (i = 0; i < 6; i++)
	{
		m_MemDC.MoveTo(rect.right/10+(rect.right*4/5)*i/5, rect.bottom/8);
		m_MemDC.LineTo(rect.right/10+(rect.right*4/5)*i/5, rect.bottom*7/8);
	}

	for (i = 0; i < 7; i++)
	{
		m_MemDC.MoveTo(rect.right/10, rect.bottom/8+(rect.bottom*3/4)*i/6);
		m_MemDC.LineTo(rect.right*9/10, rect.bottom/8+(rect.bottom*3/4)*i/6);
	}
	m_MemDC.SelectObject(ppenOld);

	// Draw Text
	for (i = 0; i < 7; i++)
	{
		rectText.SetRect(rect.left, rect.bottom/8+(rect.bottom*3/4)*i/6-10, rect.right/10-2, rect.bottom/8+(rect.bottom*3/4)*i/6+10);
		sprintf_s(szText, "%d", 15-(i*5));
		m_MemDC.DrawText(szText,rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	}

	for (i = 0; i < 6; i++)
	{
		rectText.SetRect(rect.right/10+(rect.right*4/5)*i/5-20, rect.bottom*7/8+2, rect.right/10+(rect.right*4/5)*i/5+20, rect.bottom);
		sprintf_s(szText, "%d", m_nPanelRes*i/5);
		m_MemDC.DrawText(szText,rectText,DT_CENTER | DT_TOP | DT_SINGLELINE);
	}

	// Draw Title
	rectText.SetRect(rect.right/10, rect.top, rect.right, rect.bottom);
	m_MemDC.SetTextColor(RGB(255,0,255));
	m_MemDC.DrawText("Weak",rectText,DT_LEFT);
#ifdef CUSTOMER
	m_MemDC.SetTextColor(RGB(255,255,0));
	m_MemDC.DrawText("\nStrong",rectText,DT_LEFT);
#else
	m_MemDC.SetTextColor(RGB(0,255,255));
	m_MemDC.DrawText("\nMedium",rectText,DT_LEFT);
	m_MemDC.SetTextColor(RGB(255,255,0));
	m_MemDC.DrawText("\n\nStrong",rectText,DT_LEFT);
#endif
	m_MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	m_MemDC.DrawText("\nPeaking Filter",rect,DT_CENTER);

	// Draw x Text
	rectText.SetRect(rect.right/2, rect.bottom*7/8+20, rect.right, rect.bottom);
	m_MemDC.DrawText("Frequency (Pixel / Line)",rectText,DT_LEFT | DT_TOP | DT_SINGLELINE);

	// Draw y Text
	CFont font;
	CFont* pFont=NULL;
	LOGFONT logFont;
	pFont=GetFont();
	pFont->GetLogFont(&logFont);
	logFont.lfEscapement=900;
	font.CreateFontIndirect(&logFont);
	pFont=m_MemDC.SelectObject(&font);
	rectText.SetRect(rect.right/10-30, rect.top, rect.right, rect.bottom);
	m_MemDC.DrawText("\nMagnitude(dB)",rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE);
	m_MemDC.SelectObject(pFont);

	GetDlgItem(IDC_PEAKING)->ReleaseDC(pDC);
}

void CPeakingDlg::DrawPeaking()
{
	int i, j;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect, rectCenter, rectText;
	CDC* pDC=GetDlgItem(IDC_PEAKING)->GetDC();
	GetDlgItem(IDC_PEAKING)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));

	CPen penStength[3];

	penStength[0].CreatePen(PS_SOLID, 2, RGB(255,0,255));
	penStength[1].CreatePen(PS_SOLID, 2, RGB(0,255,255));
	penStength[2].CreatePen(PS_SOLID, 2, RGB(255,255,0));

	CPen* ppenOld;
//	CBrush* pbrushOld;

	// Draw entire region
	MemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDC, 0, 0, SRCCOPY);

	MemDC.SetBkMode(TRANSPARENT);

	rectCenter.SetRect(rect.right/10, rect.bottom/8, rect.right*9/10, rect.bottom*7/8);
	// Set Font
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));

	// Define Range
	dptMax.x = 32;
	dptMin.x = 0;
	dptMax.y = 15;
	dptMin.y = -15;

	// Draw Peaking
	double dGain[3] = { 0.6, 1, 1.7 };
	//int nIndex;
	double dH1, dH2, dH3, dH4, dH5, dH6, dH7, dH8, dH9, dH10, dH11, dH12;
	double dR, dI, dNdB;
	
	dH1 = (double)m_pkCur.nH1/16;
	dH2 = (double)m_pkCur.nH2/16;
	dH3 = (double)m_pkCur.nH3/16;
	dH4 = (double)m_pkCur.nH4/16;
	dH5 = (double)m_pkCur.nH5/16;
	dH6 = (double)m_pkCur.nH6/16;
	dH7 = (double)m_pkCur.nH7 / 16;
	dH8 = (double)m_pkCur.nH8 / 16;
	dH9 = (double)m_pkCur.nH9 / 16;
	dH10 = (double)m_pkCur.nH10 / 16;
	dH11 = (double)m_pkCur.nH11 / 16;
	dH12 = (double)m_pkCur.nH12 / 16;

	for (j = 0; j < 3; j++)
	{
#ifdef CUSTOMER
		if (j == 1) continue;
#endif
		ppenOld = MemDC.SelectObject(&penStength[j]);
		for (i = 0; i < 33; i++)
		{
#ifdef CUSTOMER
			if (i%2 == 1) continue;
#endif
#ifdef K6
			dR = m_cOrg[i].r + (dH1 * m_cH1[i].r + dH2 * m_cH2[i].r + dH3 * m_cH3[i].r + dH4 * m_cH4[i].r + dH5 * m_cH5[i].r + dH6 * m_cH6[i].r + dH7 * m_cH7[i].r + dH8 * m_cH8[i].r + dH9 * m_cH9[i].r + dH10 * m_cH10[i].r + dH11 * m_cH11[i].r + dH12 * m_cH12[i].r) * dGain[j];
			dI = m_cOrg[i].i + (dH1 * m_cH1[i].i + dH2 * m_cH2[i].i + dH3 * m_cH3[i].i + dH4 * m_cH4[i].i + dH5 * m_cH5[i].i + dH6 * m_cH6[i].i + dH7 * m_cH7[i].i + dH8 * m_cH8[i].i + dH9 * m_cH9[i].i + dH10 * m_cH10[i].i + dH11 * m_cH11[i].i + dH12 * m_cH12[i].i) * dGain[j];
#else
			dR = m_cOrg[i].r + (dH1 * m_cH1[i].r + dH2 * m_cH2[i].r + dH3 * m_cH3[i].r + dH4 * m_cH4[i].r + dH5 * m_cH5[i].r + dH6 * m_cH6[i].r) * dGain[j];
			dI = m_cOrg[i].i + (dH1 * m_cH1[i].i + dH2 * m_cH2[i].i + dH3 * m_cH3[i].i + dH4 * m_cH4[i].i + dH5 * m_cH5[i].i + dH6 * m_cH6[i].i) * dGain[j];
#endif // K6

			
			
			dNdB = 20*log10(sqrt(dR*dR+dI*dI));
			
			dptValue.x = i;
			dptValue.y = dNdB;
			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
			if (i == 0) MemDC.MoveTo(pt);
			else MemDC.LineTo(pt);
		}
		MemDC.SelectObject(ppenOld);
	}

	BLENDFUNCTION bm;
	bm.BlendOp=AC_SRC_OVER;
	bm.BlendFlags=0;
	bm.SourceConstantAlpha=170;
	bm.AlphaFormat=0;

	GetDlgItem(IDC_PEAKING)->GetClientRect(&rect);
	int nRes;
	if (m_nRes == RES_SD) nRes = 720;
	else if (m_nRes == RES_MD) nRes = 1280;
	else if (m_nRes == RES_HD) nRes = 1920;
	else
	{
		switch(m_nResSel)
		{
		case RES_SD:
			nRes = 720;
			break;
		case RES_MD:
			nRes = 1280;
			break;
		case RES_HD:
			nRes = 1920;
			break;
		}
	}
	AlphaBlend(MemDC.m_hDC, rectCenter.left+rectCenter.Width()*nRes/m_nPanelRes, rectCenter.top, rectCenter.Width()-rectCenter.Width()*nRes/m_nPanelRes, rectCenter.Height(), m_MemDC.m_hDC, rectCenter.left+rectCenter.Width()*nRes/m_nPanelRes, rectCenter.top, rectCenter.Width()-rectCenter.Width()*nRes/m_nPanelRes, rectCenter.Height(), bm);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDC, 0, 0, SRCCOPY);
	pDC->BitBlt(rect.right/10, rect.bottom/8, rect.right*8/10, rect.bottom*6/8, &MemDC, rect.right/10, rect.bottom/8, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(IDC_PEAKING)->ReleaseDC(pDC);
}

void CPeakingDlg::OnRadioPF() 
{
	int i, nIndex = 7;
	
	for (i = 0; i < 9; i++)
	{
		if (m_btnFilter[i]->GetCheck()) nIndex = i;
	}

	m_nFilter[m_nRes][m_nPeakingSrcIdxSel] = nIndex;

	m_pk[m_nRes][m_nPeakingSrcIdxSel].nH1 = st_nFilter_y_h1[nIndex]*16;
	m_pk[m_nRes][m_nPeakingSrcIdxSel].nH2 = st_nFilter_y_h2[nIndex]*16;
	m_pk[m_nRes][m_nPeakingSrcIdxSel].nH3 = st_nFilter_y_h3[nIndex]*16;
	m_pk[m_nRes][m_nPeakingSrcIdxSel].nH4 = st_nFilter_y_h4[nIndex]*16;
	m_pk[m_nRes][m_nPeakingSrcIdxSel].nH5 = st_nFilter_y_h5[nIndex]*16;
	m_pk[m_nRes][m_nPeakingSrcIdxSel].nH6 = st_nFilter_y_h6[nIndex]*16;
#ifdef K6
			m_pk[m_nRes][m_nPeakingSrcIdxSel].nH7 = st_nFilter_y_h7[nIndex] * 16;
			m_pk[m_nRes][m_nPeakingSrcIdxSel].nH8 = st_nFilter_y_h8[nIndex] * 16;
			m_pk[m_nRes][m_nPeakingSrcIdxSel].nH9 = st_nFilter_y_h9[nIndex] * 16;
			m_pk[m_nRes][m_nPeakingSrcIdxSel].nH10 = st_nFilter_y_h10[nIndex] * 16;
			m_pk[m_nRes][m_nPeakingSrcIdxSel].nH11 = st_nFilter_y_h11[nIndex] * 16;
			m_pk[m_nRes][m_nPeakingSrcIdxSel].nH12 = st_nFilter_y_h12[nIndex] * 16;


#endif // K6

	memcpy(&m_pkCur, &m_pk[m_nRes][m_nPeakingSrcIdxSel], nDataSize);

	SetPeakingScroll();
	DrawPeaking();
	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
}


void CPeakingDlg::OnRadioCustom() 
{
	m_pk[m_nRes][m_nPeakingSrcIdxSel].nH1 = m_pkCustom.nH1;
	m_pk[m_nRes][m_nPeakingSrcIdxSel].nH2 = m_pkCustom.nH2;
	m_pk[m_nRes][m_nPeakingSrcIdxSel].nH3 = m_pkCustom.nH3;
	m_pk[m_nRes][m_nPeakingSrcIdxSel].nH4 = m_pkCustom.nH4;

	memcpy(&m_pkCur, &m_pk[m_nRes][m_nPeakingSrcIdxSel], nDataSize);

	SetPeakingScroll();
	DrawPeaking();
	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
}

void CPeakingDlg::OnRadioPFLp() 
{
	m_pk[m_nRes][m_nPeakingSrcIdxSel].nH1 = -136;
	m_pk[m_nRes][m_nPeakingSrcIdxSel].nH2 = 58;
	m_pk[m_nRes][m_nPeakingSrcIdxSel].nH3 = -11;
	m_pk[m_nRes][m_nPeakingSrcIdxSel].nH4 = 5;
	m_pk[m_nRes][m_nPeakingSrcIdxSel].nH5 = 0;
	m_pk[m_nRes][m_nPeakingSrcIdxSel].nH6 = 0;

	memcpy(&m_pkCur, &m_pk[m_nRes][m_nPeakingSrcIdxSel], nDataSize);
	
	SetPeakingScroll();
	DrawPeaking();
	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
}

BOOL CPeakingDlg::SetDlgItem()
{
	int i;
	bool bFind = FALSE;
	char szText[32];

	for (i = 0; i < 9; i++)
	{
	
		if (m_pk[m_nRes][m_nPeakingSrcIdxSel].nH1 == st_nFilter_y_h1[i]*16 && m_pk[m_nRes][m_nPeakingSrcIdxSel].nH2 == st_nFilter_y_h2[i]*16 &&
			m_pk[m_nRes][m_nPeakingSrcIdxSel].nH3 == st_nFilter_y_h3[i]*16 && m_pk[m_nRes][m_nPeakingSrcIdxSel].nH4 == st_nFilter_y_h4[i]*16 &&
			m_pk[m_nRes][m_nPeakingSrcIdxSel].nH5 == st_nFilter_y_h5[i]*16 && m_pk[m_nRes][m_nPeakingSrcIdxSel].nH6 == st_nFilter_y_h6[i]*16)
		{
			m_btnFilter[i]->SetCheck(1);
			bFind = TRUE;
		}
		else
		{
			m_btnFilter[i]->SetCheck(0);
		}

		m_chkFilter[i]->SetCheck(m_bAlphaEnable[m_nRes][m_nPeakingSrcIdxSel][i]);
		sprintf(szText, "%.1lf", m_dAlpha[m_nRes][m_nPeakingSrcIdxSel][i]);
		m_edtFilter[i]->SetWindowText(szText);
	}

	m_ctrlRadioFilterLowPass.SetCheck(0);
	
	if (!bFind)
	{
		if (m_pk[m_nRes][m_nPeakingSrcIdxSel].nH1 == -136 && m_pk[m_nRes][m_nPeakingSrcIdxSel].nH2 == 58 &&
			m_pk[m_nRes][m_nPeakingSrcIdxSel].nH3 == -11 && m_pk[m_nRes][m_nPeakingSrcIdxSel].nH4 == 5 &&
			m_pk[m_nRes][m_nPeakingSrcIdxSel].nH5 == 0 && m_pk[m_nRes][m_nPeakingSrcIdxSel].nH6 == 0)
		{
			m_ctrlRadioFilterLowPass.SetCheck(1);
			bFind = TRUE;
			m_ctrlRadioFilterCustom.SetCheck(!bFind);
		}
		else if (m_pk[m_nRes][m_nPeakingSrcIdxSel].nH1 == m_pkCustom.nH1 && m_pk[m_nRes][m_nPeakingSrcIdxSel].nH2 == m_pkCustom.nH2 &&
			m_pk[m_nRes][m_nPeakingSrcIdxSel].nH3 == m_pkCustom.nH3 && m_pk[m_nRes][m_nPeakingSrcIdxSel].nH4 == m_pkCustom.nH4 &&
			m_pk[m_nRes][m_nPeakingSrcIdxSel].nH5 == m_pkCustom.nH5 && m_pk[m_nRes][m_nPeakingSrcIdxSel].nH6 == m_pkCustom.nH6)
		{
			m_ctrlRadioFilterCustom.SetCheck(!bFind);
		}
		else if (m_bAutoSet)
		{
			memcpy(&m_pkCustom, &m_pk[m_nRes][m_nPeakingSrcIdxSel], nDataSize);
			m_ctrlRadioFilterCustom.SetCheck(!bFind);
		}
		else
		{
			m_ctrlRadioFilterCustom.SetCheck(bFind);
		}
	}
	else
	{
		m_ctrlRadioFilterCustom.SetCheck(!bFind);
	}
	m_ctrlRadioFilterAlpha.SetCheck(0);

	DrawPeaking();

	return bFind;
}
void CPeakingDlg::SetValue()
{
	BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_DPYPeaking,BSL_CMD_WRITE_TUNING_MODULE, &m_pk[m_nRes][m_nPeakingSrcIdxSel], nDataSize);
	if (!bRet)
	{
		AfxMessageBox("Write DPYPeaking parameter Failed!");
	}
	else 
	{
		AfxMessageBox("Write DPYPeaking parameter Successed!");
	}
}
/*
void CPeakingDlg::SetValue()
{
	int nH1, nH2, nH3, nH4, nH5, nH6;

	nH1 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH1;
	nH2 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH2;
	nH3 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH3;
	nH4 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH4;
	nH5 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH5;
	nH6 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH6;

	g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_y_h1, nH1&0x7ff);
	g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_y_h2, nH2&0x7ff);
	g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_y_h3, nH3&0x7ff);
	g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_y_h4, nH4&0x7ff);
	g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_y_h5, nH5&0x7ff);
	g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_y_h6, nH6&0x7ff);
	g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_cb_h1, nH1&0x7ff);
	g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_cb_h2, nH2&0x7ff);
	g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_cb_h3, nH3&0x7ff);
	g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_cb_h4, nH4&0x7ff);
	g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_cb_h5, nH5&0x7ff);
	g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_cb_h6, nH6&0x7ff);
	g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_cr_h1, nH1&0x7ff);
	g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_cr_h2, nH2&0x7ff);
	g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_cr_h3, nH3&0x7ff);
	g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_cr_h4, nH4&0x7ff);
	g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_cr_h5, nH5&0x7ff);
	g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_cr_h6, nH6&0x7ff);
}

void CPeakingDlg::GetValue()
{

	UINT nWidthSRC = 0, nHeightSRC = 0;
	BOOL bInterlace= (g_CFrmConnect->ReadRegByAddr(reg_vdi_6000) & 0x8)?TRUE:FALSE;
	if( RegReadWord(sta_xp_hvalid_cnt, &nWidthSRC) && RegReadWord(sta_xp_vvalid_cnt, &nHeightSRC) )
	{
		nWidthSRC&= 0xfff;
		nHeightSRC&= 0x7ff;
	}
	nHeightSRC *= (bInterlace+1);

	if (nHeightSRC > 900)
		m_nResSel = RES_HD;
	else if (nHeightSRC < 648)
		m_nResSel = RES_SD;
	else
		m_nResSel = RES_MD;


	unsigned long ulValue;
	ulValue = g_CFrmConnect->ReadRegByAddr(reg_dpy_filter_y_h1);
	m_pkCur.nH1 = ulValue&0x7ff;
	m_pkCur.nH1 = (m_pkCur.nH1 > 0x3ff)?(m_pkCur.nH1-0x800):m_pkCur.nH1;

	ulValue = g_CFrmConnect->ReadRegByAddr(reg_dpy_filter_y_h2);
	m_pkCur.nH2 = ulValue&0x7ff;
	m_pkCur.nH2 = (m_pkCur.nH2 > 0x3ff)?(m_pkCur.nH2-0x800):m_pkCur.nH2;

	ulValue = g_CFrmConnect->ReadRegByAddr(reg_dpy_filter_y_h3);
	m_pkCur.nH3 = ulValue&0x7ff;
	m_pkCur.nH3 = (m_pkCur.nH3 > 0x3ff)?(m_pkCur.nH3-0x800):m_pkCur.nH3;

	ulValue = g_CFrmConnect->ReadRegByAddr(reg_dpy_filter_y_h4);
	m_pkCur.nH4 = ulValue&0x7ff;
	m_pkCur.nH4 = (m_pkCur.nH4 > 0x3ff)?(m_pkCur.nH4-0x800):m_pkCur.nH4;

	ulValue = g_CFrmConnect->ReadRegByAddr(reg_dpy_filter_y_h5);
	m_pkCur.nH5 = ulValue&0x7ff;
	m_pkCur.nH5 = (m_pkCur.nH5 > 0x3ff)?(m_pkCur.nH5-0x800):m_pkCur.nH5;

	ulValue = g_CFrmConnect->ReadRegByAddr(reg_dpy_filter_y_h6);
	m_pkCur.nH6 = ulValue&0x7ff;
	m_pkCur.nH6 = (m_pkCur.nH6 > 0x3ff)?(m_pkCur.nH6-0x800):m_pkCur.nH6;

	((CButton*)GetDlgItem(IDC_RADIO_SD))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_MD))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_HD))->SetCheck(0);
	((CButton*)GetDlgItem(IDC_RADIO_CURRENT))->SetCheck(1);
	m_nRes = RES_CUR;	
	memcpy(&m_pk[RES_CUR][m_nPeakingSrcIdxSel], &m_pkCur, sizeof(PEAKING));

	SetDlgItem();
	SetPeakingScroll();
	DrawPeaking();
}
*/
void CPeakingDlg::GetValue()
{


	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_DPYPeaking, BSL_CMD_READ_TUNING_MODULE, &m_pk[RES_CUR][m_nPeakingSrcIdxSel], nDataSize);

	if (nRet != nDataSize)
	{
		AfxMessageBox("Read DPYPeaking parameter Failed!");
		return;
	}
	else
	{
		((CButton*)GetDlgItem(IDC_RADIO_SD))->SetCheck(0);
		((CButton*)GetDlgItem(IDC_RADIO_MD))->SetCheck(0);
		((CButton*)GetDlgItem(IDC_RADIO_HD))->SetCheck(0);
		((CButton*)GetDlgItem(IDC_RADIO_CURRENT))->SetCheck(1);
		m_nRes = RES_CUR;	

		memcpy(&m_pk[RES_CUR][m_nPeakingSrcIdxSel], &m_pkCur, nDataSize);


		SetDlgItem();
		SetPeakingScroll();
		DrawPeaking();
		AfxMessageBox("Read DPYPeaking parameter Succcessed!");
	}

}
void CPeakingDlg::InitialValue()
{
	int i;
#ifdef K6
	double OrgR[33] = { 1,0.3827,-0.7071,-0.9239,0,0.9239,0.7071,-0.3827,-1,-0.3827,0.7071,0.9239,0,-0.9239,-0.7071,0.3827,1,0.3827,-0.7071,-0.9239,0,0.9239,0.7071,-0.3827,-1,-0.3827,0.7071,0.9239,0,-0.9239,-0.7071,0.3827,1 };
	double OrgI[33] = { 0,-0.9239,-0.7071,0.3827,1,0.3827,-0.7071,-0.9239,0,0.9239,0.7071,-0.3827,-1,-0.3827,0.7071,0.9239,0,-0.9239,-0.7071,0.3827,1,0.3827,-0.7071,-0.9239,0,0.9239,0.7071,-0.3827,-1,-0.3827,0.7071,0.9239,0 };
	double H1R[33] = { 0,0.0001,-0.0008,-0.0025,0,0.0068,0.0074,-0.0054,-0.0183,-0.0087,0.0196,0.0305,0,-0.041,-0.0356,0.0216,0.0625,0.0263,-0.0528,-0.0745,0,0.085,0.0687,-0.0391,-0.1067,-0.0424,0.0809,0.1087,0,-0.113,-0.0875,0.0477,0.125 };
	double H1I[33] = { 0,-0.0003,-0.0008,0.001,0.0048,0.0028,-0.0074,-0.0131,0,0.0211,0.0196,-0.0126,-0.0386,-0.017,0.0356,0.0521,0,-0.0634,-0.0528,0.0309,0.0864,0.0352 - 0.0687 - 0.0944,0,0.1024,0.0809,-0.045,-0.1202,-0.0468,0.0875,0.1152,0 };
	double H2R[33] = { 0,0.0005,-0.0034,-0.0097,0,0.0257,0.0273,-0.0193,-0.0625,-0.0286,0.0611,0.0898,0,-0.1058,-0.085,0.0474,0.125,0.0474,-0.085,-0.1058,0,0.0898,0.0611,-0.0286,-0.0625,-0.0193,0.0273,0.0257,0,-0.0097,-0.0034,0.0005,0 };
	double H2I[33] = { 0,-0.0011,-0.0034,0.004,0.0183,0.0106,-0.0273,-0.0465,0,0.069,0.0611,-0.0372,-0.1067,-0.0438,0.085,0.1144,0,-0.1144,-0.085,0.0438,0.1067,0.0372,-0.0611,-0.069,0,0.0465,0.0273,-0.0106,-0.0183,-0.004,0.0034,0.0011,0 };
	double H3R[33] = { 0,0.001,-0.0074,-0.0211,0,0.0521,0.0528,-0.0352,-0.1067,-0.045,0.0875,0.1152,0,-0.1024,-0.0687,0.0309,0.0625,0.017,-0.0196,-0.0131,0,0.0003,0.0008,-0.0028,-0.0183,-0.0126,0.0356,0.0634,0,-0.0944,-0.0809,0.0468,0.125 };
	double H3I[33] = { 0,-0.0025,-0.0074,0.0087,0.0386,0.0216,-0.0528,-0.085,0,0.1087,0.0875,-0.0477,-0.1202,-0.0424,0.0687,0.0745,0,-0.041,-0.0196,0.0054,0.0048,0.0001,-0.0008,-0.0068,0,0.0305,0.0356,-0.0263,-0.0864,-0.0391,0.0809,0.113,0 };
	double H4R[33] = { 0,0.0018,-0.0129,-0.0356,0,0.0798,0.0754,-0.046,-0.125,-0.046,0.0754,0.0798,0,-0.0356,-0.0129,0.0018,0,0.0018,-0.0129,-0.0356,0,0.0798,0.0754,-0.046,-0.125,-0.046,0.0754,0.0798,0,-0.0356,-0.0129,0.0018,0 };
	double H4I[33] = { 0,-0.0044,-0.0129,0.0148,0.0625,0.0331,-0.0754,-0.1111,0,0.1111,0.0754,-0.0331,-0.0625,-0.0148,0.0129,0.0044,0,-0.0044,-0.0129,0.0148,0.0625,0.0331,-0.0754,-0.1111,0,0.1111,0.0754,-0.0331,-0.0625,-0.0148,0.0129,0.0044,0 };
	double H5R[33] = { 0,0.0028,-0.0196,-0.0521,0,0.1024,0.0875,-0.0468,-0.1067,-0.0309,0.0356,0.0211,0,-0.0003,-0.0074,0.0126,0.0625,0.0352,-0.0809,-0.1152,0,0.0944,0.0528,-0.017,-0.0183,-0.001,0.0008,0.0131,0,-0.0634,-0.0687,0.045,0.125 };
	double H5I[33] = { 0,-0.0068,-0.0196,0.0216,0.0864,0.0424,-0.0875,-0.113,0,0.0745,0.0356,-0.0087,-0.0048,-0.0001,0.0074,0.0305,0,-0.085,-0.0809,0.0477,0.1202,0.0391,-0.0528,-0.041,0,0.0025,0.0008,-0.0054,-0.0386,-0.0263,0.0687,0.1087,0 };
	double H6R[33] = { 0,0.004,-0.0273,-0.069,0,0.1144,0.085,-0.0372,-0.0625,-0.0106,0.0034,0.0011,0,-0.0465,-0.0611,0.0438,0.125,0.0438,-0.0611,-0.0465,0,0.0011,0.0034,-0.0106,-0.0625,-0.0372,0.085,0.1144,0,-0.069,-0.0273,0.004,0 };
	double H6I[33] = { 0,-0.0097,-0.0273,0.0286,0.1067,0.0474,-0.085,-0.0898,0,0.0257,0.0034,-0.0005,-0.0183,-0.0193,0.0611,0.1058,0,-0.1058,-0.0611,0.0193,0.0183,0.0005,-0.0034,-0.0257,0,0.0898,0.085,-0.0474,-0.1067,-0.0286,0.0273,0.0097,0 };
	double H7R[33] = { 0,0.0054,-0.0356,-0.085,0,0.113,0.0687,-0.0216,-0.0183,-0.0001,0.0074,0.041,0,-0.1087,-0.0875,0.0391,0.0625,0.0087,-0.0008,-0.0068,0,0.0745,0.0809,-0.0477,-0.1067,-0.0263,0.0196,0.0025,0,-0.0305,-0.0528,0.0424,0.125 };
	double H7I[33] = { 0,-0.0131,-0.0356,0.0352,0.1202,0.0468,-0.0687,-0.0521,0,0.0003,0.0074,-0.017,-0.0864,-0.045,0.0875,0.0944,0,-0.0211,-0.0008,0.0028,0.0386,0.0309,-0.0809,-0.1152,0,0.0634,0.0196,-0.001,-0.0048,-0.0126,0.0528,0.1024,0 };
	double H8R[33] = { 0,0.007,-0.0442,-0.0986,0,0.0986,0.0442,-0.007,0,-0.007,0.0442,0.0986,0,-0.0986,-0.0442,0.007,0,0.007,-0.0442,-0.0986,0,0.0986,0.0442,-0.007,0,-0.007,0.0442,0.0986,0,-0.0986,-0.0442,0.007,0 };
	double H8I[33] = { 0,-0.0169,-0.0442,0.0408,0.125,0.0408,-0.0442,-0.0169,0,0.0169,0.0442,-0.0408,-0.125,-0.0408,0.0442,0.0169,0,-0.0169,-0.0442,0.0408,0.125,0.0408,-0.0442,-0.0169,0,0.0169,0.0442,-0.0408,-0.125,-0.0408,0.0442,0.0169,0 };
	double H9R[33] = { 0,0.0087,-0.0528,-0.1087,0,0.0745,0.0196,-0.0001,-0.0183,-0.0263,0.0809,0.113,0,-0.0305,-0.0008,0.0054,0.0625,0.0424,-0.0875,-0.085,0,0.0025,0.0074,-0.0216,-0.1067,-0.0477,0.0687,0.041,0,-0.0068,-0.0356,0.0391,0.125 };
	double H9I[33] = { 0,-0.0211,-0.0528,0.045,0.1202,0.0309,-0.0196,-0.0003,0,0.0634,0.0809,-0.0468,-0.0864,-0.0126,0.0008,0.0131,0,-0.1024,-0.0875,0.0352,0.0386,0.001,-0.0074,-0.0521,0,0.1152,0.0687,-0.017,-0.0048,-0.0028,0.0356,0.0944,0 };
	double H10R[33] = { 0,0.0106,-0.0611,-0.1144,0,0.0465,0.0034,-0.004,-0.0625,-0.0438,0.085,0.069,0,-0.0011,-0.0273,0.0372,0.125,0.0372,-0.0273,-0.0011,0,0.069,0.085,-0.0438,-0.0625,-0.004,0.0034,0.0465,0,-0.1144,-0.0611,0.0106,0 };
	double H10I[33] = { 0,-0.0257,-0.0611,0.0474,0.1067,0.0193,-0.0034,-0.0097,0,0.1058,0.085,-0.0286,-0.0183,-0.0005,0.0273,0.0898,0,-0.0898,-0.0273,0.0005,0.0183,0.0286,-0.085,-0.1058,0,0.0097,0.0034,-0.0193,-0.1067,-0.0474,0.0611,0.0257,0 };
	double H11R[33] = { 0,0.0126,-0.0687,-0.1152,0,0.0211,0.0008,-0.017,-0.1067,-0.0468,0.0528,0.0131,0,-0.0521,-0.0809,0.045,0.0625,0.0028,-0.0074,-0.0634,0,0.1024,0.0356,-0.001,-0.0183,-0.0309,0.0875,0.0944,0,-0.0003,-0.0196,0.0352,0.125 };
	double H11I[33] = { 0,-0.0305,-0.0687,0.0477,0.0864,0.0087,-0.0008,-0.041,0,0.113,0.0528,-0.0054,-0.0048,-0.0216,0.0809,0.1087,0,-0.0068,-0.0074,0.0263,0.1202,0.0424,-0.0356,-0.0025,0,0.0745,0.0875,-0.0391,-0.0386,-0.0001,0.0196,0.085,0 };
	double H12R[33] = { 0,0.0148,-0.0754,-0.1111,0,0.0044,0.0129,-0.0331,-0.125,-0.0331,0.0129,0.0044,0,-0.1111,-0.0754,0.0148,0,0.0148,-0.0754,-0.1111,0,0.0044,0.0129,-0.0331,-0.125,-0.0331,0.0129,0.0044,0,-0.1111,-0.0754,0.0148,0 };
	double H12I[33] = { 0,-0.0356,-0.0754,0.046,0.0625,0.0018,-0.0129,-0.0798,0,0.0798,0.0129,-0.0018,-0.0625,-0.046,0.0754,0.0356,0,-0.0356,-0.0754,0.046,0.0625,0.0018,-0.0129,-0.0798,0,0.0798,0.0129,-0.0018,-0.0625,-0.046,0.0754,0.0356,0 };
#else
	double OrgR[33] = { 1, 0.9239, 0.7071, 0.3827, 0, -0.3827, -0.7071, -0.9239, -1, -0.9239, -0.7071, -0.3827, 0, 0.3827, 0.7071, 0.9239, 1, 0.9239, 0.7071, 0.3827, 0, -0.3827, -0.7071, -0.9239, -1, -0.9239, -0.7071, -0.3827, 0, 0.3827, 0.7071, 0.9239, 0.9997 };
	double OrgI[33] = { 0, -0.3827, -0.7071, -0.9239, -1, -0.9239, -0.7071, -0.3827, 0, 0.3827, 0.7071, 0.9239, 1, 0.9239, 0.7071, 0.3827, 0, -0.3827, -0.7071, -0.9239, -1, -0.9239, -0.7071, -0.3827, 0, 0.3827, 0.7071, 0.9239, 1, 0.9239, 0.7071, 0.3827, 0.0245 };
	double H1R[33] = { 0, 0.0003, 0.0008, 0.001, 0, -0.0028, -0.0074, -0.0131, -0.0183, -0.0211, -0.0196, -0.0126, 0, 0.017, 0.0356, 0.0521, 0.0625, 0.0634, 0.0528, 0.0309, 0, -0.0352, -0.0687, -0.0944, -0.1067, -0.1024, -0.0809, -0.045, 0, 0.0468, 0.0875, 0.1152, 0.125 };
	double H1I[33] = { 0, -0.0001, -0.0008, -0.0025, -0.0048, -0.0068, -0.0074, -0.0054, 0, 0.0087, 0.0196, 0.0305, 0.0386, 0.041, 0.0356, 0.0216, 0, -0.0263, -0.0528, -0.0745, -0.0864, -0.085, -0.0687, -0.0391, 0, 0.0424, 0.0809, 0.1087, 0.1202, 0.113, 0.0875, 0.0477, 0.0031 };
	double H2R[33] = { 0, 0.0011, 0.0034, 0.004, 0, -0.0106, -0.0273, -0.0465, -0.0625, -0.069, -0.0611, -0.0372, 0, 0.0438, 0.085, 0.1144, 0.125, 0.1144, 0.085, 0.0438, 0, -0.0372, -0.0611, -0.069, -0.0625, -0.0465, -0.0273, -0.0106, 0, 0.004, 0.0034, 0.0011, 0 };
	double H2I[33] = { 0, -0.0005, -0.0034, -0.0097, -0.0183, -0.0257, -0.0273, -0.0193, 0, 0.0286, 0.0611, 0.0898, 0.1067, 0.1058, 0.085, 0.0474, 0, -0.0474, -0.085, -0.1058, -0.1067, -0.0898, -0.0611, -0.0286, 0, 0.0193, 0.0273, 0.0257, 0.0183, 0.0097, 0.0034, 0.0005, 0 };
	double H3R[33] = { 0, 0.0025, 0.0074, 0.0087, 0, -0.0216, -0.0528, -0.085, -0.1067, -0.1087, -0.0875, -0.0477, 0, 0.0424, 0.0687, 0.0745, 0.0625, 0.041, 0.0196, 0.0054, 0, -0.0001, -0.0008, -0.0068, -0.0183, -0.0305, -0.0356, -0.0263, 0, 0.0391, 0.0809, 0.113, 0.125 };
	double H3I[33] = { 0, -0.001, -0.0074, -0.0211, -0.0386, -0.0521, -0.0528, -0.0352, 0, 0.045, 0.0875, 0.1152, 0.1202, 0.1024, 0.0687, 0.0309, 0, -0.017, -0.0196, -0.0131, -0.0048, -0.0003, -0.0008, -0.0028, 0, 0.0126, 0.0356, 0.0634, 0.0864, 0.0944, 0.0809, 0.0468, 0.0031 };
	double H4R[33] = { 0, 0.0044, 0.0129, 0.0148, 0, -0.0331, -0.0754, -0.1111, -0.125, -0.1111, -0.0754, -0.0331, 0, 0.0148, 0.0129, 0.0044, 0, 0.0044, 0.0129, 0.0148, 0, -0.0331, -0.0754, -0.1111, -0.125, -0.1111, -0.0754, -0.0331, 0, 0.0148, 0.0129, 0.0044, 0 };
	double H4I[33] = { 0, -0.0018, -0.0129, -0.0356, -0.0625, -0.0798, -0.0754, -0.046, 0, 0.046, 0.0754, 0.0798, 0.0625, 0.0356, 0.0129, 0.0018, 0, -0.0018, -0.0129, -0.0356, -0.0625, -0.0798, -0.0754, -0.046, 0, 0.046, 0.0754, 0.0798, 0.0625, 0.0356, 0.0129, 0.0018, 0 };
#endif // K6


	

	for (i = 0; i < 33; i++)
	{
		m_cOrg[i].r = OrgR[i];
		m_cOrg[i].i = OrgI[i];

		m_cH1[i].r = H1R[i];
		m_cH1[i].i = H1I[i];

		m_cH2[i].r = H2R[i];
		m_cH2[i].i = H2I[i];

		m_cH3[i].r = H3R[i];
		m_cH3[i].i = H3I[i];

		m_cH4[i].r = H4R[i];
		m_cH4[i].i = H4I[i];


		m_cH5[i].r = H5R[i];
		m_cH5[i].i = H5I[i];

		m_cH6[i].r = H6R[i];
		m_cH6[i].i = H6I[i];

		m_cH7[i].r = H7R[i];
		m_cH7[i].i = H7I[i];

		m_cH8[i].r = H8R[i];
		m_cH8[i].i = H8I[i];


		m_cH9[i].r = H9R[i];
		m_cH9[i].i = H9I[i];

		m_cH10[i].r = H10R[i];
		m_cH10[i].i = H10I[i];

		m_cH11[i].r = H11R[i];
		m_cH11[i].i = H11I[i];

		m_cH12[i].r = H12R[i];
		m_cH12[i].i = H12I[i];
	}
}

void CPeakingDlg::OnSetValue() 
{
	
	/*if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	CheckSrcMatch(m_bCheckSrcMatch, m_nPeakingSrcSel);
	if (!m_bCheckSrcMatch)
	{
		if (IDYES != AfxMessageBox("Source Selection is not match.\nDo you want to do it anyway?", MB_YESNO|MB_ICONWARNING)) return;
	}*/
	
	SetValue();	
}

void CPeakingDlg::OnGetValue() 
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	CheckSrcMatch(m_bCheckSrcMatch, m_nPeakingSrcSel);
	if (!m_bCheckSrcMatch)
	{
		if (IDYES != AfxMessageBox("Source Selection is not match.\nDo you want to do it anyway?", MB_YESNO|MB_ICONWARNING)) return;
	}

	GetValue();
}

void CPeakingDlg::OnApplyAll() 
{
	if (IDYES!=AfxMessageBox("Do you want to apply the setting to all source?",MB_YESNO|MB_ICONQUESTION)) return;

	int i, j;

	for (j = 0; j < 3; j++)
	{
		for (i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
		{
			m_nFilter[j][i] = m_nFilter[j][m_nPeakingSrcIdxSel];
			memcpy(&m_pk[j][i], &m_pk[j][m_nPeakingSrcIdxSel], nDataSize);

			memcpy(m_bAlphaEnable[j][i], m_bAlphaEnable[j][m_nPeakingSrcIdxSel], sizeof(BOOL)*8);
			memcpy(m_dAlpha[j][i], m_dAlpha[j][m_nPeakingSrcIdxSel], sizeof(double)*8);
		}
	}

}

void CPeakingDlg::SetPeakingRange()
{
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H1))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H2))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H3))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H4))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H5))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H6))->SetScrollRange(-1024, 1023, TRUE);
#ifdef K6
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H7))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H8))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H9))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H10))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H11))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H12))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SPARE_H1))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SPARE_H2))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SPARE_H3))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SPARE_H4))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SPARE_H5))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SPARE_H6))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TWO_COEF_TH))->SetScrollRange(-1024, 1023, TRUE);
#endif
	
}

void CPeakingDlg::SetPeakingScroll()
{
	char szText[32];


#ifdef K6
	int nH1 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH1;
	int nH2 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH2;
	int nH3 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH3;
	int nH4 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH4;
	int nH5 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH5;
	int nH6 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH6;
	int nH7 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH7;
	int nH8 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH8;
	int nH9 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH9;
	int nH10 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH10;
	int nH11 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH11;
	int nH12 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH12;

	int nSPareH1 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nSpareH1;
	int nSPareH2 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nSpareH2;
	int nSPareH3 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nSpareH3;
	int nSPareH4 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nSpareH4;
	int nSPareH5 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nSpareH5;
	int nSPareH6 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nSpareH6;

	int nCoeffTh = m_pk[m_nRes][m_nPeakingSrcIdxSel].two_coeff_th;
	m_chkTwoFilter.SetCheck(m_pk[m_nRes][m_nPeakingSrcIdxSel].two_coeff_th);
	m_cmbShootMode.SetCurSel(m_pk[m_nRes][m_nPeakingSrcIdxSel].shoot_ctrl_mode);
	sprintf(szText, "%d", nH1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H1))->SetScrollPos(nH1);
	SetDlgItemText(IDC_EDIT_H1, szText);
	sprintf(szText, "%d", nH2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H2))->SetScrollPos(nH2);
	SetDlgItemText(IDC_EDIT_H2, szText);
	sprintf(szText, "%d", nH3);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H3))->SetScrollPos(nH3);
	SetDlgItemText(IDC_EDIT_H3, szText);
	sprintf(szText, "%d", nH4);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H4))->SetScrollPos(nH4);
	SetDlgItemText(IDC_EDIT_H4, szText);
	sprintf(szText, "%d", nH5);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H5))->SetScrollPos(nH5);
	SetDlgItemText(IDC_EDIT_H5, szText);
	sprintf(szText, "%d", nH6);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H6))->SetScrollPos(nH6);
	SetDlgItemText(IDC_EDIT_H6, szText);

	sprintf(szText, "%d", nH7);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H7))->SetScrollPos(nH7);
	SetDlgItemText(IDC_EDIT_H7, szText);
	sprintf(szText, "%d", nH8);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H8))->SetScrollPos(nH8);
	SetDlgItemText(IDC_EDIT_H8, szText);
	sprintf(szText, "%d", nH9);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H9))->SetScrollPos(nH9);
	SetDlgItemText(IDC_EDIT_H9, szText);
	sprintf(szText, "%d", nH10);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H10))->SetScrollPos(nH10);
	SetDlgItemText(IDC_EDIT_H10, szText);
	sprintf(szText, "%d", nH11);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H11))->SetScrollPos(nH11);
	SetDlgItemText(IDC_EDIT_H11, szText);
	sprintf(szText, "%d", nH12);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H12))->SetScrollPos(nH12);
	SetDlgItemText(IDC_EDIT_H12, szText);

	sprintf(szText, "%d", nSPareH1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SPARE_H1))->SetScrollPos(nSPareH1);
	SetDlgItemText(IDC_EDIT_SH1, szText);
	sprintf(szText, "%d", nSPareH2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SPARE_H2))->SetScrollPos(nSPareH2);
	SetDlgItemText(IDC_EDIT_SH2, szText);
	sprintf(szText, "%d", nSPareH3);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SPARE_H3))->SetScrollPos(nSPareH3);
	SetDlgItemText(IDC_EDIT_SH3, szText);
	sprintf(szText, "%d", nSPareH4);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SPARE_H4))->SetScrollPos(nSPareH4);
	SetDlgItemText(IDC_EDIT_SH4, szText);
	sprintf(szText, "%d", nSPareH5);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SPARE_H5))->SetScrollPos(nSPareH5);
	SetDlgItemText(IDC_EDIT_SH5, szText);
	sprintf(szText, "%d", nSPareH6);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SPARE_H6))->SetScrollPos(nSPareH6);
	SetDlgItemText(IDC_EDIT_SH6, szText);

	sprintf(szText, "%d", nCoeffTh);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TWO_COEF_TH))->SetScrollPos(nCoeffTh);
	SetDlgItemText(IDC_EDIT_TWO_COEF_TH, szText);
	
#else
	int nH1 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH1;
	int nH2 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH2;
	int nH3 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH3;
	int nH4 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH4;
	int nH5 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH5;
	int nH6 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH6;
	sprintf(szText, "%d", nH1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H1))->SetScrollPos(nH1);
	SetDlgItemText(IDC_EDIT_H1, szText);
	sprintf(szText, "%d", nH2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H2))->SetScrollPos(nH2);
	SetDlgItemText(IDC_EDIT_H2, szText);
	sprintf(szText, "%d", nH3);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H3))->SetScrollPos(nH3);
	SetDlgItemText(IDC_EDIT_H3, szText);
	sprintf(szText, "%d", nH4);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H4))->SetScrollPos(nH4);
	SetDlgItemText(IDC_EDIT_H4, szText);
	sprintf(szText, "%d", nH5);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H5))->SetScrollPos(nH5);
	SetDlgItemText(IDC_EDIT_H5, szText);
	sprintf(szText, "%d", nH6);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H6))->SetScrollPos(nH6);
	SetDlgItemText(IDC_EDIT_H6, szText);
#endif // K6

	SetPeakingScrollEnable();
}

void CPeakingDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int iPos = pScrollBar->GetScrollPos();
	int iID = pScrollBar->GetDlgCtrlID();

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
			iPos=nPos;
			break;
		case SB_ENDSCROLL:
			break;
		default:
			;
	}
	pScrollBar->SetScrollPos(iPos);
#ifdef K6
	switch (pScrollBar->GetDlgCtrlID())
	{
	case IDC_SCROLLBAR_H1:
		m_pkCur.nH1 = m_pkCustom.nH1 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH1 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_H2:
		m_pkCur.nH2 = m_pkCustom.nH2 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH2 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_H3:
		m_pkCur.nH3 = m_pkCustom.nH3 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH3 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_H4:
		m_pkCur.nH4 = m_pkCustom.nH4 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH4 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_H5:
		m_pkCur.nH5 = m_pkCustom.nH5 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH5 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_H6:
		m_pkCur.nH6 = m_pkCustom.nH6 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH6 = pScrollBar->GetScrollPos();

	case IDC_SCROLLBAR_H7:
		m_pkCur.nH7 = m_pkCustom.nH7 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH7 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_H8:
		m_pkCur.nH8 = m_pkCustom.nH8 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH8 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_H9:
		m_pkCur.nH9 = m_pkCustom.nH9 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH9 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_H10:
		m_pkCur.nH10 = m_pkCustom.nH10 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH10 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_H11:
		m_pkCur.nH11 = m_pkCustom.nH11 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH11 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_H12:
		m_pkCur.nH12 = m_pkCustom.nH12 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH12 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_SPARE_H1:
		m_pkCur.nSpareH1 = m_pkCustom.nSpareH1 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nSpareH1 = pScrollBar->GetScrollPos();

	case IDC_SCROLLBAR_SPARE_H2:
		m_pkCur.nSpareH2 = m_pkCustom.nSpareH2 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nSpareH2 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_SPARE_H3:
		m_pkCur.nSpareH3 = m_pkCustom.nSpareH3 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nSpareH3 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_SPARE_H4:
		m_pkCur.nSpareH4 = m_pkCustom.nSpareH4 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nSpareH4 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_SPARE_H5:
		m_pkCur.nSpareH5 = m_pkCustom.nSpareH5 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nSpareH5 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_SPARE_H6:
		m_pkCur.nSpareH6 = m_pkCustom.nSpareH6 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nSpareH6 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_TWO_COEF_TH:
		m_pkCur.two_coeff_th = m_pkCustom.two_coeff_th = m_pk[m_nRes][m_nPeakingSrcIdxSel].two_coeff_th = pScrollBar->GetScrollPos();
		break;
	default:
		;
	}
#else
	switch (pScrollBar->GetDlgCtrlID())
	{
	case IDC_SCROLLBAR_H1:
		m_pkCur.nH1 = m_pkCustom.nH1 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH1 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_H2:
		m_pkCur.nH2 = m_pkCustom.nH2 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH2 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_H3:
		m_pkCur.nH3 = m_pkCustom.nH3 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH3 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_H4:
		m_pkCur.nH4 = m_pkCustom.nH4 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH4 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_H5:
		m_pkCur.nH5 = m_pkCustom.nH5 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH5 = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_H6:
		m_pkCur.nH6 = m_pkCustom.nH6 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH6 = pScrollBar->GetScrollPos();

		break;
	default:
		;
	}
#endif

	SetPeakingScroll();
	DrawPeaking();
	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
	
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CPeakingDlg::SetPeakingScrollEnable()
{
	int i;
	BOOL bEnable;

#ifndef CUSTOMER
	bEnable = m_ctrlRadioFilterCustom.GetCheck();
	GetDlgItem(IDC_SCROLLBAR_H1)->EnableWindow(bEnable);
	GetDlgItem(IDC_SCROLLBAR_H2)->EnableWindow(bEnable);
	GetDlgItem(IDC_SCROLLBAR_H3)->EnableWindow(bEnable);
	GetDlgItem(IDC_SCROLLBAR_H4)->EnableWindow(bEnable);
	GetDlgItem(IDC_SCROLLBAR_H5)->EnableWindow(bEnable);
	GetDlgItem(IDC_SCROLLBAR_H6)->EnableWindow(bEnable);
#ifdef K6
	GetDlgItem(IDC_SCROLLBAR_H7)->EnableWindow(bEnable);
	GetDlgItem(IDC_SCROLLBAR_H8)->EnableWindow(bEnable);
	GetDlgItem(IDC_SCROLLBAR_H9)->EnableWindow(bEnable);
	GetDlgItem(IDC_SCROLLBAR_H10)->EnableWindow(bEnable);
	GetDlgItem(IDC_SCROLLBAR_H11)->EnableWindow(bEnable);
	GetDlgItem(IDC_SCROLLBAR_H12)->EnableWindow(bEnable);
	
	GetDlgItem(IDC_SCROLLBAR_SPARE_H1)->EnableWindow(true);
	GetDlgItem(IDC_SCROLLBAR_SPARE_H2)->EnableWindow(true);
	GetDlgItem(IDC_SCROLLBAR_SPARE_H3)->EnableWindow(true);
	GetDlgItem(IDC_SCROLLBAR_SPARE_H4)->EnableWindow(true);
	GetDlgItem(IDC_SCROLLBAR_SPARE_H5)->EnableWindow(true);
	GetDlgItem(IDC_SCROLLBAR_SPARE_H6)->EnableWindow(true);
	
#endif
#endif

	bEnable = m_ctrlRadioFilterAlpha.GetCheck();
	GetDlgItem(IDC_SPIN_F_10)->EnableWindow(bEnable);
	GetDlgItem(IDC_SPIN_F_20)->EnableWindow(bEnable);
	GetDlgItem(IDC_SPIN_F_30)->EnableWindow(bEnable);
	GetDlgItem(IDC_SPIN_F_40)->EnableWindow(bEnable);
	GetDlgItem(IDC_SPIN_F_50)->EnableWindow(bEnable);
	GetDlgItem(IDC_SPIN_F_60)->EnableWindow(bEnable);
	GetDlgItem(IDC_SPIN_F_70)->EnableWindow(bEnable);
	GetDlgItem(IDC_SPIN_F_80)->EnableWindow(bEnable);
	GetDlgItem(IDC_SPIN_F_90)->EnableWindow(bEnable);
	for (i = 0; i < 9; i++)
	{
		m_chkFilter[i]->EnableWindow(bEnable);
	}
	GetDlgItem(IDC_RICHEDIT_RANGE_CHECK)->EnableWindow(bEnable);
	GetDlgItem(IDC_BTN_LOAD_ALPHA)->EnableWindow(bEnable);
	GetDlgItem(IDC_BTN_SAVE_ALPHA)->EnableWindow(bEnable);
	
}

BOOL CPeakingDlg::CalcPeakingAlpha()
{
	int i;
	char szText[32];
	double dH1 = 0, dH2 = 0, dH3 = 0, dH4 = 0, dH5 = 0, dH6 = 0, dH7 = 0, dH8 = 0, dH9 = 0, dH10 = 0, dH11 = 0, dH12 = 0;
#ifdef K6
	PEAKING_K6 pkAlpha;
#else
	PEAKING pkAlpha;
#endif // K6



	for (i = 0; i < 9; i++)
	{
		m_bAlphaEnable[m_nRes][m_nPeakingSrcIdxSel][i] = m_chkFilter[i]->GetCheck()?TRUE:FALSE;
		m_edtFilter[i]->GetWindowText(szText, 32);
		double dAlpha = m_dAlpha[m_nRes][m_nPeakingSrcIdxSel][i] = atof(szText);
		if (m_bAlphaEnable[m_nRes][m_nPeakingSrcIdxSel][i])
		{
			dH1 += (dAlpha*st_nFilter_y_h1[i]);
			dH2 += (dAlpha*st_nFilter_y_h2[i]);
			dH3 += (dAlpha*st_nFilter_y_h3[i]);
			dH4 += (dAlpha*st_nFilter_y_h4[i]);
			dH5 += (dAlpha*st_nFilter_y_h5[i]);
			dH6 += (dAlpha*st_nFilter_y_h6[i]);
#ifdef K6
			dH7 += (dAlpha * st_nFilter_y_h7[i]);
			dH8 += (dAlpha * st_nFilter_y_h8[i]);
			dH9 += (dAlpha * st_nFilter_y_h9[i]);
			dH10 += (dAlpha * st_nFilter_y_h10[i]);
			dH11 += (dAlpha * st_nFilter_y_h11[i]);
			dH12 += (dAlpha * st_nFilter_y_h12[i]);
#endif // K6
			
		}
	}

	pkAlpha.nH1 = (int) (dH1*16);
	pkAlpha.nH2 = (int) (dH2*16);
	pkAlpha.nH3 = (int) (dH3*16);
	pkAlpha.nH4 = (int) (dH4*16);
	pkAlpha.nH5 = (int) (dH5*16);
	pkAlpha.nH6 = (int) (dH6*16);
#ifdef K6
	pkAlpha.nH7 = (int)(dH7 * 16);
	pkAlpha.nH8 = (int)(dH8 * 16);
	pkAlpha.nH9 = (int)(dH9 * 16);
	pkAlpha.nH10 = (int)(dH10 * 16);
	pkAlpha.nH11 = (int)(dH11 * 16);
	pkAlpha.nH12 = (int)(dH12 * 16);
#endif // K6

	
	if (pkAlpha.nH1 > 1023 || pkAlpha.nH1 < -1024 || pkAlpha.nH2 > 1023 || pkAlpha.nH2 < -1024 ||
	pkAlpha.nH3 > 1023 || pkAlpha.nH3 < -1024 || pkAlpha.nH4 > 1023 || pkAlpha.nH4 < -1024 ||
	pkAlpha.nH5 > 1023 || pkAlpha.nH5 < -1024 || pkAlpha.nH6 > 1023 || pkAlpha.nH6 < -1024)
	{
		SetDlgItemText(IDC_RICHEDIT_RANGE_CHECK, "NG");
		((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_RANGE_CHECK))->SetBackgroundColor(FALSE, RGB(255,0,0));
		AfxMessageBox("Out of Range!!");
		return FALSE;
	}
	else
	{
		SetDlgItemText(IDC_RICHEDIT_RANGE_CHECK, "OK");
		((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_RANGE_CHECK))->SetBackgroundColor(FALSE, RGB(0,255,0));
		memcpy(&m_pkAlpha, &pkAlpha, nDataSize);
		memcpy(&m_pk[m_nRes][m_nPeakingSrcIdxSel], &m_pkAlpha, nDataSize);
		memcpy(&m_pkCur, &m_pkAlpha, nDataSize);
		SetPeakingScroll();
		DrawPeaking();
		if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
		return TRUE;
	}
	

}

void CPeakingDlg::OnRadioAlpha() 
{
	CalcPeakingAlpha();
}

void CPeakingDlg::OnDeltaposSpinF10(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

	char szText[32];
	m_edtFilter[0]->GetWindowText(szText, 32);
	sprintf_s(szText, "%.1lf", atof(szText)-pNMUpDown->iDelta*0.1);
	m_edtFilter[0]->SetWindowText(szText);

	CalcPeakingAlpha();
	
	*pResult = 0;
}

void CPeakingDlg::OnDeltaposSpinF20(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

	char szText[32];
	m_edtFilter[1]->GetWindowText(szText, 32);
	sprintf_s(szText, "%.1lf", atof(szText)-pNMUpDown->iDelta*0.1);
	m_edtFilter[1]->SetWindowText(szText);

	CalcPeakingAlpha();	

	*pResult = 0;
}

void CPeakingDlg::OnDeltaposSpinF30(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

	char szText[32];
	m_edtFilter[2]->GetWindowText(szText, 32);
	sprintf_s(szText, "%.1lf", atof(szText)-pNMUpDown->iDelta*0.1);
	m_edtFilter[2]->SetWindowText(szText);

	CalcPeakingAlpha();
	
	*pResult = 0;
}

void CPeakingDlg::OnDeltaposSpinF40(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

	char szText[32];
	m_edtFilter[3]->GetWindowText(szText, 32);
	sprintf_s(szText, "%.1lf", atof(szText)-pNMUpDown->iDelta*0.1);
	m_edtFilter[3]->SetWindowText(szText);

	CalcPeakingAlpha();
	
	*pResult = 0;
}

void CPeakingDlg::OnDeltaposSpinF50(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

	char szText[32];
	m_edtFilter[4]->GetWindowText(szText, 32);
	sprintf_s(szText, "%.1lf", atof(szText)-pNMUpDown->iDelta*0.1);
	m_edtFilter[4]->SetWindowText(szText);

	CalcPeakingAlpha();
	
	*pResult = 0;
}

void CPeakingDlg::OnDeltaposSpinF60(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

	char szText[32];
	m_edtFilter[5]->GetWindowText(szText, 32);
	sprintf_s(szText, "%.1lf", atof(szText)-pNMUpDown->iDelta*0.1);
	m_edtFilter[5]->SetWindowText(szText);

	CalcPeakingAlpha();
	
	*pResult = 0;
}

void CPeakingDlg::OnDeltaposSpinF70(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

	char szText[32];
	m_edtFilter[6]->GetWindowText(szText, 32);
	sprintf_s(szText, "%.1lf", atof(szText)-pNMUpDown->iDelta*0.1);
	m_edtFilter[6]->SetWindowText(szText);

	CalcPeakingAlpha();
	
	*pResult = 0;
}

void CPeakingDlg::OnDeltaposSpinF80(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

	char szText[32];
	m_edtFilter[7]->GetWindowText(szText, 32);
	sprintf_s(szText, "%.1lf", atof(szText)-pNMUpDown->iDelta*0.1);
	m_edtFilter[7]->SetWindowText(szText);

	CalcPeakingAlpha();

	*pResult = 0;
}

void CPeakingDlg::OnSaveAlpha() 
{
	CFileDialog dlg(FALSE, "ini", "Peaking Alpha Setting", OFN_OVERWRITEPROMPT, "Peaking Alpha Setting Files (*.ini)|*.ini|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		TCHAR szINIPath[MAX_PATH];
		TCHAR szDefault[MAX_PATH];
		TCHAR szKey[MAX_PATH], szStr[MAX_PATH];
		sprintf_s(szDefault, _T(""));
		TCHAR szDefinition[3][64] = {"480", "720", "1080"};
		char cStart = 'a';
		int i, j, k;

		sprintf_s(szINIPath, _T("%s"), (LPCTSTR)dlg.GetPathName());

		for(k=0; k<MAP_SRCINDEX_MAX_NUM; k++)
		{
			for (i=0; i<8; i++)
			{
				for (j=0; j<3; j++)
				{
					sprintf_s(szStr, _T("%d"), m_bAlphaEnable[j][k][i]);
					sprintf_s(szKey, _T("Filter_%c_Enable_%s"), cStart+i, szDefinition[j]);
					WritePrivateProfileString(g_szMapSrcIdx[k], szKey, szStr, szINIPath);

					sprintf_s(szStr, _T("%.1lf"), m_dAlpha[j][k][i]);
					sprintf_s(szKey, _T("Filter_%c_Alpha_%s"), cStart+i, szDefinition[j]);
					WritePrivateProfileString(g_szMapSrcIdx[k], szKey, szStr, szINIPath);
				}
			}
		}

	}
}

void CPeakingDlg::OnLoadAlpha() 
{
	CFileDialog dlg(TRUE, "ini", "Peaking Alpha Setting", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, "Peaking Alpha Setting Files (*.ini)|*.ini|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		TCHAR szINIPath[MAX_PATH], szText[MAX_PATH];
		TCHAR szDefault[MAX_PATH];
		TCHAR szKey[MAX_PATH], szStr[MAX_PATH];
		sprintf_s(szDefault, _T(""));
		TCHAR szDefinition[3][64] = {"480", "720", "1080"};
		char cStart = 'a';
		int i, j, k;

		sprintf_s(szINIPath, _T("%s"), (LPCTSTR)dlg.GetPathName());

		for (i=0; i<8; i++)
		{
			for(k=0; k<MAP_SRCINDEX_MAX_NUM; k++)
			{
				for (j=0; j<3; j++)
				{
					sprintf_s(szKey, _T("Filter_%c_Enable_%s"), cStart+i, szDefinition[j]);
					if (GetPrivateProfileString(g_szMapSrcIdx[k], szKey, szDefault, szStr, MAX_PATH, szINIPath))
						m_bAlphaEnable[j][k][i] = (_tcstoul(szStr, 0, (szStr[1]=='x')?16:10))?TRUE:FALSE;
					sprintf_s(szKey, _T("Filter_%c_Alpha_%s"), cStart+i, szDefinition[j]);
					if (GetPrivateProfileString(g_szMapSrcIdx[k], szKey, szDefault, szStr, MAX_PATH, szINIPath))
						m_dAlpha[j][k][i] = atof(szStr);
				}
			}
			m_chkFilter[i]->SetCheck(m_bAlphaEnable[m_nRes][m_nPeakingSrcIdxSel][i]);
			sprintf_s(szText, _T("%.1lf"), m_dAlpha[m_nRes][m_nPeakingSrcIdxSel][i]);
			m_edtFilter[i]->SetWindowText(szText);
		}

		CalcPeakingAlpha();
	}
}

void CPeakingDlg::OnReset() 
{
	int nSel = 0;

	if (m_nRes == RES_SD) nSel = 7;
	else if (m_nRes == RES_MD) nSel = 3;
	else if (m_nRes == RES_HD) nSel = 2;
	else if (m_nRes == RES_CUR) return;

	m_nFilter[m_nRes][m_nPeakingSrcIdxSel] = nSel;

	if (nSel != 0)
	{
		m_pk[m_nRes][m_nPeakingSrcIdxSel].nH1 = st_nFilter_y_h1[nSel]*16;
		m_pk[m_nRes][m_nPeakingSrcIdxSel].nH2 = st_nFilter_y_h2[nSel]*16;
		m_pk[m_nRes][m_nPeakingSrcIdxSel].nH3 = st_nFilter_y_h3[nSel]*16;
		m_pk[m_nRes][m_nPeakingSrcIdxSel].nH4 = st_nFilter_y_h4[nSel]*16;
		m_pk[m_nRes][m_nPeakingSrcIdxSel].nH5 = st_nFilter_y_h5[nSel]*16;
		m_pk[m_nRes][m_nPeakingSrcIdxSel].nH6 = st_nFilter_y_h6[nSel]*16;
		m_pk[m_nRes][m_nPeakingSrcIdxSel].nH7 = st_nFilter_y_h1[nSel] * 16;
		m_pk[m_nRes][m_nPeakingSrcIdxSel].nH8 = st_nFilter_y_h2[nSel] * 16;
		m_pk[m_nRes][m_nPeakingSrcIdxSel].nH9 = st_nFilter_y_h3[nSel] * 16;
		m_pk[m_nRes][m_nPeakingSrcIdxSel].nH10 = st_nFilter_y_h4[nSel] * 16;
		m_pk[m_nRes][m_nPeakingSrcIdxSel].nH11 = st_nFilter_y_h5[nSel] * 16;
		m_pk[m_nRes][m_nPeakingSrcIdxSel].nH12 = st_nFilter_y_h6[nSel] * 16;
		
	}
	else
	{
		m_pk[m_nRes][m_nPeakingSrcIdxSel].nH1 = -136;
		m_pk[m_nRes][m_nPeakingSrcIdxSel].nH2 = 58;
		m_pk[m_nRes][m_nPeakingSrcIdxSel].nH3 = -11;
		m_pk[m_nRes][m_nPeakingSrcIdxSel].nH4 = 5;
		m_pk[m_nRes][m_nPeakingSrcIdxSel].nH5 = 5;
		m_pk[m_nRes][m_nPeakingSrcIdxSel].nH6 = 5;
	}

	memcpy(&m_pkCur, &m_pk[m_nRes][m_nPeakingSrcIdxSel], nDataSize);


	

	SetDlgItem();
	SetPeakingScroll();

	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetValue();
}

void CPeakingDlg::ApplyData(int nIndex)
{
	int i;
	for (i=0; i<3; i++)
	{
		m_nFilter[i][nIndex] = m_nFilter[i][m_nPeakingSrcIdxSel];

		memcpy(&m_pk[i][nIndex], &m_pk[i][m_nPeakingSrcIdxSel], nDataSize);
		memcpy(m_bAlphaEnable[i][nIndex], m_bAlphaEnable[i][m_nPeakingSrcIdxSel], sizeof(BOOL)*8);
		memcpy(m_dAlpha[i][nIndex], m_dAlpha[i][m_nPeakingSrcIdxSel], sizeof(double)*8);
	}
}

void CPeakingDlg::OnApplyTo() 
{
	int i;
	CMenu SubMenu;
	SubMenu.CreatePopupMenu();

	InitialCMenuMapSrc(&SubMenu, m_bySrcIndex, 100);

	POINT curPos;
	::GetCursorPos(&curPos);

	int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);

	if (nSelection >= 100 && nSelection <= (100+MAP_SRCINDEX_MAX_NUM))
	{
		int nIndex = nSelection-100;
		if (nIndex == MAP_SRCINDEX_MAX_NUM)
		{
			for (i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
			{
				if (i == m_nPeakingSrcIdxSel) continue;
				ApplyData(i);
			}
		}
		else
		{
			ApplyData(nIndex);
		}
	}
}

void CPeakingDlg::OnSave() 
{
	int i, j;

	TCHAR szINI[MAX_PATH], szDefault[MAX_PATH];
	TCHAR szKey[MAX_PATH], szStr[MAX_PATH];
	TCHAR szDefinition[3][16] = {"sd", "md", "hd"};
	sprintf_s(szDefault, _T(""));

	CFileDialog dlg(FALSE, "pkd", "PeakingData", OFN_OVERWRITEPROMPT, "Peaking Data Files (*.pkd)|*.pkd|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		sprintf_s(szINI, _T("%s"), (LPCTSTR)dlg.GetPathName());
		for (j=0; j<MAP_SRCINDEX_MAX_NUM; j++)
		{
			for (i=0; i<3; i++)
			{
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h1"), szDefinition[i]);
				sprintf_s(szStr, _T("%d"), m_pk[i][j].nH1);
				WritePrivateProfileString(g_szMapSrcIdx[j], szKey, szStr, szINI);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h2"), szDefinition[i]);
				sprintf_s(szStr, _T("%d"), m_pk[i][j].nH2);
				WritePrivateProfileString(g_szMapSrcIdx[j], szKey, szStr, szINI);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h3"), szDefinition[i]);
				sprintf_s(szStr, _T("%d"), m_pk[i][j].nH3);
				WritePrivateProfileString(g_szMapSrcIdx[j], szKey, szStr, szINI);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h4"), szDefinition[i]);
				sprintf_s(szStr, _T("%d"), m_pk[i][j].nH4);
				WritePrivateProfileString(g_szMapSrcIdx[j], szKey, szStr, szINI);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h5"), szDefinition[i]);
				sprintf_s(szStr, _T("%d"), m_pk[i][j].nH5);
				WritePrivateProfileString(g_szMapSrcIdx[j], szKey, szStr, szINI);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h6"), szDefinition[i]);
				sprintf_s(szStr, _T("%d"), m_pk[i][j].nH6);
				WritePrivateProfileString(g_szMapSrcIdx[j], szKey, szStr, szINI);
#ifdef K6
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h7"), szDefinition[i]);
				sprintf_s(szStr, _T("%d"), m_pk[i][j].nH7);
				WritePrivateProfileString(g_szMapSrcIdx[j], szKey, szStr, szINI);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h8"), szDefinition[i]);
				sprintf_s(szStr, _T("%d"), m_pk[i][j].nH8);
				WritePrivateProfileString(g_szMapSrcIdx[j], szKey, szStr, szINI);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h9"), szDefinition[i]);
				sprintf_s(szStr, _T("%d"), m_pk[i][j].nH9);
				WritePrivateProfileString(g_szMapSrcIdx[j], szKey, szStr, szINI);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h10"), szDefinition[i]);
				sprintf_s(szStr, _T("%d"), m_pk[i][j].nH10);
				WritePrivateProfileString(g_szMapSrcIdx[j], szKey, szStr, szINI);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h11"), szDefinition[i]);
				sprintf_s(szStr, _T("%d"), m_pk[i][j].nH11);
				WritePrivateProfileString(g_szMapSrcIdx[j], szKey, szStr, szINI);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h12"), szDefinition[i]);
				sprintf_s(szStr, _T("%d"), m_pk[i][j].nH12);
				WritePrivateProfileString(g_szMapSrcIdx[j], szKey, szStr, szINI);
#endif
				
			}
		}
	}
	
}

void CPeakingDlg::OnLoad() 
{
	int i, j;

	TCHAR szINI[MAX_PATH], szDefault[MAX_PATH];
	TCHAR szKey[MAX_PATH], szStr[MAX_PATH];
	TCHAR szDefinition[3][16] = {"sd", "md", "hd"};
	sprintf_s(szDefault, _T(""));

	CFileDialog dlg(TRUE, "pkd", "PeakingData", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, "Peaking Data Files (*.pkd)|*.pkd|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		sprintf_s(szINI, _T("%s"), (LPCTSTR)dlg.GetPathName());
		for (j=0; j<MAP_SRCINDEX_MAX_NUM; j++)
		{
			for (i=0; i<3; i++)
			{
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h1"), szDefinition[i]);
				if (GetPrivateProfileString(g_szMapSrcIdx[j], szKey, szDefault, szStr, MAX_PATH, szINI))
					m_pk[i][j].nH1 = _tcstoul(szStr, 0, (szStr[1]=='x')?16:10);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h2"), szDefinition[i]);
				if (GetPrivateProfileString(g_szMapSrcIdx[j], szKey, szDefault, szStr, MAX_PATH, szINI))
					m_pk[i][j].nH2 = _tcstoul(szStr, 0, (szStr[1]=='x')?16:10);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h3"), szDefinition[i]);
				if (GetPrivateProfileString(g_szMapSrcIdx[j], szKey, szDefault, szStr, MAX_PATH, szINI))
					m_pk[i][j].nH3 = _tcstoul(szStr, 0, (szStr[1]=='x')?16:10);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h4"), szDefinition[i]);
				if (GetPrivateProfileString(g_szMapSrcIdx[j], szKey, szDefault, szStr, MAX_PATH, szINI))
					m_pk[i][j].nH4 = _tcstoul(szStr, 0, (szStr[1]=='x')?16:10);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h5"), szDefinition[i]);
				if (GetPrivateProfileString(g_szMapSrcIdx[j], szKey, szDefault, szStr, MAX_PATH, szINI))
					m_pk[i][j].nH5 = _tcstoul(szStr, 0, (szStr[1]=='x')?16:10);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h6"), szDefinition[i]);
				if (GetPrivateProfileString(g_szMapSrcIdx[j], szKey, szDefault, szStr, MAX_PATH, szINI))
					m_pk[i][j].nH6 = _tcstoul(szStr, 0, (szStr[1]=='x')?16:10);
#ifdef K6
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h7"), szDefinition[i]);
				if (GetPrivateProfileString(g_szMapSrcIdx[j], szKey, szDefault, szStr, MAX_PATH, szINI))
					m_pk[i][j].nH7 = _tcstoul(szStr, 0, (szStr[1] == 'x') ? 16 : 10);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h8"), szDefinition[i]);
				if (GetPrivateProfileString(g_szMapSrcIdx[j], szKey, szDefault, szStr, MAX_PATH, szINI))
					m_pk[i][j].nH8 = _tcstoul(szStr, 0, (szStr[1] == 'x') ? 16 : 10);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h9"), szDefinition[i]);
				if (GetPrivateProfileString(g_szMapSrcIdx[j], szKey, szDefault, szStr, MAX_PATH, szINI))
					m_pk[i][j].nH9 = _tcstoul(szStr, 0, (szStr[1] == 'x') ? 16 : 10);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h10"), szDefinition[i]);
				if (GetPrivateProfileString(g_szMapSrcIdx[j], szKey, szDefault, szStr, MAX_PATH, szINI))
					m_pk[i][j].nH10 = _tcstoul(szStr, 0, (szStr[1] == 'x') ? 16 : 10);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h11"), szDefinition[i]);
				if (GetPrivateProfileString(g_szMapSrcIdx[j], szKey, szDefault, szStr, MAX_PATH, szINI))
					m_pk[i][j].nH11 = _tcstoul(szStr, 0, (szStr[1] == 'x') ? 16 : 10);
				sprintf_s(szKey, _T("VIP_var_%s_dpy_filter_y_h12"), szDefinition[i]);
				if (GetPrivateProfileString(g_szMapSrcIdx[j], szKey, szDefault, szStr, MAX_PATH, szINI))
					m_pk[i][j].nH12 = _tcstoul(szStr, 0, (szStr[1] == 'x') ? 16 : 10);
#endif // K6
			}
		}
		memcpy(&m_pkCur, &m_pk[m_nRes][m_nPeakingSrcIdxSel], nDataSize);
		SetDlgItem();
		SetPeakingScroll();
	}
}

void CPeakingDlg::OnBtnPeakingSetIndex() 
{
	CComboBox *pCombo = (CComboBox *)GetDlgItem(IDC_COMBO_PEAKING_SRC);
	int nIndex = GetDlgItemInt(IDC_EDIT_PEAKING_SRC_INDEX);

	if (nIndex >= MAP_SRCINDEX_MAX_NUM)
	{
		AfxMessageBox("we only have 0~7 tables!! retry again.");
		return;
	}
	m_bySrcIndex[m_nPeakingSrcSel] = nIndex;
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nPeakingSrcSel);
}

CString CPeakingDlg::GetXmlPath() {
	CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST, _T("Sharpness Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
	if (IDOK != dlg.DoModal())
	{
		return "";
	}
	return dlg.GetPathName();
}

void CPeakingDlg::OnBTNDPYPEAKINGImportValue() 
{
	char xmlPath[MAX_PATH] = "";
	if (g_CFrmConnect->m_bTvConnect) {
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING, 100, "From File");
		SubMenu.AppendMenu(MF_STRING, 101, "From Current TV");

		POINT curPos;
		::GetCursorPos(&curPos);

		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD, curPos.x, curPos.y, this, NULL);

		switch (nSelection)
		{
		case 100:
			strcpy(xmlPath, GetXmlPath());
			break;
		case 101:
			if (IDOK == AfxMessageBox("It will take several time, OK?", MB_OKCANCEL))
			{
				//获取当前PC的配置
				char g_szXmldic[MAX_PATH];
				GetExeFilePath(g_szXmldic, "", MAX_PATH);
				_tcscat(g_szXmldic, _T("\\template"));
				CString g_strXmldic(g_szXmldic);
#ifdef K6
				system("adb pull /mnt/vendor/prodnv/enhance / " + g_strXmldic); 
#else
				system("adb pull /mnt/vendor/enhance " + g_strXmldic);
#endif // K6

				//检测文件是否存在
				strcpy(xmlPath, g_szXmldic);
				_tcscat(xmlPath, _T("\\enhance\\Sharpness.xml"));
				if (FILE* file = fopen(xmlPath, "r")) {
					fclose(file);
				}
				else {
					AfxMessageBox("Get TV Sharpness XML Failed!");
					return;
				}
			}
			break;
		}
	}
	else {
		strcpy(xmlPath, GetXmlPath());
	}

	USES_CONVERSION;
	xml_document doc;
	if (!doc.load_file(xmlPath)) { //加载xml文件
        AfxMessageBox(_T("Import Sharpness Parameter Fail!"));
		return;
    }
	
	//root
	xml_node root = doc.child("root");
	
	//enhance
	xml_node enhance = root.first_child();
	sharpnessVersion.nMajorVersion = atoi(enhance.attribute("major_version").value());
	enhance = enhance.next_sibling();
	char* ptr;
	sharpnessVersion.version = strtoul(enhance.attribute("version").value(),&ptr, 10);

	//input_mapping_table
	xml_node mode_node = root.child("mode");
	xml_node source_node;
	for(int srcidx = 0; srcidx < MAP_SRC_NUM; srcidx++)
	{
		source_node = mode_node.find_child_by_attribute("source","Name",g_szMapSrc[srcidx]);

		xml_node paramnode = source_node.first_child();//ds_sharpness
		g_pDSSharpness->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();//dpy_sharpness
		g_pSharpness->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();//hor_sharpness
		g_pHSharpness->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPreDCTI->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPreDLTI->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPostDCTI->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPostDLTI->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPost2DSharp->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPeakLTICb->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pPeaking->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gDpyTop->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gDpyTop->m_Peaking_DLTI_CB_Src_to_Table_Map_array[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gDpyTop->m_Peaking_DLTI_CR_Src_to_Table_Map_array[srcidx] = atoi(paramnode.attribute("DecValue").value());
	}
	xml_node tab_node = mode_node.next_sibling();
	for(int tabidx = 0; tabidx<MAP_SRCINDEX_MAX_NUM; tabidx++)
	{
		//for memc
		xml_node memc_node;
		for (int i = 0; i < 2; i++) {
			if (i == 0) {
				memc_node = tab_node.find_child_by_attribute("type", "Name", "Non_Memc");
				g_pHSharpness->ImportXml(memc_node, tabidx);			 //hor_sharpness
				g_pPeaking->ImportXml(memc_node, tabidx);              //peaking_filter
				gDpyTop->ImportXml(memc_node, tabidx);			//dpy_top
			}
			else {
				memc_node = tab_node.find_child_by_attribute("type", "Name", "Memc");
			}
			//暂时只有ds读取memc
			g_pDSSharpness->ImportXml(memc_node, tabidx, i);          //ds_sharpness
			g_pSharpness->ImportXml(memc_node, tabidx, i);           //dpy_sharpness
			g_pSLRSharpness->ImportXml(memc_node, tabidx, i); 		 //slr_sharpness
		}
		tab_node = tab_node.next_sibling();
	}

	CComboBox *pCombo = (CComboBox *)GetDlgItem(IDC_COMBO_PEAKING_SRC);
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nPeakingSrcSel);

	CComboBox* pComboSrcIndex = (CComboBox*)GetDlgItem(IDC_COMBO_PEAKING_SRC_INDEX);
	InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
	pComboSrcIndex->SetCurSel(m_nPeakingSrcIdxSel);
	SetDlgItemInt(IDC_EDIT_PEAKING_SRC_INDEX, m_bySrcIndex[m_nPeakingSrcSel]);

	m_nPeakingSrcIdxSel = m_bySrcIndex[m_nPeakingSrcSel];
	memcpy(&m_pkCur, &m_pk[m_nRes][m_nPeakingSrcIdxSel], sizeof(PEAKING));
	SetDlgItem();
	SetPeakingScroll();
	AfxMessageBox(_T("Import Sharpness Parameter Successed!"));

}

void CPeakingDlg::OnBTNDPYPEAKINGExportValue() 
{	
	CFileDialog dlg(FALSE, _T("xml"), _T("Sharpness.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("Sharpness Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
	if(IDOK != dlg.DoModal())
    {
        AfxMessageBox(_T("Export Sharpness Parameter Fail!"));
		return;
    }
	xml_document doc;
	//declaration
	xml_node declaration_node = doc.append_child(pugi::node_declaration);
	declaration_node.append_attribute("version") = "1.0";
	declaration_node.append_attribute("encoding") = "UTF-8";
	declaration_node.append_attribute("standalone") = "no";
	//root
	pugi::xml_node root = doc.append_child("root");

	xml_node enhance0 = root.append_child("enhance");
	enhance0.append_attribute("major_version") = sharpnessVersion.nMajorVersion;

	xml_node enhance1 = root.append_child("enhance");
	enhance1.append_attribute("version") = GetCurrentTimeByMinite();

	//input_mapping_table
	xml_node input_mapping_table_node = root.append_child("mode");
	input_mapping_table_node.append_attribute("Name")="input_mapping_table";
	xml_node source_node,param_node;

	for(int srcidx = 0; srcidx< MAP_SRC_NUM; srcidx++)
	{
		source_node = input_mapping_table_node.append_child("source");
		source_node.append_attribute("Name") = g_szMapSrc[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "ds_sharpness";
		param_node.append_attribute("DecValue") = g_pDSSharpness->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "dpy_sharpness";
		param_node.append_attribute("DecValue") = g_pSharpness->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "hor_sharpness";
		param_node.append_attribute("DecValue") = g_pHSharpness->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "pre_dcti";
		param_node.append_attribute("DecValue") = gPreDCTI->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "pre_dlti";
		param_node.append_attribute("DecValue") = gPreDLTI->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "post_dcti";
		param_node.append_attribute("DecValue") = gPostDCTI->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "post_dlti";
		param_node.append_attribute("DecValue") = gPostDLTI->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "sharpness_2d";
		param_node.append_attribute("DecValue") = gPost2DSharp->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "peaking_lti";
		param_node.append_attribute("DecValue") = gPeakLTI->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "peaking_lti_cb";
		param_node.append_attribute("DecValue") = gPeakLTICb->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "peaking_lti_cr";
		param_node.append_attribute("DecValue") = gPeakLTICr->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "peaking_filter";
		param_node.append_attribute("DecValue") = g_pPeaking->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "dpy_sharpness_top";
		param_node.append_attribute("DecValue") = gDpyTop->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "dpy_sharpness_top_cb";
		param_node.append_attribute("DecValue") = gDpyTop->m_Peaking_DLTI_CB_Src_to_Table_Map_array[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "dpy_sharpness_top_cr";
		param_node.append_attribute("DecValue") = gDpyTop->m_Peaking_DLTI_CR_Src_to_Table_Map_array[srcidx];

	}
	xml_node tab_node;
	for(int tabidx = 0; tabidx< MAP_SRCINDEX_MAX_NUM; tabidx++)
	{
		tab_node = root.append_child("table");
		tab_node.append_attribute("Name") = tablist[tabidx].c_str();
		//for memc
		xml_node memc_node;
		for (int i = 0; i < 2; i++) {
			if (i == 0) {
				memc_node = tab_node.append_child("type");//no_memec
				memc_node.append_attribute("Name") = "Non_Memc";
			}
			else {
				memc_node = tab_node.append_child("type");//memec
				memc_node.append_attribute("Name") = "Memc";
			}
			g_pDSSharpness->ExportXml(memc_node, tabidx, i);          //ds_sharpness
			g_pSharpness->ExportXml(memc_node, tabidx, i);          //dpy_sharpness
			g_pHSharpness->ExportXml(memc_node, tabidx);           //Hor_sharpness
			g_pSLRSharpness->ExportXml(memc_node, tabidx, i);          //slR_sharpness
			g_pPeaking->ExportXml(memc_node, tabidx);              //dpy_peaking
			gDpyTop->ExportXml(memc_node, tabidx);              //dpy_top
		}
	}
	
	//Save Xml file
	AfxMessageBox(_T("Export Sharpness Parameter Successed!"));
    doc.save_file(dlg.GetPathName());
}

void CPeakingDlg::ExportXml(xml_node tab_node, int tabidx)
{
	//peaking_filter
	xml_node peaking_filter= tab_node.append_child("mode");
	peaking_filter.append_attribute("Name") = "peaking_filter";

	//sd
	xml_node format= peaking_filter.append_child("format");
	format.append_attribute("mode") = "sd";

	xml_node filter_h1= format.append_child("param");
	filter_h1.append_attribute("Name") = "filter_h1";
	filter_h1.append_attribute("DecValue") = m_pk[0][tabidx].nH1;

	xml_node filter_h2= format.append_child("param");
	filter_h2.append_attribute("Name") = "filter_h2";
	filter_h2.append_attribute("DecValue") = m_pk[0][tabidx].nH2;

	xml_node filter_h3= format.append_child("param");
	filter_h3.append_attribute("Name") = "filter_h3";
	filter_h3.append_attribute("DecValue") = m_pk[0][tabidx].nH3;

	xml_node filter_h4= format.append_child("param");
	filter_h4.append_attribute("Name") = "filter_h4";
	filter_h4.append_attribute("DecValue") = m_pk[0][tabidx].nH4;

	xml_node filter_h5= format.append_child("param");
	filter_h5.append_attribute("Name") = "filter_h5";
	filter_h5.append_attribute("DecValue") = m_pk[0][tabidx].nH5;

	xml_node filter_h6= format.append_child("param");
	filter_h6.append_attribute("Name") = "filter_h6";
	filter_h6.append_attribute("DecValue") = m_pk[0][tabidx].nH6;

#ifdef K6
	xml_node filter_h7 = format.append_child("param");
	filter_h7.append_attribute("Name") = "filter_h7";
	filter_h7.append_attribute("DecValue") = m_pk[0][tabidx].nH7;

	xml_node filter_h8 = format.append_child("param");
	filter_h8.append_attribute("Name") = "filter_h8";
	filter_h8.append_attribute("DecValue") = m_pk[0][tabidx].nH8;

	xml_node filter_h9 = format.append_child("param");
	filter_h9.append_attribute("Name") = "filter_h9";
	filter_h9.append_attribute("DecValue") = m_pk[0][tabidx].nH9;

	xml_node filter_h10 = format.append_child("param");
	filter_h10.append_attribute("Name") = "filter_h10";
	filter_h10.append_attribute("DecValue") = m_pk[0][tabidx].nH10;

	xml_node filter_h11 = format.append_child("param");
	filter_h11.append_attribute("Name") = "filter_h11";
	filter_h11.append_attribute("DecValue") = m_pk[0][tabidx].nH11;

	xml_node filter_h12 = format.append_child("param");
	filter_h12.append_attribute("Name") = "filter_h12";
	filter_h12.append_attribute("DecValue") = m_pk[0][tabidx].nH12;

	xml_node two_filter = format.append_child("param");
	two_filter.append_attribute("Name") = "two_filter";
	two_filter.append_attribute("DecValue") = m_pk[0][tabidx].two_filter;

	xml_node shoot_ctrl_mode = format.append_child("param");
	shoot_ctrl_mode.append_attribute("Name") = "shoot_ctrl_mode";
	shoot_ctrl_mode.append_attribute("DecValue") = m_pk[0][tabidx].shoot_ctrl_mode;

	xml_node two_coeff_th = format.append_child("param");
	two_coeff_th.append_attribute("Name") = "two_filter";
	two_coeff_th.append_attribute("DecValue") = m_pk[0][tabidx].two_filter;

	xml_node spare_h1 = format.append_child("param");
	spare_h1.append_attribute("Name") = "spare_h1";
	spare_h1.append_attribute("DecValue") = m_pk[0][tabidx].nSpareH1;

	xml_node spare_h2 = format.append_child("param");
	spare_h2.append_attribute("Name") = "spare_h2";
	spare_h2.append_attribute("DecValue") = m_pk[0][tabidx].nSpareH2;

	xml_node spare_h3 = format.append_child("param");
	spare_h3.append_attribute("Name") = "spare_h3";
	spare_h3.append_attribute("DecValue") = m_pk[0][tabidx].nSpareH3;

	xml_node spare_h4 = format.append_child("param");
	spare_h4.append_attribute("Name") = "spare_h4";
	spare_h4.append_attribute("DecValue") = m_pk[0][tabidx].nSpareH4;

	xml_node spare_h5 = format.append_child("param");
	spare_h5.append_attribute("Name") = "spare_h5";
	spare_h5.append_attribute("DecValue") = m_pk[0][tabidx].nSpareH5;

	xml_node spare_h6 = format.append_child("param");
	spare_h6.append_attribute("Name") = "spare_h6";
	spare_h6.append_attribute("DecValue") = m_pk[0][tabidx].nSpareH6;
#endif
	//hd
	format= peaking_filter.append_child("format");
	format.append_attribute("mode") = "hd";
	
	filter_h1= format.append_child("param");
	filter_h1.append_attribute("Name") = "filter_h1";
	filter_h1.append_attribute("DecValue") = m_pk[1][tabidx].nH1;
	
	filter_h2= format.append_child("param");
	filter_h2.append_attribute("Name") = "filter_h2";
	filter_h2.append_attribute("DecValue") = m_pk[1][tabidx].nH2;
	
	filter_h3= format.append_child("param");
	filter_h3.append_attribute("Name") = "filter_h3";
	filter_h3.append_attribute("DecValue") = m_pk[1][tabidx].nH3;
	
	filter_h4= format.append_child("param");
	filter_h4.append_attribute("Name") = "filter_h4";
	filter_h4.append_attribute("DecValue") = m_pk[1][tabidx].nH4;
	
	filter_h5= format.append_child("param");
	filter_h5.append_attribute("Name") = "filter_h5";
	filter_h5.append_attribute("DecValue") = m_pk[1][tabidx].nH5;
	
	filter_h6= format.append_child("param");
	filter_h6.append_attribute("Name") = "filter_h6";
	filter_h6.append_attribute("DecValue") = m_pk[1][tabidx].nH6;
#ifdef K6
	filter_h7 = format.append_child("param");
	filter_h7.append_attribute("Name") = "filter_h7";
	filter_h7.append_attribute("DecValue") = m_pk[1][tabidx].nH7;

	filter_h8 = format.append_child("param");
	filter_h8.append_attribute("Name") = "filter_h8";
	filter_h8.append_attribute("DecValue") = m_pk[1][tabidx].nH8;

	filter_h9 = format.append_child("param");
	filter_h9.append_attribute("Name") = "filter_h9";
	filter_h9.append_attribute("DecValue") = m_pk[1][tabidx].nH9;

	filter_h10 = format.append_child("param");
	filter_h10.append_attribute("Name") = "filter_h10";
	filter_h10.append_attribute("DecValue") = m_pk[1][tabidx].nH10;

	filter_h11 = format.append_child("param");
	filter_h11.append_attribute("Name") = "filter_h11";
	filter_h11.append_attribute("DecValue") = m_pk[1][tabidx].nH11;

	filter_h12 = format.append_child("param");
	filter_h12.append_attribute("Name") = "filter_h12";
	filter_h12.append_attribute("DecValue") = m_pk[1][tabidx].nH12;

	two_filter = format.append_child("param");
	two_filter.append_attribute("Name") = "two_filter";
	two_filter.append_attribute("DecValue") = m_pk[1][tabidx].two_filter;

	shoot_ctrl_mode = format.append_child("param");
	shoot_ctrl_mode.append_attribute("Name") = "shoot_ctrl_mode";
	shoot_ctrl_mode.append_attribute("DecValue") = m_pk[1][tabidx].shoot_ctrl_mode;

	two_coeff_th = format.append_child("param");
	two_coeff_th.append_attribute("Name") = "two_filter";
	two_coeff_th.append_attribute("DecValue") = m_pk[1][tabidx].two_filter;

	spare_h1 = format.append_child("param");
	spare_h1.append_attribute("Name") = "spare_h1";
	spare_h1.append_attribute("DecValue") = m_pk[1][tabidx].nSpareH1;

	spare_h2 = format.append_child("param");
	spare_h2.append_attribute("Name") = "spare_h2";
	spare_h2.append_attribute("DecValue") = m_pk[1][tabidx].nSpareH2;

	spare_h3 = format.append_child("param");
	spare_h3.append_attribute("Name") = "spare_h3";
	spare_h3.append_attribute("DecValue") = m_pk[1][tabidx].nSpareH3;

	spare_h4 = format.append_child("param");
	spare_h4.append_attribute("Name") = "spare_h4";
	spare_h4.append_attribute("DecValue") = m_pk[1][tabidx].nSpareH4;

	spare_h5 = format.append_child("param");
	spare_h5.append_attribute("Name") = "spare_h5";
	spare_h5.append_attribute("DecValue") = m_pk[1][tabidx].nSpareH5;

	spare_h6 = format.append_child("param");
	spare_h6.append_attribute("Name") = "spare_h6";
	spare_h6.append_attribute("DecValue") = m_pk[1][tabidx].nSpareH6;
#endif
	//uhd
	format= peaking_filter.append_child("format");
	format.append_attribute("mode") = "uhd";
	
	filter_h1= format.append_child("param");
	filter_h1.append_attribute("Name") = "filter_h1";
	filter_h1.append_attribute("DecValue") = m_pk[2][tabidx].nH1;
	
	filter_h2= format.append_child("param");
	filter_h2.append_attribute("Name") = "filter_h2";
	filter_h2.append_attribute("DecValue") = m_pk[2][tabidx].nH2;
	
	filter_h3= format.append_child("param");
	filter_h3.append_attribute("Name") = "filter_h3";
	filter_h3.append_attribute("DecValue") = m_pk[2][tabidx].nH3;
	
	filter_h4= format.append_child("param");
	filter_h4.append_attribute("Name") = "filter_h4";
	filter_h4.append_attribute("DecValue") = m_pk[2][tabidx].nH4;
	
	filter_h5= format.append_child("param");
	filter_h5.append_attribute("Name") = "filter_h5";
	filter_h5.append_attribute("DecValue") = m_pk[2][tabidx].nH5;
	
	filter_h6= format.append_child("param");
	filter_h6.append_attribute("Name") = "filter_h6";
	filter_h6.append_attribute("DecValue") = m_pk[2][tabidx].nH6;

#ifdef K6

	filter_h7 = format.append_child("param");
	filter_h7.append_attribute("Name") = "filter_h7";
	filter_h7.append_attribute("DecValue") = m_pk[2][tabidx].nH7;

	filter_h8 = format.append_child("param");
	filter_h8.append_attribute("Name") = "filter_h8";
	filter_h8.append_attribute("DecValue") = m_pk[2][tabidx].nH8;

	filter_h9 = format.append_child("param");
	filter_h9.append_attribute("Name") = "filter_h9";
	filter_h9.append_attribute("DecValue") = m_pk[2][tabidx].nH9;

	filter_h10 = format.append_child("param");
	filter_h10.append_attribute("Name") = "filter_h10";
	filter_h10.append_attribute("DecValue") = m_pk[2][tabidx].nH10;

	filter_h11 = format.append_child("param");
	filter_h11.append_attribute("Name") = "filter_h11";
	filter_h11.append_attribute("DecValue") = m_pk[2][tabidx].nH11;

	filter_h12 = format.append_child("param");
	filter_h12.append_attribute("Name") = "filter_h12";
	filter_h12.append_attribute("DecValue") = m_pk[2][tabidx].nH12;

	two_filter = format.append_child("param");
	two_filter.append_attribute("Name") = "two_filter";
	two_filter.append_attribute("DecValue") = m_pk[2][tabidx].two_filter;

	shoot_ctrl_mode = format.append_child("param");
	shoot_ctrl_mode.append_attribute("Name") = "shoot_ctrl_mode";
	shoot_ctrl_mode.append_attribute("DecValue") = m_pk[2][tabidx].shoot_ctrl_mode;

	two_coeff_th = format.append_child("param");
	two_coeff_th.append_attribute("Name") = "two_filter";
	two_coeff_th.append_attribute("DecValue") = m_pk[2][tabidx].two_filter;

	spare_h1 = format.append_child("param");
	spare_h1.append_attribute("Name") = "spare_h1";
	spare_h1.append_attribute("DecValue") = m_pk[2][tabidx].nSpareH1;

	spare_h2 = format.append_child("param");
	spare_h2.append_attribute("Name") = "spare_h2";
	spare_h2.append_attribute("DecValue") = m_pk[2][tabidx].nSpareH2;

	spare_h3 = format.append_child("param");
	spare_h3.append_attribute("Name") = "spare_h3";
	spare_h3.append_attribute("DecValue") = m_pk[2][tabidx].nSpareH3;

	spare_h4 = format.append_child("param");
	spare_h4.append_attribute("Name") = "spare_h4";
	spare_h4.append_attribute("DecValue") = m_pk[2][tabidx].nSpareH4;

	spare_h5 = format.append_child("param");
	spare_h5.append_attribute("Name") = "spare_h5";
	spare_h5.append_attribute("DecValue") = m_pk[2][tabidx].nSpareH5;

	spare_h6 = format.append_child("param");
	spare_h6.append_attribute("Name") = "spare_h6";
	spare_h6.append_attribute("DecValue") = m_pk[2][tabidx].nSpareH6;
#endif
}

void CPeakingDlg::ImportXml(xml_node tab_node, int tabidx)
{
	//peaking_filter
	xml_node peaking_filter = tab_node.find_child_by_attribute("mode", "Name", "peaking_filter");

	
	//sd
	xml_node format= peaking_filter.first_child();
	
	xml_node paramnode = format.first_child();
	m_pk[0][tabidx].nH1 = atoi(paramnode.attribute("DecValue").value());//filter_h1
	
	paramnode = paramnode.next_sibling();
	m_pk[0][tabidx].nH2 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[0][tabidx].nH3 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[0][tabidx].nH4 = atoi(paramnode.attribute("DecValue").value());//filter_h4

	paramnode = paramnode.next_sibling();
	m_pk[0][tabidx].nH5 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[0][tabidx].nH6 = atoi(paramnode.attribute("DecValue").value());
#ifdef K6
	m_pk[0][tabidx].nH7 = atoi(paramnode.attribute("DecValue").value());//filter_h1

	paramnode = paramnode.next_sibling();
	m_pk[0][tabidx].nH8 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[0][tabidx].nH9 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[0][tabidx].nH10 = atoi(paramnode.attribute("DecValue").value());//filter_h4

	paramnode = paramnode.next_sibling();
	m_pk[0][tabidx].nH11 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[0][tabidx].nH12 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[0][tabidx].two_filter = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[0][tabidx].shoot_ctrl_mode = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[0][tabidx].two_coeff_th = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[0][tabidx].nSpareH1 = atoi(paramnode.attribute("DecValue").value());//filter_h1

	paramnode = paramnode.next_sibling();
	m_pk[0][tabidx].nSpareH2 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[0][tabidx].nSpareH3 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[0][tabidx].nSpareH4 = atoi(paramnode.attribute("DecValue").value());//filter_h4

	paramnode = paramnode.next_sibling();
	m_pk[0][tabidx].nSpareH5 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[0][tabidx].nSpareH6 = atoi(paramnode.attribute("DecValue").value());
#endif // K6
	//hd
	format= format.next_sibling();
	
	paramnode = format.first_child();
	m_pk[1][tabidx].nH1 = atoi(paramnode.attribute("DecValue").value());//filter_h1
	
	paramnode = paramnode.next_sibling();
	m_pk[1][tabidx].nH2 = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	m_pk[1][tabidx].nH3 = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	m_pk[1][tabidx].nH4 = atoi(paramnode.attribute("DecValue").value());//filter_h4
	
	paramnode = paramnode.next_sibling();
	m_pk[1][tabidx].nH5 = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	m_pk[1][tabidx].nH6 = atoi(paramnode.attribute("DecValue").value());
#ifdef K6
	m_pk[1][tabidx].nH7 = atoi(paramnode.attribute("DecValue").value());//filter_h1

	paramnode = paramnode.next_sibling();
	m_pk[1][tabidx].nH8 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[1][tabidx].nH9 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[1][tabidx].nH10 = atoi(paramnode.attribute("DecValue").value());//filter_h4

	paramnode = paramnode.next_sibling();
	m_pk[1][tabidx].nH11 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[1][tabidx].nH12 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[1][tabidx].two_filter = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[1][tabidx].shoot_ctrl_mode = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[1][tabidx].two_coeff_th = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[1][tabidx].nSpareH1 = atoi(paramnode.attribute("DecValue").value());//filter_h1

	paramnode = paramnode.next_sibling();
	m_pk[1][tabidx].nSpareH2 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[1][tabidx].nSpareH3 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[1][tabidx].nSpareH4 = atoi(paramnode.attribute("DecValue").value());//filter_h4

	paramnode = paramnode.next_sibling();
	m_pk[1][tabidx].nSpareH5 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[1][tabidx].nSpareH6 = atoi(paramnode.attribute("DecValue").value());
#endif // K6
	//uhd
	format= format.next_sibling();
	
	paramnode = format.first_child();
	m_pk[2][tabidx].nH1 = atoi(paramnode.attribute("DecValue").value());//filter_h1
	
	paramnode = paramnode.next_sibling();
	m_pk[2][tabidx].nH2 = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	m_pk[2][tabidx].nH3 = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	m_pk[2][tabidx].nH4 = atoi(paramnode.attribute("DecValue").value());//filter_h4
	
	paramnode = paramnode.next_sibling();
	m_pk[2][tabidx].nH5 = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	m_pk[2][tabidx].nH6 = atoi(paramnode.attribute("DecValue").value());

#ifdef K6
	m_pk[2][tabidx].nH7 = atoi(paramnode.attribute("DecValue").value());//filter_h1

	paramnode = paramnode.next_sibling();
	m_pk[2][tabidx].nH8 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[2][tabidx].nH9 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[2][tabidx].nH10 = atoi(paramnode.attribute("DecValue").value());//filter_h4

	paramnode = paramnode.next_sibling();
	m_pk[2][tabidx].nH11 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[2][tabidx].nH12 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[2][tabidx].two_filter = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[2][tabidx].shoot_ctrl_mode = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[2][tabidx].two_coeff_th = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[2][tabidx].nSpareH1 = atoi(paramnode.attribute("DecValue").value());//filter_h1

	paramnode = paramnode.next_sibling();
	m_pk[2][tabidx].nSpareH2 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[2][tabidx].nSpareH3 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[2][tabidx].nSpareH4 = atoi(paramnode.attribute("DecValue").value());//filter_h4

	paramnode = paramnode.next_sibling();
	m_pk[2][tabidx].nSpareH5 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_pk[2][tabidx].nSpareH6 = atoi(paramnode.attribute("DecValue").value());
#endif // K6

}


void CPeakingDlg::OnCbnSelchangeComboShootCtrlMode()
{
	// TODO: 在此添加控件通知处理程序代码
	m_pkCur.shoot_ctrl_mode = m_pkCustom.shoot_ctrl_mode = m_pk[m_nRes][m_nPeakingSrcIdxSel].shoot_ctrl_mode = m_cmbShootMode.GetCurSel();
}


void CPeakingDlg::OnBnClickedCheckTwoFilter()
{
	// TODO: 在此添加控件通知处理程序代码
	m_pkCur.two_filter = m_pkCustom.two_filter = m_pk[m_nRes][m_nPeakingSrcIdxSel].two_filter = m_chkTwoFilter.GetCheck();
}


void CPeakingDlg::OnDeltaposSpinF90(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	char szText[32];
	m_edtFilter[8]->GetWindowText(szText, 32);
	sprintf_s(szText, "%.1lf", atof(szText) - pNMUpDown->iDelta * 0.1);
	m_edtFilter[8]->SetWindowText(szText);

	CalcPeakingAlpha();

	*pResult = 0;
}
