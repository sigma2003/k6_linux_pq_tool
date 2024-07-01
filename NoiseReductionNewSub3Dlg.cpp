/*
*SPDX-FileContributor:  NoiseReductionNewSub2 implementation, modify the read/write register address and function.
*/

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "NoiseReductionNewSub3Dlg.h"
#include "NoiseReductionDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define SNR_TAB1_BYPASS_ADDR 0x5840db30 //[0]

#define SNR_TAB1_LUMA_SEL_ADDR 0x5840db31 //[1:0] Range:0~3
#define SNR_TAB1_LUMA_CHK_MID_ADDR 0x5840db32 //[0]
#define SNR_TAB1_LUMA_TH1_ADDR 0x5840db34 //[7:0] Range:0~255
#define SNR_TAB1_LUMA_GAIN1_ADDR 0x5840db35 //[7:0] Range:0~255
#define SNR_TAB1_LUMA_GAIN2_ADDR 0x5840db36 //[7:0] Range:0~255
#define SNR_TAB1_LUMA_SLOPE_ADDR 0x5840db38 //[11:0] Range:

#define SNR_TAB1_CHROMA_SEL_ADDR 0x5840db3c //[1:0] Range:0~3
#define SNR_TAB1_CHROMA_CHK_MID_ADDR 0x5840db3d //[0]
#define SNR_TAB1_CHROMA_TH1_ADDR 0x5840db40 //[7:0] Range:0~255
#define SNR_TAB1_CHROMA_GAIN1_ADDR 0x5840db41 //[7:0] Range:0~255
#define SNR_TAB1_CHROMA_GAIN2_ADDR 0x5840db42 //[7:0] Range:0~255
#define SNR_TAB1_CHROMA_SLOPE_ADDR 0x5840db44 //[11:0] Range:

#define SNR_TAB2_BYPASS_ADDR 0x5840db50 //[0]

#define SNR_TAB2_LUMA_SEL_ADDR 0x5840db51 //[1:0] Range:0~3
#define SNR_TAB2_LUMA_CHK_MID_ADDR 0x5840db52 //[0]
#define SNR_TAB2_LUMA_TH1_ADDR 0x5840db54 //[7:0] Range:0~255
#define SNR_TAB2_LUMA_GAIN1_ADDR 0x5840db55 //[7:0] Range:0~255
#define SNR_TAB2_LUMA_GAIN2_ADDR 0x5840db56 //[7:0] Range:0~255
#define SNR_TAB2_LUMA_SLOPE_ADDR 0x5840db58 //[11:0] Range:

#define SNR_TAB2_CHROMA_SEL_ADDR 0x5840db5c //[1:0] Range:0~3
#define SNR_TAB2_CHROMA_CHK_MID_ADDR 0x5840db5d //[0]
#define SNR_TAB2_CHROMA_TH1_ADDR 0x5840db60 //[7:0] Range:0~255
#define SNR_TAB2_CHROMA_GAIN1_ADDR 0x5840db61 //[7:0] Range:0~255
#define SNR_TAB2_CHROMA_GAIN2_ADDR 0x5840db62 //[7:0] Range:0~255
#define SNR_TAB2_CHROMA_SLOPE_ADDR 0x5840db64 //[11:0] Range:

extern CNoiseReductionDlg *g_pNoiseReduction;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CNoiseReductionNewSub3Dlg dialog


CNoiseReductionNewSub3Dlg::CNoiseReductionNewSub3Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CNoiseReductionNewSub3Dlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CNoiseReductionNewSub3Dlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	m_nSNRTabSel = 0;
	memset(m_bSNR1ByPass,FALSE,sizeof(BOOL)*MAP_SRCINDEX_MAX_NUM);
	memset(m_bSNR2ByPass,FALSE,sizeof(BOOL)*MAP_SRCINDEX_MAX_NUM);
	//m_bSNRMapBypass = FALSE;
	m_bStartPtSNRLuma = FALSE;
	m_bStartPtSNRChroma = FALSE;
	m_bMovePtSNRLuma = FALSE;
	m_bMovePtSNRChroma = FALSE;
	InitialMapSrcIndex(m_byNRSrcIndex);
	nNRSub3MapSrcSel = MAP_SRC_DTV_SD;
	nNRSub3MapSrcIdxSel = m_byNRSrcIndex[nNRSub3MapSrcSel];
}

void CNoiseReductionNewSub3Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNoiseReductionNewSub3Dlg)
	DDX_Control(pDX, IDC_TAB_NR_SNR, m_ctrlTabSNR);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNoiseReductionNewSub3Dlg, CDialog)
	//{{AFX_MSG_MAP(CNoiseReductionNewSub3Dlg)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_NR_SNR, OnSelchangeTabSnr)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNoiseReductionNewSub3Dlg message handlers

void CNoiseReductionNewSub3Dlg::InitialValue()
{
	int i, j;
	for (i= 0; i<NR_TAB_NUM; i++)
	{
		for (j=0; j<MAP_SRCINDEX_MAX_NUM; j++)
		{
			m_pDlgSNR[i].InitialValue(i, j);
			m_pDlgSNR[i].CalcSlope(&m_pDlgSNR[i].m_SNRSet_Luma[j]);
			m_pDlgSNR[i].CalcSlope(&m_pDlgSNR[i].m_SNRSet_Chroma[j]);
		}
	}
}

