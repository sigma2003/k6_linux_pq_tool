/*
*SPDX-FileContributor:  RANGE implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "RangeDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

double m_dTintAngle[33] = { -44.8, -42.0, -39.2, -36.4, -33.6, -30.8, -28.0, -25.2,
-22.4, -19.6, -16.8, -14.0, -11.2,  -8.4,  -5.6,  -2.8,     
0,
2.8,   5.6,   8.4,  11.2,  14.0,  16.8,  19.6,  22.4,
25.2,  28.0,  30.8,  33.6,  36.4,  39.2,  42.0,  44.8 };

char g_szTint[][8] = { "G16", "G15", "G14", "G13", "G12", "G11", "G10", "G9", 
"G8", "G7", "G6", "G5", "G4", "G3", "G2", "G1", "0", 
"R1", "R2", "R3", "R4", "R5", "R6", "R7", "R8", 
"R9", "R10", "R11", "R12", "R13", "R14", "R15", "R16" };

extern CFrmConnect *g_CFrmConnect;
CRangeDlg *g_pRange = NULL;
/////////////////////////////////////////////////////////////////////////////
// CRangeDlg dialog


CRangeDlg::CRangeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CRangeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CRangeDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	g_pRange = (CRangeDlg *)this;

	m_bCTSync = FALSE;
	m_bSync = FALSE;
	m_bStyle = FALSE;
	m_bModifiedValue = TRUE;
	m_bCheckSrcMatch = FALSE;
	m_nAdvItem = 0; // Contrast
	m_nGainBitSystem = 10;
	m_nOSDGainBitSystem = 10;
	m_nBiasBitSystem = 8;
	m_nOSDBiasBitSystem = 8;
	m_nLastChangeCtrlID = 0;
	m_bAllow2XGainMax = FALSE;

	InitialMapSrcIndex(m_bySrcIndex);
	m_nRangeSrcSel = 0;
	m_nRangeSrcIdxSel = m_bySrcIndex[m_nRangeSrcSel];

	InitialValue();
	LoadColorMatrixMapLib();
}

CRangeDlg::~CRangeDlg(){

	if(!pCmMap)
	{
		FreeLibrary(pCmMap);
	}

	return;
}
void CRangeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CRangeDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}

void CRangeDlg::LoadColorMatrixMapLib()
{
	char szPath[MAX_PATH] = {0};
	GetExeFilePath(szPath, "colormatrix_map.dll", MAX_PATH);
	pCmMap = LoadLibrary(szPath);
	if(NULL == pCmMap)
	{
		CString strErr;
		strErr.Format(_T("Cannot load ColorMatrixMap DLL (%s),ErrorCode=0x%X."), szPath,GetLastError());
		AfxMessageBox(strErr);
		return;

	}

	m_pfColormatrixValueMap = (pfColormatrixValueMap)GetProcAddress(pCmMap,"ColormatrixValueMap");
	if (!m_pfColormatrixValueMap)
	{
		CString strErr;
		strErr.Format(_T("Cannot load ColormatrixValueMap function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return;
	}
	m_pfgammaValueMap = (pfgammaValueMap)GetProcAddress(pCmMap,"gammaValueMap");
	if (!m_pfgammaValueMap)
	{
		CString strErr;
		strErr.Format(_T("Cannot load gammaValueMap function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return;
	}
	m_pfinit_colormatrix_buff = (pfinit_colormatrix_buff)GetProcAddress(pCmMap,"init_colormatrix_buff");
	if (!m_pfinit_colormatrix_buff)
	{
		CString strErr;
		strErr.Format(_T("Cannot load init_colormatrix_buff function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return;
	}
	m_pffree_colormatrix_buff = (pffree_colormatrix_buff)GetProcAddress(pCmMap,"free_colormatrix_buff");
	if (!m_pffree_colormatrix_buff)
	{
		CString strErr;
		strErr.Format(_T("Cannot load free_colormatrix_buff function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return;
	}
	m_pfinit_sharpness_buff = (pfinit_sharpness_buff)GetProcAddress(pCmMap,"init_sharpness_buff");
	if (!m_pfinit_sharpness_buff)
	{
		CString strErr;
		strErr.Format(_T("Cannot load init_sharpness_buff function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return;
	}
	m_ppffree_sharpness_buff = (pffree_sharpness_buff)GetProcAddress(pCmMap,"free_sharpness_buff");
	if (!m_ppffree_sharpness_buff)
	{
		CString strErr;
		strErr.Format(_T("Cannot load free_sharpness_buff function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return;
	}
	m_pfSharpnessValueMap = (pfSharpnessValueMap)GetProcAddress(pCmMap,"SharpnessValueMap");
	if (!m_pfSharpnessValueMap)
	{
		CString strErr;
		strErr.Format(_T("Cannot load SharpnessValueMap function (%s),ErrorCode=0x%X."),szPath,GetLastError());
		AfxMessageBox(strErr);
		return;
	}
}

BEGIN_MESSAGE_MAP(CRangeDlg, CDialog)
	//{{AFX_MSG_MAP(CRangeDlg)
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_BTN_SET_VALUE, OnSetValue)
	ON_BN_CLICKED(IDC_BTN_GET_VALUE, OnGetValue)
	ON_BN_CLICKED(IDC_BTN_RESET, OnReset)
	ON_BN_CLICKED(IDC_BTN_RANGE_SET_INDEX, OnBtnRangeSetIndex)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CRangeDlg message handlers

BOOL CRangeDlg::OnInitDialog() 
{
	CComboBox *pComboSrc = (CComboBox *)GetDlgItem(IDC_COMBO_RANGE_SRC);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_RANGE_SRC_INDEX);

	CDialog::OnInitDialog();

	((CComboBox*)GetDlgItem(IDC_COMBO_GAIN_BIT))->SetCurSel(m_nOSDGainBitSystem-6);
	SetMaxGainRange();
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BRIGHTNESS))->SetScrollRange(-1024, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SHARPNESS))->SetScrollRange(0, 127, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TINT))->SetScrollRange(0, 100, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_R))->SetScrollRange(-128, 127, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_G))->SetScrollRange(-128, 127, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_B))->SetScrollRange(-128, 127, TRUE);

	InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
	pComboSrcIndex->SetCurSel(m_nRangeSrcIdxSel);
	InitialComboMapSrc(pComboSrc, m_bySrcIndex, TRUE);
	pComboSrc->SetCurSel(m_nRangeSrcSel);
	SetDlgItemInt(IDC_EDIT_RANGE_SRC_INDEX, m_bySrcIndex[m_nRangeSrcSel]);

	((CButton*)GetDlgItem(IDC_CHECK_SYNC))->SetCheck(m_bSync);
	((CButton*)GetDlgItem(IDC_CHECK_CT_SYNC))->SetCheck(m_bCTSync);

	 ((CButton*)GetDlgItem(IDC_CHECK_2X_GAIN_MAX))->SetCheck(m_bAllow2XGainMax);

	((CComboBox*)GetDlgItem(IDC_COMBO_SHOW_STYLE))->SetCurSel(m_bStyle);
	((CComboBox*)GetDlgItem(IDC_COMBO_SHOW_VALUE))->SetCurSel(m_bModifiedValue);


	UpdateUI();
	SetStyleWndReadOnly();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CRangeDlg::SetMaxGainRange()
{
	int nMaxGainRange = (1<<(m_nOSDGainBitSystem+1))-1;
	nMaxGainRange = nMaxGainRange*(m_bAllow2XGainMax+1)+1;
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CONTRAST))->SetScrollRange(0, nMaxGainRange, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SATURATION))->SetScrollRange(0, nMaxGainRange, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_R))->SetScrollRange(0, nMaxGainRange, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_G))->SetScrollRange(0, nMaxGainRange, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_B))->SetScrollRange(0, nMaxGainRange, TRUE);
}

BOOL CRangeDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN)
	{
		if(pMsg->wParam==VK_ESCAPE) return TRUE;
		else if (pMsg->wParam == VK_RETURN)
		{
			ProcessEditCtrl(::GetDlgCtrlID(pMsg->hwnd));
		}
	}	
	
	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CRangeDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_RANGE_SRC_INDEX);

	switch (wNotify)
	{
		case CBN_SELCHANGE:
			if (nCtrlID == IDC_COMBO_RANGE_SRC_INDEX)
			{
				int nSel = pComboSrcIndex->GetCurSel();
				if (m_nRangeSrcIdxSel == nSel) break;
				m_nRangeSrcIdxSel = nSel;
				UpdateUI();

				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetRange();
			}
			else if (nCtrlID == IDC_COMBO_RANGE_SRC)
			{
				m_nRangeSrcSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
				SetDlgItemInt(IDC_EDIT_RANGE_SRC_INDEX, m_bySrcIndex[m_nRangeSrcSel]);
			}
			else if (nCtrlID == IDC_COMBO_SHOW_STYLE)
			{
				m_bStyle = ((CComboBox*)GetDlgItem(IDC_COMBO_SHOW_STYLE))->GetCurSel()?TRUE:FALSE;
				SetStyleWndReadOnly();
				UpdateUI();
			}

			else if (nCtrlID == IDC_COMBO_SHOW_VALUE)
			{
				m_bModifiedValue = ((CComboBox*)GetDlgItem(IDC_COMBO_SHOW_VALUE))->GetCurSel()?TRUE:FALSE;
				if (g_CFrmConnect->m_bTvConnect) GetRange();
			}
			else if (nCtrlID == IDC_COMBO_GAIN_BIT)
			{
				int nOldBit = m_nOSDGainBitSystem;
				m_nOSDGainBitSystem = ((CComboBox*)GetDlgItem(IDC_COMBO_GAIN_BIT))->GetCurSel()+6;
				if (nOldBit != m_nOSDGainBitSystem)
				{
					SetMaxGainRange();
					//ChangeGainBit(nOldBit, m_nOSDGainBitSystem);
				}
				UpdateUI();

			}
			break;
		case EN_CHANGE:
			m_nLastChangeCtrlID = nCtrlID;
			break;
		case EN_KILLFOCUS:
			if (m_nLastChangeCtrlID != nCtrlID) break;
			ProcessEditCtrl(nCtrlID);
			break;
		case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
			if (nCtrlID == 1)
				return TRUE;
			else if (nCtrlID == IDC_CHECK_SYNC)
			{
				m_bSync = ((CButton*)GetDlgItem(IDC_CHECK_SYNC))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) SetRange();
			}
			else if (nCtrlID == IDC_CHECK_2X_GAIN_MAX)
			{
				m_bAllow2XGainMax = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
				SetMaxGainRange();
			}
			break;
		case CBN_DROPDOWN:
			if (nCtrlID == IDC_COMBO_RANGE_SRC_INDEX)
			{
				InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, TRUE);
				pComboSrcIndex->SetCurSel(m_nRangeSrcIdxSel);
				AutoSetComboWidth(pComboSrcIndex, this);
			}
			break;
		case CBN_CLOSEUP:
			if (nCtrlID == IDC_COMBO_RANGE_SRC_INDEX)
			{
				int nIndex = pComboSrcIndex->GetCurSel();
				InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
				pComboSrcIndex->SetCurSel(nIndex);
			}
			break;
	}
	
	return CDialog::OnCommand(wParam, lParam);
}

void CRangeDlg::SetStyleWndReadOnly()
{
	int nCtrlID[] = {IDC_EDIT_CONTRAST, IDC_EDIT_BRIGHTNESS, IDC_EDIT_SATURATION, IDC_EDIT_SHARPNESS,
		IDC_EDIT_GAIN_R, IDC_EDIT_GAIN_G, IDC_EDIT_GAIN_B, 
		IDC_EDIT_OFFSET_R, IDC_EDIT_OFFSET_G, IDC_EDIT_OFFSET_B};

	int i;
	for (i = 0; i < sizeof(nCtrlID)/sizeof(int); i++)
	{
		((CEdit*)GetDlgItem(nCtrlID[i]))->SetReadOnly(m_bStyle);
	}

	((CEdit*)GetDlgItem(IDC_EDIT_TINT))->SetReadOnly(m_bStyle);
}

void CRangeDlg::ProcessEditCtrl(int nCtrlID)
{
	if (m_bStyle) return;

	CString str;
	RANGE_SET *range = &m_rangeForGet[m_nRangeSrcIdxSel];
	int nGainMax = (1<<(m_nOSDGainBitSystem+1))-1;
	nGainMax = nGainMax*(m_bAllow2XGainMax+1)+1;

	switch(nCtrlID)
	{
	case IDC_EDIT_CONTRAST:
		range->nContrast = max(0, min(GetDlgItemInt(nCtrlID), nGainMax));
		SetDlgItemInt(nCtrlID, range->nContrast);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CONTRAST))->SetScrollPos(range->nContrast);
		break;
	case IDC_EDIT_BRIGHTNESS:
		range->nBrightness = max(-128, min((int)GetDlgItemInt(nCtrlID), 127));
		SetDlgItemInt(nCtrlID, range->nBrightness);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BRIGHTNESS))->SetScrollPos(range->nBrightness);
		break;
	case IDC_EDIT_SATURATION:
		range->nSaturation = max(0, min(GetDlgItemInt(nCtrlID), nGainMax));
		SetDlgItemInt(nCtrlID, range->nSaturation);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SATURATION))->SetScrollPos(range->nSaturation);
		break;
	case IDC_EDIT_SHARPNESS:
		range->nSharpness = max(-128, min((int)GetDlgItemInt(nCtrlID), 127));
		SetDlgItemInt(nCtrlID, range->nSharpness);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SHARPNESS))->SetScrollPos(range->nSharpness);
		break;
	case IDC_EDIT_TINT:
		range->nTintGet = max(-128, min((int)GetDlgItemInt(nCtrlID), 127));
		SetDlgItemInt(nCtrlID, range->nTintGet);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TINT))->SetScrollPos(range->nTintGet);
		break;
	case IDC_EDIT_GAIN_R:
		range->nRGain = max(0, min(GetDlgItemInt(nCtrlID), nGainMax));
		SetDlgItemInt(nCtrlID, range->nRGain);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_R))->SetScrollPos(range->nRGain);
		break;
	case IDC_EDIT_GAIN_G:
		range->nGGain = max(0, min(GetDlgItemInt(nCtrlID), nGainMax));
		SetDlgItemInt(nCtrlID, range->nGGain);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_G))->SetScrollPos(range->nGGain);
		break;
	case IDC_EDIT_GAIN_B:
		range->nBGain = max(0, min(GetDlgItemInt(nCtrlID), nGainMax));
		SetDlgItemInt(nCtrlID, range->nBGain);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_B))->SetScrollPos(range->nBGain);
		break;
	case IDC_EDIT_OFFSET_R:
		range->nROffset = max(-128, min((int)GetDlgItemInt(nCtrlID), 127));
		SetDlgItemInt(nCtrlID, range->nROffset);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_R))->SetScrollPos(range->nROffset);
		break;
	case IDC_EDIT_OFFSET_G:
		range->nGOffset = max(-128, min((int)GetDlgItemInt(nCtrlID), 127));
		SetDlgItemInt(nCtrlID, range->nGOffset);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_G))->SetScrollPos(range->nGOffset);
		break;
	case IDC_EDIT_OFFSET_B:
		range->nBOffset = max(-128, min((int)GetDlgItemInt(nCtrlID), 127));
		SetDlgItemInt(nCtrlID, range->nBOffset);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_B))->SetScrollPos(range->nBOffset);
		break;
	}

	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetRange();

}

void CRangeDlg::InitialValue()
{
	int i;
	int nOSDGainBitBase = 1<<m_nOSDGainBitSystem;

	for (i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
	{
		m_rangeForGet[i].nContrast = m_rangeForGet[i].nSaturation = nOSDGainBitBase;
		m_rangeForGet[i].nBrightness = 0;
		m_rangeForGet[i].nSharpness = 64;
		m_rangeForGet[i].nTintGet = 50;
		m_rangeForGet[i].nRGain = m_rangeForGet[i].nGGain = m_rangeForGet[i].nBGain = nOSDGainBitBase;
		m_rangeForGet[i].nROffset = m_rangeForGet[i].nGOffset = m_rangeForGet[i].nBOffset = 0;
	}
}

void CRangeDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int iPos = pScrollBar->GetScrollPos();
	int iID = pScrollBar->GetDlgCtrlID();
	RANGE_SET *pRangeForGet = &m_rangeForGet[m_nRangeSrcIdxSel];

	switch(nSBCode)
	{
		case SB_LINERIGHT:
			iPos+=1;
			break;
		case SB_LINELEFT:
			iPos-=1;
			break;
		case SB_PAGERIGHT:
			iPos+=6;
			break;
		case SB_PAGELEFT:
			iPos-=6;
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

	switch(pScrollBar->GetDlgCtrlID())
	{
	case IDC_SCROLLBAR_CONTRAST:
		pRangeForGet->nContrast = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_BRIGHTNESS:
		pRangeForGet->nBrightness = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_SHARPNESS:
		pRangeForGet->nSharpness = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_SATURATION:
		pRangeForGet->nSaturation = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_TINT:
		pRangeForGet->nTintGet = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_GAIN_R:
		pRangeForGet->nRGain = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_OFFSET_R:
		pRangeForGet->nROffset = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_GAIN_G:
		pRangeForGet->nGGain = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_OFFSET_G:
		pRangeForGet->nGOffset = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_GAIN_B:
		pRangeForGet->nBGain = pScrollBar->GetScrollPos();
		break;
	case IDC_SCROLLBAR_OFFSET_B:
		pRangeForGet->nBOffset = pScrollBar->GetScrollPos();
		break;
	default:
		;
	}

	UpdateUI();
	if (g_CFrmConnect->m_bTvConnect && nSBCode == SB_ENDSCROLL && m_bSync) SetRange();

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CRangeDlg::SyncColorTempRange(RANGE_SET *range)
{
	range->nGGain = range->nBGain = range->nRGain;
	range->nGOffset = range->nBOffset = range->nROffset;
}

void CRangeDlg::SetHueScrollRange()
{
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TINT))->SetScrollRange(0, 100, TRUE);

}

void CRangeDlg::UpdateUI()
{
	char szText[32];

	RANGE_SET *range;

	range = &m_rangeForGet[m_nRangeSrcIdxSel];

	double dOSDGainBitSystem = 1<<m_nOSDGainBitSystem;


	if (m_bStyle) sprintf_s(szText, "%.3lf", range->nContrast/dOSDGainBitSystem);
	else sprintf_s(szText, "%d", range->nContrast);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CONTRAST))->SetScrollPos(range->nContrast);
	SetDlgItemText(IDC_EDIT_CONTRAST, szText);
	sprintf_s(szText, "%d", range->nBrightness);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BRIGHTNESS))->SetScrollPos(range->nBrightness);
	SetDlgItemText(IDC_EDIT_BRIGHTNESS, szText);
	if (m_bStyle) sprintf_s(szText, "%.3lf", range->nSaturation/dOSDGainBitSystem);
	else sprintf_s(szText, "%d", range->nSaturation);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SATURATION))->SetScrollPos(range->nSaturation);
	SetDlgItemText(IDC_EDIT_SATURATION, szText);
	SetHueScrollRange();
	sprintf_s(szText, "%d", range->nSharpness);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SHARPNESS))->SetScrollPos(range->nSharpness);
	SetDlgItemText(IDC_EDIT_SHARPNESS, szText);
	sprintf_s(szText, "%d", range->nTintGet);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TINT))->SetScrollPos(range->nTintGet);
	SetDlgItemText(IDC_EDIT_TINT, szText);

	if (m_bStyle) sprintf_s(szText, "%.3lf", range->nRGain/dOSDGainBitSystem);
	else sprintf_s(szText, "%d", range->nRGain);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_R))->SetScrollPos(range->nRGain);
	SetDlgItemText(IDC_EDIT_GAIN_R, szText);
	sprintf_s(szText, "%d", range->nROffset);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_R))->SetScrollPos(range->nROffset);
	SetDlgItemText(IDC_EDIT_OFFSET_R, szText);
	if (m_bStyle) sprintf_s(szText, "%.3lf", range->nGGain/dOSDGainBitSystem);
	else sprintf_s(szText, "%d", range->nGGain);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_G))->SetScrollPos(range->nGGain);
	SetDlgItemText(IDC_EDIT_GAIN_G, szText);
	sprintf_s(szText, "%d", range->nGOffset);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_G))->SetScrollPos(range->nGOffset);
	SetDlgItemText(IDC_EDIT_OFFSET_G, szText);
	if (m_bStyle) sprintf_s(szText, "%.3lf", range->nBGain/dOSDGainBitSystem);
	else sprintf_s(szText, "%d", range->nBGain);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_B))->SetScrollPos(range->nBGain);
	SetDlgItemText(IDC_EDIT_GAIN_B, szText);
	sprintf_s(szText, "%d", range->nBOffset);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_OFFSET_B))->SetScrollPos(range->nBOffset);
	SetDlgItemText(IDC_EDIT_OFFSET_B, szText);

	((CComboBox*)GetDlgItem(IDC_COMBO_GAIN_BIT))->SetCurSel(m_nOSDGainBitSystem-6);
	GetDlgItem(IDC_COMBO_GAIN_BIT)->EnableWindow(1);
}

void CRangeDlg::SetRange()
{
	SetRangeSW();
	return;
}

void CRangeDlg::SetDebug()
{
	return;
}

void CRangeDlg::SetRangeSW()
{
	RANGE_SET *range = &m_rangeForGet[m_nRangeSrcIdxSel];
	cm_reg cmDefault;
	
	//m_pfinit_colormatrix_buff(&m_CmData);
	m_pfinit_sharpness_buff(&m_SharpnessData);

	m_CmData.input = (struct colormatrix_para*)malloc(sizeof(struct colormatrix_para) * 2);
	m_CmData.output = (struct colormatrix_para*)malloc(sizeof(struct colormatrix_para) * 2);
	//pt_buff->pt_para = malloc(sizeof(struct range_data_t));
	m_CmData.cur_lut = (struct gamma_data_t*)malloc(sizeof(struct gamma_data_t) * 2);
	m_CmData.gamma_out = (struct gamma_data_t*)malloc(sizeof(struct gamma_data_t));

	INT nRet = 0;

	nRet = g_CFrmConnect->m_pfReadTuningModule(E_GAMMA, BSL_CMD_READ_TUNING_MODULE, m_CmData.cur_lut, sizeof(UINT32)*GAMMA_LEVEL_TOTAL);
	if (nRet != sizeof(UINT32)*GAMMA_LEVEL_TOTAL)
	{
		AfxMessageBox("Read GammaTable Failed For ImageQuality!");
		return;
	}
	nRet = g_CFrmConnect->m_pfReadTuningModule(E_ColorMatrixDefault, BSL_CMD_READ_TUNING_MODULE, &cmDefault, sizeof(cm_reg));
	if (nRet != sizeof(cm_reg))
	{
		AfxMessageBox("Read ColorMatrix Failed For ImageQuality!");
		return;
	}
	nRet = g_CFrmConnect->m_pfReadTuningModule(E_RANGE_SHARPNESS, BSL_CMD_READ_TUNING_MODULE, &m_SharpnessData.input, sizeof(SHARPNESS_DATA));
	if (nRet != sizeof(SHARPNESS_DATA))
	{
		AfxMessageBox("Read Sharpness DATA Failed For ImageQuality!");
		return;
	}

	nRet = g_CFrmConnect->m_pfReadTuningModule(E_DPY_SHARPNESS_MODE, BSL_CMD_READ_TUNING_MODULE, &m_SharpnessData.input_m, sizeof(SHARPNESS_MODE));
	if (nRet != sizeof(SHARPNESS_MODE))
	{
		AfxMessageBox("Read Sharpness MODE Failed For AIPQ!");
		return;
	}

	memcpy(m_CmData.input,&cmDefault.cmt,sizeof(COLOR_MATRIX));
	//memcpy(m_CmData.pt_para,range,sizeof(RANGE_SET));
	m_CmData.pt_para.brightness = range->nBrightness;
	m_CmData.pt_para.contrast = range->nContrast;
	m_CmData.pt_para.saturation  = range->nSaturation;
	m_CmData.pt_para.sharpness  = range->nSharpness;
	m_CmData.pt_para.hue = range->nTintGet;
	m_CmData.pt_para.ct_gain[0] = range->nRGain;
	m_CmData.pt_para.ct_gain[1] = range->nGGain;
	m_CmData.pt_para.ct_gain[2] = range->nBGain;
	m_CmData.pt_para.ct_bias[0] = range->nROffset;
	m_CmData.pt_para.ct_bias[1] = range->nGOffset;
	m_CmData.pt_para.ct_bias[2] = range->nBOffset;

	m_pfColormatrixValueMap(m_CmData.input,m_CmData.pt_para,m_CmData.output);//input_colormatrix
	m_pfgammaValueMap(m_CmData.cur_lut, m_CmData.pt_para,m_CmData.gamma_out);
	m_pfSharpnessValueMap(range->nSharpness, m_SharpnessData.input_m, m_SharpnessData.input, m_SharpnessData.output);
	memcpy(&m_ImgQualityReg.cm_out.cmt,m_CmData.output,sizeof(COLOR_MATRIX));
	m_ImgQualityReg.cm_out.cm_type = 1;
	memcpy(&m_ImgQualityReg.pt_para,&m_CmData.pt_para,sizeof(m_ImgQualityReg.pt_para));
	memcpy(&m_ImgQualityReg.gamma_out,m_CmData.gamma_out,sizeof(m_ImgQualityReg.gamma_out));
	memcpy(&m_ImgQualityReg.sharpness_out,m_SharpnessData.output,sizeof(m_ImgQualityReg.sharpness_out));
	nRet = g_CFrmConnect->m_pfWriteTuningModule(E_IMGQUALITY_SETVALUE, BSL_CMD_WRITE_TUNING_MODULE, &m_ImgQualityReg, sizeof(IMGQUALITY_REG));
	//m_pffree_colormatrix_buff(&m_CmData);
	free(m_CmData.output);
	m_CmData.output = NULL;
	free(m_CmData.input);
	m_CmData.input = NULL;
	free(m_CmData.cur_lut);
	m_CmData.cur_lut = NULL;
	free(m_CmData.gamma_out);
	m_CmData.gamma_out = NULL;
	m_ppffree_sharpness_buff(&m_SharpnessData);
	if (!nRet)
	{
		AfxMessageBox("Write ImageQuality Data Failed!");
		return;
	} else {
		AfxMessageBox("Write ImageQuality Data Successed!");
	}
}

void CRangeDlg::GetRange()
{
	GetRangeSW();
	return;
}

void CRangeDlg::GetRangeSW()// 
{
	RANGE_SET *range = &m_rangeForGet[m_nRangeSrcIdxSel];
	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_RANGE_DEFAULT, BSL_CMD_READ_TUNING_MODULE, &m_ImgQualityReg.pt_para, sizeof(RANGE_DATA));//Default
	if (nRet != sizeof(RANGE_DATA))
	{
		AfxMessageBox("Read Range Data Failed!");
		return;
	}

	range->nContrast = m_ImgQualityReg.pt_para.contrast;
	range->nBrightness = m_ImgQualityReg.pt_para.brightness;
	range->nSaturation = m_ImgQualityReg.pt_para.saturation;
	range->nSharpness = m_ImgQualityReg.pt_para.sharpness;
	range->nTintGet = m_ImgQualityReg.pt_para.hue;
	range->nRGain = m_ImgQualityReg.pt_para.ct_gain[0];
	range->nGGain = m_ImgQualityReg.pt_para.ct_gain[1];
	range->nBGain = m_ImgQualityReg.pt_para.ct_gain[2];
	range->nROffset = m_ImgQualityReg.pt_para.ct_bias[0];
	range->nGOffset = m_ImgQualityReg.pt_para.ct_bias[1];
	range->nBOffset = m_ImgQualityReg.pt_para.ct_bias[2];

	AfxMessageBox("Read Range Data Successed!");
	SetHueScrollRange();

	UpdateUI();
}

void CRangeDlg::OnSetValue() 
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	CheckSrcMatch(m_bCheckSrcMatch, m_nRangeSrcSel);
	if (!m_bCheckSrcMatch)
	{
		if (IDYES != AfxMessageBox("Source Selection is not match.\nDo you want to do it anyway?", MB_YESNO|MB_ICONWARNING)) return;
	}

	SetRange();
}

void CRangeDlg::OnGetValue() 
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	CheckSrcMatch(m_bCheckSrcMatch, m_nRangeSrcSel);
	if (!m_bCheckSrcMatch)
	{
		if (IDYES != AfxMessageBox("Source Selection is not match.\nDo you want to do it anyway?", MB_YESNO|MB_ICONWARNING)) return;
	}

	GetRange();
}

void CRangeDlg::OnReset() 
{
	int nOSDGainBitBase = 1<<m_nOSDGainBitSystem;
	RANGE_SET *pRangeSet;

	{
		pRangeSet = &m_rangeForGet[m_nRangeSrcIdxSel];
		pRangeSet->nContrast = pRangeSet->nSaturation = nOSDGainBitBase;
		pRangeSet->nBrightness = 0;
		pRangeSet->nTintGet = 50;
		pRangeSet->nRGain = pRangeSet->nGGain = pRangeSet->nBGain = nOSDGainBitBase;
		pRangeSet->nROffset = pRangeSet->nGOffset = pRangeSet->nBOffset = 0;
	}

	UpdateUI();
	if (g_CFrmConnect->m_bTvConnect && m_bSync) SetRange();
}

void CRangeDlg::ChangeGainBit(int nFrom, int nTo)
{
	int iStr, iSrc;

	int nFromBase = 1 << nFrom;
	int nToBase = 1 << nTo;

	for (iSrc=0; iSrc<MAP_SRCINDEX_MAX_NUM; iSrc++)
	{
		m_rangeForGet[iSrc].nContrast = m_rangeForGet[iSrc].nContrast*nToBase/nFromBase;
		m_rangeForGet[iSrc].nSaturation = m_rangeForGet[iSrc].nSaturation*nToBase/nFromBase;

		m_rangeForGet[iSrc].nRGain = m_rangeForGet[iSrc].nRGain*nToBase/nFromBase;
		m_rangeForGet[iSrc].nGGain = m_rangeForGet[iSrc].nGGain*nToBase/nFromBase;
		m_rangeForGet[iSrc].nBGain = m_rangeForGet[iSrc].nBGain*nToBase/nFromBase;
	}
	UpdateUI();
}

void CRangeDlg::OnBtnRangeSetIndex() 
{
	CComboBox *pCombo = (CComboBox *)GetDlgItem(IDC_COMBO_RANGE_SRC);
	int nIndex = GetDlgItemInt(IDC_EDIT_RANGE_SRC_INDEX);

	if (nIndex >= MAP_SRCINDEX_MAX_NUM)
	{
		AfxMessageBox("we only have 0~7 tables!! retry again.");
		return;
	}
	m_bySrcIndex[m_nRangeSrcSel] = nIndex;
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nRangeSrcSel);
}

