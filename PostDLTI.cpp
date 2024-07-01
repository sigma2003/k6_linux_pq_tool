/*
*SPDX-FileContributor:  POSTDLTI implementation, modify the read/write register address and function.
*/

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "PostDLTI.h"
#include "SLRSharpnessDlg.h"
#include "SharpnessLib.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern int nSharpness_Strength;
extern POSTDLTI *gPostDLTI;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// POSTDLTI dialog


POSTDLTI::POSTDLTI(CWnd* pParent /*=NULL*/)
	: CDialog(POSTDLTI::IDD, pParent)
{
	gPostDLTI = (POSTDLTI *)this;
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
	m_nPostDLTISrcSel = MAP_SRC_DTV_SD;
	m_nPostDLTISrcIdxSel = m_bySrcIndex[m_nPostDLTISrcSel];
	
	//{{AFX_DATA_INIT(POSTDLTI)
	m_PostDLTIReg.para.nCoef_1 = 0;
	m_PostDLTIReg.para.nCoef_2 = 0;
	m_PostDLTIReg.para.nCoef_3 = 0;
	m_PostDLTIReg.para.nCoef_4 = 0;
	m_PostDLTIReg.para.nCoef_5 = 0;
	m_PostDLTIReg.para.nCoef_6 = 0;
	m_PostDLTIReg.para.nGainTap = 0;
	m_PostDLTIReg.modePara.nGain_0 = 0;
	m_PostDLTIReg.modePara.nGain_1 = 0;
	m_PostDLTIReg.modePara.nGain_2 = 0;
	m_PostDLTIReg.modePara.nNormalOvershoot = 0;
	m_PostDLTIReg.modePara.nNormalUndershoot = 0;
	m_PostDLTIReg.para.nScale = 0;
	m_PostDLTIReg.para.nShootTap = 0;
	m_PostDLTIReg.modePara.nSlope0 = 0;
	m_PostDLTIReg.modePara.nSlope1 = 0;
	m_PostDLTIReg.modePara.nTh0 = 0;
	m_PostDLTIReg.modePara.nTh1 = 0;
	m_PostDLTIReg.para.nDynamicClipUndershootfactor = 0;
	m_PostDLTIReg.para.nDynamicClipUndershoot = 0;
	m_PostDLTIReg.para.nDynamicClipOvershootfactor = 0;
	m_PostDLTIReg.para.nDynamicClipOvershoot = 0;
	m_PostDLTIReg.para.bDynamicClip_en = FALSE;
	m_PostDLTIReg.para.nDynamicClipMode = 0;
	m_bSyncWithTV = FALSE;
	m_bRelated = false;
	n_UserUpdate = FALSE;
	m_postDLTI_Sharpness = 1;
	//}}AFX_DATA_INIT


	//initial value
	for(i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
	{
		SetTableValueToDefault(i);
	}
}


void POSTDLTI::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(POSTDLTI)
	DDX_Text(pDX, IDC_EDIT_DLTI_GAIN_TAP, m_PostDLTIReg.para.nGainTap);
	DDX_Text(pDX, IDC_EDIT_DLTI_GAIN0, m_PostDLTIReg.modePara.nGain_0);
	DDX_Text(pDX, IDC_EDIT_DLTI_GAIN1, m_PostDLTIReg.modePara.nGain_1);
	DDX_Text(pDX, IDC_EDIT_DLTI_GAIN2, m_PostDLTIReg.modePara.nGain_2);
	DDX_Text(pDX, IDC_EDIT_DLTI_NORMAL_OVER_SHOOT, m_PostDLTIReg.modePara.nNormalOvershoot);
	DDX_Text(pDX, IDC_EDIT_DLTI_NORMAL_UNDER_SHOOT, m_PostDLTIReg.modePara.nNormalUndershoot);
	DDX_Text(pDX, IDC_EDIT_DLTI_SCALE, m_PostDLTIReg.para.nScale);
	DDX_Text(pDX, IDC_EDIT_DLTI_SHOOT_TAP, m_PostDLTIReg.para.nShootTap);
	DDX_Text(pDX, IDC_EDIT_DLTI_SLOPE0, m_PostDLTIReg.modePara.nSlope0);
	DDX_Text(pDX, IDC_EDIT_DLTI_SLOPE1, m_PostDLTIReg.modePara.nSlope1);
	DDX_Text(pDX, IDC_EDIT_DLTI_TH0, m_PostDLTIReg.modePara.nTh0);
	DDX_Text(pDX, IDC_EDIT_DLTI_TH1, m_PostDLTIReg.modePara.nTh1);
	DDX_Text(pDX, IDC_EDIT_DLTI_CLIPUNDERSHOOTFACTOR, m_PostDLTIReg.para.nDynamicClipUndershootfactor);
	DDX_Text(pDX, IDC_EDIT_DLTI_CLIPUNDERSHOOT, m_PostDLTIReg.para.nDynamicClipUndershoot);
	DDX_Text(pDX, IDC_EDIT_DLTI_CLIPOVERSHOOTFACTOR, m_PostDLTIReg.para.nDynamicClipOvershootfactor);
	DDX_Text(pDX, IDC_EDIT_DLTI_CLIPOVERSHOOT, m_PostDLTIReg.para.nDynamicClipOvershoot);
	DDX_Check(pDX, IDC_CHECK_DYNAMIC_CLIP_ENABLE, m_PostDLTIReg.para.bDynamicClip_en);
	DDX_Text(pDX, IDC_EDIT_CLIP_MODE, m_PostDLTIReg.para.nDynamicClipMode);
	DDX_Check(pDX, IDC_CHK_POSTDLTI_bsyncwithTV, m_bSyncWithTV);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(POSTDLTI, CDialog)
	//{{AFX_MSG_MAP(POSTDLTI)
	ON_WM_HSCROLL()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_BN_CLICKED(IDC_BUTTON_POSTDLTI_SetIndex, OnBUTTONPOSTDLTISetIndex)
	ON_BN_CLICKED(IDC_BTN_POSTDLTI_GETFROMTV, OnnBTNPOSTDLTIGetFromTv)
	ON_BN_CLICKED(IDC_BTN_POSTDLTI_WriteToTV, OnBTNPOSTDLTIWriteToTV)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO, OnBtnApplyTo)
	ON_BN_CLICKED(IDC_BTN_RESET, OnBtnReset)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// POSTDLTI message handlers

void POSTDLTI::SetScrollBarRange()
{
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CLIP_MODE))->SetScrollRange(0, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CLIP_OVSH))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CLIP_UDSH))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CLIP_OVSH_FAC))->SetScrollRange(0, 7, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CLIP_UDSH_FAC))->SetScrollRange(0, 7, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SCALE))->SetScrollRange(0, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_TAP))->SetScrollRange(0, 5, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SHOOT_TAP))->SetScrollRange(0, 5, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NOVSH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NUDSH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN2))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TH0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TH1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLOPE0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLOPE1))->SetScrollRange(0, 255, TRUE);
}

void POSTDLTI::SetTableValueToDefault(int TableIdx)
{
	gPostDLTI->m_PostDLTI2[TableIdx].bDynamicClip_en = 0;
	gPostDLTI->m_PostDLTI2[TableIdx].nDynamicClipMode = 0;
	gPostDLTI->m_PostDLTI2[TableIdx].nCoef_1 = 0;
	gPostDLTI->m_PostDLTI2[TableIdx].nCoef_2 = 0;
	gPostDLTI->m_PostDLTI2[TableIdx].nCoef_3 = 0;
	gPostDLTI->m_PostDLTI2[TableIdx].nCoef_4 = 0;
	gPostDLTI->m_PostDLTI2[TableIdx].nCoef_5 = 0;
	gPostDLTI->m_PostDLTI2[TableIdx].nCoef_6 = 0;
	gPostDLTI->m_PostDLTI2[TableIdx].nDynamicClipOvershoot = 0;
	gPostDLTI->m_PostDLTI2[TableIdx].nDynamicClipUndershoot = 0;
	gPostDLTI->m_PostDLTI2[TableIdx].nDynamicClipOvershootfactor = 0;
	gPostDLTI->m_PostDLTI2[TableIdx].nDynamicClipUndershootfactor = 0;
	gPostDLTI->m_PostDLTI2[TableIdx].nScale = 1;
	gPostDLTI->m_PostDLTI2[TableIdx].nGainTap = 5;
	gPostDLTI->m_PostDLTI2[TableIdx].nShootTap = 0;
	for(int j=0; j<STRENGTH_INDEX_NUM; j++)
	{
		gPostDLTI->m_PostDLTI[TableIdx][j].nGain_0 = 64;
		gPostDLTI->m_PostDLTI[TableIdx][j].nGain_1 = 128;
		gPostDLTI->m_PostDLTI[TableIdx][j].nGain_2 = 128;
		gPostDLTI->m_PostDLTI[TableIdx][j].nTh0 = 16;
		gPostDLTI->m_PostDLTI[TableIdx][j].nTh1 = 180;
		gPostDLTI->m_PostDLTI[TableIdx][j].nSlope0 = 100;
		gPostDLTI->m_PostDLTI[TableIdx][j].nSlope1 = 100;
		gPostDLTI->m_PostDLTI[TableIdx][j].nNormalOvershoot = 0;
		gPostDLTI->m_PostDLTI[TableIdx][j].nNormalUndershoot = 0;
	}
}

BOOL POSTDLTI::OnInitDialog() 
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_POSTDLTI_SrcSel);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_POSTDLTI_SRC_INDEX);

	CDialog::OnInitDialog();
	nSharpness_Strength=m_postDLTI_Sharpness;
	GetDlgItem(IDC_FRAME_POST_DLTI)->GetWindowRect(&m_rect_POSTDLTI);
	this->ScreenToClient(&m_rect_POSTDLTI);
	((CComboBox*)GetDlgItem(IDC_COMBO_POSTDLTI_STRENGTH))->SetCurSel(nSharpness_Strength);
	m_bMouseDown_POSTDLTI = FALSE;
	m_bKeyEnter=FALSE;
	//initialization of the scroll bars
	SetScrollBarRange();
	InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
	pComboSrcIndex->SetCurSel(m_nPostDLTISrcIdxSel);
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nPostDLTISrcSel);
	SetDlgItemInt(IDC_EDIT_POSTDLTI_index, m_bySrcIndex[m_nPostDLTISrcSel]);
	InitFromVIPTable(1);
	SetDLTIModeComboBox();
	((CButton*)GetDlgItem(IDC_CHECK_RELATED))->SetCheck(m_bRelated);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

