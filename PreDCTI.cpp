/*
*SPDX-FileContributor:  PREDCTI implementation, modify the read/write register address and function.
*/

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "PreDCTI.h"
#include "SLRSharpnessDlg.h"
#include "SharpnessLib.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern int nSharpness_Strength;
extern PREDCTI *gPreDCTI;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// PREDCTI dialog


PREDCTI::PREDCTI(CWnd* pParent /*=NULL*/)
	: CDialog(PREDCTI::IDD, pParent)
{	
	gPreDCTI = (PREDCTI *)this;
	int i,j;
	c[0] = RGB(120,120,255);
	c[1] = RGB(255,0,0);
	c[2] = RGB(0,255,0);
	
	for(i=0;i<3;i++)
	for(j=0;j<6;j++)
	{
		x[i][j]=0;
		y[i][j]=0;
	}
	y[2][0]=255;y[2][1]=255;y[2][2]=255;y[2][3]=255;
	x[2][0]=0;x[2][1]=100;x[2][2]=200;x[2][3]=255;
	x[0][0]=0;x[0][1]=100;x[0][2]=200;x[0][3]=255;
	y[0][4] = -255; y[1][4] = -255; y[2][4] = -255;
	y[0][5] = -255; y[1][5] = -255; y[2][5] = -255;
	x[0][5] = 100; x[1][5] = 100; x[2][5] = 100;
	InitialMapSrcIndex(m_bySrcIndex);
	m_nPreDCTISrcSel = MAP_SRC_DTV_SD;
	m_nPreDCTISrcIdxSel = m_bySrcIndex[m_nPreDCTISrcSel];

	//{{AFX_DATA_INIT(PREDCTI)
	m_PreDCTIReg.para.nScale = 0;
	m_PreDCTIReg.para.bPreDCTI_en = FALSE;
	m_PreDCTIReg.para.nShootTap = 0;
	m_PreDCTIReg.para.nGainTap = 0;
	m_PreDCTIReg.para.nCoef_3 = 0;
	m_PreDCTIReg.para.nCoef_2 = 0;
	m_PreDCTIReg.para.nCoef_1 = 0;
	m_PreDCTIReg.para.nPreChromaFilterLevel = 0;
	m_bSyncWithTV = FALSE;
	m_bRelated = FALSE;
	m_PreDCTIReg.modePara.nGain_lp = -255;
	m_PreDCTIReg.modePara.nSlope_lp= 0;

	m_bRelated = FALSE;
	n_UserUpdate = FALSE;
	m_preDCTI_Sharpness = 1;
	memset(&m_PreDCTIReg,0,sizeof(PRE_DCTI_REG));
	//}}AFX_DATA_INIT

	//initial value
	for(i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
	{
		SetTableValueToDefault(i);
	}
	//memset(&gPreDCTI->m_PRE_DCTI_DATA, 0, sizeof(PRE_DCTI_DATA));
}

void PREDCTI::SetTableValueToDefault(int TableIdx)
{
	gPreDCTI->m_PRE_DCTI_DATA2[TableIdx].bPreDCTI_en = 1;
	gPreDCTI->m_PRE_DCTI_DATA2[TableIdx].bPreChromaFilter_en = 1;
	gPreDCTI->m_PRE_DCTI_DATA2[TableIdx].bPostChromaFilter_en = 1;
	gPreDCTI->m_PRE_DCTI_DATA2[TableIdx].nPreChromaFilterLevel = 0;

	gPreDCTI->m_PRE_DCTI_DATA2[TableIdx].nCoef_1 = 0;
	gPreDCTI->m_PRE_DCTI_DATA2[TableIdx].nCoef_2 = 0;
	gPreDCTI->m_PRE_DCTI_DATA2[TableIdx].nCoef_3 = 0;
	gPreDCTI->m_PRE_DCTI_DATA2[TableIdx].nScale = 0;
	gPreDCTI->m_PRE_DCTI_DATA2[TableIdx].nGainTap= 2;
	gPreDCTI->m_PRE_DCTI_DATA2[TableIdx].nShootTap= 0;

	for(int j=0; j<STRENGTH_INDEX_NUM; j++)
	{
		gPreDCTI->m_PRE_DCTI_DATA[TableIdx][j].nGain_0= 96;
		gPreDCTI->m_PRE_DCTI_DATA[TableIdx][j].nGain_1= 96;
		gPreDCTI->m_PRE_DCTI_DATA[TableIdx][j].nGain_2= 64;
		gPreDCTI->m_PRE_DCTI_DATA[TableIdx][j].nTh0= 16;
		gPreDCTI->m_PRE_DCTI_DATA[TableIdx][j].nTh1= 180;
		gPreDCTI->m_PRE_DCTI_DATA[TableIdx][j].nSlope0= 100;
		gPreDCTI->m_PRE_DCTI_DATA[TableIdx][j].nSlope1 = 100;
		gPreDCTI->m_PRE_DCTI_DATA[TableIdx][j].nGain_lp= -255;
		gPreDCTI->m_PRE_DCTI_DATA[TableIdx][j].nSlope_lp = 0;
	}
}

void PREDCTI::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(PREDCTI)
	//DDX_Text(pDX, IDC_EDIT_SCALE, m_PreDCTIReg.para.nScale);
	//DDX_Check(pDX, IDC_CHECK_PreDCTI, m_PreDCTIReg.para.bPreDCTI_en);
	//DDX_Text(pDX, IDC_EDIT_SHOOT_TAP, m_PreDCTIReg.para.nShootTap);
	//DDX_Text(pDX, IDC_EDIT_GAIN_TAP, m_PreDCTIReg.para.nGainTap);
	////DDX_Check(pDX, IDC_CHK_PREDCTI_Pre_Chroma_Enable, m_PreDCTIReg.para.bPreChromaFilter_en);
	//DDX_Check(pDX, IDC_CHK_PREDCTI_Post_Chroma_Filter, m_PreDCTIReg.para.bPostChromaFilter_en);
	//DDX_Text(pDX, IDC_EDIT_Pre_Chroma_Filter_Level, m_PreDCTIReg.para.nPreChromaFilterLevel);

	DDX_Text(pDX, IDC_EDIT_PREDCTI_GAIN2, m_PreDCTIReg.modePara.nGain_2);
	DDX_Text(pDX, IDC_EDIT_PREDCTI_GAIN1, m_PreDCTIReg.modePara.nGain_1);
	DDX_Text(pDX, IDC_EDIT_PREDCTI_GAIN0, m_PreDCTIReg.modePara.nGain_0);
	//DDX_Check(pDX, IDC_CHK_PREDCTI_SYNC, m_bSyncWithTV);
	//DDX_Text(pDX, IDC_EDIT_PREDCTI_SLOPE0, m_PreDCTIReg.modePara.nSlope0);
	//DDX_Text(pDX, IDC_EDIT_PREDCTI_SLOPE1, m_PreDCTIReg.modePara.nSlope1);
	//DDX_Text(pDX, IDC_EDIT_PREDCTI_TH0, m_PreDCTIReg.modePara.nTh0);
	//DDX_Text(pDX, IDC_EDIT_PREDCTI_TH1, m_PreDCTIReg.modePara.nTh1);

	//DDX_Text(pDX, IDC_EDIT_PREDCTI_GAIN_LP, m_PreDCTIReg.modePara.nGain_lp);
	//DDX_Text(pDX, IDC_EDIT_PREDCTI_SLOPE_LP, m_PreDCTIReg.modePara.nSlope_lp);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(PREDCTI, CDialog)
	//{{AFX_MSG_MAP(PREDCTI)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_BUTTON_SetIndex, OnBUTTONSetIndex)
	ON_BN_CLICKED(IDC_BTN_PREDCTI_GetValue, OnBTNPREDCTIGetValue)
	ON_BN_CLICKED(IDC_BTN_PREDCTI_WriteToTV, OnBTNPREDCTIWriteToTV)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO, OnBtnApplyTo)
	ON_BN_CLICKED(IDC_BTN_RESET, OnBtnReset)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// PREDCTI message handlers
void PREDCTI::DrawBG(CMemDCEx &MemDC_IDC_FRAME_PRE_DCTI)
{
	MemDC_IDC_FRAME_PRE_DCTI.SetBkMode(TRANSPARENT);//(TRANSPARENT);
//	MemDC_IDC_FRAME_PRE_DCTI.SetBkColor(RGB(100,100,100));	
	MemDC_IDC_FRAME_PRE_DCTI.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC_IDC_FRAME_PRE_DCTI.SetCoord(-20, -280, 280, 280);
	MemDC_IDC_FRAME_PRE_DCTI.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	MemDC_IDC_FRAME_PRE_DCTI.DrawValueColorLine(0, 0, 280, 0, PS_SOLID, 2, RGB(96,96,96));//x
	MemDC_IDC_FRAME_PRE_DCTI.DrawValueColorLine(0, -280, 0, 280, PS_SOLID, 2, RGB(96,96,96));//y
	MemDC_IDC_FRAME_PRE_DCTI.DrawValueColorLine(255, 0, 255, 2, PS_SOLID, 4, RGB(96,96,96));//x
	MemDC_IDC_FRAME_PRE_DCTI.DrawValueColorLine(0, 255, 2, 255, PS_SOLID, 2, RGB(96,96,96));//y
	MemDC_IDC_FRAME_PRE_DCTI.DrawValueColorLine(0, -255, 2, -255, PS_SOLID, 2, RGB(96,96,96));//y

	sprintf_s(szText, "%d", 255);
	rectText.SetRect(MemDC_IDC_FRAME_PRE_DCTI.ValueToPoint(250, -20), MemDC_IDC_FRAME_PRE_DCTI.ValueToPoint(265, 10));
	MemDC_IDC_FRAME_PRE_DCTI.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
	
	sprintf_s(szText, "%d", 255);
	rectText.SetRect(MemDC_IDC_FRAME_PRE_DCTI.ValueToPoint(-13, 255-16), MemDC_IDC_FRAME_PRE_DCTI.ValueToPoint(10, 255+16));
	MemDC_IDC_FRAME_PRE_DCTI.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));

	sprintf_s(szText, "%d", -255);
	rectText.SetRect(MemDC_IDC_FRAME_PRE_DCTI.ValueToPoint(-13, -255-16), MemDC_IDC_FRAME_PRE_DCTI.ValueToPoint(10, -255+16));
	MemDC_IDC_FRAME_PRE_DCTI.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));

}

