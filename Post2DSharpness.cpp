/*
*SPDX-FileContributor:  POST2DSHARPNESS implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "Post2DSharpness.h"
#include "SLRSharpnessDlg.h"
#include "SharpnessLib.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern int nSharpness_Strength;
extern POST2DSHARPNESS *gPost2DSharp;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// POST2DSHARPNESS dialog


POST2DSHARPNESS::POST2DSHARPNESS(CWnd* pParent /*=NULL*/)
	: CDialog(POST2DSHARPNESS::IDD, pParent)
{
	gPost2DSharp = (POST2DSHARPNESS *)this;
	int i;

	c[0] = RGB(120,120,255);
	c[1] = RGB(255,0,0);
	c[2] = RGB(0,255,0);
	InitialMapSrcIndex(m_bySrcIndex);
	m_nPost2DSharpSrcSel = MAP_SRC_DTV_SD;
	m_nPost2DSharpSrcIdxSel = m_bySrcIndex[m_nPost2DSharpSrcSel];

	//{{AFX_DATA_INIT(POST2DSHARPNESS)
	m_Post2DReg.bPost2DSharpEn = FALSE;
	m_Post2DReg.typeLC[1].nFilterMode = 0;
	m_Post2DReg.typeLC[1].nGaintap = 0;
	m_Post2DReg.chromaPara.ncGain_0 = 0;
	m_Post2DReg.chromaPara.ncGain_2 = 0;
	m_Post2DReg.typeLC[1].nScale = 0;
	m_Post2DReg.typeLC[1].nShoottap = 0;
	m_Post2DReg.chromaPara.ncSlope1 = 0;
	m_Post2DReg.chromaPara.ncTh0 = 0;
	m_Post2DReg.chromaPara.ncTh1 = 0;
	m_Post2DReg.lumaPara.nlUnderhootFactor = 0;
	m_Post2DReg.typeLC[0].nFilterMode = 0;
	m_Post2DReg.typeLC[0].nGaintap = 0;
	m_Post2DReg.lumaPara.nlNormalOvershoot = 0;
	m_Post2DReg.lumaPara.nlNormalUnderhoot = 0;
	m_Post2DReg.lumaPara.nlOvershootFactor = 0;
	m_Post2DReg.typeLC[0].nScale = 0;
	m_Post2DReg.typeLC[0].nShoottap = 0;
	m_Post2DReg.lumaPara.nlGain_0 = 0;
	m_Post2DReg.lumaPara.nlGain_2 = 0;
	m_Post2DReg.lumaPara.nlGain_1 = 0;
	m_Post2DReg.lumaPara.nlTh0 = 0;
	m_Post2DReg.lumaPara.nlTh1 = 0;
	m_Post2DReg.lumaPara.nlSlope1 = 0;
	m_Post2DReg.chromaPara.ncGain_1 = 0;
	m_Post2DReg.chromaPara.ncSlope0 = 0;
	m_Post2DReg.lumaPara.nlSlope0 = 0;
	m_bSyncWithTV = FALSE;
	m_bRelated = false;
	n_UserUpdate = FALSE;
	m_Post2D_Sharpness = 1;
	m_bMemc = FALSE;
	memset(&m_Post2DReg,0,sizeof(m_Post2DReg));
	//}}AFX_DATA_INIT


	//initial value
	for(i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
	{
		SetTableValueToDefault(i);
	}
}


void POST2DSHARPNESS::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(POST2DSHARPNESS)
	DDX_Check(pDX, IDC_CHECK_POST2D_SHARPNESS_ENABLE, m_Post2DReg.bPost2DSharpEn);
	DDX_Text(pDX, IDC_EDIT_CHROMA_FILTER_MODE, m_Post2DReg.typeLC[1].nFilterMode);
	DDX_Text(pDX, IDC_EDIT_CHROMA_GAIN_TAP, m_Post2DReg.typeLC[1].nGaintap);
	DDX_Text(pDX, IDC_EDIT_CHROMA_GAIN0, m_Post2DReg.chromaPara.ncGain_0);
	DDX_Text(pDX, IDC_EDIT_CHROMA_GAIN2, m_Post2DReg.chromaPara.ncGain_2);
	DDX_Text(pDX, IDC_EDIT_CHROMA_SCALE, m_Post2DReg.typeLC[1].nScale);
	DDX_Text(pDX, IDC_EDIT_CHROMA_SHOOT_TAP, m_Post2DReg.typeLC[1].nShoottap);
	DDX_Text(pDX, IDC_EDIT_CHROMA_SLOPE1, m_Post2DReg.chromaPara.ncSlope1);
	DDX_Text(pDX, IDC_EDIT_CHROMA_TH0, m_Post2DReg.chromaPara.ncTh0);
	DDX_Text(pDX, IDC_EDIT_CHROMA_TH1, m_Post2DReg.chromaPara.ncTh1);
	DDX_Text(pDX, IDC_EDIT_LUMA_FILTER_MODE, m_Post2DReg.typeLC[0].nFilterMode);
	DDX_Text(pDX, IDC_EDIT_LUMA_GAIN_TAP, m_Post2DReg.typeLC[0].nGaintap);
	DDX_Text(pDX, IDC_EDIT_LUMA_NORMAL_OVER_SHOOT, m_Post2DReg.lumaPara.nlNormalOvershoot);
	DDX_Text(pDX, IDC_EDIT_LUMA_NORMAL_UNDER_SHOOT, m_Post2DReg.lumaPara.nlNormalUnderhoot);
	DDX_Text(pDX, IDC_EDIT_LUMA_OVERSHOOT_FACTOR, m_Post2DReg.lumaPara.nlOvershootFactor);
	DDX_Text(pDX, IDC_EDIT_LUMA_SCALE, m_Post2DReg.typeLC[0].nScale);
	DDX_Text(pDX, IDC_EDIT_LUMA_SHOOT_TAP, m_Post2DReg.typeLC[0].nShoottap);
	DDX_Text(pDX, IDC_EDIT_LUMA_GAIN0, m_Post2DReg.lumaPara.nlGain_0);
	DDX_Text(pDX, IDC_EDIT_LUMA_GAIN2, m_Post2DReg.lumaPara.nlGain_2);
	DDX_Text(pDX, IDC_EDIT_LUMA_GAIN1, m_Post2DReg.lumaPara.nlGain_1);
	DDX_Text(pDX, IDC_EDIT_LUMA_TH0, m_Post2DReg.lumaPara.nlTh0);
	DDX_Text(pDX, IDC_EDIT_LUMA_TH1, m_Post2DReg.lumaPara.nlTh1);
	DDX_Text(pDX, IDC_EDIT_LUMA_SLOPE1, m_Post2DReg.lumaPara.nlSlope1);
	DDX_Text(pDX, IDC_EDIT_CHROMA_GAIN1, m_Post2DReg.chromaPara.ncGain_1);
	DDX_Text(pDX, IDC_EDIT_CHROMA_SLOPE0, m_Post2DReg.chromaPara.ncSlope0);
	DDX_Text(pDX, IDC_EDIT_LUMA_SLOPE0, m_Post2DReg.lumaPara.nlSlope0);
	DDX_Check(pDX, IDC_CHK_POST2DSHARP_SYNC, m_bSyncWithTV);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(POST2DSHARPNESS, CDialog)
	//{{AFX_MSG_MAP(POST2DSHARPNESS)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_BUTTON_POST2DSHARP_SetIndex2, OnBUTTONPOST2DSHARPSetIndex2)
	ON_BN_CLICKED(IDC_BTN_POST2DSHARP_GETFROMTV, OnBtnPost2DSharpGetFromTV)
	ON_BN_CLICKED(IDC_BTN_POST2DSHARP_WriteToTV, OnBtnPost2DSharpWriteToTV)
	ON_BN_CLICKED(IDC_BTN_RESET, OnBtnReset)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO, OnBtnApplyTo)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// POST2DSHARPNESS message handlers


void POST2DSHARPNESS::SetScrollRange()
{
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_lFilterMode))->SetScrollRange(0, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_lScale))->SetScrollRange(0, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_lGainTap))->SetScrollRange(0, 1, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_cFilterMode))->SetScrollRange(0, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_cScale))->SetScrollRange(0, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_cGainTap))->SetScrollRange(0, 1, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_lShootTap))->SetScrollRange(0, 1, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_cShootTap))->SetScrollRange(0, 1, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_lNOVSHT))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_lNUNSHT))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_lOVSHT_FAC))->SetScrollRange(0, 7, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_lUNSHT_FAC))->SetScrollRange(0, 7, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CHROMA_GAIN0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CHROMA_GAIN1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CHROMA_GAIN2))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CHROMA_TH0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CHROMA_TH1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CHROMA_SLOPE0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CHROMA_SLOPE1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LUMA_GAIN0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LUMA_GAIN1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LUMA_GAIN2))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LUMA_TH0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LUMA_TH1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LUMA_SLOPE0))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LUMA_SLOPE1))->SetScrollRange(0, 255, TRUE);
}

void POST2DSHARPNESS::SetTableValueToDefault(int TableIdx)
{
	gPost2DSharp->bPost2DSharp_en[TableIdx] = 1;

	for(int j=0; j<STRENGTH_INDEX_NUM; j++)
	{
		gPost2DSharp->m_Post2DSharpLuma[TableIdx][j].nlGain_0 = 64;
		gPost2DSharp->m_Post2DSharpLuma[TableIdx][j].nlGain_1 = 128;
		gPost2DSharp->m_Post2DSharpLuma[TableIdx][j].nlGain_2 = 128;
		gPost2DSharp->m_Post2DSharpLuma[TableIdx][j].nlTh0= 16;
		gPost2DSharp->m_Post2DSharpLuma[TableIdx][j].nlTh1= 180;
		gPost2DSharp->m_Post2DSharpLuma[TableIdx][j].nlSlope0 = 100;
		gPost2DSharp->m_Post2DSharpLuma[TableIdx][j].nlSlope1 = 100;
		gPost2DSharp->m_Post2DSharpLuma[TableIdx][j].nlNormalOvershoot = 64;
		gPost2DSharp->m_Post2DSharpLuma[TableIdx][j].nlNormalUnderhoot = 64;
		gPost2DSharp->m_Post2DSharpLuma[TableIdx][j].nlOvershootFactor = 3;
		gPost2DSharp->m_Post2DSharpLuma[TableIdx][j].nlUnderhootFactor = 3;

		gPost2DSharp->m_Post2DSharpChroma[TableIdx][j].ncGain_0 = 64;
		gPost2DSharp->m_Post2DSharpChroma[TableIdx][j].ncGain_1 = 128;
		gPost2DSharp->m_Post2DSharpChroma[TableIdx][j].ncGain_2 = 128;
		gPost2DSharp->m_Post2DSharpChroma[TableIdx][j].ncTh0 = 16;
		gPost2DSharp->m_Post2DSharpChroma[TableIdx][j].ncTh1 = 180;
		gPost2DSharp->m_Post2DSharpChroma[TableIdx][j].ncSlope0 = 100;
		gPost2DSharp->m_Post2DSharpChroma[TableIdx][j].ncSlope1 = 100;
	}
	gPost2DSharp->m_Post2DSharpPara[TableIdx][0].nFilterMode = 0;
	gPost2DSharp->m_Post2DSharpPara[TableIdx][0].nScale = 2;
	gPost2DSharp->m_Post2DSharpPara[TableIdx][0].nGaintap = 1;
	gPost2DSharp->m_Post2DSharpPara[TableIdx][0].nShoottap = 0;
	gPost2DSharp->m_Post2DSharpPara[TableIdx][1].nFilterMode = 0;
	gPost2DSharp->m_Post2DSharpPara[TableIdx][1].nScale = 1;
	gPost2DSharp->m_Post2DSharpPara[TableIdx][1].nGaintap = 1;
	gPost2DSharp->m_Post2DSharpPara[TableIdx][1].nShoottap = 0;

	SetTableToMemc(TRUE);
	SetTableToMemc(FALSE);
}

BOOL POST2DSHARPNESS::OnInitDialog() 
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_POST2DSHARP_SrcSel);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_POST2DSHARP_SRC_INDEX);

	CDialog::OnInitDialog();
	m_bKeyEnter=FALSE;
	bChroma=1;
	bLuma=0;
	m_bMouseDown_2DLUMA=false;
	m_bMouseDown_2DCHROMA=false;
	nSharpness_Strength=m_Post2D_Sharpness;
	SetScrollRange();
	//LUMA CURVE
	GetDlgItem(IDC_FRAME_LUMA_SHARPNESS_GAIN_CURVE)->GetWindowRect(&m_rect_2DSharpLUMA);
	this->ScreenToClient(&m_rect_2DSharpLUMA);
	GetDlgItem(IDC_FRAME_CHROMA_SHARPNESS_GAIN_CURVE)->GetWindowRect(&m_rect_2DSharpCHROMA);
	this->ScreenToClient(&m_rect_2DSharpCHROMA);

	((CComboBox*)GetDlgItem(IDC_COMBO_POST2DSHARP_STRENGTH))->SetCurSel(nSharpness_Strength);
	
	InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
	pComboSrcIndex->SetCurSel(m_nPost2DSharpSrcIdxSel);
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nPost2DSharpSrcSel);
	SetDlgItemInt(IDC_EDIT_POST2DSHARP_index, m_bySrcIndex[m_nPost2DSharpSrcSel]);

	InitFromVIPTable(1);	
	((CButton*)GetDlgItem(IDC_CHECK_RELATED))->SetCheck(m_bRelated);
	((CButton*)GetDlgItem(IDC_CHECK_MEMC_POST_2D))->SetCheck(m_bMemc);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


