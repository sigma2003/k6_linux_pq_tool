/*
*SPDX-FileContributor:  PREDLTI implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "PreDLTI.h"
#include "SLRSharpnessDlg.h"
#include "SharpnessLib.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern int nSharpness_Strength;
extern PREDLTI *gPreDLTI;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// PREDLTI dialog


PREDLTI::PREDLTI(CWnd* pParent /*=NULL*/)
	: CDialog(PREDLTI::IDD, pParent)
{
	gPreDLTI = (PREDLTI *)this;
	int i,j;
	c[0] = RGB(120,120,255);
	c[1] = RGB(255,0,0);
	c[2] = RGB(0,255,0);
	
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
	m_nPreDLTISrcSel = MAP_SRC_DTV_SD;
	m_nPreDLTISrcIdxSel = m_bySrcIndex[m_nPreDLTISrcSel];
	
	//{{AFX_DATA_INIT(PREDLTI)
	m_PreDLTIReg.para.nScale = 0;
	m_PreDLTIReg.para.bPreDLTI_en = FALSE;
	m_PreDLTIReg.para.nShootTap = 0;
	m_PreDLTIReg.para.nGainTap = 0;
	m_PreDLTIReg.para.nCoef_3 = 0;
	m_PreDLTIReg.para.nCoef_2 = 0;
	m_PreDLTIReg.para.nCoef_1 = 0;
	m_PreDLTIReg.modePara.nGain_2 = 0;
	m_PreDLTIReg.modePara.nGain_1 = 0;
	m_PreDLTIReg.modePara.nGain_0 = 0;
	m_bSyncWithTV = FALSE;
	m_bRelated = FALSE;
	m_PreDLTIReg.modePara.nSlope0 = 0;
	m_PreDLTIReg.modePara.nSlope1 = 0;
	m_PreDLTIReg.modePara.nTh0 = 0;
	m_PreDLTIReg.modePara.nTh1 = 0;
	m_bRelated = FALSE;
	n_UserUpdate = FALSE;
	m_preDLTI_Sharpness = 1;
	//}}AFX_DATA_INIT

	//initial value
	for(i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
	{
		SetTableValueToDefault(i);
	}
	
}

void PREDLTI::SetTableValueToDefault(int TableIdx)
{
	gPreDLTI->m_PRE_DLTI_DATA2[TableIdx].bPreDLTI_en = 1;
	gPreDLTI->m_PRE_DLTI_DATA2[TableIdx].nCoef_1 = 0;
	gPreDLTI->m_PRE_DLTI_DATA2[TableIdx].nCoef_2 = 0;
	gPreDLTI->m_PRE_DLTI_DATA2[TableIdx].nCoef_3 = 0;
	gPreDLTI->m_PRE_DLTI_DATA2[TableIdx].nScale = 0;
	gPreDLTI->m_PRE_DLTI_DATA2[TableIdx].nGainTap= 2;
	gPreDLTI->m_PRE_DLTI_DATA2[TableIdx].nShootTap= 0;

	for(int j=0; j<STRENGTH_INDEX_NUM; j++)
	{
		gPreDLTI->m_PRE_DLTI_DATA[TableIdx][j].nGain_0= 96;
		gPreDLTI->m_PRE_DLTI_DATA[TableIdx][j].nGain_1= 96;
		gPreDLTI->m_PRE_DLTI_DATA[TableIdx][j].nGain_2= 64;
		gPreDLTI->m_PRE_DLTI_DATA[TableIdx][j].nTh0= 16;
		gPreDLTI->m_PRE_DLTI_DATA[TableIdx][j].nTh1= 180;
		gPreDLTI->m_PRE_DLTI_DATA[TableIdx][j].nSlope0= 100;
		gPreDLTI->m_PRE_DLTI_DATA[TableIdx][j].nSlope1 = 100;
	}
}

void PREDLTI::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(PREDLTI)
	DDX_Text(pDX, IDC_EDIT_SCALE, m_PreDLTIReg.para.nScale);
	DDX_Check(pDX, IDC_CHECK_PreDLTI, m_PreDLTIReg.para.bPreDLTI_en);
	DDX_Text(pDX, IDC_EDIT_SHOOT_TAP, m_PreDLTIReg.para.nShootTap);
	DDX_Text(pDX, IDC_EDIT_GAIN_TAP, m_PreDLTIReg.para.nGainTap);
	DDX_Text(pDX, IDC_EDIT_PREDLTI_GAIN2, m_PreDLTIReg.modePara.nGain_2);
	DDX_Text(pDX, IDC_EDIT_PREDLTI_GAIN1, m_PreDLTIReg.modePara.nGain_1);
	DDX_Text(pDX, IDC_EDIT_PREDLTI_GAIN0, m_PreDLTIReg.modePara.nGain_0);
	DDX_Check(pDX, IDC_CHK_PREDLTI_SYNC, m_bSyncWithTV);
	DDX_Text(pDX, IDC_EDIT_PREDLTI_SLOPE0, m_PreDLTIReg.modePara.nSlope0);
	DDX_Text(pDX, IDC_EDIT_PREDLTI_SLOPE1, m_PreDLTIReg.modePara.nSlope1);
	DDX_Text(pDX, IDC_EDIT_PREDLTI_TH0, m_PreDLTIReg.modePara.nTh0);
	DDX_Text(pDX, IDC_EDIT_PREDLTI_TH1, m_PreDLTIReg.modePara.nTh1);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(PREDLTI, CDialog)
	//{{AFX_MSG_MAP(PREDLTI)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BTN_PREDLTI_GetValue, OnBTNPREDLTIGetValue)
	ON_BN_CLICKED(IDC_BTN_PREDLTI_WriteToTV, OnBTNPREDLTIWriteToTV)
	ON_BN_CLICKED(IDC_BUTTON_SetIndex, OnBUTTONSetIndex)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO, OnBtnApplyTo)
	ON_BN_CLICKED(IDC_BTN_RESET, OnBtnReset)
	ON_WM_HSCROLL()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// PREDLTI message handlers

void PREDLTI::DrawBG(CMemDCEx &MemDC_IDC_FRAME_PRE_DLTI)
{
	MemDC_IDC_FRAME_PRE_DLTI.SetBkMode(TRANSPARENT);//(TRANSPARENT);
//	MemDC_IDC_FRAME_PRE_DCTI.SetBkColor(RGB(100,100,100));	
	MemDC_IDC_FRAME_PRE_DLTI.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC_IDC_FRAME_PRE_DLTI.SetCoord(-20, -20, 280, 280);
	MemDC_IDC_FRAME_PRE_DLTI.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	MemDC_IDC_FRAME_PRE_DLTI.DrawValueColorLine(0, 0, 280, 0, PS_SOLID, 2, RGB(96,96,96));//x
	MemDC_IDC_FRAME_PRE_DLTI.DrawValueColorLine(0, 0, 0, 280, PS_SOLID, 2, RGB(96,96,96));//y
	MemDC_IDC_FRAME_PRE_DLTI.DrawValueColorLine(255, 0, 255, 2, PS_SOLID, 4, RGB(96,96,96));//x
	MemDC_IDC_FRAME_PRE_DLTI.DrawValueColorLine(0, 255, 2, 255, PS_SOLID, 2, RGB(96,96,96));//y

	sprintf(szText, "%d", 255);
	rectText.SetRect(MemDC_IDC_FRAME_PRE_DLTI.ValueToPoint(250, -20), MemDC_IDC_FRAME_PRE_DLTI.ValueToPoint(265, 10));
	MemDC_IDC_FRAME_PRE_DLTI.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
	
	sprintf(szText, "%d", 255);
	rectText.SetRect(MemDC_IDC_FRAME_PRE_DLTI.ValueToPoint(-13, 255-16), MemDC_IDC_FRAME_PRE_DLTI.ValueToPoint(10, 255+16));
	MemDC_IDC_FRAME_PRE_DLTI.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));

}