void CNoiseReductionNewSub3Dlg::SetApplyTo(int srcIdx, int typeIdx)
{
	SNR_SET *pSNRSetLuma, *pSNRSetLumaSrc;
	SNR_SET *pSNRSetChroma, *pSNRSetChromaSrc;
	int i, j, index = typeIdx, nIdxSel = g_pNoiseReduction->m_nNRMapIdxSel;

	for (i=0; i<NR_TAB_NUM-1; i++)
	{
		if (typeIdx == ID_ALL)
		{
			index = i;
			pSNRSetLumaSrc = &m_pDlgSNR[index].m_SNRSet_Luma[nIdxSel];
			pSNRSetChromaSrc = &m_pDlgSNR[index].m_SNRSet_Chroma[nIdxSel];
		}
		else
		{
			pSNRSetLumaSrc = &m_pDlgSNR[m_nSNRTabSel].m_SNRSet_Luma[nIdxSel];
			pSNRSetChromaSrc = &m_pDlgSNR[m_nSNRTabSel].m_SNRSet_Chroma[nIdxSel];
		}
		if (srcIdx == ID_ALL)
		{
			for (j=0; j<MAP_SRCINDEX_MAX_NUM; j++)
			{
				pSNRSetLuma = &m_pDlgSNR[index].m_SNRSet_Luma[j];
				memcpy(pSNRSetLuma, pSNRSetLumaSrc, sizeof(SNR_SET));
				pSNRSetChroma = &m_pDlgSNR[index].m_SNRSet_Chroma[j];
				memcpy(pSNRSetChroma, pSNRSetChromaSrc, sizeof(SNR_SET));
			}
		}
		else
		{
			pSNRSetLuma = &m_pDlgSNR[index].m_SNRSet_Luma[srcIdx];
			memcpy(pSNRSetLuma, pSNRSetLumaSrc, sizeof(SNR_SET));
			pSNRSetChroma = &m_pDlgSNR[index].m_SNRSet_Chroma[srcIdx];
			memcpy(pSNRSetChroma, pSNRSetChromaSrc, sizeof(SNR_SET));
		}
		
		if (typeIdx != ID_ALL) break;
	}
}

