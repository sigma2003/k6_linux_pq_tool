/*
*SPDX-FileContributor:  POSTDCTI implementation, modify the read/write register address and function.
*/

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "PostDCTI.h"
#include "SLRSharpnessDlg.h" 
#include "SharpnessLib.h" 
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern int nSharpness_Strength;
extern POSTDCTI *gPostDCTI;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// POSTDCTI dialog



POSTDCTI::POSTDCTI(CWnd* pParent /*=NULL*/)
	: CDialog(POSTDCTI::IDD, pParent)
{
	gPostDCTI = (POSTDCTI *)this;
	c[0] = RGB(120,120,255);
	c[1] = RGB(255,0,0);
	c[2] = RGB(0,255,0);
	int i,j;
	for(i=0;i<3;i++)
	for(j=0;j<4;j++)
		{
		x[i][j]=0;
		y[i][j]=0;
		}
	y[2][0]=255;y[2][1]=255;y[2][2]=255;y[2][3]=255;
	x[2][0]=0;x[2][1]=100;x[2][2]=200;x[2][3]=255;	
	x[0][0]=0;x[0][1]=100;x[0][2]=200;x[0][3]=255;
	InitialMapSrcIndex(m_bySrcIndex);
	m_nPostDCTISrcSel = MAP_SRC_DTV_SD;
	m_nPostDCTISrcIdxSel = m_bySrcIndex[m_nPostDCTISrcSel];

	//{{AFX_DATA_INIT(POSTDCTI)
	m_PostDCTIReg.para.nCoef_1 = 0;
	m_PostDCTIReg.para.nCoef_2 = 0;
	m_PostDCTIReg.para.nCoef_3 = 0;
	m_PostDCTIReg.para.nCoef_4 = 0;
	m_PostDCTIReg.para.nCoef_5 = 0;
	m_PostDCTIReg.para.nGainTap = 0;
	m_PostDCTIReg.modePara.nGain_0 = 0;
	m_PostDCTIReg.modePara.nGain_1 = 0;
	m_PostDCTIReg.modePara.nGain_2 = 0;
	m_PostDCTIReg.modePara.nTh0 = 0;
	m_PostDCTIReg.modePara.nTh1 = 0;
	m_PostDCTIReg.modePara.nSlope0 = 0;
	m_PostDCTIReg.modePara.nSlope1 = 0;
	m_PostDCTIReg.para.bPostChromaFilter_en = FALSE;
	m_PostDCTIReg.para.bPostDCTI_en = FALSE;
	m_PostDCTIReg.para.bPreChromaFilter_en = FALSE;
	m_PostDCTIReg.para.nPostChromaFilterLevel = 0;
	m_PostDCTIReg.para.nScale = 0;
	m_PostDCTIReg.para.nShootTap = 0;
	m_PostDCTIReg.para.nCoef_6 = 0;
	m_bSyncWithTV = FALSE;
	m_bRelated = FALSE;
	m_PostDCTIReg.para.bPostChromaFilter_en = FALSE;
	m_postDCTI_Sharpness = 1;
	//}}AFX_DATA_INIT

	//initial value
	for(i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
	{
		SetTableValueToDefault(i);
	}
}


void POSTDCTI::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(POSTDCTI)
	DDX_Text(pDX, IDC_EDIT_GAIN_TAP, m_PostDCTIReg.para.nGainTap);
	DDX_Text(pDX, IDC_EDIT_POSTDCTI_GAIN0, m_PostDCTIReg.modePara.nGain_0);
	DDX_Text(pDX, IDC_EDIT_POSTDCTI_GAIN1, m_PostDCTIReg.modePara.nGain_1);
	DDX_Text(pDX, IDC_EDIT_POSTDCTI_GAIN2, m_PostDCTIReg.modePara.nGain_2);
	DDX_Text(pDX, IDC_EDIT_POSTDCTI_TH0, m_PostDCTIReg.modePara.nTh0);
	DDX_Text(pDX, IDC_EDIT_POSTDCTI_TH1, m_PostDCTIReg.modePara.nTh1);
	DDX_Text(pDX, IDC_EDIT_POSTDCTI_SLOPE0, m_PostDCTIReg.modePara.nSlope0);
	DDX_Text(pDX, IDC_EDIT_POSTDCTI_SLOPE1, m_PostDCTIReg.modePara.nSlope1);
	DDX_Check(pDX, IDC_CHECK_PostDCTI, m_PostDCTIReg.para.bPostDCTI_en);
	DDX_Check(pDX, IDC_CHECK_Pre_Chroma_Enable, m_PostDCTIReg.para.bPreChromaFilter_en);
	DDX_Text(pDX, IDC_EDIT_Post_Chroma_Filter_Level, m_PostDCTIReg.para.nPostChromaFilterLevel);
	DDX_Text(pDX, IDC_EDIT_SCALE, m_PostDCTIReg.para.nScale);
	DDX_Text(pDX, IDC_EDIT_SHOOT_TAP, m_PostDCTIReg.para.nShootTap);
	DDX_Check(pDX, IDC_CHK_POSTDCTI_bsyncwithTV, m_bSyncWithTV);
	DDX_Check(pDX, IDC_CHECK_Post_Chroma_Filter_En, m_PostDCTIReg.para.bPostChromaFilter_en);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(POSTDCTI, CDialog)
	//{{AFX_MSG_MAP(POSTDCTI)
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_BUTTON_POSTDCTI_SetIndex, OnBUTTONPOSTDCTISetIndex)
	ON_BN_CLICKED(IDC_BTN_POSTDCTI_GETFROMTV, OnBtnPostdctiGetfromtv)
	ON_BN_CLICKED(IDC_BTN_POSTDCTI_WriteToTV, OnBTNPOSTDCTIWriteToTV)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO, OnBtnApplyTo)
	ON_BN_CLICKED(IDC_BTN_RESET, OnBtnReset)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// POSTDCTI message handlers

void POSTDCTI::SetScrollRange()
{
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POSTDCTI_SCALE))->SetScrollRange(0, 3, TRUE);	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POSTDCTI_GAINTAP))->SetScrollRange(0, 5, TRUE);	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POSTDCTI_SHOOTTAP))->SetScrollRange(0, 5, TRUE);	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POSTDCTI_PostChromaFilterLevel))->SetScrollRange(0, 3, TRUE);
	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN0))->SetScrollRange(0, 255, TRUE);	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN1))->SetScrollRange(0, 255, TRUE);	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN2))->SetScrollRange(0, 255, TRUE);	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TH0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TH1))->SetScrollRange(0, 255, TRUE);	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLOPE0))->SetScrollRange(0, 255, TRUE);	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLOPE1))->SetScrollRange(0, 255, TRUE);	
}


void POSTDCTI::SetTableValueToDefault(int TableIdx)
{
	gPostDCTI->m_gPostDCTI2[TableIdx].bPostDCTI_en = 1;
	gPostDCTI->m_gPostDCTI2[TableIdx].bPostChromaFilter_en = 1;
	gPostDCTI->m_gPostDCTI2[TableIdx].bPreChromaFilter_en = 1;
	gPostDCTI->m_gPostDCTI2[TableIdx].nPostChromaFilterLevel = 3;

	gPostDCTI->m_gPostDCTI2[TableIdx].nCoef_1 = 0;
	gPostDCTI->m_gPostDCTI2[TableIdx].nCoef_2 = 0;
	gPostDCTI->m_gPostDCTI2[TableIdx].nCoef_3 = 0;
	gPostDCTI->m_gPostDCTI2[TableIdx].nCoef_4 = 0;
	gPostDCTI->m_gPostDCTI2[TableIdx].nCoef_5 = 0;
	gPostDCTI->m_gPostDCTI2[TableIdx].nCoef_6 = 0;
	gPostDCTI->m_gPostDCTI2[TableIdx].nScale = 1;
	gPostDCTI->m_gPostDCTI2[TableIdx].nGainTap= 4;
	gPostDCTI->m_gPostDCTI2[TableIdx].nShootTap= 4;

	for(int j=0; j<STRENGTH_INDEX_NUM; j++)
	{
		gPostDCTI->m_gPostDCTI[TableIdx][j].nGain_0= 128;
		gPostDCTI->m_gPostDCTI[TableIdx][j].nGain_1= 128;
		gPostDCTI->m_gPostDCTI[TableIdx][j].nGain_2= 64;
		gPostDCTI->m_gPostDCTI[TableIdx][j].nTh0= 16;
		gPostDCTI->m_gPostDCTI[TableIdx][j].nTh1= 180;
		gPostDCTI->m_gPostDCTI[TableIdx][j].nSlope0= 100;
		gPostDCTI->m_gPostDCTI[TableIdx][j].nSlope1 = 100;
	}
}