static void InitVarFromTable()
{
	int SrcIdx = gPreDCTI->m_nPreDCTISrcIdxSel;
	gPreDCTI->m_PreDCTIReg.modePara.nGain_0=gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][nSharpness_Strength].nGain_0;
	gPreDCTI->m_PreDCTIReg.modePara.nGain_1=gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][nSharpness_Strength].nGain_1;
	gPreDCTI->m_PreDCTIReg.modePara.nGain_2=gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][nSharpness_Strength].nGain_2;
	gPreDCTI->m_PreDCTIReg.modePara.nTh0=gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][nSharpness_Strength].nTh0;
	gPreDCTI->m_PreDCTIReg.modePara.nTh1=gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][nSharpness_Strength].nTh1;
	gPreDCTI->m_PreDCTIReg.modePara.nSlope0=gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][nSharpness_Strength].nSlope0;
	gPreDCTI->m_PreDCTIReg.modePara.nSlope1=gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][nSharpness_Strength].nSlope1;
	gPreDCTI->m_PreDCTIReg.modePara.nGain_lp = gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][nSharpness_Strength].nGain_lp;
	gPreDCTI->m_PreDCTIReg.modePara.nSlope_lp= gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][nSharpness_Strength].nSlope_lp;

	gPreDCTI->m_PreDCTIReg.para.bPostChromaFilter_en=gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].bPostChromaFilter_en;
	gPreDCTI->m_PreDCTIReg.para.bPreChromaFilter_en=gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].bPreChromaFilter_en;
	gPreDCTI->m_PreDCTIReg.para.bPreDCTI_en=gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].bPreDCTI_en;
	gPreDCTI->m_PreDCTIReg.para.nPreChromaFilterLevel=gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].nPreChromaFilterLevel;
	gPreDCTI->m_PreDCTIReg.para.nCoef_1=gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].nCoef_1;
	gPreDCTI->m_PreDCTIReg.para.nCoef_2=gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].nCoef_2;
	gPreDCTI->m_PreDCTIReg.para.nCoef_3=gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].nCoef_3;
	gPreDCTI->m_PreDCTIReg.para.nGainTap=gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].nGainTap;
	gPreDCTI->m_PreDCTIReg.para.nShootTap=gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].nShootTap;
	gPreDCTI->m_PreDCTIReg.para.nScale=gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].nScale;
}

static void InitVarFromHw()
{
	int bRet = g_CFrmConnect->m_pfReadTuningModule(E_PREDCTI, BSL_CMD_READ_TUNING_MODULE, &(gPreDCTI->m_PreDCTIReg), sizeof(PRE_DCTI_REG));
	if (bRet != sizeof(PRE_DCTI_REG))
	{
		AfxMessageBox("Read PreDCTI Parameter Failed!");
		return;
	}
	else 
	{
		AfxMessageBox("Read PreDCTI Parameter Successed");
	}

}

static void SetValuetoTableVar()
{
	int SrcIdx = gPreDCTI->m_nPreDCTISrcIdxSel;
	gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][nSharpness_Strength].nGain_0=gPreDCTI->m_PreDCTIReg.modePara.nGain_0;
	gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][nSharpness_Strength].nGain_1=gPreDCTI->m_PreDCTIReg.modePara.nGain_1;
	gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][nSharpness_Strength].nGain_2=gPreDCTI->m_PreDCTIReg.modePara.nGain_2;
	gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][nSharpness_Strength].nTh0=gPreDCTI->m_PreDCTIReg.modePara.nTh0;
	gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][nSharpness_Strength].nTh1=gPreDCTI->m_PreDCTIReg.modePara.nTh1;
	gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][nSharpness_Strength].nSlope0=gPreDCTI->m_PreDCTIReg.modePara.nSlope0;
	gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][nSharpness_Strength].nSlope1=gPreDCTI->m_PreDCTIReg.modePara.nSlope1;
	gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][nSharpness_Strength].nGain_lp = gPreDCTI->m_PreDCTIReg.modePara.nGain_lp;
	gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][nSharpness_Strength].nSlope_lp = gPreDCTI->m_PreDCTIReg.modePara.nSlope_lp;

	gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].bPostChromaFilter_en=gPreDCTI->m_PreDCTIReg.para.bPostChromaFilter_en;
	gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].bPreChromaFilter_en=gPreDCTI->m_PreDCTIReg.para.bPreChromaFilter_en;
	gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].bPreDCTI_en=gPreDCTI->m_PreDCTIReg.para.bPreDCTI_en;
	gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].nPreChromaFilterLevel=gPreDCTI->m_PreDCTIReg.para.nPreChromaFilterLevel;
	gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].nCoef_1=gPreDCTI->m_PreDCTIReg.para.nCoef_1;
	gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].nCoef_2=gPreDCTI->m_PreDCTIReg.para.nCoef_2;
	gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].nCoef_3=gPreDCTI->m_PreDCTIReg.para.nCoef_3;
	gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].nGainTap=gPreDCTI->m_PreDCTIReg.para.nGainTap;
	gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].nShootTap=gPreDCTI->m_PreDCTIReg.para.nShootTap;
	gPreDCTI->m_PRE_DCTI_DATA2[SrcIdx].nScale=gPreDCTI->m_PreDCTIReg.para.nScale;
}

void PREDCTI::SetUIVariable()
{
	if(m_PreDCTIReg.modePara.nSlope0==0)
		nP1=m_PreDCTIReg.modePara.nTh0;
	else
		nP1=(((m_PreDCTIReg.modePara.nGain_1-m_PreDCTIReg.modePara.nGain_0)<<6)/m_PreDCTIReg.modePara.nSlope0)+m_PreDCTIReg.modePara.nTh0;
	if(m_PreDCTIReg.modePara.nSlope1==0)
		nP3=m_PreDCTIReg.modePara.nTh1;
	else
		nP3=(((m_PreDCTIReg.modePara.nGain_1-m_PreDCTIReg.modePara.nGain_2)<<6)/m_PreDCTIReg.modePara.nSlope1)+m_PreDCTIReg.modePara.nTh1;

	if(m_PreDCTIReg.modePara.nSlope_lp == 0)
	{
		
		nP5 = m_PreDCTIReg.modePara.nGain_lp;
	}
	else
	{
		
		nP5=((m_PreDCTIReg.modePara.nTh0<<6)/m_PreDCTIReg.modePara.nSlope_lp)+m_PreDCTIReg.modePara.nGain_lp;
	}

	x[nSharpness_Strength][0]=m_PreDCTIReg.modePara.nTh0;
	y[nSharpness_Strength][0]=m_PreDCTIReg.modePara.nGain_0;
	x[nSharpness_Strength][1]=nP1;
	y[nSharpness_Strength][1]=m_PreDCTIReg.modePara.nGain_1;
	x[nSharpness_Strength][2]=m_PreDCTIReg.modePara.nTh1;
	y[nSharpness_Strength][2]=m_PreDCTIReg.modePara.nGain_1;
	x[nSharpness_Strength][3]=nP3;
	y[nSharpness_Strength][3]=m_PreDCTIReg.modePara.nGain_2;
	x[nSharpness_Strength][4] = 0;
	y[nSharpness_Strength][4] = m_PreDCTIReg.modePara.nGain_lp;
	x[nSharpness_Strength][5] = m_PreDCTIReg.modePara.nTh0;
	y[nSharpness_Strength][5] = nP5;
	aPREDCTIx[0]=x[nSharpness_Strength][0];
	aPREDCTIy[0]=y[nSharpness_Strength][0];
	aPREDCTIx[1]=x[nSharpness_Strength][1];
	aPREDCTIy[1]=y[nSharpness_Strength][1];
	aPREDCTIx[2]=x[nSharpness_Strength][2];
	aPREDCTIy[2]=y[nSharpness_Strength][2];
	aPREDCTIx[3]=x[nSharpness_Strength][3];
	aPREDCTIy[3]=y[nSharpness_Strength][3];
	aPREDCTIx[4]=x[nSharpness_Strength][4];
	aPREDCTIy[4]=y[nSharpness_Strength][4];
	aPREDCTIx[5]=x[nSharpness_Strength][5];
	aPREDCTIy[5]=y[nSharpness_Strength][5];
}

void PREDCTI::InitFromVIPTable(BOOL bFrom_VIP_Table)
{
	int j = m_nPreDCTISrcIdxSel;

	if(bFrom_VIP_Table)
	{
		InitVarFromTable();
	}
	else//from HW register
	{
		InitVarFromHw();
		SetValuetoTableVar();
	}
	
	SetUIVariable();
	SetDCTIModeComboBox();				

	Data_SetValueToDlgItem(0xff,TRUE);
}

void PREDCTI::SetScrollRange()
{
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_SCALE))->SetScrollRange(0, 3, TRUE);	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_GAINTAP))->SetScrollRange(0, 2, TRUE);	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_SHOOTTAP))->SetScrollRange(0, 2, TRUE);	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_ChromaFilter))->SetScrollRange(0, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_GAIN0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_GAIN1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_GAIN2))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_TH0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_TH1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_SLOPE0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_SLOPE1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_GAIN_LP))->SetScrollRange(-255, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_SLOPE_LP))->SetScrollRange(0, 255, TRUE);
}

BOOL PREDCTI::OnInitDialog() 
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_CMB_PREDCTI_SrcSel);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_PREDCTI_SRC_INDEX);
	
	CDialog::OnInitDialog();
	m_nPtSel=0;
	m_bMouseDown_PREDCTI = FALSE;
	m_bKeyEnter=FALSE;
	nSharpness_Strength=m_preDCTI_Sharpness;
		
	GetDlgItem(IDC_FRAME_PRE_DCTI)->GetWindowRect(&m_rect_PREDCTI);
	this->ScreenToClient(&m_rect_PREDCTI);
	((CComboBox*)GetDlgItem(IDC_COMBO_PREDCTI_STRENGTH))->SetCurSel(nSharpness_Strength);
	SetScrollRange();
	InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
	pComboSrcIndex->SetCurSel(m_nPreDCTISrcIdxSel);
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nPreDCTISrcSel);
	SetDlgItemInt(IDC_EDIT_index, m_bySrcIndex[m_nPreDCTISrcSel]);
	InitFromVIPTable(TRUE);
	SetDCTIModeComboBox();
	((CButton*)GetDlgItem(IDC_CHECK_RELATED))->SetCheck(m_bRelated);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

