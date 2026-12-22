/*
*SPDX-FileContributor:  NoiseReductionNewSub2 implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "NoiseReductionNewSub2Dlg.h"
#include "NoiseReductionDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define TNR_MAP_TNR_ENABLE_ADDR 0x5840698c //[0]
#define TNR_MAP_TNRSNR_ENABLE_ADDR 0x58406855 //[1]
#define TNR_MAP_TNRC_ENABLE_ADDR 0x5840698c //[1]
#define TNR_MAP_TNRZ_ENABLE_ADDR 0x5840698c //[2]
#define TNR_MAP_TNRZC_ENABLE_ADDR 0x5840698c //[3]
//TNR=>TNR-SNR=>TNRC=>TNRZ=>TNRZC
//Thr=>[12:0] Range:0~TNR_THR_MAXVAL
//Slp=>[13:0] bit13:+-,for chip 331
//Fac=>[7:0] Range:0~TNR_FAC_MAXVAL
DWORD TNR_MAP_ADDR[TNR_TAB_NUM][TNR_MAP_THR_NUM+TNR_MAP_SLP_NUM+TNR_MAP_FAC_NUM] =
{{0x58406898,0x5840689c,0x584068a0,0x584068a4,0x584068a8,0x584068ac,0x584068b0,0x584068b4,0x584068b8,0x584068bc,0x584068c0,0x58406892,0x58406893,0x58406894,0x58406895,0x58406896,0x58406897},  //vid reg wrap
{0x58406960,0x58406964,0x58406968,0x5840696c,0x58406970,0x58406974,0x58406978,0x5840697c,0x58406980,0x58406984,0x58406988,0x5840695a,0x5840695b,0x5840695c,0x5840695d,0x5840695e,0x5840695f},
{0x584068c4,0x584068c8,0x584068cc,0x584068d0,0x584068d4,0x584068d8,0x584068dc,0x584068e0,0x584068e4,0x584068e8,0x584068ec,0x584068f0,0x584068f1,0x584068f2,0x584068f3,0x584068f4,0x584068f5},
{0x584068fc,0x58406900,0x58406904,0x58406908,0x5840690c,0x58406910,0x58406914,0x58406918,0x5840691c,0x58406920,0x58406924,0x584068f6,0x584068f7,0x584068f8,0x584068f9,0x584068fa,0x584068fb},
{0x58406928,0x5840692c,0x58406930,0x58406934,0x58406938,0x5840693c,0x58406940,0x58406944,0x58406948,0x5840694c,0x58406950,0x58406954,0x58406955,0x58406956,0x58406957,0x58406958,0x58406959}};

extern CNoiseReductionDlg *g_pNoiseReduction;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CNoiseReductionNewSub2Dlg dialog


CNoiseReductionNewSub2Dlg::CNoiseReductionNewSub2Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CNoiseReductionNewSub2Dlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CNoiseReductionNewSub2Dlg)
	//}}AFX_DATA_INIT

	int i;
	for(i = 0; i < MAP_SRCINDEX_MAX_NUM; i++)
	{
		m_bTNRMapEnable[i] = TRUE;
	}
	m_nTNRTabSel = 0;
	m_bDropStartTNR = FALSE;
	m_bMovePtTNR = FALSE;
	InitialMapSrcIndex(m_byNRSrcIndex);
	nNRSub2MapSrcSel = MAP_SRC_DTV_SD;
	nNRSub2MapSrcIdxSel = m_byNRSrcIndex[nNRSub2MapSrcSel];
}

void CNoiseReductionNewSub2Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNoiseReductionNewSub2Dlg)
	DDX_Control(pDX, IDC_TAB_NR_TNR, m_ctrlTabTNR);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNoiseReductionNewSub2Dlg, CDialog)
	//{{AFX_MSG_MAP(CNoiseReductionNewSub2Dlg)
	ON_WM_PAINT()
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_NR_TNR, OnSelchangeTabTnr)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	//ON_BN_CLICKED(IDC_BTN_GET_TNR_HG, OnBtnGetHistogram)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNoiseReductionNewSub2Dlg message handlers
void CNoiseReductionNewSub2Dlg::InitialValue()
{
	int i, j;
	for (i= 0; i<NR_TAB_NUM; i++)
	{
		for (j=0; j<MAP_SRCINDEX_MAX_NUM; j++)
		{
			m_pDlgTNR[i].InitialValue(i, j);
			m_pDlgTNR[i].CalcSlope(&m_pDlgTNR[i].m_TNRSet[j]);
		}
	}
}

int CNoiseReductionNewSub2Dlg::HandleSlp(int slp, BOOL bSetHW)
{
	int slpVal = slp;


	if (bSetHW)
	{
		if (slp < 0)
		{
			slp = -slp;
			slp |= (1<<13);
		}
	}
	else if (slp>>13 & 1)
	{
		slp &= ~(0x1<<13);
		slp = -slp;
	}
	

	return slp;
}

void CNoiseReductionNewSub2Dlg::SetApplyTo(int srcIdx, int typeIdx)
{
	TNR_SET *TNRSet, *TNRSetSrc;
	int i, j, index = typeIdx;

	for (i=0; i<NR_TAB_NUM-1; i++)
	{
		if (typeIdx == ID_ALL)
		{
			index = i;
			TNRSetSrc = &m_pDlgTNR[index].m_TNRSet[g_pNoiseReduction->m_nNRMapIdxSel];
		}
		else
		{
			TNRSetSrc = &m_pDlgTNR[m_nTNRTabSel].m_TNRSet[g_pNoiseReduction->m_nNRMapIdxSel];
		}
		if (srcIdx == ID_ALL)
		{
			for (j=0; j<MAP_SRCINDEX_MAX_NUM; j++)
			{
				TNRSet = &m_pDlgTNR[index].m_TNRSet[j];
				memcpy(TNRSet, TNRSetSrc, sizeof(TNR_SET));
			}
		}
		else
		{
			TNRSet = &m_pDlgTNR[index].m_TNRSet[srcIdx];
			memcpy(TNRSet, TNRSetSrc, sizeof(TNR_SET));
		}
		if (typeIdx != ID_ALL) break;
	}
}

void CNoiseReductionNewSub2Dlg::SetModifiedValue(int PtSelTNR)
{
	if (g_CFrmConnect->m_bTvConnect && g_pNoiseReduction->m_bNRSync)
	{
		SetValue(0, IDC_SPIN_TNR_MAP_FAC0);
	}
}
static void FillTnrPara(TNR_PARA* pPara, const TNR_SET* pTNRSet)
{
	pPara->th_0 = pTNRSet->tnr_map_thr[0];
	pPara->th_1 = pTNRSet->tnr_map_thr[1];
	pPara->th_2 = pTNRSet->tnr_map_thr[2];
	pPara->th_3 = pTNRSet->tnr_map_thr[3];
	pPara->th_4 = pTNRSet->tnr_map_thr[4];
	pPara->slp_0 = pTNRSet->tnr_map_slp[0];
	pPara->slp_1 = pTNRSet->tnr_map_slp[1];
	pPara->slp_2 = pTNRSet->tnr_map_slp[2];
	pPara->slp_3 = pTNRSet->tnr_map_slp[3];
	pPara->slp_4 = pTNRSet->tnr_map_slp[4];
	pPara->slp_5 = pTNRSet->tnr_map_slp[5];
	pPara->fac_0 = pTNRSet->tnr_map_fac[0];
	pPara->fac_1 = pTNRSet->tnr_map_fac[1];
	pPara->fac_2 = pTNRSet->tnr_map_fac[2];
	pPara->fac_3 = pTNRSet->tnr_map_fac[3];
	pPara->fac_4 = pTNRSet->tnr_map_fac[4];
	pPara->fac_5 = pTNRSet->tnr_map_fac[5];
	pPara->alpha_init = pTNRSet->alpha_init;
}

void CNoiseReductionNewSub2Dlg::SetValue(int nID, int nItem)
{
	int tabSel = g_pNoiseReduction->m_nNRTabSel-NR_TAB_SEL_TNR;
	TNR_SET* pTNRSet = &m_pDlgTNR[m_nTNRTabSel].m_TNRSet[m_pDlgTNR[m_nTNRTabSel].GetActiveMapIdx()];
	BOOL bRet;
	int subCmd = 0;
	BOOL bIsVirtual = (tabSel == TNR_TAB_TNR || tabSel == TNR_TAB_TNRZ);
	void* pRegBuf;
	int regSize;

	if (tabSel < TNR_TAB_TNR || tabSel > TNR_TAB_TNRZC)
		return;

	switch(tabSel)
	{
	case TNR_TAB_TNR:
		subCmd = E_TNR;
		break;
	case TNR_TAB_TNRSNR:
		subCmd = E_TNR_SNR;
		break;
	case TNR_TAB_TNRC:
		subCmd = E_TNRC;
		break;
	case TNR_TAB_TNRZ:
		subCmd = E_TNRZ;
		break;
	case TNR_TAB_TNRZC:
		subCmd = E_TNRZC;
		break;
	default:
		break;
	}

	if (bIsVirtual)
	{
		m_tnrReg.tnr_map_en = m_bTNRMapEnable[g_pNoiseReduction->m_nNRMapIdxSel];
		FillTnrPara(&m_tnrReg.tnr_para, pTNRSet);
		FillTnrPara(&m_tnrReg.v_tnr_para, pTNRSet);
		pRegBuf = &m_tnrReg;
		regSize = sizeof(TNR_REG);
	}
	else
	{
		m_tnrCReg.tnr_map_en = m_bTNRMapEnable[g_pNoiseReduction->m_nNRMapIdxSel];
		FillTnrPara(&m_tnrCReg.tnr_para, pTNRSet);
		pRegBuf = &m_tnrCReg;
		regSize = sizeof(TNR_C_REG);
	}

	bRet = g_CFrmConnect->WriteTuningModule(subCmd, BSL_CMD_WRITE_TUNING_MODULE, pRegBuf, regSize);
	if (!bRet)
	{
		AfxMessageBox("Write TNR Parameter Failed!");
		return;
	}
	else if(subCmd == E_TNRZC)
	{
		//AfxMessageBox("Write TNR Parameter Successed");
	}
}
/*
void CNoiseReductionNewSub2Dlg::SetValue(int nID, int nItem)
{
	int tabSel = g_pNoiseReduction->m_nNRTabSel-NR_TAB_SEL_TNR;
	TNR_SET *pTNRSet = &m_pDlgTNR[m_nTNRTabSel].m_TNRSet[g_pNoiseReduction->m_nNRMapIdxSel];
	DWORD *pTNRADDR = TNR_MAP_ADDR[tabSel];
	BYTE index = 0;
	int MapEnableTemp = 0;

	MapEnableTemp = m_bTNRMapEnable[g_pNoiseReduction->m_nNRMapIdxSel];

	if (nItem == IDC_CHECK_TNR_MAP_ENABLE || nID == ID_ALL)
	{
		switch(tabSel)
		{
		case TNR_TAB_TNR:
			break;
		case TNR_TAB_TNRSNR:
			g_CFrmConnect->WriteByteByAddr(TNR_MAP_TNRSNR_ENABLE_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(TNR_MAP_TNRSNR_ENABLE_ADDR, 1, 1)+(MapEnableTemp<<1));
			break;
		case TNR_TAB_TNRC:
			g_CFrmConnect->WriteByteByAddr(TNR_MAP_TNRC_ENABLE_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(TNR_MAP_TNRC_ENABLE_ADDR, 1, 1)+(MapEnableTemp<<1));
			break;
		case TNR_TAB_TNRZ:
			g_CFrmConnect->WriteByteByAddr(TNR_MAP_TNRZ_ENABLE_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(TNR_MAP_TNRZ_ENABLE_ADDR, 2, 2)+(MapEnableTemp<<2));
			break;
		case TNR_TAB_TNRZC:
			g_CFrmConnect->WriteByteByAddr(TNR_MAP_TNRZC_ENABLE_ADDR, g_CFrmConnect->ReadByteMaskByAddrInverse(TNR_MAP_TNRZC_ENABLE_ADDR, 3, 3)+(MapEnableTemp<<3));
			break;
		default:
			break;
		}
	}
	if (nItem == IDC_SPIN_TNR_MAP_THR0 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(pTNRADDR[0], g_CFrmConnect->ReadMaskByAddrInverse(pTNRADDR[0], 0, 12)+pTNRSet->tnr_map_thr[0]);
	}
	if (nItem == IDC_SPIN_TNR_MAP_THR1 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(pTNRADDR[1], g_CFrmConnect->ReadMaskByAddrInverse(pTNRADDR[1], 0, 12)+pTNRSet->tnr_map_thr[1]);
	}
	if (nItem == IDC_SPIN_TNR_MAP_THR2 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(pTNRADDR[2], g_CFrmConnect->ReadMaskByAddrInverse(pTNRADDR[2], 0, 12)+pTNRSet->tnr_map_thr[2]);
	}
	if (nItem == IDC_SPIN_TNR_MAP_THR3 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(pTNRADDR[3], g_CFrmConnect->ReadMaskByAddrInverse(pTNRADDR[3], 0, 12)+pTNRSet->tnr_map_thr[3]);
	}
	if (nItem == IDC_SPIN_TNR_MAP_THR4 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(pTNRADDR[4], g_CFrmConnect->ReadMaskByAddrInverse(pTNRADDR[4], 0, 12)+pTNRSet->tnr_map_thr[4]);
	}
	index = TNR_MAP_THR_NUM;
	if (nItem == IDC_EDIT_TNR_MAP_SLP0 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(pTNRADDR[0+index], g_CFrmConnect->ReadMaskByAddrInverse(pTNRADDR[0+index], 0, 13)+HandleSlp(pTNRSet->tnr_map_slp[0], TRUE));
	}
	if (nItem == IDC_EDIT_TNR_MAP_SLP1 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(pTNRADDR[1+index], g_CFrmConnect->ReadMaskByAddrInverse(pTNRADDR[1+index], 0, 13)+HandleSlp(pTNRSet->tnr_map_slp[1], TRUE));
	}
	if (nItem == IDC_EDIT_TNR_MAP_SLP2 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(pTNRADDR[2+index], g_CFrmConnect->ReadMaskByAddrInverse(pTNRADDR[2+index], 0, 13)+HandleSlp(pTNRSet->tnr_map_slp[2], TRUE));
	}
	if (nItem == IDC_EDIT_TNR_MAP_SLP3 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(pTNRADDR[3+index], g_CFrmConnect->ReadMaskByAddrInverse(pTNRADDR[3+index], 0, 13)+HandleSlp(pTNRSet->tnr_map_slp[3], TRUE));
	}
	if (nItem == IDC_EDIT_TNR_MAP_SLP4 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(pTNRADDR[4+index], g_CFrmConnect->ReadMaskByAddrInverse(pTNRADDR[4+index], 0, 13)+HandleSlp(pTNRSet->tnr_map_slp[4], TRUE));
	}
	if (nItem == IDC_EDIT_TNR_MAP_SLP5 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(pTNRADDR[5+index], g_CFrmConnect->ReadMaskByAddrInverse(pTNRADDR[5+index], 0, 13)+HandleSlp(pTNRSet->tnr_map_slp[5], TRUE));
	}
	index = TNR_MAP_THR_NUM+TNR_MAP_SLP_NUM;
	if (nItem == IDC_SPIN_TNR_MAP_FAC0 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(pTNRADDR[0+index], pTNRSet->tnr_map_fac[0]);
	}
	if (nItem == IDC_SPIN_TNR_MAP_FAC1 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(pTNRADDR[1+index], pTNRSet->tnr_map_fac[1]);
	}
	if (nItem == IDC_SPIN_TNR_MAP_FAC2 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(pTNRADDR[2+index], pTNRSet->tnr_map_fac[2]);
	}
	if (nItem == IDC_SPIN_TNR_MAP_FAC3 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(pTNRADDR[3+index], pTNRSet->tnr_map_fac[3]);
	}
	if (nItem == IDC_SPIN_TNR_MAP_FAC4 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(pTNRADDR[4+index], pTNRSet->tnr_map_fac[4]);
	}
	if (nItem == IDC_SPIN_TNR_MAP_FAC5 || nID == ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(pTNRADDR[5+index], pTNRSet->tnr_map_fac[5]);
	}
}

void CNoiseReductionNewSub2Dlg::GetValue()
{
	int tabSel = g_pNoiseReduction->m_nNRTabSel-NR_TAB_SEL_TNR;
	DWORD *pTNRADDR = TNR_MAP_ADDR[tabSel];
	TNR_SET *pTNRSet;
	int i;
	TabTnrCtrl(NR_TAB_CURGET, FALSE);//Set to current page	

	switch(tabSel)
	{
	case TNR_TAB_TNR:
		m_bTNRMapEnable[g_pNoiseReduction->m_nNRMapIdxSel] = g_CFrmConnect->ReadMaskByAddr(TNR_MAP_TNR_ENABLE_ADDR, 0, 0);
		break;
	case TNR_TAB_TNRSNR:
		m_bTNRMapEnable[g_pNoiseReduction->m_nNRMapIdxSel] = g_CFrmConnect->ReadMaskByAddr(TNR_MAP_TNRSNR_ENABLE_ADDR, 1, 1)>>1;
		break;
	case TNR_TAB_TNRC:
		m_bTNRMapEnable[g_pNoiseReduction->m_nNRMapIdxSel] = g_CFrmConnect->ReadMaskByAddr(TNR_MAP_TNRC_ENABLE_ADDR, 1, 1)>>1;
		break;
	case TNR_TAB_TNRZ:
		m_bTNRMapEnable[g_pNoiseReduction->m_nNRMapIdxSel] = g_CFrmConnect->ReadMaskByAddr(TNR_MAP_TNRZ_ENABLE_ADDR, 2, 2)>>2;
		break;
	case TNR_TAB_TNRZC:
		m_bTNRMapEnable[g_pNoiseReduction->m_nNRMapIdxSel] = g_CFrmConnect->ReadMaskByAddr(TNR_MAP_TNRZC_ENABLE_ADDR, 3, 3)>>3;
		break;
	default:
		break;
	}

	pTNRSet = &m_pDlgTNR[m_nTNRTabSel].m_TNRSet[g_pNoiseReduction->m_nNRMapIdxSel];

	for (i=0; i<TNR_MAP_THR_NUM; i++)
	{
		pTNRSet->tnr_map_thr[i] = g_CFrmConnect->ReadMaskByAddr(pTNRADDR[i], 0, 12);
	}
	for (i=0; i<TNR_MAP_SLP_NUM; i++)
	{
		pTNRSet->tnr_map_slp[i] = HandleSlp(g_CFrmConnect->ReadMaskByAddr(pTNRADDR[i+TNR_MAP_THR_NUM], 0, 13), FALSE);
	}
	for (i=0; i<TNR_MAP_FAC_NUM; i++)
	{
		pTNRSet->tnr_map_fac[i] = g_CFrmConnect->ReadByteByAddr(pTNRADDR[i+TNR_MAP_THR_NUM+TNR_MAP_SLP_NUM]);
	}
	CalcValue(pTNRSet);
}
*/
void CNoiseReductionNewSub2Dlg::GetValue()
{
	int tabSel = g_pNoiseReduction->m_nNRTabSel-NR_TAB_SEL_TNR;
	TNR_SET *pTNRSet;
	TabTnrCtrl(NR_TAB_CURGET, FALSE);//Set to current page	
	int subCmd = 0;
	BOOL bIsVirtual = (tabSel == TNR_TAB_TNR || tabSel == TNR_TAB_TNRZ);
	void* pRegBuf = bIsVirtual ? (void*)&m_tnrReg : (void*)&m_tnrCReg;
	int regSize = bIsVirtual ? sizeof(TNR_REG) : sizeof(TNR_C_REG);
	TNR_PARA* pSrcPara;

	if (tabSel < TNR_TAB_TNR || tabSel > TNR_TAB_TNRZC)
		return;

	switch(tabSel)
	{
	case TNR_TAB_TNR:
		subCmd = E_TNR;
		break;
	case TNR_TAB_TNRSNR:
		subCmd = E_TNR_SNR;
		break;
	case TNR_TAB_TNRC:
		subCmd = E_TNRC;
		break;
	case TNR_TAB_TNRZ:
		subCmd = E_TNRZ;
		break;
	case TNR_TAB_TNRZC:
		subCmd = E_TNRZC;
		break;
	default:
		break;
	}
	INT nRet = g_CFrmConnect->ReadTuningModule(subCmd, BSL_CMD_READ_TUNING_MODULE, pRegBuf, regSize);
	if (nRet != regSize)
	{
		CString strMsg;
		strMsg.Format(_T("Read TNR parameter Failed! nRet=%d, sizeof(TNR_REG)=%d"),
			nRet, regSize);
		AfxMessageBox(strMsg);
		return;
	}
	else
	{
		//AfxMessageBox("Read TNR parameter Successed!");
	}
	if (bIsVirtual)
	{
		m_bTNRMapEnable[g_pNoiseReduction->m_nNRMapIdxSel] = m_tnrReg.tnr_map_en;
		pSrcPara = &m_tnrReg.v_tnr_para;
	}
	else
	{
		m_bTNRMapEnable[g_pNoiseReduction->m_nNRMapIdxSel] = m_tnrCReg.tnr_map_en;
		pSrcPara = &m_tnrCReg.tnr_para;
	}

	pTNRSet = &m_pDlgTNR[m_nTNRTabSel].m_TNRSet[m_pDlgTNR[m_nTNRTabSel].GetActiveMapIdx()];

	pTNRSet->tnr_map_thr[0] = pSrcPara->th_0;
	pTNRSet->tnr_map_thr[1] = pSrcPara->th_1;
	pTNRSet->tnr_map_thr[2] = pSrcPara->th_2;
	pTNRSet->tnr_map_thr[3] = pSrcPara->th_3;
	pTNRSet->tnr_map_thr[4] = pSrcPara->th_4;
	pTNRSet->tnr_map_slp[0] = pSrcPara->slp_0;
	pTNRSet->tnr_map_slp[1] = pSrcPara->slp_1;
	pTNRSet->tnr_map_slp[2] = pSrcPara->slp_2;
	pTNRSet->tnr_map_slp[3] = pSrcPara->slp_3;
	pTNRSet->tnr_map_slp[4] = pSrcPara->slp_4;
	pTNRSet->tnr_map_slp[5] = pSrcPara->slp_5;
	pTNRSet->tnr_map_fac[0] = pSrcPara->fac_0;
	pTNRSet->tnr_map_fac[1] = pSrcPara->fac_1;
	pTNRSet->tnr_map_fac[2] = pSrcPara->fac_2;
	pTNRSet->tnr_map_fac[3] = pSrcPara->fac_3;
	pTNRSet->tnr_map_fac[4] = pSrcPara->fac_4;
	pTNRSet->tnr_map_fac[5] = pSrcPara->fac_5;
	pTNRSet->alpha_init = pSrcPara->alpha_init;
	CalcValue(pTNRSet);
	m_pDlgTNR[m_nTNRTabSel].SetDlgItem(ID_ALL);
	Invalidate(FALSE);
}
void CNoiseReductionNewSub2Dlg::CalcValue(TNR_SET *pTNRSet)
{
	WORD value;
	BYTE thrNum = TNR_MAP_THR_NUM, facNum = TNR_MAP_FAC_NUM;

	pTNRSet->tnr_map_thr[thrNum] = TNR_THR_MAXVAL;
	value = pTNRSet->tnr_map_slp[TNR_MAP_SLP_NUM-1]*(pTNRSet->tnr_map_thr[thrNum]-pTNRSet->tnr_map_thr[thrNum-1])/(m_pDlgTNR[0].GetTNRDiv())+pTNRSet->tnr_map_fac[facNum-1];
	if (value > TNR_FAC_MAXVAL)
	{
		pTNRSet->tnr_map_fac[facNum] = TNR_FAC_MAXVAL;
		pTNRSet->tnr_map_thr[thrNum] = ((pTNRSet->tnr_map_fac[facNum]-pTNRSet->tnr_map_fac[facNum-1])*(m_pDlgTNR[0].GetTNRDiv())/pTNRSet->tnr_map_slp[TNR_MAP_SLP_NUM-1])+pTNRSet->tnr_map_thr[thrNum-1];
	}
	else
	{
		pTNRSet->tnr_map_fac[facNum] = value;
	}
}