BOOL POSTDCTI::OnInitDialog() 
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_POSTDCTI_SrcSel);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_POSTDCTI_SRC_INDEX);

	CDialog::OnInitDialog();

	m_nPtSel=0;
	m_bMouseDown_POSTDCTI = FALSE;
	m_bKeyEnter=FALSE;
	nSharpness_Strength=m_postDCTI_Sharpness;
	GetDlgItem(IDC_FRAME_POST_DCTI)->GetWindowRect(&m_rect_POSTDCTI);
	this->ScreenToClient(&m_rect_POSTDCTI);
	((CComboBox*)GetDlgItem(IDC_COMBO_POSTDCTI_STRENGTH))->SetCurSel(nSharpness_Strength);
	m_PostDCTIReg.para.nCoef_1 = 0;
	m_PostDCTIReg.para.nCoef_2 = 0;
	m_PostDCTIReg.para.nCoef_3 = 0;
	m_PostDCTIReg.para.nCoef_4 = 0;
	m_PostDCTIReg.para.nCoef_5 = 0;
	m_PostDCTIReg.para.nCoef_6 = 0;
	m_PostDCTIReg.para.nGainTap = 0;

	InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
	pComboSrcIndex->SetCurSel(m_nPostDCTISrcIdxSel);
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nPostDCTISrcSel);
	SetDlgItemInt(IDC_EDIT_POSTDCTI_index, m_bySrcIndex[m_nPostDCTISrcSel]);
	
	InitFromVIPTable(1);
	SetDCTIModeComboBox();
	SetScrollRange();
	Data_SetValueToDlgItem(0xff,TRUE);
	((CButton*)GetDlgItem(IDC_CHECK_RELATED))->SetCheck(m_bRelated);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


static void SetVarFromTable()
{
	int SrcIdx = gPostDCTI->m_nPostDCTISrcIdxSel;
	gPostDCTI->m_PostDCTIReg.modePara.nGain_0=gPostDCTI->m_gPostDCTI[SrcIdx][nSharpness_Strength].nGain_0;
	gPostDCTI->m_PostDCTIReg.modePara.nGain_1=gPostDCTI->m_gPostDCTI[SrcIdx][nSharpness_Strength].nGain_1;
	gPostDCTI->m_PostDCTIReg.modePara.nGain_2=gPostDCTI->m_gPostDCTI[SrcIdx][nSharpness_Strength].nGain_2;
	gPostDCTI->m_PostDCTIReg.modePara.nTh0=gPostDCTI->m_gPostDCTI[SrcIdx][nSharpness_Strength].nTh0;
	gPostDCTI->m_PostDCTIReg.modePara.nTh1=gPostDCTI->m_gPostDCTI[SrcIdx][nSharpness_Strength].nTh1;
	gPostDCTI->m_PostDCTIReg.modePara.nSlope0=gPostDCTI->m_gPostDCTI[SrcIdx][nSharpness_Strength].nSlope0;
	gPostDCTI->m_PostDCTIReg.modePara.nSlope1=gPostDCTI->m_gPostDCTI[SrcIdx][nSharpness_Strength].nSlope1;
	gPostDCTI->m_PostDCTIReg.para.nCoef_1=gPostDCTI->m_gPostDCTI2[SrcIdx].nCoef_1;
	gPostDCTI->m_PostDCTIReg.para.nCoef_2=gPostDCTI->m_gPostDCTI2[SrcIdx].nCoef_2;
	gPostDCTI->m_PostDCTIReg.para.nCoef_3=gPostDCTI->m_gPostDCTI2[SrcIdx].nCoef_3;
	gPostDCTI->m_PostDCTIReg.para.nCoef_4=gPostDCTI->m_gPostDCTI2[SrcIdx].nCoef_4;
	gPostDCTI->m_PostDCTIReg.para.nCoef_5=gPostDCTI->m_gPostDCTI2[SrcIdx].nCoef_5;
	gPostDCTI->m_PostDCTIReg.para.nCoef_6=gPostDCTI->m_gPostDCTI2[SrcIdx].nCoef_6;

	gPostDCTI->m_PostDCTIReg.para.nGainTap=gPostDCTI->m_gPostDCTI2[SrcIdx].nGainTap;
	gPostDCTI->m_PostDCTIReg.para.nScale=gPostDCTI->m_gPostDCTI2[SrcIdx].nScale;                                          
	gPostDCTI->m_PostDCTIReg.para.nShootTap=gPostDCTI->m_gPostDCTI2[SrcIdx].nShootTap;
	gPostDCTI->m_PostDCTIReg.para.bPostDCTI_en=gPostDCTI->m_gPostDCTI2[SrcIdx].bPostDCTI_en;                                  
	gPostDCTI->m_PostDCTIReg.para.bPostChromaFilter_en=gPostDCTI->m_gPostDCTI2[SrcIdx].bPostChromaFilter_en;                          
	gPostDCTI->m_PostDCTIReg.para.bPreChromaFilter_en=gPostDCTI->m_gPostDCTI2[SrcIdx].bPreChromaFilter_en;
	gPostDCTI->m_PostDCTIReg.para.nPostChromaFilterLevel=gPostDCTI->m_gPostDCTI2[SrcIdx].nPostChromaFilterLevel;
}

static void SetVarFromHw()
{
	int bRet = g_CFrmConnect->m_pfReadTuningModule(E_POSTDCTI, BSL_CMD_READ_TUNING_MODULE, &(gPostDCTI->m_PostDCTIReg), sizeof(POST_DCTI_REG));
	if (bRet != sizeof(POST_DCTI_REG))
	{
		AfxMessageBox("Read PostDCTI Parameter Failed!");
		return;
	}
	else 
	{
		AfxMessageBox("Read PostDCTI Parameter Successed");
	}
}

static void SetValuetoTableVar()
{
	int SrcIdx = gPostDCTI->m_nPostDCTISrcIdxSel;
	gPostDCTI->m_gPostDCTI[SrcIdx][nSharpness_Strength].nGain_0=gPostDCTI->m_PostDCTIReg.modePara.nGain_0;
	gPostDCTI->m_gPostDCTI[SrcIdx][nSharpness_Strength].nGain_1=gPostDCTI->m_PostDCTIReg.modePara.nGain_1;
	gPostDCTI->m_gPostDCTI[SrcIdx][nSharpness_Strength].nGain_2=gPostDCTI->m_PostDCTIReg.modePara.nGain_2;
	gPostDCTI->m_gPostDCTI[SrcIdx][nSharpness_Strength].nTh0=gPostDCTI->m_PostDCTIReg.modePara.nTh0;
	gPostDCTI->m_gPostDCTI[SrcIdx][nSharpness_Strength].nTh1=gPostDCTI->m_PostDCTIReg.modePara.nTh1;
	gPostDCTI->m_gPostDCTI[SrcIdx][nSharpness_Strength].nSlope0=gPostDCTI->m_PostDCTIReg.modePara.nSlope0;
	gPostDCTI->m_gPostDCTI[SrcIdx][nSharpness_Strength].nSlope1=gPostDCTI->m_PostDCTIReg.modePara.nSlope1;
	gPostDCTI->m_gPostDCTI2[SrcIdx].nScale=gPostDCTI->m_PostDCTIReg.para.nScale;
	gPostDCTI->m_gPostDCTI2[SrcIdx].nGainTap=gPostDCTI->m_PostDCTIReg.para.nGainTap;
	gPostDCTI->m_gPostDCTI2[SrcIdx].nShootTap=gPostDCTI->m_PostDCTIReg.para.nShootTap;
	gPostDCTI->m_gPostDCTI2[SrcIdx].nCoef_1=gPostDCTI->m_PostDCTIReg.para.nCoef_1;
	gPostDCTI->m_gPostDCTI2[SrcIdx].nCoef_2=gPostDCTI->m_PostDCTIReg.para.nCoef_2;
	gPostDCTI->m_gPostDCTI2[SrcIdx].nCoef_3=gPostDCTI->m_PostDCTIReg.para.nCoef_3;
	gPostDCTI->m_gPostDCTI2[SrcIdx].nCoef_4=gPostDCTI->m_PostDCTIReg.para.nCoef_4;
	gPostDCTI->m_gPostDCTI2[SrcIdx].nCoef_5=gPostDCTI->m_PostDCTIReg.para.nCoef_5;
	gPostDCTI->m_gPostDCTI2[SrcIdx].nCoef_6=gPostDCTI->m_PostDCTIReg.para.nCoef_6;
	gPostDCTI->m_gPostDCTI2[SrcIdx].bPostDCTI_en=gPostDCTI->m_PostDCTIReg.para.bPostDCTI_en;
	gPostDCTI->m_gPostDCTI2[SrcIdx].bPostChromaFilter_en=gPostDCTI->m_PostDCTIReg.para.bPostChromaFilter_en;
	gPostDCTI->m_gPostDCTI2[SrcIdx].bPreChromaFilter_en=gPostDCTI->m_PostDCTIReg.para.bPreChromaFilter_en;
	gPostDCTI->m_gPostDCTI2[SrcIdx].nPostChromaFilterLevel=gPostDCTI->m_PostDCTIReg.para.nPostChromaFilterLevel;
}