static void SetValuetoTableVar()
{
	int j = gPost2DSharp->m_nPost2DSharpSrcIdxSel;
	gPost2DSharp->m_Post2DSharpChroma[j][nSharpness_Strength].ncGain_0=gPost2DSharp->m_Post2DReg.chromaPara.ncGain_0;
	gPost2DSharp->m_Post2DSharpChroma[j][nSharpness_Strength].ncGain_1=gPost2DSharp->m_Post2DReg.chromaPara.ncGain_1;
	gPost2DSharp->m_Post2DSharpChroma[j][nSharpness_Strength].ncGain_2=gPost2DSharp->m_Post2DReg.chromaPara.ncGain_2;
	gPost2DSharp->m_Post2DSharpChroma[j][nSharpness_Strength].ncTh0=gPost2DSharp->m_Post2DReg.chromaPara.ncTh0;
	gPost2DSharp->m_Post2DSharpChroma[j][nSharpness_Strength].ncTh1=gPost2DSharp->m_Post2DReg.chromaPara.ncTh1;
	gPost2DSharp->m_Post2DSharpChroma[j][nSharpness_Strength].ncSlope0=gPost2DSharp->m_Post2DReg.chromaPara.ncSlope0;
	gPost2DSharp->m_Post2DSharpChroma[j][nSharpness_Strength].ncSlope1=gPost2DSharp->m_Post2DReg.chromaPara.ncSlope1;

	gPost2DSharp->m_Post2DSharpPara[j][0].nScale=gPost2DSharp->m_Post2DReg.typeLC[0].nScale;
	gPost2DSharp->m_Post2DSharpPara[j][0].nGaintap=gPost2DSharp->m_Post2DReg.typeLC[0].nGaintap;
	gPost2DSharp->m_Post2DSharpPara[j][0].nShoottap=gPost2DSharp->m_Post2DReg.typeLC[0].nShoottap;
	gPost2DSharp->m_Post2DSharpPara[j][0].nFilterMode=gPost2DSharp->m_Post2DReg.typeLC[0].nFilterMode;
	gPost2DSharp->m_Post2DSharpPara[j][1].nScale=gPost2DSharp->m_Post2DReg.typeLC[1].nScale;
	gPost2DSharp->m_Post2DSharpPara[j][1].nGaintap=gPost2DSharp->m_Post2DReg.typeLC[1].nGaintap;
	gPost2DSharp->m_Post2DSharpPara[j][1].nShoottap=gPost2DSharp->m_Post2DReg.typeLC[1].nShoottap;
	gPost2DSharp->m_Post2DSharpPara[j][1].nFilterMode=gPost2DSharp->m_Post2DReg.typeLC[1].nFilterMode;

	gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlGain_0=gPost2DSharp->m_Post2DReg.lumaPara.nlGain_0;
	gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlGain_1=gPost2DSharp->m_Post2DReg.lumaPara.nlGain_1;
	gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlGain_2=gPost2DSharp->m_Post2DReg.lumaPara.nlGain_2;
	gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlTh0=gPost2DSharp->m_Post2DReg.lumaPara.nlTh0;
	gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlTh1=gPost2DSharp->m_Post2DReg.lumaPara.nlTh1;
	gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlSlope0=gPost2DSharp->m_Post2DReg.lumaPara.nlSlope0;
	gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlSlope1=gPost2DSharp->m_Post2DReg.lumaPara.nlSlope1;
	gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlNormalOvershoot=gPost2DSharp->m_Post2DReg.lumaPara.nlNormalOvershoot;
	gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlNormalUnderhoot=gPost2DSharp->m_Post2DReg.lumaPara.nlNormalUnderhoot;
	gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlOvershootFactor=gPost2DSharp->m_Post2DReg.lumaPara.nlOvershootFactor;
	gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlUnderhootFactor=gPost2DSharp->m_Post2DReg.lumaPara.nlUnderhootFactor;
	gPost2DSharp->bPost2DSharp_en[j]=gPost2DSharp->m_Post2DReg.bPost2DSharpEn;
}

static void SetTabletoUIValue()
{
	int j = gPost2DSharp->m_nPost2DSharpSrcIdxSel;
	gPost2DSharp->m_Post2DReg.bPost2DSharpEn=gPost2DSharp->bPost2DSharp_en[j];
	gPost2DSharp->m_Post2DReg.lumaPara.nlGain_0=gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlGain_0;
	gPost2DSharp->m_Post2DReg.lumaPara.nlGain_1=gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlGain_1;
	gPost2DSharp->m_Post2DReg.lumaPara.nlGain_2=gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlGain_2;
	gPost2DSharp->m_Post2DReg.lumaPara.nlTh0=gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlTh0;
	gPost2DSharp->m_Post2DReg.lumaPara.nlTh1=gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlTh1;
	gPost2DSharp->m_Post2DReg.lumaPara.nlSlope0=gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlSlope0;
	gPost2DSharp->m_Post2DReg.lumaPara.nlSlope1=gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlSlope1;
	gPost2DSharp->m_Post2DReg.lumaPara.nlNormalOvershoot=gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlNormalOvershoot; 
	gPost2DSharp->m_Post2DReg.lumaPara.nlNormalUnderhoot=gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlNormalUnderhoot; 
	gPost2DSharp->m_Post2DReg.lumaPara.nlOvershootFactor=gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlOvershootFactor; 
	gPost2DSharp->m_Post2DReg.lumaPara.nlUnderhootFactor=gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlUnderhootFactor;
	gPost2DSharp->m_Post2DReg.typeLC[0].nFilterMode=gPost2DSharp->m_Post2DSharpPara[j][0].nFilterMode;
	gPost2DSharp->m_Post2DReg.typeLC[0].nScale=gPost2DSharp->m_Post2DSharpPara[j][0].nScale;
	gPost2DSharp->m_Post2DReg.typeLC[0].nGaintap=gPost2DSharp->m_Post2DSharpPara[j][0].nGaintap;
	gPost2DSharp->m_Post2DReg.typeLC[0].nShoottap=gPost2DSharp->m_Post2DSharpPara[j][0].nShoottap; 

	gPost2DSharp->m_Post2DReg.chromaPara.ncGain_0=gPost2DSharp->m_Post2DSharpChroma[j][nSharpness_Strength].ncGain_0;
	gPost2DSharp->m_Post2DReg.chromaPara.ncGain_1=gPost2DSharp->m_Post2DSharpChroma[j][nSharpness_Strength].ncGain_1;
	gPost2DSharp->m_Post2DReg.chromaPara.ncGain_2=gPost2DSharp->m_Post2DSharpChroma[j][nSharpness_Strength].ncGain_2;
	gPost2DSharp->m_Post2DReg.chromaPara.ncTh0=gPost2DSharp->m_Post2DSharpChroma[j][nSharpness_Strength].ncTh0;
	gPost2DSharp->m_Post2DReg.chromaPara.ncTh1=gPost2DSharp->m_Post2DSharpChroma[j][nSharpness_Strength].ncTh1;
	gPost2DSharp->m_Post2DReg.chromaPara.ncSlope0=gPost2DSharp->m_Post2DSharpChroma[j][nSharpness_Strength].ncSlope0;
	gPost2DSharp->m_Post2DReg.chromaPara.ncSlope1=gPost2DSharp->m_Post2DSharpChroma[j][nSharpness_Strength].ncSlope1;
	gPost2DSharp->m_Post2DReg.typeLC[1].nFilterMode=gPost2DSharp->m_Post2DSharpPara[j][1].nFilterMode; 
	gPost2DSharp->m_Post2DReg.typeLC[1].nScale=gPost2DSharp->m_Post2DSharpPara[j][1].nScale; 
	gPost2DSharp->m_Post2DReg.typeLC[1].nGaintap=gPost2DSharp->m_Post2DSharpPara[j][1].nGaintap; 
	gPost2DSharp->m_Post2DReg.typeLC[1].nShoottap=gPost2DSharp->m_Post2DSharpPara[j][1].nShoottap;
}

void POST2DSHARPNESS::SetHWValuetoUIValue()
{
	int memc = m_bMemc ? 1 : 0;
	BOOL bRetMemc = g_CFrmConnect->m_pfWriteTuningModule(E_DPY_SHARPNESS_MEMC, BSL_CMD_WRITE_TUNING_MODULE, &memc, sizeof(memc));
	if (!bRetMemc)
	{
		AfxMessageBox("Write Post2D MEMC Failed!");
		return;
	}
	int bRet = g_CFrmConnect->m_pfReadTuningModule(E_POST2D, BSL_CMD_READ_TUNING_MODULE, &(gPost2DSharp->m_Post2DReg), sizeof(POST_2DSHARP_REG));
	if (bRet != sizeof(POST_2DSHARP_REG))
	{
		AfxMessageBox("Read Post2D Parameter Failed!");
		return;
	}
	else 
	{
		AfxMessageBox("Read Post2D Parameter Successed");
	}
}

void POST2DSHARPNESS::InitFromVIPTable(BOOL bFrom_VIP_Table)
{
	int j = m_nPost2DSharpSrcIdxSel;

	if(bFrom_VIP_Table)
	{
		SetTabletoUIValue();
	}
	else
	{
		SetHWValuetoUIValue();
	}

	SetUIRelatedVar();

	//UI_SetPicVariable(DrawChroma);

	Data_SetValueToDlgItem(0xff,TRUE);
	SetValuetoTableVar();
}
//aCHROMA2DSHARPx

void POST2DSHARPNESS::SetUIRelatedVar()
{
	m_Post2DReg.lumaPara.nlTh0=m_Post2DReg.lumaPara.nlTh0;
	m_Post2DReg.lumaPara.nlTh1=m_Post2DReg.lumaPara.nlTh1;

	nlP1 = ComputeX1FromSlope(m_Post2DReg.lumaPara.nlSlope0,m_Post2DReg.lumaPara.nlTh0,(m_Post2DReg.lumaPara.nlGain_1-m_Post2DReg.lumaPara.nlGain_0)<<6);
	nlP3 = ComputeX1FromSlope(m_Post2DReg.lumaPara.nlSlope1,m_Post2DReg.lumaPara.nlTh1,(m_Post2DReg.lumaPara.nlGain_1-m_Post2DReg.lumaPara.nlGain_2)<<6);

	UI_SetPicVariable(DrawLuma);

	m_Post2DReg.chromaPara.ncTh0=m_Post2DReg.chromaPara.ncTh0;
	m_Post2DReg.chromaPara.ncTh1=m_Post2DReg.chromaPara.ncTh1;

	ncP1 = ComputeX1FromSlope(m_Post2DReg.chromaPara.ncSlope0,m_Post2DReg.chromaPara.ncTh0,(m_Post2DReg.chromaPara.ncGain_1-m_Post2DReg.chromaPara.ncGain_0)<<6);
	ncP3 = ComputeX1FromSlope(m_Post2DReg.chromaPara.ncSlope1,m_Post2DReg.chromaPara.ncTh1,(m_Post2DReg.chromaPara.ncGain_1-m_Post2DReg.chromaPara.ncGain_2)<<6);

	UI_SetPicVariable(DrawChroma);
}

void POST2DSHARPNESS::Data_SetDlgItemToValue(int nCtrlID,int bSetAll)
{
	if(GetDlgItem(nCtrlID)==NULL && bSetAll==FALSE)
	{
		ShowMessageBox("Wrong Control ID: %d",nCtrlID);
		return;
	}

	if(nCtrlID==IDC_EDIT_CHROMA_GAIN0 || bSetAll)
		m_Post2DReg.chromaPara.ncGain_0=GetDlgItemInt(IDC_EDIT_CHROMA_GAIN0);
	if(nCtrlID==IDC_EDIT_CHROMA_GAIN1 || bSetAll)
		m_Post2DReg.chromaPara.ncGain_1=GetDlgItemInt(IDC_EDIT_CHROMA_GAIN1);
	if(nCtrlID==IDC_EDIT_CHROMA_GAIN2 || bSetAll)
		m_Post2DReg.chromaPara.ncGain_2=GetDlgItemInt(IDC_EDIT_CHROMA_GAIN2);
	if(nCtrlID==IDC_EDIT_CHROMA_TH0 || bSetAll)
		m_Post2DReg.chromaPara.ncTh0=GetDlgItemInt(IDC_EDIT_CHROMA_TH0); 
	if(nCtrlID==IDC_EDIT_CHROMA_TH1 || bSetAll)
		m_Post2DReg.chromaPara.ncTh1=GetDlgItemInt(IDC_EDIT_CHROMA_TH1);  
	if(nCtrlID==IDC_EDIT_CHROMA_SLOPE0 || bSetAll)
		m_Post2DReg.chromaPara.ncSlope0=GetDlgItemInt(IDC_EDIT_CHROMA_SLOPE0); 
	if(nCtrlID==IDC_EDIT_CHROMA_SLOPE1 || bSetAll)
		m_Post2DReg.chromaPara.ncSlope1=GetDlgItemInt(IDC_EDIT_CHROMA_SLOPE1);   
	if(nCtrlID==IDC_EDIT_CHROMA_FILTER_MODE || bSetAll)
		m_Post2DReg.typeLC[1].nFilterMode=GetDlgItemInt(IDC_EDIT_CHROMA_FILTER_MODE);
	if(nCtrlID==IDC_EDIT_CHROMA_SCALE || bSetAll)
		m_Post2DReg.typeLC[1].nScale=GetDlgItemInt(IDC_EDIT_CHROMA_SCALE);
	if(nCtrlID==IDC_EDIT_CHROMA_GAIN_TAP || bSetAll)
		m_Post2DReg.typeLC[1].nGaintap=GetDlgItemInt(IDC_EDIT_CHROMA_GAIN_TAP);
	if(nCtrlID==IDC_EDIT_CHROMA_SHOOT_TAP || bSetAll)
		m_Post2DReg.typeLC[1].nShoottap=GetDlgItemInt(IDC_EDIT_CHROMA_SHOOT_TAP);

	if(nCtrlID==IDC_EDIT_LUMA_GAIN0 || bSetAll)
		m_Post2DReg.lumaPara.nlGain_0=GetDlgItemInt(IDC_EDIT_LUMA_GAIN0);
	if(nCtrlID==IDC_EDIT_LUMA_GAIN1 || bSetAll)
		m_Post2DReg.lumaPara.nlGain_1=GetDlgItemInt(IDC_EDIT_LUMA_GAIN1); 
	if(nCtrlID==IDC_EDIT_LUMA_GAIN2 || bSetAll)
		m_Post2DReg.lumaPara.nlGain_2=GetDlgItemInt(IDC_EDIT_LUMA_GAIN2); 
	if(nCtrlID==IDC_EDIT_LUMA_TH0 || bSetAll)
		m_Post2DReg.lumaPara.nlTh0=GetDlgItemInt(IDC_EDIT_LUMA_TH0);
	if(nCtrlID==IDC_EDIT_LUMA_TH1 || bSetAll)
		m_Post2DReg.lumaPara.nlTh1=GetDlgItemInt(IDC_EDIT_LUMA_TH1);
	if(nCtrlID==IDC_EDIT_LUMA_SLOPE0 || bSetAll)
		m_Post2DReg.lumaPara.nlSlope0=GetDlgItemInt(IDC_EDIT_LUMA_SLOPE0);  
	if(nCtrlID==IDC_EDIT_LUMA_SLOPE1 || bSetAll)
		m_Post2DReg.lumaPara.nlSlope1=GetDlgItemInt(IDC_EDIT_LUMA_SLOPE1);
	if(nCtrlID==IDC_EDIT_LUMA_FILTER_MODE || bSetAll)
		m_Post2DReg.typeLC[0].nFilterMode=GetDlgItemInt(IDC_EDIT_LUMA_FILTER_MODE);
	if(nCtrlID==IDC_EDIT_LUMA_SCALE || bSetAll)
		m_Post2DReg.typeLC[0].nScale=GetDlgItemInt(IDC_EDIT_LUMA_SCALE);
	if(nCtrlID==IDC_EDIT_LUMA_GAIN_TAP || bSetAll)
		m_Post2DReg.typeLC[0].nGaintap=GetDlgItemInt(IDC_EDIT_LUMA_GAIN_TAP);
	if(nCtrlID==IDC_EDIT_LUMA_SHOOT_TAP || bSetAll)
		m_Post2DReg.typeLC[0].nShoottap=GetDlgItemInt(IDC_EDIT_LUMA_SHOOT_TAP);
	if(nCtrlID==IDC_EDIT_LUMA_NORMAL_OVER_SHOOT || bSetAll)
		m_Post2DReg.lumaPara.nlNormalOvershoot=GetDlgItemInt(IDC_EDIT_LUMA_NORMAL_OVER_SHOOT);
	if(nCtrlID==IDC_EDIT_LUMA_NORMAL_UNDER_SHOOT || bSetAll)
		m_Post2DReg.lumaPara.nlNormalUnderhoot=GetDlgItemInt(IDC_EDIT_LUMA_NORMAL_UNDER_SHOOT);
	if(nCtrlID==IDC_EDIT_LUMA_OVERSHOOT_FACTOR || bSetAll)
		m_Post2DReg.lumaPara.nlOvershootFactor=GetDlgItemInt(IDC_EDIT_LUMA_OVERSHOOT_FACTOR);
	if(nCtrlID==IDC_EDIT_LUMA_UNDERSHOOT_FACTOR || bSetAll)
		m_Post2DReg.lumaPara.nlUnderhootFactor=GetDlgItemInt(IDC_EDIT_LUMA_UNDERSHOOT_FACTOR);
}