void CNoiseReductionNewSub2Dlg::SetDlgItem()
{
	if (g_pNoiseReduction == NULL) return;
	int tabSel = g_pNoiseReduction->m_nNRTabSel-NR_TAB_SEL_TNR;
	((CButton*)GetDlgItem(IDC_CHECK_TNR_MAP_ENABLE))->SetCheck(m_bTNRMapEnable[g_pNoiseReduction->m_nNRMapIdxSel]);
}

BOOL CNoiseReductionNewSub2Dlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	int tabSel = g_pNoiseReduction->m_nNRTabSel-NR_TAB_SEL_TNR;
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	int TNRMapEnableTemp = 0;
	switch (wNotify)
	{
	case BN_CLICKED:
		if (nCtrlID == IDC_CHECK_TNR_MAP_ENABLE)
		{
			m_bTNRMapEnable[g_pNoiseReduction->m_nNRMapIdxSel] = ((CButton*)GetDlgItem(nCtrlID))->GetCheck() ? TRUE : FALSE;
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

BOOL CNoiseReductionNewSub2Dlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_LBUTTONDOWN && pMsg->wParam == MK_LBUTTON)
	{
		m_nSetPtSelTNR = 0xff;
	}
	else if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE) return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CNoiseReductionNewSub2Dlg::CreateSubDlg()
{
	CRect rect;
	int i;

	for (i=0; i<NR_TAB_NUM; i++)
	{
		m_ctrlTabTNR.InsertItem(i, g_szStrength[i]);
	}

	m_ctrlTabTNR.GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_ctrlTabTNR.AdjustRect(FALSE, &rect);
	
	for (i=0; i<NR_TAB_NUM; i++)
	{
		m_pDlgTNR[i].Create(IDD_DIALOG_NR_ITEM_TNR, this);
		m_pDlgTNR[i].MoveWindow(&rect, FALSE);
	}
	m_pDlgTNR[NR_TAB_CURGET].m_bIsCurGetPage = TRUE;
}

