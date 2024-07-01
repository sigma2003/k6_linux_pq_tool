/*
*SPDX-FileContributor:  DebugPage1 implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "DebugDlgPage1.h"
#include "Connect.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern HUE HueSetting[];
extern HUE HueSettingFull[];
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CDebugDlgPage1 dialog


CDebugDlgPage1::CDebugDlgPage1(CWnd* pParent /*=NULL*/)
	: CDialog(CDebugDlgPage1::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDebugDlgPage1)
	m_bSNRH			= FALSE;
	m_bSNRV			= FALSE;
	m_bTNRL			= FALSE;
	m_bTNRC			= FALSE;
	m_bSNRSigma		= FALSE;
	m_bMNR			= FALSE;
	m_bBNR			= FALSE;
	m_bBNRV			= FALSE;
	m_bDebugDBK		= FALSE;
	m_bDebugTNR		= FALSE;
	m_bDebugMNR		= FALSE;
	m_DebugBLK		= FALSE;
	m_bHistEQ		= FALSE;
	m_bDC			= FALSE;
	m_bDS			= FALSE;
	m_bUserCurve	= FALSE;
	m_bShrpLH		= FALSE;
	m_bShrpCH		= FALSE;
	m_bShrpLV		= FALSE;
	m_bShrpCV		= FALSE;
	m_bClearWhite	= FALSE;
	m_bMatrix		= FALSE;
	m_bYPPEn		= FALSE;
	m_bRange		= FALSE;
	m_bCT			= FALSE;
	m_bGammaEnable	= FALSE;
	m_bFrmLock		= FALSE;
	m_bOSD			= FALSE;
	m_bDebugDS		= FALSE;
	m_bTNRULow		= FALSE;
	m_bSNRULow		= FALSE;
	m_bSync 		= FALSE;
	m_nDSShrpDirect	= -1;
	//}}AFX_DATA_INIT

	m_bDoInit 		= FALSE;
	m_bInited 		= FALSE;
	m_bUseFullHue 	= TRUE;
}


void CDebugDlgPage1::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDebugDlgPage1)
	DDX_Check(pDX, IDC_CHECK_SNR_H, m_bSNRH);
	DDX_Check(pDX, IDC_CHECK_SNR_V, m_bSNRV);
	DDX_Check(pDX, IDC_CHECK_TNR_L, m_bTNRL);
	DDX_Check(pDX, IDC_CHECK_TNR_C, m_bTNRC);
	DDX_Check(pDX, IDC_CHECK_SIGMA_NR, m_bSNRSigma);
	DDX_Check(pDX, IDC_CHECK_MNR, m_bMNR);
	DDX_Check(pDX, IDC_CHECK_BNR, m_bBNR);
	DDX_Check(pDX, IDC_CHECK_BNR_V, m_bBNRV);
	DDX_Check(pDX, IDC_CHECK_DEBUG_DBK, m_bDebugDBK);
	DDX_Check(pDX, IDC_CHECK_DEBUG_TNR, m_bDebugTNR);
	DDX_Check(pDX, IDC_CHECK_DEBUG_MNR, m_bDebugMNR);
	DDX_Check(pDX, IDC_CHECK_DEBUG_BLK, m_DebugBLK);
	DDX_Check(pDX, IDC_CHECK_HISTOGRAM_EQ, m_bHistEQ);
	DDX_Check(pDX, IDC_CHECK_DC, m_bDC);
	DDX_Check(pDX, IDC_CHECK_DS, m_bDS);
	DDX_Check(pDX, IDC_CHECK_USER_CURVE, m_bUserCurve);
	DDX_Check(pDX, IDC_CHECK_SHARP_L_H, m_bShrpLH);
	DDX_Check(pDX, IDC_CHECK_SHARP_C_H, m_bShrpCH);
	DDX_Check(pDX, IDC_CHECK_SHARP_L_V, m_bShrpLV);
	DDX_Check(pDX, IDC_CHECK_SHARP_C_V, m_bShrpCV);
	DDX_Check(pDX, IDC_CHECK_CLEAR_WHITE, m_bClearWhite);
	DDX_Check(pDX, IDC_CHECK_MATRIX, m_bMatrix);
	DDX_Check(pDX, IDC_CHECK_YPP_REG, m_bYPPEn);
	DDX_Check(pDX, IDC_CHECK_RANGE, m_bRange);
	DDX_Check(pDX, IDC_CHECK_CT, m_bCT);
	DDX_Check(pDX, IDC_CHECK_GAMMA, m_bGammaEnable);
	DDX_Check(pDX, IDC_CHECK_FMLCK, m_bFrmLock);
	DDX_Check(pDX, IDC_CHECK_OSD, m_bOSD);
	DDX_Check(pDX, IDC_CHECK_DEBUG_DS, m_bDebugDS);
	DDX_Check(pDX, IDC_CHECK_TNR_UL_EN, m_bTNRULow);
	DDX_Check(pDX, IDC_CHECK_SNR_UL_EN, m_bSNRULow);
	DDX_CBIndex(pDX, IDC_COMBO_DS_SHARP, m_nDSShrpDirect);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDebugDlgPage1, CDialog)
	//{{AFX_MSG_MAP(CDebugDlgPage1)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDebugDlgPage1 message handlers