static void SetCoefValue(int value1,int value2,int value3)
{
	gPreDCTI->m_PreDCTIReg.para.nCoef_1 = value1;
	gPreDCTI->m_PreDCTIReg.para.nCoef_2 = value2;
	gPreDCTI->m_PreDCTIReg.para.nCoef_3 = value3;
	gPreDCTI->m_PRE_DCTI_DATA2[gPreDCTI->m_nPreDCTISrcIdxSel].nCoef_1=value1;
	gPreDCTI->m_PRE_DCTI_DATA2[gPreDCTI->m_nPreDCTISrcIdxSel].nCoef_2=value2;
	gPreDCTI->m_PRE_DCTI_DATA2[gPreDCTI->m_nPreDCTISrcIdxSel].nCoef_3=value3;
}

void SetDCTICoefValue(CComboBox* ModeStart,CComboBox* ModeEND)
{
	int StartValue = ModeStart->GetCurSel();
	int EndValue = ModeEND->GetCurSel();
	tap7Value SetValue={0};

	SetValue = Get7FilterRegValue(StartValue, EndValue);
	SetCoefValue(SetValue.value1, SetValue.value2, SetValue.value3);
}

void PREDCTI::SetDCTIModeComboBox()
{
	CComboBox* pComboDCTIModeStart = (CComboBox*)GetDlgItem(IDC_PRE_DCTI_MODE_START);
	CComboBox* pComboDCTIModeEND = (CComboBox*)GetDlgItem(IDC_PRE_DCTI_MODE_END);
	FilterMode mode;

	mode = Get7FilterMode(m_PreDCTIReg.para.nCoef_1,m_PreDCTIReg.para.nCoef_2,m_PreDCTIReg.para.nCoef_3);
	SetModeStartString(pComboDCTIModeStart);
	pComboDCTIModeStart->SetCurSel(mode.StartPos);
	SetModeEndString(pComboDCTIModeStart,pComboDCTIModeEND);
	pComboDCTIModeEND->SetCurSel(mode.EndPos);
	SetDCTICoefValue(pComboDCTIModeStart,pComboDCTIModeEND);
} 

void PREDCTI::UpdateHW()
{
	if(m_bMouseDown_PREDCTI || m_bKeyEnter)
	{
		if(g_CFrmConnect->m_bTvConnect & m_bSyncWithTV)
		{
			Data_SetValueToHW(0xff,TRUE);
		}

		if(m_bKeyEnter)
		{
			m_bKeyEnter=false;
		}
	}

}

void PREDCTI::ComputeXY()
{
	Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDCTI_TH0,x[nSharpness_Strength][0]);
	Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDCTI_GAIN0,y[nSharpness_Strength][0]);
	nP1=x[nSharpness_Strength][1];//aPREDCTIx[1];
	Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDCTI_GAIN1,y[nSharpness_Strength][1]);
	Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDCTI_TH1,x[nSharpness_Strength][2]);
	nP3=x[nSharpness_Strength][3];//aPREDCTIx[3];
	Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDCTI_GAIN2,y[nSharpness_Strength][3]);
	m_PreDCTIReg.modePara.nGain_lp = y[nSharpness_Strength][4];
	nP5 = y[nSharpness_Strength][5];
	
	if(m_PreDCTIReg.modePara.nTh0<0) Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDCTI_TH0,0);
	if(nP1<m_PreDCTIReg.modePara.nTh0) nP1=m_PreDCTIReg.modePara.nTh0;
	if(m_PreDCTIReg.modePara.nTh1<nP1) Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDCTI_TH1,nP1);
	if(nP3<m_PreDCTIReg.modePara.nTh1) nP3=m_PreDCTIReg.modePara.nTh1;
	if(nP3>255) nP3=255;
	if(m_PreDCTIReg.modePara.nGain_lp < -255) m_PreDCTIReg.modePara.nGain_lp = -255;
	if(m_PreDCTIReg.modePara.nGain_lp > y[nSharpness_Strength][0]) m_PreDCTIReg.modePara.nGain_lp = y[nSharpness_Strength][0];
	if(nP5 < m_PreDCTIReg.modePara.nGain_lp) nP5 = m_PreDCTIReg.modePara.nGain_lp;
	if(nP5 > y[nSharpness_Strength][0]) nP5 = y[nSharpness_Strength][0];
	
	if(m_PreDCTIReg.modePara.nGain_0>=m_PreDCTIReg.modePara.nGain_1) Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDCTI_GAIN0,m_PreDCTIReg.modePara.nGain_1);
	if(m_PreDCTIReg.modePara.nGain_2>=m_PreDCTIReg.modePara.nGain_1) Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDCTI_GAIN2,m_PreDCTIReg.modePara.nGain_1);

	
	Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDCTI_GAIN_LP, m_PreDCTIReg.modePara.nGain_lp);
	
	
	
	
	if(nP1==m_PreDCTIReg.modePara.nTh0)
		Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDCTI_SLOPE0,0);
	else
		Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDCTI_SLOPE0,((m_PreDCTIReg.modePara.nGain_1-m_PreDCTIReg.modePara.nGain_0)<<6)/(nP1-m_PreDCTIReg.modePara.nTh0));
	
	if(m_PreDCTIReg.modePara.nTh1==nP3)
		Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDCTI_SLOPE1,0);
	else
		Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDCTI_SLOPE1,((m_PreDCTIReg.modePara.nGain_1-m_PreDCTIReg.modePara.nGain_2)<<6)/(nP3-m_PreDCTIReg.modePara.nTh1));
	
	if(m_PreDCTIReg.modePara.nGain_lp == nP5)
		Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDCTI_SLOPE_LP, 0);
	else
	{
		if(m_PreDCTIReg.modePara.nTh0 == 0) m_PreDCTIReg.modePara.nTh0 = 1;
		Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDCTI_SLOPE_LP, ((nP5 - m_PreDCTIReg.modePara.nGain_lp)<<6)/(m_PreDCTIReg.modePara.nTh0));
	}

	x[nSharpness_Strength][0]=m_PreDCTIReg.modePara.nTh0;
	y[nSharpness_Strength][0]=m_PreDCTIReg.modePara.nGain_0;
	x[nSharpness_Strength][1]=nP1;
	y[nSharpness_Strength][1]=m_PreDCTIReg.modePara.nGain_1;
	x[nSharpness_Strength][2]=m_PreDCTIReg.modePara.nTh1;
	y[nSharpness_Strength][2]=m_PreDCTIReg.modePara.nGain_1;
	x[nSharpness_Strength][3]=nP3;
	y[nSharpness_Strength][3]=m_PreDCTIReg.modePara.nGain_2;
	x[nSharpness_Strength][4]= 0;
	y[nSharpness_Strength][4]=m_PreDCTIReg.modePara.nGain_lp;;
	x[nSharpness_Strength][5]=m_PreDCTIReg.modePara.nTh0;
	y[nSharpness_Strength][5]=nP5;

	aPREDCTIx[0]=x[nSharpness_Strength][0];
	aPREDCTIy[0]=y[nSharpness_Strength][0];
	aPREDCTIx[1]=x[nSharpness_Strength][1];
	aPREDCTIy[1]=y[nSharpness_Strength][1];
	aPREDCTIx[2]=x[nSharpness_Strength][2];
	aPREDCTIy[2]=y[nSharpness_Strength][2];
	aPREDCTIx[3]=x[nSharpness_Strength][3];
	aPREDCTIy[3]=y[nSharpness_Strength][3];
	aPREDCTIx[4]=x[nSharpness_Strength][4];
	aPREDCTIy[4]=y[nSharpness_Strength][4];
	aPREDCTIx[5]=x[nSharpness_Strength][5];
	aPREDCTIy[5]=y[nSharpness_Strength][5];
	
}


void PREDCTI::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	CMemDCEx MemDC_IDC_FRAME_PRE_DCTI(GetDlgItem(IDC_FRAME_PRE_DCTI));
	DrawBG(MemDC_IDC_FRAME_PRE_DCTI);
	DrawFG(MemDC_IDC_FRAME_PRE_DCTI);
	// Do not call CDialog::OnPaint() for painting messages
}