static void SetCoefValue(int value1,int value2,int value3,int value4,int value5,int value6)
{
	gPostDLTI->m_PostDLTIReg.para.nCoef_1 = value1;
	gPostDLTI->m_PostDLTIReg.para.nCoef_2 = value2;
	gPostDLTI->m_PostDLTIReg.para.nCoef_3 = value3;
	gPostDLTI->m_PostDLTIReg.para.nCoef_4 = value4;
	gPostDLTI->m_PostDLTIReg.para.nCoef_5 = value5;
	gPostDLTI->m_PostDLTIReg.para.nCoef_6 = value6;

	gPostDLTI->m_PostDLTI2[gPostDLTI->m_nPostDLTISrcIdxSel].nCoef_1=value1;
	gPostDLTI->m_PostDLTI2[gPostDLTI->m_nPostDLTISrcIdxSel].nCoef_2=value2;
	gPostDLTI->m_PostDLTI2[gPostDLTI->m_nPostDLTISrcIdxSel].nCoef_3=value3;
	gPostDLTI->m_PostDLTI2[gPostDLTI->m_nPostDLTISrcIdxSel].nCoef_4=value4;
	gPostDLTI->m_PostDLTI2[gPostDLTI->m_nPostDLTISrcIdxSel].nCoef_5=value5;
	gPostDLTI->m_PostDLTI2[gPostDLTI->m_nPostDLTISrcIdxSel].nCoef_6=value6;
	
}

static void SetDLTICoefValue(CComboBox* ModeStart,CComboBox* ModeEND)
{
	int StartValue = ModeStart->GetCurSel();
	int EndValue = ModeEND->GetCurSel();
	tap13Value SetValue={0};
	
	SetValue = Get13FilterRegValue(StartValue,EndValue);
	SetCoefValue(SetValue.value1,SetValue.value2,SetValue.value3,SetValue.value4,SetValue.value5,SetValue.value6);
}

void POSTDLTI::SetDLTIModeComboBox()
{
	CComboBox* pComboDLTIModeStart = (CComboBox*)GetDlgItem(IDC_POST_DLTI_MODE_START);
	CComboBox* pComboDLTIModeEND = (CComboBox*)GetDlgItem(IDC_POST_DLTI_MODE_END);
	FilterMode mode;

	mode = Get13FilterMode(m_PostDLTIReg.para.nCoef_1,m_PostDLTIReg.para.nCoef_2,m_PostDLTIReg.para.nCoef_3,m_PostDLTIReg.para.nCoef_4,m_PostDLTIReg.para.nCoef_5,m_PostDLTIReg.para.nCoef_6);
	SetModeStartString(pComboDLTIModeStart);
	pComboDLTIModeStart->SetCurSel(mode.StartPos);
	SetModeEndString(pComboDLTIModeStart,pComboDLTIModeEND);
	pComboDLTIModeEND->SetCurSel(mode.EndPos);
	SetDLTICoefValue(pComboDLTIModeStart,pComboDLTIModeEND);

} 

static void SetVarFromTable()
{
	int Srcidx = gPostDLTI->m_nPostDLTISrcIdxSel;
	gPostDLTI->m_PostDLTIReg.para.nCoef_1= gPostDLTI->m_PostDLTI2[Srcidx].nCoef_1;
	gPostDLTI->m_PostDLTIReg.para.nCoef_2= gPostDLTI->m_PostDLTI2[Srcidx].nCoef_2;
	gPostDLTI->m_PostDLTIReg.para.nCoef_3= gPostDLTI->m_PostDLTI2[Srcidx].nCoef_3;
	gPostDLTI->m_PostDLTIReg.para.nCoef_4= gPostDLTI->m_PostDLTI2[Srcidx].nCoef_4;
	gPostDLTI->m_PostDLTIReg.para.nCoef_5= gPostDLTI->m_PostDLTI2[Srcidx].nCoef_5;
	gPostDLTI->m_PostDLTIReg.para.nCoef_6= gPostDLTI->m_PostDLTI2[Srcidx].nCoef_6;
	gPostDLTI->m_PostDLTIReg.para.bDynamicClip_en=gPostDLTI->m_PostDLTI2[Srcidx].bDynamicClip_en;
	//Dynamic Clip Mode
	gPostDLTI->m_PostDLTIReg.para.nDynamicClipMode=gPostDLTI->m_PostDLTI2[Srcidx].nDynamicClipMode;
	//Dynamic Clip OverShoot--IDC_EDIT_DLTI_CLIPOVERSHOOT, m_nOverShoot,IDC_SCROLLBAR_CLIP_OVSH
	gPostDLTI->m_PostDLTIReg.para.nDynamicClipOvershoot=gPostDLTI->m_PostDLTI2[Srcidx].nDynamicClipOvershoot;
	//Dynamic Clip Under Shoot---IDC_SCROLLBAR_CLIP_UDSH,m_nUnderShoot,IDC_EDIT_DLTI_CLIPUNDERSHOOT
	gPostDLTI->m_PostDLTIReg.para.nDynamicClipUndershoot=gPostDLTI->m_PostDLTI2[Srcidx].nDynamicClipUndershoot;
	//Dynamic Clip Overshoot Factor--IDC_SCROLLBAR_CLIP_OVSH_FAC,m_nOverShootFactor,IDC_EDIT_DLTI_CLIPOVERSHOOTFACTOR
	gPostDLTI->m_PostDLTIReg.para.nDynamicClipOvershootfactor=gPostDLTI->m_PostDLTI2[Srcidx].nDynamicClipOvershootfactor;
	//Dynamic Clip Undershoot factor--IDC_SCROLLBAR_CLIP_UDSH_FAC,m_nUnderShootFactor,IDC_EDIT_DLTI_CLIPUNDERSHOOTFACTOR
	gPostDLTI->m_PostDLTIReg.para.nDynamicClipUndershootfactor=gPostDLTI->m_PostDLTI2[Srcidx].nDynamicClipUndershootfactor;
	//Scale--IDC_SCROLLBAR_SCALE,m_nScale,IDC_EDIT_DLTI_SCALE
	gPostDLTI->m_PostDLTIReg.para.nScale=gPostDLTI->m_PostDLTI2[Srcidx].nScale;
	//Gain Tap--IDC_SCROLLBAR_GAIN_TAP,m_nGainTap,IDC_EDIT_DLTI_GAIN_TAP
	gPostDLTI->m_PostDLTIReg.para.nGainTap=gPostDLTI->m_PostDLTI2[Srcidx].nGainTap;
	//Shoot Tap--IDC_SCROLLBAR_SHOOT_TAP,m_ShootTap,IDC_EDIT_DLTI_SHOOT_TAP
	gPostDLTI->m_PostDLTIReg.para.nShootTap=gPostDLTI->m_PostDLTI2[Srcidx].nShootTap;
	
	gPostDLTI->m_PostDLTIReg.modePara.nGain_0	= gPostDLTI->m_PostDLTI[Srcidx][nSharpness_Strength].nGain_0;
	gPostDLTI->m_PostDLTIReg.modePara.nGain_1	= gPostDLTI->m_PostDLTI[Srcidx][nSharpness_Strength].nGain_1;
	gPostDLTI->m_PostDLTIReg.modePara.nGain_2	= gPostDLTI->m_PostDLTI[Srcidx][nSharpness_Strength].nGain_2;
	gPostDLTI->m_PostDLTIReg.modePara.nTh0		= gPostDLTI->m_PostDLTI[Srcidx][nSharpness_Strength].nTh0;
	gPostDLTI->m_PostDLTIReg.modePara.nTh1		= gPostDLTI->m_PostDLTI[Srcidx][nSharpness_Strength].nTh1;
	gPostDLTI->m_PostDLTIReg.modePara.nSlope0	= gPostDLTI->m_PostDLTI[Srcidx][nSharpness_Strength].nSlope0;
	gPostDLTI->m_PostDLTIReg.modePara.nSlope1	= gPostDLTI->m_PostDLTI[Srcidx][nSharpness_Strength].nSlope1;
	//Normal overshoot--IDC_SCROLLBAR_NOVSH,m_nNormalOverShoot,IDC_EDIT_DLTI_NORMAL_OVER_SHOOT
	gPostDLTI->m_PostDLTIReg.modePara.nNormalOvershoot=gPostDLTI->m_PostDLTI[Srcidx][nSharpness_Strength].nNormalOvershoot;
	//Normal under shoot--IDC_SCROLLBAR_NUDSH,m_nNormalUndershoot,IDC_EDIT_DLTI_NORMAL_UNDER_SHOOT
	gPostDLTI->m_PostDLTIReg.modePara.nNormalUndershoot=gPostDLTI->m_PostDLTI[Srcidx][nSharpness_Strength].nNormalUndershoot;

}

static void SetVarFromHw()
{
	int bRet = g_CFrmConnect->m_pfReadTuningModule(E_POSTDLTI, BSL_CMD_READ_TUNING_MODULE, &(gPostDLTI->m_PostDLTIReg), sizeof(POST_DLTI_REG));
	if (bRet != sizeof(POST_DLTI_REG))
	{
		AfxMessageBox("Read PostDLTI Parameter Failed!");
		return;
	}
	else 
	{
		AfxMessageBox("Read PostDLTI Parameter Successed");
	}
}