void CDebugDlgPage1::HideSharpnessControl()
{
	GetDlgItem(IDC_STATIC_SHARP)->ShowWindow(SW_HIDE);	
	GetDlgItem(IDC_CHECK_SHARP_L_H)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_CHECK_SHARP_L_V)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_CHECK_SHARP_C_H)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_CHECK_SHARP_C_V)->ShowWindow(SW_HIDE);
}

BOOL CDebugDlgPage1::OnInitDialog() 
{
	CDialog::OnInitDialog();
	HideSharpnessControl();
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CDebugDlgPage1::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	// TODO: Add your specialized code here and/or call the base class
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	int nValue;

	switch (wNotify)
	{
		case CBN_SELCHANGE:
			if (nCtrlID == IDC_COMBO_DS_SHARP)
			{
				nValue = ((CComboBox*)GetDlgItem(IDC_COMBO_DS_SHARP))->GetCurSel();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x5840d2ff, (g_CFrmConnect->ReadRegByAddr(0x5840d2ff)&0xfffefffc)+(nValue?0x10000:0)+nValue);
			}
			break;
		case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
			if (nCtrlID == 1)
				return TRUE;
			else if (nCtrlID == IDC_CHECK_SNR_H)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_SNR_H))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x58406001, (g_CFrmConnect->ReadRegByAddr(0x58406001)&0xfffffff7)+(nValue<<3));
			}
			else if (nCtrlID == IDC_CHECK_SNR_V)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_SNR_V))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x58406001, (g_CFrmConnect->ReadRegByAddr(0x58406001)&0xffffffef)+(nValue<<4));
			}
			else if (nCtrlID == IDC_CHECK_TNR_L)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_TNR_L))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x58406001, (g_CFrmConnect->ReadRegByAddr(0x58406001)&0xfffffffe)+nValue);
			}
			else if (nCtrlID == IDC_CHECK_TNR_C)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_TNR_C))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x58406002, (g_CFrmConnect->ReadRegByAddr(0x58406002)&0xfffffff7)+(nValue<<3));
			}
			else if (nCtrlID == IDC_CHECK_SIGMA_NR)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_SIGMA_NR))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x58406001, (g_CFrmConnect->ReadRegByAddr(0x58406001)&0xffffffdf)+(nValue<<5));
			}
			else if (nCtrlID == IDC_CHECK_BNR)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_BNR))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					g_CFrmConnect->WriteRegByAddr(0x58404128, (g_CFrmConnect->ReadRegByAddr(0x58404128)&0xfffffffe)+nValue);
				}
			}
			else if (nCtrlID == IDC_CHECK_BNR_V)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_BNR_V))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					g_CFrmConnect->WriteRegByAddr(0x58406001, (g_CFrmConnect->ReadRegByAddr(0x58406001)&0xfffffffd)+(nValue<<1));
					g_CFrmConnect->WriteRegByAddr(0x58406060, (g_CFrmConnect->ReadRegByAddr(0x58406060)&0xfffffffb)+(nValue<<2));
				}
			}
			else if (nCtrlID == IDC_CHECK_MNR)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_MNR))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x58406001, (g_CFrmConnect->ReadRegByAddr(0x58406001)&0xffffffbf)+(nValue<<6));
			}
			else if (nCtrlID == IDC_CHECK_HISTOGRAM_EQ)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_HISTOGRAM_EQ))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(reg_dpy_hist_en, (g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_en)&0xfffffffe)+nValue);
			}
			else if (nCtrlID == IDC_CHECK_DC)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_DC))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(reg_dpy_hist_dyn_bp, (g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_dyn_bp)&0xfffffffe)+!nValue);
			}
			else if (nCtrlID == IDC_CHECK_DS)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_DS))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(reg_dpy_hist_chroma_en, ((g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_chroma_en)&0xfffffeff)+nValue)<<8);
			}
			else if (nCtrlID == IDC_CHECK_USER_CURVE)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_USER_CURVE))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(reg_dpy_hist_user_en, (g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_user_en)&0xfffffffe)+nValue);
			}
			else if (nCtrlID == IDC_CHECK_CLEAR_WHITE)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_CLEAR_WHITE))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x5840c410, nValue?((m_nClearWhite == 0x3ff)?0x348:m_nClearWhite):0x3ff);
			}
			else if (nCtrlID == IDC_CHECK_MATRIX)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_MATRIX))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(reg_dpy_matrix_bypass, (g_CFrmConnect->ReadRegByAddr(reg_dpy_matrix_bypass)&0xfffffffe)+!nValue);
			}
			else if (nCtrlID == IDC_CHECK_YPP_REG)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_YPP_REG))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(reg_dpy_ypp, (g_CFrmConnect->ReadRegByAddr(reg_dpy_ypp)&0xfffffffe)+nValue);
			}
			else if (nCtrlID == IDC_CHECK_RANGE)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_RANGE))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					ST_PQ_CMDSET_CLR_MATRIX clrMatrix;
					
					int nIndex = 0;
					INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_ColorMatrix, BSL_CMD_READ_TUNING_MODULE, &clrMatrix, sizeof(ST_PQ_CMDSET_CLR_MATRIX_EX));
					if (nRet != sizeof(ST_PQ_CMDSET_CLR_MATRIX_EX))
					{
						AfxMessageBox("Read clrMatrix Parameter Failed!");
						break;
					}
					else
					{
						if (nValue)
						{
						    TRACE("[OnCommand %d] iContrast = %d, iBrightness = %d, iSaturation = %d, iHue = %d", __LINE__, m_clrMatrix.iContrast, m_clrMatrix.iBrightness, m_clrMatrix.iSaturation, m_clrMatrix.iHue);
							clrMatrix.iContrast = m_clrMatrix.iContrast;
							clrMatrix.iBrightness = m_clrMatrix.iBrightness;
							clrMatrix.iSaturation = m_clrMatrix.iSaturation;
							clrMatrix.iHue = m_clrMatrix.iHue;
						}
						else
						{
							clrMatrix.iContrast = 1024;
							clrMatrix.iBrightness = 0;
							clrMatrix.iSaturation = 1024;
							clrMatrix.iHue = 50;
						}

						BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_ColorMatrix, BSL_CMD_WRITE_TUNING_MODULE, &clrMatrix, sizeof(ST_PQ_CMDSET_CLR_MATRIX_EX));
						if (!bRet)
						{
							AfxMessageBox("Write ColorMatrix Parameter Failed!");
							break;
						}
					}
				}
			}
			else if (nCtrlID == IDC_CHECK_CT)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_CT))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					ST_PQ_CMDSET_CLR_MATRIX clrMatrix;
					
					int nIndex = 0;
					INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_ColorMatrix, BSL_CMD_READ_TUNING_MODULE, &clrMatrix, sizeof(ST_PQ_CMDSET_CLR_MATRIX_EX));
					if (nRet != sizeof(ST_PQ_CMDSET_CLR_MATRIX_EX))
					{
						AfxMessageBox("Read clrMatrix Parameter Failed!");
						break;
					}
					else
					{
						if (nValue)
						{
							clrMatrix.iCTRGBGain[0] = m_clrMatrix.iCTRGBGain[0];
							clrMatrix.iCTRGBGain[1] = m_clrMatrix.iCTRGBGain[1];
							clrMatrix.iCTRGBGain[2] = m_clrMatrix.iCTRGBGain[2];
							clrMatrix.iCTRGBBias[0] = m_clrMatrix.iCTRGBBias[0];
							clrMatrix.iCTRGBBias[1] = m_clrMatrix.iCTRGBBias[1];
							clrMatrix.iCTRGBBias[2] = m_clrMatrix.iCTRGBBias[2];
						}
						else
						{
							clrMatrix.iCTRGBGain[0] = clrMatrix.iCTRGBGain[1] = clrMatrix.iCTRGBGain[2]= 1024;
							clrMatrix.iCTRGBBias[0] = clrMatrix.iCTRGBBias[1] = clrMatrix.iCTRGBBias[2] = 0;
						}
						BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_ColorMatrix, BSL_CMD_WRITE_TUNING_MODULE, &clrMatrix, sizeof(ST_PQ_CMDSET_CLR_MATRIX_EX));
						if (!bRet)
						{
							AfxMessageBox("Write ColorMatrix Parameter Failed!");
						}
					}
				}
			}
			else if (nCtrlID == IDC_CHECK_DEBUG_DBK)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_DEBUG_DBK))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					g_CFrmConnect->WriteRegByAddr(0x58404128, (g_CFrmConnect->ReadRegByAddr(0x58404128)&0xffffffef)+(nValue<<4));
				}
			}
			else if (nCtrlID == IDC_CHECK_DEBUG_TNR)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_DEBUG_TNR))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x58406290, (g_CFrmConnect->ReadRegByAddr(0x58406290)&0xfffffffd)+(nValue<<1));
			}
			else if (nCtrlID == IDC_CHECK_DEBUG_MNR)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_DEBUG_MNR))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x58406290, (g_CFrmConnect->ReadRegByAddr(0x58406290)&0xfffffffb)+(nValue<<2));
			}
			else if (nCtrlID == IDC_CHECK_DEBUG_BLK)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_DEBUG_BLK))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x58406290, (g_CFrmConnect->ReadRegByAddr(0x58406290)&0xfffffff7)+(nValue<<3));
			}
			else if (nCtrlID == IDC_CHECK_SHARP_L_H)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_SHARP_L_H))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					if (nValue)
					{
						g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_hl_smooth, m_nSharpLH);
					}
					else
					{
						g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_hl_smooth, (g_CFrmConnect->ReadRegByAddr(reg_dpy_filter_hl_smooth)&0xffff0000));
					}
				}
			}
			else if (nCtrlID == IDC_CHECK_SHARP_L_V)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_SHARP_L_V))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					if (nValue)
					{
						g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_vl_smooth, m_nSharpLV);
					}
					else
					{
						g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_vl_smooth, (g_CFrmConnect->ReadRegByAddr(reg_dpy_filter_vl_smooth)&0xffff0000));
					}
				}
			}
			else if (nCtrlID == IDC_CHECK_SHARP_C_H)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_SHARP_C_H))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					if (nValue)
					{
						g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_hc_smooth, m_nSharpCH);
					}
					else
					{
						g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_hc_smooth, (g_CFrmConnect->ReadRegByAddr(reg_dpy_filter_hc_smooth)&0xffff0000));
					}
				}
			}
			else if (nCtrlID == IDC_CHECK_SHARP_C_V)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_SHARP_C_V))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					if (nValue)
					{
						g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_vc_smooth, m_nSharpCV);
					}
					else
					{
						g_CFrmConnect->WriteRegByAddr(reg_dpy_filter_vc_smooth, (g_CFrmConnect->ReadRegByAddr(reg_dpy_filter_vc_smooth)&0xffff0000));
					}
				}
			}
			else if (nCtrlID == IDC_CHECK_GAMMA)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_GAMMA))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x5840c091, (g_CFrmConnect->ReadRegByAddr(0x5840c091)&0xfffffffe)+(!nValue));
			}
			else if (nCtrlID == IDC_CHECK_FMLCK)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_FMLCK))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x5840c097, (g_CFrmConnect->ReadRegByAddr(0x5840c097)&0xfffffffe)+nValue);
			}
			else if (nCtrlID == IDC_CHECK_OSD)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_OSD))->GetCheck();
				if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x5840c099, (g_CFrmConnect->ReadRegByAddr(0x5840c099)&0xfffffffe)+nValue);
			}
			else if (nCtrlID == IDC_CHECK_DEBUG_DS)
			{
				nValue = ((CButton*)GetDlgItem(IDC_CHECK_DEBUG_DS))->GetCheck();
				if (nValue)
				{
					//ClearDebugModeDlgItem();
					((CButton*)GetDlgItem(IDC_CHECK_DEBUG_DS))->SetCheck(TRUE);
				}
				if (g_CFrmConnect->m_bTvConnect && m_bSync)
				{
					if (nValue)
					{
						nValue = g_CFrmConnect->ReadRegByAddr(0x5840d0b8)&0xffffff00;
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0xff);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x7);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x9);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x5);
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, nValue+0x6);
					}
					else
					{
						g_CFrmConnect->WriteRegByAddr(0x5840d0b8, (g_CFrmConnect->ReadRegByAddr(0x5840d0b8)&0xffffff00)+0xff);
					}
				}
			}
			else
			{
				if (nCtrlID == IDC_CHECK_TNR_UL_EN)
				{
					nValue = ((CButton*)GetDlgItem(IDC_CHECK_TNR_UL_EN))->GetCheck();
					if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x58406020, (g_CFrmConnect->ReadRegByAddr(0x58406020)&0xfffffff7)+(nValue<<3));
				}
				else if (nCtrlID == IDC_CHECK_SNR_UL_EN)
				{
					nValue = ((CButton*)GetDlgItem(IDC_CHECK_SNR_UL_EN))->GetCheck();
					if (g_CFrmConnect->m_bTvConnect && m_bSync) g_CFrmConnect->WriteRegByAddr(0x58406100, (g_CFrmConnect->ReadRegByAddr(0x58406100)&0xfffffffd)+(nValue<<1));
				}
			}
			break;
	}

	return CDialog::OnCommand(wParam, lParam);
}