static void InitVarFromTable()
{
	int SrcIdx = gPreDLTI->m_nPreDLTISrcIdxSel;
	gPreDLTI->m_PreDLTIReg.modePara.nGain_0=gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][nSharpness_Strength].nGain_0;
	gPreDLTI->m_PreDLTIReg.modePara.nGain_1=gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][nSharpness_Strength].nGain_1;
	gPreDLTI->m_PreDLTIReg.modePara.nGain_2=gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][nSharpness_Strength].nGain_2;
	
	gPreDLTI->m_PreDLTIReg.modePara.nTh0=gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][nSharpness_Strength].nTh0;
	gPreDLTI->m_PreDLTIReg.modePara.nTh1=gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][nSharpness_Strength].nTh1;
	gPreDLTI->m_PreDLTIReg.modePara.nSlope0=gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][nSharpness_Strength].nSlope0;
	gPreDLTI->m_PreDLTIReg.modePara.nSlope1=gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][nSharpness_Strength].nSlope1;
	gPreDLTI->m_PreDLTIReg.para.bPreDLTI_en=gPreDLTI->m_PRE_DLTI_DATA2[SrcIdx].bPreDLTI_en;
	gPreDLTI->m_PreDLTIReg.para.nCoef_1=gPreDLTI->m_PRE_DLTI_DATA2[SrcIdx].nCoef_1;
	gPreDLTI->m_PreDLTIReg.para.nCoef_2=gPreDLTI->m_PRE_DLTI_DATA2[SrcIdx].nCoef_2;
	gPreDLTI->m_PreDLTIReg.para.nCoef_3=gPreDLTI->m_PRE_DLTI_DATA2[SrcIdx].nCoef_3;
	gPreDLTI->m_PreDLTIReg.para.nGainTap=gPreDLTI->m_PRE_DLTI_DATA2[SrcIdx].nGainTap;
	gPreDLTI->m_PreDLTIReg.para.nShootTap=gPreDLTI->m_PRE_DLTI_DATA2[SrcIdx].nShootTap;
	gPreDLTI->m_PreDLTIReg.para.nScale=gPreDLTI->m_PRE_DLTI_DATA2[SrcIdx].nScale;

}

static void InitVarFromHw()
{
	int bRet = g_CFrmConnect->m_pfReadTuningModule(E_PREDLTI, BSL_CMD_READ_TUNING_MODULE, &(gPreDLTI->m_PreDLTIReg), sizeof(PRE_DLTI_REG));
	if (bRet != sizeof(PRE_DLTI_REG))
	{
		AfxMessageBox("Read PreDLTI Parameter Failed!");
		return;
	}
	else 
	{
		AfxMessageBox("Read PreDLTI Parameter Successed");
	}
}

static void SetValuetoTableVar()
{
	int SrcIdx = gPreDLTI->m_nPreDLTISrcIdxSel;
	gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][nSharpness_Strength].nGain_0=gPreDLTI->m_PreDLTIReg.modePara.nGain_0;
	gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][nSharpness_Strength].nGain_1=gPreDLTI->m_PreDLTIReg.modePara.nGain_1;
	gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][nSharpness_Strength].nGain_2=gPreDLTI->m_PreDLTIReg.modePara.nGain_2;
	gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][nSharpness_Strength].nTh0=gPreDLTI->m_PreDLTIReg.modePara.nTh0;
	gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][nSharpness_Strength].nTh1=gPreDLTI->m_PreDLTIReg.modePara.nTh1;
	gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][nSharpness_Strength].nSlope0=gPreDLTI->m_PreDLTIReg.modePara.nSlope0;
	gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][nSharpness_Strength].nSlope1=gPreDLTI->m_PreDLTIReg.modePara.nSlope1;
	gPreDLTI->m_PRE_DLTI_DATA2[SrcIdx].bPreDLTI_en=gPreDLTI->m_PreDLTIReg.para.bPreDLTI_en;
	gPreDLTI->m_PRE_DLTI_DATA2[SrcIdx].nCoef_1=gPreDLTI->m_PreDLTIReg.para.nCoef_1;
	gPreDLTI->m_PRE_DLTI_DATA2[SrcIdx].nCoef_2=gPreDLTI->m_PreDLTIReg.para.nCoef_2;
	gPreDLTI->m_PRE_DLTI_DATA2[SrcIdx].nCoef_3=gPreDLTI->m_PreDLTIReg.para.nCoef_3;
	gPreDLTI->m_PRE_DLTI_DATA2[SrcIdx].nGainTap=gPreDLTI->m_PreDLTIReg.para.nGainTap;
	gPreDLTI->m_PRE_DLTI_DATA2[SrcIdx].nShootTap=gPreDLTI->m_PreDLTIReg.para.nShootTap;
	gPreDLTI->m_PRE_DLTI_DATA2[SrcIdx].nScale=gPreDLTI->m_PreDLTIReg.para.nScale;
}

void PREDLTI::SetUIVariable()
{
	if(m_PreDLTIReg.modePara.nSlope0==0)
		nP1=m_PreDLTIReg.modePara.nTh0;
	else
		nP1=(((m_PreDLTIReg.modePara.nGain_1-m_PreDLTIReg.modePara.nGain_0)<<6)/m_PreDLTIReg.modePara.nSlope0)+m_PreDLTIReg.modePara.nTh0;
	if(m_PreDLTIReg.modePara.nSlope1==0)
		nP3=m_PreDLTIReg.modePara.nTh1;
	else
		nP3=(((m_PreDLTIReg.modePara.nGain_1-m_PreDLTIReg.modePara.nGain_2)<<6)/m_PreDLTIReg.modePara.nSlope1)+m_PreDLTIReg.modePara.nTh1;

	x[nSharpness_Strength][0]=m_PreDLTIReg.modePara.nTh0;
	y[nSharpness_Strength][0]=m_PreDLTIReg.modePara.nGain_0;
	x[nSharpness_Strength][1]=nP1;
	y[nSharpness_Strength][1]=m_PreDLTIReg.modePara.nGain_1;
	x[nSharpness_Strength][2]=m_PreDLTIReg.modePara.nTh1;
	y[nSharpness_Strength][2]=m_PreDLTIReg.modePara.nGain_1;
	x[nSharpness_Strength][3]=nP3;
	y[nSharpness_Strength][3]=m_PreDLTIReg.modePara.nGain_2;
	aPREDLTIx[0]=x[nSharpness_Strength][0];
	aPREDLTIy[0]=y[nSharpness_Strength][0];
	aPREDLTIx[1]=x[nSharpness_Strength][1];
	aPREDLTIy[1]=y[nSharpness_Strength][1];
	aPREDLTIx[2]=x[nSharpness_Strength][2];
	aPREDLTIy[2]=y[nSharpness_Strength][2];
	aPREDLTIx[3]=x[nSharpness_Strength][3];
	aPREDLTIy[3]=y[nSharpness_Strength][3];
}

void PREDLTI::InitFromVIPTable(BOOL bFrom_VIP_Table)
{
	int j = m_nPreDLTISrcIdxSel;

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
	SetDLTIModeComboBox();				

	Data_SetValueToDlgItem(0xff,TRUE);
}

void PREDLTI::SetScrollRange()
{
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_SCALE))->SetScrollRange(0, 3, TRUE);	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_GAINTAP))->SetScrollRange(0, 2, TRUE);	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_SHOOTTAP))->SetScrollRange(0, 2, TRUE);	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_GAIN0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_GAIN1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_GAIN2))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_TH0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_TH1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_SLOPE0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_SLOPE1))->SetScrollRange(0, 255, TRUE);
}