void POSTDLTI::SetUIRelatedVar()
{
	if(m_PostDLTIReg.modePara.nTh0<0) Data_SetScrollItemToVar(IDC_SCROLLBAR_TH0,0); 
	if(m_PostDLTIReg.modePara.nTh0>255) Data_SetScrollItemToVar(IDC_SCROLLBAR_TH0,255); 
	if(m_PostDLTIReg.modePara.nSlope0==0)                                                                         
		nP1=m_PostDLTIReg.modePara.nTh0;                                                                                 
	else                                                                                     
		nP1=(((m_PostDLTIReg.modePara.nGain_1-m_PostDLTIReg.modePara.nGain_0)<<6)/m_PostDLTIReg.modePara.nSlope0)+m_PostDLTIReg.modePara.nTh0;                                            
	if(nP1<m_PostDLTIReg.modePara.nTh0) nP1=m_PostDLTIReg.modePara.nTh0;if(nP1>255) nP1=255;

	if(m_PostDLTIReg.modePara.nTh1<nP1) Data_SetScrollItemToVar(IDC_SCROLLBAR_TH1,nP1);
	if(m_PostDLTIReg.modePara.nTh1>255) Data_SetScrollItemToVar(IDC_SCROLLBAR_TH1,255);
	if(m_PostDLTIReg.modePara.nSlope1==0)                                                                         
		nP3=m_PostDLTIReg.modePara.nTh1;                                                                                 
	else                                                                                     
	nP3=(((m_PostDLTIReg.modePara.nGain_1-m_PostDLTIReg.modePara.nGain_2)<<6)/m_PostDLTIReg.modePara.nSlope1)+m_PostDLTIReg.modePara.nTh1;                                            
	if(nP3<m_PostDLTIReg.modePara.nTh1) nP3=m_PostDLTIReg.modePara.nTh1;if(nP3>255) nP3=255;
	

	x[nSharpness_Strength][0]=m_PostDLTIReg.modePara.nTh0;
	y[nSharpness_Strength][0]=m_PostDLTIReg.modePara.nGain_0;
	x[nSharpness_Strength][1]=nP1;
	y[nSharpness_Strength][1]=m_PostDLTIReg.modePara.nGain_1;
	x[nSharpness_Strength][2]=m_PostDLTIReg.modePara.nTh1;
	y[nSharpness_Strength][2]=m_PostDLTIReg.modePara.nGain_1;
	x[nSharpness_Strength][3]=nP3;
	y[nSharpness_Strength][3]=m_PostDLTIReg.modePara.nGain_2;



	aPOSTDLTIx[0]=x[nSharpness_Strength][0];
	aPOSTDLTIy[0]=y[nSharpness_Strength][0];
	aPOSTDLTIx[1]=x[nSharpness_Strength][1];
	aPOSTDLTIy[1]=y[nSharpness_Strength][1];
	aPOSTDLTIx[2]=x[nSharpness_Strength][2];
	aPOSTDLTIy[2]=y[nSharpness_Strength][2];
	aPOSTDLTIx[3]=x[nSharpness_Strength][3];
	aPOSTDLTIy[3]=y[nSharpness_Strength][3];
	TRACE("aPOSTDLTIx[0]=%d nP0=%d",aPOSTDLTIx[0],m_PostDLTIReg.modePara.nTh0);
}

static void SetValuetoTableVar()
{
	int Srcidx = gPostDLTI->m_nPostDLTISrcIdxSel;
	gPostDLTI->m_PostDLTI[Srcidx][nSharpness_Strength].nGain_0=gPostDLTI->m_PostDLTIReg.modePara.nGain_0;
	gPostDLTI->m_PostDLTI[Srcidx][nSharpness_Strength].nGain_1=gPostDLTI->m_PostDLTIReg.modePara.nGain_1;
	gPostDLTI->m_PostDLTI[Srcidx][nSharpness_Strength].nGain_2=gPostDLTI->m_PostDLTIReg.modePara.nGain_2;
	gPostDLTI->m_PostDLTI[Srcidx][nSharpness_Strength].nTh0=gPostDLTI->m_PostDLTIReg.modePara.nTh0;
	gPostDLTI->m_PostDLTI[Srcidx][nSharpness_Strength].nTh1=gPostDLTI->m_PostDLTIReg.modePara.nTh1;
	gPostDLTI->m_PostDLTI[Srcidx][nSharpness_Strength].nSlope0=gPostDLTI->m_PostDLTIReg.modePara.nSlope0;
	gPostDLTI->m_PostDLTI[Srcidx][nSharpness_Strength].nSlope1=gPostDLTI->m_PostDLTIReg.modePara.nSlope1;
	gPostDLTI->m_PostDLTI[Srcidx][nSharpness_Strength].nNormalOvershoot=gPostDLTI->m_PostDLTIReg.modePara.nNormalOvershoot;
	gPostDLTI->m_PostDLTI[Srcidx][nSharpness_Strength].nNormalUndershoot=gPostDLTI->m_PostDLTIReg.modePara.nNormalUndershoot;

	gPostDLTI->m_PostDLTI2[Srcidx].bDynamicClip_en=gPostDLTI->m_PostDLTIReg.para.bDynamicClip_en;
	gPostDLTI->m_PostDLTI2[Srcidx].nDynamicClipMode=gPostDLTI->m_PostDLTIReg.para.nDynamicClipMode;
	gPostDLTI->m_PostDLTI2[Srcidx].nCoef_1=gPostDLTI->m_PostDLTIReg.para.nCoef_1;
	gPostDLTI->m_PostDLTI2[Srcidx].nCoef_2=gPostDLTI->m_PostDLTIReg.para.nCoef_2;
	gPostDLTI->m_PostDLTI2[Srcidx].nCoef_3=gPostDLTI->m_PostDLTIReg.para.nCoef_3;
	gPostDLTI->m_PostDLTI2[Srcidx].nCoef_4=gPostDLTI->m_PostDLTIReg.para.nCoef_4;
	gPostDLTI->m_PostDLTI2[Srcidx].nCoef_5=gPostDLTI->m_PostDLTIReg.para.nCoef_5;
	gPostDLTI->m_PostDLTI2[Srcidx].nCoef_6=gPostDLTI->m_PostDLTIReg.para.nCoef_6;
	gPostDLTI->m_PostDLTI2[Srcidx].nDynamicClipOvershoot=gPostDLTI->m_PostDLTIReg.para.nDynamicClipOvershoot;
	gPostDLTI->m_PostDLTI2[Srcidx].nDynamicClipUndershoot=gPostDLTI->m_PostDLTIReg.para.nDynamicClipUndershoot;
	gPostDLTI->m_PostDLTI2[Srcidx].nDynamicClipOvershootfactor=gPostDLTI->m_PostDLTIReg.para.nDynamicClipOvershootfactor;
	gPostDLTI->m_PostDLTI2[Srcidx].nDynamicClipUndershootfactor=gPostDLTI->m_PostDLTIReg.para.nDynamicClipUndershootfactor;
	gPostDLTI->m_PostDLTI2[Srcidx].nScale=gPostDLTI->m_PostDLTIReg.para.nScale;
	gPostDLTI->m_PostDLTI2[Srcidx].nGainTap=gPostDLTI->m_PostDLTIReg.para.nGainTap;
	gPostDLTI->m_PostDLTI2[Srcidx].nShootTap=gPostDLTI->m_PostDLTIReg.para.nShootTap;
}

void POSTDLTI::InitFromVIPTable(BOOL bFrom_VIP_Table)
{
	int j = m_nPostDLTISrcIdxSel;
	if(bFrom_VIP_Table)
	{ 
		SetVarFromTable();
	}
	else//from HW register
	{
		SetVarFromHw(); 
		SetValuetoTableVar();
	}
	
	SetDLTIModeComboBox();
	m_PostDLTIReg.modePara.nTh0=m_PostDLTIReg.modePara.nTh0;
	m_PostDLTIReg.modePara.nTh1=m_PostDLTIReg.modePara.nTh1;
	SetUIRelatedVar();
	Data_SetValueToDlgItem(0xff,TRUE);

}