void POSTDCTI::SetUIRelatedVar()
{
	if(m_PostDCTIReg.modePara.nTh0<0) m_PostDCTIReg.modePara.nTh0=0; if(m_PostDCTIReg.modePara.nTh0>255) m_PostDCTIReg.modePara.nTh0=255;
	if(m_PostDCTIReg.modePara.nSlope0==0)
	nP1=m_PostDCTIReg.modePara.nTh0;
	else
	nP1=(((m_PostDCTIReg.modePara.nGain_1-m_PostDCTIReg.modePara.nGain_0)<<6)/m_PostDCTIReg.modePara.nSlope0)+m_PostDCTIReg.modePara.nTh0;
	
	if(nP1<m_PostDCTIReg.modePara.nTh0) nP1=m_PostDCTIReg.modePara.nTh0;if(nP1>255) nP1=255;
	if(m_PostDCTIReg.modePara.nTh1<nP1) m_PostDCTIReg.modePara.nTh1=nP1;if(m_PostDCTIReg.modePara.nTh1>255) m_PostDCTIReg.modePara.nTh1=255;	
	if(m_PostDCTIReg.modePara.nSlope1==0)
	nP3=m_PostDCTIReg.modePara.nTh1;
	else
	nP3=(((m_PostDCTIReg.modePara.nGain_1-m_PostDCTIReg.modePara.nGain_2)<<6)/m_PostDCTIReg.modePara.nSlope1)+m_PostDCTIReg.modePara.nTh1;
	if(nP3<m_PostDCTIReg.modePara.nTh1) nP3=m_PostDCTIReg.modePara.nTh1;if(nP3>255) nP3=255;

	x[nSharpness_Strength][0]=m_PostDCTIReg.modePara.nTh0;
	y[nSharpness_Strength][0]=m_PostDCTIReg.modePara.nGain_0;
	x[nSharpness_Strength][1]=nP1;
	y[nSharpness_Strength][1]=m_PostDCTIReg.modePara.nGain_1;
	x[nSharpness_Strength][2]=m_PostDCTIReg.modePara.nTh1;
	y[nSharpness_Strength][2]=m_PostDCTIReg.modePara.nGain_1;
	x[nSharpness_Strength][3]=nP3;
	y[nSharpness_Strength][3]=m_PostDCTIReg.modePara.nGain_2;
	aPOSTDCTIx[0]=x[nSharpness_Strength][0];
	aPOSTDCTIy[0]=y[nSharpness_Strength][0];
	aPOSTDCTIx[1]=x[nSharpness_Strength][1];
	aPOSTDCTIy[1]=y[nSharpness_Strength][1];
	aPOSTDCTIx[2]=x[nSharpness_Strength][2];
	aPOSTDCTIy[2]=y[nSharpness_Strength][2];
	aPOSTDCTIx[3]=x[nSharpness_Strength][3];
	aPOSTDCTIy[3]=y[nSharpness_Strength][3];
}


void POSTDCTI::InitFromVIPTable(BOOL bFrom_VIP_Table)
{ 
	if(bFrom_VIP_Table)
	{
		SetVarFromTable();
	}
	else//from HW register
	{
		SetVarFromHw();
		SetValuetoTableVar();
	}
	
	SetUIRelatedVar();
	Data_SetValueToDlgItem(0xff,TRUE);	
	SetDCTIModeComboBox();
}

static void SetCoefValue(int value1,int value2,int value3,int value4,int value5,int value6)
{
	gPostDCTI->m_PostDCTIReg.para.nCoef_1 = value1;
	gPostDCTI->m_PostDCTIReg.para.nCoef_2 = value2;
	gPostDCTI->m_PostDCTIReg.para.nCoef_3 = value3;
	gPostDCTI->m_PostDCTIReg.para.nCoef_4 = value4;
	gPostDCTI->m_PostDCTIReg.para.nCoef_5 = value5;
	gPostDCTI->m_PostDCTIReg.para.nCoef_6 = value6;
	gPostDCTI->m_gPostDCTI2[gPostDCTI->m_nPostDCTISrcIdxSel].nCoef_1=value1;
	gPostDCTI->m_gPostDCTI2[gPostDCTI->m_nPostDCTISrcIdxSel].nCoef_2=value2;
	gPostDCTI->m_gPostDCTI2[gPostDCTI->m_nPostDCTISrcIdxSel].nCoef_3=value3;
	gPostDCTI->m_gPostDCTI2[gPostDCTI->m_nPostDCTISrcIdxSel].nCoef_4=value4;
	gPostDCTI->m_gPostDCTI2[gPostDCTI->m_nPostDCTISrcIdxSel].nCoef_5=value5;
	gPostDCTI->m_gPostDCTI2[gPostDCTI->m_nPostDCTISrcIdxSel].nCoef_6=value6;
}

static void SetDCTICoefValue(CComboBox* ModeStart,CComboBox* ModeEND)
{
	int StartValue = ModeStart->GetCurSel();
	int EndValue = ModeEND->GetCurSel();
	tap13Value SetValue={0};

	SetValue = Get13FilterRegValue(StartValue,EndValue);

	SetCoefValue(SetValue.value1,SetValue.value2,SetValue.value3,SetValue.value4,SetValue.value5,SetValue.value6);
}

void POSTDCTI::SetDCTIModeComboBox()
{
	CComboBox* pComboDCTIModeStart = (CComboBox*)GetDlgItem(IDC_POST_DCTI_MODE_START);
	CComboBox* pComboDCTIModeEND = (CComboBox*)GetDlgItem(IDC_POST_DCTI_MODE_END);
	FilterMode mode;

	mode = Get13FilterMode(m_PostDCTIReg.para.nCoef_1,m_PostDCTIReg.para.nCoef_2,m_PostDCTIReg.para.nCoef_3,m_PostDCTIReg.para.nCoef_4,m_PostDCTIReg.para.nCoef_5,m_PostDCTIReg.para.nCoef_6);
	SetModeStartString(pComboDCTIModeStart);
	pComboDCTIModeStart->SetCurSel(mode.StartPos);
	SetModeEndString(pComboDCTIModeStart,pComboDCTIModeEND);
	pComboDCTIModeEND->SetCurSel(mode.EndPos);
	SetDCTICoefValue(pComboDCTIModeStart,pComboDCTIModeEND);
} 

void POSTDCTI::UpdateHW()                                                                                             
{
		if(m_bKeyEnter)
		{
			Data_SetDlgItemToValue(0xff,TRUE);
			m_bKeyEnter=false;
		}
		if(m_bSyncWithTV)
		{
			Data_SetValueToHW(0xff,TRUE);
		}
}


void POSTDCTI::ComputeXY()                                   
{
	switch(m_nPtSel)
	{
		case 0:
		case 2:
		case 3:
			m_PostDCTIReg.modePara.nTh0=x[nSharpness_Strength][0];//aPREDCTIx[0];
			m_PostDCTIReg.modePara.nGain_0=y[nSharpness_Strength][0];//aPREDCTIy[0];
			nP1=x[nSharpness_Strength][1];//aPREDCTIx[1];
			m_PostDCTIReg.modePara.nGain_1=y[nSharpness_Strength][1];//aPREDCTIy[1];
			m_PostDCTIReg.modePara.nTh1=x[nSharpness_Strength][2];//aPREDCTIx[2];
			m_PostDCTIReg.modePara.nGain_1=y[nSharpness_Strength][2];//aPREDCTIy[2];
			nP3=x[nSharpness_Strength][3];//aPREDCTIx[3];
			m_PostDCTIReg.modePara.nGain_2=y[nSharpness_Strength][3];//aPREDCTIy[3];
			//--------------------------------------------
			break;
		case 1:
			m_PostDCTIReg.modePara.nTh0=x[nSharpness_Strength][0];//aPREDCTIx[0];
			m_PostDCTIReg.modePara.nGain_0=y[nSharpness_Strength][0];//aPREDCTIy[0];
			nP1=x[nSharpness_Strength][1];//aPREDCTIx[1];
			m_PostDCTIReg.modePara.nGain_1=y[nSharpness_Strength][1];//aPREDCTIy[1];
			m_PostDCTIReg.modePara.nTh1=x[nSharpness_Strength][2];//aPREDCTIx[2];
			nP3=x[nSharpness_Strength][3];//aPREDCTIx[3];
			m_PostDCTIReg.modePara.nGain_2=y[nSharpness_Strength][3];//aPREDCTIy[3];
			break;
	}
	TRACE("P1=%d,P2=%d,P3=%d\n",nP1,m_PostDCTIReg.modePara.nTh1,nP3);
	
	
	if(m_PostDCTIReg.modePara.nGain_0>=m_PostDCTIReg.modePara.nGain_1) m_PostDCTIReg.modePara.nGain_0=m_PostDCTIReg.modePara.nGain_1;
	if(m_PostDCTIReg.modePara.nGain_2>=m_PostDCTIReg.modePara.nGain_1) m_PostDCTIReg.modePara.nGain_2=m_PostDCTIReg.modePara.nGain_1;
	
	
	
	if(m_PostDCTIReg.modePara.nTh0<0) m_PostDCTIReg.modePara.nTh0=0; if(m_PostDCTIReg.modePara.nTh0>255) m_PostDCTIReg.modePara.nTh0=255;
	if(nP1<m_PostDCTIReg.modePara.nTh0) nP1=m_PostDCTIReg.modePara.nTh0;if(nP1>255) nP1=255;
	if(m_PostDCTIReg.modePara.nTh1<nP1) m_PostDCTIReg.modePara.nTh1=nP1;if(m_PostDCTIReg.modePara.nTh1>255) m_PostDCTIReg.modePara.nTh1=255;
	if(nP3<m_PostDCTIReg.modePara.nTh1) nP3=m_PostDCTIReg.modePara.nTh1;if(nP3>255) nP3=255;
	
	if(nP1==m_PostDCTIReg.modePara.nTh0)
	m_PostDCTIReg.modePara.nSlope0=0;//0xfff;
	else
	m_PostDCTIReg.modePara.nSlope0=((m_PostDCTIReg.modePara.nGain_1-m_PostDCTIReg.modePara.nGain_0)<<6)/(nP1-m_PostDCTIReg.modePara.nTh0);
	
	if(m_PostDCTIReg.modePara.nTh1==nP3)
	m_PostDCTIReg.modePara.nSlope1=0;//0xfff;
	else
	m_PostDCTIReg.modePara.nSlope1=((m_PostDCTIReg.modePara.nGain_1-m_PostDCTIReg.modePara.nGain_2)<<6)/(nP3-m_PostDCTIReg.modePara.nTh1);
	TRACE("P0=%d,P1=%d,P2=%d,P3=%d\n",m_PostDCTIReg.modePara.nTh0,nP1,m_PostDCTIReg.modePara.nTh1,nP3);
	


	x[nSharpness_Strength][0]=m_PostDCTIReg.modePara.nTh0;
	y[nSharpness_Strength][0]=m_PostDCTIReg.modePara.nGain_0;
	x[nSharpness_Strength][1]=nP1;
	y[nSharpness_Strength][1]=m_PostDCTIReg.modePara.nGain_1;
	x[nSharpness_Strength][2]=m_PostDCTIReg.modePara.nTh1;
	y[nSharpness_Strength][2]=m_PostDCTIReg.modePara.nGain_1;
	x[nSharpness_Strength][3]=nP3;
	y[nSharpness_Strength][3]=m_PostDCTIReg.modePara.nGain_2;



	aPOSTDCTIx[0]=x[nSharpness_Strength][0];
	aPOSTDCTIy[0]=y[nSharpness_Strength][0];
	aPOSTDCTIx[1]=x[nSharpness_Strength][1];
	aPOSTDCTIy[1]=y[nSharpness_Strength][1];
	aPOSTDCTIx[2]=x[nSharpness_Strength][2];
	aPOSTDCTIy[2]=y[nSharpness_Strength][2];
	aPOSTDCTIx[3]=x[nSharpness_Strength][3];
	aPOSTDCTIy[3]=y[nSharpness_Strength][3];
	
	//Data_SetValueToDlgItem(0xff,TRUE);
}