int POST2DSHARPNESS::CheckBoundary(int Value)
{
	if(Value<0)
		return 0;
	else if(Value>255)
		return 255;
	else
		return Value;
}

void POST2DSHARPNESS::Data_SetRelatedValue(int CtrlID,int Gap)
{
	int StrengthIndex;
	int SrcIdx = m_nPost2DSharpSrcIdxSel;

	for(StrengthIndex=1;StrengthIndex<3;StrengthIndex++)
	{
		if(StrengthIndex != nSharpness_Strength)
		{
			if(CtrlID==IDC_SCROLLBAR_CHROMA_GAIN0)
				m_Post2DSharpChroma[SrcIdx][StrengthIndex].ncGain_0 = CheckBoundary(m_Post2DSharpChroma[SrcIdx][StrengthIndex].ncGain_0+Gap);
			else if(CtrlID==IDC_SCROLLBAR_CHROMA_GAIN1)
				m_Post2DSharpChroma[SrcIdx][StrengthIndex].ncGain_1 = CheckBoundary(m_Post2DSharpChroma[SrcIdx][StrengthIndex].ncGain_1+Gap);
			else if(CtrlID==IDC_SCROLLBAR_CHROMA_GAIN2)
				m_Post2DSharpChroma[SrcIdx][StrengthIndex].ncGain_2 = CheckBoundary(m_Post2DSharpChroma[SrcIdx][StrengthIndex].ncGain_2+Gap);
			else if(CtrlID==IDC_SCROLLBAR_CHROMA_TH0)
				m_Post2DSharpChroma[SrcIdx][StrengthIndex].ncTh0 = CheckBoundary(m_Post2DSharpChroma[SrcIdx][StrengthIndex].ncTh0+Gap);
			else if(CtrlID==IDC_SCROLLBAR_CHROMA_TH1)
				m_Post2DSharpChroma[SrcIdx][StrengthIndex].ncTh1 = CheckBoundary(m_Post2DSharpChroma[SrcIdx][StrengthIndex].ncTh1+Gap);
			else if(CtrlID==IDC_SCROLLBAR_CHROMA_SLOPE0)
				m_Post2DSharpChroma[SrcIdx][StrengthIndex].ncSlope0 = CheckBoundary(m_Post2DSharpChroma[SrcIdx][StrengthIndex].ncSlope0+Gap);
			else if(CtrlID==IDC_SCROLLBAR_CHROMA_SLOPE1)
				m_Post2DSharpChroma[SrcIdx][StrengthIndex].ncSlope1 = CheckBoundary(m_Post2DSharpChroma[SrcIdx][StrengthIndex].ncSlope1+Gap);
			
			else if(CtrlID==IDC_SCROLLBAR_LUMA_GAIN0)
				m_Post2DSharpLuma[SrcIdx][StrengthIndex].nlGain_0 = CheckBoundary(m_Post2DSharpLuma[SrcIdx][StrengthIndex].nlGain_0+Gap);
			else if(CtrlID==IDC_SCROLLBAR_LUMA_GAIN1)
				m_Post2DSharpLuma[SrcIdx][StrengthIndex].nlGain_1 = CheckBoundary(m_Post2DSharpLuma[SrcIdx][StrengthIndex].nlGain_1+Gap);
			else if(CtrlID==IDC_SCROLLBAR_LUMA_GAIN2)
				m_Post2DSharpLuma[SrcIdx][StrengthIndex].nlGain_2 = CheckBoundary(m_Post2DSharpLuma[SrcIdx][StrengthIndex].nlGain_2+Gap);
			else if(CtrlID==IDC_SCROLLBAR_LUMA_TH0)
				m_Post2DSharpLuma[SrcIdx][StrengthIndex].nlTh0 = CheckBoundary(m_Post2DSharpLuma[SrcIdx][StrengthIndex].nlTh0+Gap);
			else if(CtrlID==IDC_SCROLLBAR_LUMA_TH1)
				m_Post2DSharpLuma[SrcIdx][StrengthIndex].nlTh1 = CheckBoundary(m_Post2DSharpLuma[SrcIdx][StrengthIndex].nlTh1+Gap);
			else if(CtrlID==IDC_SCROLLBAR_LUMA_SLOPE0)
				m_Post2DSharpLuma[SrcIdx][StrengthIndex].nlSlope0 = CheckBoundary(m_Post2DSharpLuma[SrcIdx][StrengthIndex].nlSlope0+Gap);
			else if(CtrlID==IDC_SCROLLBAR_LUMA_SLOPE1)
				m_Post2DSharpLuma[SrcIdx][StrengthIndex].nlSlope1 = CheckBoundary(m_Post2DSharpLuma[SrcIdx][StrengthIndex].nlSlope1+Gap);
		}
	}
}

void POST2DSHARPNESS::Data_SetScrollItemToValue(int nCtrlID,int nValue)
{
	CScrollBar *pScrollBar = ((CScrollBar*)GetDlgItem(nCtrlID));
	int OriginValue,AfterValue=nValue;

	if(pScrollBar==NULL)
	{
		ShowMessageBox("Wrong Control ID: %d",nCtrlID);
		return;
	}

	if(nCtrlID==IDC_SCROLLBAR_lFilterMode)
	{
		OriginValue=m_Post2DReg.typeLC[0].nFilterMode;
		m_Post2DReg.typeLC[0].nFilterMode=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_lScale)
	{
		OriginValue=m_Post2DReg.typeLC[0].nScale;
		m_Post2DReg.typeLC[0].nScale=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_lGainTap)
	{
		OriginValue=m_Post2DReg.typeLC[0].nGaintap;
		m_Post2DReg.typeLC[0].nGaintap=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_lShootTap)
	{
		OriginValue=m_Post2DReg.typeLC[0].nShoottap;
		m_Post2DReg.typeLC[0].nShoottap=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_lNOVSHT)
	{
		OriginValue=m_Post2DReg.lumaPara.nlNormalOvershoot;
		m_Post2DReg.lumaPara.nlNormalOvershoot=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_lNUNSHT)
	{
		OriginValue=m_Post2DReg.lumaPara.nlNormalUnderhoot;
		m_Post2DReg.lumaPara.nlNormalUnderhoot=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_lOVSHT_FAC)
	{
		OriginValue=m_Post2DReg.lumaPara.nlOvershootFactor;
		m_Post2DReg.lumaPara.nlOvershootFactor=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_lUNSHT_FAC)
	{
		OriginValue=m_Post2DReg.lumaPara.nlUnderhootFactor;
		m_Post2DReg.lumaPara.nlUnderhootFactor=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_cFilterMode)
	{
		OriginValue=m_Post2DReg.typeLC[1].nFilterMode;
		m_Post2DReg.typeLC[1].nFilterMode=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_cScale)
	{
		OriginValue=m_Post2DReg.typeLC[1].nScale;
		m_Post2DReg.typeLC[1].nScale=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_cGainTap)
	{
		OriginValue=m_Post2DReg.typeLC[1].nGaintap;
		m_Post2DReg.typeLC[1].nGaintap=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_cShootTap)
	{
		OriginValue=m_Post2DReg.typeLC[1].nShoottap;
		m_Post2DReg.typeLC[1].nShoottap=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_CHROMA_GAIN0)
	{
		OriginValue=m_Post2DReg.chromaPara.ncGain_0;
		m_Post2DReg.chromaPara.ncGain_0=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_CHROMA_GAIN1)
	{
		OriginValue=m_Post2DReg.chromaPara.ncGain_1;
		m_Post2DReg.chromaPara.ncGain_1=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_CHROMA_GAIN2)
	{
		OriginValue=m_Post2DReg.chromaPara.ncGain_2;
		m_Post2DReg.chromaPara.ncGain_2=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_CHROMA_TH0)
	{
		OriginValue=m_Post2DReg.chromaPara.ncTh0;
		m_Post2DReg.chromaPara.ncTh0=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_CHROMA_TH1)
	{
		OriginValue=m_Post2DReg.chromaPara.ncTh1;
		m_Post2DReg.chromaPara.ncTh1=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_CHROMA_SLOPE0)
	{
		OriginValue=m_Post2DReg.chromaPara.ncSlope0;
		m_Post2DReg.chromaPara.ncSlope0=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_CHROMA_SLOPE1)
	{
		OriginValue=m_Post2DReg.chromaPara.ncSlope1;
		m_Post2DReg.chromaPara.ncSlope1=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_LUMA_GAIN0)
	{
		OriginValue=m_Post2DReg.lumaPara.nlGain_0;
		m_Post2DReg.lumaPara.nlGain_0=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_LUMA_GAIN1)
	{
		OriginValue=m_Post2DReg.lumaPara.nlGain_1;
		m_Post2DReg.lumaPara.nlGain_1=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_LUMA_GAIN2)
	{
		OriginValue=m_Post2DReg.lumaPara.nlGain_2;
		m_Post2DReg.lumaPara.nlGain_2=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_LUMA_TH0)
	{
		OriginValue=m_Post2DReg.lumaPara.nlTh0;
		m_Post2DReg.lumaPara.nlTh0=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_LUMA_TH1)
	{
		OriginValue=m_Post2DReg.lumaPara.nlTh1;
		m_Post2DReg.lumaPara.nlTh1=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_LUMA_SLOPE0)
	{
		OriginValue=m_Post2DReg.lumaPara.nlSlope0;
		m_Post2DReg.lumaPara.nlSlope0=nValue;
	}
	if(nCtrlID==IDC_SCROLLBAR_LUMA_SLOPE1)
	{
		OriginValue=m_Post2DReg.lumaPara.nlSlope1;
		m_Post2DReg.lumaPara.nlSlope1=nValue;
	}

	if(m_bRelated && n_UserUpdate==FALSE)
		Data_SetRelatedValue(nCtrlID,AfterValue-OriginValue);
}