BOOL POSTDLTI::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	int j = m_nPostDLTISrcIdxSel;
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_POSTDLTI_SRC_INDEX);

	switch (wNotify)
	{	
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_POSTDLTI_SRC_INDEX)
		{
			int nSel = pComboSrcIndex->GetCurSel();
			if (m_nPostDLTISrcIdxSel == nSel) break;
			m_nPostDLTISrcIdxSel = nSel;
			InitFromVIPTable(1);
			CMemDCEx MemDC_IDC_FRAME_POST_DLTI(GetDlgItem(IDC_FRAME_POST_DLTI));
			DrawBG(MemDC_IDC_FRAME_POST_DLTI);
			DrawFG(MemDC_IDC_FRAME_POST_DLTI);
		}
		else if (nCtrlID == IDC_COMBO_POSTDLTI_SrcSel)
		{
			m_nPostDLTISrcSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			SetDlgItemInt(IDC_EDIT_POSTDLTI_index, m_bySrcIndex[m_nPostDLTISrcSel]);
		
			
			
			InitFromVIPTable(1);
			CMemDCEx MemDC_IDC_FRAME_POST_DLTI(GetDlgItem(IDC_FRAME_POST_DLTI));
			DrawBG(MemDC_IDC_FRAME_POST_DLTI);
			DrawFG(MemDC_IDC_FRAME_POST_DLTI);
		
		}
		else if (nCtrlID == IDC_COMBO_POSTDLTI_STRENGTH)
		{
			int nSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			if (nSharpness_Strength == nSel) break;
			nSharpness_Strength = nSel;
			m_postDLTI_Sharpness = nSel;
			//sprintf_s(szText,"nPreDCTIStrength=%d\n",nPreDCTI_Strength);
			int i, j = m_nPostDLTISrcIdxSel;
			for(i=0;i<4;i++)
			{
				aPOSTDLTIx[i]=x[nSharpness_Strength][i];
				aPOSTDLTIy[i]=y[nSharpness_Strength][i];
			}
			//-----------------------------------------------------------
			m_PostDLTIReg.modePara.nTh0=x[nSharpness_Strength][0];
			m_PostDLTIReg.modePara.nGain_0=y[nSharpness_Strength][0];
			nP1=x[nSharpness_Strength][1];
			m_PostDLTIReg.modePara.nGain_1=y[nSharpness_Strength][1];
			m_PostDLTIReg.modePara.nTh1=x[nSharpness_Strength][2];
			m_PostDLTIReg.modePara.nGain_1=y[nSharpness_Strength][2];
			nP3=x[nSharpness_Strength][3];
			m_PostDLTIReg.modePara.nGain_2=y[nSharpness_Strength][3];
			m_PostDLTIReg.modePara.nSlope0 = gPostDLTI->m_PostDLTI[j][nSharpness_Strength].nSlope0;
			m_PostDLTIReg.modePara.nSlope1 = gPostDLTI->m_PostDLTI[j][nSharpness_Strength].nSlope1;
			m_PostDLTIReg.modePara.nNormalOvershoot=gPostDLTI->m_PostDLTI[j][nSharpness_Strength].nNormalOvershoot;
			m_PostDLTIReg.modePara.nNormalUndershoot=gPostDLTI->m_PostDLTI[j][nSharpness_Strength].nNormalUndershoot;

			m_PostDLTIReg.para.nDynamicClipMode=gPostDLTI->m_PostDLTI2[j].nDynamicClipMode;
			m_PostDLTIReg.para.nDynamicClipOvershoot=gPostDLTI->m_PostDLTI2[j].nDynamicClipOvershoot;
			m_PostDLTIReg.para.nDynamicClipUndershoot=gPostDLTI->m_PostDLTI2[j].nDynamicClipUndershoot;
			m_PostDLTIReg.para.nDynamicClipOvershootfactor=gPostDLTI->m_PostDLTI2[j].nDynamicClipOvershootfactor;
			m_PostDLTIReg.para.nDynamicClipUndershootfactor=gPostDLTI->m_PostDLTI2[j].nDynamicClipUndershootfactor;
			m_PostDLTIReg.para.nScale=gPostDLTI->m_PostDLTI2[j].nScale;
			m_PostDLTIReg.para.nGainTap=gPostDLTI->m_PostDLTI2[j].nGainTap;
			m_PostDLTIReg.para.nShootTap=gPostDLTI->m_PostDLTI2[j].nShootTap;

		
			Data_SetValueToDlgItem(0xff,TRUE);
			CheckSyncToHw(nCtrlID,TRUE);
			//=====================================================
			CMemDCEx MemDC_IDC_FRAME_POST_DLTI(GetDlgItem(IDC_FRAME_POST_DLTI));
			DrawBG(MemDC_IDC_FRAME_POST_DLTI);
			DrawFG(MemDC_IDC_FRAME_POST_DLTI);
		}
		else if(nCtrlID == IDC_POST_DLTI_MODE_START)
		{
			CComboBox* pComboDCTIModeStart = (CComboBox*)GetDlgItem(IDC_POST_DLTI_MODE_START);
			CComboBox* pComboDCTIModeEND = (CComboBox*)GetDlgItem(IDC_POST_DLTI_MODE_END);
			SetModeEndString(pComboDCTIModeStart,pComboDCTIModeEND);
			SetDLTICoefValue(pComboDCTIModeStart,pComboDCTIModeEND);
			if(m_bSyncWithTV)
			{
				Data_SetValueToHW(0xff,TRUE);
			}
		}
		else if(nCtrlID == IDC_POST_DLTI_MODE_END)
		{
			CComboBox* pComboDCTIModeStart = (CComboBox*)GetDlgItem(IDC_POST_DLTI_MODE_START);
			CComboBox* pComboDCTIModeEND = (CComboBox*)GetDlgItem(IDC_POST_DLTI_MODE_END);
			SetDLTICoefValue(pComboDCTIModeStart,pComboDCTIModeEND);
			if(m_bSyncWithTV)
			{
				Data_SetValueToHW(0xff,TRUE);
			}
		}
		break;
	case BN_CLICKED:
		if(nCtrlID == IDC_CHECK_DYNAMIC_CLIP_ENABLE)
		{
			m_PostDLTIReg.para.bDynamicClip_en=((CButton*)GetDlgItem(IDC_CHECK_DYNAMIC_CLIP_ENABLE))->GetCheck();
			gPostDLTI->m_PostDLTI2[j].bDynamicClip_en=m_PostDLTIReg.para.bDynamicClip_en;
			if(g_CFrmConnect->m_bTvConnect && m_bSyncWithTV)
				g_CFrmConnect->WriteRegByAddr(slr_dlti_dclip_en_post,(g_CFrmConnect->ReadRegByAddr(slr_dlti_dclip_en_post)&0xfffffffe)+m_PostDLTIReg.para.bDynamicClip_en);
		}
		else if(nCtrlID == IDC_CHK_POSTDLTI_bsyncwithTV)
		{
			m_bSyncWithTV=((CButton*)GetDlgItem(IDC_CHK_POSTDLTI_bsyncwithTV))->GetCheck();

			if(g_CFrmConnect->m_bTvConnect && m_bSyncWithTV)
			{
				OnBTNPOSTDLTIWriteToTV();
			}
		}
		else if(nCtrlID==IDC_CHECK_RELATED)
		{
			m_bRelated = ((CButton*)GetDlgItem(IDC_CHECK_RELATED))->GetCheck();
		}
		break;
	case CBN_DROPDOWN:
		if (nCtrlID == IDC_COMBO_POSTDLTI_SRC_INDEX)
		{
			InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, TRUE);
			pComboSrcIndex->SetCurSel(m_nPostDLTISrcIdxSel);
			AutoSetComboWidth(pComboSrcIndex, this);
		}
		break;
	case CBN_CLOSEUP:
		if (nCtrlID == IDC_COMBO_POSTDLTI_SRC_INDEX)
		{
			int nIndex = pComboSrcIndex->GetCurSel();
			InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
			pComboSrcIndex->SetCurSel(nIndex);
		}
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}


int POSTDLTI::CheckReDraw(int CtrlID)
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

void POSTDLTI::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int iPos = pScrollBar->GetScrollPos();
	int iID = pScrollBar->GetDlgCtrlID();
	int j = m_nPostDLTISrcIdxSel;

	switch(nSBCode)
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
		Data_SetScrollItemToVar(iID,((CScrollBar*)GetDlgItem(iID))->GetScrollPos());
		Data_SetValueToDlgItem(iID,FALSE);
		CheckSyncToHw(iID,FALSE);
		SetValuetoTableVar();
		
		if(CheckReDraw(iID))
		{
			UI_ComputeRelatedAddr(iID);
			Draw();
		}
	}
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void POSTDLTI::UpdateHW()                                                                                             
{
	int j = m_nPostDLTISrcIdxSel;

	if(m_bMouseDown_POSTDLTI)
	{
		CheckSyncToHw(0xff,TRUE);
	}                                                                                                                                                                                                                                                  
	                                                                                                                                                                                                                                                   
	if(m_bKeyEnter)                                                                                                                                                                                                                                    
	{                                                                                                                                                                                                                                                  
		//1.Update Gain/th/slope..
		Data_SetDlgItemValueToVar(0xff,TRUE);
		CheckSyncToHw(0xff,TRUE);                                                                                                                                                    
		m_bKeyEnter=false;
	}

	Data_SetValueToDlgItem(0xff,TRUE);
}
void POSTDLTI::ComputeXY()
{

	Data_SetScrollItemToVar(IDC_SCROLLBAR_TH0,x[nSharpness_Strength][0]);
	Data_SetScrollItemToVar(IDC_SCROLLBAR_GAIN0,y[nSharpness_Strength][0]);
	nP1=x[nSharpness_Strength][1];//aPREDCTIx[1];
	Data_SetScrollItemToVar(IDC_SCROLLBAR_GAIN1,y[nSharpness_Strength][1]);
	Data_SetScrollItemToVar(IDC_SCROLLBAR_TH1,x[nSharpness_Strength][2]);
	nP3=x[nSharpness_Strength][3];//aPREDCTIx[3];
	Data_SetScrollItemToVar(IDC_SCROLLBAR_GAIN2,y[nSharpness_Strength][3]);
	
	if(m_PostDLTIReg.modePara.nTh0<0) Data_SetScrollItemToVar(IDC_SCROLLBAR_TH0,0);
	if(nP1<m_PostDLTIReg.modePara.nTh0) nP1=m_PostDLTIReg.modePara.nTh0;
	if(m_PostDLTIReg.modePara.nTh1<nP1) Data_SetScrollItemToVar(IDC_SCROLLBAR_TH1,nP1);
	if(nP3<m_PostDLTIReg.modePara.nTh1) nP3=m_PostDLTIReg.modePara.nTh1;
	if(nP3>255) nP3=255;
	
	if(m_PostDLTIReg.modePara.nGain_0>=m_PostDLTIReg.modePara.nGain_1) Data_SetScrollItemToVar(IDC_SCROLLBAR_GAIN0,m_PostDLTIReg.modePara.nGain_1);
	if(m_PostDLTIReg.modePara.nGain_2>=m_PostDLTIReg.modePara.nGain_1) Data_SetScrollItemToVar(IDC_SCROLLBAR_GAIN2,m_PostDLTIReg.modePara.nGain_1);
	
	if(nP1==m_PostDLTIReg.modePara.nTh0)
		Data_SetScrollItemToVar(IDC_SCROLLBAR_SLOPE0,0);
	else
		Data_SetScrollItemToVar(IDC_SCROLLBAR_SLOPE0,((m_PostDLTIReg.modePara.nGain_1-m_PostDLTIReg.modePara.nGain_0)<<6)/(nP1-m_PostDLTIReg.modePara.nTh0));
	
	if(m_PostDLTIReg.modePara.nTh1==nP3)
		Data_SetScrollItemToVar(IDC_SCROLLBAR_SLOPE1,0);
	else
		Data_SetScrollItemToVar(IDC_SCROLLBAR_SLOPE1,((m_PostDLTIReg.modePara.nGain_1-m_PostDLTIReg.modePara.nGain_2)<<6)/(nP3-m_PostDLTIReg.modePara.nTh1));


	x[nSharpness_Strength][0]=m_PostDLTIReg.modePara.nTh0;
	y[nSharpness_Strength][0]=m_PostDLTIReg.modePara.nGain_0;
	x[nSharpness_Strength][1]=nP1;
	y[nSharpness_Strength][1]=m_PostDLTIReg.modePara.nGain_1;
	x[nSharpness_Strength][2]=m_PostDLTIReg.modePara.nTh1;
	y[nSharpness_Strength][2]=m_PostDLTIReg.modePara.nGain_1;
	x[nSharpness_Strength][3]=nP3;
	y[nSharpness_Strength][3]=m_PostDLTIReg.modePara.nGain_2;



	aPOSTDLTIx[0]=x[nSharpness_Strength][0];
	aPOSTDLTIy[0]=y[nSharpness_Strength][0];
	aPOSTDLTIx[1]=x[nSharpness_Strength][1];
	aPOSTDLTIy[1]=y[nSharpness_Strength][1];
	aPOSTDLTIx[2]=x[nSharpness_Strength][2];
	aPOSTDLTIy[2]=y[nSharpness_Strength][2];
	aPOSTDLTIx[3]=x[nSharpness_Strength][3];
	aPOSTDLTIy[3]=y[nSharpness_Strength][3];
	
	//Data_SetValueToDlgItem(0xff,TRUE);	
}                                 
void POSTDLTI::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	Draw();
	
	// TODO: Add your message handler code here
	
	// Do not call CDialog::OnPaint() for painting messages
}
void POSTDLTI::MovePoint(CPoint point)
{
	
	CCalcDCValue calcDC(GetDlgItem(IDC_FRAME_POST_DLTI));
	calcDC.SetCoord(-20, -20, 280, 280);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	
	
	if (m_bMouseDown_POSTDLTI)
	{
		
		TRACE("\n..3......dpoint.x=%f,dpoint.y=%f\n",dpoint.x,dpoint.y);
		x[nSharpness_Strength][m_nPtSel]= max(0, min(ROUND(dpoint.x), 255));
		y[nSharpness_Strength][m_nPtSel] = max(0, min(ROUND(dpoint.y), 255));
		aPOSTDLTIx[m_nPtSel] = max(0, min(ROUND(dpoint.x), 255));
		aPOSTDLTIy[m_nPtSel] = max(0, min(ROUND(dpoint.y), 255));
		ComputeXY();
		SetValuetoTableVar();
		Data_SetValueToDlgItem(0xff,TRUE);
		//TRACE("aPREDCTIy[%d]=%d.,dpoint.y=%d....2\n",m_nPtSel,aPOSTDCTIy[m_nPtSel],dpoint.y);
		CMemDCEx MemDC_IDC_FRAME_POST_DLTI(GetDlgItem(IDC_FRAME_POST_DLTI));
		DrawBG(MemDC_IDC_FRAME_POST_DLTI);
		DrawFG(MemDC_IDC_FRAME_POST_DLTI);
	}
}
void POSTDLTI::OnMouseMove(UINT nFlags, CPoint point) 
{
	n_UserUpdate = TRUE;
	if (m_rect_POSTDLTI.PtInRect(point))
		MovePoint(point);	
	
	n_UserUpdate = FALSE;
	CDialog::OnMouseMove(nFlags, point);
}