BOOL CNoiseReductionNewSub2Dlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	GetDlgItem(IDC_TNR_MAP_CURVE)->GetWindowRect(&m_rectTNR);
	this->ScreenToClient(&m_rectTNR);

	CreateSubDlg();
	TabTnrCtrl(m_nTNRTabSel, FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CNoiseReductionNewSub2Dlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	m_nSetPtSelTNR = 0xff;
	DrawTNRMapCurve();

	// Do not call CDialog::OnPaint() for painting messages
}

void CNoiseReductionNewSub2Dlg::OnSelchangeTabTnr(NMHDR* pNMHDR, LRESULT* pResult) 
{
	TabTnrCtrl(m_ctrlTabTNR.GetCurSel());
	*pResult = 0;
}

void CNoiseReductionNewSub2Dlg::TabTnrCtrl(int nIndex, BOOL bSetValue/*=TRUE*/)
{
	int i;

	m_ctrlTabTNR.SetCurSel(nIndex);


	for (i=0; i<NR_TAB_NUM; i++)
	{
		m_pDlgTNR[i].EnableWindow((i == nIndex) ? TRUE : FALSE);
		m_pDlgTNR[i].ShowWindow((i == nIndex) ? SW_SHOW : SW_HIDE);
	}
	m_nTNRTabSel = nIndex;	
	if(nIndex<NR_TAB_NUM)
	{
		SetDlgItem();
		m_pDlgTNR[nIndex].SetDlgItem(ID_ALL);	
	}
	

	if (g_CFrmConnect->m_bTvConnect && g_pNoiseReduction->m_bNRSync) SetValue(ID_ALL, 0);
}