void CNoiseReductionNewSub3Dlg::SetModifiedValue(int PtSelSNR, BOOL bLuma)
{
	if (g_CFrmConnect->m_bTvConnect && g_pNoiseReduction->m_bNRSync)
	{
		if (bLuma)
		{
			if (PtSelSNR == 0)
			{
				SetValue(0, IDC_SPIN_SNR_LUMA_TH1);
				SetValue(0, IDC_SPIN_SNR_LUMA_GAIN1);
				SetValue(0, IDC_EDIT_SNR_LUMA_SLOPE);
			}
			else if (PtSelSNR == 1)
			{
				SetValue(0, IDC_SPIN_SNR_LUMA_GAIN2);
				SetValue(0, IDC_EDIT_SNR_LUMA_SLOPE);
			}
			else
			{
				SetValue(0, PtSelSNR);
			}
		}
		else
		{
			if (PtSelSNR == 0)
			{
				SetValue(0, IDC_SPIN_SNR_CHROMA_TH1);
				SetValue(0, IDC_SPIN_SNR_CHROMA_GAIN1);
				SetValue(0, IDC_EDIT_SNR_CHROMA_SLOPE);
			}
			else if (PtSelSNR == 1)
			{
				SetValue(0, IDC_SPIN_SNR_CHROMA_GAIN2);
				SetValue(0, IDC_EDIT_SNR_CHROMA_SLOPE);
			}
			else
			{
				SetValue(0, PtSelSNR);
			}
		}
	}
}
void CNoiseReductionNewSub3Dlg::SetValue(int nID, int nItem)
{
	int tabSel = g_pNoiseReduction->m_nNRTabSel-NR_TAB_SEL_SNR1;
	SNR_SET *pSNRSetLuma = &m_pDlgSNR[m_nSNRTabSel].m_SNRSet_Luma[g_pNoiseReduction->m_nNRMapIdxSel];
	SNR_SET *pSNRSetChroma = &m_pDlgSNR[m_nSNRTabSel].m_SNRSet_Chroma[g_pNoiseReduction->m_nNRMapIdxSel];
	int bRet;

	m_snrReg.snr_para[0].snr_sel = pSNRSetLuma->snr_sel;
	m_snrReg.snr_para[0].chk_middle_pxl = pSNRSetLuma->snr_chk_middle_pxl;
	m_snrReg.snr_para[0].th_1 = pSNRSetLuma->snr_th[0];
	m_snrReg.snr_para[0].gain_1 = pSNRSetLuma->snr_gain[0];
	m_snrReg.snr_para[0].gain_2 = pSNRSetLuma->snr_gain[1];
	m_snrReg.snr_para[0].slope = pSNRSetLuma->snr_slope;

	m_snrReg.snr_para[1].snr_sel = pSNRSetChroma->snr_sel;
	m_snrReg.snr_para[1].chk_middle_pxl = pSNRSetChroma->snr_chk_middle_pxl;
	m_snrReg.snr_para[1].th_1 = pSNRSetChroma->snr_th[0];
	m_snrReg.snr_para[1].gain_1 = pSNRSetChroma->snr_gain[0];
	m_snrReg.snr_para[1].gain_2 = pSNRSetChroma->snr_gain[1];
	m_snrReg.snr_para[1].slope = pSNRSetChroma->snr_slope;

	if (tabSel == SNR_TAB_1)
	{
		m_snrReg.snr_bypass = m_bSNR1ByPass[g_pNoiseReduction->m_nNRMapIdxSel];
		bRet = g_CFrmConnect->m_pfWriteTuningModule(E_SNR1, BSL_CMD_WRITE_TUNING_MODULE, &m_snrReg, sizeof(SNR_REG));
		if (!bRet)
		{
			AfxMessageBox("Write SNR1 Parameter Failed!");
			return;
		}
		else 
		{
			AfxMessageBox("Write SNR1 Parameter Successed");
		}
	}
	else
	{
		m_snrReg.snr_bypass = m_bSNR2ByPass[g_pNoiseReduction->m_nNRMapIdxSel];
		bRet = g_CFrmConnect->m_pfWriteTuningModule(E_SNR2, BSL_CMD_WRITE_TUNING_MODULE, &m_snrReg, sizeof(SNR_REG));
		if (!bRet)
		{
			AfxMessageBox("Write SNR2 Parameter Failed!");
			return;
		}
		else 
		{
			AfxMessageBox("Write SNR2 Parameter Successed");
		}
	}
}
/*
void CNoiseReductionNewSub3Dlg::SetValue(int nID, int nItem)
{
	int tabSel = g_pNoiseReduction->m_nNRTabSel-NR_TAB_SEL_SNR1;
	SNR_SET *pSNRSetLuma = &m_pDlgSNR[m_nSNRTabSel].m_SNRSet_Luma[g_pNoiseReduction->m_nNRMapIdxSel];
	SNR_SET *pSNRSetChroma = &m_pDlgSNR[m_nSNRTabSel].m_SNRSet_Chroma[g_pNoiseReduction->m_nNRMapIdxSel];

	if (tabSel == SNR_TAB_1)
	{
		if (nItem == IDC_CHECK_SNR_BYPASS || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB1_BYPASS_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB1_BYPASS_ADDR, 0, 0)+m_bSNR1ByPass[g_pNoiseReduction->m_nNRMapIdxSel]);
		}

		if (nItem == IDC_SPIN_SNR_LUMA_SEL || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB1_LUMA_SEL_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB1_LUMA_SEL_ADDR, 0, 1)+pSNRSetLuma->snr_sel);
		}
		if (nItem == IDC_SPIN_SNR_LUMA_CHK_MID || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB1_LUMA_CHK_MID_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB1_LUMA_CHK_MID_ADDR, 0, 0)+pSNRSetLuma->snr_chk_middle_pxl);
		}
		if (nItem == IDC_SPIN_SNR_LUMA_TH1 || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB1_LUMA_TH1_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB1_LUMA_TH1_ADDR, 0, 7)+pSNRSetLuma->snr_th[0]);
		}
		if (nItem == IDC_SPIN_SNR_LUMA_GAIN1 || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB1_LUMA_GAIN1_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB1_LUMA_GAIN1_ADDR, 0, 7)+pSNRSetLuma->snr_gain[0]);
		}
		if (nItem == IDC_SPIN_SNR_LUMA_GAIN2 || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB1_LUMA_GAIN2_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB1_LUMA_GAIN2_ADDR, 0, 7)+pSNRSetLuma->snr_gain[1]);
		}
		if (nItem == IDC_EDIT_SNR_LUMA_SLOPE || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB1_LUMA_SLOPE_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB1_LUMA_SLOPE_ADDR, 0, 11)+pSNRSetLuma->snr_slope);
		}

		if (nItem == IDC_SPIN_SNR_CHROMA_SEL || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB1_CHROMA_SEL_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB1_CHROMA_SEL_ADDR, 0, 1)+pSNRSetChroma->snr_sel);
		}
		if (nItem == IDC_SPIN_SNR_CHROMA_CHK_MID || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB1_CHROMA_CHK_MID_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB1_CHROMA_CHK_MID_ADDR, 0, 0)+pSNRSetChroma->snr_chk_middle_pxl);
		}
		if (nItem == IDC_SPIN_SNR_CHROMA_TH1 || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB1_CHROMA_TH1_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB1_CHROMA_TH1_ADDR, 0, 7)+pSNRSetChroma->snr_th[0]);
		}
		if (nItem == IDC_SPIN_SNR_CHROMA_GAIN1 || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB1_CHROMA_GAIN1_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB1_CHROMA_GAIN1_ADDR, 0, 7)+pSNRSetChroma->snr_gain[0]);
		}
		if (nItem == IDC_SPIN_SNR_CHROMA_GAIN2 || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB1_CHROMA_GAIN2_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB1_CHROMA_GAIN2_ADDR, 0, 7)+pSNRSetChroma->snr_gain[1]);
		}
		if (nItem == IDC_EDIT_SNR_CHROMA_SLOPE || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB1_CHROMA_SLOPE_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB1_CHROMA_SLOPE_ADDR, 0, 11)+pSNRSetChroma->snr_slope);
		}
	}
	else
	{
		if (nItem == IDC_CHECK_SNR_BYPASS || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB2_BYPASS_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB2_BYPASS_ADDR, 0, 0)+m_bSNR2ByPass[g_pNoiseReduction->m_nNRMapIdxSel]);
		}

		if (nItem == IDC_SPIN_SNR_LUMA_SEL || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB2_LUMA_SEL_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB2_LUMA_SEL_ADDR, 0, 1)+pSNRSetLuma->snr_sel);
		}
		if (nItem == IDC_SPIN_SNR_LUMA_CHK_MID || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB2_LUMA_CHK_MID_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB2_LUMA_CHK_MID_ADDR, 0, 0)+pSNRSetLuma->snr_chk_middle_pxl);
		}
		if (nItem == IDC_SPIN_SNR_LUMA_TH1 || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB2_LUMA_TH1_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB2_LUMA_TH1_ADDR, 0, 7)+pSNRSetLuma->snr_th[0]);
		}
		if (nItem == IDC_SPIN_SNR_LUMA_GAIN1 || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB2_LUMA_GAIN1_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB2_LUMA_GAIN1_ADDR, 0, 7)+pSNRSetLuma->snr_gain[0]);
		}
		if (nItem == IDC_SPIN_SNR_LUMA_GAIN2 || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB2_LUMA_GAIN2_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB2_LUMA_GAIN2_ADDR, 0, 7)+pSNRSetLuma->snr_gain[1]);
		}
		if (nItem == IDC_EDIT_SNR_LUMA_SLOPE || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB2_LUMA_SLOPE_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB2_LUMA_SLOPE_ADDR, 0, 11)+pSNRSetLuma->snr_slope);
		}

		if (nItem == IDC_SPIN_SNR_CHROMA_SEL || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB2_CHROMA_SEL_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB2_CHROMA_SEL_ADDR, 0, 1)+pSNRSetChroma->snr_sel);
		}
		if (nItem == IDC_SPIN_SNR_CHROMA_CHK_MID || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB2_CHROMA_CHK_MID_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB2_CHROMA_CHK_MID_ADDR, 0, 0)+pSNRSetChroma->snr_chk_middle_pxl);
		}
		if (nItem == IDC_SPIN_SNR_CHROMA_TH1 || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB2_CHROMA_TH1_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB2_CHROMA_TH1_ADDR, 0, 7)+pSNRSetChroma->snr_th[0]);
		}
		if (nItem == IDC_SPIN_SNR_CHROMA_GAIN1 || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB2_CHROMA_GAIN1_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB2_CHROMA_GAIN1_ADDR, 0, 7)+pSNRSetChroma->snr_gain[0]);
		}
		if (nItem == IDC_SPIN_SNR_CHROMA_GAIN2 || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB2_CHROMA_GAIN2_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB2_CHROMA_GAIN2_ADDR, 0, 7)+pSNRSetChroma->snr_gain[1]);
		}
		if (nItem == IDC_EDIT_SNR_CHROMA_SLOPE || nID == ID_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(SNR_TAB2_CHROMA_SLOPE_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(SNR_TAB2_CHROMA_SLOPE_ADDR, 0, 11)+pSNRSetChroma->snr_slope);
		}
	}
}

void CNoiseReductionNewSub3Dlg::GetValue()
{
	int tabSel = g_pNoiseReduction->m_nNRTabSel-NR_TAB_SEL_SNR1;

	TabSnrCtrl(NR_TAB_CURGET, FALSE);//Set to current page
	SNR_SET *pSNRSetLuma = &m_pDlgSNR[m_nSNRTabSel].m_SNRSet_Luma[g_pNoiseReduction->m_nNRMapIdxSel];
	SNR_SET *pSNRSetChroma = &m_pDlgSNR[m_nSNRTabSel].m_SNRSet_Chroma[g_pNoiseReduction->m_nNRMapIdxSel];

	if (tabSel == SNR_TAB_1)
	{
		m_bSNR1ByPass[g_pNoiseReduction->m_nNRMapIdxSel] = g_CFrmConnect->ReadByteMaskByAddr(SNR_TAB1_BYPASS_ADDR, 0, 0);

		pSNRSetLuma->snr_sel = g_CFrmConnect->ReadByteMaskByAddr(SNR_TAB1_LUMA_SEL_ADDR, 0, 1);
		pSNRSetLuma->snr_chk_middle_pxl = g_CFrmConnect->ReadByteMaskByAddr(SNR_TAB1_LUMA_CHK_MID_ADDR, 0, 0);
		pSNRSetLuma->snr_th[0] = g_CFrmConnect->ReadByteByAddr(SNR_TAB1_LUMA_TH1_ADDR);
		pSNRSetLuma->snr_gain[0] = g_CFrmConnect->ReadByteByAddr(SNR_TAB1_LUMA_GAIN1_ADDR);
		pSNRSetLuma->snr_gain[1] = g_CFrmConnect->ReadByteByAddr(SNR_TAB1_LUMA_GAIN2_ADDR);
		pSNRSetLuma->snr_slope = g_CFrmConnect->ReadMaskByAddr(SNR_TAB1_LUMA_SLOPE_ADDR, 0, 11);

		pSNRSetChroma->snr_sel = g_CFrmConnect->ReadByteMaskByAddr(SNR_TAB1_CHROMA_SEL_ADDR, 0, 1);
		pSNRSetChroma->snr_chk_middle_pxl = g_CFrmConnect->ReadByteMaskByAddr(SNR_TAB1_CHROMA_CHK_MID_ADDR, 0, 0);
		pSNRSetChroma->snr_th[0] = g_CFrmConnect->ReadByteByAddr(SNR_TAB1_CHROMA_TH1_ADDR);
		pSNRSetChroma->snr_gain[0] = g_CFrmConnect->ReadByteByAddr(SNR_TAB1_CHROMA_GAIN1_ADDR);
		pSNRSetChroma->snr_gain[1] = g_CFrmConnect->ReadByteByAddr(SNR_TAB1_CHROMA_GAIN2_ADDR);
		pSNRSetChroma->snr_slope = g_CFrmConnect->ReadMaskByAddr(SNR_TAB1_CHROMA_SLOPE_ADDR, 0, 11);
	}
	else
	{
		m_bSNR2ByPass[g_pNoiseReduction->m_nNRMapIdxSel] = g_CFrmConnect->ReadByteMaskByAddr(SNR_TAB2_BYPASS_ADDR, 0, 0);

		pSNRSetLuma->snr_sel = g_CFrmConnect->ReadByteMaskByAddr(SNR_TAB2_LUMA_SEL_ADDR, 0, 1);
		pSNRSetLuma->snr_chk_middle_pxl = g_CFrmConnect->ReadByteMaskByAddr(SNR_TAB2_LUMA_CHK_MID_ADDR, 0, 0);
		pSNRSetLuma->snr_th[0] = g_CFrmConnect->ReadByteByAddr(SNR_TAB2_LUMA_TH1_ADDR);
		pSNRSetLuma->snr_gain[0] = g_CFrmConnect->ReadByteByAddr(SNR_TAB2_LUMA_GAIN1_ADDR);
		pSNRSetLuma->snr_gain[1] = g_CFrmConnect->ReadByteByAddr(SNR_TAB2_LUMA_GAIN2_ADDR);
		pSNRSetLuma->snr_slope = g_CFrmConnect->ReadMaskByAddr(SNR_TAB2_LUMA_SLOPE_ADDR, 0, 11);

		pSNRSetChroma->snr_sel = g_CFrmConnect->ReadByteMaskByAddr(SNR_TAB2_CHROMA_SEL_ADDR, 0, 1);
		pSNRSetChroma->snr_chk_middle_pxl = g_CFrmConnect->ReadByteMaskByAddr(SNR_TAB2_CHROMA_CHK_MID_ADDR, 0, 0);
		pSNRSetChroma->snr_th[0] = g_CFrmConnect->ReadByteByAddr(SNR_TAB2_CHROMA_TH1_ADDR);
		pSNRSetChroma->snr_gain[0] = g_CFrmConnect->ReadByteByAddr(SNR_TAB2_CHROMA_GAIN1_ADDR);
		pSNRSetChroma->snr_gain[1] = g_CFrmConnect->ReadByteByAddr(SNR_TAB2_CHROMA_GAIN2_ADDR);
		pSNRSetChroma->snr_slope = g_CFrmConnect->ReadMaskByAddr(SNR_TAB2_CHROMA_SLOPE_ADDR, 0, 11);
	}

	CalcValue(pSNRSetLuma);
	CalcValue(pSNRSetChroma);

	for(int tableIdx=0;tableIdx<MAP_SRCINDEX_MAX_NUM;tableIdx++)
	{
		SNR_SET *copySNRSetLuma = &m_pDlgSNR[m_nSNRTabSel].m_SNRSet_Luma[tableIdx];
		SNR_SET *copySNRSetChroma = &m_pDlgSNR[m_nSNRTabSel].m_SNRSet_Chroma[tableIdx];

		memcpy(copySNRSetLuma,pSNRSetLuma,sizeof(SNR_SET));
		memcpy(copySNRSetChroma,pSNRSetChroma,sizeof(SNR_SET));
	}
}
*/
void CNoiseReductionNewSub3Dlg::GetValue()
{
	int tabSel = g_pNoiseReduction->m_nNRTabSel-NR_TAB_SEL_SNR1;

	TabSnrCtrl(NR_TAB_CURGET, FALSE);//Set to current page
	SNR_SET *pSNRSetLuma = &m_pDlgSNR[m_nSNRTabSel].m_SNRSet_Luma[g_pNoiseReduction->m_nNRMapIdxSel];
	SNR_SET *pSNRSetChroma = &m_pDlgSNR[m_nSNRTabSel].m_SNRSet_Chroma[g_pNoiseReduction->m_nNRMapIdxSel];

	int bRet;

	if (tabSel == SNR_TAB_1)
	{
		bRet = g_CFrmConnect->m_pfReadTuningModule(E_SNR1, BSL_CMD_READ_TUNING_MODULE, &m_snrReg, sizeof(SNR_REG));
		if (bRet != sizeof(SNR_REG))
		{
			AfxMessageBox("Read SNR1 Parameter Failed!");
			return;
		}
		else 
		{
			//AfxMessageBox("Read SNR1 Parameter Successed");
		}
		m_bSNR1ByPass[g_pNoiseReduction->m_nNRMapIdxSel] = m_snrReg.snr_bypass;
	}
	else
	{
		bRet = g_CFrmConnect->m_pfReadTuningModule(E_SNR2, BSL_CMD_READ_TUNING_MODULE, &m_snrReg, sizeof(SNR_REG));
		if (bRet != sizeof(SNR_REG))
		{
			AfxMessageBox("Read SNR2 Parameter Failed!");
			return;
		}
		else 
		{
			AfxMessageBox("Read NR Parameter Successed");
		}
		m_bSNR2ByPass[g_pNoiseReduction->m_nNRMapIdxSel] = m_snrReg.snr_bypass;
	}

	pSNRSetLuma->snr_sel = m_snrReg.snr_para[0].snr_sel;
	pSNRSetLuma->snr_chk_middle_pxl = m_snrReg.snr_para[0].chk_middle_pxl;
	pSNRSetLuma->snr_th[0] = m_snrReg.snr_para[0].th_1;
	pSNRSetLuma->snr_gain[0] = m_snrReg.snr_para[0].gain_1;
	pSNRSetLuma->snr_gain[1] = m_snrReg.snr_para[0].gain_2;
	pSNRSetLuma->snr_slope = m_snrReg.snr_para[0].slope;

	pSNRSetChroma->snr_sel = m_snrReg.snr_para[1].snr_sel;
	pSNRSetChroma->snr_chk_middle_pxl = m_snrReg.snr_para[1].chk_middle_pxl;
	pSNRSetChroma->snr_th[0] = m_snrReg.snr_para[1].th_1;
	pSNRSetChroma->snr_gain[0] = m_snrReg.snr_para[1].gain_1;
	pSNRSetChroma->snr_gain[1] = m_snrReg.snr_para[1].gain_2;
	pSNRSetChroma->snr_slope = m_snrReg.snr_para[1].slope;

	CalcValue(pSNRSetLuma);
	CalcValue(pSNRSetChroma);


}
void CNoiseReductionNewSub3Dlg::CalcValue(SNR_SET *pSNRSet)
{
	if (pSNRSet->snr_slope)
	{
		pSNRSet->snr_th[1] = (pSNRSet->snr_gain[0]-pSNRSet->snr_gain[1])/((double)pSNRSet->snr_slope/64)+pSNRSet->snr_th[0];
	}
	else
	{
		pSNRSet->snr_th[1] = pSNRSet->snr_th[0];
	}
}

