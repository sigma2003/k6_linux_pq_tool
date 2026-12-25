// VideoDecoderDeMesh.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VideoDecoderDeMesh.h"
#include "VideoDecoderDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CVideoDecoderDlg *g_pVideoDecoder;
extern CFrmConnect* g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderDeMesh dialog


CVideoDecoderDeMesh::CVideoDecoderDeMesh(CWnd* pParent /*=NULL*/)
	: CDialog(CVideoDecoderDeMesh::IDD, pParent)
{
	//{{AFX_DATA_INIT(CVideoDecoderDeMesh)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CVideoDecoderDeMesh::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVideoDecoderDeMesh)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVideoDecoderDeMesh, CDialog)
	//{{AFX_MSG_MAP(CVideoDecoderDeMesh)
	ON_WM_HSCROLL()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderDeMesh message handlers




BOOL CVideoDecoderDeMesh::UpdateValue(int nIDC, BYTE value)
{
	g_pVideoDecoder->InvalidateOriginalData();
	DEMESH *pDeMesh = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].DeMesh;

	switch(nIDC)
	{
		case IDC_CHECK_DEMESH_STRENGTH_PRE_EN:
			pDeMesh->DeMesh_Strength_Pre_En = value;
			break;
		case IDC_CHECK_DEMESH_STRENGTH_POST_EN:
			pDeMesh->DeMesh_Strength_Post_En = value;
			break;	
		case IDC_SCROLLBAR_SEMESH_STRENGTH_PRE:	
			pDeMesh->DeMesh_Strength_Pre = value;
			break;
		case IDC_SCROLLBAR_SEMESH_STRENGTH_POST:	
			pDeMesh->DeMesh_Strength_Post = value;
			break;
		case IDC_SCROLLBAR_SEMESH_STRENGTH_MOTION:
			pDeMesh->DeMesh_Strength_Motion = value;
			break;
		case IDC_SCROLLBAR_SEMESH_STRENGTH_PIPE_DELAY:
			pDeMesh->DeMesh_Strength_Pipe_Delay = value;
			break;
		case IDC_CHECK_DEMESH_STRENGTH_FLAG_MODE:
			pDeMesh->DeMesh_Strength_Flag_Mode = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_TH_1:
			pDeMesh->Comb_DeMesh_TH_1 = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_TH_2:
			pDeMesh->Comb_DeMesh_TH_2 = value;
			break;	
		case IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_1D_TH:
			pDeMesh->Comb_DeMesh_HFY_Low_Sat_1d_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_1D_TH:
			pDeMesh->Comb_DeMesh_HFY_Mid_Sat_1d_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_1D_TH:
			pDeMesh->Comb_DeMesh_HFY_High_Sat_1d_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_2D_TH:	
			pDeMesh->Comb_DeMesh_HFY_Low_Sat_2d_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_2D_TH:
			pDeMesh->Comb_DeMesh_HFY_Mid_Sat_2d_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_2D_TH:
			pDeMesh->Comb_DeMesh_HFY_High_Sat_2d_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_3D_TH:
			pDeMesh->Comb_DeMesh_HFY_Low_Sat_3d_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_3D_TH:
			pDeMesh->Comb_DeMesh_HFY_Mid_Sat_3d_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_3D_TH:
			pDeMesh->Comb_DeMesh_HFY_High_Sat_3d_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_CHROMA_TH:
			pDeMesh->Comb_DeMesh_HFY_Low_Sat_Chroma_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_CHROMA_TH:
			pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Chroma_TH  = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_CHROMA_TH:
			pDeMesh->Comb_DeMesh_HFY_High_Sat_chroma_TH  = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_GAIN:
			pDeMesh->Comb_DeMesh_HFY_Low_Sat_Gain = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_GAIN:
			pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Gain = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_GAIN:
			pDeMesh->Comb_DeMesh_HFY_High_Sat_Gain = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_1D_TH:
			pDeMesh->Comb_DeMesh_DC_Low_Sat_1d_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_1D_TH:
			pDeMesh->Comb_DeMesh_DC_Mid_Sat_1d_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_1D_TH:
			pDeMesh->Comb_DeMesh_DC_High_Sat_1d_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_2D_TH:
			pDeMesh->Comb_DeMesh_DC_Low_Sat_2d_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_2D_TH:
			pDeMesh->Comb_DeMesh_DC_Mid_Sat_2d_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_2D_TH:
			pDeMesh->Comb_DeMesh_DC_High_Sat_2d_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_3D_TH:
			pDeMesh->Comb_DeMesh_DC_Low_Sat_3d_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_3D_TH:
			pDeMesh->Comb_DeMesh_DC_Mid_Sat_3d_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_3D_TH:
			pDeMesh->Comb_DeMesh_DC_High_Sat_3d_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_CHROMA_TH:
			pDeMesh->Comb_DeMesh_DC_Low_Sat_Chroma_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_CHROMA_TH:
			pDeMesh->Comb_DeMesh_DC_Mid_Sat_Chroma_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_CHROMA_TH:
			pDeMesh->Comb_DeMesh_DC_High_Sat_chroma_TH = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_GAIN:
			pDeMesh->Comb_DeMesh_DC_Low_Sat_Gain = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_GAIN:
			pDeMesh->Comb_DeMesh_DC_Mid_Sat_Gain = value;
			break;
		case IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_GAIN:
			pDeMesh->Comb_DeMesh_DC_High_Sat_Gain = value;
			break;
		case IDC_COMBO_COMB_DEMESH_HFY_MODE:
			pDeMesh->Comb_DeMesh_HFY_Mode = value;
			break;
		case IDC_CHECK_COMB_DEMESH_DC_EN:
			pDeMesh->Comb_DeMesh_DC_En = value;
			break;
		case IDC_CHECK_COMB_DEMESH_HFY_DEBUG:
			pDeMesh->Comb_DeMesh_HFY_Debug = value;
			break;
            case IDC_SCROLLBAR_DEMESH_STRENGTH_PRE_COLOR_THRESHOLD:	
			pDeMesh->DeMesh_Strength_Pre_Color_Threshold = value;
			break;
		case IDC_SCROLLBAR_DEMESH_STRENGTH_POST_COLOR_THRESHOLD:	
			pDeMesh->DeMesh_Strength_Post_Color_Threshold = value;
			break;
	}

	if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync)
	{
		SetValue(nIDC, 0);
	}
	
	return TRUE;
}