void PREDLTI::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	CMemDCEx MemDC_IDC_FRAME_PRE_DLTI(GetDlgItem(IDC_FRAME_PRE_DLTI));
	DrawBG(MemDC_IDC_FRAME_PRE_DLTI);
	DrawFG(MemDC_IDC_FRAME_PRE_DLTI);
	
	// Do not call CDialog::OnPaint() for painting messages
}

void PREDLTI::DrawFG(CMemDCEx &MemDC_IDC_FRAME_PRE_DLTI)
{
	int i,j;
	int pen=PS_DOT;
	//-----------------------------------------------------
	for(i=0;i<3;i++)
	{
		int mG0,mG1,mG2,mP0,mP1,mP2,mP3,mS0,mS1;
		j = m_nPreDLTISrcIdxSel;
		mG0=gPreDLTI->m_PRE_DLTI_DATA[j][i].nGain_0;
		mG1=gPreDLTI->m_PRE_DLTI_DATA[j][i].nGain_1;
		mG2=gPreDLTI->m_PRE_DLTI_DATA[j][i].nGain_2;
		mP0=gPreDLTI->m_PRE_DLTI_DATA[j][i].nTh0;
		mP2=gPreDLTI->m_PRE_DLTI_DATA[j][i].nTh1;
		mS0=gPreDLTI->m_PRE_DLTI_DATA[j][i].nSlope0;
		mS1=gPreDLTI->m_PRE_DLTI_DATA[j][i].nSlope1;
		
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
	//---------------------------------------------------------
	
	for(j=0;j<3;j++)
	{
		for(i=0;i<4;i++)
		{
			if(i<3)
			{
				MemDC_IDC_FRAME_PRE_DLTI.DrawValueColorLine(x[j][i],y[j][i],x[j][i+1], y[j][i+1], PS_DOT, 1, c[j]);
				//TRACE("[Pre-DLTI : DrawFG, Step 2] x[%d][%d] = %d, y[%d][%d] = %d, x[%d][%d] = %d, y[%d][%d] = %d, c[%d] = %d", j, i,  x[j][i], j, i, y[j][i],j, i+1, x[j][i+1], j, i+1, y[j][i+1], j, c[j]);
			}
			switch(i)
			{
			case 0:
				MemDC_IDC_FRAME_PRE_DLTI.DrawValueColorLine(0, y[j][i], x[j][i], y[j][i], PS_DOT, 1, c[j]);//어퐑-c_gain_0	
				//TRACE("[Pre-DLTI : DrawFG, Step 2] y[%d][%d] = %d, x[%d][%d] = %d, y[%d][%d] = %d, c[%d] = %d", j, i,  y[j][i], j, i, x[j][i],j, i, y[j][i], j, c[j]);
				break;
			case 1:
				break;	
			case 2:
				break;
			case 3:
				MemDC_IDC_FRAME_PRE_DLTI.DrawValueColorLine(x[j][i], y[j][i], 255, y[j][i], PS_DOT, 1, c[j]);//어퐑-c_gain_2 (x3,y3)-(255,y3)
				//TRACE("[Pre-DLTI : DrawFG, Step 2] x[%d][%d] = %d, y[%d][%d] = %d, y[%d][%d] = %d, c[%d] = %d", j, i,  x[j][i], j, i, y[j][i],j, i, y[j][i], j, c[j]);
				break;
			}
		}
	}

    //-----------------------------------------------------------------------------------------------------------------------------------
	for(i=0;i<4;i++)
	{
		MemDC_IDC_FRAME_PRE_DLTI.EllipseValueEx(aPREDLTIx[i], aPREDLTIy[i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);
		MemDC_IDC_FRAME_PRE_DLTI.DrawValueColorLine(0, aPREDLTIy[i], 255, aPREDLTIy[i], PS_DOT, 1, RGB(96,96,96));	
		
		sprintf(szText, "%3d",aPREDLTIy[i]);
		rectText.SetRect(MemDC_IDC_FRAME_PRE_DLTI.ValueToPoint(-13, aPREDLTIy[i]-16), MemDC_IDC_FRAME_PRE_DLTI.ValueToPoint(10, aPREDLTIy[i]+16));
		MemDC_IDC_FRAME_PRE_DLTI.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, c[nSharpness_Strength]);
		MemDC_IDC_FRAME_PRE_DLTI.DrawValueColorLine(aPREDLTIx[i], 0, aPREDLTIx[i], aPREDLTIy[i], PS_DOT, 1, RGB(96,96,96));//そ듦퐑c_th0	(x0,0)-(x0,y0)
		if(i<3)
		{
			MemDC_IDC_FRAME_PRE_DLTI.DrawValueColorLine(aPREDLTIx[i], aPREDLTIy[i], aPREDLTIx[i+1], aPREDLTIy[i+1], PS_SOLID, 3, c[nSharpness_Strength]);//그퐑c_slope0	
		}
		//}
		switch(i)
		{
			case 0:
				MemDC_IDC_FRAME_PRE_DLTI.DrawValueColorLine(0, aPREDLTIy[i], aPREDLTIx[i], aPREDLTIy[i], PS_SOLID, 2, c[nSharpness_Strength]);//어퐑-c_gain_0	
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
				MemDC_IDC_FRAME_PRE_DLTI.DrawValueColorLine(aPREDLTIx[i], aPREDLTIy[i], 255, aPREDLTIy[i], PS_SOLID, 2, c[nSharpness_Strength]);//어퐑-c_gain_2 (x3,y3)-(255,y3)
				break;
		}
		sprintf(szText,"%d",aPREDLTIx[i]);
		rectText.SetRect(MemDC_IDC_FRAME_PRE_DLTI.ValueToPoint(aPREDLTIx[i]-5, -20), MemDC_IDC_FRAME_PRE_DLTI.ValueToPoint(aPREDLTIx[i]+20, 10));
		MemDC_IDC_FRAME_PRE_DLTI.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, c[nSharpness_Strength]);
	}//for i....
}

void PREDLTI::MovePoint(CPoint point)
{
	CCalcDCValue calcDC(GetDlgItem(IDC_FRAME_PRE_DLTI));
	calcDC.SetCoord(-20, -20, 280, 280);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	n_UserUpdate=TRUE;
	
	if (m_bMouseDown_PREDLTI)
	{
		x[nSharpness_Strength][m_nPtSel]= max(0, min(ROUND(dpoint.x), 255));
		y[nSharpness_Strength][m_nPtSel] = max(0, min(ROUND(dpoint.y), 255));
		aPREDLTIx[m_nPtSel] = x[nSharpness_Strength][m_nPtSel];//max(0, min(ROUND(dpoint.x), 255));
		aPREDLTIy[m_nPtSel] = y[nSharpness_Strength][m_nPtSel] ;//max(0, min(ROUND(dpoint.y), 255));


		ComputeXY();
		Data_SetValueToDlgItem(0xff,TRUE);

		CMemDCEx MemDC_IDC_FRAME_PRE_DLTI(GetDlgItem(IDC_FRAME_PRE_DLTI));
		DrawBG(MemDC_IDC_FRAME_PRE_DLTI);
		DrawFG(MemDC_IDC_FRAME_PRE_DLTI);
	}
	n_UserUpdate=FALSE;
}

void PREDLTI::SelectPt_PREDLTI(CPoint point)
{
	CCalcDCValue calcDC(GetDlgItem(IDC_FRAME_PRE_DLTI));
	calcDC.SetCoord(-20, -20, 280, 280);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	int dTolerance = 10;
	int i;

	for (i = 0; i < 4; i++)
	{
		if (abs(aPREDLTIx[i]-dpoint.x)<dTolerance && abs(aPREDLTIy[i]-dpoint.y)<dTolerance)
		{
			m_nPtSel = i;
			m_bMouseDown_PREDLTI = TRUE;
			break;
		}
	}
	
}