void CNoiseReductionNewSub3Dlg::SetDlgItem()
{
	int tabSel = g_pNoiseReduction->m_nNRTabSel-NR_TAB_SEL_SNR1;
	if(tabSel==SNR_TAB_1)
		((CButton*)GetDlgItem(IDC_CHECK_SNR_BYPASS))->SetCheck(m_bSNR1ByPass[g_pNoiseReduction->m_nNRMapIdxSel]);
	else
		((CButton*)GetDlgItem(IDC_CHECK_SNR_BYPASS))->SetCheck(m_bSNR2ByPass[g_pNoiseReduction->m_nNRMapIdxSel]);
}

void CNoiseReductionNewSub3Dlg::SetSNRByPassValue()
{
	BOOL bCheck =  ((CButton*)GetDlgItem(IDC_CHECK_SNR_BYPASS))->GetCheck() ? TRUE : FALSE;
	int tabSel = g_pNoiseReduction->m_nNRTabSel-NR_TAB_SEL_SNR1;
	
	if(tabSel==SNR_TAB_1)
		m_bSNR1ByPass[g_pNoiseReduction->m_nNRMapIdxSel] = bCheck;
	else
		m_bSNR2ByPass[g_pNoiseReduction->m_nNRMapIdxSel] = bCheck;
}