void POSTDCTI::Draw() 
{
	CMemDCEx MemDC_IDC_FRAME_POST_DCTI(GetDlgItem(IDC_FRAME_POST_DCTI));
	DrawBG(MemDC_IDC_FRAME_POST_DCTI);
	DrawFG(MemDC_IDC_FRAME_POST_DCTI);	
}
                                                            
void POSTDCTI::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	Draw();
	// Do not call CDialog::OnPaint() for painting messages
}
void POSTDCTI::DrawFG(CMemDCEx &MemDC_IDC_FRAME_POST_DCTI)
{

	int i,j;

	for(i=0;i<3;i++)
	{
		int mG0,mG1,mG2,mP0,mP1,mP2,mP3,mS0,mS1;
		j = m_nPostDCTISrcIdxSel;
		mG0=gPostDCTI->m_gPostDCTI[j][i].nGain_0;
		mG1=gPostDCTI->m_gPostDCTI[j][i].nGain_1;
		mG2=gPostDCTI->m_gPostDCTI[j][i].nGain_2;
		mP0=gPostDCTI->m_gPostDCTI[j][i].nTh0;
		mP2=gPostDCTI->m_gPostDCTI[j][i].nTh1;
		mS0=gPostDCTI->m_gPostDCTI[j][i].nSlope0;
		mS1=gPostDCTI->m_gPostDCTI[j][i].nSlope1;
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
	}

	for(j=0;j<3;j++)
	{
		for(i=0;i<4;i++)
		{
			if(j!=nSharpness_Strength)
			{
				if(i<3)
					MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(x[j][i],y[j][i],x[j][i+1], y[j][i+1], PS_DOT, 1, c[j]);
				switch(i)
				{
					case 0:
						MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(0, y[j][i], x[j][i], y[j][i], PS_DOT, 1, c[j]);//어퐑-c_gain_0	
						break;
					case 1:
						break;	
					case 2:
						break;
					case 3:
						MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(x[j][i], y[j][i], 255, y[j][i], PS_DOT, 1, c[j]);//어퐑-c_gain_2 (x3,y3)-(255,y3)
						break;
				}
			}
		}
	}
    //-----------------------------------------------------------------------------------
	for(i=0;i<4;i++)
	{
	
		MemDC_IDC_FRAME_POST_DCTI.EllipseValueEx(aPOSTDCTIx[i], aPOSTDCTIy[i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);
		MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(0, aPOSTDCTIy[i], 255, aPOSTDCTIy[i], PS_DOT, 1, RGB(96,96,96));	
			
		sprintf(szText, "%3d",aPOSTDCTIy[i]);
		rectText.SetRect(MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(-12, aPOSTDCTIy[i]-16), MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(10, aPOSTDCTIy[i]+16));
		MemDC_IDC_FRAME_POST_DCTI.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(0,255,0));
		MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(aPOSTDCTIx[i], 0, aPOSTDCTIx[i], aPOSTDCTIy[i], PS_DOT, 1, RGB(96,96,96));//a?즗e?uc_th0	(x0,0)-(x0,y0)
		if(i<3)
			MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(aPOSTDCTIx[i], aPOSTDCTIy[i], aPOSTDCTIx[i+1], aPOSTDCTIy[i+1], PS_SOLID, 2, c[nSharpness_Strength]);//∂⊥?uc_slope0	
		//}
		switch(i)
		{
			case 0:
				MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(0, aPOSTDCTIy[i], aPOSTDCTIx[i], aPOSTDCTIy[i], PS_SOLID, 2, c[nSharpness_Strength]);//?i?u-c_gain_0	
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
				MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(aPOSTDCTIx[i], aPOSTDCTIy[i], 255, aPOSTDCTIy[i], PS_SOLID, 2, c[nSharpness_Strength]);//?i?u-c_gain_2 (x3,y3)-(255,y3)
				break;
		}
		sprintf(szText,"%d",aPOSTDCTIx[i]);
		rectText.SetRect(MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(aPOSTDCTIx[i]-5, -20), MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(aPOSTDCTIx[i]+10, 10));
		MemDC_IDC_FRAME_POST_DCTI.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, c[nSharpness_Strength]);
	}
	
}
void POSTDCTI::DrawBG(CMemDCEx &MemDC_IDC_FRAME_POST_DCTI)
{
	MemDC_IDC_FRAME_POST_DCTI.SetBkMode(TRANSPARENT);
	MemDC_IDC_FRAME_POST_DCTI.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC_IDC_FRAME_POST_DCTI.SetCoord(-20, -20, 280, 280);
	MemDC_IDC_FRAME_POST_DCTI.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(0, 0, 280, 0, PS_SOLID, 2, RGB(96,96,96));//x
	MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(0, 0, 0, 280, PS_SOLID, 2, RGB(96,96,96));//y
	MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(255, 0, 255, 2, PS_SOLID, 4, RGB(96,96,96));//x
	MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(0, 255, 2, 255, PS_SOLID, 2, RGB(96,96,96));//y
	sprintf_s(szText, "%d", 255);
	rectText.SetRect(MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(250, -20), MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(260, 10));
	MemDC_IDC_FRAME_POST_DCTI.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
	sprintf_s(szText, "%d", 255);
	rectText.SetRect(MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(-12, 255-16), MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(10, 255+16));
	MemDC_IDC_FRAME_POST_DCTI.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));

}
void POSTDCTI::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	if (m_rect_POSTDCTI.PtInRect(point))
		SelectPt_POSTDCTI(point);
	CDialog::OnLButtonDown(nFlags, point);
}

void POSTDCTI::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if(m_bMouseDown_POSTDCTI)
	{
		UpdateHW();
	}
	SetValuetoTableVar();
	Data_SetValueToDlgItem(0xff,TRUE);
	m_bMouseDown_POSTDCTI = FALSE;	
	CDialog::OnLButtonUp(nFlags, point);
}


void POSTDCTI::MovePoint(CPoint point)
{
	
	CCalcDCValue calcDC(GetDlgItem(IDC_FRAME_POST_DCTI));
	calcDC.SetCoord(-20, -20, 280, 280);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	
	
	if (m_bMouseDown_POSTDCTI)
	{
		
		TRACE("\n..3......dpoint.x=%f,dpoint.y=%f\n",dpoint.x,dpoint.y);

		x[nSharpness_Strength][m_nPtSel]= max(0, min(ROUND(dpoint.x), 255));
		y[nSharpness_Strength][m_nPtSel] = max(0, min(ROUND(dpoint.y), 255));

		aPOSTDCTIx[m_nPtSel] = max(0, min(ROUND(dpoint.x), 255));
		aPOSTDCTIy[m_nPtSel] = max(0, min(ROUND(dpoint.y), 255));
		ComputeXY();
		SetValuetoTableVar();
		Data_SetValueToDlgItem(0xff,TRUE);
		TRACE("aPREDCTIy[%d]=%d.,dpoint.y=%d....2\n",m_nPtSel,aPOSTDCTIy[m_nPtSel],dpoint.y);
		Draw();
	}
}