void POSTDLTI::SelectPt_POSTDLTI(CPoint point)
{

	CCalcDCValue calcDC(GetDlgItem(IDC_FRAME_POST_DLTI));
	calcDC.SetCoord(-20, -20, 280, 280);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	int dTolerance = 10;
	int i;
	
	for (i = 0; i < 4; i++)
	{
		if (abs(aPOSTDLTIx[i]-dpoint.x)<dTolerance && abs(aPOSTDLTIy[i]-dpoint.y)<dTolerance)
		{
			m_nPtSel = i;
			m_bMouseDown_POSTDLTI = TRUE;
			break;
		}
	}
	
}



void POSTDLTI::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rect_POSTDLTI.PtInRect(point))
		SelectPt_POSTDLTI(point);
	
	CDialog::OnLButtonDown(nFlags, point);
}

void POSTDLTI::OnLButtonUp(UINT nFlags, CPoint point) 
{
	UpdateHW();
	m_bMouseDown_POSTDLTI = FALSE;	
	CDialog::OnLButtonUp(nFlags, point);
}

BOOL POSTDLTI::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->wParam==VK_RETURN)
	{
	m_bKeyEnter=TRUE;
	UpdateHW();
	SetValuetoTableVar();
	return true;
	}	
	
	return CDialog::PreTranslateMessage(pMsg);
}

void POSTDLTI::DrawFG(CMemDCEx &MemDC_IDC_FRAME_POST_DLTI)
{
	int i,j;
	//-----------------------------------------------------
	{
	for(i=0;i<3;i++)
	{
	int mG0,mG1,mG2,mP0,mP1,mP2,mP3,mS0,mS1;
	j = m_nPostDLTISrcIdxSel;
	mG0=gPostDLTI->m_PostDLTI[j][i].nGain_0;
	mG1=gPostDLTI->m_PostDLTI[j][i].nGain_1;
	mG2=gPostDLTI->m_PostDLTI[j][i].nGain_2;
	mP0=gPostDLTI->m_PostDLTI[j][i].nTh0;
	mP2=gPostDLTI->m_PostDLTI[j][i].nTh1;
	mS0=gPostDLTI->m_PostDLTI[j][i].nSlope0;
	mS1=gPostDLTI->m_PostDLTI[j][i].nSlope1;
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
	}
	//---------------------------------------------------------
	
	for(j=0;j<3;j++)
	for(i=0;i<4;i++)
	{
	
	if(i<3)
	MemDC_IDC_FRAME_POST_DLTI.DrawValueColorLine(x[j][i],y[j][i],x[j][i+1], y[j][i+1], PS_DOT, 1, c[j]);
	switch(i)
	{
	case 0:
		MemDC_IDC_FRAME_POST_DLTI.DrawValueColorLine(0, y[j][i], x[j][i], y[j][i], PS_DOT, 1, c[j]);//어퐑-c_gain_0	
		break;
	case 1:
		break;	
	case 2:
		break;
	case 3:
		MemDC_IDC_FRAME_POST_DLTI.DrawValueColorLine(x[j][i], y[j][i], 255, y[j][i], PS_DOT, 1, c[j]);//어퐑-c_gain_2 (x3,y3)-(255,y3)
		break;
	}
	}
	for(i=0;i<4;i++)
	{
	
	MemDC_IDC_FRAME_POST_DLTI.EllipseValueEx(aPOSTDLTIx[i], aPOSTDLTIy[i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);
	MemDC_IDC_FRAME_POST_DLTI.DrawValueColorLine(0, aPOSTDLTIy[i], 255, aPOSTDLTIy[i], PS_DOT, 1, RGB(96,96,96));	
	sprintf(szText, "%3d",aPOSTDLTIy[i]);
	rectText.SetRect(MemDC_IDC_FRAME_POST_DLTI.ValueToPoint(-10, aPOSTDLTIy[i]-16), MemDC_IDC_FRAME_POST_DLTI.ValueToPoint(10, aPOSTDLTIy[i]+16));
	MemDC_IDC_FRAME_POST_DLTI.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(0,255,0));
	MemDC_IDC_FRAME_POST_DLTI.DrawValueColorLine(aPOSTDLTIx[i], 0, aPOSTDLTIx[i], aPOSTDLTIy[i], PS_DOT, 1, RGB(96,96,96));//a?줗ge?uc_th0	(x0,0)-(x0,y0)
	if(i<3)
	MemDC_IDC_FRAME_POST_DLTI.DrawValueColorLine(aPOSTDLTIx[i], aPOSTDLTIy[i], aPOSTDLTIx[i+1], aPOSTDLTIy[i+1], PS_SOLID, 2, c[nSharpness_Strength]);//!O!N?uc_slope0	
    //}
	switch(i)
	{
	case 0:
		MemDC_IDC_FRAME_POST_DLTI.DrawValueColorLine(0, aPOSTDLTIy[i], aPOSTDLTIx[i], aPOSTDLTIy[i], PS_SOLID, 2, c[nSharpness_Strength]);//?i?u-c_gain_0	
		break;
	case 1:
	case 2:
		break;
	case 3:
		//sprintf(szText, "nTh_diff1");
		MemDC_IDC_FRAME_POST_DLTI.DrawValueColorLine(aPOSTDLTIx[i], aPOSTDLTIy[i], 255, aPOSTDLTIy[i], PS_SOLID, 2, c[nSharpness_Strength]);//?i?u-c_gain_2 (x3,y3)-(255,y3)
		break;
	}
		sprintf(szText,"%d",aPOSTDLTIx[i]);
		rectText.SetRect(MemDC_IDC_FRAME_POST_DLTI.ValueToPoint(aPOSTDLTIx[i]-5, -20), MemDC_IDC_FRAME_POST_DLTI.ValueToPoint(aPOSTDLTIx[i]+20, 10));
		MemDC_IDC_FRAME_POST_DLTI.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, c[nSharpness_Strength]);
	}
	
}
void POSTDLTI::DrawBG(CMemDCEx &MemDC_IDC_FRAME_POST_DLTI)
{
	MemDC_IDC_FRAME_POST_DLTI.SetBkMode(TRANSPARENT);
	MemDC_IDC_FRAME_POST_DLTI.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC_IDC_FRAME_POST_DLTI.SetCoord(-20, -20, 280, 280);
	MemDC_IDC_FRAME_POST_DLTI.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	MemDC_IDC_FRAME_POST_DLTI.DrawValueColorLine(0, 0, 280, 0, PS_SOLID, 2, RGB(96,96,96));//x
	MemDC_IDC_FRAME_POST_DLTI.DrawValueColorLine(0, 0, 0, 280, PS_SOLID, 2, RGB(96,96,96));//y
	MemDC_IDC_FRAME_POST_DLTI.DrawValueColorLine(255, 0, 255, 2, PS_SOLID, 4, RGB(96,96,96));//x
	MemDC_IDC_FRAME_POST_DLTI.DrawValueColorLine(0, 255, 2, 255, PS_SOLID, 2, RGB(96,96,96));//y
	sprintf(szText, "%d", 255);
	rectText.SetRect(MemDC_IDC_FRAME_POST_DLTI.ValueToPoint(250, -20), MemDC_IDC_FRAME_POST_DLTI.ValueToPoint(260, 10));
	MemDC_IDC_FRAME_POST_DLTI.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
	sprintf(szText, "%d", 255);
	rectText.SetRect(MemDC_IDC_FRAME_POST_DLTI.ValueToPoint(-10, 255-16), MemDC_IDC_FRAME_POST_DLTI.ValueToPoint(10, 255+16));
	MemDC_IDC_FRAME_POST_DLTI.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));

}

void POSTDLTI::OnBUTTONPOSTDLTISetIndex() 
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_POSTDLTI_SrcSel);
	int nIndex = GetDlgItemInt(IDC_EDIT_POSTDLTI_index);

	if (nIndex >= MAP_SRCINDEX_MAX_NUM)
	{
		AfxMessageBox("we only have 0~7 tables!! retry again.");
		return;
	}
	m_bySrcIndex[m_nPostDLTISrcSel] = nIndex;
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nPostDLTISrcSel);
}


void POSTDLTI::OnnBTNPOSTDLTIGetFromTv() 
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please Connect TV first!!", MB_ICONERROR);
		return;
	}
	else
	{
		InitFromVIPTable(FALSE);
		SetDLTIModeComboBox();
	}

	Draw();
}

void POSTDLTI::OnBTNPOSTDLTIWriteToTV() 
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please Connect TV first!!", MB_ICONERROR);
		return;
	}
	
	Data_SetValueToDlgItem(0xff,TRUE);
	Data_SetValueToHW(0xff,TRUE);  
	//Save data.Gain/Th/Slope
	SetValuetoTableVar();
	Draw();	
}

void POSTDLTI::Draw()
{
	CMemDCEx MemDC_IDC_FRAME_POST_DLTI(GetDlgItem(IDC_FRAME_POST_DLTI));
	DrawBG(MemDC_IDC_FRAME_POST_DLTI);
	DrawFG(MemDC_IDC_FRAME_POST_DLTI);	
}


void POSTDLTI::Data_SetValueToHW(int nCtrlID,int bSetAll)
{
	if (!g_CFrmConnect->m_bTvConnect) 
	{
		ShowMessageBox("Please Connect TV first!!"); 
		return;
	}
	int bRet = g_CFrmConnect->m_pfWriteTuningModule(E_POSTDLTI, BSL_CMD_WRITE_TUNING_MODULE, &m_PostDLTIReg, sizeof(POST_DLTI_REG));
	if (!bRet)
	{
		AfxMessageBox("Write PostDLTI Parameter Failed!");
		return;
	}
	else 
	{
		AfxMessageBox("Write PostDLTI Parameter Successed");
	}
}