void CVideoDecoderDeMesh::SetValue(int nIDC, int nItem)
{
	DEMESH *pDeMesh = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].DeMesh;

	if (nIDC == IDC_CHECK_DEMESH_STRENGTH_PRE_EN || nItem == ITEM_ALL)
	{
		if(g_nChipID >= CHIP_ID_8503)
		{
			g_CFrmConnect->WriteByteByAddr(DEMESH_STRENGTH_PRE_VER2_ADDR, (g_CFrmConnect->ReadByteByAddr(DEMESH_STRENGTH_PRE_VER2_ADDR)&0x7f)+(pDeMesh->DeMesh_Strength_Pre_En<<7));
		}
		else
		{
			g_CFrmConnect->WriteByteByAddr(DEMESH_STRENGTH_PRE_ADDR, (g_CFrmConnect->ReadByteByAddr(DEMESH_STRENGTH_PRE_ADDR)&0x7f)+(pDeMesh->DeMesh_Strength_Pre_En<<7));	
		}
	}
	if (nIDC == IDC_CHECK_DEMESH_STRENGTH_POST_EN || nItem == ITEM_ALL)
	{
		if(g_nChipID >= CHIP_ID_8503)
		{
			g_CFrmConnect->WriteByteByAddr(DEMESH_STRENGTH_POST_VER2_ADDR, (g_CFrmConnect->ReadByteByAddr(DEMESH_STRENGTH_POST_VER2_ADDR)&0x7f)+(pDeMesh->DeMesh_Strength_Post_En<<7));
		}
		else
		{
			g_CFrmConnect->WriteByteByAddr(DEMESH_STRENGTH_POST_ADDR, (g_CFrmConnect->ReadByteByAddr(DEMESH_STRENGTH_POST_ADDR)&0x7f)+(pDeMesh->DeMesh_Strength_Post_En<<7));
		}
	}
	if (nIDC == IDC_EDIT_DEMESH_STRENGTH_PRE || nIDC == IDC_SCROLLBAR_SEMESH_STRENGTH_PRE||nItem == ITEM_ALL)
	{
		if(g_nChipID >= CHIP_ID_8503)
		{
			g_CFrmConnect->WriteByteByAddr(DEMESH_STRENGTH_PRE_VER2_ADDR, (g_CFrmConnect->ReadByteByAddr(DEMESH_STRENGTH_PRE_VER2_ADDR)&0x80)+pDeMesh->DeMesh_Strength_Pre);		
		}
		else
		{
			g_CFrmConnect->WriteByteByAddr(DEMESH_STRENGTH_PRE_ADDR, (g_CFrmConnect->ReadByteByAddr(DEMESH_STRENGTH_PRE_ADDR)&0x80)+pDeMesh->DeMesh_Strength_Pre);	
		}
	}
	if (nIDC == IDC_EDIT_DEMESH_STRENGTH_POST ||  nIDC == IDC_SCROLLBAR_SEMESH_STRENGTH_POST || nItem == ITEM_ALL)
	{
		if(g_nChipID >= CHIP_ID_8503)
		{
			g_CFrmConnect->WriteByteByAddr(DEMESH_STRENGTH_POST_VER2_ADDR, (g_CFrmConnect->ReadByteByAddr(DEMESH_STRENGTH_POST_VER2_ADDR)&0x80)+pDeMesh->DeMesh_Strength_Post);
		}
		else
		{
			g_CFrmConnect->WriteByteByAddr(DEMESH_STRENGTH_POST_ADDR, (g_CFrmConnect->ReadByteByAddr(DEMESH_STRENGTH_POST_ADDR)&0x80)+pDeMesh->DeMesh_Strength_Post);	
		}
	}

	if (nIDC == IDC_CHECK_DEMESH_STRENGTH_FLAG_MODE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DEMESH_STRENGTH_FLAG_MODE_ADDR, (g_CFrmConnect->ReadByteByAddr(DEMESH_STRENGTH_FLAG_MODE_ADDR)&0x7f)+(pDeMesh->DeMesh_Strength_Flag_Mode<<7));	
	}

	if (nIDC == IDC_EDIT_DEMESH_STRENGTH_MOTION ||  nIDC == IDC_SCROLLBAR_SEMESH_STRENGTH_MOTION || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DEMESH_STRENGTH_MOTION_ADDR, (g_CFrmConnect->ReadByteByAddr(DEMESH_STRENGTH_MOTION_ADDR)&0x80)+pDeMesh->DeMesh_Strength_Motion);	
	}

	if (nIDC == IDC_EDIT_DEMESH_STRENGTH_PIPE_DELAY ||  nIDC == IDC_SCROLLBAR_SEMESH_STRENGTH_PIPE_DELAY || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DEMESH_STRENGTH_PIPE_DELAY_ADDR, pDeMesh->DeMesh_Strength_Pipe_Delay);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_TH_1 ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_TH_1 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_TH1_ADDR, pDeMesh->Comb_DeMesh_TH_1);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_TH_2 ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_TH_2 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_TH2_ADDR, pDeMesh->Comb_DeMesh_TH_2);	
	}
	
	if (nIDC == IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_1D_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_1D_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_HFY_LOW_SAT_1D_TH_ADDR, pDeMesh->Comb_DeMesh_HFY_Low_Sat_1d_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_1D_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_1D_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_HFY_MID_SAT_1D_TH_ADDR, pDeMesh->Comb_DeMesh_HFY_Mid_Sat_1d_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_1D_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_1D_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_HFY_HIGH_SAT_1D_TH_ADDR, pDeMesh->Comb_DeMesh_HFY_High_Sat_1d_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_2D_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_2D_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_HFY_LOW_SAT_2D_TH_ADDR, pDeMesh->Comb_DeMesh_HFY_Low_Sat_2d_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_2D_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_2D_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_HFY_MID_SAT_2D_TH_ADDR, pDeMesh->Comb_DeMesh_HFY_Mid_Sat_2d_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_2D_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_2D_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_HFY_HIGH_SAT_2D_TH_ADDR, pDeMesh->Comb_DeMesh_HFY_High_Sat_2d_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_3D_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_3D_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_HFY_LOW_SAT_3D_TH_ADDR, pDeMesh->Comb_DeMesh_HFY_Low_Sat_3d_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_3D_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_3D_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_HFY_MID_SAT_3D_TH_ADDR, pDeMesh->Comb_DeMesh_HFY_Mid_Sat_3d_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_3D_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_3D_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_HFY_HIGH_SAT_3D_TH_ADDR, pDeMesh->Comb_DeMesh_HFY_High_Sat_3d_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_CHROMA_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_CHROMA_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_HFY_LOW_SAT_CHROMA_TH_ADDR, pDeMesh->Comb_DeMesh_HFY_Low_Sat_Chroma_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_CHROMA_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_CHROMA_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_HFY_MID_SAT_CHROMA_TH_ADDR, pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Chroma_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_CHROMA_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_CHROMA_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_HFY_HIGH_SAT_CHROMA_TH_ADDR, pDeMesh->Comb_DeMesh_HFY_High_Sat_chroma_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_GAIN ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_GAIN || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_HFY_LOW_SAT_GAIN_ADDR, (g_CFrmConnect->ReadByteByAddr(COMB_DEMESH_HFY_LOW_SAT_GAIN_ADDR)&0xf0)+pDeMesh->Comb_DeMesh_HFY_Low_Sat_Gain);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_GAIN ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_GAIN || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_HFY_MID_SAT_GAIN_ADDR, (g_CFrmConnect->ReadByteByAddr(COMB_DEMESH_HFY_MID_SAT_GAIN_ADDR)&0xf0)+pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Gain);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_GAIN ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_GAIN || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_HFY_HIGH_SAT_GAIN_ADDR, (g_CFrmConnect->ReadByteByAddr(COMB_DEMESH_HFY_HIGH_SAT_GAIN_ADDR)&0xf0)+pDeMesh->Comb_DeMesh_HFY_High_Sat_Gain);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_1D_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_1D_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_DC_LOW_SAT_1D_TH_ADDR, pDeMesh->Comb_DeMesh_DC_Low_Sat_1d_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_DC_MID_SAT_1D_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_1D_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_DC_MID_SAT_1D_TH_ADDR, pDeMesh->Comb_DeMesh_DC_Mid_Sat_1d_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_1D_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_1D_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_DC_HIGH_SAT_1D_TH_ADDR, pDeMesh->Comb_DeMesh_DC_High_Sat_1d_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_2D_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_2D_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_DC_LOW_SAT_2D_TH_ADDR, pDeMesh->Comb_DeMesh_DC_Low_Sat_2d_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_DC_MID_SAT_2D_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_2D_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_DC_MID_SAT_2D_TH_ADDR, pDeMesh->Comb_DeMesh_DC_Mid_Sat_2d_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_2D_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_2D_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_DC_HIGH_SAT_2D_TH_ADDR, pDeMesh->Comb_DeMesh_DC_High_Sat_2d_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_3D_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_3D_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_DC_LOW_SAT_3D_TH_ADDR, pDeMesh->Comb_DeMesh_DC_Low_Sat_3d_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_DC_MID_SAT_3D_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_3D_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_DC_MID_SAT_3D_TH_ADDR, pDeMesh->Comb_DeMesh_DC_Mid_Sat_3d_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_3D_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_3D_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_DC_HIGH_SAT_3D_TH_ADDR, pDeMesh->Comb_DeMesh_DC_High_Sat_3d_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_CHROMA_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_CHROMA_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_DC_LOW_SAT_CHROMA_TH_ADDR, pDeMesh->Comb_DeMesh_DC_Low_Sat_Chroma_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_DC_MID_SAT_CHROMA_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_CHROMA_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_DC_MID_SAT_CHROMA_TH_ADDR, pDeMesh->Comb_DeMesh_DC_Mid_Sat_Chroma_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_CHROMA_TH ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_CHROMA_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_DC_HIGH_SAT_CHROMA_TH_ADDR, pDeMesh->Comb_DeMesh_DC_High_Sat_chroma_TH);	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_GAIN ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_GAIN || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_DC_LOW_SAT_GAIN_ADDR, (g_CFrmConnect->ReadByteByAddr(COMB_DEMESH_DC_LOW_SAT_GAIN_ADDR)&0x0f)+(pDeMesh->Comb_DeMesh_DC_Low_Sat_Gain<<4));	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_DC_MID_SAT_GAIN ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_GAIN || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_DC_MID_SAT_GAIN_ADDR, (g_CFrmConnect->ReadByteByAddr(COMB_DEMESH_DC_MID_SAT_GAIN_ADDR)&0x0f)+(pDeMesh->Comb_DeMesh_DC_Mid_Sat_Gain<<4));	
	}

	if (nIDC == IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_GAIN ||  nIDC == IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_GAIN || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_DC_HIGH_SAT_GAIN_ADDR, (g_CFrmConnect->ReadByteByAddr(COMB_DEMESH_DC_HIGH_SAT_GAIN_ADDR)&0x0f)+(pDeMesh->Comb_DeMesh_DC_High_Sat_Gain<<4));	
	}

	if (nIDC == IDC_COMBO_COMB_DEMESH_HFY_MODE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_HFY_MODE_ADDR, (g_CFrmConnect->ReadByteByAddr(COMB_DEMESH_HFY_MODE_ADDR)&0xfc)+(pDeMesh->Comb_DeMesh_HFY_Mode));	
	}

	if (nIDC == IDC_CHECK_COMB_DEMESH_HFY_DEBUG || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_HFY_DEBUG_1_ADDR, (g_CFrmConnect->ReadByteByAddr(COMB_DEMESH_HFY_DEBUG_1_ADDR)&0xf0)+(pDeMesh->Comb_DeMesh_HFY_Debug?4:0));
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_HFY_DEBUG_2_ADDR, (g_CFrmConnect->ReadByteByAddr(COMB_DEMESH_HFY_DEBUG_2_ADDR)&0x07)+(pDeMesh->Comb_DeMesh_HFY_Debug?0xa8:0));
	}

	if (nIDC == IDC_CHECK_COMB_DEMESH_DC_EN || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COMB_DEMESH_HFY_MODE_ADDR, (g_CFrmConnect->ReadByteByAddr(COMB_DEMESH_HFY_MODE_ADDR)&0xfb)+(pDeMesh->Comb_DeMesh_DC_En<<2));
	}

	if (nIDC == IDC_EDIT_DEMESH_STRENGTH_PRE_COLOR_THRESHOLD || nIDC == IDC_SCROLLBAR_DEMESH_STRENGTH_PRE_COLOR_THRESHOLD || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DEMESH_STRENGTH_PRE_COLOR_THRESHOLD_ADDR, pDeMesh->DeMesh_Strength_Pre_Color_Threshold);	
	}

    if (nIDC == IDC_EDIT_DEMESH_STRENGTH_PRE_COLOR_THRESHOLD || nIDC == IDC_SCROLLBAR_DEMESH_STRENGTH_POST_COLOR_THRESHOLD || nItem == ITEM_ALL)
    {
        g_CFrmConnect->WriteByteByAddr(DEMESH_STRENGTH_POST_COLOR_THRESHOLD_ADDR, pDeMesh->DeMesh_Strength_Post_Color_Threshold);	
    }

}