void PREDLTI::OnBTNPREDLTIGetValue() 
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
		CMemDCEx MemDC_IDC_FRAME_PRE_DLTI(GetDlgItem(IDC_FRAME_PRE_DLTI));
		DrawBG(MemDC_IDC_FRAME_PRE_DLTI);
		DrawFG(MemDC_IDC_FRAME_PRE_DLTI);
	}	
}

void PREDLTI::Data_SetValueToHW(int nCtrlID,int bSetAll)
{
	if (!g_CFrmConnect->m_bTvConnect) 
	{
		ShowMessageBox("Please Connect TV first!!"); 
		return;
	}
	int bRet = g_CFrmConnect->m_pfWriteTuningModule(E_PREDLTI, BSL_CMD_WRITE_TUNING_MODULE, &m_PreDLTIReg, sizeof(PRE_DLTI_REG));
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

void PREDLTI::OnBTNPREDLTIWriteToTV() 
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please Connect TV first!!", MB_ICONERROR);
		return;
	}
	Data_SetValueToHW(0xff,TRUE);
	SetValuetoTableVar();
}

void PREDLTI::Data_SetValueToDlgItem(int nCtrlID,int bSetAll)
{
	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_GAIN0 || nCtrlID==IDC_EDIT_PREDLTI_GAIN0 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_PREDLTI_GAIN0,m_PreDLTIReg.modePara.nGain_0);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_GAIN0))->SetScrollPos(m_PreDLTIReg.modePara.nGain_0);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_GAIN1 || nCtrlID==IDC_EDIT_PREDLTI_GAIN1 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_PREDLTI_GAIN1,m_PreDLTIReg.modePara.nGain_1);   
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_GAIN1))->SetScrollPos(m_PreDLTIReg.modePara.nGain_1);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_GAIN2 || nCtrlID==IDC_EDIT_PREDLTI_GAIN2 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_PREDLTI_GAIN2,m_PreDLTIReg.modePara.nGain_2);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_GAIN2))->SetScrollPos(m_PreDLTIReg.modePara.nGain_2);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_TH0 || nCtrlID==IDC_EDIT_PREDLTI_TH0 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_PREDLTI_TH0,m_PreDLTIReg.modePara.nTh0);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_TH0))->SetScrollPos(m_PreDLTIReg.modePara.nTh0);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_TH1 || nCtrlID==IDC_EDIT_PREDLTI_TH1 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_PREDLTI_TH1,m_PreDLTIReg.modePara.nTh1);  
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_TH1))->SetScrollPos(m_PreDLTIReg.modePara.nTh1);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_SLOPE0 || nCtrlID==IDC_EDIT_PREDLTI_SLOPE0 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_PREDLTI_SLOPE0,m_PreDLTIReg.modePara.nSlope0);  
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_SLOPE0))->SetScrollPos(m_PreDLTIReg.modePara.nSlope0);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_SLOPE1 || nCtrlID==IDC_EDIT_PREDLTI_SLOPE1 || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_PREDLTI_SLOPE1,m_PreDLTIReg.modePara.nSlope1); 
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_SLOPE1))->SetScrollPos(m_PreDLTIReg.modePara.nSlope1);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_SCALE || nCtrlID==IDC_EDIT_SCALE || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_SCALE ,m_PreDLTIReg.para.nScale);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_SCALE))->SetScrollPos(m_PreDLTIReg.para.nScale);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_GAINTAP || nCtrlID==IDC_EDIT_GAIN_TAP || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_GAIN_TAP ,m_PreDLTIReg.para.nGainTap);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_GAINTAP))->SetScrollPos(m_PreDLTIReg.para.nGainTap);
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_SHOOTTAP || nCtrlID==IDC_EDIT_SHOOT_TAP || bSetAll)
	{
		SetDlgItemInt(IDC_EDIT_SHOOT_TAP ,m_PreDLTIReg.para.nShootTap);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PREDLTI_SHOOTTAP))->SetScrollPos(m_PreDLTIReg.para.nShootTap);
	}
	if(nCtrlID==IDC_CHECK_PreDLTI || bSetAll)
	{
		((CButton*)GetDlgItem(IDC_CHECK_PreDLTI))->SetCheck(m_PreDLTIReg.para.bPreDLTI_en);
	}
}

int PREDLTI::CheckBoundary(int Value)
{
	if(Value<0)
		return 0;
	else if(Value>255)
		return 255;
	else
		return Value;
}

void PREDLTI::Data_SetRelatedValue(int CtrlID,int Gap)
{
	int StrengthIndex;
	int SrcIdx = gPreDLTI->m_nPreDLTISrcIdxSel;

	for(StrengthIndex=1;StrengthIndex<3;StrengthIndex++)
	{
		if(StrengthIndex != nSharpness_Strength)
		{
			if(CtrlID==IDC_SCROLLBAR_PREDLTI_GAIN0)
				gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][StrengthIndex].nGain_0 = CheckBoundary(gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][StrengthIndex].nGain_0+Gap);
			else if(CtrlID==IDC_SCROLLBAR_PREDLTI_GAIN1)
				gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][StrengthIndex].nGain_1 = CheckBoundary(gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][StrengthIndex].nGain_1+Gap);
			else if(CtrlID==IDC_SCROLLBAR_PREDLTI_GAIN2)
				gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][StrengthIndex].nGain_2 = CheckBoundary(gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][StrengthIndex].nGain_2+Gap);
			else if(CtrlID==IDC_SCROLLBAR_PREDLTI_TH0)
				gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][StrengthIndex].nTh0 = CheckBoundary(gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][StrengthIndex].nTh0+Gap);
			else if(CtrlID==IDC_SCROLLBAR_PREDLTI_TH1)
				gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][StrengthIndex].nTh1 = CheckBoundary(gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][StrengthIndex].nTh1+Gap);
			else if(CtrlID==IDC_SCROLLBAR_PREDLTI_SLOPE0)
				gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][StrengthIndex].nSlope0 = CheckBoundary(gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][StrengthIndex].nSlope0+Gap);
			else if(CtrlID==IDC_SCROLLBAR_PREDLTI_SLOPE1)
				gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][StrengthIndex].nSlope1 = CheckBoundary(gPreDLTI->m_PRE_DLTI_DATA[SrcIdx][StrengthIndex].nSlope1+Gap);
		}
	}
}

void PREDLTI::Data_SetScrollItemToValue(int nCtrlID,int nValue)
{
	CScrollBar *pScrollBar = ((CScrollBar*)GetDlgItem(nCtrlID));
	int OriginValue,AfterValue=nValue;

	if(pScrollBar==NULL)
	{
		ShowMessageBox("Wrong Control ID: %d",nCtrlID);
		return;
	}

	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_SCALE)
	{
		OriginValue = m_PreDLTIReg.para.nScale;
		m_PreDLTIReg.para.nScale=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_GAINTAP)
	{
		OriginValue = m_PreDLTIReg.para.nGainTap;
		m_PreDLTIReg.para.nGainTap=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_SHOOTTAP)
	{
		OriginValue = m_PreDLTIReg.para.nShootTap;
		m_PreDLTIReg.para.nShootTap=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_GAIN0)
	{
		OriginValue = m_PreDLTIReg.modePara.nGain_0;
		m_PreDLTIReg.modePara.nGain_0=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_GAIN1)
	{
		OriginValue = m_PreDLTIReg.modePara.nGain_1;
		m_PreDLTIReg.modePara.nGain_1=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_GAIN2)
	{
		OriginValue = m_PreDLTIReg.modePara.nGain_2;
		m_PreDLTIReg.modePara.nGain_2=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_TH0)
	{
		OriginValue = m_PreDLTIReg.modePara.nTh0;
		m_PreDLTIReg.modePara.nTh0=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_TH1)
	{
		OriginValue = m_PreDLTIReg.modePara.nTh1;
		m_PreDLTIReg.modePara.nTh1=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_SLOPE0)
	{
		OriginValue = m_PreDLTIReg.modePara.nSlope0;
		m_PreDLTIReg.modePara.nSlope0=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_PREDLTI_SLOPE1)
	{
		OriginValue = m_PreDLTIReg.modePara.nSlope1;
		m_PreDLTIReg.modePara.nSlope1=nValue;
	}

	if(m_bRelated && n_UserUpdate==FALSE)
		Data_SetRelatedValue(nCtrlID,AfterValue-OriginValue);
}