void POSTDLTI::Data_SetValueToDlgItem(int nCtrlID,int bSetAll)
{
	if(nCtrlID==IDC_SCROLLBAR_GAIN0 || nCtrlID==IDC_EDIT_DLTI_GAIN0 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_GAIN0,m_PostDLTIReg.modePara.nGain_0);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN0))->SetScrollPos(m_PostDLTIReg.modePara.nGain_0);
	}
	if(nCtrlID==IDC_SCROLLBAR_GAIN1 || nCtrlID==IDC_EDIT_DLTI_GAIN1 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_GAIN1,m_PostDLTIReg.modePara.nGain_1); 
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN1))->SetScrollPos(m_PostDLTIReg.modePara.nGain_1);
	}
	if(nCtrlID==IDC_SCROLLBAR_GAIN2 || nCtrlID==IDC_EDIT_DLTI_GAIN2 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_GAIN2,m_PostDLTIReg.modePara.nGain_2);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN2))->SetScrollPos(m_PostDLTIReg.modePara.nGain_2);
	}
	if(nCtrlID==IDC_SCROLLBAR_TH0 || nCtrlID==IDC_EDIT_DLTI_TH0 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_TH0,m_PostDLTIReg.modePara.nTh0);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TH0))->SetScrollPos(m_PostDLTIReg.modePara.nTh0);
	}
	if(nCtrlID==IDC_SCROLLBAR_TH1 || nCtrlID==IDC_EDIT_DLTI_TH1 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_TH1,m_PostDLTIReg.modePara.nTh1);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TH1))->SetScrollPos(m_PostDLTIReg.modePara.nTh1);
	}
	if(nCtrlID==IDC_SCROLLBAR_SLOPE0 || nCtrlID==IDC_EDIT_DLTI_SLOPE0 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_SLOPE0,m_PostDLTIReg.modePara.nSlope0);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLOPE0))->SetScrollPos(m_PostDLTIReg.modePara.nSlope0);
	}
	if(nCtrlID==IDC_SCROLLBAR_SLOPE1 || nCtrlID==IDC_EDIT_DLTI_SLOPE1 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_SLOPE1,m_PostDLTIReg.modePara.nSlope1); 
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SLOPE1))->SetScrollPos(m_PostDLTIReg.modePara.nSlope1);
	}
	if(nCtrlID==IDC_SCROLLBAR_SCALE || nCtrlID==IDC_EDIT_DLTI_SCALE || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_SCALE ,m_PostDLTIReg.para.nScale);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SCALE))->SetScrollPos(m_PostDLTIReg.para.nScale);
	}
	if(nCtrlID==IDC_SCROLLBAR_GAIN_TAP || nCtrlID==IDC_EDIT_DLTI_GAIN_TAP || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_GAIN_TAP,m_PostDLTIReg.para.nGainTap);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GAIN_TAP))->SetScrollPos(m_PostDLTIReg.para.nGainTap);
	}
	if(nCtrlID==IDC_SCROLLBAR_SHOOT_TAP || nCtrlID==IDC_EDIT_DLTI_SHOOT_TAP || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_SHOOT_TAP ,m_PostDLTIReg.para.nShootTap);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SHOOT_TAP))->SetScrollPos(m_PostDLTIReg.para.nShootTap);
	}
	if(nCtrlID==IDC_SCROLLBAR_NOVSH || nCtrlID==IDC_EDIT_DLTI_NORMAL_OVER_SHOOT || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_NORMAL_OVER_SHOOT,m_PostDLTIReg.modePara.nNormalOvershoot);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NOVSH))->SetScrollPos(m_PostDLTIReg.modePara.nNormalOvershoot);
	}
	if(nCtrlID==IDC_SCROLLBAR_NUDSH || nCtrlID==IDC_EDIT_DLTI_NORMAL_UNDER_SHOOT || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_NORMAL_UNDER_SHOOT ,m_PostDLTIReg.modePara.nNormalUndershoot);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NUDSH))->SetScrollPos(m_PostDLTIReg.modePara.nNormalUndershoot);
	}
	if(nCtrlID==IDC_SCROLLBAR_CLIP_MODE || nCtrlID==IDC_EDIT_CLIP_MODE || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_CLIP_MODE,m_PostDLTIReg.para.nDynamicClipMode);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CLIP_MODE))->SetScrollPos(m_PostDLTIReg.para.nDynamicClipMode);
	}
	if(nCtrlID==IDC_SCROLLBAR_CLIP_OVSH || nCtrlID==IDC_EDIT_DLTI_CLIPOVERSHOOT || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_CLIPOVERSHOOT,m_PostDLTIReg.para.nDynamicClipOvershoot);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CLIP_OVSH))->SetScrollPos(m_PostDLTIReg.para.nDynamicClipOvershoot);
	}
	if(nCtrlID==IDC_SCROLLBAR_CLIP_UDSH || nCtrlID==IDC_EDIT_DLTI_CLIPUNDERSHOOT || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_CLIPUNDERSHOOT,m_PostDLTIReg.para.nDynamicClipUndershoot);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CLIP_UDSH))->SetScrollPos(m_PostDLTIReg.para.nDynamicClipUndershoot);
	}
	if(nCtrlID==IDC_SCROLLBAR_CLIP_OVSH_FAC || nCtrlID==IDC_EDIT_DLTI_CLIPOVERSHOOTFACTOR || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_CLIPOVERSHOOTFACTOR,m_PostDLTIReg.para.nDynamicClipOvershootfactor);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CLIP_OVSH_FAC))->SetScrollPos(m_PostDLTIReg.para.nDynamicClipOvershootfactor);
	}
	if(nCtrlID==IDC_SCROLLBAR_CLIP_UDSH_FAC || nCtrlID==IDC_EDIT_DLTI_CLIPUNDERSHOOTFACTOR || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_CLIPUNDERSHOOTFACTOR,m_PostDLTIReg.para.nDynamicClipUndershootfactor);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CLIP_UDSH_FAC))->SetScrollPos(m_PostDLTIReg.para.nDynamicClipUndershootfactor);
	}
	if(nCtrlID==IDC_CHECK_DYNAMIC_CLIP_ENABLE || bSetAll)
		((CButton*)GetDlgItem(IDC_CHECK_DYNAMIC_CLIP_ENABLE))->SetCheck(m_PostDLTIReg.para.bDynamicClip_en);
}

void POSTDLTI::Data_SetDlgItemValueToVar(int nCtrlID,int bSetAll)
{
	if(nCtrlID==IDC_EDIT_DLTI_GAIN0|| bSetAll)
		m_PostDLTIReg.modePara.nGain_0=GetDlgItemInt(IDC_EDIT_DLTI_GAIN0); 
	if(nCtrlID==IDC_EDIT_DLTI_GAIN1 || bSetAll)
		m_PostDLTIReg.modePara.nGain_1=GetDlgItemInt(IDC_EDIT_DLTI_GAIN1);   
	if(nCtrlID==IDC_EDIT_DLTI_GAIN2 || bSetAll)
		m_PostDLTIReg.modePara.nGain_2=GetDlgItemInt(IDC_EDIT_DLTI_GAIN2);
	if(nCtrlID==IDC_EDIT_DLTI_TH0 || bSetAll)
		m_PostDLTIReg.modePara.nTh0=GetDlgItemInt(IDC_EDIT_DLTI_TH0);
	if(nCtrlID==IDC_EDIT_DLTI_TH1 || bSetAll)
		m_PostDLTIReg.modePara.nTh1=GetDlgItemInt(IDC_EDIT_DLTI_TH1);  
	if(nCtrlID==IDC_EDIT_DLTI_SLOPE0 || bSetAll)
		m_PostDLTIReg.modePara.nSlope0=GetDlgItemInt(IDC_EDIT_DLTI_SLOPE0);  
	if(nCtrlID==IDC_EDIT_DLTI_SLOPE1 || bSetAll)
		m_PostDLTIReg.modePara.nSlope1=GetDlgItemInt(IDC_EDIT_DLTI_SLOPE1); 
	if(nCtrlID==IDC_EDIT_DLTI_SCALE || bSetAll)
		m_PostDLTIReg.para.nScale=GetDlgItemInt(IDC_EDIT_DLTI_SCALE);
	if(nCtrlID==IDC_EDIT_DLTI_GAIN_TAP || bSetAll)
		m_PostDLTIReg.para.nGainTap=GetDlgItemInt(IDC_EDIT_DLTI_GAIN_TAP);
	if(nCtrlID==IDC_EDIT_DLTI_SHOOT_TAP || bSetAll)
		m_PostDLTIReg.para.nShootTap=GetDlgItemInt(IDC_EDIT_DLTI_SHOOT_TAP);
	if(nCtrlID==IDC_EDIT_DLTI_NORMAL_OVER_SHOOT || bSetAll)
		m_PostDLTIReg.modePara.nNormalOvershoot=GetDlgItemInt(IDC_EDIT_DLTI_NORMAL_OVER_SHOOT);
	if(nCtrlID==IDC_EDIT_DLTI_NORMAL_UNDER_SHOOT || bSetAll)
		m_PostDLTIReg.modePara.nNormalUndershoot=GetDlgItemInt(IDC_EDIT_DLTI_NORMAL_UNDER_SHOOT);
	if(nCtrlID==IDC_EDIT_CLIP_MODE || bSetAll)
		m_PostDLTIReg.para.nDynamicClipMode=GetDlgItemInt(IDC_EDIT_CLIP_MODE);
	if(nCtrlID==IDC_EDIT_DLTI_CLIPOVERSHOOT || bSetAll)
		m_PostDLTIReg.para.nDynamicClipOvershoot=GetDlgItemInt(IDC_EDIT_DLTI_CLIPOVERSHOOT);
	if(nCtrlID==IDC_EDIT_DLTI_CLIPUNDERSHOOT || bSetAll)
		m_PostDLTIReg.para.nDynamicClipUndershoot=GetDlgItemInt(IDC_EDIT_DLTI_CLIPUNDERSHOOT);
	if(nCtrlID==IDC_EDIT_DLTI_CLIPOVERSHOOTFACTOR || bSetAll)
		m_PostDLTIReg.para.nDynamicClipOvershootfactor=GetDlgItemInt(IDC_EDIT_DLTI_CLIPOVERSHOOTFACTOR);
	if(nCtrlID==IDC_EDIT_DLTI_CLIPUNDERSHOOTFACTOR || bSetAll)
		m_PostDLTIReg.para.nDynamicClipUndershootfactor=GetDlgItemInt(IDC_EDIT_DLTI_CLIPUNDERSHOOTFACTOR);
	if(nCtrlID==IDC_CHECK_DYNAMIC_CLIP_ENABLE || bSetAll)
		m_PostDLTIReg.para.bDynamicClip_en=((CButton*)GetDlgItem(IDC_CHECK_DYNAMIC_CLIP_ENABLE))->GetCheck();
}