void PREDCTI::DrawFG(CMemDCEx &MemDC_IDC_FRAME_PRE_DCTI)
{
	int i,j;
	int pen=PS_DOT;
	//-----------------------------------------------------
	for(i=0;i<3;i++)
	{
		int mG0,mG1,mG2,mP0,mP1,mP2,mP3,mS0,mS1, mG_lp, mS_lp;
		j = m_nPreDCTISrcIdxSel;
		mG0=gPreDCTI->m_PRE_DCTI_DATA[j][i].nGain_0;
		mG1=gPreDCTI->m_PRE_DCTI_DATA[j][i].nGain_1;
		mG2=gPreDCTI->m_PRE_DCTI_DATA[j][i].nGain_2;
		mP0=gPreDCTI->m_PRE_DCTI_DATA[j][i].nTh0;
		mP2=gPreDCTI->m_PRE_DCTI_DATA[j][i].nTh1;
		mS0=gPreDCTI->m_PRE_DCTI_DATA[j][i].nSlope0;
		mS1=gPreDCTI->m_PRE_DCTI_DATA[j][i].nSlope1;
		mG_lp=gPreDCTI->m_PRE_DCTI_DATA[j][i].nGain_lp;
		mS_lp=gPreDCTI->m_PRE_DCTI_DATA[j][i].nSlope_lp;
		
		if(mS0==0)
		mP1=mP0;
		else
		mP1=(((mG1-mG0)<<6)/mS0)+mP0;
		if(mS1==0)
			mP3=mP2;
		else
			mP3=(((mG1-mG2)<<6)/mS1)+mP2;
		
		x[i][0]=mP0;
		y[i][0]=mG0;
		x[i][1]=mP1;
		y[i][1]=mG1;
		x[i][2]=mP2;
		y[i][2]=mG1;
		x[i][3]=mP3;
		y[i][3]=mG2;
		x[i][4] = 0;
		y[i][4]=mG_lp;
		x[i][5]= mP0;
		y[i][5]= ((mS_lp * mP0)>>6) + mG_lp;
	}
	//---------------------------------------------------------
	
	for(j=0;j<3;j++)
	{
		for(i=0;i<6;i++)
		{
			if(i<3)
			{
				MemDC_IDC_FRAME_PRE_DCTI.DrawValueColorLine(x[j][i],y[j][i],x[j][i+1], y[j][i+1], PS_DOT, 1, c[j]);
			}
			else if(i == 4)
			{
				MemDC_IDC_FRAME_PRE_DCTI.DrawValueColorLine(x[j][i],y[j][i],x[j][i+1], y[j][i+1], PS_DOT, 1, c[j]);
			}
			else if(i == 5)
			{
				MemDC_IDC_FRAME_PRE_DCTI.DrawValueColorLine(x[j][i-1],y[j][i-1],x[j][i], y[j][i], PS_DOT, 1, c[j]);
			}
			
			switch(i)
			{
			case 0:
				//MemDC_IDC_FRAME_PRE_DCTI.DrawValueColorLine(0, y[j][i], x[j][i], y[j][i], PS_DOT, 1, c[j]);//어퐑-c_gain_0	
				break;
			case 1:
				break;	
			case 2:
				break;
			case 3:
				MemDC_IDC_FRAME_PRE_DCTI.DrawValueColorLine(x[j][i], y[j][i], 255, y[j][i], PS_DOT, 1, c[j]);//어퐑-c_gain_2 (x3,y3)-(255,y3)
				break;
			}
		}
	}
	//for(i=0;i<3;i++)
	//{
	//j=0;
	//MemDC_IDC_FRAME_PRE_DCTI.EllipseValueEx(x[j][i], y[j][i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);
	//MemDC_IDC_FRAME_PRE_DCTI.DrawValueColorLine(x[j][i],y[j][i],x[j][i+1], y[j][i+1], PS_DOT, 1, RGB(0,0,255));
	//	}
	
	

    //-----------------------------------------------------------------------------------------------------------------------------------
	for(i=0;i<6;i++)
	{
		MemDC_IDC_FRAME_PRE_DCTI.EllipseValueEx(aPREDCTIx[i], aPREDCTIy[i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);
		
		MemDC_IDC_FRAME_PRE_DCTI.DrawValueColorLine(0, aPREDCTIy[i], 255, aPREDCTIy[i], PS_DOT, 1, RGB(96,96,96));	
		
		sprintf(szText, "%3d",aPREDCTIy[i]);
		rectText.SetRect(MemDC_IDC_FRAME_PRE_DCTI.ValueToPoint(-13, aPREDCTIy[i]-16), MemDC_IDC_FRAME_PRE_DCTI.ValueToPoint(10, aPREDCTIy[i]+16));
		MemDC_IDC_FRAME_PRE_DCTI.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, c[nSharpness_Strength]);
		MemDC_IDC_FRAME_PRE_DCTI.DrawValueColorLine(aPREDCTIx[i], 0, aPREDCTIx[i], aPREDCTIy[i], PS_DOT, 1, RGB(96,96,96));//そ듦퐑c_th0	(x0,0)-(x0,y0)
		if(i<3)
			MemDC_IDC_FRAME_PRE_DCTI.DrawValueColorLine(aPREDCTIx[i], aPREDCTIy[i], aPREDCTIx[i+1], aPREDCTIy[i+1], PS_SOLID, 3, c[nSharpness_Strength]);//그퐑c_slope0
		else if(i == 4)
		{
			MemDC_IDC_FRAME_PRE_DCTI.DrawValueColorLine(aPREDCTIx[i], aPREDCTIy[i], aPREDCTIx[i+1], aPREDCTIy[i+1], PS_SOLID, 3, c[nSharpness_Strength]);//그퐑c_slope_lp
		}
		else if(i == 5)
		{
			MemDC_IDC_FRAME_PRE_DCTI.DrawValueColorLine(aPREDCTIx[i -1], aPREDCTIy[i-1], aPREDCTIx[i], aPREDCTIy[i], PS_SOLID, 3, c[nSharpness_Strength]);//그퐑c_slope_lp
		}
		//}
		switch(i)
		{
			case 0:
				//MemDC_IDC_FRAME_PRE_DCTI.DrawValueColorLine(0, aPREDCTIy[i], aPREDCTIx[i], aPREDCTIy[i], PS_SOLID, 2, c[nSharpness_Strength]);//어퐑-c_gain_0	
				//sprintf(szText, "c_Th%d",i);
				break;
			case 1:
				//sprintf(szText, "nTh_diff0");
				break;	
			case 2:
				//sprintf(szText, "nTh1");
				break;
			case 3:
				//sprintf(szText, "nTh_diff1");
				MemDC_IDC_FRAME_PRE_DCTI.DrawValueColorLine(aPREDCTIx[i], aPREDCTIy[i], 255, aPREDCTIy[i], PS_SOLID, 2, c[nSharpness_Strength]);//어퐑-c_gain_2 (x3,y3)-(255,y3)
				break;
		}
		sprintf(szText,"%d",aPREDCTIx[i]);
		rectText.SetRect(MemDC_IDC_FRAME_PRE_DCTI.ValueToPoint(aPREDCTIx[i]-5, -20), MemDC_IDC_FRAME_PRE_DCTI.ValueToPoint(aPREDCTIx[i]+20, 10));
		MemDC_IDC_FRAME_PRE_DCTI.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, c[nSharpness_Strength]);
	}//for i....
	
}



void PREDCTI::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rect_PREDCTI.PtInRect(point))
		SelectPt_PREDCTI(point);
	
	CDialog::OnLButtonDown(nFlags, point);
}

void PREDCTI::OnLButtonUp(UINT nFlags, CPoint point) 
{
	UpdateHW();
	m_bMouseDown_PREDCTI = FALSE;
	
	CDialog::OnLButtonUp(nFlags, point);
}
void PREDCTI::MovePoint(CPoint point)
{
	CCalcDCValue calcDC(GetDlgItem(IDC_FRAME_PRE_DCTI));
	calcDC.SetCoord(-20, -280, 280, 280);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	n_UserUpdate=TRUE;
	
	if (m_bMouseDown_PREDCTI)
	{
		x[nSharpness_Strength][m_nPtSel]= max(0, min(ROUND(dpoint.x), 255));
		if(m_nPtSel < 4)
		{
			y[nSharpness_Strength][m_nPtSel] = max(0, min(ROUND(dpoint.y), 255));
		}
		else
		{
			y[nSharpness_Strength][m_nPtSel] = max(-255, min(ROUND(dpoint.y), 255));
		}
		aPREDCTIx[m_nPtSel] = x[nSharpness_Strength][m_nPtSel];//max(0, min(ROUND(dpoint.x), 255));
		aPREDCTIy[m_nPtSel] = y[nSharpness_Strength][m_nPtSel] ;//max(0, min(ROUND(dpoint.y), 255));
		
		ComputeXY();
		Data_SetValueToDlgItem(0xff,TRUE);
		SetValuetoTableVar();


		CMemDCEx MemDC_IDC_FRAME_PRE_DCTI(GetDlgItem(IDC_FRAME_PRE_DCTI));
		DrawBG(MemDC_IDC_FRAME_PRE_DCTI);
		DrawFG(MemDC_IDC_FRAME_PRE_DCTI);
	}
	n_UserUpdate=FALSE;
}

void PREDCTI::SelectPt_PREDCTI(CPoint point)
{
	CCalcDCValue calcDC(GetDlgItem(IDC_FRAME_PRE_DCTI));
	calcDC.SetCoord(-20, -280, 280, 280);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	int dTolerance = 10;
	int i;

	for (i = 0; i < 6; i++)
	{
		//TRACE("SelectPt_PREDCTI:(%f,%f)\n",dpoint.x,dpoint.y);
		//TRACE("nPreDCTI_Strength(%d):(%d,%d)\n",nSharpness_Strength,aPREDCTIx[i],aPREDCTIy[i]);
		//TRACE("SelectPt_PREDCTI:(%f,%f)\n",dpoint.x,dpoint.y);
		if (abs(aPREDCTIx[i]-dpoint.x)<dTolerance && abs(aPREDCTIy[i]-dpoint.y)<dTolerance)
		{
			m_nPtSel = i;
			m_bMouseDown_PREDCTI = TRUE;
			TRACE("m_bMouseDown_PREDCTI = TRUE,m_nPtSel=%d\n",m_nPtSel);
			break;
		}
	}
	
}



void PREDCTI::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (m_rect_PREDCTI.PtInRect(point))
		MovePoint(point);	
	
	CDialog::OnMouseMove(nFlags, point);
}