void POSTDCTI::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	if (m_rect_POSTDCTI.PtInRect(point))
		MovePoint(point);	
	CDialog::OnMouseMove(nFlags, point);
}

void POSTDCTI::SelectPt_POSTDCTI(CPoint point)
{
	CCalcDCValue calcDC(GetDlgItem(IDC_FRAME_POST_DCTI));
	calcDC.SetCoord(-20, -20, 280, 280);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	int dTolerance = 10;
	TRACE("SelectPt_PREDCTI:(%f,%f)\n",dpoint.x,dpoint.y);
	int i;
	for (i = 0; i < 4; i++)
	{
		if (abs(aPOSTDCTIx[i]-dpoint.x)<dTolerance && abs(aPOSTDCTIy[i]-dpoint.y)<dTolerance)
		{
			m_nPtSel = i;
			m_bMouseDown_POSTDCTI = TRUE;
			TRACE("m_bMouseDownUVCoring = TRUE,m_nPtSel=%d\n",m_nPtSel);
			break;
		}
	}
}




BOOL POSTDCTI::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if(pMsg->wParam==VK_RETURN)
	{
		m_bKeyEnter=TRUE;
		UpdateHW();
		SetValuetoTableVar();
		Data_SetValueToDlgItem(0xff,TRUE);
		return true;
	}	
	return CDialog::PreTranslateMessage(pMsg);
}

BOOL POSTDCTI::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	int j = m_nPostDCTISrcIdxSel;
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_POSTDCTI_SRC_INDEX);

	switch (wNotify)
	{
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_POSTDCTI_SRC_INDEX)
		{
			int nSel = pComboSrcIndex->GetCurSel();
			if (m_nPostDCTISrcIdxSel == nSel) break;
			m_nPostDCTISrcIdxSel = nSel;
			InitFromVIPTable(1);
			Draw();
		}
		else if (nCtrlID == IDC_COMBO_POSTDCTI_SrcSel)
		{
			m_nPostDCTISrcSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			SetDlgItemInt(IDC_EDIT_POSTDCTI_index, m_bySrcIndex[m_nPostDCTISrcSel]);
	
			InitFromVIPTable(1);
			Draw();		
		}
		else if (nCtrlID == IDC_COMBO_POSTDCTI_STRENGTH)
		{
			int nSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			if (nSharpness_Strength == nSel) break;
			nSharpness_Strength = nSel;
			m_postDCTI_Sharpness = nSel;
			//sprintf(szText,"nPreDCTIStrength=%d\n",nPreDCTI_Strength);
			//AfxMessageBox(szText);
			int i, j = m_nPostDCTISrcIdxSel;
			for(i=0;i<4;i++)
			{
				aPOSTDCTIx[i]=x[nSharpness_Strength][i];
				aPOSTDCTIy[i]=y[nSharpness_Strength][i];
			}
			//-----------------------------------------------------------
			m_PostDCTIReg.modePara.nTh0=x[nSharpness_Strength][0];
			m_PostDCTIReg.modePara.nGain_0=y[nSharpness_Strength][0];
			nP1=x[nSharpness_Strength][1];
			m_PostDCTIReg.modePara.nGain_1=y[nSharpness_Strength][1];
			m_PostDCTIReg.modePara.nTh1=x[nSharpness_Strength][2];
			m_PostDCTIReg.modePara.nGain_1=y[nSharpness_Strength][2];
			nP3=x[nSharpness_Strength][3];
			m_PostDCTIReg.modePara.nGain_2=y[nSharpness_Strength][3];
			m_PostDCTIReg.modePara.nSlope0 = gPostDCTI->m_gPostDCTI[j][nSharpness_Strength].nSlope0;
			m_PostDCTIReg.modePara.nSlope1 = gPostDCTI->m_gPostDCTI[j][nSharpness_Strength].nSlope1;
			//m_PostDCTIReg.para.nGainTap=gPostDCTI->m_gPostDCTI2[j].nGainTap;
			//m_PostDCTIReg.para.nScale=gPostDCTI->m_gPostDCTI2[j].nScale; 
			//m_PostDCTIReg.para.nShootTap=gPostDCTI->m_gPostDCTI2[j].nShootTap;
			Data_SetValueToDlgItem(0xff,TRUE);
			CheckSyncToHw(nCtrlID,TRUE);
			//=====================================================
			Draw();
		}
		else if(nCtrlID == IDC_POST_DCTI_MODE_START)
		{
			CComboBox* pComboDCTIModeStart = (CComboBox*)GetDlgItem(IDC_POST_DCTI_MODE_START);
			CComboBox* pComboDCTIModeEND = (CComboBox*)GetDlgItem(IDC_POST_DCTI_MODE_END);
			SetModeEndString(pComboDCTIModeStart,pComboDCTIModeEND);
			SetDCTICoefValue(pComboDCTIModeStart,pComboDCTIModeEND);
			if(m_bSyncWithTV)
			{
				Data_SetValueToHW(0xff,TRUE);
			}
		}
		else if(nCtrlID == IDC_POST_DCTI_MODE_END)
		{
			CComboBox* pComboDCTIModeStart = (CComboBox*)GetDlgItem(IDC_POST_DCTI_MODE_START);
			CComboBox* pComboDCTIModeEND = (CComboBox*)GetDlgItem(IDC_POST_DCTI_MODE_END);
			SetDCTICoefValue(pComboDCTIModeStart,pComboDCTIModeEND);
			if(m_bSyncWithTV)
			{
				Data_SetValueToHW(0xff,TRUE);
			}
		}
		break;
	case BN_CLICKED:
		if(nCtrlID == IDC_CHECK_PostDCTI)
		{
			m_PostDCTIReg.para.bPostDCTI_en=((CButton*)GetDlgItem(IDC_CHECK_PostDCTI))->GetCheck(); 
			gPostDCTI->m_gPostDCTI2[j].bPostDCTI_en=m_PostDCTIReg.para.bPostDCTI_en;
			CheckSyncToHw(nCtrlID,FALSE);
		}
		else if(nCtrlID == IDC_CHECK_Post_Chroma_Filter_En)
		{
			m_PostDCTIReg.para.bPostChromaFilter_en=((CButton*)GetDlgItem(IDC_CHECK_Post_Chroma_Filter_En))->GetCheck();  
			gPostDCTI->m_gPostDCTI2[j].bPostChromaFilter_en=m_PostDCTIReg.para.bPostChromaFilter_en;
			CheckSyncToHw(nCtrlID,FALSE);
		}
		else if(nCtrlID == IDC_CHECK_Pre_Chroma_Enable)
		{
			m_PostDCTIReg.para.bPreChromaFilter_en=((CButton*)GetDlgItem(IDC_CHECK_Pre_Chroma_Enable))->GetCheck();
			gPostDCTI->m_gPostDCTI2[j].bPreChromaFilter_en=m_PostDCTIReg.para.bPreChromaFilter_en;
			CheckSyncToHw(nCtrlID,FALSE);
		}
		else if(nCtrlID == IDC_CHK_POSTDCTI_bsyncwithTV)
		{
			m_bSyncWithTV=((CButton*)GetDlgItem(IDC_CHK_POSTDCTI_bsyncwithTV))->GetCheck();  
			CheckSyncToHw(nCtrlID,TRUE);
		}
		else if(nCtrlID==IDC_CHECK_RELATED)
		{
			m_bRelated = ((CButton*)GetDlgItem(IDC_CHECK_RELATED))->GetCheck();
		}
		break;
	case CBN_DROPDOWN:
		if (nCtrlID == IDC_COMBO_POSTDCTI_SRC_INDEX)
		{
			InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, TRUE);
			pComboSrcIndex->SetCurSel(m_nPostDCTISrcIdxSel);
			AutoSetComboWidth(pComboSrcIndex, this);
		}
		break;
	case CBN_CLOSEUP:
		if (nCtrlID == IDC_COMBO_POSTDCTI_SRC_INDEX)
		{
			int nIndex = pComboSrcIndex->GetCurSel();
			InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
			pComboSrcIndex->SetCurSel(nIndex);
		}
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void POSTDCTI::OnBUTTONWriteToTV() 
{
	m_bKeyEnter=TRUE;
	UpdateHW();	
	SetValuetoTableVar();
	Data_SetValueToDlgItem(0xff,TRUE);
}

int POSTDCTI::CheckReDraw(int CtrlID)
{
	int ret=FALSE;

	switch(CtrlID)
	{
		case IDC_SCROLLBAR_GAIN0:
		case IDC_SCROLLBAR_GAIN1:
		case IDC_SCROLLBAR_GAIN2:
		case IDC_SCROLLBAR_TH0:
		case IDC_SCROLLBAR_TH1:
		case IDC_SCROLLBAR_SLOPE0:
		case IDC_SCROLLBAR_SLOPE1:
		{
			ret=TRUE;
			break;
		}
	}
	return ret;
}