BOOL CVideoDecoderDeMesh::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	DEMESH *pDeMesh = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].DeMesh;

	switch (wNotify)
	{
	case BN_CLICKED:
			if (nCtrlID == 1)// Escape empty screen issue while cursor on EDIT/COMBO control
				return TRUE;
		
			if (nCtrlID == IDC_CHECK_DEMESH_STRENGTH_PRE_EN || nCtrlID == IDC_CHECK_DEMESH_STRENGTH_POST_EN || nCtrlID == IDC_CHECK_DEMESH_STRENGTH_FLAG_MODE 
				|| nCtrlID == IDC_CHECK_COMB_DEMESH_DC_EN ||  nCtrlID == IDC_CHECK_COMB_DEMESH_HFY_DEBUG)
			{
				UpdateValue(nCtrlID, ((CButton*)GetDlgItem(nCtrlID))->GetCheck());
			}

			if (nCtrlID == IDC_SCROLLBAR_COMB_DEMESH_TH_1 || nCtrlID == IDC_SCROLLBAR_COMB_DEMESH_TH_2)
			{
				UpdateValue(nCtrlID, ((CButton*)GetDlgItem(nCtrlID))->GetCheck());
				Draw_Status_L_Pic();
				Draw_Status_M_Pic();
				Draw_Status_H_Pic();
			}

		break;
	case EN_CHANGE:
		switch(nCtrlID)
		{
			case IDC_EDIT_DEMESH_STRENGTH_PRE:
				pDeMesh->DeMesh_Strength_Pre = GetDlgItemInt(IDC_EDIT_DEMESH_STRENGTH_PRE);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SEMESH_STRENGTH_PRE))->SetScrollPos(pDeMesh->DeMesh_Strength_Pre);
				LIMIT_RANGE(pDeMesh->DeMesh_Strength_Pre, 0, 127);
				break;
			case IDC_EDIT_DEMESH_STRENGTH_POST:
				pDeMesh->DeMesh_Strength_Post = GetDlgItemInt(IDC_EDIT_DEMESH_STRENGTH_POST);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SEMESH_STRENGTH_POST))->SetScrollPos(pDeMesh->DeMesh_Strength_Post);
				LIMIT_RANGE(pDeMesh->DeMesh_Strength_Post, 0, 127);
				break;
			case IDC_EDIT_COMB_DEMESH_TH_1:
				pDeMesh->Comb_DeMesh_TH_1 = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_TH_1);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_TH_1))->SetScrollPos(pDeMesh->Comb_DeMesh_TH_1);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_TH_1, 0, 255);
				Draw_Status_L_Pic();
				Draw_Status_M_Pic();
				Draw_Status_H_Pic();
				break;
			case IDC_EDIT_COMB_DEMESH_TH_2:
				pDeMesh->Comb_DeMesh_TH_2 = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_TH_2);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_TH_2))->SetScrollPos(pDeMesh->Comb_DeMesh_TH_2);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_TH_2, 0, 255);
				Draw_Status_L_Pic();
				Draw_Status_M_Pic();
				Draw_Status_H_Pic();
				break;	
			case IDC_EDIT_DEMESH_STRENGTH_MOTION:
				pDeMesh->DeMesh_Strength_Motion = GetDlgItemInt(IDC_EDIT_DEMESH_STRENGTH_MOTION);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SEMESH_STRENGTH_MOTION))->SetScrollPos(pDeMesh->DeMesh_Strength_Motion);
				LIMIT_RANGE(pDeMesh->DeMesh_Strength_Motion, 0, 63);
				break;
			case IDC_EDIT_DEMESH_STRENGTH_PIPE_DELAY:
				pDeMesh->DeMesh_Strength_Pipe_Delay = GetDlgItemInt(IDC_EDIT_DEMESH_STRENGTH_PIPE_DELAY);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SEMESH_STRENGTH_PIPE_DELAY))->SetScrollPos(pDeMesh->DeMesh_Strength_Pipe_Delay);
				LIMIT_RANGE(pDeMesh->DeMesh_Strength_Pipe_Delay, 0, 127);
				break;		
			case IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_1D_TH:
				pDeMesh->Comb_DeMesh_HFY_Low_Sat_1d_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_1D_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_1D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Low_Sat_1d_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_HFY_Low_Sat_1d_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_1D_TH:
				pDeMesh->Comb_DeMesh_HFY_Mid_Sat_1d_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_1D_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_1D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Mid_Sat_1d_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_HFY_Mid_Sat_1d_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_1D_TH:
				pDeMesh->Comb_DeMesh_HFY_High_Sat_1d_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_1D_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_1D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_High_Sat_1d_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_HFY_High_Sat_1d_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_2D_TH:
				pDeMesh->Comb_DeMesh_HFY_Low_Sat_2d_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_2D_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_2D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Low_Sat_2d_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_HFY_Low_Sat_2d_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_2D_TH:
				pDeMesh->Comb_DeMesh_HFY_Mid_Sat_2d_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_2D_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_2D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Mid_Sat_2d_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_HFY_Mid_Sat_2d_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_2D_TH:
				pDeMesh->Comb_DeMesh_HFY_High_Sat_2d_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_2D_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_2D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_High_Sat_2d_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_HFY_High_Sat_2d_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_3D_TH:
				pDeMesh->Comb_DeMesh_HFY_Low_Sat_3d_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_3D_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_3D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Low_Sat_3d_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_HFY_Low_Sat_3d_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_3D_TH:
				pDeMesh->Comb_DeMesh_HFY_Mid_Sat_3d_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_3D_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_3D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Mid_Sat_3d_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_HFY_Mid_Sat_3d_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_3D_TH:
				pDeMesh->Comb_DeMesh_HFY_High_Sat_3d_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_3D_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_3D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_High_Sat_3d_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_HFY_High_Sat_3d_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_CHROMA_TH:
				pDeMesh->Comb_DeMesh_HFY_Low_Sat_Chroma_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_CHROMA_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_CHROMA_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Low_Sat_Chroma_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_HFY_Low_Sat_Chroma_TH, 0, 255);
				break;	
			case IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_CHROMA_TH:
				pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Chroma_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_CHROMA_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_CHROMA_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Chroma_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Chroma_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_CHROMA_TH:
				pDeMesh->Comb_DeMesh_HFY_High_Sat_chroma_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_CHROMA_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_CHROMA_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_High_Sat_chroma_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_HFY_High_Sat_chroma_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_GAIN:
				pDeMesh->Comb_DeMesh_HFY_Low_Sat_Gain = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_GAIN);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_GAIN))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Low_Sat_Gain);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_HFY_Low_Sat_Gain, 0, 8);
				break;
			case IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_GAIN:
				pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Gain = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_GAIN);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_GAIN))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Gain);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Gain, 0, 8);
				break;
			case IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_GAIN:
				pDeMesh->Comb_DeMesh_HFY_High_Sat_Gain = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_GAIN);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_GAIN))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_High_Sat_Gain);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_HFY_High_Sat_Gain, 0, 8);
				break;
			case IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_1D_TH:
				pDeMesh->Comb_DeMesh_DC_Low_Sat_1d_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_1D_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_1D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Low_Sat_1d_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_DC_Low_Sat_1d_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_DC_MID_SAT_1D_TH:
				pDeMesh->Comb_DeMesh_DC_Mid_Sat_1d_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_MID_SAT_1D_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_1D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Mid_Sat_1d_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_DC_Mid_Sat_1d_TH, 0, 255);
				break;	
			case IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_1D_TH:
				pDeMesh->Comb_DeMesh_DC_High_Sat_1d_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_1D_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_1D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_High_Sat_1d_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_DC_High_Sat_1d_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_2D_TH:
				pDeMesh->Comb_DeMesh_DC_Low_Sat_2d_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_2D_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_2D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Low_Sat_2d_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_DC_Low_Sat_2d_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_DC_MID_SAT_2D_TH:
				pDeMesh->Comb_DeMesh_DC_Mid_Sat_2d_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_MID_SAT_2D_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_2D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Mid_Sat_2d_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_DC_Mid_Sat_2d_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_2D_TH:
				pDeMesh->Comb_DeMesh_DC_High_Sat_2d_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_2D_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_2D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_High_Sat_2d_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_DC_High_Sat_2d_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_3D_TH:
				pDeMesh->Comb_DeMesh_DC_Low_Sat_3d_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_3D_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_3D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Low_Sat_3d_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_DC_Low_Sat_3d_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_DC_MID_SAT_3D_TH:
				pDeMesh->Comb_DeMesh_DC_Mid_Sat_3d_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_MID_SAT_3D_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_3D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Mid_Sat_3d_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_DC_Mid_Sat_3d_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_3D_TH:
				pDeMesh->Comb_DeMesh_DC_High_Sat_3d_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_3D_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_3D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_High_Sat_3d_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_DC_High_Sat_3d_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_CHROMA_TH:
				pDeMesh->Comb_DeMesh_DC_Low_Sat_Chroma_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_CHROMA_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_CHROMA_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Low_Sat_Chroma_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_DC_Low_Sat_Chroma_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_DC_MID_SAT_CHROMA_TH:
				pDeMesh->Comb_DeMesh_DC_Mid_Sat_Chroma_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_MID_SAT_CHROMA_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_CHROMA_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Mid_Sat_Chroma_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_DC_Mid_Sat_Chroma_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_CHROMA_TH:
				pDeMesh->Comb_DeMesh_DC_High_Sat_chroma_TH = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_CHROMA_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_CHROMA_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_High_Sat_chroma_TH);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_DC_High_Sat_chroma_TH, 0, 255);
				break;
			case IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_GAIN:
				pDeMesh->Comb_DeMesh_DC_Low_Sat_Gain = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_GAIN);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_GAIN))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Low_Sat_Gain);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_DC_Low_Sat_Gain, 0, 8);
				break;
			case IDC_EDIT_COMB_DEMESH_DC_MID_SAT_GAIN:
				pDeMesh->Comb_DeMesh_DC_Mid_Sat_Gain = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_MID_SAT_GAIN);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_GAIN))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Mid_Sat_Gain);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_DC_Mid_Sat_Gain, 0, 8);
				break;
			case IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_GAIN:
				pDeMesh->Comb_DeMesh_DC_High_Sat_Gain = GetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_GAIN);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_GAIN))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_High_Sat_Gain);
				LIMIT_RANGE(pDeMesh->Comb_DeMesh_DC_High_Sat_Gain, 0, 8);
				break;
                   case IDC_EDIT_DEMESH_STRENGTH_PRE_COLOR_THRESHOLD:
				pDeMesh->DeMesh_Strength_Pre_Color_Threshold = GetDlgItemInt(IDC_EDIT_DEMESH_STRENGTH_PRE_COLOR_THRESHOLD);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEMESH_STRENGTH_PRE_COLOR_THRESHOLD))->SetScrollPos(pDeMesh->DeMesh_Strength_Pre_Color_Threshold);
				LIMIT_RANGE(pDeMesh->DeMesh_Strength_Pre_Color_Threshold, 0, 255);
				break;
                   case IDC_EDIT_DEMESH_STRENGTH_POST_COLOR_THRESHOLD:
				pDeMesh->DeMesh_Strength_Post_Color_Threshold = GetDlgItemInt(IDC_EDIT_DEMESH_STRENGTH_POST_COLOR_THRESHOLD);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEMESH_STRENGTH_POST_COLOR_THRESHOLD))->SetScrollPos(pDeMesh->DeMesh_Strength_Post_Color_Threshold);
				LIMIT_RANGE(pDeMesh->DeMesh_Strength_Post_Color_Threshold, 0, 255);
				break;
		}
		
		break;
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_COMB_DEMESH_HFY_MODE)
		{
			UpdateValue(nCtrlID, ((CComboBox*)GetDlgItem(IDC_COMBO_COMB_DEMESH_HFY_MODE))->GetCurSel());
		}
		break;
	default:
		break;
	}

	if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync)
	{
		SetValue(nCtrlID, 0);
	}
	return CDialog::OnCommand(wParam, lParam);
}