double CNoiseReductionNewSub2Dlg::TransferValue(BOOL bPointToValue, double value)
{
	if (bPointToValue)
	{
		if (value <= TNR_FAC_MAXVAL*2/3)//reduce
		{
			value = value*3/4;
		}
		else//enlarge
		{
			value = value-(TNR_FAC_MAXVAL*2/3);
			value = (TNR_FAC_MAXVAL/2)+(value*3/2);
		}
	}
	else
	{
		if (value <= TNR_FAC_MAXVAL/2)//enlarge
		{
			value = value*4/3;
		}
		else//reduce
		{
			value = value-((TNR_FAC_MAXVAL+1)/2);
			value = (TNR_FAC_MAXVAL*2/3)+value*2/3;
		}
	}

	return value;
}

void CNoiseReductionNewSub2Dlg::DrawTNRMapCurve()
{
	TNR_SET* pTNRSet = &m_pDlgTNR[m_nTNRTabSel].m_TNRSet[m_pDlgTNR[m_nTNRTabSel].GetActiveMapIdx()];
	CMemDCEx MemDC(GetDlgItem(IDC_TNR_MAP_CURVE), GetSysColor(COLOR_ACTIVEBORDER));
	CRect rectPoint;
	CPoint pt;
	DPOINT dptValue;
	int i, j, penStyle, penThin, brushSize, tmpValue;
	double thrVal = 0, facVal = 0;
	COLORREF penColor;
	
	MemDC.SetCoord(0, 0, TNR_THR_MAXVAL+1, TNR_FAC_MAXVAL);

	tmpValue = TNR_FAC_MAXVAL*2/3;
	MemDC.DrawValueColorLine(0, tmpValue, TNR_THR_MAXVAL, tmpValue, PS_SOLID, 1, 0);

	for (i=0; i<TNR_MAP_SLP_NUM+1; i++)
	{
		if (m_nSetPtSelTNR == i)
		{
			if (m_bMovePtTNR)
			{
				pt.x = abs(m_ptDropTNR.x-m_rectTNR.left);
				pt.y = abs(m_ptDropTNR.y-m_rectTNR.top);
				dptValue = MemDC.PointToValue(pt);
				dptValue.y = TransferValue(TRUE, dptValue.y);
				pTNRSet->tnr_map_fac[i] = dptValue.y;
				if (i > 0)
					pTNRSet->tnr_map_thr[i-1] = dptValue.x;

				m_pDlgTNR[m_nTNRTabSel].CalcSlope(pTNRSet);
			}
			else
			{
				dptValue.x = (i > 0) ? (double)pTNRSet->tnr_map_thr[i-1] : 0;
				dptValue.y = (double)pTNRSet->tnr_map_fac[i];
				pt = MemDC.ValueToPoint(dptValue.x, TransferValue(FALSE, dptValue.y));
			}

			pt.Offset(-50, -20);
			if (pt.x < 0) pt.x = 0; 
			else if (pt.x+100 > MemDC.m_rect.right) pt.x = MemDC.m_rect.right-100;
			if (pt.y < 0) pt.y = 0;
			else if (pt.y+15 > MemDC.m_rect.bottom) pt.x = MemDC.m_rect.bottom-15;

			TCHAR szText[30] = _T("");
			CMemDCEx magMemDC(GetDlgItem(IDC_TNR_MAP_CURVE), CONST_COLOR_Y, CRect(pt, CSize(100, 15)));
			magMemDC.SetAutoBltBack(FALSE);
			magMemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
			if (i == 0)
				sprintf_s(szText, _T("X=%d,Fac%d=%d"), 0, i, (DWORD)dptValue.y);
			else
				sprintf_s(szText, _T("Thr%d=%d,Fac%d=%d"), i-1, (DWORD)dptValue.x, i, (DWORD)dptValue.y);
			magMemDC.DrawColorText(szText, magMemDC.m_rect, DT_CENTER|DT_VCENTER|DT_SINGLELINE, 0);

			BLENDFUNCTION blend;
			blend.BlendOp = AC_SRC_OVER;
			blend.BlendFlags = 0;
			blend.SourceConstantAlpha = 160;
			blend.AlphaFormat = 0;

			AlphaBlend(MemDC.m_hDC,magMemDC.m_rect.left,magMemDC.m_rect.top,magMemDC.m_rect.Width(),magMemDC.m_rect.Height(),
				magMemDC.m_hDC,magMemDC.m_rect.left,magMemDC.m_rect.top,magMemDC.m_rect.Width(),magMemDC.m_rect.Height(),blend);
		}
	}

	//Draw Slope
	for (i=0; i<NR_TAB_NUM; i++)
	{
		pTNRSet = &m_pDlgTNR[i].m_TNRSet[m_pDlgTNR[i].GetActiveMapIdx()];
		penStyle = (i == m_nTNRTabSel) ? PS_SOLID : PS_DOT;
		penThin = (i == m_nTNRTabSel) ? 2 : 1;
		brushSize = (i == m_nTNRTabSel) ? 4 : 3;
		if (i == NR_TAB_WEAK)
			penColor = RGB(205, 0, 0);
		else if (i == NR_TAB_MEDIUM)
			penColor = RGB(34, 139, 34);
		else if (i == NR_TAB_STRONG)
			penColor = RGB(0, 0, 255);
		else
			penColor = RGB(145, 44, 238);

		for (j=0; j<TNR_MAP_SLP_NUM+1; j++)
		{
			thrVal = (j > 0) ? (double)pTNRSet->tnr_map_thr[j-1] : 0;
			facVal = TransferValue(FALSE, (double)pTNRSet->tnr_map_fac[j]);
			if (j != TNR_MAP_SLP_NUM)
			{
				MemDC.DrawValueColorLine(thrVal, facVal, pTNRSet->tnr_map_thr[j], TransferValue(FALSE, pTNRSet->tnr_map_fac[j+1]), penStyle, penThin, penColor);
			}
			pt = MemDC.ValueToPoint(thrVal, facVal);
			if (thrVal == 0)
				rectPoint = CRect(pt.x, pt.y-brushSize, pt.x+brushSize, pt.y+brushSize);
			else if (facVal == TNR_FAC_MAXVAL)
				rectPoint = CRect(pt.x-brushSize, pt.y, pt.x+brushSize, pt.y+brushSize);
			else
				rectPoint = CRect(pt.x-(brushSize-1), pt.y-(brushSize-1), pt.x+(brushSize-1), pt.y+(brushSize-1));

			MemDC.FillRectColor(rectPoint, (i == m_nTNRTabSel && j == m_nSetPtSelTNR) ? RGB(0, 0, 0) : penColor);
		}
	}
}