void CNoiseReductionNewSub3Dlg::CreateSubDlg()
{
	CRect rect;
	int i;

	for (i=0; i<NR_TAB_NUM; i++)
	{
		m_ctrlTabSNR.InsertItem(i, g_szStrength[i]);
	}

	m_ctrlTabSNR.GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_ctrlTabSNR.AdjustRect(FALSE, &rect);
	for (i=0; i<NR_TAB_NUM; i++)
	{
		m_pDlgSNR[i].Create(IDD_DIALOG_NR_ITEM_SNR, this);
		m_pDlgSNR[i].MoveWindow(&rect, FALSE);
	}
}

BOOL CNoiseReductionNewSub3Dlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
	case BN_CLICKED:
		if (nCtrlID == IDC_CHECK_SNR_BYPASS)
		{
			SetSNRByPassValue();
			if (g_CFrmConnect->m_bTvConnect && g_pNoiseReduction->m_bNRSync) SetValue(0, nCtrlID);
		}
		break;
	case EN_CHANGE:
		break;
	default:
		break;
	}

	return CDialog::OnCommand(wParam, lParam);
}

BOOL CNoiseReductionNewSub3Dlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_LBUTTONDOWN && pMsg->wParam == MK_LBUTTON)
	{
		m_nSetPtSelSNRLuma = 0xff;
		m_nSetPtSelSNRChroma = 0xff;
	}
	else if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE) return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CNoiseReductionNewSub3Dlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	GetDlgItem(IDC_SNR_LUMA_MAP_CURVE)->GetWindowRect(&m_rectSNRLuma);
	this->ScreenToClient(&m_rectSNRLuma);
	GetDlgItem(IDC_SNR_CHROMA_MAP_CURVE)->GetWindowRect(&m_rectSNRChroma);
	this->ScreenToClient(&m_rectSNRChroma);

	CreateSubDlg();
	TabSnrCtrl(m_nSNRTabSel, FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CNoiseReductionNewSub3Dlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	m_nSetPtSelSNRLuma = 0xff;
	m_nSetPtSelSNRChroma = 0xff;
	DrawSNRMapCurve();

	// Do not call CDialog::OnPaint() for painting messages
}