void POSTDCTI::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int iPos = pScrollBar->GetScrollPos();
	int iID = pScrollBar->GetDlgCtrlID();
	int j = m_nPostDCTISrcIdxSel;//nSharpness_Strength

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

	pScrollBar->SetScrollPos(iPos);

	if(nSBCode!=SB_ENDSCROLL)
	{
		Data_SetScrollItemToValue(iID,((CScrollBar*)GetDlgItem(iID))->GetScrollPos());
		Data_SetValueToDlgItem(iID,FALSE);
		SetValuetoTableVar();
		CheckSyncToHw(iID,FALSE);
		
		if(CheckReDraw(iID))
		{
			UI_ComputeRelatedAddr(iID);
			Draw();
		}
	}
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void POSTDCTI::OnBUTTONPOSTDCTISetIndex() 
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_POSTDCTI_SrcSel);
	int nIndex = GetDlgItemInt(IDC_EDIT_POSTDCTI_index);

	if (nIndex >= MAP_SRCINDEX_MAX_NUM)
	{
		AfxMessageBox("we only have 0~7 tables!! retry again.");
		return;
	}
	m_bySrcIndex[m_nPostDCTISrcSel] = nIndex;
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nPostDCTISrcSel);
}

void POSTDCTI::OnBtnPostdctiGetfromtv() 
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please Connect TV first!!", MB_ICONERROR);
		return;
	}
	InitFromVIPTable(FALSE);
	SetDCTIModeComboBox();
	Draw();
}

void POSTDCTI::OnBTNPOSTDCTIWriteToTV() 
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please Connect TV first!!", MB_ICONERROR);
		return;
	}
	      	
	Data_SetValueToHW(0xff,TRUE);
	SetValuetoTableVar();
	
}

void POSTDCTI::Data_SetValueToHW(int nCtrlID,int bSetAll)
{
	if (!g_CFrmConnect->m_bTvConnect) 
	{
		ShowMessageBox("Please Connect TV first!!"); 
		return;
	}

	int bRet = g_CFrmConnect->m_pfWriteTuningModule(E_POSTDCTI, BSL_CMD_WRITE_TUNING_MODULE, &m_PostDCTIReg, sizeof(POST_DCTI_REG));
	if (!bRet)
	{
		AfxMessageBox("Write PostDCTI Parameter Failed!");
		return;
	}
	else 
	{
		AfxMessageBox("Write PostDCTI Parameter Successed");
	}
}

void POSTDCTI::Data_SetValueToDlgItem(int nCtrlID,int bSetAll)
{
	if(nCtrlID==IDC_EDIT_POSTDCTI_GAIN0 || nCtrlID==IDC_SCROLLBAR_GAIN0 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_POSTDCTI_GAIN0,m_PostDCTIReg.modePara.nGain_0);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN0))->SetScrollPos(m_PostDCTIReg.modePara.nGain_0);
	}
	if(nCtrlID==IDC_EDIT_POSTDCTI_GAIN1 || nCtrlID==IDC_SCROLLBAR_GAIN1 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_POSTDCTI_GAIN1,m_PostDCTIReg.modePara.nGain_1); 
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN1))->SetScrollPos(m_PostDCTIReg.modePara.nGain_1);
	}
	if(nCtrlID==IDC_EDIT_POSTDCTI_GAIN2 || nCtrlID==IDC_SCROLLBAR_GAIN2 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_POSTDCTI_GAIN2,m_PostDCTIReg.modePara.nGain_2);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN2))->SetScrollPos(m_PostDCTIReg.modePara.nGain_2);
	}
	if(nCtrlID==IDC_EDIT_POSTDCTI_TH0 || nCtrlID==IDC_SCROLLBAR_TH0 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_POSTDCTI_TH0,m_PostDCTIReg.modePara.nTh0);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TH0))->SetScrollPos(m_PostDCTIReg.modePara.nTh0);
	}
	if(nCtrlID==IDC_EDIT_POSTDCTI_TH1 || nCtrlID==IDC_SCROLLBAR_TH1 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_POSTDCTI_TH1,m_PostDCTIReg.modePara.nTh1);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TH1))->SetScrollPos(m_PostDCTIReg.modePara.nTh1);
	}
	if(nCtrlID==IDC_EDIT_POSTDCTI_SLOPE0 || nCtrlID==IDC_SCROLLBAR_SLOPE0 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_POSTDCTI_SLOPE0,m_PostDCTIReg.modePara.nSlope0);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLOPE0))->SetScrollPos(m_PostDCTIReg.modePara.nSlope0);
	}
	if(nCtrlID==IDC_EDIT_POSTDCTI_SLOPE1 || nCtrlID==IDC_SCROLLBAR_SLOPE1 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_POSTDCTI_SLOPE1,m_PostDCTIReg.modePara.nSlope1); 
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLOPE1))->SetScrollPos(m_PostDCTIReg.modePara.nSlope1);
	}
	if(nCtrlID==IDC_SCROLLBAR_POSTDCTI_SCALE || nCtrlID==IDC_EDIT_SCALE || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_SCALE ,m_PostDCTIReg.para.nScale);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POSTDCTI_SCALE))->SetScrollPos(m_PostDCTIReg.para.nScale);
	}
	if(nCtrlID==IDC_SCROLLBAR_POSTDCTI_GAINTAP || nCtrlID==IDC_EDIT_GAIN_TAP || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_GAIN_TAP,m_PostDCTIReg.para.nGainTap);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POSTDCTI_GAINTAP))->SetScrollPos(m_PostDCTIReg.para.nGainTap);
	}
	if(nCtrlID==IDC_SCROLLBAR_POSTDCTI_SHOOTTAP || nCtrlID==IDC_EDIT_SHOOT_TAP || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_SHOOT_TAP ,m_PostDCTIReg.para.nShootTap);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POSTDCTI_SHOOTTAP))->SetScrollPos(m_PostDCTIReg.para.nShootTap);
	}
	if(nCtrlID==IDC_CHECK_PostDCTI || bSetAll)
	{
		((CButton*)GetDlgItem(IDC_CHECK_PostDCTI))->SetCheck(m_PostDCTIReg.para.bPostDCTI_en);
	}
	if(nCtrlID==IDC_SCROLLBAR_POSTDCTI_PostChromaFilterLevel || nCtrlID==IDC_EDIT_Post_Chroma_Filter_Level || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_Post_Chroma_Filter_Level ,m_PostDCTIReg.para.nPostChromaFilterLevel);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POSTDCTI_PostChromaFilterLevel))->SetScrollPos(m_PostDCTIReg.para.nPostChromaFilterLevel);
	}
	if(nCtrlID==IDC_CHECK_Pre_Chroma_Enable || bSetAll)
		((CButton*)GetDlgItem(IDC_CHECK_Pre_Chroma_Enable))->SetCheck(m_PostDCTIReg.para.bPreChromaFilter_en);
	if(nCtrlID==IDC_CHECK_Post_Chroma_Filter_En || bSetAll)
		((CButton*)GetDlgItem(IDC_CHECK_Post_Chroma_Filter_En))->SetCheck(m_PostDCTIReg.para.bPostChromaFilter_en);
}


void POSTDCTI::Data_SetDlgItemToValue(int nCtrlID,int bSetAll)
{
	if(nCtrlID==IDC_EDIT_POSTDCTI_GAIN0|| bSetAll)
		{
		m_PostDCTIReg.modePara.nGain_0=GetDlgItemInt(IDC_EDIT_POSTDCTI_GAIN0); 
		}
	if(nCtrlID==IDC_EDIT_POSTDCTI_GAIN1 || bSetAll)
		m_PostDCTIReg.modePara.nGain_1=GetDlgItemInt(IDC_EDIT_POSTDCTI_GAIN1);   
	if(nCtrlID==IDC_EDIT_POSTDCTI_GAIN2 || bSetAll)
		m_PostDCTIReg.modePara.nGain_2=GetDlgItemInt(IDC_EDIT_POSTDCTI_GAIN2);
	if(nCtrlID==IDC_EDIT_POSTDCTI_TH0 || bSetAll)
		m_PostDCTIReg.modePara.nTh0=GetDlgItemInt(IDC_EDIT_POSTDCTI_TH0);
	if(nCtrlID==IDC_EDIT_POSTDCTI_TH1 || bSetAll)
		m_PostDCTIReg.modePara.nTh1=GetDlgItemInt(IDC_EDIT_POSTDCTI_TH1);  
	if(nCtrlID==IDC_EDIT_POSTDCTI_SLOPE0 || bSetAll)
		m_PostDCTIReg.modePara.nSlope0=GetDlgItemInt(IDC_EDIT_POSTDCTI_SLOPE0);  
	if(nCtrlID==IDC_EDIT_POSTDCTI_SLOPE1 || bSetAll)
		m_PostDCTIReg.modePara.nSlope1=GetDlgItemInt(IDC_EDIT_POSTDCTI_SLOPE1); 
	if(nCtrlID==IDC_EDIT_SCALE || bSetAll)
		m_PostDCTIReg.para.nScale=GetDlgItemInt(IDC_EDIT_SCALE);
	if(nCtrlID==IDC_EDIT_GAIN_TAP || bSetAll)
		m_PostDCTIReg.para.nGainTap=GetDlgItemInt(IDC_EDIT_GAIN_TAP);
	if(nCtrlID==IDC_EDIT_SHOOT_TAP || bSetAll)
		m_PostDCTIReg.para.nShootTap=GetDlgItemInt(IDC_EDIT_SHOOT_TAP);
	if(nCtrlID==IDC_CHECK_PostDCTI || bSetAll)
		m_PostDCTIReg.para.bPostDCTI_en=((CButton*)GetDlgItem(IDC_CHECK_PostDCTI))->GetCheck();
	if(nCtrlID==IDC_EDIT_Post_Chroma_Filter_Level || bSetAll)
		m_PostDCTIReg.para.nPostChromaFilterLevel=GetDlgItemInt(IDC_EDIT_Post_Chroma_Filter_Level);
	if(nCtrlID==IDC_CHECK_Pre_Chroma_Enable || bSetAll)
		m_PostDCTIReg.para.bPreChromaFilter_en=((CButton*)GetDlgItem(IDC_CHECK_Pre_Chroma_Enable))->GetCheck();
	if(nCtrlID==IDC_CHECK_Post_Chroma_Filter_En || bSetAll)
		m_PostDCTIReg.para.bPostChromaFilter_en=((CButton*)GetDlgItem(IDC_CHECK_Post_Chroma_Filter_En))->GetCheck();
}