BOOL CNoiseReductionNewSub2Dlg::CheckIsPoint(CPoint point)
{
	TNR_SET* pTNRSet = &m_pDlgTNR[m_nTNRTabSel].m_TNRSet[m_pDlgTNR[m_nTNRTabSel].GetActiveMapIdx()];
	CCalcDCValue calcDC(GetDlgItem(IDC_TNR_MAP_CURVE));
	calcDC.SetCoord(0, 0, TNR_THR_MAXVAL, TNR_FAC_MAXVAL);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	WORD thrVal, facVal;
	int dTolerance = 5;
	int i;

	dpoint.y = TransferValue(TRUE, dpoint.y);

	for (i=0; i<TNR_MAP_SLP_NUM+1; i++)
	{
		thrVal = (i > 0) ? (double)pTNRSet->tnr_map_thr[i-1] : 0;
		facVal = (double)pTNRSet->tnr_map_fac[i];

		if (abs(thrVal-dpoint.x) < dTolerance && abs(facVal-dpoint.y) < dTolerance)
		{
			m_nSetPtSelTNR = i;
			return TRUE;
		}
	}

	return FALSE;
}

BOOL CNoiseReductionNewSub2Dlg::CheckRange(CPoint point)
{
	TNR_SET* pTNRSet = &m_pDlgTNR[m_nTNRTabSel].m_TNRSet[m_pDlgTNR[m_nTNRTabSel].GetActiveMapIdx()];
	CCalcDCValue calcDC(GetDlgItem(IDC_TNR_MAP_CURVE));
	calcDC.SetCoord(0, 0, TNR_THR_MAXVAL, TNR_FAC_MAXVAL);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	WORD thrVal, facVal;
	BYTE PtSel = m_nSetPtSelTNR;
	BOOL bOverRange = FALSE;

	dpoint.y = TransferValue(TRUE, dpoint.y);

	return bOverRange;
}