void PREDLTI::Data_SetDlgItemToValue(int nCtrlID,int bSetAll)
{
	if(nCtrlID==IDC_EDIT_PREDLTI_GAIN0 || bSetAll)
		m_PreDLTIReg.modePara.nGain_0=GetDlgItemInt(IDC_EDIT_PREDLTI_GAIN0); 
	if(nCtrlID==IDC_EDIT_PREDLTI_GAIN1 || bSetAll)
		m_PreDLTIReg.modePara.nGain_1=GetDlgItemInt(IDC_EDIT_PREDLTI_GAIN1);   
	if(nCtrlID==IDC_EDIT_PREDLTI_GAIN2 || bSetAll)
		m_PreDLTIReg.modePara.nGain_2=GetDlgItemInt(IDC_EDIT_PREDLTI_GAIN2);
	if(nCtrlID==IDC_EDIT_PREDLTI_TH0 || bSetAll)
		m_PreDLTIReg.modePara.nTh0=GetDlgItemInt(IDC_EDIT_PREDLTI_TH0);
	if(nCtrlID==IDC_EDIT_PREDLTI_TH1 || bSetAll)
		m_PreDLTIReg.modePara.nTh1=GetDlgItemInt(IDC_EDIT_PREDLTI_TH1);  
	if(nCtrlID==IDC_EDIT_PREDLTI_SLOPE0 || bSetAll)
		m_PreDLTIReg.modePara.nSlope0=GetDlgItemInt(IDC_EDIT_PREDLTI_SLOPE0);  
	if(nCtrlID==IDC_EDIT_PREDLTI_SLOPE1 || bSetAll)
		m_PreDLTIReg.modePara.nSlope1=GetDlgItemInt(IDC_EDIT_PREDLTI_SLOPE1); 
	if(nCtrlID==IDC_EDIT_SCALE || bSetAll)
		m_PreDLTIReg.para.nScale=GetDlgItemInt(IDC_EDIT_SCALE);
	if(nCtrlID==IDC_EDIT_GAIN_TAP || bSetAll)
		m_PreDLTIReg.para.nGainTap=GetDlgItemInt(IDC_EDIT_GAIN_TAP);
	if(nCtrlID==IDC_EDIT_SHOOT_TAP || bSetAll)
		m_PreDLTIReg.para.nShootTap=GetDlgItemInt(IDC_EDIT_SHOOT_TAP);
	if(nCtrlID==IDC_CHECK_PreDLTI || bSetAll)
		m_PreDLTIReg.para.bPreDLTI_en=((CButton*)GetDlgItem(IDC_CHECK_PreDLTI))->GetCheck();
}

void PREDLTI::UI_ComputeRelatedAddr(int ScrollID)
{
	if(ScrollID==IDC_SCROLLBAR_PREDLTI_GAIN0 || ScrollID==IDC_SCROLLBAR_PREDLTI_GAIN1 || ScrollID==IDC_SCROLLBAR_PREDLTI_TH0)
	{
		Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDLTI_SLOPE0,ComputeSlope(nP1-m_PreDLTIReg.modePara.nTh0,(m_PreDLTIReg.modePara.nGain_1-m_PreDLTIReg.modePara.nGain_0)<<6));
		Data_SetValueToDlgItem(IDC_SCROLLBAR_PREDLTI_SLOPE0,FALSE);
		SetUIVariable();
	}
	if(ScrollID==IDC_SCROLLBAR_PREDLTI_GAIN2 || ScrollID==IDC_SCROLLBAR_PREDLTI_GAIN1 || ScrollID==IDC_SCROLLBAR_PREDLTI_TH1)
	{
		Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDLTI_SLOPE1,ComputeSlope(nP3-m_PreDLTIReg.modePara.nTh1,(m_PreDLTIReg.modePara.nGain_1-m_PreDLTIReg.modePara.nGain_2)<<6));
		Data_SetValueToDlgItem(IDC_SCROLLBAR_PREDLTI_SLOPE1,FALSE);
		SetUIVariable();
	}
	if(ScrollID==IDC_SCROLLBAR_PREDLTI_SLOPE0)
	{
		nP1=ComputeX1FromSlope(m_PreDLTIReg.modePara.nSlope0,m_PreDLTIReg.modePara.nTh0,(m_PreDLTIReg.modePara.nGain_1-m_PreDLTIReg.modePara.nGain_0)<<6);
		SetUIVariable();
	}
	if(ScrollID==IDC_SCROLLBAR_PREDLTI_SLOPE1)
	{
		nP3=ComputeX1FromSlope(m_PreDLTIReg.modePara.nSlope1,m_PreDLTIReg.modePara.nTh1,(m_PreDLTIReg.modePara.nGain_1-m_PreDLTIReg.modePara.nGain_2)<<6);
		SetUIVariable();
	}
}

void PREDLTI::OnBUTTONSetIndex() 
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_CMB_PREDCTI_SrcSel);
	int nIndex = GetDlgItemInt(IDC_EDIT_index);

	if (nIndex >= MAP_SRCINDEX_MAX_NUM)
	{
		AfxMessageBox("we only have 0~7 tables!! retry again.");
		return;
	}
	m_bySrcIndex[m_nPreDLTISrcSel] = nIndex;
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nPreDLTISrcSel);
	
}

void PREDLTI::OnBtnApplyTo() 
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
				if (i == m_nPreDLTISrcIdxSel) continue;
				memcpy(&m_PRE_DLTI_DATA[i],&m_PRE_DLTI_DATA[m_nPreDLTISrcIdxSel],sizeof(PRE_DLTI_DATA)*STRENGTH_INDEX_NUM);
				memcpy(&m_PRE_DLTI_DATA2[i],&m_PRE_DLTI_DATA2[m_nPreDLTISrcIdxSel],sizeof(PRE_DLTI_DATA2));
			}
		}
		else
		{
			memcpy(&m_PRE_DLTI_DATA[nIndex],&m_PRE_DLTI_DATA[m_nPreDLTISrcIdxSel],sizeof(PRE_DLTI_DATA)*STRENGTH_INDEX_NUM);
			memcpy(&m_PRE_DLTI_DATA2[nIndex],&m_PRE_DLTI_DATA2[m_nPreDLTISrcIdxSel],sizeof(PRE_DLTI_DATA2));
		}
	}
	
}

void PREDLTI::OnBtnReset() 
{
	SetTableValueToDefault(m_nPreDLTISrcIdxSel);
	InitVarFromTable();
	Data_SetValueToDlgItem(0xff,TRUE);
	
	SetUIVariable();
	CMemDCEx MemDC_IDC_FRAME_PRE_DLTI(GetDlgItem(IDC_FRAME_PRE_DLTI));
	DrawBG(MemDC_IDC_FRAME_PRE_DLTI);
	DrawFG(MemDC_IDC_FRAME_PRE_DLTI);

	if(m_bSyncWithTV && g_CFrmConnect->m_bTvConnect) Data_SetValueToHW(0xff,TRUE);
	
}