int CheckBoundary(int Value)
{
	if(Value<0)
		return 0;
	else if(Value>255)
		return 255;
	else
		return Value;
}

void POSTDLTI::Data_SetRelatedValue(int CtrlID,int Gap)
{
	int StrengthIndex;
	int SrcIdx = m_nPostDLTISrcIdxSel;

	for(StrengthIndex=1;StrengthIndex<3;StrengthIndex++)
	{
		if(StrengthIndex != nSharpness_Strength)
		{
			if(CtrlID==IDC_SCROLLBAR_GAIN0)
				m_PostDLTI[SrcIdx][StrengthIndex].nGain_0 = CheckBoundary(m_PostDLTI[SrcIdx][StrengthIndex].nGain_0+Gap);
			else if(CtrlID==IDC_SCROLLBAR_GAIN1)
				m_PostDLTI[SrcIdx][StrengthIndex].nGain_1 = CheckBoundary(m_PostDLTI[SrcIdx][StrengthIndex].nGain_1+Gap);
			else if(CtrlID==IDC_SCROLLBAR_GAIN2)
				m_PostDLTI[SrcIdx][StrengthIndex].nGain_2 = CheckBoundary(m_PostDLTI[SrcIdx][StrengthIndex].nGain_2+Gap);
			else if(CtrlID==IDC_SCROLLBAR_TH0)
				m_PostDLTI[SrcIdx][StrengthIndex].nTh0 = CheckBoundary(m_PostDLTI[SrcIdx][StrengthIndex].nTh0+Gap);
			else if(CtrlID==IDC_SCROLLBAR_TH1)
				m_PostDLTI[SrcIdx][StrengthIndex].nTh1 = CheckBoundary(m_PostDLTI[SrcIdx][StrengthIndex].nTh1+Gap);
			else if(CtrlID==IDC_SCROLLBAR_SLOPE0)
				m_PostDLTI[SrcIdx][StrengthIndex].nSlope0 = CheckBoundary(m_PostDLTI[SrcIdx][StrengthIndex].nSlope0+Gap);
			else if(CtrlID==IDC_SCROLLBAR_SLOPE1)
				m_PostDLTI[SrcIdx][StrengthIndex].nSlope1 = CheckBoundary(m_PostDLTI[SrcIdx][StrengthIndex].nSlope1+Gap);
		}
	}
}

void POSTDLTI::Data_SetScrollItemToVar(int nCtrlID,int nValue)
{
	CScrollBar *pScrollBar = ((CScrollBar*)GetDlgItem(nCtrlID));
	int OriginValue,AfterValue=nValue;

	if(pScrollBar==NULL)
	{
		ShowMessageBox("Wrong Control ID: %d",nCtrlID);
		return;
	}

	if(nCtrlID==IDC_SCROLLBAR_GAIN0)
	{
		OriginValue = m_PostDLTIReg.modePara.nGain_0;
		m_PostDLTIReg.modePara.nGain_0=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_GAIN1)
	{
		OriginValue = m_PostDLTIReg.modePara.nGain_1;
		m_PostDLTIReg.modePara.nGain_1=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_GAIN2)
	{
		OriginValue = m_PostDLTIReg.modePara.nGain_2;
		m_PostDLTIReg.modePara.nGain_2=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_TH0)
	{
		OriginValue=m_PostDLTIReg.modePara.nTh0;
		m_PostDLTIReg.modePara.nTh0=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_TH1)
	{
		OriginValue=m_PostDLTIReg.modePara.nTh1;
		m_PostDLTIReg.modePara.nTh1=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_SLOPE0)
	{
		OriginValue=m_PostDLTIReg.modePara.nSlope0;
		m_PostDLTIReg.modePara.nSlope0=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_SLOPE1)
	{
		OriginValue=m_PostDLTIReg.modePara.nSlope1;
		m_PostDLTIReg.modePara.nSlope1=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_SCALE)
	{
		OriginValue = m_PostDLTIReg.para.nScale;
		m_PostDLTIReg.para.nScale=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_GAIN_TAP)
	{
		OriginValue =m_PostDLTIReg.para.nGainTap;
		m_PostDLTIReg.para.nGainTap=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_SHOOT_TAP)
	{
		OriginValue = m_PostDLTIReg.para.nShootTap;
		m_PostDLTIReg.para.nShootTap=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_NOVSH)
	{
		OriginValue = m_PostDLTIReg.modePara.nNormalOvershoot;
		m_PostDLTIReg.modePara.nNormalOvershoot=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_NUDSH)
	{
		OriginValue = m_PostDLTIReg.modePara.nNormalUndershoot;
		m_PostDLTIReg.modePara.nNormalUndershoot=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_CLIP_MODE)
	{
		OriginValue = m_PostDLTIReg.para.nDynamicClipMode;
		m_PostDLTIReg.para.nDynamicClipMode=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_CLIP_OVSH)
	{
		OriginValue = m_PostDLTIReg.para.nDynamicClipOvershoot;
		m_PostDLTIReg.para.nDynamicClipOvershoot=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_CLIP_UDSH)
	{
		OriginValue = m_PostDLTIReg.para.nDynamicClipUndershoot;
		m_PostDLTIReg.para.nDynamicClipUndershoot=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_CLIP_OVSH_FAC)
	{
		OriginValue = m_PostDLTIReg.para.nDynamicClipOvershootfactor;
		m_PostDLTIReg.para.nDynamicClipOvershootfactor=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_CLIP_UDSH_FAC)
	{
		OriginValue = m_PostDLTIReg.para.nDynamicClipUndershootfactor;
		m_PostDLTIReg.para.nDynamicClipUndershootfactor=nValue;
	}

	if(m_bRelated && n_UserUpdate==FALSE)
		Data_SetRelatedValue(nCtrlID,AfterValue-OriginValue);
}

void POSTDLTI::UI_ComputeRelatedAddr(int ScrollID)
{
	if(ScrollID==IDC_SCROLLBAR_GAIN0 || ScrollID==IDC_SCROLLBAR_GAIN1 || ScrollID==IDC_SCROLLBAR_TH0)
	{
		Data_SetScrollItemToVar(IDC_SCROLLBAR_SLOPE0,ComputeSlope(nP1-m_PostDLTIReg.modePara.nTh0,(m_PostDLTIReg.modePara.nGain_1-m_PostDLTIReg.modePara.nGain_0)<<6));
		Data_SetValueToDlgItem(IDC_SCROLLBAR_SLOPE0,FALSE);
		SetUIRelatedVar();
	}
	if(ScrollID==IDC_SCROLLBAR_GAIN2 || ScrollID==IDC_SCROLLBAR_GAIN1 || ScrollID==IDC_SCROLLBAR_TH1)
	{
		Data_SetScrollItemToVar(IDC_SCROLLBAR_SLOPE1 ,ComputeSlope(nP3-m_PostDLTIReg.modePara.nTh1,(m_PostDLTIReg.modePara.nGain_1-m_PostDLTIReg.modePara.nGain_2)<<6));
		Data_SetValueToDlgItem(IDC_SCROLLBAR_SLOPE1,FALSE);
		SetUIRelatedVar();
	}
	if(ScrollID==IDC_SCROLLBAR_SLOPE0)
	{
		nP1=ComputeX1FromSlope(m_PostDLTIReg.modePara.nSlope0,m_PostDLTIReg.modePara.nTh0,(m_PostDLTIReg.modePara.nGain_1-m_PostDLTIReg.modePara.nGain_0)<<6);
		SetUIRelatedVar();
	}
	if(ScrollID==IDC_SCROLLBAR_SLOPE1)
	{
		nP3=ComputeX1FromSlope(m_PostDLTIReg.modePara.nSlope1,m_PostDLTIReg.modePara.nTh1,(m_PostDLTIReg.modePara.nGain_1-m_PostDLTIReg.modePara.nGain_2)<<6);
		SetUIRelatedVar();
	}
}

void POSTDLTI::CheckSyncToHw(int nCtrlID,int bSetAll)
{
	if(m_bSyncWithTV)
		Data_SetValueToHW(nCtrlID,bSetAll);
}



void POSTDLTI::OnBtnApplyTo() 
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
				if (i == m_nPostDLTISrcIdxSel) continue;
				memcpy(&m_PostDLTI[i],&m_PostDLTI[m_nPostDLTISrcIdxSel],sizeof(POST_DLTI_DATA)*STRENGTH_INDEX_NUM);
				memcpy(&m_PostDLTI2[i],&m_PostDLTI2[m_nPostDLTISrcIdxSel],sizeof(POST_DLTI_DATA2));
			}
		}
		else
		{
			memcpy(&m_PostDLTI[nIndex],&m_PostDLTI[m_nPostDLTISrcIdxSel],sizeof(POST_DLTI_DATA)*STRENGTH_INDEX_NUM);
			memcpy(&m_PostDLTI2[nIndex],&m_PostDLTI2[m_nPostDLTISrcIdxSel],sizeof(POST_DLTI_DATA2));
		}
	}	
}

void POSTDLTI::OnBtnReset() 
{
	SetTableValueToDefault(m_nPostDLTISrcIdxSel);
	SetVarFromTable();
	Data_SetValueToDlgItem(0xff,TRUE);

	SetUIRelatedVar();
	Draw();
	
	if(g_CFrmConnect->m_bTvConnect) CheckSyncToHw(0xff,TRUE);
}

void POSTDLTI::UpdateDataToUI()
{
	SetVarFromTable();
	Data_SetValueToDlgItem(0xff,TRUE);
	
	SetUIRelatedVar();
	Draw();
}