BOOL CVideoDecoderDeMesh::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN)
	{
		if (pMsg->wParam==VK_ESCAPE) return TRUE;
	}
	
	return CDialog::PreTranslateMessage(pMsg);
}

void CVideoDecoderDeMesh::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int iPos = pScrollBar->GetScrollPos();
	int nIDC = pScrollBar->GetDlgCtrlID();
	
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
			break;
	}
	pScrollBar->SetScrollPos(iPos);
	
	if (UpdateValue(nIDC, pScrollBar->GetScrollPos()))
	{
		UpdateUI();
	}
	
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL CVideoDecoderDeMesh::OnInitDialog() 
{
	CDialog::OnInitDialog();

	GetDlgItem(IDC_FRAME_COMB_DEMESH_STATUS_L)->GetWindowRect(&m_Rect_Status_L);
	this->ScreenToClient(&m_Rect_Status_L);
	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SEMESH_STRENGTH_PRE))->SetScrollRange(0, 127, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SEMESH_STRENGTH_POST))->SetScrollRange(0, 127, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SEMESH_STRENGTH_MOTION))->SetScrollRange(0, 63, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SEMESH_STRENGTH_PIPE_DELAY))->SetScrollRange(0, 127, TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_TH_1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_TH_2))->SetScrollRange(0, 255, TRUE);
	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_1D_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_1D_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_1D_TH))->SetScrollRange(0, 255, TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_2D_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_2D_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_2D_TH))->SetScrollRange(0, 255, TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_3D_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_3D_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_3D_TH))->SetScrollRange(0, 255, TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_CHROMA_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_CHROMA_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_CHROMA_TH))->SetScrollRange(0, 255, TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_GAIN))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_GAIN))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_GAIN))->SetScrollRange(0, 8, TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_1D_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_1D_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_1D_TH))->SetScrollRange(0, 255, TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_2D_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_2D_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_2D_TH))->SetScrollRange(0, 255, TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_3D_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_3D_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_3D_TH))->SetScrollRange(0, 255, TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_CHROMA_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_CHROMA_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_CHROMA_TH))->SetScrollRange(0, 255, TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_GAIN))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_GAIN))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_GAIN))->SetScrollRange(0, 8, TRUE);

    ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEMESH_STRENGTH_PRE_COLOR_THRESHOLD))->SetScrollRange(0, 255, TRUE);
    ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEMESH_STRENGTH_POST_COLOR_THRESHOLD))->SetScrollRange(0, 255, TRUE);
	UpdateUI();

    if(g_nChipID < CHIP_ID_8503E)
    {
        GetDlgItem(IDC_STATIC_DEMESH_PRE_COLOR_THRESHOLD)->ShowWindow(FALSE);
        GetDlgItem(IDC_SCROLLBAR_DEMESH_STRENGTH_PRE_COLOR_THRESHOLD)->ShowWindow(FALSE);
        GetDlgItem(IDC_EDIT_DEMESH_STRENGTH_PRE_COLOR_THRESHOLD)->ShowWindow(FALSE);
        

        GetDlgItem(IDC_STATIC_DEMESH_POST_COLOR_THRESHOLD)->ShowWindow(FALSE);
        GetDlgItem(IDC_SCROLLBAR_DEMESH_STRENGTH_POST_COLOR_THRESHOLD)->ShowWindow(FALSE);
        GetDlgItem(IDC_EDIT_DEMESH_STRENGTH_POST_COLOR_THRESHOLD)->ShowWindow(FALSE);
        
    }
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CVideoDecoderDeMesh::UpdateUI()
{
	BOOL bSyncTemp = g_pVideoDecoder->m_bSVDSync;
	DEMESH *pDeMesh = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].DeMesh;
	UINT i21CValue= 0;

	g_pVideoDecoder->m_bSVDSync = FALSE;

	//Pre
	((CButton*)GetDlgItem(IDC_CHECK_DEMESH_STRENGTH_PRE_EN))->SetCheck(pDeMesh->DeMesh_Strength_Pre_En);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SEMESH_STRENGTH_PRE))->SetScrollPos(pDeMesh->DeMesh_Strength_Pre, TRUE);
	SetDlgItemInt(IDC_EDIT_DEMESH_STRENGTH_PRE, pDeMesh->DeMesh_Strength_Pre, FALSE);

	((CButton*)GetDlgItem(IDC_CHECK_DEMESH_STRENGTH_POST_EN))->SetCheck(pDeMesh->DeMesh_Strength_Post_En);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SEMESH_STRENGTH_POST))->SetScrollPos(pDeMesh->DeMesh_Strength_Post, TRUE);
	SetDlgItemInt(IDC_EDIT_DEMESH_STRENGTH_POST, pDeMesh->DeMesh_Strength_Post, FALSE);

	if (g_CFrmConnect->m_bTvConnect)
	{
		i21CValue =  g_CFrmConnect->ReadByteByAddr(HROMA_ENHANCE_FALSE_COLOR_ELIMINATE_21C_STATUS_ADDR);
	}
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_21C_STATUS, i21CValue, FALSE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_TH_1))->SetScrollPos(pDeMesh->Comb_DeMesh_TH_1, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_TH_1, pDeMesh->Comb_DeMesh_TH_1, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_TH_2))->SetScrollPos(pDeMesh->Comb_DeMesh_TH_2, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_TH_2, pDeMesh->Comb_DeMesh_TH_2, FALSE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SEMESH_STRENGTH_MOTION))->SetScrollPos(pDeMesh->DeMesh_Strength_Motion, TRUE);
	SetDlgItemInt(IDC_EDIT_DEMESH_STRENGTH_MOTION, pDeMesh->DeMesh_Strength_Motion, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SEMESH_STRENGTH_PIPE_DELAY))->SetScrollPos(pDeMesh->DeMesh_Strength_Pipe_Delay, TRUE);
	SetDlgItemInt(IDC_EDIT_DEMESH_STRENGTH_PIPE_DELAY, pDeMesh->DeMesh_Strength_Pipe_Delay, FALSE);
	
	((CButton*)GetDlgItem(IDC_CHECK_DEMESH_STRENGTH_FLAG_MODE))->SetCheck(pDeMesh->DeMesh_Strength_Flag_Mode);
	((CButton*)GetDlgItem(IDC_CHECK_COMB_DEMESH_HFY_DEBUG))->SetCheck(pDeMesh->Comb_DeMesh_HFY_Debug);
	((CButton*)GetDlgItem(IDC_CHECK_COMB_DEMESH_DC_EN))->SetCheck(pDeMesh->Comb_DeMesh_DC_En);

	((CComboBox*)GetDlgItem(IDC_COMBO_COMB_DEMESH_HFY_MODE))->SetCurSel(pDeMesh->Comb_DeMesh_HFY_Mode);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_1D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Low_Sat_1d_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_1D_TH, pDeMesh->Comb_DeMesh_HFY_Low_Sat_1d_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_1D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Mid_Sat_1d_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_1D_TH, pDeMesh->Comb_DeMesh_HFY_Mid_Sat_1d_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_1D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_High_Sat_1d_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_1D_TH, pDeMesh->Comb_DeMesh_HFY_High_Sat_1d_TH, FALSE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_2D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Low_Sat_2d_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_2D_TH, pDeMesh->Comb_DeMesh_HFY_Low_Sat_2d_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_2D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Mid_Sat_2d_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_2D_TH, pDeMesh->Comb_DeMesh_HFY_Mid_Sat_2d_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_2D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_High_Sat_2d_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_2D_TH, pDeMesh->Comb_DeMesh_HFY_High_Sat_2d_TH, FALSE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_3D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Low_Sat_3d_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_3D_TH, pDeMesh->Comb_DeMesh_HFY_Low_Sat_3d_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_3D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Mid_Sat_3d_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_3D_TH, pDeMesh->Comb_DeMesh_HFY_Mid_Sat_3d_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_3D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_High_Sat_3d_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_3D_TH, pDeMesh->Comb_DeMesh_HFY_High_Sat_3d_TH, FALSE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_CHROMA_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Low_Sat_Chroma_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_CHROMA_TH, pDeMesh->Comb_DeMesh_HFY_Low_Sat_Chroma_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_CHROMA_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Chroma_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_CHROMA_TH, pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Chroma_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_CHROMA_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_High_Sat_chroma_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_CHROMA_TH, pDeMesh->Comb_DeMesh_HFY_High_Sat_chroma_TH, FALSE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_LOW_SAT_GAIN))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Low_Sat_Gain, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_LOW_SAT_GAIN, pDeMesh->Comb_DeMesh_HFY_Low_Sat_Gain, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_MID_SAT_GAIN))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Gain, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_MID_SAT_GAIN, pDeMesh->Comb_DeMesh_HFY_Mid_Sat_Gain, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_HFY_HIGH_SAT_GAIN))->SetScrollPos(pDeMesh->Comb_DeMesh_HFY_High_Sat_Gain, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_HFY_HIGH_SAT_GAIN, pDeMesh->Comb_DeMesh_HFY_High_Sat_Gain, FALSE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_1D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Low_Sat_1d_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_1D_TH, pDeMesh->Comb_DeMesh_DC_Low_Sat_1d_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_1D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Mid_Sat_1d_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_MID_SAT_1D_TH, pDeMesh->Comb_DeMesh_DC_Mid_Sat_1d_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_1D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_High_Sat_1d_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_1D_TH, pDeMesh->Comb_DeMesh_DC_High_Sat_1d_TH, FALSE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_2D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Low_Sat_2d_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_2D_TH, pDeMesh->Comb_DeMesh_DC_Low_Sat_2d_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_2D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Mid_Sat_2d_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_MID_SAT_2D_TH, pDeMesh->Comb_DeMesh_DC_Mid_Sat_2d_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_2D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_High_Sat_2d_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_2D_TH, pDeMesh->Comb_DeMesh_DC_High_Sat_2d_TH, FALSE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_3D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Low_Sat_3d_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_3D_TH, pDeMesh->Comb_DeMesh_DC_Low_Sat_3d_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_3D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Mid_Sat_3d_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_MID_SAT_3D_TH, pDeMesh->Comb_DeMesh_DC_Mid_Sat_3d_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_3D_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_High_Sat_3d_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_3D_TH, pDeMesh->Comb_DeMesh_DC_High_Sat_3d_TH, FALSE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_CHROMA_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Low_Sat_Chroma_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_CHROMA_TH, pDeMesh->Comb_DeMesh_DC_Low_Sat_Chroma_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_CHROMA_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Mid_Sat_Chroma_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_MID_SAT_CHROMA_TH, pDeMesh->Comb_DeMesh_DC_Mid_Sat_Chroma_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_CHROMA_TH))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_High_Sat_chroma_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_CHROMA_TH, pDeMesh->Comb_DeMesh_DC_High_Sat_chroma_TH, FALSE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_LOW_SAT_GAIN))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Low_Sat_Gain, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_LOW_SAT_GAIN, pDeMesh->Comb_DeMesh_DC_Low_Sat_Gain, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_MID_SAT_GAIN))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_Mid_Sat_Gain, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_MID_SAT_GAIN, pDeMesh->Comb_DeMesh_DC_Mid_Sat_Gain, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COMB_DEMESH_DC_HIGH_SAT_GAIN))->SetScrollPos(pDeMesh->Comb_DeMesh_DC_High_Sat_Gain, TRUE);
	SetDlgItemInt(IDC_EDIT_COMB_DEMESH_DC_HIGH_SAT_GAIN, pDeMesh->Comb_DeMesh_DC_High_Sat_Gain, FALSE);

    ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEMESH_STRENGTH_PRE_COLOR_THRESHOLD))->SetScrollPos(pDeMesh->DeMesh_Strength_Pre_Color_Threshold, TRUE);
    SetDlgItemInt(IDC_EDIT_DEMESH_STRENGTH_PRE_COLOR_THRESHOLD, pDeMesh->DeMesh_Strength_Pre_Color_Threshold, FALSE);

    ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEMESH_STRENGTH_POST_COLOR_THRESHOLD))->SetScrollPos(pDeMesh->DeMesh_Strength_Post_Color_Threshold, TRUE);
    SetDlgItemInt(IDC_EDIT_DEMESH_STRENGTH_POST_COLOR_THRESHOLD, pDeMesh->DeMesh_Strength_Post_Color_Threshold, FALSE);

	Draw_Status_L_Pic();
	Draw_Status_M_Pic();
	Draw_Status_H_Pic();
	g_pVideoDecoder->m_bSVDSync = bSyncTemp;
}