void POST2DSHARPNESS::Data_SetValueToDlgItem(int nCtrlID,int bSetAll)
{
	if(nCtrlID==IDC_EDIT_CHROMA_GAIN0 || nCtrlID==IDC_SCROLLBAR_CHROMA_GAIN0 || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CHROMA_GAIN0))->SetScrollPos(m_Post2DReg.chromaPara.ncGain_0);
		SetDlgItemInt(IDC_EDIT_CHROMA_GAIN0,m_Post2DReg.chromaPara.ncGain_0);
	}
	if(nCtrlID==IDC_EDIT_CHROMA_GAIN1 || nCtrlID==IDC_SCROLLBAR_CHROMA_GAIN1 || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CHROMA_GAIN1))->SetScrollPos(m_Post2DReg.chromaPara.ncGain_1);
		SetDlgItemInt(IDC_EDIT_CHROMA_GAIN1,m_Post2DReg.chromaPara.ncGain_1);
	}
	if(nCtrlID==IDC_EDIT_CHROMA_GAIN2 || nCtrlID==IDC_SCROLLBAR_CHROMA_GAIN2 || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CHROMA_GAIN2))->SetScrollPos(m_Post2DReg.chromaPara.ncGain_2);
		SetDlgItemInt(IDC_EDIT_CHROMA_GAIN2,m_Post2DReg.chromaPara.ncGain_2);
	}
	if(nCtrlID==IDC_EDIT_CHROMA_TH0 || nCtrlID==IDC_SCROLLBAR_CHROMA_TH0 || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CHROMA_TH0))->SetScrollPos(m_Post2DReg.chromaPara.ncTh0);
		SetDlgItemInt(IDC_EDIT_CHROMA_TH0,m_Post2DReg.chromaPara.ncTh0); 
	}
	if(nCtrlID==IDC_EDIT_CHROMA_TH1 || nCtrlID==IDC_SCROLLBAR_CHROMA_TH1 || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CHROMA_TH1))->SetScrollPos(m_Post2DReg.chromaPara.ncTh1);
		SetDlgItemInt(IDC_EDIT_CHROMA_TH1,m_Post2DReg.chromaPara.ncTh1);  
	}
	if(nCtrlID==IDC_EDIT_CHROMA_SLOPE0 || nCtrlID==IDC_SCROLLBAR_CHROMA_SLOPE0 || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CHROMA_SLOPE0))->SetScrollPos(m_Post2DReg.chromaPara.ncSlope0);
		SetDlgItemInt(IDC_EDIT_CHROMA_SLOPE0,m_Post2DReg.chromaPara.ncSlope0); 
	}
	if(nCtrlID==IDC_EDIT_CHROMA_SLOPE1 || nCtrlID==IDC_SCROLLBAR_CHROMA_SLOPE1 || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CHROMA_SLOPE1))->SetScrollPos(m_Post2DReg.chromaPara.ncSlope1);
		SetDlgItemInt(IDC_EDIT_CHROMA_SLOPE1,m_Post2DReg.chromaPara.ncSlope1);   
	}
	if(nCtrlID==IDC_EDIT_CHROMA_FILTER_MODE || nCtrlID==IDC_SCROLLBAR_cFilterMode || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_cFilterMode))->SetScrollPos(m_Post2DReg.typeLC[1].nFilterMode);
		SetDlgItemInt(IDC_EDIT_CHROMA_FILTER_MODE,m_Post2DReg.typeLC[1].nFilterMode);
	}
	if(nCtrlID==IDC_EDIT_CHROMA_SCALE || nCtrlID==IDC_SCROLLBAR_cScale || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_cScale))->SetScrollPos(m_Post2DReg.typeLC[1].nScale);
		SetDlgItemInt(IDC_EDIT_CHROMA_SCALE,m_Post2DReg.typeLC[1].nScale);
	}
	if(nCtrlID==IDC_EDIT_CHROMA_GAIN_TAP || nCtrlID==IDC_SCROLLBAR_cGainTap || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_cGainTap))->SetScrollPos(m_Post2DReg.typeLC[1].nGaintap);
		SetDlgItemInt(IDC_EDIT_CHROMA_GAIN_TAP,m_Post2DReg.typeLC[1].nGaintap);
	}
	if(nCtrlID==IDC_EDIT_CHROMA_SHOOT_TAP || IDC_SCROLLBAR_cShootTap || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_cShootTap))->SetScrollPos(m_Post2DReg.typeLC[1].nShoottap);
		SetDlgItemInt(IDC_EDIT_CHROMA_SHOOT_TAP,m_Post2DReg.typeLC[1].nShoottap);
	}
	if(nCtrlID==IDC_EDIT_LUMA_GAIN0 || nCtrlID==IDC_SCROLLBAR_LUMA_GAIN0 || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LUMA_GAIN0))->SetScrollPos(m_Post2DReg.lumaPara.nlGain_0);
		SetDlgItemInt(IDC_EDIT_LUMA_GAIN0,m_Post2DReg.lumaPara.nlGain_0);
	}
	if(nCtrlID==IDC_EDIT_LUMA_GAIN1 || nCtrlID==IDC_SCROLLBAR_LUMA_GAIN1 || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LUMA_GAIN1))->SetScrollPos(m_Post2DReg.lumaPara.nlGain_1);
		SetDlgItemInt(IDC_EDIT_LUMA_GAIN1,m_Post2DReg.lumaPara.nlGain_1); 
	}
	if(nCtrlID==IDC_EDIT_LUMA_GAIN2 || nCtrlID==IDC_SCROLLBAR_LUMA_GAIN2 || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LUMA_GAIN2))->SetScrollPos(m_Post2DReg.lumaPara.nlGain_2);
		SetDlgItemInt(IDC_EDIT_LUMA_GAIN2,m_Post2DReg.lumaPara.nlGain_2); 
	}
	if(nCtrlID==IDC_EDIT_LUMA_TH0 || nCtrlID==IDC_SCROLLBAR_LUMA_TH0 || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LUMA_TH0))->SetScrollPos(m_Post2DReg.lumaPara.nlTh0);
		SetDlgItemInt(IDC_EDIT_LUMA_TH0,m_Post2DReg.lumaPara.nlTh0);
	}
	if(nCtrlID==IDC_EDIT_LUMA_TH1 || nCtrlID==IDC_SCROLLBAR_LUMA_TH1 || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LUMA_TH1))->SetScrollPos(m_Post2DReg.lumaPara.nlTh1);
		SetDlgItemInt(IDC_EDIT_LUMA_TH1,m_Post2DReg.lumaPara.nlTh1);
	}
	if(nCtrlID==IDC_EDIT_LUMA_SLOPE0 || nCtrlID==IDC_SCROLLBAR_LUMA_SLOPE0 || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LUMA_SLOPE0))->SetScrollPos(m_Post2DReg.lumaPara.nlSlope0);
		SetDlgItemInt(IDC_EDIT_LUMA_SLOPE0,m_Post2DReg.lumaPara.nlSlope0);  
	}
	if(nCtrlID==IDC_EDIT_LUMA_SLOPE1 || nCtrlID==IDC_SCROLLBAR_LUMA_SLOPE1 || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LUMA_SLOPE1))->SetScrollPos(m_Post2DReg.lumaPara.nlSlope1);
		SetDlgItemInt(IDC_EDIT_LUMA_SLOPE1,m_Post2DReg.lumaPara.nlSlope1);
	}
	if(nCtrlID==IDC_EDIT_LUMA_FILTER_MODE || nCtrlID==IDC_SCROLLBAR_lFilterMode || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_lFilterMode))->SetScrollPos(m_Post2DReg.typeLC[0].nFilterMode); 
		SetDlgItemInt(IDC_EDIT_LUMA_FILTER_MODE,m_Post2DReg.typeLC[0].nFilterMode);
	}
	if(nCtrlID==IDC_EDIT_LUMA_SCALE || nCtrlID==IDC_SCROLLBAR_lScale || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_lScale))->SetScrollPos(m_Post2DReg.typeLC[0].nScale); 
		SetDlgItemInt(IDC_EDIT_LUMA_SCALE,m_Post2DReg.typeLC[0].nScale);
	}
	if(nCtrlID==IDC_EDIT_LUMA_GAIN_TAP || nCtrlID==IDC_SCROLLBAR_lGainTap || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_lGainTap))->SetScrollPos(m_Post2DReg.typeLC[0].nGaintap); 
		SetDlgItemInt(IDC_EDIT_LUMA_GAIN_TAP,m_Post2DReg.typeLC[0].nGaintap);
	}
	if(nCtrlID==IDC_EDIT_LUMA_SHOOT_TAP || nCtrlID==IDC_SCROLLBAR_lShootTap || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_lShootTap))->SetScrollPos(m_Post2DReg.typeLC[0].nShoottap);
		SetDlgItemInt(IDC_EDIT_LUMA_SHOOT_TAP,m_Post2DReg.typeLC[0].nShoottap);
	}
	if(nCtrlID==IDC_EDIT_LUMA_NORMAL_OVER_SHOOT || nCtrlID==IDC_SCROLLBAR_lNOVSHT || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_lNOVSHT))->SetScrollPos(m_Post2DReg.lumaPara.nlNormalOvershoot);
		SetDlgItemInt(IDC_EDIT_LUMA_NORMAL_OVER_SHOOT,m_Post2DReg.lumaPara.nlNormalOvershoot);
	}
	if(nCtrlID==IDC_EDIT_LUMA_NORMAL_UNDER_SHOOT || nCtrlID==IDC_SCROLLBAR_lNUNSHT || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_lNUNSHT))->SetScrollPos(m_Post2DReg.lumaPara.nlNormalUnderhoot);
		SetDlgItemInt(IDC_EDIT_LUMA_NORMAL_UNDER_SHOOT,m_Post2DReg.lumaPara.nlNormalUnderhoot);
	}
	if(nCtrlID==IDC_EDIT_LUMA_OVERSHOOT_FACTOR || nCtrlID==IDC_SCROLLBAR_lOVSHT_FAC || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_lOVSHT_FAC))->SetScrollPos(m_Post2DReg.lumaPara.nlOvershootFactor);
		SetDlgItemInt(IDC_EDIT_LUMA_OVERSHOOT_FACTOR,m_Post2DReg.lumaPara.nlOvershootFactor);
	}
	if(nCtrlID==IDC_EDIT_LUMA_UNDERSHOOT_FACTOR || nCtrlID==IDC_SCROLLBAR_lUNSHT_FAC || bSetAll)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_lUNSHT_FAC))->SetScrollPos(m_Post2DReg.lumaPara.nlUnderhootFactor);
		SetDlgItemInt(IDC_EDIT_LUMA_UNDERSHOOT_FACTOR,m_Post2DReg.lumaPara.nlUnderhootFactor);
	}
	if(nCtrlID==IDC_EDIT_LUMA_UNDERSHOOT_FACTOR || bSetAll)
	{
		((CButton*)GetDlgItem(IDC_CHECK_POST2D_SHARPNESS_ENABLE))->SetCheck(m_Post2DReg.bPost2DSharpEn);    
	}
}

void POST2DSHARPNESS::Data_SetValueToHW(int nCtrlID,int bSetAll)
{
	if (!g_CFrmConnect->m_bTvConnect) 
	{
		ShowMessageBox("Please Connect TV first!!"); 
		return;
	}
	int memc = m_bMemc ? 1 : 0;
	BOOL bRetMemc = g_CFrmConnect->m_pfWriteTuningModule(E_DPY_SHARPNESS_MEMC, BSL_CMD_WRITE_TUNING_MODULE, &memc, sizeof(memc));
	if (!bRetMemc)
	{
		AfxMessageBox("Write Post2D MEMC Failed!");
		return;
	}
	int bRet = g_CFrmConnect->m_pfWriteTuningModule(E_POST2D, BSL_CMD_WRITE_TUNING_MODULE, &m_Post2DReg, sizeof(POST_2DSHARP_REG));
	if (!bRet)
	{
		AfxMessageBox("Write Post2D Parameter Failed!");
		return;
	}
	else 
	{
		AfxMessageBox("Write Post2D Parameter Successed");
	}
	
}