void CNoiseReductionNewSub3Dlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rectSNRLuma.PtInRect(point) && CheckIsPoint(point))
	{
		GetDlgItem(IDC_SNR_LUMA_MAP_CURVE)->SetFocus();
		m_bStartPtSNRLuma = TRUE;
		DrawSNRMapCurve();
	}
	else if (m_rectSNRChroma.PtInRect(point) && CheckIsPoint(point))
	{
		GetDlgItem(IDC_SNR_CHROMA_MAP_CURVE)->SetFocus();
		m_bStartPtSNRChroma = TRUE;
		DrawSNRMapCurve();
	}

	CDialog::OnLButtonDown(nFlags, point);
}

void CNoiseReductionNewSub3Dlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if (m_bStartPtSNRLuma && m_bMovePtSNRLuma)
	{
		m_pDlgSNR[m_nSNRTabSel].SetDlgItem(ID_ALL);
		SetModifiedValue(m_nSetPtSelSNRLuma, TRUE);
	}
	else if (m_bStartPtSNRChroma && m_bMovePtSNRChroma)
	{
		m_pDlgSNR[m_nSNRTabSel].SetDlgItem(ID_ALL);
		SetModifiedValue(m_nSetPtSelSNRChroma, FALSE);
	}
	m_bStartPtSNRLuma = FALSE;
	m_bMovePtSNRLuma = FALSE;
	m_bStartPtSNRChroma = FALSE;
	m_bMovePtSNRChroma = FALSE;
	

	CDialog::OnLButtonUp(nFlags, point);
}

void CNoiseReductionNewSub3Dlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (m_rectSNRLuma.PtInRect(point) && m_bStartPtSNRLuma)
	{
		if (!CheckRange(point))
		{
			m_bMovePtSNRLuma = TRUE;
			m_ptDropSNRLuma = point;
			DrawSNRMapCurve();
		}
	}
	else if (m_rectSNRChroma.PtInRect(point) && m_bStartPtSNRChroma)
	{
		if (!CheckRange(point))
		{
			m_bMovePtSNRChroma = TRUE;
			m_ptDropSNRChroma = point;
			DrawSNRMapCurve();
		}
	}

	CDialog::OnMouseMove(nFlags, point);
}

void CNoiseReductionNewSub3Dlg::DrawSNRValue(CPoint pt, DPOINT dptValue, void *pDC, int nIDC, int index)
{
	CMemDCEx *pMemDC = (CMemDCEx *)pDC;

	pt.Offset(-50, -20);
	if (pt.x < 0) pt.x = 0; 
	else if (pt.x+100 > pMemDC->m_rect.right) pt.x = pMemDC->m_rect.right-100;
	if (pt.y < 0) pt.y = 0;
	else if (pt.y+15 > pMemDC->m_rect.bottom) pt.x = pMemDC->m_rect.bottom-15;

	TCHAR szText[30] = _T("");
	CMemDCEx magMemDC(GetDlgItem(nIDC), CONST_COLOR_Y, CRect(pt, CSize(100, 15)));

	magMemDC.SetAutoBltBack(FALSE);
	magMemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	sprintf_s(szText, _T("Th%d=%d,Gain%d=%d"), index+1, (DWORD)dptValue.x, index+1, (DWORD)dptValue.y);
	magMemDC.DrawColorText(szText, magMemDC.m_rect, DT_CENTER|DT_VCENTER|DT_SINGLELINE, 0);

	BLENDFUNCTION blend;
	blend.BlendOp = AC_SRC_OVER;
	blend.BlendFlags = 0;
	blend.SourceConstantAlpha = 160;
	blend.AlphaFormat = 0;

	AlphaBlend(pMemDC->m_hDC,magMemDC.m_rect.left,magMemDC.m_rect.top,magMemDC.m_rect.Width(),magMemDC.m_rect.Height(),
		magMemDC.m_hDC,magMemDC.m_rect.left,magMemDC.m_rect.top,magMemDC.m_rect.Width(),magMemDC.m_rect.Height(),blend);
}