void CDebugDlgPage1::GetDebugFunc()
{
	UINT nValue;

	// NR
	BOOL bTNRL = FALSE, bTNRC = FALSE, bSNRH = FALSE, bSNRV = FALSE, bSigmaNR = FALSE;
	BOOL bDBK = FALSE, bDBKV = FALSE, bMNR = FALSE;
	BOOL bDBKL = FALSE, bDBKC = FALSE;
	if( RegReadByte(0x58406001, (byte*)&nValue))
	{
		bTNRL = nValue&0x1;
		bDBK = (nValue>>1)&0x1;
		bSNRH = (nValue>>3)&0x1;
		bSNRV = (nValue>>4)&0x1;
		bSigmaNR = (nValue>>5)&0x1;
		bMNR = (nValue>>6)&0x1;
	}
	if( RegReadByte(0x58406002, (byte*)&nValue))
	{
		bTNRC = (nValue>>3)&0x1;
	}
	if( RegReadByte(0x58406060, (byte*)&nValue))
	{
		bDBKV = (nValue>>2)&0x1;
		bDBKV &= bDBK;
	}

	BOOL bDebugDBK = FALSE, bDebugTNR = FALSE, bDebugMNR = FALSE, bDebugBLK = FALSE;
	nValue = g_CFrmConnect->ReadRegByAddr(0x58406290);
	bDebugDBK = nValue&0x1;
	bDebugTNR = (nValue>>1)&0x1;
	bDebugMNR = (nValue>>2)&0x1;
	bDebugBLK = (nValue>>3)&0x1;

	// For 332 gfx de-block
//reg_gfx_dbk_en	4128[0]
//reg_gfx_dbk_fil_en	4128[1]
//reg_gfx_dbk_filc_en	4128[2]

	nValue = g_CFrmConnect->ReadRegByAddr(0x58404128);
	bDBK = nValue&0x1;
	bDebugDBK = (nValue>>4)&0x1;

	((CButton*)GetDlgItem(IDC_CHECK_SNR_H))->SetCheck(bSNRH);
	((CButton*)GetDlgItem(IDC_CHECK_SNR_V))->SetCheck(bSNRV);
	((CButton*)GetDlgItem(IDC_CHECK_TNR_L))->SetCheck(bTNRL);
	((CButton*)GetDlgItem(IDC_CHECK_TNR_C))->SetCheck(bTNRC);
	((CButton*)GetDlgItem(IDC_CHECK_SIGMA_NR))->SetCheck(bSigmaNR);
	((CButton*)GetDlgItem(IDC_CHECK_BNR))->SetCheck(bDBK);
	((CButton*)GetDlgItem(IDC_CHECK_BNR_V))->SetCheck(bDBKV);
	((CButton*)GetDlgItem(IDC_CHECK_MNR))->SetCheck(bMNR);

	((CButton*)GetDlgItem(IDC_CHECK_DEBUG_DBK))->SetCheck(bDebugDBK);
	((CButton*)GetDlgItem(IDC_CHECK_DEBUG_TNR))->SetCheck(bDebugTNR);
	((CButton*)GetDlgItem(IDC_CHECK_DEBUG_MNR))->SetCheck(bDebugMNR);
	((CButton*)GetDlgItem(IDC_CHECK_DEBUG_BLK))->SetCheck(bDebugBLK);

	// Dynamic Contrast/Saturation
	BOOL bDynL = FALSE, bDynC = FALSE, bUserCuv = FALSE, bHist = FALSE;
	//UINT nUVCoring_th = 0, nUVCoring_trans = 0;
	if( RegReadByte(reg_dpy_hist_en, (byte*)&nValue))
	{
		bHist = nValue&0x1;
	}
	if( RegReadByte(reg_dpy_hist_dyn_bp, (byte*)&nValue))
	{
		bDynL = !(nValue&0x1);
	}
	if( RegReadByte(reg_dpy_hist_user_en, (byte*)&nValue))
	{
		bUserCuv = nValue&0x1;
	}
	nValue = g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_chroma_en)&0xff00;
	bDynC = nValue&0x1;

	((CButton*)GetDlgItem(IDC_CHECK_HISTOGRAM_EQ))->SetCheck(bHist);
	((CButton*)GetDlgItem(IDC_CHECK_DC))->SetCheck(bDynL);
	((CButton*)GetDlgItem(IDC_CHECK_DS))->SetCheck(bDynC);
	((CButton*)GetDlgItem(IDC_CHECK_USER_CURVE))->SetCheck(bUserCuv);

	// Clear White