BOOL PREDCTI::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	int j = m_nPreDCTISrcIdxSel;
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_PREDCTI_SRC_INDEX);
	
	switch (wNotify)
	{
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_PREDCTI_SRC_INDEX)
		{
			int nSel = pComboSrcIndex->GetCurSel();
			if (m_nPreDCTISrcIdxSel == nSel) break;
			m_nPreDCTISrcIdxSel = nSel;
			InitFromVIPTable(1);
			CMemDCEx MemDC_IDC_FRAME_PRE_DCTI(GetDlgItem(IDC_FRAME_PRE_DCTI));
			DrawBG(MemDC_IDC_FRAME_PRE_DCTI);
			DrawFG(MemDC_IDC_FRAME_PRE_DCTI);
		}
		else if (nCtrlID == IDC_CMB_PREDCTI_SrcSel)
		{
			m_nPreDCTISrcSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			SetDlgItemInt(IDC_EDIT_index, m_bySrcIndex[m_nPreDCTISrcSel]);
			
			InitFromVIPTable(1);
			CMemDCEx MemDC_IDC_FRAME_PRE_DCTI(GetDlgItem(IDC_FRAME_PRE_DCTI));
			DrawBG(MemDC_IDC_FRAME_PRE_DCTI);
			DrawFG(MemDC_IDC_FRAME_PRE_DCTI);
		}
		else if (nCtrlID == IDC_COMBO_PREDCTI_STRENGTH)
		{
			int nSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			if (nSharpness_Strength == nSel) break;
			nSharpness_Strength = nSel;
			m_preDCTI_Sharpness = nSel;
			//sprintf(szText,"nPreDCTIStrength=%d\n",nPreDCTI_Strength);
			int i;
			for(i=0;i<6;i++)
			{
				aPREDCTIx[i]=x[nSharpness_Strength][i];
				aPREDCTIy[i]=y[nSharpness_Strength][i];
			}
			m_PreDCTIReg.modePara.nTh0=x[nSharpness_Strength][0];
			m_PreDCTIReg.modePara.nGain_0=y[nSharpness_Strength][0];
			nP1=x[nSharpness_Strength][1];
			m_PreDCTIReg.modePara.nGain_1=y[nSharpness_Strength][1];
			m_PreDCTIReg.modePara.nTh1=x[nSharpness_Strength][2];
			m_PreDCTIReg.modePara.nGain_1=y[nSharpness_Strength][2];
			nP3=x[nSharpness_Strength][3];
			m_PreDCTIReg.modePara.nGain_2=y[nSharpness_Strength][3];
			m_PreDCTIReg.modePara.nGain_lp=y[nSharpness_Strength][4];
			m_PreDCTIReg.modePara.nSlope0 = gPreDCTI->m_PRE_DCTI_DATA[j][nSharpness_Strength].nSlope0;
			m_PreDCTIReg.modePara.nSlope1 = gPreDCTI->m_PRE_DCTI_DATA[j][nSharpness_Strength].nSlope1;
			m_PreDCTIReg.modePara.nSlope_lp= gPreDCTI->m_PRE_DCTI_DATA[j][nSharpness_Strength].nSlope_lp;
			m_PreDCTIReg.para.nGainTap=gPreDCTI->m_PRE_DCTI_DATA2[j].nGainTap;
			m_PreDCTIReg.para.nShootTap=gPreDCTI->m_PRE_DCTI_DATA2[j].nShootTap;
			m_PreDCTIReg.para.nScale=gPreDCTI->m_PRE_DCTI_DATA2[j].nScale;
			
		
			Data_SetValueToDlgItem(0xff,TRUE);

			if(m_bSyncWithTV)
				Data_SetValueToHW(0xff,TRUE);

			CMemDCEx MemDC_IDC_FRAME_PRE_DCTI(GetDlgItem(IDC_FRAME_PRE_DCTI));
			DrawBG(MemDC_IDC_FRAME_PRE_DCTI);
			DrawFG(MemDC_IDC_FRAME_PRE_DCTI);
		}
		else if(nCtrlID == IDC_PRE_DCTI_MODE_START)
		{
			CComboBox* pComboDCTIModeStart = (CComboBox*)GetDlgItem(IDC_PRE_DCTI_MODE_START);
			CComboBox* pComboDCTIModeEND = (CComboBox*)GetDlgItem(IDC_PRE_DCTI_MODE_END);
			SetModeEndString(pComboDCTIModeStart,pComboDCTIModeEND);
			SetDCTICoefValue(pComboDCTIModeStart,pComboDCTIModeEND);
		}
		else if(nCtrlID == IDC_PRE_DCTI_MODE_END)
		{
			CComboBox* pComboDCTIModeStart = (CComboBox*)GetDlgItem(IDC_PRE_DCTI_MODE_START);
			CComboBox* pComboDCTIModeEND = (CComboBox*)GetDlgItem(IDC_PRE_DCTI_MODE_END);
			SetDCTICoefValue(pComboDCTIModeStart,pComboDCTIModeEND);
		}
		break;
	case BN_CLICKED:
		if(nCtrlID==IDC_CHK_PREDCTI_SYNC)
		{
			m_bSyncWithTV=((CButton*)GetDlgItem(IDC_CHK_PREDCTI_SYNC))->GetCheck();
			if(g_CFrmConnect->m_bTvConnect && m_bSyncWithTV)OnBTNPREDCTIWriteToTV();
		}
		else if(nCtrlID==IDC_CHECK_PreDCTI)
		{
			m_PreDCTIReg.para.bPreDCTI_en=((CButton*)GetDlgItem(IDC_CHECK_PreDCTI))->GetCheck();
			gPreDCTI->m_PRE_DCTI_DATA2[j].bPreDCTI_en=m_PreDCTIReg.para.bPreDCTI_en;
			if(m_bSyncWithTV) Data_SetValueToHW(IDC_CHECK_PreDCTI,FALSE);
		}
		else if(nCtrlID==IDC_CHK_PREDCTI_Post_Chroma_Filter)
		{
			m_PreDCTIReg.para.bPostChromaFilter_en=((CButton*)GetDlgItem(IDC_CHK_PREDCTI_Post_Chroma_Filter))->GetCheck();
			gPreDCTI->m_PRE_DCTI_DATA2[j].bPostChromaFilter_en=m_PreDCTIReg.para.bPostChromaFilter_en;
			if(m_bSyncWithTV) Data_SetValueToHW(IDC_CHK_PREDCTI_Post_Chroma_Filter,FALSE);
		}
		else if(nCtrlID==IDC_CHK_PREDCTI_Pre_Chroma_Enable)
		{
			m_PreDCTIReg.para.bPreChromaFilter_en=((CButton*)GetDlgItem(IDC_CHK_PREDCTI_Pre_Chroma_Enable))->GetCheck();
			gPreDCTI->m_PRE_DCTI_DATA2[j].bPreChromaFilter_en=m_PreDCTIReg.para.bPreChromaFilter_en;
			if(m_bSyncWithTV)	Data_SetValueToHW(IDC_CHK_PREDCTI_Pre_Chroma_Enable,FALSE);
		}
		else if(nCtrlID==IDC_CHECK_RELATED)
		{
			m_bRelated = ((CButton*)GetDlgItem(IDC_CHECK_RELATED))->GetCheck();
		}
		break;
	case CBN_DROPDOWN:
		if (nCtrlID == IDC_COMBO_PREDCTI_SRC_INDEX)
		{
			InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, TRUE);
			pComboSrcIndex->SetCurSel(m_nPreDCTISrcIdxSel);
			AutoSetComboWidth(pComboSrcIndex, this);
		}
		break;
	case CBN_CLOSEUP:
		if (nCtrlID == IDC_COMBO_PREDCTI_SRC_INDEX)
		{
			int nIndex = pComboSrcIndex->GetCurSel();
			InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
			pComboSrcIndex->SetCurSel(nIndex);
		}
		break;
		
	default:
		break;
	}
	
	return CDialog::OnCommand(wParam, lParam);
}

BOOL PREDCTI::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->wParam==VK_RETURN)
	{
		m_bKeyEnter=TRUE;
		//AfxMessageBox("Enter key");
		Data_SetDlgItemToValue(0xff,TRUE);
		Data_SetValueToDlgItem(0xff,TRUE);
		SetValuetoTableVar();
		UpdateHW();
		CMemDCEx MemDC_IDC_FRAME_PRE_DCTI(GetDlgItem(IDC_FRAME_PRE_DCTI));
		DrawBG(MemDC_IDC_FRAME_PRE_DCTI);
		DrawFG(MemDC_IDC_FRAME_PRE_DCTI);
		return true;
	}
	
	return CDialog::PreTranslateMessage(pMsg);
}

int PREDCTI::CheckReDraw(int CtrlID)
{
	int ret=FALSE;

	switch(CtrlID)
	{
		case IDC_SCROLLBAR_PREDCTI_GAIN0:
		case IDC_SCROLLBAR_PREDCTI_GAIN1:
		case IDC_SCROLLBAR_PREDCTI_GAIN2:
		case IDC_SCROLLBAR_PREDCTI_TH0:
		case IDC_SCROLLBAR_PREDCTI_TH1:
		case IDC_SCROLLBAR_PREDCTI_SLOPE0:
		case IDC_SCROLLBAR_PREDCTI_SLOPE1:
		case IDC_SCROLLBAR_PREDCTI_GAIN_LP:
		case IDC_SCROLLBAR_PREDCTI_SLOPE_LP:
		{
			ret=TRUE;
			break;
		}
	}
	return ret;
}

void PREDCTI::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int iPos = pScrollBar->GetScrollPos();
	int iID = pScrollBar->GetDlgCtrlID();
	int j = m_nPreDCTISrcIdxSel;
	//int StrengthIdx;

	switch(nSBCode)  //IDC_SCROLLBAR_PREDCTI_SCALE,IDC_SCROLLBAR_PREDCTI_GAINTAP,IDC_SCROLLBAR_PREDCTI_SHOOTTAP
	{
	case SB_LINERIGHT:
			iPos+=1;
			break;
	case SB_LINELEFT:
			iPos-=1;
			break;
	case SB_THUMBTRACK:
			iPos=nPos;
			break;
	default:
		break;
	}

	if(nSBCode!=SB_ENDSCROLL)
	{
		pScrollBar->SetScrollPos(iPos);

		Data_SetScrollItemToValue(pScrollBar->GetDlgCtrlID(),((CScrollBar*)GetDlgItem(pScrollBar->GetDlgCtrlID()))->GetScrollPos());
		Data_SetValueToDlgItem(pScrollBar->GetDlgCtrlID(),FALSE);
		SetValuetoTableVar();
		if(CheckReDraw(iID))
		{
			UI_ComputeRelatedAddr(iID);
			CMemDCEx MemDC_IDC_FRAME_PRE_DCTI(GetDlgItem(IDC_FRAME_PRE_DCTI));
			DrawBG(MemDC_IDC_FRAME_PRE_DCTI);
			DrawFG(MemDC_IDC_FRAME_PRE_DCTI);
		}
		
		if(g_CFrmConnect->m_bTvConnect & m_bSyncWithTV)
			Data_SetValueToHW(pScrollBar->GetDlgCtrlID(),FALSE);
	}
	
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}