void CNoiseReductionNewSub2Dlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rectTNR.PtInRect(point) && CheckIsPoint(point))
	{
		GetDlgItem(IDC_TNR_MAP_CURVE)->SetFocus();
		m_bDropStartTNR = TRUE;
		DrawTNRMapCurve();
	}

	CDialog::OnLButtonDown(nFlags, point);
}

void CNoiseReductionNewSub2Dlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if (m_bDropStartTNR)
	{
		if (m_bMovePtTNR)
		{
			m_bMovePtTNR = FALSE;
			m_pDlgTNR[m_nTNRTabSel].SetDlgItem(ID_ALL);
			SetModifiedValue(m_nSetPtSelTNR);
		}
		m_bDropStartTNR = FALSE;
	}

	CDialog::OnLButtonUp(nFlags, point);
}

void CNoiseReductionNewSub2Dlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (m_rectTNR.PtInRect(point) && m_bDropStartTNR)
	{
		if (!CheckRange(point))
		{
			m_bMovePtTNR = TRUE;
			m_ptDropTNR = point;
			DrawTNRMapCurve();
		}
	}

	CDialog::OnMouseMove(nFlags, point);
}

void CNoiseReductionNewSub2Dlg::UpdateTNRValue(int TNRIndex,int nIDC, WORD value)
{
	m_pDlgTNR[TNRIndex].UpdateValue(nIDC,value);
}