void CNoiseReductionNewSub3Dlg::DrawSNRSlope(void *pDC, BYTE setPtSelSNR, BOOL bLuma)
{
	CMemDCEx *pMemDC = (CMemDCEx *)pDC;
	SNR_SET *pSNRSet;
	CRect rectPoint;
	CPoint pt;
	int i, j, penStyle, penThin, brushSize;
	COLORREF penColor;

	for (i=0; i<NR_TAB_NUM; i++)
	{
		pSNRSet = (bLuma) ? &m_pDlgSNR[i].m_SNRSet_Luma[g_pNoiseReduction->m_nNRMapIdxSel] : &m_pDlgSNR[i].m_SNRSet_Chroma[g_pNoiseReduction->m_nNRMapIdxSel];
		penStyle = (i == m_nSNRTabSel) ? PS_SOLID : PS_DOT;
		penThin = (i == m_nSNRTabSel) ? 2 : 1;
		brushSize = (i == m_nSNRTabSel) ? 4 : 3;
		if (i == NR_TAB_WEAK)
			penColor = RGB(205, 0, 0);
		else if (i == NR_TAB_MEDIUM)
			penColor = RGB(34, 139, 34);
		else if (i == NR_TAB_STRONG)
			penColor = RGB(0, 0, 255);
		else
			penColor = RGB(145, 44, 238);

		for (j=0; j<SNR_MAP_TH_NUM; j++)
		{
			pMemDC->DrawValueColorLine(0, pSNRSet->snr_gain[0], pSNRSet->snr_th[0], pSNRSet->snr_gain[0], penStyle, penThin, penColor);
			pMemDC->DrawValueColorLine(pSNRSet->snr_th[0], pSNRSet->snr_gain[0], pSNRSet->snr_th[1], pSNRSet->snr_gain[1], penStyle, penThin, penColor);
			pMemDC->DrawValueColorLine(pSNRSet->snr_th[1], pSNRSet->snr_gain[1], 255, pSNRSet->snr_gain[1], penStyle, penThin, penColor);
			pt = pMemDC->ValueToPoint(pSNRSet->snr_th[j], pSNRSet->snr_gain[j]);
			if (pSNRSet->snr_th[j] == 0)
				rectPoint = CRect(pt.x, pt.y-brushSize, pt.x+brushSize, pt.y+brushSize);
			else if (pSNRSet->snr_gain[j] == SNR_GAIN_MAXVAL)
				rectPoint = CRect(pt.x-brushSize, pt.y, pt.x+brushSize, pt.y+brushSize);
			else
				rectPoint = CRect(pt.x-(brushSize-1), pt.y-(brushSize-1), pt.x+(brushSize-1), pt.y+(brushSize-1));

			pMemDC->FillRectColor(rectPoint, (i == m_nSNRTabSel && j == setPtSelSNR) ? RGB(0, 0, 0) : penColor);
		}
	}
}

void CNoiseReductionNewSub3Dlg::DrawSNRMapCurve()
{
	SNR_SET *pSNRSetLuma = &m_pDlgSNR[m_nSNRTabSel].m_SNRSet_Luma[g_pNoiseReduction->m_nNRMapIdxSel];
	SNR_SET *pSNRSetChroma = &m_pDlgSNR[m_nSNRTabSel].m_SNRSet_Chroma[g_pNoiseReduction->m_nNRMapIdxSel];
	CMemDCEx MemDCLuma(GetDlgItem(IDC_SNR_LUMA_MAP_CURVE), GetSysColor(COLOR_ACTIVEBORDER));
	CMemDCEx MemDCChroma(GetDlgItem(IDC_SNR_CHROMA_MAP_CURVE), GetSysColor(COLOR_ACTIVEBORDER));
	CPoint pt;
	DPOINT dptValue;
	int i;

	MemDCLuma.SetCoord(0, 0, SNR_TH_MAXVAL+1, SNR_GAIN_MAXVAL);
	MemDCChroma.SetCoord(0, 0, SNR_TH_MAXVAL+1, SNR_GAIN_MAXVAL);

	//Draw Value
	for (i=0; i<SNR_MAP_TH_NUM; i++)
	{
		if (m_nSetPtSelSNRLuma == i)
		{
			if (m_bMovePtSNRLuma)
			{
				pt.x = abs(m_ptDropSNRLuma.x-m_rectSNRLuma.left);
				pt.y = abs(m_ptDropSNRLuma.y-m_rectSNRLuma.top);
				dptValue = MemDCLuma.PointToValue(pt);
				pSNRSetLuma->snr_th[i] = dptValue.x;
				pSNRSetLuma->snr_gain[i] = dptValue.y;
				m_pDlgSNR[m_nSNRTabSel].CalcSlope(pSNRSetLuma);
			}
			else
			{
				dptValue.x = (double)pSNRSetLuma->snr_th[i];
				dptValue.y = (double)pSNRSetLuma->snr_gain[i];
				pt = MemDCLuma.ValueToPoint(dptValue.x, dptValue.y);
			}
			DrawSNRValue(pt, dptValue, &MemDCLuma, IDC_SNR_LUMA_MAP_CURVE, i);
		}
		else if (m_nSetPtSelSNRChroma == i)
		{
			if (m_bMovePtSNRChroma)
			{
				pt.x = abs(m_ptDropSNRChroma.x-m_rectSNRChroma.left);
				pt.y = abs(m_ptDropSNRChroma.y-m_rectSNRChroma.top);
				dptValue = MemDCChroma.PointToValue(pt);
				pSNRSetChroma->snr_th[i] = dptValue.x;
				pSNRSetChroma->snr_gain[i] = dptValue.y;
				m_pDlgSNR[m_nSNRTabSel].CalcSlope(pSNRSetChroma);
			}
			else
			{
				dptValue.x = (double)pSNRSetChroma->snr_th[i];
				dptValue.y = (double)pSNRSetChroma->snr_gain[i];
				pt = MemDCChroma.ValueToPoint(dptValue.x, dptValue.y);
			}
			DrawSNRValue(pt, dptValue, &MemDCChroma, IDC_SNR_CHROMA_MAP_CURVE, i);
		}
	}

	//Draw Slope
	DrawSNRSlope(&MemDCLuma, m_nSetPtSelSNRLuma, TRUE);
	DrawSNRSlope(&MemDCChroma, m_bMovePtSNRChroma, FALSE);
}