void POSTDLTI::ExportXml(xml_node tab_node, int tabidx)
{
	//post_dlti
	xml_node post_dlti = tab_node.append_child("mode");
	post_dlti.append_attribute("Name") = "post_dlti";
	
	xml_node config= post_dlti.append_child("config");
	config.append_attribute("mode") = "all";

	xml_node dclip_en = config.append_child("param");
	dclip_en.append_attribute("Name") = "dclip_en";
	dclip_en.append_attribute("DecValue") = gPostDLTI->m_PostDLTI2[tabidx].bDynamicClip_en;
	
	xml_node dclip_sel = config.append_child("param");
	dclip_sel.append_attribute("Name") = "dclip_sel";
	dclip_sel.append_attribute("DecValue") = gPostDLTI->m_PostDLTI2[tabidx].nDynamicClipMode;
	
	xml_node coef_0 = config.append_child("param");
	coef_0.append_attribute("Name") = "coef_0";
	coef_0.append_attribute("DecValue") = gPostDLTI->m_PostDLTI2[tabidx].nCoef_1;
	
	xml_node coef_1 = config.append_child("param");
	coef_1.append_attribute("Name") = "coef_1";
	coef_1.append_attribute("DecValue") = gPostDLTI->m_PostDLTI2[tabidx].nCoef_2;
	
	xml_node coef_2 = config.append_child("param");
	coef_2.append_attribute("Name") = "coef_2";
	coef_2.append_attribute("DecValue") = gPostDLTI->m_PostDLTI2[tabidx].nCoef_3;
	
	xml_node coef_3 = config.append_child("param");
	coef_3.append_attribute("Name") = "coef_3";
	coef_3.append_attribute("DecValue") = gPostDLTI->m_PostDLTI2[tabidx].nCoef_4;
	
	xml_node coef_4 = config.append_child("param");
	coef_4.append_attribute("Name") = "coef_4";
	coef_4.append_attribute("DecValue") = gPostDLTI->m_PostDLTI2[tabidx].nCoef_5;
	
	xml_node coef_5 = config.append_child("param");
	coef_5.append_attribute("Name") = "coef_5";
	coef_5.append_attribute("DecValue") = gPostDLTI->m_PostDLTI2[tabidx].nCoef_6;
	
	xml_node ovsht_gain = config.append_child("param");
	ovsht_gain.append_attribute("Name") = "ovsht_gain";
	ovsht_gain.append_attribute("DecValue") = gPostDLTI->m_PostDLTI2[tabidx].nDynamicClipOvershoot;
	
	xml_node unsht_gain = config.append_child("param");
	unsht_gain.append_attribute("Name") = "unsht_gain";
	unsht_gain.append_attribute("DecValue") = gPostDLTI->m_PostDLTI2[tabidx].nDynamicClipUndershoot;
	
	xml_node ovsht_limit = config.append_child("param");
	ovsht_limit.append_attribute("Name") = "ovsht_limit";
	ovsht_limit.append_attribute("DecValue") = gPostDLTI->m_PostDLTI2[tabidx].nDynamicClipOvershootfactor;
	
	xml_node unsht_limit = config.append_child("param");
	unsht_limit.append_attribute("Name") = "unsht_limit";
	unsht_limit.append_attribute("DecValue") = gPostDLTI->m_PostDLTI2[tabidx].nDynamicClipUndershootfactor;
	
	xml_node scale = config.append_child("param");
	scale.append_attribute("Name") = "scale";
	scale.append_attribute("DecValue") = gPostDLTI->m_PostDLTI2[tabidx].nScale;
	
	xml_node gain_tap = config.append_child("param");
	gain_tap.append_attribute("Name") = "gain_tap";
	gain_tap.append_attribute("DecValue") = gPostDLTI->m_PostDLTI2[tabidx].nGainTap;
	
	xml_node shoot_tap = config.append_child("param");
	shoot_tap.append_attribute("Name") = "shoot_tap";
	shoot_tap.append_attribute("DecValue") = gPostDLTI->m_PostDLTI2[tabidx].nShootTap;
	
	for(int modeidx = 0; modeidx< 3; modeidx++)
	{
		config = post_dlti.append_child("config");
		config.append_attribute("mode") = strengthlist[modeidx].c_str();
		
		xml_node gain_0 = config.append_child("param");
		gain_0.append_attribute("Name") = "gain_0";
		gain_0.append_attribute("DecValue") = gPostDLTI->m_PostDLTI[tabidx][modeidx].nGain_0;
		
		xml_node gain_1 = config.append_child("param");
		gain_1.append_attribute("Name") = "gain_1";
		gain_1.append_attribute("DecValue") = gPostDLTI->m_PostDLTI[tabidx][modeidx].nGain_1;
		
		xml_node gain_2 = config.append_child("param");
		gain_2.append_attribute("Name") = "gain_2";
		gain_2.append_attribute("DecValue") = gPostDLTI->m_PostDLTI[tabidx][modeidx].nGain_2;
		
		xml_node th_0 = config.append_child("param");
		th_0.append_attribute("Name") = "th_0";
		th_0.append_attribute("DecValue") = gPostDLTI->m_PostDLTI[tabidx][modeidx].nTh0;
		
		xml_node th_1 = config.append_child("param");
		th_1.append_attribute("Name") = "th_1";
		th_1.append_attribute("DecValue") = gPostDLTI->m_PostDLTI[tabidx][modeidx].nTh1;
		
		xml_node slp_0 = config.append_child("param");
		slp_0.append_attribute("Name") = "slp_0";
		slp_0.append_attribute("DecValue") = gPostDLTI->m_PostDLTI[tabidx][modeidx].nSlope0;
		
		xml_node slp_1 = config.append_child("param");
		slp_1.append_attribute("Name") = "slp_1";
		slp_1.append_attribute("DecValue") = gPostDLTI->m_PostDLTI[tabidx][modeidx].nSlope1;
		
		xml_node nor_ovsht = config.append_child("param");
		nor_ovsht.append_attribute("Name") = "nor_ovsht";
		nor_ovsht.append_attribute("DecValue") = gPostDLTI->m_PostDLTI[tabidx][modeidx].nNormalOvershoot;
		
		xml_node nor_unsht = config.append_child("param");
		nor_unsht.append_attribute("Name") = "nor_unsht";
		nor_unsht.append_attribute("DecValue") = gPostDLTI->m_PostDLTI[tabidx][modeidx].nNormalUndershoot;	
	}
}

void POSTDLTI::ImportXml(xml_node tab_node, int tabidx)
{
	//post_dlti
	xml_node post_dlti = tab_node.find_child_by_attribute("mode", "Name", "post_dlti");

	//config
	xml_node config = post_dlti.first_child();
	
	xml_node paramnode = config.first_child();
	gPostDLTI->m_PostDLTI2[tabidx].bDynamicClip_en = atoi(paramnode.attribute("DecValue").value());//dclip_en
	
	paramnode = paramnode.next_sibling();
	gPostDLTI->m_PostDLTI2[tabidx].nDynamicClipMode = atoi(paramnode.attribute("DecValue").value());//dclip_sel

	paramnode = paramnode.next_sibling();
	gPostDLTI->m_PostDLTI2[tabidx].nCoef_1 = atoi(paramnode.attribute("DecValue").value());//coef_0
	
	paramnode = paramnode.next_sibling();
	gPostDLTI->m_PostDLTI2[tabidx].nCoef_2 = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	gPostDLTI->m_PostDLTI2[tabidx].nCoef_3 = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	gPostDLTI->m_PostDLTI2[tabidx].nCoef_4 = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	gPostDLTI->m_PostDLTI2[tabidx].nCoef_5 = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	gPostDLTI->m_PostDLTI2[tabidx].nCoef_6 = atoi(paramnode.attribute("DecValue").value());//coef_5

	paramnode = paramnode.next_sibling();
	gPostDLTI->m_PostDLTI2[tabidx].nDynamicClipOvershoot = atoi(paramnode.attribute("DecValue").value());//ovsht_gain
	
	paramnode = paramnode.next_sibling();
	gPostDLTI->m_PostDLTI2[tabidx].nDynamicClipUndershoot = atoi(paramnode.attribute("DecValue").value());//unsht_gain

	paramnode = paramnode.next_sibling();
	gPostDLTI->m_PostDLTI2[tabidx].nDynamicClipOvershootfactor = atoi(paramnode.attribute("DecValue").value());//ovsht_limit
	
	paramnode = paramnode.next_sibling();
	gPostDLTI->m_PostDLTI2[tabidx].nDynamicClipUndershootfactor = atoi(paramnode.attribute("DecValue").value());//unsht_limit

	paramnode = paramnode.next_sibling();
	gPostDLTI->m_PostDLTI2[tabidx].nScale = atoi(paramnode.attribute("DecValue").value());//scale
	
	paramnode = paramnode.next_sibling();
	gPostDLTI->m_PostDLTI2[tabidx].nGainTap = atoi(paramnode.attribute("DecValue").value());//gain_tap
	
	paramnode = paramnode.next_sibling();
	gPostDLTI->m_PostDLTI2[tabidx].nShootTap = atoi(paramnode.attribute("DecValue").value());//shoot_tap
	
	for(INT modeidx = 0; modeidx< 3; modeidx++)
	{
		config = config.next_sibling();
		
		paramnode = config.first_child();
		gPostDLTI->m_PostDLTI[tabidx][modeidx].nGain_0 = atoi(paramnode.attribute("DecValue").value());//gain_0
		
		paramnode = paramnode.next_sibling();
		gPostDLTI->m_PostDLTI[tabidx][modeidx].nGain_1 = atoi(paramnode.attribute("DecValue").value());
		
		paramnode = paramnode.next_sibling();
		gPostDLTI->m_PostDLTI[tabidx][modeidx].nGain_2 = atoi(paramnode.attribute("DecValue").value());
		
		paramnode = paramnode.next_sibling();
		gPostDLTI->m_PostDLTI[tabidx][modeidx].nTh0 = atoi(paramnode.attribute("DecValue").value());//th_0
		
		paramnode = paramnode.next_sibling();
		gPostDLTI->m_PostDLTI[tabidx][modeidx].nTh1 = atoi(paramnode.attribute("DecValue").value());
		
		paramnode = paramnode.next_sibling();
		gPostDLTI->m_PostDLTI[tabidx][modeidx].nSlope0 = atoi(paramnode.attribute("DecValue").value());//slp_0
		
		paramnode = paramnode.next_sibling();
		gPostDLTI->m_PostDLTI[tabidx][modeidx].nSlope1 = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPostDLTI->m_PostDLTI[tabidx][modeidx].nNormalOvershoot = atoi(paramnode.attribute("DecValue").value());//nor_ovsht
		
		paramnode = paramnode.next_sibling();
		gPostDLTI->m_PostDLTI[tabidx][modeidx].nNormalUndershoot = atoi(paramnode.attribute("DecValue").value());//nor_unsht
	}
}