int POSTDCTI::CheckBoundary(int Value)
{
	if(Value<0)
		return 0;
	else if(Value>255)
		return 255;
	else
		return Value;
}

void POSTDCTI::Data_SetRelatedValue(int CtrlID,int Gap)
{
	int StrengthIndex;
	int SrcIdx = gPostDCTI->m_nPostDCTISrcIdxSel;
	TRACE("%d",Gap);
	for(StrengthIndex=1;StrengthIndex<3;StrengthIndex++)
	{
		if(StrengthIndex != nSharpness_Strength)
		{
			if(CtrlID==IDC_SCROLLBAR_GAIN0)
				gPostDCTI->m_gPostDCTI[SrcIdx][StrengthIndex].nGain_0 = CheckBoundary(gPostDCTI->m_gPostDCTI[SrcIdx][StrengthIndex].nGain_0+Gap);
			else if(CtrlID==IDC_SCROLLBAR_GAIN1)
				gPostDCTI->m_gPostDCTI[SrcIdx][StrengthIndex].nGain_1 = CheckBoundary(gPostDCTI->m_gPostDCTI[SrcIdx][StrengthIndex].nGain_1+Gap);
			else if(CtrlID==IDC_SCROLLBAR_GAIN2)
				gPostDCTI->m_gPostDCTI[SrcIdx][StrengthIndex].nGain_2 = CheckBoundary(gPostDCTI->m_gPostDCTI[SrcIdx][StrengthIndex].nGain_2+Gap);
			else if(CtrlID==IDC_SCROLLBAR_TH0)
				gPostDCTI->m_gPostDCTI[SrcIdx][StrengthIndex].nTh0 = CheckBoundary(gPostDCTI->m_gPostDCTI[SrcIdx][StrengthIndex].nTh0+Gap);
			else if(CtrlID==IDC_SCROLLBAR_TH1)
				gPostDCTI->m_gPostDCTI[SrcIdx][StrengthIndex].nTh1 = CheckBoundary(gPostDCTI->m_gPostDCTI[SrcIdx][StrengthIndex].nTh1+Gap);
			else if(CtrlID==IDC_SCROLLBAR_SLOPE0)
				gPostDCTI->m_gPostDCTI[SrcIdx][StrengthIndex].nSlope0 = CheckBoundary(gPostDCTI->m_gPostDCTI[SrcIdx][StrengthIndex].nSlope0+Gap);
			else if(CtrlID==IDC_SCROLLBAR_SLOPE1)
				gPostDCTI->m_gPostDCTI[SrcIdx][StrengthIndex].nSlope1 = CheckBoundary(gPostDCTI->m_gPostDCTI[SrcIdx][StrengthIndex].nSlope1+Gap);
		}
	}
}


void POSTDCTI::Data_SetScrollItemToValue(int nCtrlID,int nValue)
{
	CScrollBar *pScrollBar = ((CScrollBar*)GetDlgItem(nCtrlID));
	int OriginValue,AfterValue=nValue;

	if(pScrollBar==NULL)
	{
		ShowMessageBox("Wrong Control ID: %d",nCtrlID);
		return;
	}

	if(nCtrlID==IDC_SCROLLBAR_POSTDCTI_SCALE)
	{
		OriginValue = m_PostDCTIReg.para.nScale;
		m_PostDCTIReg.para.nScale=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_POSTDCTI_GAINTAP)
	{
		OriginValue = m_PostDCTIReg.para.nGainTap;
		m_PostDCTIReg.para.nGainTap=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_POSTDCTI_SHOOTTAP)
	{
		OriginValue = m_PostDCTIReg.para.nShootTap;
		m_PostDCTIReg.para.nShootTap=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_POSTDCTI_PostChromaFilterLevel)
	{
		OriginValue = m_PostDCTIReg.para.nPostChromaFilterLevel;
		m_PostDCTIReg.para.nPostChromaFilterLevel=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_GAIN0)
	{
		OriginValue = m_PostDCTIReg.modePara.nGain_0;
		m_PostDCTIReg.modePara.nGain_0=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_GAIN1)
	{
		OriginValue = m_PostDCTIReg.modePara.nGain_1;
		m_PostDCTIReg.modePara.nGain_1=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_GAIN2)
	{
		OriginValue = m_PostDCTIReg.modePara.nGain_2;
		m_PostDCTIReg.modePara.nGain_2=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_TH0)
	{
		OriginValue = m_PostDCTIReg.modePara.nTh0;
		m_PostDCTIReg.modePara.nTh0=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_TH1)
	{
		OriginValue = m_PostDCTIReg.modePara.nTh1;
		m_PostDCTIReg.modePara.nTh1=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_SLOPE0)
	{
		OriginValue = m_PostDCTIReg.modePara.nSlope0;
		m_PostDCTIReg.modePara.nSlope0=nValue;
	}
	if( nCtrlID==IDC_SCROLLBAR_SLOPE1)
	{
		OriginValue = m_PostDCTIReg.modePara.nSlope1;
		m_PostDCTIReg.modePara.nSlope1=nValue;
	}

	if(m_bRelated)
		Data_SetRelatedValue(nCtrlID,AfterValue-OriginValue);
}

void POSTDCTI::UI_ComputeRelatedAddr(int ScrollID)
{
	if(ScrollID==IDC_SCROLLBAR_GAIN0 || ScrollID==IDC_SCROLLBAR_GAIN1 || ScrollID==IDC_SCROLLBAR_TH0)
	{
		m_PostDCTIReg.modePara.nSlope0 = ComputeSlope(nP1-m_PostDCTIReg.modePara.nTh0,(m_PostDCTIReg.modePara.nGain_1-m_PostDCTIReg.modePara.nGain_0)<<6);
		Data_SetValueToDlgItem(IDC_SCROLLBAR_SLOPE0,FALSE);
		SetUIRelatedVar();
	}
	if(ScrollID==IDC_SCROLLBAR_GAIN2 || ScrollID==IDC_SCROLLBAR_GAIN1 || ScrollID==IDC_SCROLLBAR_TH1)
	{
		m_PostDCTIReg.modePara.nSlope1 = ComputeSlope(nP3-m_PostDCTIReg.modePara.nTh1,(m_PostDCTIReg.modePara.nGain_1-m_PostDCTIReg.modePara.nGain_2)<<6);
		Data_SetValueToDlgItem(IDC_SCROLLBAR_SLOPE1,FALSE);
		SetUIRelatedVar();
	}
	if(ScrollID==IDC_SCROLLBAR_SLOPE0)
	{
		nP1=ComputeX1FromSlope(m_PostDCTIReg.modePara.nSlope0,m_PostDCTIReg.modePara.nTh0,(m_PostDCTIReg.modePara.nGain_1-m_PostDCTIReg.modePara.nGain_0)<<6);
		SetUIRelatedVar();
	}
	if(ScrollID==IDC_SCROLLBAR_SLOPE1)
	{
		nP3=ComputeX1FromSlope(m_PostDCTIReg.modePara.nSlope1,m_PostDCTIReg.modePara.nTh1,(m_PostDCTIReg.modePara.nGain_1-m_PostDCTIReg.modePara.nGain_2)<<6);
		SetUIRelatedVar();
	}
}

void POSTDCTI::CheckSyncToHw(int nCtrlID,int bSetAll)
{
	if(m_bSyncWithTV)
		Data_SetValueToHW(nCtrlID,bSetAll);
}