void CVideoDecoderDeMesh::Draw_Status_L_Pic()
{
	DEMESH *pDeMesh = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].DeMesh;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_COMB_DEMESH_STATUS_L));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(0,0, 100, 100);	
	
	if (g_CFrmConnect->m_bTvConnect)
	{
		if(pDeMesh->Comb_DeMesh_21C_Status <= pDeMesh->Comb_DeMesh_TH_1) 
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(0,255,0));
		}
		else
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
		}
	}
	else
	{
		MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
	}
	
}

void CVideoDecoderDeMesh::Draw_Status_M_Pic()
{
	DEMESH *pDeMesh = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].DeMesh;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_COMB_DEMESH_STATUS_M));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(0,0, 100, 100);	

	if (g_CFrmConnect->m_bTvConnect)
	{
		pDeMesh->Comb_DeMesh_21C_Status = g_CFrmConnect->ReadByteByAddr(LUMAADJ_COLOR_SATURATION_ADDR);
		if((pDeMesh->Comb_DeMesh_21C_Status > pDeMesh->Comb_DeMesh_TH_1) && (pDeMesh->Comb_DeMesh_21C_Status < pDeMesh->Comb_DeMesh_TH_2)) 
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(0,191,255));
		}
		else
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
		}
	}
	else
	{
		MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
	}
	
}

void CVideoDecoderDeMesh::Draw_Status_H_Pic()
{
	DEMESH *pDeMesh = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].DeMesh;

	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_COMB_DEMESH_STATUS_H));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(0,0, 100, 100);	

	if (g_CFrmConnect->m_bTvConnect)
	{
		pDeMesh->Comb_DeMesh_21C_Status = g_CFrmConnect->ReadByteByAddr(LUMAADJ_COLOR_SATURATION_ADDR);
		if((pDeMesh->Comb_DeMesh_21C_Status >= pDeMesh->Comb_DeMesh_TH_2) && pDeMesh->Comb_DeMesh_TH_2 != 0) 
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(255,60,0));
		}
		else
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
		}
	}
	else
	{
		MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
	}
	
}