BOOL POST2DSHARPNESS::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_POST2DSHARP_SRC_INDEX);

	switch (wNotify)
	{
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_POST2DSHARP_SRC_INDEX)
		{
			int nSel = pComboSrcIndex->GetCurSel();
			if (m_nPost2DSharpSrcIdxSel != nSel)
			{
				m_nPost2DSharpSrcIdxSel = nSel;
				InitFromVIPTable(1);
				Draw(DrawAll);
			}
		}
		else if (nCtrlID == IDC_COMBO_POST2DSHARP_SrcSel)
		{
			m_nPost2DSharpSrcSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			SetDlgItemInt(IDC_EDIT_POST2DSHARP_index, m_bySrcIndex[m_nPost2DSharpSrcSel]);
			InitFromVIPTable(1);
			Draw(DrawAll);	
		}
		else if (nCtrlID == IDC_COMBO_POST2DSHARP_STRENGTH)
		{
			int nSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			if (nSharpness_Strength == nSel) break;
			nSharpness_Strength = nSel;
			m_Post2D_Sharpness = nSel;
			//sprintf(szText,"nPreDCTIStrength=%d\n",nPreDCTI_Strength);
			//AfxMessageBox(szText);
			int j=m_nPost2DSharpSrcIdxSel;
			int i;
			for(i=0;i<4;i++)
			{
				aLUMA2DSHARPx[i]=lx[nSharpness_Strength][i];
				aLUMA2DSHARPy[i]=ly[nSharpness_Strength][i];
				aCHROMA2DSHARPx[i]=cx[nSharpness_Strength][i];
				aCHROMA2DSHARPy[i]=cy[nSharpness_Strength][i];
			}
			//-----------------------------------------------------------
			m_Post2DReg.lumaPara.nlTh0=lx[nSharpness_Strength][0];
			m_Post2DReg.lumaPara.nlGain_0 =ly[nSharpness_Strength][0];
			nlP1=lx[nSharpness_Strength][1];
			m_Post2DReg.lumaPara.nlGain_1=ly[nSharpness_Strength][1];
			m_Post2DReg.lumaPara.nlTh1 =lx[nSharpness_Strength][2];
			m_Post2DReg.lumaPara.nlGain_1 = ly[nSharpness_Strength][2];
			nlP3=lx[nSharpness_Strength][3];
			m_Post2DReg.lumaPara.nlGain_2 = ly[nSharpness_Strength][3];
			m_Post2DReg.lumaPara.nlSlope0 = gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlSlope0;
			m_Post2DReg.lumaPara.nlSlope1 = gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlSlope1;
			m_Post2DReg.typeLC[0].nFilterMode = gPost2DSharp->m_Post2DSharpPara[j][0].nFilterMode; 
			m_Post2DReg.typeLC[0].nScale=gPost2DSharp->m_Post2DSharpPara[j][0].nScale; 
			m_Post2DReg.typeLC[0].nGaintap=gPost2DSharp->m_Post2DSharpPara[j][0].nGaintap;
			m_Post2DReg.typeLC[0].nShoottap=gPost2DSharp->m_Post2DSharpPara[j][0].nShoottap;
			m_Post2DReg.lumaPara.nlNormalOvershoot=gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlNormalOvershoot; 
			m_Post2DReg.lumaPara.nlNormalUnderhoot=gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlNormalUnderhoot; 
			m_Post2DReg.lumaPara.nlOvershootFactor=gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlOvershootFactor; 
			m_Post2DReg.lumaPara.nlUnderhootFactor=gPost2DSharp->m_Post2DSharpLuma[j][nSharpness_Strength].nlUnderhootFactor; 


			m_Post2DReg.chromaPara.ncTh0 = cx[nSharpness_Strength][0];
			m_Post2DReg.chromaPara.ncGain_0 = cy[nSharpness_Strength][0];
			ncP1=cx[nSharpness_Strength][1];
			m_Post2DReg.chromaPara.ncGain_1 = cy[nSharpness_Strength][1];
			m_Post2DReg.chromaPara.ncTh1 = cx[nSharpness_Strength][2];
			m_Post2DReg.chromaPara.ncGain_1 = cy[nSharpness_Strength][2];
			ncP3=cx[nSharpness_Strength][3];
			m_Post2DReg.chromaPara.ncGain_2=cy[nSharpness_Strength][3];
			m_Post2DReg.chromaPara.ncSlope0 = gPost2DSharp->m_Post2DSharpChroma[j][nSharpness_Strength].ncSlope0;
			m_Post2DReg.chromaPara.ncSlope1 = gPost2DSharp->m_Post2DSharpChroma[j][nSharpness_Strength].ncSlope1;
			m_Post2DReg.typeLC[1].nFilterMode=gPost2DSharp->m_Post2DSharpPara[j][1].nFilterMode; 
			m_Post2DReg.typeLC[1].nScale=gPost2DSharp->m_Post2DSharpPara[j][1].nScale; 
			m_Post2DReg.typeLC[1].nGaintap=gPost2DSharp->m_Post2DSharpPara[j][1].nGaintap; 
			m_Post2DReg.typeLC[1].nShoottap=gPost2DSharp->m_Post2DSharpPara[j][1].nShoottap;
			
			Data_SetValueToDlgItem(0xff,TRUE);
			//=====================================================
			Draw(DrawAll);		
			if(g_CFrmConnect->m_bTvConnect && m_bSyncWithTV) Data_SetValueToHW(0xff,TRUE);
		}
		
		break;
	case EN_KILLFOCUS:
	{
		if(GetDlgItem(nCtrlID))
		{
			Data_SetDlgItemToValue(nCtrlID,FALSE);
			SetValuetoTableVar();
			Draw(DrawAll);
			
 			if(g_CFrmConnect->m_bTvConnect && m_bSyncWithTV)
 			{
 				Data_SetValueToHW(nCtrlID,FALSE);
 			}
		}
		break;
	}
	case BN_CLICKED:
		if(nCtrlID == IDC_CHECK_POST2D_SHARPNESS_ENABLE)
		{
			m_Post2DReg.bPost2DSharpEn=((CButton*)GetDlgItem(IDC_CHECK_POST2D_SHARPNESS_ENABLE))->GetCheck();
			gPost2DSharp->bPost2DSharp_en[m_nPost2DSharpSrcIdxSel]=m_Post2DReg.bPost2DSharpEn;

 			if(g_CFrmConnect->m_bTvConnect && m_bSyncWithTV)
 			{
 				Data_SetValueToHW(IDC_CHECK_POST2D_SHARPNESS_ENABLE,FALSE);
 			}
		}
		else if(nCtrlID == IDC_CHK_POST2DSHARP_SYNC)
		{
			m_bSyncWithTV=((CButton*)GetDlgItem(IDC_CHK_POST2DSHARP_SYNC))->GetCheck();
 			if (g_CFrmConnect->m_bTvConnect && m_bSyncWithTV)
 			{
 				Data_SetValueToHW(0xff,TRUE);
 			}
		}
		else if(nCtrlID == IDC_CHECK_RELATED)
		{
			m_bRelated = ((CButton*)GetDlgItem(IDC_CHECK_RELATED))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_MEMC_POST_2D)
		{
			bool bmemc = ((CButton*)GetDlgItem(IDC_CHECK_MEMC_POST_2D))->GetCheck() ? TRUE : FALSE;
			if (bmemc != m_bMemc) {
				SetTableToMemc(m_bMemc);
				m_bMemc = bmemc;
				SetMemcToTable(bmemc);
				UpdateDataToUI();
			}
		}
		break;
	case CBN_DROPDOWN:
		if (nCtrlID == IDC_COMBO_POST2DSHARP_SRC_INDEX)
		{
			InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, TRUE);
			pComboSrcIndex->SetCurSel(m_nPost2DSharpSrcIdxSel);
			AutoSetComboWidth(pComboSrcIndex, this);
		}
		break;
	case CBN_CLOSEUP:
		if (nCtrlID == IDC_COMBO_POST2DSHARP_SRC_INDEX)
		{
			int nIndex = pComboSrcIndex->GetCurSel();
			InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
			pComboSrcIndex->SetCurSel(nIndex);
		}
		break;
	//case EN_CHANGE:
	//	switch(nCtrlID)
	//	{
	//		case IDC_EDIT_LUMA_GAIN0:
	//			m_Post2DReg.lumaPara.nlGain_0 = GetDlgItemInt(IDC_EDIT_LUMA_GAIN0);
	//			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LUMA_GAIN0))->SetScrollPos(m_Post2DReg.lumaPara.nlGain_0);
	//			//LIMIT_RANGE(m_Post2DReg.lumaPara.nlGain_0, 0, 255);
	//			break;
	//		case IDC_EDIT_LUMA_GAIN1:
	//			m_Post2DReg.lumaPara.nlGain_1 = GetDlgItemInt(IDC_EDIT_LUMA_GAIN1);
	//			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LUMA_GAIN1))->SetScrollPos(m_Post2DReg.lumaPara.nlGain_1);
	//			//LIMIT_RANGE(m_Post2DReg.lumaPara.nlGain_0, 0, 255);
	//			break;
	//	}
	}

	return CDialog::OnCommand(wParam, lParam);
}
void POST2DSHARPNESS::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int iPos = pScrollBar->GetScrollPos();
	int ScrollID = pScrollBar->GetDlgCtrlID();
	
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

	if(nSBCode!=SB_ENDSCROLL)
	{
		pScrollBar->SetScrollPos(iPos);

		UI_ComputeRelatedAddr(ScrollID);
		Draw(DrawAll);

		Data_SetScrollItemToValue(ScrollID,((CScrollBar*)GetDlgItem(ScrollID))->GetScrollPos());

		Data_SetValueToDlgItem(ScrollID,FALSE);
		
		SetValuetoTableVar();

		if(m_bSyncWithTV)
			Data_SetValueToHW(ScrollID,FALSE);
	}

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void POST2DSHARPNESS::UI_SetPicVariable(int DrawType)
{
	if(DrawType & DrawChroma)
	{
		cx[nSharpness_Strength][0]=m_Post2DReg.chromaPara.ncTh0;
		cy[nSharpness_Strength][0]=m_Post2DReg.chromaPara.ncGain_0;
		cx[nSharpness_Strength][1]=ncP1;
		cy[nSharpness_Strength][1]=m_Post2DReg.chromaPara.ncGain_1;
		cx[nSharpness_Strength][2]=m_Post2DReg.chromaPara.ncTh1;
		cy[nSharpness_Strength][2]=m_Post2DReg.chromaPara.ncGain_1;
		cx[nSharpness_Strength][3]=ncP3;
		cy[nSharpness_Strength][3]=m_Post2DReg.chromaPara.ncGain_2;
		
		aCHROMA2DSHARPx[0]=cx[nSharpness_Strength][0];                                 
		aCHROMA2DSHARPy[0]=cy[nSharpness_Strength][0];                         
		aCHROMA2DSHARPx[1]=cx[nSharpness_Strength][1];                               
		aCHROMA2DSHARPy[1]=cy[nSharpness_Strength][1];                           
		aCHROMA2DSHARPx[2]=cx[nSharpness_Strength][2];                                 
		aCHROMA2DSHARPy[2]=cy[nSharpness_Strength][2];                             
		aCHROMA2DSHARPx[3]=cx[nSharpness_Strength][3];                                  
		aCHROMA2DSHARPy[3]=cy[nSharpness_Strength][3];
	}
	if(DrawType & DrawLuma)
	{
		lx[nSharpness_Strength][0]=m_Post2DReg.lumaPara.nlTh0;
		ly[nSharpness_Strength][0]=m_Post2DReg.lumaPara.nlGain_0;
		lx[nSharpness_Strength][1]=nlP1;
		ly[nSharpness_Strength][1]=m_Post2DReg.lumaPara.nlGain_1;
		lx[nSharpness_Strength][2]=m_Post2DReg.lumaPara.nlTh1;
		ly[nSharpness_Strength][2]=m_Post2DReg.lumaPara.nlGain_1;
		lx[nSharpness_Strength][3]=nlP3;
		ly[nSharpness_Strength][3]=m_Post2DReg.lumaPara.nlGain_2;
                                                    
		aLUMA2DSHARPx[0]=lx[nSharpness_Strength][0];                               
		aLUMA2DSHARPy[0]=ly[nSharpness_Strength][0];                           
		aLUMA2DSHARPx[1]=lx[nSharpness_Strength][1];                                 
		aLUMA2DSHARPy[1]=ly[nSharpness_Strength][1];                            
		aLUMA2DSHARPx[2]=lx[nSharpness_Strength][2];                               
		aLUMA2DSHARPy[2]=ly[nSharpness_Strength][2];                           
		aLUMA2DSHARPx[3]=lx[nSharpness_Strength][3];                              
		aLUMA2DSHARPy[3]=ly[nSharpness_Strength][3];
	}
}

void POST2DSHARPNESS::UI_ComputeRelatedAddr(int ScrollID)
{
	if(ScrollID==IDC_SCROLLBAR_CHROMA_GAIN0 || ScrollID==IDC_SCROLLBAR_CHROMA_GAIN1 || ScrollID==IDC_SCROLLBAR_CHROMA_TH0)
	{
		Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_SLOPE0,ComputeSlope(ncP1-m_Post2DReg.chromaPara.ncTh0,(m_Post2DReg.chromaPara.ncGain_1-m_Post2DReg.chromaPara.ncGain_0)<<6));
		Data_SetValueToDlgItem(IDC_SCROLLBAR_CHROMA_SLOPE0,FALSE);
		UI_SetPicVariable(DrawChroma);
	}
	if(ScrollID==IDC_SCROLLBAR_CHROMA_GAIN2 || ScrollID==IDC_SCROLLBAR_CHROMA_GAIN1 || ScrollID==IDC_SCROLLBAR_CHROMA_TH1)
	{
		Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_SLOPE1,ComputeSlope(ncP3-m_Post2DReg.chromaPara.ncTh1,(m_Post2DReg.chromaPara.ncGain_1-m_Post2DReg.chromaPara.ncGain_2)<<6));
		Data_SetValueToDlgItem(IDC_SCROLLBAR_CHROMA_SLOPE1,FALSE);
		UI_SetPicVariable(DrawChroma);
	}
	if(ScrollID==IDC_SCROLLBAR_CHROMA_SLOPE0)
	{
		ncP1=ComputeX1FromSlope(m_Post2DReg.chromaPara.ncSlope0,m_Post2DReg.chromaPara.ncTh0,(m_Post2DReg.chromaPara.ncGain_1-m_Post2DReg.chromaPara.ncGain_0)<<6);
		UI_SetPicVariable(DrawChroma);
	}
	if(ScrollID==IDC_SCROLLBAR_CHROMA_SLOPE1)
	{
		ncP3=ComputeX1FromSlope(m_Post2DReg.chromaPara.ncSlope1,m_Post2DReg.chromaPara.ncTh1,(m_Post2DReg.chromaPara.ncGain_1-m_Post2DReg.chromaPara.ncGain_2)<<6);
		UI_SetPicVariable(DrawChroma);
	}
	if(ScrollID==IDC_SCROLLBAR_LUMA_GAIN0 || ScrollID==IDC_SCROLLBAR_LUMA_GAIN1 || ScrollID==IDC_SCROLLBAR_LUMA_TH0)
	{
		Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_SLOPE0,ComputeSlope(nlP1-m_Post2DReg.lumaPara.nlTh0,(m_Post2DReg.lumaPara.nlGain_1-m_Post2DReg.lumaPara.nlGain_0)<<6));
		Data_SetValueToDlgItem(IDC_SCROLLBAR_LUMA_SLOPE0,FALSE);
		UI_SetPicVariable(DrawLuma);
	}
	if(ScrollID==IDC_SCROLLBAR_LUMA_GAIN2 || ScrollID==IDC_SCROLLBAR_LUMA_GAIN1 || ScrollID==IDC_SCROLLBAR_LUMA_TH1)
	{
		Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_SLOPE1,ComputeSlope(nlP3-m_Post2DReg.lumaPara.nlTh1,(m_Post2DReg.lumaPara.nlGain_1-m_Post2DReg.lumaPara.nlGain_2)<<6));
		Data_SetValueToDlgItem(IDC_SCROLLBAR_LUMA_SLOPE1,FALSE);
		UI_SetPicVariable(DrawLuma);
	}
	if(ScrollID==IDC_SCROLLBAR_LUMA_SLOPE0)
	{
		nlP1=ComputeX1FromSlope(m_Post2DReg.lumaPara.nlSlope0,m_Post2DReg.lumaPara.nlTh0,(m_Post2DReg.lumaPara.nlGain_1-m_Post2DReg.lumaPara.nlGain_0)<<6);
		UI_SetPicVariable(DrawLuma);
	}
	if(ScrollID==IDC_SCROLLBAR_LUMA_SLOPE1)
	{
		nlP3=ComputeX1FromSlope(m_Post2DReg.lumaPara.nlSlope1,m_Post2DReg.lumaPara.nlTh1,(m_Post2DReg.lumaPara.nlGain_1-m_Post2DReg.lumaPara.nlGain_2)<<6);
		UI_SetPicVariable(DrawLuma);
	}
}