void PREDCTI::OnBUTTONSetIndex() 
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_CMB_PREDCTI_SrcSel);
	int nIndex = GetDlgItemInt(IDC_EDIT_index);

	if (nIndex >= MAP_SRCINDEX_MAX_NUM)
	{
		AfxMessageBox("we only have 0~7 tables!! retry again.");
		return;
	}
	m_bySrcIndex[m_nPreDCTISrcSel] = nIndex;
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nPreDCTISrcSel);
}


void PREDCTI::OnBTNPREDCTIGetValue() 
{
	if (!g_CFrmConnect->m_bTvConnect) 
	{
		AfxMessageBox("Please Connect TV first!!", MB_ICONERROR); 
		return;
	}
	else
	{
		InitFromVIPTable(FALSE);
		SetDCTIModeComboBox();
		CMemDCEx MemDC_IDC_FRAME_PRE_DCTI(GetDlgItem(IDC_FRAME_PRE_DCTI));
		DrawBG(MemDC_IDC_FRAME_PRE_DCTI);
		DrawFG(MemDC_IDC_FRAME_PRE_DCTI);
	}
	
}

void PREDCTI::OnBTNPREDCTIWriteToTV() 
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please Connect TV first!!", MB_ICONERROR);
		return;
	}
	Data_SetValueToHW(0xff,TRUE);
	SetValuetoTableVar();
}


void PREDCTI::Data_SetValueToHW(int nCtrlID,int bSetAll)
{
	if (!g_CFrmConnect->m_bTvConnect) 
	{
		ShowMessageBox("Please Connect TV first!!"); 
		return;
	}
	int bRet = g_CFrmConnect->m_pfWriteTuningModule(E_PREDCTI, BSL_CMD_WRITE_TUNING_MODULE, &m_PreDCTIReg, sizeof(PRE_DCTI_REG));
	if (!bRet)
	{
		AfxMessageBox("Write PreDCTI Parameter Failed!");
		return;
	}
	else 
	{
		AfxMessageBox("Write PreDCTI Parameter Successed");
	}
}

void PREDCTI::Data_SetValueToDlgItem(int nCtrlID,int bSetAll)
{
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_GAIN0 || nCtrlID==IDC_EDIT_PREDCTI_GAIN0 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_PREDCTI_GAIN0,m_PreDCTIReg.modePara.nGain_0);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_GAIN0))->SetScrollPos(m_PreDCTIReg.modePara.nGain_0);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_GAIN1 || nCtrlID==IDC_EDIT_PREDCTI_GAIN1 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_PREDCTI_GAIN1,m_PreDCTIReg.modePara.nGain_1);   
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_GAIN1))->SetScrollPos(m_PreDCTIReg.modePara.nGain_1);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_GAIN2 || nCtrlID==IDC_EDIT_PREDCTI_GAIN2 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_PREDCTI_GAIN2,m_PreDCTIReg.modePara.nGain_2);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_GAIN2))->SetScrollPos(m_PreDCTIReg.modePara.nGain_2);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_GAIN_LP || nCtrlID==IDC_EDIT_PREDCTI_GAIN_LP || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_PREDCTI_GAIN_LP, m_PreDCTIReg.modePara.nGain_lp);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_GAIN_LP))->SetScrollPos(m_PreDCTIReg.modePara.nGain_lp);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_TH0 || nCtrlID==IDC_EDIT_PREDCTI_TH0 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_PREDCTI_TH0,m_PreDCTIReg.modePara.nTh0);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_TH0))->SetScrollPos(m_PreDCTIReg.modePara.nTh0);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_TH1 || nCtrlID==IDC_EDIT_PREDCTI_TH1 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_PREDCTI_TH1,m_PreDCTIReg.modePara.nTh1);  
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_TH1))->SetScrollPos(m_PreDCTIReg.modePara.nTh1);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_SLOPE0 || nCtrlID==IDC_EDIT_PREDCTI_SLOPE0 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_PREDCTI_SLOPE0,m_PreDCTIReg.modePara.nSlope0);  
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_SLOPE0))->SetScrollPos(m_PreDCTIReg.modePara.nSlope0);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_SLOPE1 || nCtrlID==IDC_EDIT_PREDCTI_SLOPE1 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_PREDCTI_SLOPE1,m_PreDCTIReg.modePara.nSlope1); 
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_SLOPE1))->SetScrollPos(m_PreDCTIReg.modePara.nSlope1);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_SLOPE_LP || nCtrlID==IDC_EDIT_PREDCTI_SLOPE_LP || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_PREDCTI_SLOPE_LP, m_PreDCTIReg.modePara.nSlope_lp); 
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_SLOPE_LP))->SetScrollPos(m_PreDCTIReg.modePara.nSlope_lp);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_ChromaFilter || nCtrlID==IDC_EDIT_Pre_Chroma_Filter_Level || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_Pre_Chroma_Filter_Level ,m_PreDCTIReg.para.nPreChromaFilterLevel);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_ChromaFilter))->SetScrollPos(m_PreDCTIReg.para.nPreChromaFilterLevel);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_SCALE || nCtrlID==IDC_EDIT_SCALE || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_SCALE ,m_PreDCTIReg.para.nScale);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_SCALE))->SetScrollPos(m_PreDCTIReg.para.nScale);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_GAINTAP || nCtrlID==IDC_EDIT_GAIN_TAP || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_GAIN_TAP ,m_PreDCTIReg.para.nGainTap);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_GAINTAP))->SetScrollPos(m_PreDCTIReg.para.nGainTap);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_SHOOTTAP || nCtrlID==IDC_EDIT_SHOOT_TAP || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_SHOOT_TAP ,m_PreDCTIReg.para.nShootTap);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDCTI_SHOOTTAP))->SetScrollPos(m_PreDCTIReg.para.nShootTap);
	}
	if(nCtrlID==IDC_CHECK_PreDCTI || bSetAll)
		((CButton*)GetDlgItem(IDC_CHECK_PreDCTI))->SetCheck(m_PreDCTIReg.para.bPreDCTI_en);
	if(nCtrlID==IDC_CHK_PREDCTI_Post_Chroma_Filter || bSetAll)
		((CButton*)GetDlgItem(IDC_CHK_PREDCTI_Post_Chroma_Filter))->SetCheck(m_PreDCTIReg.para.bPostChromaFilter_en);
	if(nCtrlID==IDC_CHK_PREDCTI_Pre_Chroma_Enable || bSetAll)
		((CButton*)GetDlgItem(IDC_CHK_PREDCTI_Pre_Chroma_Enable))->SetCheck(m_PreDCTIReg.para.bPreChromaFilter_en);
}

int PREDCTI::CheckBoundary(int Value)
{
	if(Value<0)
		return 0;
	else if(Value>255)
		return 255;
	else
		return Value;
}

void PREDCTI::Data_SetRelatedValue(int CtrlID,int Gap)
{
	int StrengthIndex;
	int SrcIdx = gPreDCTI->m_nPreDCTISrcIdxSel;

	for(StrengthIndex=1;StrengthIndex<3;StrengthIndex++)
	{
		if(StrengthIndex != nSharpness_Strength)
		{
			if(CtrlID==IDC_SCROLLBAR_PREDCTI_GAIN0)
				gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][StrengthIndex].nGain_0 = CheckBoundary(gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][StrengthIndex].nGain_0+Gap);
			else if(CtrlID==IDC_SCROLLBAR_PREDCTI_GAIN1)
				gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][StrengthIndex].nGain_1 = CheckBoundary(gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][StrengthIndex].nGain_1+Gap);
			else if(CtrlID==IDC_SCROLLBAR_PREDCTI_GAIN2)
				gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][StrengthIndex].nGain_2 = CheckBoundary(gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][StrengthIndex].nGain_2+Gap);
			else if(CtrlID==IDC_SCROLLBAR_PREDCTI_GAIN_LP)
				gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][StrengthIndex].nGain_lp = CheckBoundary(gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][StrengthIndex].nGain_lp + Gap);
			else if(CtrlID==IDC_SCROLLBAR_PREDCTI_TH0)
				gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][StrengthIndex].nTh0 = CheckBoundary(gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][StrengthIndex].nTh0+Gap);
			else if(CtrlID==IDC_SCROLLBAR_PREDCTI_TH1)
				gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][StrengthIndex].nTh1 = CheckBoundary(gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][StrengthIndex].nTh1+Gap);
			else if(CtrlID==IDC_SCROLLBAR_PREDCTI_SLOPE0)
				gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][StrengthIndex].nSlope0 = CheckBoundary(gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][StrengthIndex].nSlope0+Gap);
			else if(CtrlID==IDC_SCROLLBAR_PREDCTI_SLOPE1)
				gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][StrengthIndex].nSlope1 = CheckBoundary(gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][StrengthIndex].nSlope1+Gap);
			else if(CtrlID==IDC_SCROLLBAR_PREDCTI_SLOPE_LP)
				gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][StrengthIndex].nSlope_lp = CheckBoundary(gPreDCTI->m_PRE_DCTI_DATA[SrcIdx][StrengthIndex].nSlope_lp+Gap);
		}
	}
}