void PREDLTI::UpdateDataToUI()
{
	InitVarFromTable();
	Data_SetValueToDlgItem(0xff,TRUE);
	
	SetUIVariable();
	CMemDCEx MemDC_IDC_FRAME_PRE_DLTI(GetDlgItem(IDC_FRAME_PRE_DLTI));
	DrawBG(MemDC_IDC_FRAME_PRE_DLTI);
	DrawFG(MemDC_IDC_FRAME_PRE_DLTI);
}

static void SetCoefValue(int value1,int value2,int value3)
{
	gPreDLTI->m_PreDLTIReg.para.nCoef_1 = value1;
	gPreDLTI->m_PreDLTIReg.para.nCoef_2 = value2;
	gPreDLTI->m_PreDLTIReg.para.nCoef_3 = value3;
	gPreDLTI->m_PRE_DLTI_DATA2[gPreDLTI->m_nPreDLTISrcIdxSel].nCoef_1=value1;
	gPreDLTI->m_PRE_DLTI_DATA2[gPreDLTI->m_nPreDLTISrcIdxSel].nCoef_2=value2;
	gPreDLTI->m_PRE_DLTI_DATA2[gPreDLTI->m_nPreDLTISrcIdxSel].nCoef_3=value3;
}

void SetDLTICoefValue(CComboBox* ModeStart,CComboBox* ModeEND)
{
	int StartValue = ModeStart->GetCurSel();
	int EndValue = ModeEND->GetCurSel();
	tap7Value SetValue={0};

	SetValue = Get7FilterRegValue(StartValue,EndValue);
	SetCoefValue(SetValue.value1,SetValue.value2,SetValue.value3);
}

BOOL PREDLTI::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	int j = m_nPreDLTISrcIdxSel;
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_PREDLTI_SRC_INDEX);
	
	switch (wNotify)
	{
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_PREDLTI_SRC_INDEX)
		{
			int nSel = pComboSrcIndex->GetCurSel();
			if (m_nPreDLTISrcIdxSel == nSel) break;
			m_nPreDLTISrcIdxSel = nSel;
			InitFromVIPTable(1);
			CMemDCEx MemDC_IDC_FRAME_PRE_DLTI(GetDlgItem(IDC_FRAME_PRE_DLTI));
			DrawBG(MemDC_IDC_FRAME_PRE_DLTI);
			DrawFG(MemDC_IDC_FRAME_PRE_DLTI);
		}
		else if (nCtrlID == IDC_CMB_PREDLTI_SrcSel)
		{
			m_nPreDLTISrcSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			SetDlgItemInt(IDC_EDIT_index, m_bySrcIndex[m_nPreDLTISrcSel]);
			
			InitFromVIPTable(1);
			CMemDCEx MemDC_IDC_FRAME_PRE_DLTI(GetDlgItem(IDC_FRAME_PRE_DLTI));
			DrawBG(MemDC_IDC_FRAME_PRE_DLTI);
			DrawFG(MemDC_IDC_FRAME_PRE_DLTI);
		}
		else if (nCtrlID == IDC_COMBO_PREDLTI_STRENGTH)
		{
			int nSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			if (nSharpness_Strength == nSel) break;
			nSharpness_Strength = nSel;
			m_preDLTI_Sharpness = nSel;
			//sprintf(szText,"nPreDCTIStrength=%d\n",nPreDCTI_Strength);
			int i;
			for(i=0;i<4;i++)
			{
				aPREDLTIx[i]=x[nSharpness_Strength][i];
				aPREDLTIy[i]=y[nSharpness_Strength][i];
			}
			m_PreDLTIReg.modePara.nTh0=x[nSharpness_Strength][0];
			m_PreDLTIReg.modePara.nGain_0=y[nSharpness_Strength][0];
			nP1=x[nSharpness_Strength][1];
			m_PreDLTIReg.modePara.nGain_1=y[nSharpness_Strength][1];
			m_PreDLTIReg.modePara.nTh1=x[nSharpness_Strength][2];
			m_PreDLTIReg.modePara.nGain_1=y[nSharpness_Strength][2];
			nP3=x[nSharpness_Strength][3];
			m_PreDLTIReg.modePara.nGain_2=y[nSharpness_Strength][3];
			m_PreDLTIReg.modePara.nSlope0 = gPreDLTI->m_PRE_DLTI_DATA[j][nSharpness_Strength].nSlope0;
			m_PreDLTIReg.modePara.nSlope1 = gPreDLTI->m_PRE_DLTI_DATA[j][nSharpness_Strength].nSlope1;
			Data_SetValueToDlgItem(0xff,TRUE);

			if(m_bSyncWithTV)
				Data_SetValueToHW(0xff,TRUE);

			CMemDCEx MemDC_IDC_FRAME_PRE_DLTI(GetDlgItem(IDC_FRAME_PRE_DLTI));
			DrawBG(MemDC_IDC_FRAME_PRE_DLTI);
			DrawFG(MemDC_IDC_FRAME_PRE_DLTI);
		}
		else if(nCtrlID == IDC_PRE_DLTI_MODE_START)
		{
			CComboBox* pComboDLTIModeStart = (CComboBox*)GetDlgItem(IDC_PRE_DLTI_MODE_START);
			CComboBox* pComboDLTIModeEND = (CComboBox*)GetDlgItem(IDC_PRE_DLTI_MODE_END);
			SetModeEndString(pComboDLTIModeStart,pComboDLTIModeEND);
			SetDLTICoefValue(pComboDLTIModeStart,pComboDLTIModeEND);
			if(m_bSyncWithTV)
			{
				Data_SetValueToHW(0xff,TRUE);
			}
		}
		else if(nCtrlID == IDC_PRE_DLTI_MODE_END)
		{
			CComboBox* pComboDLTIModeStart = (CComboBox*)GetDlgItem(IDC_PRE_DLTI_MODE_START);
			CComboBox* pComboDLTIModeEND = (CComboBox*)GetDlgItem(IDC_PRE_DLTI_MODE_END);
			SetDLTICoefValue(pComboDLTIModeStart,pComboDLTIModeEND);
			if(m_bSyncWithTV)
			{
				Data_SetValueToHW(0xff,TRUE);
			}
		}
		break;
	case BN_CLICKED:
		if(nCtrlID==IDC_CHK_PREDLTI_SYNC)
		{
			m_bSyncWithTV=((CButton*)GetDlgItem(IDC_CHK_PREDLTI_SYNC))->GetCheck();
			if(g_CFrmConnect->m_bTvConnect && m_bSyncWithTV) OnBTNPREDLTIWriteToTV();
		}
		else if(nCtrlID==IDC_CHECK_PreDLTI)
		{
			m_PreDLTIReg.para.bPreDLTI_en=((CButton*)GetDlgItem(IDC_CHECK_PreDLTI))->GetCheck();
			gPreDLTI->m_PRE_DLTI_DATA2[j].bPreDLTI_en=m_PreDLTIReg.para.bPreDLTI_en;
			if(m_bSyncWithTV) Data_SetValueToHW(IDC_CHECK_PreDLTI,FALSE);
		}
		else if(nCtrlID==IDC_CHECK_RELATED)
		{
			m_bRelated = ((CButton*)GetDlgItem(IDC_CHECK_RELATED))->GetCheck();
		}
		break;
	case CBN_DROPDOWN:
		if (nCtrlID == IDC_COMBO_PREDLTI_SRC_INDEX)
		{
			InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, TRUE);
			pComboSrcIndex->SetCurSel(m_nPreDLTISrcIdxSel);
			AutoSetComboWidth(pComboSrcIndex, this);
		}
		break;
	case CBN_CLOSEUP:
		if (nCtrlID == IDC_COMBO_PREDLTI_SRC_INDEX)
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