void POST2DSHARPNESS::OnDestroy() {
	SetTableToMemc(m_bMemc);
}

void POST2DSHARPNESS::UpdateHW()
{
	if(m_bSyncWithTV || m_bKeyEnter)
	{
		m_bKeyEnter=false;
 		if(g_CFrmConnect->m_bTvConnect)
 		{
 			Data_SetValueToHW(0xff,TRUE);
 		}
	}
}

void POST2DSHARPNESS::ComputeXY(BOOL LC)                                   
{                                                            
//Chroma:1,LUMA:0

	if(LC==0)
	{
		switch(m_nPtSelLUMA)                                         
		{                                                    
			case 0:
			case 2:
			case 3:	
					Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_TH0,lx[nSharpness_Strength][0]);//aLUMA2DSHARPx[0];                   
					Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_GAIN0,ly[nSharpness_Strength][0]);//aLUMA2DSHARPy[0];              
					nlP1=lx[nSharpness_Strength][1];;//aLUMA2DSHARPx[1];                   
					Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_GAIN1,ly[nSharpness_Strength][0]);//aLUMA2DSHARPy[1];              
					Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_TH1,lx[nSharpness_Strength][2]);//aLUMA2DSHARPx[2];                   
					Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_GAIN1,ly[nSharpness_Strength][2]);//aLUMA2DSHARPy[2];              
					nlP3=lx[nSharpness_Strength][3];//aLUMA2DSHARPx[3];                   
					Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_GAIN2,ly[nSharpness_Strength][3]);//aLUMA2DSHARPy[3];              
					break;                               
			case 1:                                              
					Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_TH0,lx[nSharpness_Strength][0]);//aLUMA2DSHARPx[0];                    
					Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_GAIN0,ly[nSharpness_Strength][0]);//aLUMA2DSHARPy[0];                 
					nlP1=lx[nSharpness_Strength][1];;//aLUMA2DSHARPx[1];                    
					Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_GAIN1,ly[nSharpness_Strength][1]);//aLUMA2DSHARPy[1];                 
					Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_TH1,lx[nSharpness_Strength][2]);//aLUMA2DSHARPx[2];                    
					//nGain1=aPREDCTIy[2];               
					nlP3=lx[nSharpness_Strength][3];//aLUMA2DSHARPx[3];                    
					Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_GAIN2,ly[nSharpness_Strength][3]);//aLUMA2DSHARPy[3];                 
					//if(nGain0>=nGain1) nGain0=nGain1;  
					//nP1=(((nGain1-nGain0)<<6)/nSlope0)+
					//nP3=(((nGain1-nGain2)<<6)/nSlope1)+
					//if(nP2<=nP1) nP2=nP1;              
					//if(nP2>=nP3) nP2=nP3;              
		}                                                  
		//---------------------------------------------------	                                    
	//	TRACE("P1=%d,P2=%d,P3=%d\n",nP1,nP2,nP3);           
		if(m_Post2DReg.lumaPara.nlTh0<0) Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_TH0,0);
		if(m_Post2DReg.lumaPara.nlTh0>255) Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_TH0,255);
		
		if(nlP1<m_Post2DReg.lumaPara.nlTh0) nlP1=m_Post2DReg.lumaPara.nlTh0;
		if(nlP1>255) nlP1=255;

		if(m_Post2DReg.lumaPara.nlTh1<nlP1) Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_TH1,nlP1);                                
		if(m_Post2DReg.lumaPara.nlTh1>255) Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_TH1,255);
		
		if(nlP3<m_Post2DReg.lumaPara.nlTh1) nlP3=m_Post2DReg.lumaPara.nlTh1;                                
		if(nlP3>255) nlP3=255;                                
                                                    
		if(m_Post2DReg.lumaPara.nlGain_0>=m_Post2DReg.lumaPara.nlGain_1) Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_GAIN0,m_Post2DReg.lumaPara.nlGain_1);           
		if(m_Post2DReg.lumaPara.nlGain_2>=m_Post2DReg.lumaPara.nlGain_1) Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_GAIN2,m_Post2DReg.lumaPara.nlGain_1);
		
		Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_SLOPE0,ComputeSlope(nlP1-m_Post2DReg.lumaPara.nlTh0,(m_Post2DReg.lumaPara.nlGain_1-m_Post2DReg.lumaPara.nlGain_0)<<6));
		Data_SetScrollItemToValue(IDC_SCROLLBAR_LUMA_SLOPE1,ComputeSlope(nlP3-m_Post2DReg.lumaPara.nlTh1,(m_Post2DReg.lumaPara.nlGain_1-m_Post2DReg.lumaPara.nlGain_2)<<6));    
		
		UI_SetPicVariable(DrawLuma);
	}
	else
	{
		switch(m_nPtSelCHROMA)                                         
		{                                                    
			case 0:
			case 2:
			case 3:	
					Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_TH0,cx[nSharpness_Strength][0]);//aCHROMA2DSHARPx[0];                   
					Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_GAIN0,cy[nSharpness_Strength][0]);//aCHROMA2DSHARPy[0];              
					ncP1=cx[nSharpness_Strength][1];//aCHROMA2DSHARPx[1];                   
					Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_GAIN1,cy[nSharpness_Strength][1]);//aCHROMA2DSHARPy[1];              
					Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_TH1,cx[nSharpness_Strength][2]);//aCHROMA2DSHARPx[2];                   
					Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_GAIN1,cy[nSharpness_Strength][2]);//aCHROMA2DSHARPy[2];              
					ncP3=cx[nSharpness_Strength][3];//aCHROMA2DSHARPx[3];                   
					Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_GAIN2,cy[nSharpness_Strength][3]);//aCHROMA2DSHARPy[3];              
					break;                               
			case 1:                                              
					Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_TH0,cx[nSharpness_Strength][0]);//aCHROMA2DSHARPx[0];                    
					Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_GAIN0,cy[nSharpness_Strength][0]);//aCHROMA2DSHARPy[0];                 
					ncP1=cx[nSharpness_Strength][1];//aCHROMA2DSHARPx[1];                    
					Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_GAIN1,cy[nSharpness_Strength][1]);//aCHROMA2DSHARPy[1];                 
					Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_TH1,cx[nSharpness_Strength][2]);//aCHROMA2DSHARPx[2];                    
					//nGain1=aPREDCTIy[2];               
					ncP3=cx[nSharpness_Strength][3];//aCHROMA2DSHARPx[3];                    
					Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_GAIN2,cy[nSharpness_Strength][3]);//aCHROMA2DSHARPy[3];                 
					//if(nGain0>=nGain1) nGain0=nGain1;  
					//nP1=(((nGain1-nGain0)<<6)/nSlope0)+
					//nP3=(((nGain1-nGain2)<<6)/nSlope1)+
					//if(nP2<=nP1) nP2=nP1;              
					//if(nP2>=nP3) nP2=nP3;              
		}                                                  
	//---------------------------------------------------	                                    
	//TRACE("P1=%d,P2=%d,P3=%d\n",nP1,nP2,nP3);           
		if(m_Post2DReg.chromaPara.ncTh0<0) Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_TH0,0);                                    
		if(m_Post2DReg.chromaPara.ncTh0>255) Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_TH0,255);

		if(ncP1<m_Post2DReg.chromaPara.ncTh0) ncP1=m_Post2DReg.chromaPara.ncTh0;
		if(ncP1>255) ncP1=255;

		if(m_Post2DReg.chromaPara.ncTh1<ncP1) Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_TH1,ncP1);                                
		if(m_Post2DReg.chromaPara.ncTh1>255) Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_TH1,255);

		if(ncP3<m_Post2DReg.chromaPara.ncTh1) ncP3=m_Post2DReg.chromaPara.ncTh1;                                
		if(ncP3>255) ncP3=255;                                
                                                    
		if(m_Post2DReg.chromaPara.ncGain_0>=m_Post2DReg.chromaPara.ncGain_1) Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_GAIN0,m_Post2DReg.chromaPara.ncGain_1);           
		if(m_Post2DReg.chromaPara.ncGain_2>=m_Post2DReg.chromaPara.ncGain_1) Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_GAIN2,m_Post2DReg.chromaPara.ncGain_1);                                                                

		Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_SLOPE0,ComputeSlope(ncP1-m_Post2DReg.chromaPara.ncTh0,(m_Post2DReg.chromaPara.ncGain_1-m_Post2DReg.chromaPara.ncGain_0)<<6));
		Data_SetScrollItemToValue(IDC_SCROLLBAR_CHROMA_SLOPE1,ComputeSlope(ncP3-m_Post2DReg.chromaPara.ncTh1,(m_Post2DReg.chromaPara.ncGain_1-m_Post2DReg.chromaPara.ncGain_2)<<6));  

		UI_SetPicVariable(DrawChroma);
	}

}                                 

void POST2DSHARPNESS::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	Draw(DrawAll);
	// Do not call CDialog::OnPaint() for painting messages
}

void POST2DSHARPNESS::Draw(int type)
{
	if(type & DrawLuma)
	{
		CMemDCEx MemDC_IDC_FRAME_LUMA_SHARPNESS_GAIN_CURVE(GetDlgItem(IDC_FRAME_LUMA_SHARPNESS_GAIN_CURVE));
		DrawBG(MemDC_IDC_FRAME_LUMA_SHARPNESS_GAIN_CURVE);
		DrawFG(MemDC_IDC_FRAME_LUMA_SHARPNESS_GAIN_CURVE,0);
	}
	if(type & DrawChroma)
	{
		CMemDCEx MemDC_IDC_FRAME_CHROMA_SHARPNESS_GAIN_CURVE(GetDlgItem(IDC_FRAME_CHROMA_SHARPNESS_GAIN_CURVE));
		DrawBG(MemDC_IDC_FRAME_CHROMA_SHARPNESS_GAIN_CURVE);
		DrawFG(MemDC_IDC_FRAME_CHROMA_SHARPNESS_GAIN_CURVE,1);	
	}
}


void POST2DSHARPNESS::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rect_2DSharpLUMA.PtInRect(point)||m_rect_2DSharpCHROMA.PtInRect(point))
		SelectPt(point);
	
	CDialog::OnLButtonDown(nFlags, point);
}

void POST2DSHARPNESS::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if(m_bMouseDown_2DLUMA || m_bMouseDown_2DCHROMA){
		UpdateHW();
	}
	m_bMouseDown_2DLUMA=FALSE;
	m_bMouseDown_2DCHROMA=FALSE;
	Draw(DrawLuma);
	Draw(DrawChroma);
	CDialog::OnLButtonUp(nFlags, point);
}

void POST2DSHARPNESS::MovePoint(CPoint point)
{
	
	CCalcDCValue l_calcDC(GetDlgItem(IDC_FRAME_LUMA_SHARPNESS_GAIN_CURVE));
	l_calcDC.SetCoord(-20, -20, 280, 280);
	DPOINT l_dpoint = l_calcDC.PointToValue(point, TRUE);
	
	CCalcDCValue c_calcDC(GetDlgItem(IDC_FRAME_CHROMA_SHARPNESS_GAIN_CURVE));
	c_calcDC.SetCoord(-20, -20, 280, 280);
	DPOINT c_dpoint = c_calcDC.PointToValue(point, TRUE);
	n_UserUpdate = TRUE;
	
	if (m_bMouseDown_2DLUMA)
	{
		aLUMA2DSHARPx[m_nPtSelLUMA] = max(0, min(ROUND(l_dpoint.x), 255));
		aLUMA2DSHARPy[m_nPtSelLUMA] = max(0, min(ROUND(l_dpoint.y), 255));

		lx[nSharpness_Strength][m_nPtSelLUMA]= max(0, min(ROUND(l_dpoint.x), 255));
		ly[nSharpness_Strength][m_nPtSelLUMA] = max(0, min(ROUND(l_dpoint.y), 255));

		ComputeXY(bLuma);
		Data_SetValueToDlgItem(0xff,TRUE);
		SetValuetoTableVar();	
		Draw(DrawLuma);
	}
	if (m_bMouseDown_2DCHROMA)
	{
		aCHROMA2DSHARPx[m_nPtSelCHROMA] = max(0, min(ROUND(c_dpoint.x), 255));
		aCHROMA2DSHARPy[m_nPtSelCHROMA] = max(0, min(ROUND(c_dpoint.y), 255));
		
		cx[nSharpness_Strength][m_nPtSelCHROMA]= max(0, min(ROUND(c_dpoint.x), 255));
		cy[nSharpness_Strength][m_nPtSelCHROMA] = max(0, min(ROUND(c_dpoint.y), 255));

		ComputeXY(bChroma);
		Data_SetValueToDlgItem(0xff,TRUE);
		SetValuetoTableVar();	
		Draw(DrawChroma);
	}
	n_UserUpdate=FALSE;
}



void POST2DSHARPNESS::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	
	if (m_rect_2DSharpLUMA.PtInRect(point)||m_rect_2DSharpCHROMA.PtInRect(point))
		MovePoint(point);	
	CDialog::OnMouseMove(nFlags, point);
}


void POST2DSHARPNESS::SelectPt(CPoint point)
{
	CCalcDCValue calcDC_LUMA(GetDlgItem(IDC_FRAME_LUMA_SHARPNESS_GAIN_CURVE));
	CCalcDCValue calcDC_CHROMA(GetDlgItem(IDC_FRAME_CHROMA_SHARPNESS_GAIN_CURVE));
	calcDC_LUMA.SetCoord(-20, -20, 280, 280);
	calcDC_CHROMA.SetCoord(-20, -20, 280, 280);
	
	DPOINT dpointl = calcDC_LUMA.PointToValue(point, TRUE);
	DPOINT dpointc = calcDC_CHROMA.PointToValue(point, TRUE);
	int dTolerance = 10;
	//TRACE("SelectPt_PREDCTI:(%f,%f)\n",dpoint.x,dpoint.y);
	int i;
	for (i = 0; i < 4; i++)
	{
		if (abs(aLUMA2DSHARPx[i]-dpointl.x)<dTolerance && abs(aLUMA2DSHARPy[i]-dpointl.y)<dTolerance)
		{
			m_nPtSelLUMA = i;
			m_bMouseDown_2DLUMA = TRUE;
			//TRACE("m_bMouseDown_2DLUMA = TRUE,m_nPtSel=%d\n",m_nPtSelLUMA);
			break;
		}
		if (abs(aCHROMA2DSHARPx[i]-dpointc.x)<dTolerance && abs(aCHROMA2DSHARPy[i]-dpointc.y)<dTolerance)
		{
			m_nPtSelCHROMA = i;
			m_bMouseDown_2DCHROMA = TRUE;
			//TRACE("m_bMouseDown_2DCHROMA = TRUE,m_nPtSel=%d\n",m_nPtSelCHROMA);
			break;
		}
	}
}