void PREDCTI::Data_SetScrollItemToValue(int nCtrlID,int nValue)
{
	CScrollBar *pScrollBar = ((CScrollBar*)GetDlgItem(nCtrlID));
	int OriginValue,AfterValue=nValue;

	if(pScrollBar==NULL)
	{
		ShowMessageBox("Wrong Control ID: %d",nCtrlID);
		return;
	}

	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_ChromaFilter)
	{
		OriginValue = m_PreDCTIReg.para.nPreChromaFilterLevel;
		m_PreDCTIReg.para.nPreChromaFilterLevel=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_SCALE)
	{
		OriginValue = m_PreDCTIReg.para.nScale;
		m_PreDCTIReg.para.nScale=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_GAINTAP)
	{
		OriginValue = m_PreDCTIReg.para.nGainTap;
		m_PreDCTIReg.para.nGainTap=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_SHOOTTAP)
	{
		OriginValue = m_PreDCTIReg.para.nShootTap;
		m_PreDCTIReg.para.nShootTap=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_GAIN0)
	{
		OriginValue = m_PreDCTIReg.modePara.nGain_0;
		m_PreDCTIReg.modePara.nGain_0=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_GAIN1)
	{
		OriginValue = m_PreDCTIReg.modePara.nGain_1;
		m_PreDCTIReg.modePara.nGain_1=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_GAIN2)
	{
		OriginValue = m_PreDCTIReg.modePara.nGain_2;
		m_PreDCTIReg.modePara.nGain_2=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_GAIN_LP)
	{
		OriginValue = m_PreDCTIReg.modePara.nGain_lp;
		m_PreDCTIReg.modePara.nGain_lp = nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_TH0)
	{
		OriginValue = m_PreDCTIReg.modePara.nTh0;
		m_PreDCTIReg.modePara.nTh0=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_TH1)
	{
		OriginValue = m_PreDCTIReg.modePara.nTh1;
		m_PreDCTIReg.modePara.nTh1=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_SLOPE0)
	{
		OriginValue = m_PreDCTIReg.modePara.nSlope0;
		m_PreDCTIReg.modePara.nSlope0=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_SLOPE1)
	{
		OriginValue = m_PreDCTIReg.modePara.nSlope1;
		m_PreDCTIReg.modePara.nSlope1=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDCTI_SLOPE_LP)
	{
		OriginValue = m_PreDCTIReg.modePara.nSlope_lp;
		m_PreDCTIReg.modePara.nSlope_lp=nValue;
	}

	if(m_bRelated && n_UserUpdate==FALSE)
		Data_SetRelatedValue(nCtrlID,AfterValue-OriginValue);
}

void PREDCTI::Data_SetDlgItemToValue(int nCtrlID,int bSetAll)
{
	if(nCtrlID==IDC_EDIT_PREDCTI_GAIN0 || bSetAll)
		m_PreDCTIReg.modePara.nGain_0=GetDlgItemInt(IDC_EDIT_PREDCTI_GAIN0); 
	if(nCtrlID==IDC_EDIT_PREDCTI_GAIN1 || bSetAll)
		m_PreDCTIReg.modePara.nGain_1=GetDlgItemInt(IDC_EDIT_PREDCTI_GAIN1);   
	if(nCtrlID==IDC_EDIT_PREDCTI_GAIN2 || bSetAll)
		m_PreDCTIReg.modePara.nGain_2=GetDlgItemInt(IDC_EDIT_PREDCTI_GAIN2);
	if(nCtrlID==IDC_EDIT_PREDCTI_GAIN_LP || bSetAll)
		m_PreDCTIReg.modePara.nGain_lp = GetDlgItemInt(IDC_EDIT_PREDCTI_GAIN_LP);
	if(nCtrlID==IDC_EDIT_PREDCTI_TH0 || bSetAll)
		m_PreDCTIReg.modePara.nTh0=GetDlgItemInt(IDC_EDIT_PREDCTI_TH0);
	if(nCtrlID==IDC_EDIT_PREDCTI_TH1 || bSetAll)
		m_PreDCTIReg.modePara.nTh1=GetDlgItemInt(IDC_EDIT_PREDCTI_TH1);  
	if(nCtrlID==IDC_EDIT_PREDCTI_SLOPE0 || bSetAll)
		m_PreDCTIReg.modePara.nSlope0=GetDlgItemInt(IDC_EDIT_PREDCTI_SLOPE0);  
	if(nCtrlID==IDC_EDIT_PREDCTI_SLOPE1 || bSetAll)
		m_PreDCTIReg.modePara.nSlope1=GetDlgItemInt(IDC_EDIT_PREDCTI_SLOPE1); 
	if(nCtrlID==IDC_EDIT_PREDCTI_SLOPE_LP || bSetAll)
		m_PreDCTIReg.modePara.nSlope_lp = GetDlgItemInt(IDC_EDIT_PREDCTI_SLOPE_LP); 
	if(nCtrlID==IDC_EDIT_Pre_Chroma_Filter_Level || bSetAll)
		m_PreDCTIReg.para.nPreChromaFilterLevel=GetDlgItemInt(IDC_EDIT_Pre_Chroma_Filter_Level);
	if(nCtrlID==IDC_EDIT_SCALE || bSetAll)
		m_PreDCTIReg.para.nScale=GetDlgItemInt(IDC_EDIT_SCALE);
	if(nCtrlID==IDC_EDIT_GAIN_TAP || bSetAll)
		m_PreDCTIReg.para.nGainTap=GetDlgItemInt(IDC_EDIT_GAIN_TAP);
	if(nCtrlID==IDC_EDIT_SHOOT_TAP || bSetAll)
		m_PreDCTIReg.para.nShootTap=GetDlgItemInt(IDC_EDIT_SHOOT_TAP);
	if(nCtrlID==IDC_CHECK_PreDCTI || bSetAll)
		m_PreDCTIReg.para.bPreDCTI_en=((CButton*)GetDlgItem(IDC_CHECK_PreDCTI))->GetCheck();
	if(nCtrlID==IDC_CHK_PREDCTI_Post_Chroma_Filter || bSetAll)
		m_PreDCTIReg.para.bPostChromaFilter_en=((CButton*)GetDlgItem(IDC_CHK_PREDCTI_Post_Chroma_Filter))->GetCheck();
	if(nCtrlID==IDC_CHK_PREDCTI_Pre_Chroma_Enable || bSetAll)
		m_PreDCTIReg.para.bPreChromaFilter_en=((CButton*)GetDlgItem(IDC_CHK_PREDCTI_Pre_Chroma_Enable))->GetCheck();
}

void PREDCTI::UI_ComputeRelatedAddr(int ScrollID)
{
	if(ScrollID==IDC_SCROLLBAR_PREDCTI_GAIN0 || ScrollID==IDC_SCROLLBAR_PREDCTI_GAIN1 || ScrollID==IDC_SCROLLBAR_PREDCTI_TH0)
	{
		Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDCTI_SLOPE0,ComputeSlope(nP1-m_PreDCTIReg.modePara.nTh0,(m_PreDCTIReg.modePara.nGain_1-m_PreDCTIReg.modePara.nGain_0)<<6));
		Data_SetValueToDlgItem(IDC_SCROLLBAR_PREDCTI_SLOPE0,FALSE);
		SetUIVariable();
	}
	if(ScrollID==IDC_SCROLLBAR_PREDCTI_GAIN2 || ScrollID==IDC_SCROLLBAR_PREDCTI_GAIN1 || ScrollID==IDC_SCROLLBAR_PREDCTI_TH1)
	{
		Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDCTI_SLOPE1,ComputeSlope(nP3-m_PreDCTIReg.modePara.nTh1,(m_PreDCTIReg.modePara.nGain_1-m_PreDCTIReg.modePara.nGain_2)<<6));
		Data_SetValueToDlgItem(IDC_SCROLLBAR_PREDCTI_SLOPE1,FALSE);
		SetUIVariable();
	}
	if(ScrollID==IDC_SCROLLBAR_PREDCTI_SLOPE0)
	{
		nP1=ComputeX1FromSlope(m_PreDCTIReg.modePara.nSlope0,m_PreDCTIReg.modePara.nTh0,(m_PreDCTIReg.modePara.nGain_1-m_PreDCTIReg.modePara.nGain_0)<<6);
		SetUIVariable();
	}
	if(ScrollID==IDC_SCROLLBAR_PREDCTI_SLOPE1)
	{
		nP3=ComputeX1FromSlope(m_PreDCTIReg.modePara.nSlope1,m_PreDCTIReg.modePara.nTh1,(m_PreDCTIReg.modePara.nGain_1-m_PreDCTIReg.modePara.nGain_2)<<6);
		SetUIVariable();
	}
	if(ScrollID==IDC_SCROLLBAR_PREDCTI_GAIN_LP || ScrollID==IDC_SCROLLBAR_PREDCTI_GAIN_LP)
	{
		Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDCTI_SLOPE_LP, ComputeSlope(m_PreDCTIReg.modePara.nTh0, (nP5 - m_PreDCTIReg.modePara.nGain_lp)<<6));
		Data_SetValueToDlgItem(IDC_SCROLLBAR_PREDCTI_SLOPE_LP, FALSE);
		SetUIVariable();
	}
	if(ScrollID==IDC_SCROLLBAR_PREDCTI_SLOPE_LP)
	{
		nP5 = ComputeY1FromSlope(m_PreDCTIReg.modePara.nSlope_lp, m_PreDCTIReg.modePara.nGain_lp, (m_PreDCTIReg.modePara.nTh0)<<6);
		SetUIVariable();
	}
}

void PREDCTI::OnBtnApplyTo() 
{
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
			for (int i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
			{
				if (i == m_nPreDCTISrcIdxSel) continue;
				memcpy(&m_PRE_DCTI_DATA[i],&m_PRE_DCTI_DATA[m_nPreDCTISrcIdxSel],sizeof(PRE_DCTI_DATA)*STRENGTH_INDEX_NUM);
				memcpy(&m_PRE_DCTI_DATA2[i],&m_PRE_DCTI_DATA2[m_nPreDCTISrcIdxSel],sizeof(PRE_DCTI_DATA2));
			}
		}
		else
		{
			memcpy(&m_PRE_DCTI_DATA[nIndex],&m_PRE_DCTI_DATA[m_nPreDCTISrcIdxSel],sizeof(PRE_DCTI_DATA)*STRENGTH_INDEX_NUM);
			memcpy(&m_PRE_DCTI_DATA2[nIndex],&m_PRE_DCTI_DATA2[m_nPreDCTISrcIdxSel],sizeof(PRE_DCTI_DATA2));
		}
	}
	
}

void PREDCTI::OnBtnReset() 
{
	SetTableValueToDefault(m_nPreDCTISrcIdxSel);
	InitVarFromTable();
	Data_SetValueToDlgItem(0xff,TRUE);
	
	SetUIVariable();
	CMemDCEx MemDC_IDC_FRAME_PRE_DCTI(GetDlgItem(IDC_FRAME_PRE_DCTI));
	DrawBG(MemDC_IDC_FRAME_PRE_DCTI);
	DrawFG(MemDC_IDC_FRAME_PRE_DCTI);

	if(m_bSyncWithTV && g_CFrmConnect->m_bTvConnect) Data_SetValueToHW(0xff,TRUE);
}