void PREDLTI::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int iPos = pScrollBar->GetScrollPos();
	int iID = pScrollBar->GetDlgCtrlID();
	int j = m_nPreDLTISrcIdxSel;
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
			CMemDCEx MemDC_IDC_FRAME_PRE_DLTI(GetDlgItem(IDC_FRAME_PRE_DLTI));
			DrawBG(MemDC_IDC_FRAME_PRE_DLTI);
			DrawFG(MemDC_IDC_FRAME_PRE_DLTI);
		}
		
		if(m_bSyncWithTV)
			Data_SetValueToHW(pScrollBar->GetDlgCtrlID(),FALSE);
	}
	
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL PREDLTI::OnInitDialog() 
{	
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_CMB_PREDLTI_SrcSel);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_PREDLTI_SRC_INDEX);
	
	CDialog::OnInitDialog();
	m_nPtSel=0;
	m_bMouseDown_PREDLTI = FALSE;
	m_bKeyEnter=FALSE;
	nSharpness_Strength=m_preDLTI_Sharpness;
		
	GetDlgItem(IDC_FRAME_PRE_DLTI)->GetWindowRect(&m_rect_PREDLTI);
	this->ScreenToClient(&m_rect_PREDLTI);
	((CComboBox*)GetDlgItem(IDC_COMBO_PREDLTI_STRENGTH))->SetCurSel(nSharpness_Strength);
	SetScrollRange();
	InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
	pComboSrcIndex->SetCurSel(m_nPreDLTISrcIdxSel);
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nPreDLTISrcSel);
	SetDlgItemInt(IDC_EDIT_index, m_bySrcIndex[m_nPreDLTISrcSel]);
	InitFromVIPTable(TRUE);
	SetDLTIModeComboBox();
	((CButton*)GetDlgItem(IDC_CHECK_RELATED))->SetCheck(m_bRelated);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void PREDLTI::SetDLTIModeComboBox()
{
	CComboBox* pComboDLTIModeStart = (CComboBox*)GetDlgItem(IDC_PRE_DLTI_MODE_START);
	CComboBox* pComboDLTIModeEND = (CComboBox*)GetDlgItem(IDC_PRE_DLTI_MODE_END);
	FilterMode mode;

	mode = Get7FilterMode(m_PreDLTIReg.para.nCoef_1,m_PreDLTIReg.para.nCoef_2,m_PreDLTIReg.para.nCoef_3);
	SetModeStartString(pComboDLTIModeStart);
	pComboDLTIModeStart->SetCurSel(mode.StartPos);
	SetModeEndString(pComboDLTIModeStart,pComboDLTIModeEND);
	pComboDLTIModeEND->SetCurSel(mode.EndPos);
	SetDLTICoefValue(pComboDLTIModeStart,pComboDLTIModeEND);
} 

void PREDLTI::UpdateHW()
{
	if(m_bMouseDown_PREDLTI || m_bKeyEnter)
	{
		if(m_bSyncWithTV)
		{
			Data_SetValueToHW(0xff,TRUE);
		}
		if(m_bKeyEnter)
		{
			m_bKeyEnter=false;
		}
	}
}

void PREDLTI::ComputeXY()
{
	Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDLTI_TH0,x[nSharpness_Strength][0]);
	Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDLTI_GAIN0,y[nSharpness_Strength][0]);
	nP1=x[nSharpness_Strength][1];//aPREDCTIx[1];
	Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDLTI_GAIN1,y[nSharpness_Strength][1]);
	Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDLTI_TH1,x[nSharpness_Strength][2]);
	nP3=x[nSharpness_Strength][3];//aPREDCTIx[3];
	Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDLTI_GAIN2,y[nSharpness_Strength][3]);
	
	if(m_PreDLTIReg.modePara.nTh0<0) Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDLTI_TH0,0);
	if(nP1<m_PreDLTIReg.modePara.nTh0) nP1=m_PreDLTIReg.modePara.nTh0;
	if(m_PreDLTIReg.modePara.nTh1<nP1) Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDLTI_TH1,nP1);
	if(nP3<m_PreDLTIReg.modePara.nTh1) nP3=m_PreDLTIReg.modePara.nTh1;
	if(nP3>255) nP3=255;
	
	if(m_PreDLTIReg.modePara.nGain_0>=m_PreDLTIReg.modePara.nGain_1) Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDLTI_GAIN0,m_PreDLTIReg.modePara.nGain_1);
	if(m_PreDLTIReg.modePara.nGain_2>=m_PreDLTIReg.modePara.nGain_1) Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDLTI_GAIN2,m_PreDLTIReg.modePara.nGain_1);
	
	if(nP1==m_PreDLTIReg.modePara.nTh0)
		Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDLTI_SLOPE0,0);
	else
		Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDLTI_SLOPE0,((m_PreDLTIReg.modePara.nGain_1-m_PreDLTIReg.modePara.nGain_0)<<6)/(nP1-m_PreDLTIReg.modePara.nTh0));
	
	if(m_PreDLTIReg.modePara.nTh1==nP3)
		Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDLTI_SLOPE1,0);
	else
		Data_SetScrollItemToValue(IDC_SCROLLBAR_PREDLTI_SLOPE1,((m_PreDLTIReg.modePara.nGain_1-m_PreDLTIReg.modePara.nGain_2)<<6)/(nP3-m_PreDLTIReg.modePara.nTh1));
	


	x[nSharpness_Strength][0]=m_PreDLTIReg.modePara.nTh0;
	y[nSharpness_Strength][0]=m_PreDLTIReg.modePara.nGain_0;
	x[nSharpness_Strength][1]=nP1;
	y[nSharpness_Strength][1]=m_PreDLTIReg.modePara.nGain_1;
	x[nSharpness_Strength][2]=m_PreDLTIReg.modePara.nTh1;
	y[nSharpness_Strength][2]=m_PreDLTIReg.modePara.nGain_1;
	x[nSharpness_Strength][3]=nP3;
	y[nSharpness_Strength][3]=m_PreDLTIReg.modePara.nGain_2;



	aPREDLTIx[0]=x[nSharpness_Strength][0];
	aPREDLTIy[0]=y[nSharpness_Strength][0];
	aPREDLTIx[1]=x[nSharpness_Strength][1];
	aPREDLTIy[1]=y[nSharpness_Strength][1];
	aPREDLTIx[2]=x[nSharpness_Strength][2];
	aPREDLTIy[2]=y[nSharpness_Strength][2];
	aPREDLTIx[3]=x[nSharpness_Strength][3];
	aPREDLTIy[3]=y[nSharpness_Strength][3];

}

void PREDLTI::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (m_rect_PREDLTI.PtInRect(point))
		MovePoint(point);	
	
	CDialog::OnMouseMove(nFlags, point);
}

BOOL PREDLTI::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->wParam==VK_RETURN)
	{
		m_bKeyEnter=TRUE;
		//AfxMessageBox("Enter key");
		Data_SetValueToDlgItem(0xff,TRUE);
		UpdateHW();
		SetValuetoTableVar();
		CMemDCEx MemDC_IDC_FRAME_PRE_DLTI(GetDlgItem(IDC_FRAME_PRE_DLTI));
		DrawBG(MemDC_IDC_FRAME_PRE_DLTI);
		DrawFG(MemDC_IDC_FRAME_PRE_DLTI);
		return true;
	}
	
	return CDialog::PreTranslateMessage(pMsg);
}

int PREDLTI::CheckReDraw(int CtrlID)
{
	int ret=FALSE;

	switch(CtrlID)
	{
		case IDC_SCROLLBAR_PREDLTI_GAIN0:
		case IDC_SCROLLBAR_PREDLTI_GAIN1:
		case IDC_SCROLLBAR_PREDLTI_GAIN2:
		case IDC_SCROLLBAR_PREDLTI_TH0:
		case IDC_SCROLLBAR_PREDLTI_TH1:
		case IDC_SCROLLBAR_PREDLTI_SLOPE0:
		case IDC_SCROLLBAR_PREDLTI_SLOPE1:
		{
			ret=TRUE;
			break;
		}
	}
	return ret;
}