BOOL CNoiseReductionNewSub3Dlg::CheckIsPoint(CPoint point)
{
	SNR_SET *pSNRSetLuma = &m_pDlgSNR[m_nSNRTabSel].m_SNRSet_Luma[g_pNoiseReduction->m_nNRMapIdxSel];
	SNR_SET *pSNRSetChroma = &m_pDlgSNR[m_nSNRTabSel].m_SNRSet_Chroma[g_pNoiseReduction->m_nNRMapIdxSel];
	CCalcDCValue calcDCLuma(GetDlgItem(IDC_SNR_LUMA_MAP_CURVE));
	CCalcDCValue calcDCChroma(GetDlgItem(IDC_SNR_CHROMA_MAP_CURVE));
	calcDCLuma.SetCoord(0, 0, SNR_TH_MAXVAL, SNR_GAIN_MAXVAL);
	calcDCChroma.SetCoord(0, 0, SNR_TH_MAXVAL, SNR_GAIN_MAXVAL);
	DPOINT dpointLuma = calcDCLuma.PointToValue(point, TRUE);
	DPOINT dpointChroma = calcDCChroma.PointToValue(point, TRUE);
	int dTolerance = 5;
	BYTE i;

	//Luma
	for (i=0; i<SNR_MAP_TH_NUM; i++)
	{
		if (abs(pSNRSetLuma->snr_th[i]-dpointLuma.x) < dTolerance && abs(pSNRSetLuma->snr_gain[i]-dpointLuma.y) < dTolerance)
		{
			m_nSetPtSelSNRLuma = i;
			return TRUE;
		}
	}
	//Chroma
	for (i=0; i<SNR_MAP_TH_NUM; i++)
	{
		if (abs(pSNRSetChroma->snr_th[i]-dpointChroma.x) < dTolerance && abs(pSNRSetChroma->snr_gain[i]-dpointChroma.y) < dTolerance)
		{
			m_nSetPtSelSNRChroma = i;
			return TRUE;
		}
	}

	return FALSE;
}

BOOL CNoiseReductionNewSub3Dlg::CheckRange(CPoint point)
{
	SNR_SET *pSNRSet;
	CCalcDCValue calcDCLuma(GetDlgItem(IDC_SNR_LUMA_MAP_CURVE));
	CCalcDCValue calcDCChroma(GetDlgItem(IDC_SNR_CHROMA_MAP_CURVE));
	DPOINT dpoint;
	BYTE PtSel;
	BOOL bOverRange = FALSE;

	if (m_bStartPtSNRLuma)
	{
		pSNRSet = &m_pDlgSNR[m_nSNRTabSel].m_SNRSet_Luma[g_pNoiseReduction->m_nNRMapIdxSel];
		calcDCLuma.SetCoord(0, 0, SNR_TH_MAXVAL, SNR_GAIN_MAXVAL);
		dpoint = calcDCLuma.PointToValue(point, TRUE);
		PtSel = m_nSetPtSelSNRLuma;
	}
	else
	{
		pSNRSet = &m_pDlgSNR[m_nSNRTabSel].m_SNRSet_Chroma[g_pNoiseReduction->m_nNRMapIdxSel];
		calcDCChroma.SetCoord(0, 0, SNR_TH_MAXVAL, SNR_GAIN_MAXVAL);
		dpoint = calcDCChroma.PointToValue(point, TRUE);
		PtSel = m_nSetPtSelSNRChroma;
	}
	if (PtSel == 0)
	{
		if (dpoint.x > pSNRSet->snr_th[1] || dpoint.y < pSNRSet->snr_gain[1])
			bOverRange = TRUE;
	}
	else
	{
		if (dpoint.x < pSNRSet->snr_th[0] || dpoint.y > pSNRSet->snr_gain[0])
			bOverRange = TRUE;
	}

	return bOverRange;
}

void CNoiseReductionNewSub3Dlg::OnSelchangeTabSnr(NMHDR* pNMHDR, LRESULT* pResult) 
{
	TabSnrCtrl(m_ctrlTabSNR.GetCurSel());
	*pResult = 0;
}

void CNoiseReductionNewSub3Dlg::TabSnrCtrl(int nIndex, BOOL bSetValue/*=TRUE*/)
{
	int i;

	m_ctrlTabSNR.SetCurSel(nIndex);
	m_nSNRTabSel = nIndex;

	for (i=0; i<NR_TAB_NUM; i++)
	{
		m_pDlgSNR[i].EnableWindow((i == nIndex) ? TRUE : FALSE);
		m_pDlgSNR[i].ShowWindow((i == nIndex) ? SW_SHOW : SW_HIDE);
	}
	SetDlgItem();
	m_pDlgSNR[nIndex].SetDlgItem(ID_ALL);

	if (g_CFrmConnect->m_bTvConnect && g_pNoiseReduction->m_bNRSync && bSetValue) SetValue(ID_ALL, 0);
}

void CNoiseReductionNewSub3Dlg::UpdateSNRValue(int SNRIndex,int nIDC, WORD value)
{
	m_pDlgSNR[SNRIndex].UpdateValue(nIDC,value);
}