void PREDCTI::UpdateDataToUI()
{
	InitVarFromTable();
	Data_SetValueToDlgItem(0xff,TRUE);
	
	SetUIVariable();
	CMemDCEx MemDC_IDC_FRAME_PRE_DCTI(GetDlgItem(IDC_FRAME_PRE_DCTI));
	DrawBG(MemDC_IDC_FRAME_PRE_DCTI);
	DrawFG(MemDC_IDC_FRAME_PRE_DCTI);
}

void PREDCTI::ExportXml(xml_node tab_node, int tabidx)
{
	//pre_dcti
	xml_node pre_dcti= tab_node.append_child("mode");
	pre_dcti.append_attribute("Name") = "pre_dcti";

	//config
	xml_node config = pre_dcti.append_child("config");
	config.append_attribute("mode") = "all";

	xml_node pre_dcti_en = config.append_child("param");
	pre_dcti_en.append_attribute("Name") = "pre_dcti_en";
	pre_dcti_en.append_attribute("DecValue") = gPreDCTI->m_PRE_DCTI_DATA2[tabidx].bPreDCTI_en;
	
	xml_node prechromaFilter_en = config.append_child("param");
	prechromaFilter_en.append_attribute("Name") = "pre_chroma_filter_en";
	prechromaFilter_en.append_attribute("DecValue") = gPreDCTI->m_PRE_DCTI_DATA2[tabidx].bPreChromaFilter_en;
	
	xml_node postchromaFilter_en = config.append_child("param");
	postchromaFilter_en.append_attribute("Name") = "post_chroma_filter_en";
	postchromaFilter_en.append_attribute("DecValue") = gPreDCTI->m_PRE_DCTI_DATA2[tabidx].bPostChromaFilter_en;
	
	xml_node prechromaFilter_level = config.append_child("param");
	prechromaFilter_level.append_attribute("Name") = "pre_chroma_filter_level";
	prechromaFilter_level.append_attribute("DecValue") = gPreDCTI->m_PRE_DCTI_DATA2[tabidx].nPreChromaFilterLevel;
	
	xml_node coef_0 = config.append_child("param");
	coef_0.append_attribute("Name") = "coef_0";
	coef_0.append_attribute("DecValue") = gPreDCTI->m_PRE_DCTI_DATA2[tabidx].nCoef_1;
	
	xml_node coef_1 = config.append_child("param");
	coef_1.append_attribute("Name") = "coef_1";
	coef_1.append_attribute("DecValue") = gPreDCTI->m_PRE_DCTI_DATA2[tabidx].nCoef_2;
	
	xml_node coef_2 = config.append_child("param");
	coef_2.append_attribute("Name") = "coef_2";
	coef_2.append_attribute("DecValue") = gPreDCTI->m_PRE_DCTI_DATA2[tabidx].nCoef_3;
	
	xml_node scale = config.append_child("param");
	scale.append_attribute("Name") = "scale";
	scale.append_attribute("DecValue") = gPreDCTI->m_PRE_DCTI_DATA2[tabidx].nScale;
	
	xml_node gain_tap = config.append_child("param");
	gain_tap.append_attribute("Name") = "gain_tap";
	gain_tap.append_attribute("DecValue") = gPreDCTI->m_PRE_DCTI_DATA2[tabidx].nGainTap;
	
	xml_node shoot_tap = config.append_child("param");
	shoot_tap.append_attribute("Name") = "shoot_tap";
	shoot_tap.append_attribute("DecValue") = gPreDCTI->m_PRE_DCTI_DATA2[tabidx].nShootTap;
	
	for(int modeidx = 0; modeidx< 3; modeidx++)
	{
		xml_node config = pre_dcti.append_child("config");
		config.append_attribute("mode") = strengthlist[modeidx].c_str();
		
		xml_node gain_0 = config.append_child("param");
		gain_0.append_attribute("Name") = "gain_0";
		gain_0.append_attribute("DecValue") = gPreDCTI->m_PRE_DCTI_DATA[tabidx][modeidx].nGain_0;
		
		xml_node gain_1 = config.append_child("param");
		gain_1.append_attribute("name") = "gain_1";
		gain_1.append_attribute("DecValue") = gPreDCTI->m_PRE_DCTI_DATA[tabidx][modeidx].nGain_1;
		
		xml_node gain_2 = config.append_child("param");
		gain_2.append_attribute("Name") = "gain_2";
		gain_2.append_attribute("DecValue") = gPreDCTI->m_PRE_DCTI_DATA[tabidx][modeidx].nGain_2;
		
		xml_node th_0 = config.append_child("param");
		th_0.append_attribute("Name") = "th_0";
		th_0.append_attribute("DecValue") = gPreDCTI->m_PRE_DCTI_DATA[tabidx][modeidx].nTh0;
		
		xml_node th_1 = config.append_child("param");
		th_1.append_attribute("Name") = "th_1";
		th_1.append_attribute("DecValue") = gPreDCTI->m_PRE_DCTI_DATA[tabidx][modeidx].nTh1;
		
		xml_node slp_0 = config.append_child("param");
		slp_0.append_attribute("Name") = "slp_0";
		slp_0.append_attribute("DecValue") = gPreDCTI->m_PRE_DCTI_DATA[tabidx][modeidx].nSlope0;
		
		xml_node slp_1 = config.append_child("param");
		slp_1.append_attribute("Name") = "slp_1";
		slp_1.append_attribute("DecValue") = gPreDCTI->m_PRE_DCTI_DATA[tabidx][modeidx].nSlope1;
		
		xml_node gain_lp = config.append_child("param");
		gain_lp.append_attribute("Name") = "gain_lp";
		gain_lp.append_attribute("DecValue") = gPreDCTI->m_PRE_DCTI_DATA[tabidx][modeidx].nGain_lp;
		
		xml_node slp_lp = config.append_child("param");
		slp_lp.append_attribute("Name") = "slp_lp";
		slp_lp.append_attribute("DecValue") = gPreDCTI->m_PRE_DCTI_DATA[tabidx][modeidx].nSlope_lp;		
	}
}

void PREDCTI::ImportXml(xml_node tab_node, int tabidx)
{
	//pre_dcti
	xml_node pre_dcti = tab_node.find_child_by_attribute("mode", "Name", "pre_dcti");

	//config
	xml_node config = pre_dcti.first_child();

	xml_node paramnode = config.first_child();
	gPreDCTI->m_PRE_DCTI_DATA2[tabidx].bPreDCTI_en = atoi(paramnode.attribute("DecValue").value());//pre_dcti_en

	paramnode = paramnode.next_sibling();
	gPreDCTI->m_PRE_DCTI_DATA2[tabidx].bPreChromaFilter_en = atoi(paramnode.attribute("DecValue").value());//prechromaFilter_en

	paramnode = paramnode.next_sibling();
	gPreDCTI->m_PRE_DCTI_DATA2[tabidx].bPostChromaFilter_en = atoi(paramnode.attribute("DecValue").value());//postchromaFilter_en

	paramnode = paramnode.next_sibling();
	gPreDCTI->m_PRE_DCTI_DATA2[tabidx].nPreChromaFilterLevel = atoi(paramnode.attribute("DecValue").value());//prechromaFilter_level

	paramnode = paramnode.next_sibling();
	gPreDCTI->m_PRE_DCTI_DATA2[tabidx].nCoef_1 = atoi(paramnode.attribute("DecValue").value());//coef_0

	paramnode = paramnode.next_sibling();
	gPreDCTI->m_PRE_DCTI_DATA2[tabidx].nCoef_2 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	gPreDCTI->m_PRE_DCTI_DATA2[tabidx].nCoef_3 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	gPreDCTI->m_PRE_DCTI_DATA2[tabidx].nScale = atoi(paramnode.attribute("DecValue").value());//scale

	paramnode = paramnode.next_sibling();
	gPreDCTI->m_PRE_DCTI_DATA2[tabidx].nGainTap = atoi(paramnode.attribute("DecValue").value());//gain_tap

	paramnode = paramnode.next_sibling();
	gPreDCTI->m_PRE_DCTI_DATA2[tabidx].nShootTap = atoi(paramnode.attribute("DecValue").value());//shoot_tap

	for(int modeidx = 0; modeidx< 3; modeidx++)
	{
		config = config.next_sibling();

		paramnode = config.first_child();
		gPreDCTI->m_PRE_DCTI_DATA[tabidx][modeidx].nGain_0 = atoi(paramnode.attribute("DecValue").value());//gain_0

		paramnode = paramnode.next_sibling();
		gPreDCTI->m_PRE_DCTI_DATA[tabidx][modeidx].nGain_1 = atoi(paramnode.attribute("DecValue").value());//gain_1

		paramnode = paramnode.next_sibling();
		gPreDCTI->m_PRE_DCTI_DATA[tabidx][modeidx].nGain_2 = atoi(paramnode.attribute("DecValue").value());//gain_2

		paramnode = paramnode.next_sibling();
		gPreDCTI->m_PRE_DCTI_DATA[tabidx][modeidx].nTh0 = atoi(paramnode.attribute("DecValue").value());//th_0

		paramnode = paramnode.next_sibling();
		gPreDCTI->m_PRE_DCTI_DATA[tabidx][modeidx].nTh1 = atoi(paramnode.attribute("DecValue").value());//th_1

		paramnode = paramnode.next_sibling();
		gPreDCTI->m_PRE_DCTI_DATA[tabidx][modeidx].nSlope0 = atoi(paramnode.attribute("DecValue").value());//slp_0

		paramnode = paramnode.next_sibling();
		gPreDCTI->m_PRE_DCTI_DATA[tabidx][modeidx].nSlope1 = atoi(paramnode.attribute("DecValue").value());//slp_1
		
		paramnode = paramnode.next_sibling();
		gPreDCTI->m_PRE_DCTI_DATA[tabidx][modeidx].nGain_lp = atoi(paramnode.attribute("DecValue").value());//gain_lp
			
		paramnode = paramnode.next_sibling();
		gPreDCTI->m_PRE_DCTI_DATA[tabidx][modeidx].nSlope_lp = atoi(paramnode.attribute("DecValue").value());//slp_lp
	}
}