#define reg_dpy_w_y_min		0x5840c410
	BOOL bClearWhite = FALSE;
	if( RegReadWord(reg_dpy_w_y_min, &nValue) )
	{
		if (m_bDoInit) m_nClearWhite = nValue;
		if ((nValue&0x3ff) != 0x3ff) bClearWhite = TRUE;
	}
	((CButton*)GetDlgItem(IDC_CHECK_CLEAR_WHITE))->SetCheck(bClearWhite);

	// FrameLock & OSD
	BOOL bFmLck = g_CFrmConnect->ReadRegByAddr(0x5840c094)&0x1000000;
	BOOL bOSD = g_CFrmConnect->ReadRegByAddr(0x5840c098)&0x100;
	((CButton*)GetDlgItem(IDC_CHECK_FMLCK))->SetCheck(bFmLck);
	((CButton*)GetDlgItem(IDC_CHECK_OSD))->SetCheck(bOSD);

	// Gamma Table
	BOOL bGamma = g_CFrmConnect->ReadRegByAddr(0x5840c090)&0x100;
	((CButton*)GetDlgItem(IDC_CHECK_GAMMA))->SetCheck(!bGamma);


	// YUV->RGB Matrix
	BOOL bMatrixBypass = FALSE, bYPP = FALSE;
	if( RegReadByte(reg_dpy_matrix_bypass, (byte*)&nValue))
	{
		bMatrixBypass = nValue&0x1;
	}
	if( RegReadByte(reg_dpy_ypp, (byte*)&nValue))
	{
		bYPP = nValue&0x1;
	}

	((CButton*)GetDlgItem(IDC_CHECK_MATRIX))->SetCheck(!bMatrixBypass);
	((CButton*)GetDlgItem(IDC_CHECK_YPP_REG))->SetCheck(bYPP);

	// Range
	ST_PQ_CMDSET_CLR_MATRIX clrMatrix;
	BOOL bRange = FALSE; BOOL bCT = FALSE;
	BOOL bUseFullHue = TRUE;
	int nGainNormal = 64;
	
	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_ColorMatrix, BSL_CMD_READ_TUNING_MODULE, &clrMatrix, sizeof(ST_PQ_CMDSET_CLR_MATRIX_EX));
	if (nRet != sizeof(ST_PQ_CMDSET_CLR_MATRIX_EX))
	{
		AfxMessageBox("Read clrMatrix Parameter Failed!");
		return;
	}

	nGainNormal = 1 << 10;

	if (m_bDoInit)
	{
		m_bUseFullHue = bUseFullHue;
		memcpy(&m_clrMatrix, &clrMatrix, sizeof(ST_PQ_CMDSET_CLR_MATRIX));
	}

      TRACE("[GetDebugFunc %d] iContrast = %d, nGainNormal = %d, iBrightness = %d, iSaturation = %d, iHue = %d", __LINE__, clrMatrix.iContrast, nGainNormal, clrMatrix.iBrightness, clrMatrix.iSaturation, clrMatrix.iHue);  
	if (clrMatrix.iContrast != nGainNormal || clrMatrix.iBrightness != 0 || clrMatrix.iSaturation != nGainNormal || (clrMatrix.iHue != 16 && clrMatrix.iHue != 50))
	    {
		bRange = TRUE;
	    }
    TRACE("[GetDebugFunc %d] bRange = %d", __LINE__, bRange);
	if (clrMatrix.iCTRGBGain[0] != nGainNormal || clrMatrix.iCTRGBGain[1] != nGainNormal|| clrMatrix.iCTRGBGain[2] != nGainNormal || 
		clrMatrix.iCTRGBBias[0] != 0x0 || clrMatrix.iCTRGBBias[1] != 0x0 || clrMatrix.iCTRGBBias[2] != 0x0)
		bCT = TRUE;

	((CButton*)GetDlgItem(IDC_CHECK_RANGE))->SetCheck(bRange);
	((CButton*)GetDlgItem(IDC_CHECK_CT))->SetCheck(bCT);


	// Sharpness
	BOOL bSharpLH = FALSE, bSharpLV = FALSE, bSharpCH = FALSE, bSharpCV = FALSE;
	nValue = g_CFrmConnect->ReadRegByAddr(reg_dpy_filter_hl_smooth);
	bSharpLH = (nValue&0xffff)?TRUE:FALSE;
	if (m_bDoInit) m_nSharpLH = nValue;
	nValue = g_CFrmConnect->ReadRegByAddr(reg_dpy_filter_vl_smooth);
	bSharpLV = (nValue&0xffff)?TRUE:FALSE;
	if (m_bDoInit) m_nSharpLV = nValue;
	nValue = g_CFrmConnect->ReadRegByAddr(reg_dpy_filter_hc_smooth);
	bSharpCH = (nValue&0xffff)?TRUE:FALSE;
	if (m_bDoInit) m_nSharpCH = nValue;
	nValue = g_CFrmConnect->ReadRegByAddr(reg_dpy_filter_vc_smooth);
	bSharpCV = (nValue&0xffff)?TRUE:FALSE;
	if (m_bDoInit) m_nSharpCV = nValue;

	((CButton*)GetDlgItem(IDC_CHECK_SHARP_L_H))->SetCheck(bSharpLH);
	((CButton*)GetDlgItem(IDC_CHECK_SHARP_L_V))->SetCheck(bSharpLV);
	((CButton*)GetDlgItem(IDC_CHECK_SHARP_C_H))->SetCheck(bSharpCH);
	((CButton*)GetDlgItem(IDC_CHECK_SHARP_C_V))->SetCheck(bSharpCV);

	BOOL bDebugDS = ((g_CFrmConnect->ReadRegByAddr(0x5840d0b8)&0xff) == 6)?TRUE:FALSE;
	((CButton*)GetDlgItem(IDC_CHECK_DEBUG_DS))->SetCheck(bDebugDS);
	
	// DS sharpness mode
	UINT nDSMode = g_CFrmConnect->ReadRegByAddr(0x5840d2ff)&0x3;
	((CComboBox*)GetDlgItem(IDC_COMBO_DS_SHARP))->SetCurSel(nDSMode);
	BOOL bTNRUltraLow = (g_CFrmConnect->ReadRegByAddr(0x58406020)>>3)&0x1;
	((CButton*)GetDlgItem(IDC_CHECK_TNR_UL_EN))->SetCheck(bTNRUltraLow);
	BOOL bSNRUltraLow = (g_CFrmConnect->ReadRegByAddr(0x58406100)>>1)&0x1;
	((CButton*)GetDlgItem(IDC_CHECK_SNR_UL_EN))->SetCheck(bSNRUltraLow);

	m_bDoInit = FALSE;
}

void CDebugDlgPage1::SetInitValue(BOOL DoInit, BOOL Inited)
{
	m_bDoInit = DoInit;
	m_bInited = Inited;
}

void CDebugDlgPage1::SetSync(BOOL sync)
{
	m_bSync = sync;
}


void CDebugDlgPage1::OnDestroy() 
{
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
	UpdateData(TRUE);
}