void POSTDCTI::OnBtnApplyTo() 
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
				if (i == m_nPostDCTISrcIdxSel) continue;
				memcpy(&m_gPostDCTI[i],&m_gPostDCTI[m_nPostDCTISrcIdxSel],sizeof(POST_DCTI_DATA)*STRENGTH_INDEX_NUM);
				memcpy(&m_gPostDCTI2[i],&m_gPostDCTI2[m_nPostDCTISrcIdxSel],sizeof(POST_DCTI_DATA2));
			}
		}
		else
		{
			memcpy(&m_gPostDCTI[nIndex],&m_gPostDCTI[m_nPostDCTISrcIdxSel],sizeof(POST_DCTI_DATA)*STRENGTH_INDEX_NUM);
			memcpy(&m_gPostDCTI2[nIndex],&m_gPostDCTI2[m_nPostDCTISrcIdxSel],sizeof(POST_DCTI_DATA2));
		}
	}
	
}

void POSTDCTI::OnBtnReset() 
{
	SetTableValueToDefault(m_nPostDCTISrcIdxSel);
	SetVarFromTable();
	Data_SetValueToDlgItem(0xff,TRUE);

	SetUIRelatedVar();
	Draw();
	
	if(g_CFrmConnect->m_bTvConnect) CheckSyncToHw(0xff,TRUE);
}

void POSTDCTI::UpdateDataToUI()
{
	SetVarFromTable();
	Data_SetValueToDlgItem(0xff,TRUE);
	
	SetUIRelatedVar();
	Draw();
}

void POSTDCTI::ExportXml(xml_node tab_node, int tabidx)
{
	//post_dcti
	xml_node post_dcti = tab_node.append_child("mode");
	post_dcti.append_attribute("Name")="post_dcti";
	
	xml_node config= post_dcti.append_child("config");
	config.append_attribute("mode") = "all";
	
	xml_node post_dcti_en = config.append_child("param");
	post_dcti_en.append_attribute("Name") = "post_dcti_en";
	post_dcti_en.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI2[tabidx].bPostDCTI_en;
	
	xml_node postchromaFilter_en = config.append_child("param");
	postchromaFilter_en.append_attribute("Name") = "post_chroma_filter_en";
	postchromaFilter_en.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI2[tabidx].bPostChromaFilter_en;
	
	xml_node prechromaFilter_en = config.append_child("param");
	prechromaFilter_en.append_attribute("Name") = "pre_chroma_filter_en";
	prechromaFilter_en.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI2[tabidx].bPreChromaFilter_en;
	
	xml_node postchromaFilter_level = config.append_child("param");
	postchromaFilter_level.append_attribute("Name") = "post_chroma_filter_level";
	postchromaFilter_level.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI2[tabidx].nPostChromaFilterLevel;
	
	xml_node coef_0 = config.append_child("param");
	coef_0.append_attribute("Name") = "coef_0";
	coef_0.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI2[tabidx].nCoef_1;
	
	xml_node coef_1 = config.append_child("param");
	coef_1.append_attribute("Name") = "coef_1";
	coef_1.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI2[tabidx].nCoef_2;
	
	xml_node coef_2 = config.append_child("param");
	coef_2.append_attribute("Name") = "coef_2";
	coef_2.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI2[tabidx].nCoef_3;
	
	xml_node coef_3 = config.append_child("param");
	coef_3.append_attribute("Name") = "coef_3";
	coef_3.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI2[tabidx].nCoef_4;
	
	xml_node coef_4 = config.append_child("param");
	coef_4.append_attribute("Name") = "coef_4";
	coef_4.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI2[tabidx].nCoef_5;
	
	xml_node coef_5 = config.append_child("param");
	coef_5.append_attribute("Name") ="coef_5";
	coef_5.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI2[tabidx].nCoef_6;
	
	xml_node scale = config.append_child("param");
	scale.append_attribute("Name") = "scale";
	scale.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI2[tabidx].nScale;
	
	xml_node gain_tap = config.append_child("param");
	gain_tap.append_attribute("Name") = "gain_tap";
	gain_tap.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI2[tabidx].nGainTap;
	
	xml_node shoot_tap = config.append_child("param");
	shoot_tap.append_attribute("Name") = "shoot_tap";
	shoot_tap.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI2[tabidx].nShootTap;
	
	
	for(INT modeidx = 0; modeidx< 3; modeidx++)
	{
		config = post_dcti.append_child("config");
		config.append_attribute("mode") = strengthlist[modeidx].c_str();
		
		xml_node gain_0 = config.append_child("param");
		gain_0.append_attribute("Name") = "gain_0";
		gain_0.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI[tabidx][modeidx].nGain_0;
		
		xml_node gain_1 = config.append_child("param");
		gain_1.append_attribute("Name") = "gain_1";
		gain_1.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI[tabidx][modeidx].nGain_1;
		
		xml_node gain_2 = config.append_child("param");
		gain_2.append_attribute("Name") = "gain_2";
		gain_2.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI[tabidx][modeidx].nGain_2;
		
		xml_node th_0 = config.append_child("param");
		th_0.append_attribute("Name") = "th_0";
		th_0.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI[tabidx][modeidx].nTh0;
		
		xml_node th_1 = config.append_child("param");
		th_1.append_attribute("Name") = "th_1";
		th_1.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI[tabidx][modeidx].nTh1;
		
		xml_node slp_0 = config.append_child("param");
		slp_0.append_attribute("Name") = "slp_0";
		slp_0.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI[tabidx][modeidx].nSlope0;
		
		xml_node slp_1 = config.append_child("param");
		slp_1.append_attribute("Name") = "slp_1";
		slp_1.append_attribute("DecValue") = gPostDCTI->m_gPostDCTI[tabidx][modeidx].nSlope1;	
	}
}

void POSTDCTI::ImportXml(xml_node tab_node, int tabidx)
{
	//post_dcti
	xml_node post_dcti = tab_node.find_child_by_attribute("mode", "Name", "post_dcti");

	//config
	xml_node config = post_dcti.first_child();

	xml_node paramnode = config.first_child();
	gPostDCTI->m_gPostDCTI2[tabidx].bPostDCTI_en = atoi(paramnode.attribute("DecValue").value());//post_dcti_en

	paramnode = paramnode.next_sibling();
	gPostDCTI->m_gPostDCTI2[tabidx].bPostChromaFilter_en = atoi(paramnode.attribute("DecValue").value());//postchromaFilter_en

	paramnode = paramnode.next_sibling();
	gPostDCTI->m_gPostDCTI2[tabidx].bPreChromaFilter_en = atoi(paramnode.attribute("DecValue").value());//prechromaFilter_en

	paramnode = paramnode.next_sibling();
	gPostDCTI->m_gPostDCTI2[tabidx].nPostChromaFilterLevel = atoi(paramnode.attribute("DecValue").value());//postchromaFilter_level

	paramnode = paramnode.next_sibling();
	gPostDCTI->m_gPostDCTI2[tabidx].nCoef_1 = atoi(paramnode.attribute("DecValue").value());//coef_0

	paramnode = paramnode.next_sibling();
	gPostDCTI->m_gPostDCTI2[tabidx].nCoef_2 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	gPostDCTI->m_gPostDCTI2[tabidx].nCoef_3 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	gPostDCTI->m_gPostDCTI2[tabidx].nCoef_4 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	gPostDCTI->m_gPostDCTI2[tabidx].nCoef_5 = atoi(paramnode.attribute("DecValue").value());//coef_4

	paramnode = paramnode.next_sibling();
	gPostDCTI->m_gPostDCTI2[tabidx].nCoef_6 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	gPostDCTI->m_gPostDCTI2[tabidx].nScale = atoi(paramnode.attribute("DecValue").value());//scale
	
	paramnode = paramnode.next_sibling();
	gPostDCTI->m_gPostDCTI2[tabidx].nGainTap = atoi(paramnode.attribute("DecValue").value());//gain_tap
	
	paramnode = paramnode.next_sibling();
	gPostDCTI->m_gPostDCTI2[tabidx].nShootTap = atoi(paramnode.attribute("DecValue").value());//shoot_tap
	
	for(INT modeidx = 0; modeidx< 3; modeidx++)
	{
		config = config.next_sibling();

		paramnode = config.first_child();
		gPostDCTI->m_gPostDCTI[tabidx][modeidx].nGain_0 = atoi(paramnode.attribute("DecValue").value());//gain_0

		paramnode = paramnode.next_sibling();
		gPostDCTI->m_gPostDCTI[tabidx][modeidx].nGain_1 = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPostDCTI->m_gPostDCTI[tabidx][modeidx].nGain_2 = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPostDCTI->m_gPostDCTI[tabidx][modeidx].nTh0 = atoi(paramnode.attribute("DecValue").value());//th_0

		paramnode = paramnode.next_sibling();
		gPostDCTI->m_gPostDCTI[tabidx][modeidx].nTh1 = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPostDCTI->m_gPostDCTI[tabidx][modeidx].nSlope0 = atoi(paramnode.attribute("DecValue").value());//slp_0

		paramnode = paramnode.next_sibling();
		gPostDCTI->m_gPostDCTI[tabidx][modeidx].nSlope1 = atoi(paramnode.attribute("DecValue").value());
	}
}