void PREDLTI::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rect_PREDLTI.PtInRect(point))
		SelectPt_PREDLTI(point);
	
	CDialog::OnLButtonDown(nFlags, point);
}

void PREDLTI::OnLButtonUp(UINT nFlags, CPoint point) 
{
	UpdateHW();
	SetValuetoTableVar();
	m_bMouseDown_PREDLTI = FALSE;
	
	CDialog::OnLButtonUp(nFlags, point);
}

void PREDLTI::ExportXml(xml_node tab_node, int tabidx)
{
	//pre_dlti
	xml_node pre_dlti = tab_node.append_child("mode");
	pre_dlti.append_attribute("Name")="pre_dlti";
	
	//config
    xml_node config = pre_dlti.append_child("config");
	config.append_attribute("mode") = "all";
	
	xml_node pre_dlti_en = config.append_child("param");
	pre_dlti_en.append_attribute("Name") = "pre_dlti_en";
	pre_dlti_en.append_attribute("DecValue") = gPreDLTI->m_PRE_DLTI_DATA2[tabidx].bPreDLTI_en;
	
	xml_node coef_0 = config.append_child("param");
	coef_0.append_attribute("Name") = "coef_0";
	coef_0.append_attribute("DecValue") = gPreDLTI->m_PRE_DLTI_DATA2[tabidx].nCoef_1;
	
	xml_node coef_1 = config.append_child("param");
	coef_1.append_attribute("Name") = "coef_1";
	coef_1.append_attribute("DecValue") = gPreDLTI->m_PRE_DLTI_DATA2[tabidx].nCoef_2;
	
	xml_node coef_2 = config.append_child("param");
	coef_2.append_attribute("Name") = "coef_2";
	coef_2.append_attribute("DecValue") = gPreDLTI->m_PRE_DLTI_DATA2[tabidx].nCoef_3;
	
	xml_node scale = config.append_child("param");
	scale.append_attribute("Name") = "scale";
	scale.append_attribute("DecValue") = gPreDLTI->m_PRE_DLTI_DATA2[tabidx].nScale;
	
	xml_node gain_tap = config.append_child("param");
	gain_tap.append_attribute("Name") = "gain_tap";
	gain_tap.append_attribute("DecValue") = gPreDLTI->m_PRE_DLTI_DATA2[tabidx].nGainTap;
	
	xml_node shoot_tap = config.append_child("param");
	shoot_tap.append_attribute("Name") = "shoot_tap";
	shoot_tap.append_attribute("DecValue") = gPreDLTI->m_PRE_DLTI_DATA2[tabidx].nShootTap;
	
	for(int modeidx = 0; modeidx< 3; modeidx++)
	{
		config = pre_dlti.append_child("config");
		config.append_attribute("mode") = strengthlist[modeidx].c_str();
		
		xml_node gain_0 = config.append_child("param");
		gain_0.append_attribute("Name") = "gain_0";
		gain_0.append_attribute("DecValue") = gPreDLTI->m_PRE_DLTI_DATA[tabidx][modeidx].nGain_0;
		
		xml_node gain_1 = config.append_child("param");
		gain_1.append_attribute("Name") = "gain_1";
		gain_1.append_attribute("DecValue") = gPreDLTI->m_PRE_DLTI_DATA[tabidx][modeidx].nGain_1;
		
		xml_node gain_2 = config.append_child("param");
		gain_2.append_attribute("Name") = "gain_2";
		gain_2.append_attribute("DecValue") = gPreDLTI->m_PRE_DLTI_DATA[tabidx][modeidx].nGain_2;
		
		xml_node th_0 = config.append_child("param");
		th_0.append_attribute("Name") = "th_0";
		th_0.append_attribute("DecValue") = gPreDLTI->m_PRE_DLTI_DATA[tabidx][modeidx].nTh0;
		
		xml_node th_1 = config.append_child("param");
		th_1.append_attribute("Name") = "th_1";
		th_1.append_attribute("DecValue") = gPreDLTI->m_PRE_DLTI_DATA[tabidx][modeidx].nTh1;
		
		xml_node slp_0 = config.append_child("param");
		slp_0.append_attribute("Name") = "slp_0";
		slp_0.append_attribute("DecValue") = gPreDLTI->m_PRE_DLTI_DATA[tabidx][modeidx].nSlope0;
		
		xml_node slp_1 = config.append_child("param");
		slp_1.append_attribute("Name") = "slp_1";
		slp_1.append_attribute("DecValue") = gPreDLTI->m_PRE_DLTI_DATA[tabidx][modeidx].nSlope1;
	}

}

void PREDLTI::ImportXml(xml_node tab_node, int tabidx)
{
	//pre_dlti
	xml_node pre_dlti = tab_node.find_child_by_attribute("mode", "Name", "pre_dlti");

	//config
	xml_node config = pre_dlti.first_child();

	xml_node paramnode = config.first_child();
	gPreDLTI->m_PRE_DLTI_DATA2[tabidx].bPreDLTI_en = atoi(paramnode.attribute("DecValue").value());//pre_dlti_en

	paramnode = paramnode.next_sibling();
	gPreDLTI->m_PRE_DLTI_DATA2[tabidx].nCoef_1 = atoi(paramnode.attribute("DecValue").value());//coef_0

	paramnode = paramnode.next_sibling();
	gPreDLTI->m_PRE_DLTI_DATA2[tabidx].nCoef_2 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	gPreDLTI->m_PRE_DLTI_DATA2[tabidx].nCoef_3 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	gPreDLTI->m_PRE_DLTI_DATA2[tabidx].nScale = atoi(paramnode.attribute("DecValue").value());//scale
	
	paramnode = paramnode.next_sibling();
	gPreDLTI->m_PRE_DLTI_DATA2[tabidx].nGainTap = atoi(paramnode.attribute("DecValue").value());//gain_tap
	
    paramnode = paramnode.next_sibling();
	gPreDLTI->m_PRE_DLTI_DATA2[tabidx].nShootTap = atoi(paramnode.attribute("DecValue").value());//shoot_tap
	
	for(int modeidx = 0; modeidx< 3; modeidx++)
	{
		config = config.next_sibling();

		paramnode = config.first_child();
		gPreDLTI->m_PRE_DLTI_DATA[tabidx][modeidx].nGain_0 = atoi(paramnode.attribute("DecValue").value());//gain_0

		paramnode = paramnode.next_sibling();
		gPreDLTI->m_PRE_DLTI_DATA[tabidx][modeidx].nGain_1 = atoi(paramnode.attribute("DecValue").value());//gain_1

		paramnode = paramnode.next_sibling();
		gPreDLTI->m_PRE_DLTI_DATA[tabidx][modeidx].nGain_2 = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPreDLTI->m_PRE_DLTI_DATA[tabidx][modeidx].nTh0 = atoi(paramnode.attribute("DecValue").value());//th_0
			
		paramnode = paramnode.next_sibling();
		gPreDLTI->m_PRE_DLTI_DATA[tabidx][modeidx].nTh1 = atoi(paramnode.attribute("DecValue").value());//th_1

		paramnode = paramnode.next_sibling();
		gPreDLTI->m_PRE_DLTI_DATA[tabidx][modeidx].nSlope0 = atoi(paramnode.attribute("DecValue").value());//slp_0
			
		paramnode = paramnode.next_sibling();
		gPreDLTI->m_PRE_DLTI_DATA[tabidx][modeidx].nSlope1 = atoi(paramnode.attribute("DecValue").value());//slp_1
	}
}