BOOL POST2DSHARPNESS::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->wParam==VK_RETURN)
	{
		m_bKeyEnter=TRUE;
		Data_SetDlgItemToValue(0xff,TRUE);
		Data_SetValueToDlgItem(0xff,TRUE); // Update Scroll bar
		UpdateHW();
		return true;
	}	
	
	return CDialog::PreTranslateMessage(pMsg);
}
void POST2DSHARPNESS::DrawFG(CMemDCEx &MemDC,BOOL LUMAorCHROMA)
{
	int i,j;
	int x[4],y[4];

	//-------------------------------------------------------------------------------------------------------
	if(LUMAorCHROMA)//0:LUMA,1:Chroma
	{
		for(i=0;i<3;i++)
		{
			int mcG0,mcG1,mcG2,mcP0,mcP1,mcP2,mcP3,mcS0,mcS1;
			j = m_nPost2DSharpSrcIdxSel;
			mcG0=gPost2DSharp->m_Post2DSharpChroma[j][i].ncGain_0;//nGain_0;
			mcG1=gPost2DSharp->m_Post2DSharpChroma[j][i].ncGain_1;//nGain_1;
			mcG2=gPost2DSharp->m_Post2DSharpChroma[j][i].ncGain_2;//nGain_2;
			mcP0=gPost2DSharp->m_Post2DSharpChroma[j][i].ncTh0;//nTh0;
			mcP2=gPost2DSharp->m_Post2DSharpChroma[j][i].ncTh1;
			mcS0=gPost2DSharp->m_Post2DSharpChroma[j][i].ncSlope0;
			mcS1=gPost2DSharp->m_Post2DSharpChroma[j][i].ncSlope1;
			if(mcS0==0)
				mcP1=mcP0;
			else
				mcP1=(((mcG1-mcG0)<<6)/mcS0)+mcP0;
			if(mcS1==0)
				mcP3=mcP2;
			else
				mcP3=(((mcG1-mcG2)<<6)/mcS1)+mcP2;
			cx[i][0]=mcP0;
			cy[i][0]=mcG0;
			cx[i][1]=mcP1;
			cy[i][1]=mcG1;
			cx[i][2]=mcP2;
			cy[i][2]=mcG1;
			cx[i][3]=mcP3;
			cy[i][3]=mcG2;
		}
		//------------------------------------------------------
		for(j=0;j<3;j++)
			for(i=0;i<4;i++)
			{

				if(i<3)
					MemDC.DrawValueColorLine(cx[j][i],cy[j][i],cx[j][i+1], cy[j][i+1], PS_DOT, 1, c[j]);
				switch(i)
				{
				case 0:
					MemDC.DrawValueColorLine(0, cy[j][i], cx[j][i], cy[j][i], PS_DOT, 1, c[j]);//어퐑-c_gain_0	
					break;
				case 1:
					break;	
				case 2:
					break;
				case 3:
					MemDC.DrawValueColorLine(cx[j][i],cy[j][i], 255, cy[j][i], PS_DOT, 1, c[j]);//어퐑-c_gain_2 (x3,y3)-(255,y3)
					break;
				}
			}
	}
	else
	{
		for(i=0;i<3;i++)
		{
			int mlG0,mlG1,mlG2,mlP0,mlP1,mlP2,mlP3,mlS0,mlS1;
			j = m_nPost2DSharpSrcIdxSel;
			mlG0=gPost2DSharp->m_Post2DSharpLuma[j][i].nlGain_0;//nGain_0;
			mlG1=gPost2DSharp->m_Post2DSharpLuma[j][i].nlGain_1;//nGain_1;
			mlG2=gPost2DSharp->m_Post2DSharpLuma[j][i].nlGain_2;//nGain_2;
			mlP0=gPost2DSharp->m_Post2DSharpLuma[j][i].nlTh0;//nTh0;
			mlP2=gPost2DSharp->m_Post2DSharpLuma[j][i].nlTh1;
			mlS0=gPost2DSharp->m_Post2DSharpLuma[j][i].nlSlope0;
			mlS1=gPost2DSharp->m_Post2DSharpLuma[j][i].nlSlope1;

			if(mlS0==0)
				mlP1=mlP0;
			else
				mlP1=(((mlG1-mlG0)<<6)/mlS0)+mlP0;
			if(mlS1==0)
				mlP3=mlP2;
			else
				mlP3=(((mlG1-mlG2)<<6)/mlS1)+mlP2;
			lx[i][0]=mlP0;
			ly[i][0]=mlG0;
			lx[i][1]=mlP1;
			ly[i][1]=mlG1;
			lx[i][2]=mlP2;
			ly[i][2]=mlG1;
			lx[i][3]=mlP3;
			ly[i][3]=mlG2;
		}

		//------------------------------------------------------
		for(j=0;j<3;j++)
			for(i=0;i<4;i++)
			{

				if(i<3)
					MemDC.DrawValueColorLine(lx[j][i],ly[j][i],lx[j][i+1], ly[j][i+1], PS_DOT, 1, c[j]);
				switch(i)
				{
				case 0:
					MemDC.DrawValueColorLine(0, ly[j][i], lx[j][i], ly[j][i], PS_DOT, 1, c[j]);//어퐑-c_gain_0	
					break;
				case 1:
					break;	
				case 2:
					break;
				case 3:
					MemDC.DrawValueColorLine(lx[j][i],ly[j][i], 255, ly[j][i], PS_DOT, 1, c[j]);//어퐑-c_gain_2 (x3,y3)-(255,y3)
					break;
				}
			}

	}

	//-----------------------------------------------------------------------------------

	//---------------------------------------------------------------------------------------
	if(LUMAorCHROMA)//0:LUMA,1:Chroma
	{
		for(i=0;i<4;i++)
		{
			x[i]=cx[nSharpness_Strength][i];//aCHROMA2DSHARPx[i];
			y[i]=cy[nSharpness_Strength][i];//aCHROMA2DSHARPy[i];
		}
	}
	else
	{
		for(i=0;i<4;i++)
		{
			x[i]=lx[nSharpness_Strength][i];//aLUMA2DSHARPx[i];
			y[i]=ly[nSharpness_Strength][i];//aLUMA2DSHARPy[i];
		}
	}
	//-----------------------------------------------------------------------------------
	for(i=0;i<4;i++)
	{
		MemDC.EllipseValueEx(x[i], y[i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);
		MemDC.DrawValueColorLine(0, y[i], 255, y[i], PS_DOT, 1, RGB(96,96,96));	
		sprintf(szText, "%3d",y[i]);
		rectText.SetRect(MemDC.ValueToPoint(-12, y[i]-16), MemDC.ValueToPoint(10, y[i]+16));
		MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, c[nSharpness_Strength]);
		MemDC.DrawValueColorLine(x[i], 0, x[i], y[i], PS_DOT, 1, RGB(96,96,96));//a?줖Gge?uc_th0	(x0,0)-(x0,y0)
		if(i<3)
			MemDC.DrawValueColorLine(x[i], y[i], x[i+1], y[i+1], PS_SOLID, 2, c[nSharpness_Strength]);//!O!N?uc_slope0	
		//}
		switch(i)
		{
		case 0:
			MemDC.DrawValueColorLine(0, y[i], x[i], y[i], PS_SOLID, 2, c[nSharpness_Strength]);//?i?u-c_gain_0	
			break;
		case 1:
		case 2:
			break;
		case 3:
			//sprintf(szText, "nTh_diff1");
			MemDC.DrawValueColorLine(x[i], y[i], 255, y[i], PS_SOLID, 2, c[nSharpness_Strength]);//?i?u-c_gain_2 (x3,y3)-(255,y3)
			break;
		}
		sprintf(szText,"%d",x[i]);
		rectText.SetRect(MemDC.ValueToPoint(x[i]-5, -20), MemDC.ValueToPoint(x[i]+20, 5));
		MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, c[nSharpness_Strength]);
	}

}
void POST2DSHARPNESS::DrawBG(CMemDCEx &MemDC)
{
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(-20, -20, 280, 280);
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	MemDC.DrawValueColorLine(0, 0, 280, 0, PS_SOLID, 2, RGB(96,96,96));//x
	MemDC.DrawValueColorLine(0, 0, 0, 280, PS_SOLID, 2, RGB(96,96,96));//y
	MemDC.DrawValueColorLine(255, 0, 255, 2, PS_SOLID, 4, RGB(96,96,96));//x
	MemDC.DrawValueColorLine(0, 255, 2, 255, PS_SOLID, 2, RGB(96,96,96));//y
	sprintf(szText, "%d", 255);
	rectText.SetRect(MemDC.ValueToPoint(250, -20), MemDC.ValueToPoint(265, 5));
	MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
	sprintf(szText, "%d", 255);
	rectText.SetRect(MemDC.ValueToPoint(-12, 255-16), MemDC.ValueToPoint(10, 255+16));
	MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));

}

void POST2DSHARPNESS::OnBUTTONPOST2DSHARPSetIndex2() 
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_POST2DSHARP_SrcSel);
	int nIndex = GetDlgItemInt(IDC_EDIT_POST2DSHARP_index);

	if (nIndex >= MAP_SRCINDEX_MAX_NUM)
	{
		ShowMessageBox("we only have 0~7 tables!! retry again.");
		return;
	}
	m_bySrcIndex[m_nPost2DSharpSrcSel] = nIndex;
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nPost2DSharpSrcSel);
}


void POST2DSHARPNESS::OnBtnPost2DSharpGetFromTV() 
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please Connect TV first!!", MB_ICONERROR);
		return;
	}
	InitFromVIPTable(FALSE);
	Draw(DrawAll);
	
	
}

void POST2DSHARPNESS::OnBtnPost2DSharpWriteToTV() 
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please Connect TV first!!", MB_ICONERROR);
		return;
	}
	Data_SetDlgItemToValue(0xff,TRUE);
	SetValuetoTableVar();
	
	Data_SetValueToHW(0xff,TRUE);
	
}


void POST2DSHARPNESS::OnBtnApplyTo() 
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
				if (i == m_nPost2DSharpSrcIdxSel) continue;
				memcpy(&m_Post2DSharpPara[nIndex],&m_Post2DSharpPara[m_nPost2DSharpSrcIdxSel],sizeof(POST_2DSHARP_PARA)*2);
				memcpy(&m_Post2DSharpLuma[nIndex],&m_Post2DSharpLuma[m_nPost2DSharpSrcIdxSel],sizeof(POST_2DSHARP_LUMA_MODE)*STRENGTH_INDEX_NUM);
				memcpy(&m_Post2DSharpChroma[nIndex],&m_Post2DSharpChroma[m_nPost2DSharpSrcIdxSel],sizeof(POST_2DSHARP_CHROMA_MODE)*STRENGTH_INDEX_NUM);
				bPost2DSharp_en[i] = bPost2DSharp_en[m_nPost2DSharpSrcIdxSel];
			}
		}
		else
		{
			memcpy(&m_Post2DSharpPara[nIndex],&m_Post2DSharpPara[m_nPost2DSharpSrcIdxSel],sizeof(POST_2DSHARP_PARA)*2);
			memcpy(&m_Post2DSharpLuma[nIndex],&m_Post2DSharpLuma[m_nPost2DSharpSrcIdxSel],sizeof(POST_2DSHARP_LUMA_MODE)*STRENGTH_INDEX_NUM);
			memcpy(&m_Post2DSharpChroma[nIndex],&m_Post2DSharpChroma[m_nPost2DSharpSrcIdxSel],sizeof(POST_2DSHARP_CHROMA_MODE)*STRENGTH_INDEX_NUM);
			bPost2DSharp_en[nIndex] = bPost2DSharp_en[m_nPost2DSharpSrcIdxSel];
		}
	}	
}

void POST2DSHARPNESS::OnBtnReset() 
{
	SetTableValueToDefault(m_nPost2DSharpSrcIdxSel);
	SetTabletoUIValue();
	Data_SetValueToDlgItem(0xff,TRUE);

	SetUIRelatedVar();
	Draw(DrawAll);
	
 	if(g_CFrmConnect->m_bTvConnect && m_bSyncWithTV)
 		Data_SetValueToHW(0xff,TRUE);	
}

void POST2DSHARPNESS::UpdateDataToUI() 
{
	SetTabletoUIValue();
	Data_SetValueToDlgItem(0xff,TRUE);

	SetUIRelatedVar();
	Draw(DrawAll);
}

void POST2DSHARPNESS::ExportXml(xml_node tab_node, int tabidx, bool bmemc)
{
	if (tabidx == 0 && !bmemc)
	{
		SetTableToMemc(m_bMemc);
	}
	SetMemcToTable(bmemc);

	//sharpness_2d
	xml_node sharpness_2d = tab_node.append_child("mode");
	sharpness_2d.append_attribute("Name") = "sharpness_2d";
	
	xml_node config = sharpness_2d.append_child("config");
	config.append_attribute("mode") = "all";
	
	xml_node sharp2d_en = config.append_child("param");
	sharp2d_en.append_attribute("Name") = "sharp2d_en";
	sharp2d_en.append_attribute("DecValue") = gPost2DSharp->bPost2DSharp_en[tabidx];
	
	xml_node channel = config.append_child("channel");
	channel.append_attribute("type") = "luma";
	
	xml_node filter = channel.append_child("param");
	filter.append_attribute("Name") =  "filter";
	filter.append_attribute("DecValue") =  gPost2DSharp->m_Post2DSharpPara[tabidx][0].nFilterMode;
 	
	xml_node scale = channel.append_child("param");
	scale.append_attribute("Name") = "scale";
	scale.append_attribute("DecValue") = gPost2DSharp->m_Post2DSharpPara[tabidx][0].nScale;
	
	xml_node gain_tap = channel.append_child("param");
	gain_tap.append_attribute("Name") = "gain_tap";
	gain_tap.append_attribute("DecValue") = gPost2DSharp->m_Post2DSharpPara[tabidx][0].nGaintap;
	
	xml_node shoot_tap = channel.append_child("param");
	shoot_tap.append_attribute("Name") = "shoot_tap";
	shoot_tap.append_attribute("DecValue") = gPost2DSharp->m_Post2DSharpPara[tabidx][0].nShoottap;
	
	channel = config.append_child("channel");
	channel.append_attribute("type") = "chroma";
	
	filter = channel.append_child("param");
	filter.append_attribute("Name") = "filter";
	filter.append_attribute("DecValue") =  gPost2DSharp->m_Post2DSharpPara[tabidx][1].nFilterMode;
	
	scale = channel.append_child("param");
	scale.append_attribute("Name") = "scale";
	scale.append_attribute("DecValue") = gPost2DSharp->m_Post2DSharpPara[tabidx][1].nScale;
	
	gain_tap = channel.append_child("param");
	gain_tap.append_attribute("Name") = "gain_tap";
	gain_tap.append_attribute("DecValue") = gPost2DSharp->m_Post2DSharpPara[tabidx][1].nGaintap;
	
	shoot_tap = channel.append_child("param");
	shoot_tap.append_attribute("Name") = "shoot_tap";
	shoot_tap.append_attribute("DecValue") = gPost2DSharp->m_Post2DSharpPara[tabidx][1].nShoottap;
	
	for(int modeidx = 0; modeidx< 3; modeidx++)
	{
		config = sharpness_2d.append_child("config");
		config.append_attribute("mode") = strengthlist[modeidx].c_str();
		
		for(int typeidx = 0; typeidx < 2; typeidx++)
		{
			channel = config.append_child("channel");
			channel.append_attribute("type") = (typeidx == 0) ? "luma":"chroma";
			
			xml_node gain_0 = channel.append_child("param");
			gain_0.append_attribute("Name") = "gain_0";
			gain_0.append_attribute("DecValue") = (typeidx == 0) ? gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlGain_0 : gPost2DSharp->m_Post2DSharpChroma[tabidx][modeidx].ncGain_0;
			
			xml_node gain_1 = channel.append_child("param");
			gain_1.append_attribute("Name") = "gain_1";
			gain_1.append_attribute("DecValue") = (typeidx == 0) ? gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlGain_1 : gPost2DSharp->m_Post2DSharpChroma[tabidx][modeidx].ncGain_1;
			
			xml_node gain_2 = channel.append_child("param");
			gain_2.append_attribute("Name") = "gain_2";
			gain_2.append_attribute("DecValue") = (typeidx == 0) ? gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlGain_2 : gPost2DSharp->m_Post2DSharpChroma[tabidx][modeidx].ncGain_2;
			
			xml_node th_0 = channel.append_child("param");
			th_0.append_attribute("Name") ="th_0"; 
			th_0.append_attribute("DecValue") = (typeidx == 0) ? gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlTh0 : gPost2DSharp->m_Post2DSharpChroma[tabidx][modeidx].ncTh0;
			
			xml_node th_1 = channel.append_child("param");
			th_1.append_attribute("Name") = "th_1";
			th_1.append_attribute("DecValue") = (typeidx == 0) ? gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlTh1 : gPost2DSharp->m_Post2DSharpChroma[tabidx][modeidx].ncTh1;
			
			xml_node slp_0 = channel.append_child("param");
			slp_0.append_attribute("Name") = "slp_0";
			slp_0.append_attribute("DecValue") = (typeidx == 0) ? gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlSlope0 : gPost2DSharp->m_Post2DSharpChroma[tabidx][modeidx].ncSlope0;
			
			xml_node slp_1 = channel.append_child("param");
			slp_1.append_attribute("Name") = "slp_1";
			slp_1.append_attribute("DecValue") = (typeidx == 0) ? gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlSlope1 : gPost2DSharp->m_Post2DSharpChroma[tabidx][modeidx].ncSlope1;
			
			if (typeidx == 0)
			{
				xml_node nor_ovsht = channel.append_child("param");
				nor_ovsht.append_attribute("Name") = "nor_ovsht";
				nor_ovsht.append_attribute("DecValue") = gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlNormalOvershoot;
				
				xml_node nor_unsht = channel.append_child("param");
				nor_unsht.append_attribute("Name") = "nor_unsht";
				nor_unsht.append_attribute("DecValue") = gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlNormalUnderhoot;
				
				xml_node nor_ovsht_fac = channel.append_child("param");
				nor_ovsht_fac.append_attribute("Name") = "nor_ovsht_fac";
				nor_ovsht_fac.append_attribute("DecValue") = gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlOvershootFactor;
				
				xml_node nor_unsht_fac = channel.append_child("param");
				nor_unsht_fac.append_attribute("Name") = "nor_unsht_fac";
				nor_unsht_fac.append_attribute("DecValue") = gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlUnderhootFactor;
			}		
		}
	}
	if (bmemc && tabidx == MAP_SRCINDEX_MAX_NUM - 1) {
		SetMemcToTable(m_bMemc);
	}
}

void POST2DSHARPNESS::ImportXml(xml_node tab_node, int tabidx, bool bmemc)
{
	//sharpness_2d
	xml_node sharpness_2d = tab_node.find_child_by_attribute("mode", "Name", "sharpness_2d");

	xml_node config = sharpness_2d.first_child();

	xml_node paramnode = config.first_child();
	gPost2DSharp->bPost2DSharp_en[tabidx] = atoi(paramnode.attribute("DecValue").value());//sharp2d_en

	//LUMA
	xml_node channel = paramnode.next_sibling();

	paramnode = channel.first_child();
	gPost2DSharp->m_Post2DSharpPara[tabidx][0].nFilterMode = atoi(paramnode.attribute("DecValue").value());//filter

	paramnode = paramnode.next_sibling();
	gPost2DSharp->m_Post2DSharpPara[tabidx][0].nScale = atoi(paramnode.attribute("DecValue").value());//scale

	paramnode = paramnode.next_sibling();
	gPost2DSharp->m_Post2DSharpPara[tabidx][0].nGaintap = atoi(paramnode.attribute("DecValue").value());//gain_tap

	paramnode = paramnode.next_sibling();
	gPost2DSharp->m_Post2DSharpPara[tabidx][0].nShoottap = atoi(paramnode.attribute("DecValue").value());//shoot_tap

	//CHROMA
	channel = channel.next_sibling();

	paramnode = channel.first_child();
	gPost2DSharp->m_Post2DSharpPara[tabidx][1].nFilterMode = atoi(paramnode.attribute("DecValue").value());//filter
	
	paramnode = paramnode.next_sibling();
	gPost2DSharp->m_Post2DSharpPara[tabidx][1].nScale = atoi(paramnode.attribute("DecValue").value());//scale
	
	paramnode = paramnode.next_sibling();
	gPost2DSharp->m_Post2DSharpPara[tabidx][1].nGaintap = atoi(paramnode.attribute("DecValue").value());//gain_tap
	
	paramnode = paramnode.next_sibling();
	gPost2DSharp->m_Post2DSharpPara[tabidx][1].nShoottap = atoi(paramnode.attribute("DecValue").value());//shoot_tap

	for(int modeidx = 0; modeidx< 3; modeidx++)
	{
		config = config.next_sibling();//weak medium strong

		for (int typeidx = 0; typeidx < 2; typeidx++)
		{
			channel = (typeidx == 0) ? config.first_child() : channel.next_sibling();

			if(typeidx == 0)//luma
			{
				paramnode = channel.first_child();
				gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlGain_0 = atoi(paramnode.attribute("DecValue").value());//gain_0

				paramnode = paramnode.next_sibling();
				gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlGain_1 = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlGain_2 = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlTh0 = atoi(paramnode.attribute("DecValue").value());//th_0
				
				paramnode = paramnode.next_sibling();
				gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlTh1 = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlSlope0 = atoi(paramnode.attribute("DecValue").value());//slp_0
				
				paramnode = paramnode.next_sibling();
				gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlSlope1 = atoi(paramnode.attribute("DecValue").value());

				paramnode = paramnode.next_sibling();
				gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlNormalOvershoot = atoi(paramnode.attribute("DecValue").value());//nor_ovsht
				
				paramnode = paramnode.next_sibling();
				gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlNormalUnderhoot = atoi(paramnode.attribute("DecValue").value());//nor_unsht
				
				paramnode = paramnode.next_sibling();
				gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlOvershootFactor = atoi(paramnode.attribute("DecValue").value());//nor_ovsht_fac
				
				paramnode = paramnode.next_sibling();
				gPost2DSharp->m_Post2DSharpLuma[tabidx][modeidx].nlUnderhootFactor = atoi(paramnode.attribute("DecValue").value());//nor_unsht_fac
			}

			if(typeidx == 1)//chroma
			{
				paramnode = channel.first_child();
				gPost2DSharp->m_Post2DSharpChroma[tabidx][modeidx].ncGain_0 = atoi(paramnode.attribute("DecValue").value());//gain_0
				
				paramnode = paramnode.next_sibling();
				gPost2DSharp->m_Post2DSharpChroma[tabidx][modeidx].ncGain_1 = atoi(paramnode.attribute("DecValue").value());
				
				paramnode = paramnode.next_sibling();
				gPost2DSharp->m_Post2DSharpChroma[tabidx][modeidx].ncGain_2 = atoi(paramnode.attribute("DecValue").value());
				
				paramnode = paramnode.next_sibling();
				gPost2DSharp->m_Post2DSharpChroma[tabidx][modeidx].ncTh0 = atoi(paramnode.attribute("DecValue").value());//th_0
				
				paramnode = paramnode.next_sibling();
				gPost2DSharp->m_Post2DSharpChroma[tabidx][modeidx].ncTh1 = atoi(paramnode.attribute("DecValue").value());
				
				paramnode = paramnode.next_sibling();
				gPost2DSharp->m_Post2DSharpChroma[tabidx][modeidx].ncSlope0 = atoi(paramnode.attribute("DecValue").value());//slp_0
				
				paramnode = paramnode.next_sibling();
				gPost2DSharp->m_Post2DSharpChroma[tabidx][modeidx].ncSlope1 = atoi(paramnode.attribute("DecValue").value());
			}
		}
	}
	SetTableToMemc(bmemc);
	if (bmemc && tabidx == MAP_SRCINDEX_MAX_NUM - 1) {
		SetMemcToTable(m_bMemc);
	}
}

void POST2DSHARPNESS::SetTableToMemc(bool bmemc) {
	if (!bmemc) {
		memcpy(&bPost2DSharp_en_No_Memc, &bPost2DSharp_en, sizeof(BOOL[MAP_SRCINDEX_MAX_NUM]));
		memcpy(&m_Post2DSharpPara_No_Memc, &m_Post2DSharpPara, sizeof(POST_2DSHARP_PARA[MAP_SRCINDEX_MAX_NUM][2]));
		memcpy(&m_Post2DSharpLuma_No_Memc, &m_Post2DSharpLuma, sizeof(POST_2DSHARP_LUMA_MODE[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM]));
		memcpy(&m_Post2DSharpChroma_No_Memc, &m_Post2DSharpChroma, sizeof(POST_2DSHARP_CHROMA_MODE[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM]));
	}
	else {
		memcpy(&bPost2DSharp_en_Memc, &bPost2DSharp_en, sizeof(BOOL[MAP_SRCINDEX_MAX_NUM]));
		memcpy(&m_Post2DSharpPara_Memc, &m_Post2DSharpPara, sizeof(POST_2DSHARP_PARA[MAP_SRCINDEX_MAX_NUM][2]));
		memcpy(&m_Post2DSharpLuma_Memc, &m_Post2DSharpLuma, sizeof(POST_2DSHARP_LUMA_MODE[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM]));
		memcpy(&m_Post2DSharpChroma_Memc, &m_Post2DSharpChroma, sizeof(POST_2DSHARP_CHROMA_MODE[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM]));
	}
}

void POST2DSHARPNESS::SetMemcToTable(bool bmemc) {
	if (!bmemc) {
		memcpy(&bPost2DSharp_en, &bPost2DSharp_en_No_Memc, sizeof(BOOL[MAP_SRCINDEX_MAX_NUM]));
		memcpy(&m_Post2DSharpPara, &m_Post2DSharpPara_No_Memc, sizeof(POST_2DSHARP_PARA[MAP_SRCINDEX_MAX_NUM][2]));
		memcpy(&m_Post2DSharpLuma, &m_Post2DSharpLuma_No_Memc, sizeof(POST_2DSHARP_LUMA_MODE[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM]));
		memcpy(&m_Post2DSharpChroma, &m_Post2DSharpChroma_No_Memc, sizeof(POST_2DSHARP_CHROMA_MODE[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM]));
	}
	else {
		memcpy(&bPost2DSharp_en, &bPost2DSharp_en_Memc, sizeof(BOOL[MAP_SRCINDEX_MAX_NUM]));
		memcpy(&m_Post2DSharpPara, &m_Post2DSharpPara_Memc, sizeof(POST_2DSHARP_PARA[MAP_SRCINDEX_MAX_NUM][2]));
		memcpy(&m_Post2DSharpLuma, &m_Post2DSharpLuma_Memc, sizeof(POST_2DSHARP_LUMA_MODE[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM]));
		memcpy(&m_Post2DSharpChroma, &m_Post2DSharpChroma_Memc, sizeof(POST_2DSHARP_CHROMA_MODE[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM]));
	}
}