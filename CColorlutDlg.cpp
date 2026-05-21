// CColorlutDlg.cpp : implementation file
//
/*
*SPDX-FileContributor:  ColorLut implementation, modify the read/write register function.
*/
#include "afxwin.h"
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CColorlutDlg.h"
#include "LUTHUE.h"
#ifdef extend_lut
#include "LUTLUMA_HUE.h"
#include "LUTLUMA_LUMA.h"
#include "LUTLUMA_SAT.h"
#include "LUTSAT_HUE.h"
#include "LUTSAT_LUMA.h"
#include "LUTSAT_SAT.h"
#endif
#include "LUTLUMA.h"
#include "LUTSAT.h"
#include "ColorLUTSimple.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
#include "ParamDefine.h"
using namespace pugi;
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CColorlutDlg dialog
int src_index=0;
int SatBitType=0;
BYTE m_HueScale=0;
CColorlutDlg* g_pColorLut = NULL;
extern LUTHUE *g_pLUTHUE;
extern LUTLUMA *g_pLUTLUMA;
extern LUTSAT *g_pLUTSAT;
#ifdef extend_lut 
	   
extern CLUTLUMA_HUE *g_pLUTLUMA_HUE;
extern CLUTLUMA_LUMA *g_pLUTLUMA_LUMA;
extern CLUTLUMA_SAT *g_pLUTLUMA_SAT;
extern CLUTSAT_HUE *g_pLUTSAT_HUE;
extern CLUTSAT_LUMA *g_pLUTSAT_LUMA;
extern CLUTSAT_SAT *g_pLUTSAT_SAT;

extern CFrmConnect *g_CFrmConnect;
#endif

extern CColorLUTSimple * g_pLutSimple;

#define LUT_SAT_Scale 2
//20140114rsm
static int st_nCubePtIdxStart[8] = {0, 1024, 2048, 3072, 4096, 5120, 6144, 7168}; //EvenOdd block Count
string lumalist[16] = {"luma_index_0", "luma_index_1", "luma_index_2", "luma_index_3","luma_index_4", "luma_index_5","luma_index_6", "luma_index_7", "luma_index_8", "luma_index_9","luma_index_10", "luma_index_11","luma_index_12", "luma_index_13", "luma_index_14", "luma_index_15"};
string satlist[11] = {"sat_index_0", "sat_index_1", "sat_index_2", "sat_index_3","sat_index_4", "sat_index_5","sat_index_6", "sat_index_7", "sat_index_8", "sat_index_9","sat_index_10"};
#define MAXSTEP 256
static UserRecord ColorLutStep[MAXSTEP]={0};
static int StepIdx=0;
static int EndIdx=0;

void ColorLut_SetNextStepIndex(int index);
void Get64HueMapValue(int Index,int *index_hue_e,int *index_hue_o,int *hue_e);

CColorlutDlg::CColorlutDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CColorlutDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CColorlutDlg)
	m_X = 0;
	m_Y = 0;
	m_nGetColorB = 0;
	m_nGetColorG = 0;
	m_nGetColorR = 0;
	m_nGetColorHue = 0;
	m_nGetColorSat = 0;
	m_nGetColorY = 0;
	m_LUTtag = _T("");
	m_LUTcrc = _T("");
	m_bAddCRCtoFileName = TRUE;
	m_bSyncWithTV = FALSE;
	m_bLUTen = FALSE;
	m_bsmoothfilteren = FALSE;
	m_ShowRGBOverRange = FALSE;
	m_SmoothRange = 255;
	m_SmoothItem = 0;
	m_BtnRegion=FALSE;
	m_bShowPointValue=FALSE;
	m_nGetColorSatS1 = 0;
	m_nGetColorHueS1 = 0;
	m_nGetColorYS1 = 0;
	m_process = _T("");
	//}}AFX_DATA_INIT

	InitLutTablePoint();

	memset(m_colorLutData.lut,0,sizeof(COLOR_LUT)*MAP_SRCINDEX_MAX_NUM);
	memset(Originlut,0,sizeof(COLOR_LUT)*MAP_SRCINDEX_MAX_NUM);
	memset(lut64bit,0,sizeof(LUT_OFFSET)*16*11*64);

	m_pDlgLUT[0] = new LUTHUE;
	m_pDlgLUT[1] = new LUTLUMA;
	m_pDlgLUT[2] = new LUTSAT;
	m_pDlgLUT[3] = new CLUTLUMA_HUE;
	m_pDlgLUT[4] = new CLUTLUMA_LUMA;
	m_pDlgLUT[5] = new CLUTLUMA_SAT;
	m_pDlgLUT[6] = new CLUTSAT_HUE;
	m_pDlgLUT[7] = new CLUTSAT_LUMA;
	m_pDlgLUT[8] = new CLUTSAT_SAT;

	//m_HueScale = 0;
	m_SatScale = 0;
	m_nCurTab = 0;
	g_pColorLut = (CColorlutDlg*) this;

	InitialMapSrcIndex(m_bySrcIndex);
	m_nColLutSrcSel = MAP_SRC_DTV_SD;
	src_index = m_bySrcIndex[m_nColLutSrcSel];
}
CColorlutDlg::~CColorlutDlg()
{
	//return;//0328
	delete m_dlgVirtualPanel;
}
void CColorlutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CColorlutDlg)
	DDX_Control(pDX, IDC_TAB_COLOR_LUT, m_LUT);
	DDX_Text(pDX, IDC_EDIT_GetX, m_X);
	DDX_Text(pDX, IDC_EDIT_GetY, m_Y);
	DDX_Text(pDX, IDC_LUT_GETCOLOR_B, m_nGetColorB);
	DDX_Text(pDX, IDC_LUT_GETCOLOR_G, m_nGetColorG);
	DDX_Text(pDX, IDC_LUT_GETCOLOR_R, m_nGetColorR);
	DDX_Text(pDX, IDC_LUT_GETCOLOR_Hue, m_nGetColorHue);
	DDX_Text(pDX, IDC_LUT_GETCOLOR_Sat, m_nGetColorSat);
	DDX_Text(pDX, IDC_LUT_GETCOLOR_Y, m_nGetColorY);
	DDX_Check(pDX, IDC_CHK_LUT_SYNC, m_bSyncWithTV);
	DDX_Check(pDX, IDC_CHK_LUT_EN, m_bLUTen);
	DDX_Text(pDX, IDC_LUT_GETCOLOR_SatS1, m_nGetColorSatS1);
	DDX_Text(pDX, IDC_LUT_GETCOLOR_HueS1, m_nGetColorHueS1);
	DDX_Text(pDX, IDC_LUT_GETCOLOR_YS1, m_nGetColorYS1);
	DDX_Text(pDX, IDC_PROGRESS, m_process);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CColorlutDlg, CDialog)
	//{{AFX_MSG_MAP(CColorlutDlg)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_COLOR_LUT, OnSelchangeTabColorLut)
	ON_BN_CLICKED(IDC_LUT_VIRTUAL_PANEL, OnLutVirtualPanel)
	ON_BN_CLICKED(IDC_BUTTON_LUT_SetIndex, OnBUTTONLUTSetIndex)
	ON_BN_CLICKED(IDC_BTN_LOAD_LUT_XML, OnBtnLoadLutXml)
	ON_BN_CLICKED(IDC_BTN_LUT_RESET, OnBtnLutReset)
	ON_BN_CLICKED(IDC_BUTTON_SET_TO_TV, OnButtonSetToTv)
	ON_BN_CLICKED(IDC_BUTTON_SET_TO_XML, OnButtonSetToXml)
	ON_BN_CLICKED(IDC_BTN_APPLY, OnBtnApply)
	ON_BN_CLICKED(IDC_BTN_UNDO, OnBtnUndo)
	ON_BN_CLICKED(IDC_BTN_REDO, OnBtnRedo)
	ON_BN_CLICKED(IDC_BTN_SETSMOOTH, OnBtnSetPointSmooth)
	ON_BN_CLICKED(IDC_BTN_GET_FROM_TV, OnBtnGetFromTv)
	ON_BN_CLICKED(IDC_BTN_RANGESET, OnBtnRangeSet)
	ON_CBN_SELCHANGE(IDC_COMBO_HUEDIFF, OnSelchangeComboHuediff)
	ON_WM_RBUTTONDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CColorlutDlg message handlers
void CColorlutDlg::OnSelchangeTabColorLut(NMHDR* pNMHDR, LRESULT* pResult) 
{
	if (m_LUT.GetCurSel() == m_nCurTab)
		return;

	m_pDlgLUT[m_nCurTab]->ShowWindow(SW_HIDE);
	m_pDlgLUT[m_nCurTab]->DestroyWindow();
	m_nCurTab = m_LUT.GetCurSel();

	CreateSubWindow(m_nCurTab);		
	*pResult = 0;
}

void CColorlutDlg::CreateSubWindow(int nTabIndex)
{
	if(m_LutStyle==0)
	{
		int nDlgID[3] = { IDD_DIALOG_SIMPLE_LUT, IDD_DIALOG_SIMPLE_LUT, IDD_DIALOG_SIMPLE_LUT};
		m_pDlgLUT[nTabIndex]->Create(nDlgID[nTabIndex], &m_LUT);
	}
	else
	{
		int nDlgID[9] = { IDD_LUT_HUE, IDD_LUT_LUMA, IDD_LUT_SATURATION,IDD_LUT_LUMA_HUE,IDD_LUT_LUMA_LUMA,IDD_LUT_LUMA_SAT,IDD_LUT_SAT_HUE,IDD_LUT_SAT_LUMA,IDD_LUT_SAT_SAT};
		m_pDlgLUT[nTabIndex]->Create(nDlgID[nTabIndex], &m_LUT);
	}

	CRect rect;
	GetDlgItem(IDC_TAB_COLOR_LUT)->GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_LUT.AdjustRect(FALSE, &rect);
	m_LUT.SetCurSel(m_nCurTab);
	
  	m_pDlgLUT[nTabIndex]->MoveWindow(&rect, FALSE);
 	m_pDlgLUT[nTabIndex]->EnableWindow(TRUE);
	m_pDlgLUT[nTabIndex]->ShowWindow(SW_SHOW);

}

BOOL CColorlutDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	if(g_tooltype==TYPE_BASIC)
	{
		SetLutStyle(IDC_SIMPLE_LUT);
		GetDlgItem(IDC_SIMPLE_LUT)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_PROFESSION_LUT)->ShowWindow(SW_HIDE);
	}
	else if(g_tooltype==TYPE_FPGA)
	{
		//GetDlgItem(IDC_BTN_GET_FROM_TV)->EnableWindow(FALSE);
		SetLutStyle(IDC_PROFESSION_LUT);
	}
// 	else if(Connect &&ReadFromSiSByte(0x5810ca00)==0x81)
// 	{
// 		SetHueBitLevel(64);
// 		SetLutStyle(IDC_SIMPLE_LUT);
// 		GetDlgItem(IDC_PROFESSION_LUT)->EnableWindow(SW_HIDE);
// 	}
	else
	{
		SetHueBitLevel(32);
		GetDlgItem(IDC_PROFESSION_LUT)->EnableWindow(SW_SHOW);
		SetLutStyle(IDC_PROFESSION_LUT);
	}

	InitSourceComboBox();
	InitSmoothComboBox();
	
	InitRangeComboBox();
	InitHueDiffComboBox();
	/*if(m_LutStyle==0)
	{
		char szDlgName[3][32] = { "Hue", "Luma", "Saturation"};
		for (int i = 0; i < 3; i++)
			m_LUT.InsertItem(i, szDlgName[i]);
	}
	else
	{
		char szDlgName[9][32] = { "HUE-HUE", "HUE-Luma", "HUE-Saturation","LUMA-HUE","LUMA-LUMA","LUMA-SAT","SAT-HUE","SAT-LUMA","SAT-SAT"};
		for (int i = 0; i < 9; i++)
			m_LUT.InsertItem(i, szDlgName[i]);
	}

	m_LUT.SetCurSel(m_nCurTab);
	CreateSubWindow(m_nCurTab);	*/
	SetUserActionStep(m_nCurTab);
	m_dlgVirtualPanel.Create(IDD_DIALOG_VIRTUAL_PANEL, this);//return TRUE;//0328
	m_dlgVirtualPanel.AttachCallbackWnd(VP_COLOR_LUT, GetDataCall, this);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CALLBACK CColorlutDlg::GetDataCall(CWnd* pParentWnd)
{
	CColorlutDlg* pThis = (CColorlutDlg*)pParentWnd;
	pThis->GetColor(TRUE);
}

int CColorlutDlg::HW_Saturation(int B,int R)
{
	
	int abs_cb=abs(B-512);
	int abs_cr=abs(R-512);
	int t=(max(abs_cb,abs_cr)+((3*min(abs_cb,abs_cr))>>3));
	int p=(pow((float)abs_cb,2)+pow((float)abs_cr,2));

	return (t==0)?0:(p/t+t)>>1;//hw algorithm

}

DWORD CColorlutDlg::HW_Arctan(DWORD X)
{

return (15*(4*X*256-X*X))>>16;

}

DWORD CColorlutDlg::HW_Hue(int B,int R)
{

	DWORD abs_Cr_larger,Cb_512_positive,Cr_512_positive,X;	
	DWORD Hue;
	abs_Cr_larger=abs(R-512)>abs(B-512)? 1:0;
	Cb_512_positive=B-512>0? 1:0; 
	Cr_512_positive=R-512>0? 1:0;

	DWORD tmp=(Cb_512_positive<<2)+(Cr_512_positive<<1)+abs_Cr_larger;
	switch(tmp)
	{
		case 0:
			(B==512)? X=0:X=256*abs(R-512)/abs(B-512);
			Hue=180+HW_Arctan(X);
			break;
		case 1:
			(R==512)? X=0:X=256*abs(B-512)/abs(R-512);
			Hue=270-HW_Arctan(X);
			break;
		case 2:
			(B==512)? X=0:X=256*abs(R-512)/abs(B-512);
			Hue=180-HW_Arctan(X);
			break;
		case 3:
			(R==512)? X=0:X=256*abs(B-512)/abs(R-512);
			Hue=90+HW_Arctan(X);
			break;
		case 4:
			(B==512)? X=0:X=256*abs(R-512)/abs(B-512);
			Hue=360-HW_Arctan(X);
			break;
		case 5:
			(R==512)? X=0:X=256*abs(B-512)/abs(R-512);
			Hue=270+HW_Arctan(X);
			break;
		case 6:
			(B==512)? X=0:X=256*abs(R-512)/abs(B-512);
			Hue=HW_Arctan(X);
			break;
		case 7:
			(R==512)? X=0:X=256*abs(B-512)/abs(R-512);
			Hue=90-HW_Arctan(X);
			break;
	}

	return Hue;
}

void SetSatScale()
{
	int sat_base = 8 << LUT_SAT_Scale;
	int value,readVal;

	value = (LUT_SAT_Scale<<6)|(sat_base&0x3f);
	readVal = g_CFrmConnect->ReadRegByAddr(0x5840cb54);
	readVal&= 0xff0000ff;
	g_CFrmConnect->WriteRegByAddr(0x5840cb54,((readVal|(value<<8))|(value<<16)));
}

void CColorlutDlg::GetStage1Color()
{
	if (!g_CFrmConnect->m_bTvConnect) 
	{
		//AfxMessageBox("Please Connect TV first!!", MB_ICONERROR); 
		return;
	}
	COLORRGB rgb = {0, 0, 0};
	GetDpyDataFromVIP338(m_X, m_Y, &rgb, 1);

	m_nGetColorHueS1 = (HW_Hue(rgb.dB*4,rgb.dR*4)%360);
	m_nGetColorSatS1=HW_Saturation(rgb.dB*4,rgb.dR*4);
	m_nGetColorYS1 = rgb.dG*4;
	UpdateData(FALSE);//Update data to edit element
}

void CColorlutDlg::GetColor(BOOL bResetPos) 
{
	//AfxMessageBox("GetColor");
	if (!g_CFrmConnect->m_bTvConnect) 
	{
		AfxMessageBox("Please Connect TV first!!", MB_ICONERROR); 
		return;
	}

	int bkbe1ccb57= g_CFrmConnect->ReadRegByAddr(0x5840cb54); //0x5840cb54[31:24]
	int bkbe1ccb59= g_CFrmConnect->ReadRegByAddr(0x5840cb58); //0x5840cb58[15:8]
	//BYTE bkbe1ccb5b= g_CFrmConnect->ReadByteByAddr(0x5840cb5b); //0x5840cb58[31:24]
	int ucLutStage=1;

	SetLutEnable(FALSE);
	g_CFrmConnect->WriteRegByAddr(0x5840cb54,((bkbe1ccb57&0xffffff)|0x40000000)); //0x5840cb54[31:24]
	g_CFrmConnect->WriteRegByAddr(0x5840cb58,(bkbe1ccb59&0xfeff00ff)); //0x5840cb58[15:8], //0x5840cb58[31:24]

	COLORRGB rgb = {0, 0, 0};
	CSize sizeWnd;
	char szText[32] = "";

	TRACE("bResetPos=%d",bResetPos);
	if (bResetPos)
	{
		GetDpyDataFromVIP338(m_dlgVirtualPanel.m_dptStart.x/100, m_dlgVirtualPanel.m_dptStart.y/100, &rgb, ucLutStage, &sizeWnd); // 0x5840c0bf = 1 swap stage 0/1
		m_X = sizeWnd.cx*m_dlgVirtualPanel.m_dptStart.x/100;
		m_Y = sizeWnd.cy*m_dlgVirtualPanel.m_dptStart.y/100;
		UpdateData(FALSE);
	}
	else
	{
		//UpdateData(TRUE);
		GetDpyDataFromVIP338(m_X, m_Y, &rgb, ucLutStage);
	}

	g_CFrmConnect->WriteRegByAddr(0x5840cb58,bkbe1ccb59); //0x5840cb58[15:8]
	g_CFrmConnect->WriteRegByAddr(0x5840cb54,bkbe1ccb57); //0x5840cb54[31:24]
	SetLutEnable(TRUE);


	m_nGetColorG = rgb.dG*4;
	m_nGetColorB = rgb.dB*4;
	m_nGetColorR = rgb.dR*4;
	m_nGetColorY=m_nGetColorG;

	m_nGetColorSat=HW_Saturation(m_nGetColorB,m_nGetColorR);
	
	m_nGetColorHue=(HW_Hue(m_nGetColorB,m_nGetColorR)%360);

	GetStage1Color();
	if(ucLutStage==1)
		m_nGetColorSat=m_nGetColorSatS1+64;
	UpdateData(FALSE);//Update data to edit element

	UpdateSubPage(m_nCurTab);
	
	//GetPivotAddressFromXYZ(m_nGetColorHue,m_nGetColorSat,m_nGetColorY);
	UpdateData(FALSE);//0328test

	SetDlgItemInt(IDC_LUT_GETCOLOR_Hue,m_nGetColorHue);
}

void CColorlutDlg::OnLutVirtualPanel() 
{//return;//0328
	g_pColorLut->m_dlgVirtualPanel.ShowWindow(!g_pColorLut->m_dlgVirtualPanel.IsWindowVisible());
	g_pColorLut->m_dlgVirtualPanel.EnableBorder(g_pColorLut->m_dlgVirtualPanel.IsWindowVisible());
}

BOOL CColorlutDlg::DestroyWindow() 
{
	// TODO: Add your specialized code here and/or call the base class
	m_dlgVirtualPanel.DestroyWindow();//if not add this , it will cause system-hang..

	return CDialog::DestroyWindow();
}


int CColorlutDlg::GetPivotAddressFromXYZ(int H, int S, int Y)
{

	int addr;
	addr=GetAddressFromXYZ(H,S,Y);
	addr=st_nCubePtIdxStart[addr>>10]+(addr&0x3ff);
	TRACE("addr=%d\n",addr); 
		
	return addr;
  
} 

void CColorlutDlg::CheckSyncToTV(int H, int S , int Y)
{
	int addr;
	if(m_bSyncWithTV && g_CFrmConnect->m_bTvConnect)
	{
		if(GetHueBitLevel()==64)
			addr=GetLutHw64Address(H,S,Y);
		else
			addr=GetLutHwAddress(H,S,Y);//GetPivotAddressFromXYZ(H,S,Y);//get address

		g_CFrmConnect->WriteRegByAddr(0x5840c180,addr);//set HW Address
		g_CFrmConnect->WriteRegByAddr(0x5840c184,GetHWTableValue(H,S,Y));//Write Address
		//g_CFrmConnect->WriteRegByAddr(0x5840c180,0);//Reset HW address
	}
}


DWORD CColorlutDlg::GetAddressFromXYZ(IN int nIdx_x_Cb, IN int nIdx_y_Cr, IN int nIdx_z_Y) // Idx = 0~16
{
	static char cParmY[8] = {96, 96, 80, 80, 96, 96, 80, 80};
	static char cParmCb[8] = {1, 1, 1, 1, 1, 1, 1, 1};
	static char cParmCr[8] = {16, 16, 16, 16, 16, 16, 16, 16};
	
	LUT_PT ptIdxLow, ptIdxHigh;
	
	ptIdxLow.nz_Y = nIdx_z_Y >> 1;
	ptIdxLow.nx_Cb = nIdx_x_Cb >> 1;
	ptIdxLow.ny_Cr = nIdx_y_Cr >> 1;
	
	ptIdxHigh.nz_Y = nIdx_z_Y&0x1;
	ptIdxHigh.nx_Cb = nIdx_x_Cb&0x1;
	ptIdxHigh.ny_Cr = nIdx_y_Cr&0x1;
	int nEvenOddIndex = (ptIdxHigh.nz_Y<<2)+(ptIdxHigh.ny_Cr<<1)+ptIdxHigh.nx_Cb;
	
	int x = ptIdxLow.nx_Cb*cParmCb[nEvenOddIndex]+ptIdxLow.ny_Cr*cParmCr[nEvenOddIndex]+ptIdxLow.nz_Y*cParmY[nEvenOddIndex];
	//eee 0~639		0
	//eeo 1024~1663 1
	//eoe 2048~2815 2
	//eoo 3072~3839 3
	//oee 4096~4735 4
	//oeo 5120~5759 5
	//ooe 6144~6911 6
	//ooo 7168~7935 7
	
	/*
	HSY		YHS
	0->3	0->3
	1->2	1->7
	2->1	2->1
	3->0	3->5
	4->7	4->2
	5->6	5->6
	6->5	6->0
	7->4	7->4
	*/
	switch(nEvenOddIndex) // fit hardward codding
	{
		case 0:
				nEvenOddIndex = 3;
			break;
		case 1:
				nEvenOddIndex = 7;
			break;
		case 2:
				nEvenOddIndex = 1;
			break;
		case 3:
				nEvenOddIndex = 5;
			break;
		case 4:
				nEvenOddIndex = 2;
			break;
		case 5:
				nEvenOddIndex = 6;
			break;
		case 6:
				nEvenOddIndex = 0;
			break;
		case 7:
				nEvenOddIndex = 4;
			break;
	}

	return x+(nEvenOddIndex<<10);
}

void CColorlutDlg::SetLutEnable(int bEnable)
{
	g_CFrmConnect->WriteRegByAddr(0x5840ca00,((g_CFrmConnect->ReadRegByAddr(0x5840ca00)&0xfffffffe)|((UINT)bEnable&0x1)));
}

BOOL CColorlutDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_LUT_SRC_INDEX);

	switch (wNotify)
	{
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_LUT_SRC_INDEX)
		{
			int nSel = pComboSrcIndex->GetCurSel();
			if (src_index == nSel) break;
			src_index = nSel;
			//Add here---1.Update data to UI 2.Fill to HW.
			UpdateSubPage(m_nCurTab);
		}
		else if (nCtrlID == IDC_COMBO_LUT_SrcSel)
		{
			m_nColLutSrcSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			SetDlgItemInt(IDC_EDIT_LUT_index, m_bySrcIndex[m_nColLutSrcSel]);
		}
		break;
	case BN_CLICKED:
		if(nCtrlID==IDC_CHK_LUT_SYNC)
		{
		m_bSyncWithTV=((CButton*)GetDlgItem(IDC_CHK_LUT_SYNC))->GetCheck();
		TRACE("m_bSyncWithTV=%d\n",m_bSyncWithTV);
		if(m_bSyncWithTV)
		{
 			if (!g_CFrmConnect->m_bTvConnect) 
 			{
 				AfxMessageBox("Attenation!!The connection still not link with TV!!", MB_ICONERROR); 
 				return CDialog::OnCommand(wParam, lParam);
 			}
 			else
 			{
 				SetLutToTV(1);
 			}
		}
		}
		if(nCtrlID==IDC_CHK_LUT_EN)
		{
			m_bLUTen=((CButton*)GetDlgItem(IDC_CHK_LUT_EN))->GetCheck();
			//use mode field in struct _COLOR_REG ,remove the writed reg opr.
			//SetLutEnable(m_bLUTen);
		}

		if(nCtrlID==IDC_SIMPLE_LUT || nCtrlID==IDC_PROFESSION_LUT)
		{
			SetLutStyle(nCtrlID);
		}

		break;
	case CBN_DROPDOWN:
		if (nCtrlID == IDC_COMBO_LUT_SRC_INDEX)
		{
			InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, TRUE);
			pComboSrcIndex->SetCurSel(src_index);
			AutoSetComboWidth(pComboSrcIndex, this);
		}
		break;
	case CBN_CLOSEUP:
		if (nCtrlID == IDC_COMBO_LUT_SRC_INDEX)
		{
			int nIndex = pComboSrcIndex->GetCurSel();
			InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
			pComboSrcIndex->SetCurSel(nIndex);
		}
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CColorlutDlg::OnBUTTONLUTSetIndex() 
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_LUT_SrcSel);
	int nIndex = GetDlgItemInt(IDC_EDIT_LUT_index);

	if (nIndex >= MAP_SRCINDEX_MAX_NUM)
	{
		AfxMessageBox("we only have 0~5 tables!! retry again.");
		return;
	}
	m_bySrcIndex[m_nColLutSrcSel] = nIndex;
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nColLutSrcSel);
}

void CColorlutDlg::SortLUT64Bit(IN DWORD (&dwOffset)[16][11][64], OUT DWORD *dwOffsetSort) 
{
	int x, y, z;
	DWORD dwAddr;
	int nCount[8];
	memset(nCount, 0, sizeof(nCount));
	int nMax[8];
	memset(nMax, 0, sizeof(nMax));
	
	for (z = 0; z < 16; z++)
	{
		for (y = 0; y < 11; y++)
		{
			for (x = 0; x < 64; x++)
			{
				dwAddr = GetLutHw64Address(x,y,z);//GetAddressFromXYZ(x, y, z);
				dwOffsetSort[dwAddr] = dwOffset[z][y][x];
			}	
		}
	}
}

void CColorlutDlg::SortLUTV3(IN DWORD (&dwOffset)[16][11][32], OUT DWORD *dwOffsetSort) 
{
	int x, y, z;
	DWORD dwAddr;
	int nCount[8];
	memset(nCount, 0, sizeof(nCount));
	int nMax[8];
	memset(nMax, 0, sizeof(nMax));
	
	for (z = 0; z < 16; z++)
	{
		for (y = 0; y < 11; y++)
		{
			for (x = 0; x < 32; x++)
			{
				dwAddr = GetLutHwAddress(x,y,z);//GetAddressFromXYZ(x, y, z);

				dwOffsetSort[dwAddr] = dwOffset[z][y][x];
			}	
		}
	}
	
}

BOOL CColorlutDlg::CalcDiff64Bit(int index,IN LUT_OFFSET (&ptLUTout)[16][11][64], OUT DWORD (&dwOffset)[16][11][64])
{
	int x, y, z;
	int iHdiff, iSdiff, iYdiff;
	int HueDiff=((CComboBox*)GetDlgItem(IDC_COMBO_HUEDIFF))->GetCurSel();
	int IsByPassHue = ((CButton*)GetDlgItem(IDC_CHECK_PASS_HUE))->GetCheck();
	int IsByPassLuma = ((CButton*)GetDlgItem(IDC_CHECK_PASS_LUMA))->GetCheck();
	int IsByPassSAT = ((CButton*)GetDlgItem(IDC_CHECK_PASS_SAT))->GetCheck();
	
	for (z = 0; z < 16; z++)
	{
		for (y = 0; y < 11; y++)
		{
			for (x = 0; x < 64; x++)
			{
				
				iHdiff=ptLUTout[z][y][x].Hoffset;
				iSdiff=ptLUTout[z][y][x].Soffset+m_Global_S_offset;
				iYdiff=ptLUTout[z][y][x].Yoffset;
				
				if(IsByPassHue)
					iHdiff = 0;//Originlut[index].m_LutOffset[z][y][x].Hoffset;
				if(IsByPassLuma)
					iYdiff = 0;//Originlut[index].m_LutOffset[z][y][x].Yoffset;
				if(IsByPassSAT)
					iSdiff=  0+m_Global_S_offset;//Originlut[index].m_LutOffset[z][y][x].Soffset+m_Global_S_offset;

				//iHdiff = iHdiff/(1<<HueDiff);
				//iSdiff = iSdiff*3;
				CheckHueBoundary(&iHdiff);
				CheckSATBoundary(&iSdiff);
				CheckLumaBoundary(&iYdiff);
				dwOffset[z][y][x] = ((iHdiff&0x1f)<<11)+((iSdiff&0x1f)<<6)+(iYdiff&0x3f);

			}	
		}
	}
	return TRUE;
}

BOOL CColorlutDlg::CalcDiffV3(int index,IN LUT_OFFSET (&ptLUTout)[16][11][32], OUT DWORD (&dwOffset)[16][11][32])
{
	int x, y, z;
	int iHdiff, iSdiff, iYdiff;
	int HueDiff=((CComboBox*)GetDlgItem(IDC_COMBO_HUEDIFF))->GetCurSel();
	int IsByPassHue = ((CButton*)GetDlgItem(IDC_CHECK_PASS_HUE))->GetCheck();
	int IsByPassLuma = ((CButton*)GetDlgItem(IDC_CHECK_PASS_LUMA))->GetCheck();
	int IsByPassSAT = ((CButton*)GetDlgItem(IDC_CHECK_PASS_SAT))->GetCheck();
	
	for (z = 0; z < 16; z++)
	{
		for (y = 0; y < 11; y++)
		{
			for (x = 0; x < 32; x++)
			{
				
				iHdiff=ptLUTout[z][y][x].Hoffset;
				iSdiff=ptLUTout[z][y][x].Soffset+m_Global_S_offset;
				iYdiff=ptLUTout[z][y][x].Yoffset;
				
				if(IsByPassHue)
					iHdiff = 0;//Originlut[index].m_LutOffset[z][y][x].Hoffset;
				if(IsByPassLuma)
					iYdiff = 0;//Originlut[index].m_LutOffset[z][y][x].Yoffset;
				if(IsByPassSAT)
					iSdiff=  0+m_Global_S_offset;//Originlut[index].m_LutOffset[z][y][x].Soffset+m_Global_S_offset;

				//iHdiff = iHdiff/(1<<HueDiff);
				//iSdiff = iSdiff*3;
				CheckHueBoundary(&iHdiff);
				CheckSATBoundary(&iSdiff);
				CheckLumaBoundary(&iYdiff);
				dwOffset[z][y][x] = ((iHdiff&0x1f)<<11)+((iSdiff&0x1f)<<6)+(iYdiff&0x3f);

			}	
		}
	}
	return TRUE;
}

BOOL CColorlutDlg::SaveLutBin(LPCTSTR lpszFileName, LPCTSTR lpszTagName, DWORD* pdwCRC/*=NULL*/)
{
	int i, j;
	FILE *fp;
	//FILE *fp2=fopen(_T("savelut.tbl"),_T("wb"));
	//FILE *fp3=fopen("alllut.tbl","wb");
	fp = fopen(lpszFileName, "wb");
	//0216-savebin
	if (NULL != fp)
	{
		LUT_BIN_HEAD head;
		LUT_BIN_END end;
		DWORD dwCRC;
		DWORD dwOffsetSort[7936]={512};
		DWORD dwOffset[16][11][32];
		char *CRCData;

		CRCData = (char *)malloc(7936*sizeof(DWORD)*MAP_SRCINDEX_MAX_NUM);
		
		memset(&head, 0, sizeof(LUT_BIN_HEAD));
		memset(&end, 0, sizeof(LUT_BIN_END));
		head.byTableCount = MAP_SRCINDEX_MAX_NUM;
		head.dwFileSize = sizeof(LUT_BIN_HEAD)+sizeof(dwOffsetSort)*head.byTableCount+sizeof(LUT_BIN_END);
		strcpy(head.szVer, "LUT"); head.szVer[3] = 0x3;
		head.wHeadLength = sizeof(LUT_BIN_HEAD);
		head.wIndexOffset = sizeof(LUT_BIN_HEAD)-sizeof(LUT531_BIN_SUB_HEAD)*MAP_SRCINDEX_MAX_NUM;
		sprintf_s(head.szTag, lpszTagName);
		head.bySourceCount = MAP_SRC_NUM;
		head.HueScale = ((CComboBox*)GetDlgItem(IDC_COMBO_HUEDIFF))->GetCurSel();
		head.SatScale = LUT_SAT_Scale;

		memcpy(head.bySrcIndex, m_bySrcIndex, sizeof(m_bySrcIndex));
		fwrite(&head, sizeof(LUT_BIN_HEAD), 1, fp);

		for (i = 0; i < head.byTableCount; i++)//back20140214
		{
			dwCRC = 0;
			//CalcDiffV3(i,lut[i].m_LutOffset, dwOffset);
			SortLUTV3(dwOffset, dwOffsetSort);
			
			fwrite(&dwOffsetSort,sizeof(dwOffsetSort),1, fp);
			
			memcpy(CRCData+(i*7936*sizeof(DWORD)),dwOffsetSort,sizeof(dwOffsetSort));
			

			for (j = 0; j < 7936;j++)//5632; j++)
			{
				dwCRC ^= dwOffsetSort[j];
	
			}

			head.subHead[i].dwOffset = sizeof(dwOffsetSort)*i+head.wHeadLength;
			head.subHead[i].dwTableSize = sizeof(dwOffsetSort);
			head.subHead[i].dwCRC = CountCRC32((char*)dwOffsetSort,sizeof(dwOffsetSort));
			TRACE("sub CRC = %x",head.subHead[i].dwCRC);
			//head.subHead[i].dwReserved=(ReadFromSiS(0x5810cb54)&0x03);//0216
		}

		TRACE("COUNT=%d",sizeof(dwOffsetSort)*MAP_SRCINDEX_MAX_NUM);
		TRACE("%x %x %x",CRCData[(sizeof(dwOffsetSort)*MAP_SRCINDEX_MAX_NUM)-3],CRCData[(sizeof(dwOffsetSort)*MAP_SRCINDEX_MAX_NUM)-2],CRCData[(sizeof(dwOffsetSort)*MAP_SRCINDEX_MAX_NUM)-1]);
		end.dwCRC = CountCRC32(CRCData,sizeof(dwOffsetSort)*MAP_SRCINDEX_MAX_NUM);//+MAP_SRCINDEX_MAX_NUM*sizeof(DWORD));

		fwrite(&end, sizeof(LUT_BIN_END), 1, fp);
		rewind(fp);
		fwrite(&head, sizeof(LUT_BIN_HEAD), 1, fp);
		fclose(fp);
		free(CRCData);
		if (pdwCRC) *pdwCRC = end.dwCRC;
	}
	else
	{
		AfxMessageBox("Open file fail!!", MB_ICONERROR);
		//fclose(fp2);
		//fclose(fp3);
		return FALSE;
	}
	return TRUE;
}

void CColorlutDlg::OnBtnLoadLutXml() 
{
 	if (!g_CFrmConnect->m_bTvConnect)
 	{
 		LoadLutFromFileDialog();
 		SetLutEnCheckBox(TRUE);
 	}
 	else
	{
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING, 100, "From File");
		SubMenu.AppendMenu(MF_STRING, 101, "From Current TV");
		//SubMenu.AppendMenu(MF_STRING, 102, "From TV Shadow");

		POINT curPos;
		::GetCursorPos(&curPos);
		
		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);

		switch(nSelection)
		{
		case 100:
			LoadLutFromFileDialog(nSelection);
			SetLutEnCheckBox(TRUE);
			break;
		case 101:
			if (IDOK == AfxMessageBox("It will take several time, OK?", MB_OKCANCEL))
			{
				LoadLutFromFileDialog(nSelection);
				SetLutEnCheckBox(TRUE);
				/*m_bLUTen=g_CFrmConnect->ReadRegByAddr(0x5840ca00)&0x1;
				((CButton*)GetDlgItem(IDC_CHK_LUT_EN))->SetCheck(m_bLUTen);
				GetLutFromTV();*/
			}
			break;
		case 102:
			if (IDOK==AfxMessageBox("It will take several time, OK?", MB_OKCANCEL))
			{
				LoadLutFromTVShadow();
				SetLutEnCheckBox(TRUE);
			}
			break;
			
		}
	}
	UpdateSubPage(m_nCurTab);
//	g_pColorLutv3->SyncParallelDlg();	
}

void CColorlutDlg::LoadLutFromFileDialog(int nSelection)
{
	LoadLutXml(nSelection);
	UpdateData(FALSE);
	InitSourceComboBox();
	SetUserActionStep(m_nCurTab);
}

void CColorlutDlg::LoadLutXml(int nSelection)
{
	char xmlPath[MAX_PATH] = "";
	if (nSelection == 100) {
		CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST, _T("ColorLut Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
		if (IDOK != dlg.DoModal())
		{
			AfxMessageBox(_T("Import ColorLut Parameter Fail!"));
			return;
		}
		strcpy(xmlPath, dlg.GetPathName().GetBuffer(0));
	}
	else if (nSelection == 101)
	{
		if (g_CFrmConnect->m_bTvConnect)
		{
			//获取当前PC的配置
			char g_szXmldic[MAX_PATH];
			GetExeFilePath(g_szXmldic, "", MAX_PATH);
			_tcscat(g_szXmldic, _T("\\template"));
			CString g_strXmldic(g_szXmldic);
			system("adb pull /mnt/vendor/enhance " + g_strXmldic);

			//检测文件是否存在
			strcpy(xmlPath, g_szXmldic);
			_tcscat(xmlPath, _T("\\enhance\\ColorLut.xml"));
			if (FILE* file = fopen(xmlPath, "r")) {
				fclose(file);
			}
			else {
				AfxMessageBox("Get TV ColorMatrix XML Failed!");
				return;
			}
		}
		else
		{
			AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
			return;
		}
	}
	xml_document doc;
	if (!doc.load_file(xmlPath)) { //加载xml文件
		AfxMessageBox(_T("Import ColorLut Parameter Fail!"));
		return;
	}

	//root
	xml_node root = doc.child("root");

	xml_node version_node = root.first_child();
	m_colorLutData.nMajorVersion = atoi(version_node.attribute("major_version").value());
	version_node = version_node.next_sibling();
	char* ptr;
	m_colorLutData.version = strtoul(version_node.attribute("version").value(),&ptr, 10);

	//input_mapping_table
	xml_node mode_node = root.child("mode");
	xml_node source_node = mode_node.first_child();//DTV_SD
	m_bySrcIndex[0] = atoi(source_node.attribute("DecValue").value());
	for(int idx = 1; idx< MAP_SRC_NUM; idx++)//DTV_HD to HDR
	{	
		source_node = source_node.next_sibling();
		m_bySrcIndex[idx] = atoi(source_node.attribute("DecValue").value());
	}
	
	//lut tab
	xml_node tab_node = mode_node.next_sibling();
	xml_node luma_node,sat_node,offset_node;
	for(int tabidx = 0; tabidx<MAP_SRCINDEX_MAX_NUM; tabidx++)
	{
		luma_node = tab_node.first_child();
		for (int z = 0; z < 16; z++)
		{
			sat_node = luma_node.first_child();
			for (int y = 0; y < 11; y++)
			{
				offset_node = sat_node.first_child();
				for (int x = 0; x < 32; x++)
				{
					m_colorLutData.lut[tabidx].m_LutOffset[z][y][x].Hoffset = atoi(offset_node.attribute("hue_value").value());
					m_colorLutData.lut[tabidx].m_LutOffset[z][y][x].Soffset = atoi(offset_node.attribute("sat_value").value());
					m_colorLutData.lut[tabidx].m_LutOffset[z][y][x].Yoffset = atoi(offset_node.attribute("luma_value").value());
					offset_node = offset_node.next_sibling();
				}
				sat_node = sat_node.next_sibling();
			}
			luma_node = luma_node.next_sibling();
		}

		tab_node = tab_node.next_sibling();
	}
	AfxMessageBox(_T("Import Colorlut Parameter Successed!"));
}

void GetAddrHSYValue(DWORD Value,int *HValue,int *SValue,int *YValue)
{
	*HValue = (Value>>11)&0x1f;      //H
	if((*HValue>>4)==1)
	{//2+
		*HValue=(-1)*(16-(*HValue&0xf));
	}//2-
	
	*SValue = ((Value>>6)&0x1f)-m_Global_S_offset; //S
	
	*YValue = (Value)&0x3f; //Y
	if((*YValue>>5)==1)//Y<0
		*YValue=(-1)*(32-(*YValue&0x1f));
}

void Output64BitLutTable(DWORD LutTable[15872])
{
	int DataNum=0;
	int iTableCnt;
	INT32 ColorLUT531_Block_PointNum[8] = {1280, 1280, 1536, 1536, 1280, 1280, 1536, 1536};
	CString fileName;

	for(int i=0;i<8;i++)
	{
		fileName.Format("533lut%d.txt",i);
		FILE *fp=_tfopen(fileName,_T("wb"));

		fprintf(fp,"set_reg(`REG_DPY_RGN_ADDR,14'h%04x);\n",DataNum);

		for (iTableCnt=0;iTableCnt<ColorLUT531_Block_PointNum[i];iTableCnt++)//for (iTableCnt=0;iTableCnt<ColorLUT330C_Block_PointNum[i];iTableCnt++)
		{
				fprintf(fp,"set_reg(`REG_DPY_RGN_DATA,16'h%04x);\n",LutTable[DataNum]&0xffff);
				DataNum++;						
				//fprintf(fp,_T("[%d]:0x%08x \n"),DataNum,dwOffsetSort[DataNum]);			
		}
		fclose(fp);

		if(DataNum==1280) DataNum=2048;
		if(DataNum==3328) DataNum=4096;
		if(DataNum==5632) DataNum=6144;
		if(DataNum==7680) DataNum=8192;
		if(DataNum==9472) DataNum=10240;
		if(DataNum==11520) DataNum=12288;
		if(DataNum==13824) DataNum=14336;
	}
}

void CColorlutDlg::Calc64BitValue(DWORD (*Output)[15872])
{
	int iHdiff,iYdiff,iSdiff;
	int dwAddr;
	for (int c = 0; c < 16; c++)
	{
		for (int b = 0; b< 11; b++)
		{
			for (int a = 0; a < 64; a++)
			{
				iHdiff=lut64bit[c][b][a].Hoffset;
				iSdiff=lut64bit[c][b][a].Soffset+m_Global_S_offset;
				iYdiff=lut64bit[c][b][a].Yoffset;

				CheckHueBoundary(&iHdiff);
				CheckSATBoundary(&iSdiff);
				CheckLumaBoundary(&iYdiff);
				dwAddr = GetLutHw64Address(a,b,c);
				(*Output)[dwAddr] = ((iHdiff&0x1f)<<11)|((iSdiff&0x1f)<<6)|(iYdiff&0x3f);
			}	
		}
	}
}

void CColorlutDlg::TransTableBySatScale(int index,int SatScale)
{
	TRACE("SatScale=%d",SatScale);		
	if(SatScale != LUT_SAT_Scale)
	{
		for (int Y = 0; Y < 16; Y++)
		{
			for (int S = 0; S < 11; S++)
			{
				for (int H = 0; H < 64; H++)
				{
					if(SatScale > LUT_SAT_Scale)
						m_colorLutData.lut[index].m_LutOffset[Y][S][H].Soffset = m_colorLutData.lut[index].m_LutOffset[Y][S][H].Soffset >> (SatScale-LUT_SAT_Scale);
					else
						m_colorLutData.lut[index].m_LutOffset[Y][S][H].Soffset = m_colorLutData.lut[index].m_LutOffset[Y][S][H].Soffset << (LUT_SAT_Scale-SatScale);

					//check boundary
					if(m_colorLutData.lut[index].m_LutOffset[Y][S][H].Soffset>=23) 
						m_colorLutData.lut[index].m_LutOffset[Y][S][H].Soffset=23;	
					if(m_colorLutData.lut[index].m_LutOffset[Y][S][H].Soffset<-8) 
						m_colorLutData.lut[index].m_LutOffset[Y][S][H].Soffset=-8;
				}
			}
		}
	}
}

void CColorlutDlg::Sort64bitOffsetToLutPt(IN DWORD *dw64bitOffsetSort, OUT LUT_OFFSET (&ptLUTout)[16][11][64])
{
	int HValue=0,SValue=0,YValue=0;
	DWORD dwAddr;
	DWORD dwOffset;

	FILE *fp;
	fp=fopen("LutGetFromTV.tbl","wb");
	for(int i=0;i<15872;i++)
	{
		fprintf(fp,"[%d]:%08x\n",i,dw64bitOffsetSort[i]);
    }
	fclose(fp);
	for (int z = 0; z < 16; z++)
	{
		for (int y = 0; y < 11; y++)
		{
			for (int x = 0; x < 64; x++)
			{

				dwAddr = GetLutHw64Address(x,y,z);//GetAddressFromXYZ(x, y, z);
				dwOffset = dw64bitOffsetSort[dwAddr];

				GetAddrHSYValue(dwOffset,&HValue,&SValue,&YValue);
				lut64bit[z][y][x].Hoffset = HValue; //* (1<<HueDiff);
				lut64bit[z][y][x].Soffset = SValue;
				lut64bit[z][y][x].Yoffset = YValue;

			}
		}
	}
}

void CColorlutDlg::SortOffsetToLutPt(IN DWORD *dwOffsetSort, OUT LUT_OFFSET (&ptLUTout)[16][11][32])
{
	//int i, j, x, y, z, xv=0, yv=0, zv=0;
	int HValue=0,SValue=0,YValue=0;
	DWORD dwAddr;
	DWORD dwOffset;

	for (int z = 0; z < 16; z++)
	{
		for (int y = 0; y < 11; y++)
		{
			for (int x = 0; x < 32; x++)
			{

				dwAddr = GetLutHwAddress(x,y,z);//GetAddressFromXYZ(x, y, z);

				dwOffset = dwOffsetSort[dwAddr];

				GetAddrHSYValue(dwOffset,&HValue,&SValue,&YValue);
				ptLUTout[z][y][x].Hoffset = HValue; //* (1<<HueDiff);
				ptLUTout[z][y][x].Soffset = SValue;
				ptLUTout[z][y][x].Yoffset = YValue;

			}
		}
	}
//	AfxMessageBox("go into here......2");
	//DiffLevel=1<<DiffLevel;
	/*for (i = 0; i < 8; i++)
	{//0+
		for (j = 0; j < st_nCubePtCount[i]; j++)
		{//1+
			dwAddr = (i<<10)+j;
			GetXYZFromAddress(dwAddr, x, y, z);
			dwOffset = dwOffsetSort[st_nCubePtIdxStart[i]+j];

			
			xv = (dwOffset>>11)&0x1f;      //H
			if((xv>>4)==1)
			{//2+
			xv=(-1)*(16-(xv&0xf));
			
		//	if(xv==0)
		//		xv=-16;
			}//2-
			//S:0~31
			
			yv = ((dwOffset>>6)&0x1f)-m_Global_S_offset; //S
			zv = (dwOffset)&0x3f; //Y
			if((zv>>5)==1)//Y<0
			{//2+
				zv=(-1)*(32-(zv&0x1f));
			//if(zv==0)
			//	zv=-32;	
			}//2-
			ptLUTout[z][y][x].Hoffset = xv;
			ptLUTout[z][y][x].Soffset = yv;
			ptLUTout[z][y][x].Yoffset = zv;
	
		}//1-
	}//0-*/
//	AfxMessageBox("exit here......2");
}


BOOL CColorlutDlg::CheckTotalTableFileCRC(FILE *fp, OUT DWORD *pdwCRCOut/*=NULL*/)
{
	if (NULL != fp)
	{
		rewind(fp);

		DWORD dwCRC = 0,dwRead;
		char *fpData;
		int CRCLength;
		int nFileLength = filelength(fileno(fp));
		int i;

		fpData = (char *)malloc(nFileLength-1);
		CRCLength = nFileLength-sizeof(LUT_BIN_HEAD)-sizeof(LUT_BIN_END);
		//fread(fpData, 1, (nFileLength>>2)-1, fp);

		for(i=0; i<sizeof(LUT_BIN_HEAD);i++)
		{
			fread(&dwRead, 1, 1, fp);
		}
			TRACE("%x",CRCLength);
		for (i = 0; i < CRCLength; i++)
		{
			fread(&dwRead, 1, 1, fp);
			memcpy(fpData+i,&dwRead,1);
		}

		for (i=0;i<(sizeof(LUT_BIN_END)-4);i++)
		{
			fread(&dwRead, 1, 1, fp);
		}
		
		TRACE("%x %x %x",fpData[CRCLength-3],fpData[CRCLength-2],fpData[CRCLength-1]);
		dwCRC = CountCRC32(fpData,CRCLength);
		fread(&dwRead, 1, 4, fp);
		
		TRACE("Fp=%x courn=%x %d %d",dwRead,dwCRC,CRCLength,nFileLength);
		//if (dwRead != dwCRC) {AfxMessageBox("Check CRC Error!!", MB_ICONERROR); return FALSE;}
		if (pdwCRCOut) *pdwCRCOut = dwCRC;
		return TRUE;
	}
	return FALSE;
}

BOOL CColorlutDlg::CheckSingleTableCRC(FILE *fp, int nOffset, int nSize, DWORD dwCRCInput)
{
	if (NULL != fp)
	{
		fseek(fp, nOffset, SEEK_SET);
		
		DWORD dwCRC = 0, dwRead;
		int i;
		for (i = 0; i < (nSize>>2); i++)
		{
			fread(&dwRead, 1, 4, fp);
			dwCRC ^= dwRead;
		}
		if (dwCRCInput != dwCRC) return FALSE;
		return TRUE;
	}
	return FALSE;
}
void CColorlutDlg::GetLutFromTV()
{
	if (g_CFrmConnect->m_bTvConnect) 
	{
		for(int index=0; index<11; index++)
		{

			int bRet = g_CFrmConnect->m_pfReadTuningModule(E_ColorLut, BSL_CMD_READ_TUNING_MODULE, &colorReg, sizeof(colorReg));
			if (bRet != sizeof(colorReg))
			{
				AfxMessageBox("Read ColorLut Parameter Failed!");
				return;
			}
			for(int j=0; j<16; j++)
			{
				for(int k=0; k<32; k++)
				{
					memcpy(&m_colorLutData.lut[src_index].m_LutOffset[j][colorReg.satIndex][k],&colorReg.m_LutOffset[j][k],sizeof(colorReg.m_LutOffset[j][k]));
				}
			}
		}
		AfxMessageBox("Read ColorLut Parameter Success!");
		SetUserActionStep(m_nCurTab);
		TransTableBySatScale(src_index,g_CFrmConnect->ReadRegByAddr(0x5840cb54) >> 14);
	}
	else
	{
		AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
	}
}

void WriteLutLog(DWORD data[],int AddrStart,int DataSize, char outfilename[])
{
	FILE *fp;
	int cnt;
	fp = fopen(outfilename,"w+");
	if(fp)
	{
		for(cnt=0;cnt<DataSize;cnt++)
		{
			fprintf(fp,"Address=%d  value=0x%x\n",AddrStart+cnt,data[cnt]);
		}
	}
	fclose(fp);
}


void CColorlutDlg::SetLutToTV(BOOL bWriteAll/*=TRUE*/)
{
	COMSTAT ComStat;
	int hue_scale = ((CComboBox*)GetDlgItem(IDC_COMBO_HUEDIFF))->GetCurSel();
	int luma_scale = 0;
	int bRet,value;
	UINT8 bEnableLut = ((CButton*)GetDlgItem(IDC_CHK_LUT_EN))->GetCheck();
	//CalcDiffV3(src_index,lut[src_index].m_LutOffset, dwOffset);
	//SortLUTV3(dwOffset, m_colorLutData.dwOffsetSort);
	if (!g_CFrmConnect->m_bTvConnect) 
	{
		AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
		return;
	}
	g_CFrmConnect->WriteRegByAddr(0x5840cb50,((g_CFrmConnect->ReadRegByAddr(0x5840cb50))&0xffffff00)|0x3);

	// sat scale
	SetSatScale();


	// hue scale
	value = g_CFrmConnect->ReadRegByAddr(0x5840cb54);
	value = (value&0xfffffffc)|(hue_scale&0x3);
	g_CFrmConnect->WriteRegByAddr(0x5840cb54,((g_CFrmConnect->ReadRegByAddr(0x5840cb54))&0xffffff00)|value);

	// luma scale
	value = g_CFrmConnect->ReadRegByAddr(0x5840cb54);
	value = (value&0xfffffff3)|(luma_scale<<2);
	value = (value&0xffffffcf)|(luma_scale<<4);
	g_CFrmConnect->WriteRegByAddr(0x5840cb54,((g_CFrmConnect->ReadRegByAddr(0x5840cb54))&0xffffff00)|value);


	if (bWriteAll)
	{
		colorReg.mode = bEnableLut;
		for(int index=0; index<11; index++)
		{
			colorReg.satIndex = index;
			for(int j=0; j<16; j++)
			{
				for(int k=0; k<32; k++)
				{
					memcpy(&colorReg.m_LutOffset[j][k],&m_colorLutData.lut[src_index].m_LutOffset[j][index][k],sizeof(colorReg.m_LutOffset[j][k]));
				}
			}

			bRet = g_CFrmConnect->m_pfWriteTuningModule(E_ColorLut, BSL_CMD_WRITE_TUNING_MODULE, &colorReg, sizeof(colorReg));
			if (!bRet)
			{
				AfxMessageBox("Write ColorLut Parameter Failed!");
				return;
			}
		}
		AfxMessageBox("Write ColorLut Parameter Successed!");
	}
	if(IsWindow(m_hWnd))
		UpdateData(FALSE);
}

//read xml
void CColorlutDlg::LoadLutFromTVShadow()
{
	if (g_CFrmConnect->m_bTvConnect) 
	{
		INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_ColorLut, BSL_CMD_READ_TUNING_MODULE_XML, &m_colorLutData, sizeof(m_colorLutData));
		if (nRet != sizeof(m_colorLutData))
		{
			AfxMessageBox("Read ColorMatrix XML Failed!");
			return;
		}
		else
		{
			memcpy(m_bySrcIndex,m_colorLutData.input_mapping,MAP_SRC_NUM);
			UpdateData(FALSE);
			InitSourceComboBox();
			AfxMessageBox("Read ColorMatrix XML Successed!");
		}
	}
	else
	{
		AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
		return;
	}
}

void CColorlutDlg::OnBtnLutReset() 
{
	InitLutTablePoint();
	
	if(GetHueBitLevel()==64)
		memset(&lut64bit,0,sizeof(LUT_OFFSET)*64*11*16);
	else
		memset(&m_colorLutData.lut[src_index],0,sizeof(COLOR_LUT));	
	
	UpdateSubPage(m_nCurTab);
	SetLutToTV(1);
}

void CColorlutDlg::OnButtonSetToTv() 
{
	SetLutToTV(1);
}

void CColorlutDlg::OnButtonSetToXml() 
{
	CFileDialog dlg(FALSE, _T("xml"), _T("ColorLut.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("Color Lut Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
	if(IDOK != dlg.DoModal())
	{
		AfxMessageBox(_T("Export ColorLut Parameter Fail!"));
		return;
	}
	xml_document doc;
	//declaration
	xml_node declaration_node = doc.append_child(pugi::node_declaration);
	declaration_node.append_attribute("version") = "1.0";
	declaration_node.append_attribute("encoding") = "UTF-8";
	declaration_node.append_attribute("standalone") = "no";
	//root
	pugi::xml_node root = doc.append_child("root");

	xml_node enhance0 = root.append_child("enhance");
	enhance0.append_attribute("major_version") = m_colorLutData.nMajorVersion;

	xml_node enhance1 = root.append_child("enhance");
	enhance1.append_attribute("version") = GetCurrentTimeByMinite();

	//input_mapping_table
	xml_node input_mapping_table_node = root.append_child("mode");
	input_mapping_table_node.append_attribute("Name")="input_mapping_table";

	xml_node param_node;
	for(int srcidx = 0; srcidx< MAP_SRC_NUM; srcidx++)
	{
		param_node = input_mapping_table_node.append_child("param");
		param_node.append_attribute("Name") = g_szMapSrc[srcidx];
		param_node.append_attribute("DecValue") = m_bySrcIndex[srcidx];
	}

	//lut table
	xml_node tab_node,luma_node,sat_node,offset_node;
	int iHdiff, iSdiff, iYdiff;
	int IsByPassHue = ((CButton*)GetDlgItem(IDC_CHECK_PASS_HUE))->GetCheck();
	int IsByPassLuma = ((CButton*)GetDlgItem(IDC_CHECK_PASS_LUMA))->GetCheck();
	int IsByPassSAT = ((CButton*)GetDlgItem(IDC_CHECK_PASS_SAT))->GetCheck();
	for(int tabidx = 0; tabidx< MAP_SRCINDEX_MAX_NUM; tabidx++)
	{
		tab_node = root.append_child("table");
		tab_node.append_attribute("Name") = tablist[tabidx].c_str();
		for (int z = 0; z < 16; z++)
		{
			luma_node = tab_node.append_child(lumalist[z].c_str());
			for (int y = 0; y < 11; y++)
			{
				sat_node = luma_node.append_child(satlist[y].c_str());
				for (int x = 0; x < 32; x++)
				{
					offset_node = sat_node.append_child("param");
					iHdiff = m_colorLutData.lut[tabidx].m_LutOffset[z][y][x].Hoffset;
					iSdiff = m_colorLutData.lut[tabidx].m_LutOffset[z][y][x].Soffset;
					iYdiff = m_colorLutData.lut[tabidx].m_LutOffset[z][y][x].Yoffset;
					if(IsByPassHue)
						iHdiff = 0;
					if(IsByPassLuma)
						iYdiff = 0;
					if(IsByPassSAT)
						iSdiff = 0;
					//CheckHueBoundary(&iHdiff);
					//CheckSATBoundary(&iSdiff);
					//CheckLumaBoundary(&iYdiff);
					offset_node.append_attribute("hue_value") = iHdiff;
					offset_node.append_attribute("sat_value") = iSdiff;
					offset_node.append_attribute("luma_value") = iYdiff;
				}
			}
		}

	}
	//Save Xml file
	AfxMessageBox(_T("Export ColorLut Parameter Successed!"));
	doc.save_file(dlg.GetPathName());

}

void CColorlutDlg::SetLUT_Hvalue(int index,int H,int S,int Y ,int Value)
{
	if(Value>=15) Value=15;	
	if(Value<-16) Value=-16;

	if(GetHueBitLevel()==64)
		lut64bit[Y][S][H].Hoffset=Value;
	else
		m_colorLutData.lut[index].m_LutOffset[Y][S][H].Hoffset=Value;
	CheckSyncToTV(H,S,Y);

}

void CColorlutDlg::SetLUT_Svalue(int index,int H,int S,int Y ,int Value)
{
	if(Value>=23) Value=23;	
	if(Value<-8) Value=-8;

	if(GetHueBitLevel()==64)
		lut64bit[Y][S][H].Soffset=Value;
	else
		m_colorLutData.lut[index].m_LutOffset[Y][S][H].Soffset=Value;
	CheckSyncToTV(H,S,Y);	
}

void CColorlutDlg::SetLUT_Yvalue(int index,int H,int S,int Y ,int Value)
{
	if(Value>=31) Value=31;	
	if(Value<-32) Value=-32;

	if(GetHueBitLevel()==64)
		lut64bit[Y][S][H].Yoffset=Value;
	else
		m_colorLutData.lut[index].m_LutOffset[Y][S][H].Yoffset=Value;
	CheckSyncToTV(H,S,Y);	
}

void CColorlutDlg::OnBtnApply() 
{
	int i;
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
			for (i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
			{
				if (i == src_index) continue;
				memcpy(&m_colorLutData.lut[i],&m_colorLutData.lut[src_index],sizeof(COLOR_LUT));
			}
		}
		else
		{
			memcpy(&m_colorLutData.lut[nIndex],&m_colorLutData.lut[src_index],sizeof(COLOR_LUT));
		}
	}
}


void CColorlutDlg::UpdateTable(int nSel)
{
	if(nSel==0xff)
	{
		nSel = m_nCurTab;
	}

	if(m_nCurTab != nSel)
	{
		m_pDlgLUT[m_nCurTab]->ShowWindow(SW_HIDE);
		m_pDlgLUT[m_nCurTab]->DestroyWindow();
		
		m_nCurTab = nSel;

		if(g_tooltype==TYPE_BASIC && m_nCurTab==1)
			m_nCurTab = 2;
		CreateSubWindow(m_nCurTab);	
	}
	else
	{
		UpdateSubPage(nSel);
	}
}

void ColorLut_RemoveStepArray()
{
	int i;
	int halfMax = MAXSTEP/2;
	for(i=0;i<halfMax;i++)
	{
		memcpy(&ColorLutStep[i],&ColorLutStep[halfMax+i],sizeof(UserRecord));
		memset(&ColorLutStep[halfMax+i],0,sizeof(UserRecord));
	}
	ColorLut_SetNextStepIndex(halfMax);
	EndIdx =halfMax;
}

void ColorLut_InitStepArray()
{
	int i;
	for(i=0;i<MAXSTEP;i++)
	{
		memset(&ColorLutStep[i],0,sizeof(UserRecord));
	}
	StepIdx=0;
	EndIdx=0;
}

void ColorLut_SetNextStepIndex(int index)
{
	if(index>=MAXSTEP)
	{
		ColorLut_RemoveStepArray();
	}
	else
	{
		StepIdx = index;
	}
}

void CColorlutDlg::SetUserActionStep(int TableIdx)
{
	ColorLutStep[StepIdx].nTable = TableIdx;
	ColorLutStep[StepIdx].IsSmooth  = g_pColorLut->m_bsmoothfilteren;
	ColorLutStep[StepIdx].last = g_pColorLut->m_colorLutData.lut[src_index];
	
	ColorLut_SetNextStepIndex(StepIdx+1);
	EndIdx = StepIdx;

}

void CColorlutDlg::OnBtnUndo() 
{
	if((StepIdx-1)>0)
	{
		ColorLut_SetNextStepIndex(StepIdx-1);
		g_pColorLut->m_colorLutData.lut[src_index]= ColorLutStep[StepIdx-1].last;
		g_pColorLut->m_bsmoothfilteren = ColorLutStep[StepIdx-1].IsSmooth;
		UpdateTable(ColorLutStep[StepIdx].nTable);	
	}	
}

void CColorlutDlg::OnBtnRedo() 
{
	if(StepIdx<EndIdx)
	{
		g_pColorLut->m_colorLutData.lut[src_index]=ColorLutStep[StepIdx].last;
		g_pColorLut->m_bsmoothfilteren = ColorLutStep[StepIdx].IsSmooth;
		UpdateTable(ColorLutStep[StepIdx].nTable);
		ColorLut_SetNextStepIndex(StepIdx+1);
	}	
}

void CColorlutDlg::OnBtnSetPointSmooth()
{
	int nSelect,nItem;
	nSelect=((CComboBox*)GetDlgItem(IDC_COMBO_SMOOTH))->GetCurSel();
	nItem = ((CComboBox*)GetDlgItem(IDC_COMBO_SMOOTH_ITEM))->GetCurSel();

	if(nSelect!=SMOOTH_NONE)
	{
		SetAllPointSmooth(nItem,nSelect);
		SetUserActionStep(m_nCurTab);
		((CComboBox*)GetDlgItem(IDC_COMBO_SMOOTH))->SetCurSel(SMOOTH_NONE);
		((CComboBox*)GetDlgItem(IDC_COMBO_SMOOTH_ITEM))->SetCurSel(SMOOTH_ALL);
	}
}

//------------------------------------------------------------------------------------

int ColorLut_GetFilterMovePos(int index_YSH,int Pos)
{
	int ret = Pos; 
	if(Pos<0)
	{
		if(index_YSH==0)
			ret = ret+32;
		else if(index_YSH==1)
			ret = ret+11;
		else if(index_YSH==2)
			ret = ret+16;
	}
	return ret;
}

void CColorlutDlg::ColorLut_GetFilterValue(int FilterType,int index_YSH,int Y,int S,int H,int *CenterValue,int *LeftValue,int *RightValue)
{
	int nCount=0;

	nCount = GetYSHRange(index_YSH);
	*CenterValue = GetFilterValue(FilterType,Y,S,H);
	
	for(int i=0;i<4;i++)
	{
		if(index_YSH==0) //HPos
		{	
			RightValue[i]=GetFilterValue(FilterType,Y,S,(H+i+1)%nCount);  //H+1
			
			if((H-i-1)<0)
				LeftValue[i] =GetFilterValue(FilterType,Y,S,H-i-1+nCount);
			else
				LeftValue[i] =GetFilterValue(FilterType,Y,S,H-i-1);
		}
		else if(index_YSH==1) //SPos
		{						
			RightValue[i]=GetFilterValue(FilterType,Y,(S+i+1)%nCount,H);  //S+1
			
			if((S-i-1)<0)
				LeftValue[i] =GetFilterValue(FilterType,Y,S-i-1+nCount,H);
			else
				LeftValue[i] =GetFilterValue(FilterType,Y,S-i-1,H);
		}
		else if(index_YSH==2) //YPos
		{						
			RightValue[i]=GetFilterValue(FilterType,(Y+i+1)%nCount,S,H);  //Y+1
			
			if((Y-i-1)<0)
				LeftValue[i] =GetFilterValue(FilterType,Y-i-1+nCount,S,H);
			else
				LeftValue[i] =GetFilterValue(FilterType,Y-i-1,S,H);
		}
	}
}

void CColorlutDlg::ColorLut_SetFilterOffsetValue(int FilterType,int Y,int S,int H,int SetValue)
{	
	if(FilterType==SMOOTH_HUE) //HFilter
	{
		if(GetHueBitLevel()==64)
			lut64bit[Y][S][H].Hoffset=SetValue;
		else
			g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[Y][S][H].Hoffset=SetValue;
	}
	else if(FilterType==SMOOTH_SAT) //SFilter
	{
		if(GetHueBitLevel()==64)
			lut64bit[Y][S][H].Soffset=SetValue;
		else
		g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[Y][S][H].Soffset=SetValue;
	}
	else if(FilterType==SMOOTH_LUMA) // YFilter
	{
		if(GetHueBitLevel()==64)
			lut64bit[Y][S][H].Yoffset=SetValue;
		else
		g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[Y][S][H].Yoffset=SetValue;
	}
}

void CColorlutDlg::ColorLut_SetValue(int FilterType,int Y,int S,int H,int SetValue)
{
	ColorLut_SetFilterOffsetValue(FilterType,Y,S,H,SetValue);
	CheckSyncToTV(H,S,Y);
}

void CColorlutDlg::SetLUT_Smooth_Filter(int FilterType,int index_YSH,int Y,int S,int H)
{
	int Center;
	int Left[4],Right[4];
	int i;
	int movePos,SetValue;
  //	-------------------------------------------------------------------------------------------------
	ColorLut_GetFilterValue(FilterType,index_YSH,Y,S,H,&Center,Left,Right);
	
	for(i=0;i<2;i++)
	{
		if(index_YSH==0) // H+1
		{
			SetValue = CountSmoothValue(Center,Right,i,STYLE_PRO);
			ColorLut_SetValue(FilterType,Y,S,(H+i+1)%32,SetValue);
			
			movePos = ColorLut_GetFilterMovePos(index_YSH,H-i-1);
			SetValue = CountSmoothValue(Center,Left,i,STYLE_PRO);
			ColorLut_SetValue(FilterType,Y,S,movePos,SetValue);
		}	
		else if(index_YSH==1) //S+1
		{
			SetValue = CountSmoothValue(Center,Right,i,STYLE_PRO);
			ColorLut_SetValue(FilterType,Y,(S+i+1)%11,H,SetValue);

			movePos = ColorLut_GetFilterMovePos(index_YSH,S-i-1);
			SetValue = CountSmoothValue(Center,Left,i,STYLE_PRO);
			ColorLut_SetValue(FilterType,Y,movePos,H,SetValue);
		}
		else if(index_YSH==2) 	//Y+1
		{
			SetValue = CountSmoothValue(Center,Right,i,STYLE_PRO);
			ColorLut_SetValue(FilterType,(Y+i+1)%16,S,H,SetValue);

			movePos = ColorLut_GetFilterMovePos(index_YSH,Y-i-1);
			SetValue = CountSmoothValue(Center,Left,i,STYLE_PRO);
			ColorLut_SetValue(FilterType,movePos,S,H,SetValue);
		}
	}
} 

//--------------------------------------------------------------------------------------------------------------------

void CColorlutDlg::OnBtnGetFromTv() 
{
	if (!g_CFrmConnect->m_bTvConnect) 
	{
		AfxMessageBox("Please Connect TV first!!", MB_ICONERROR); 
		return;
	}
	m_bLUTen = g_CFrmConnect->ReadRegByAddr(0x5840ca00)&0x1;
	((CButton*)GetDlgItem(IDC_CHK_LUT_EN))->SetCheck(m_bLUTen);
	m_HueScale = g_CFrmConnect->ReadRegByAddr(0x5840cb54)&0x1;
	((CComboBox*)GetDlgItem(IDC_COMBO_HUEDIFF))->SetCurSel(m_HueScale);
	GetLutFromTV();
	UpdateSubPage(m_nCurTab);
}

void CColorlutDlg::InitSourceComboBox()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_LUT_SrcSel);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_LUT_SRC_INDEX);

	InitialComboMapSrcIndex(pComboSrcIndex, m_bySrcIndex, FALSE);
	pComboSrcIndex->SetCurSel(src_index);
	InitialComboMapSrc(pCombo, m_bySrcIndex, TRUE);
	pCombo->SetCurSel(m_nColLutSrcSel);
	SetDlgItemInt(IDC_EDIT_LUT_index, m_bySrcIndex[m_nColLutSrcSel]);

	((CComboBox*)GetDlgItem(IDC_COMBO_HUEDIFF))->SetCurSel(m_HueScale);
}

void CColorlutDlg::InitSmoothComboBox()
{
	CComboBox* pComboSmoothSel = (CComboBox*)GetDlgItem(IDC_COMBO_SMOOTH);
	CComboBox* pComboSmoothItem = (CComboBox*)GetDlgItem(IDC_COMBO_SMOOTH_ITEM);
	pComboSmoothSel->ResetContent();
	pComboSmoothSel->InsertString(SMOOTH_NONE,"None");
	pComboSmoothSel->InsertString(SMOOTH_S,"Small");
	pComboSmoothSel->InsertString(SMOOTH_M,"Medium");
	pComboSmoothSel->InsertString(SMOOTH_L,"Large");
	pComboSmoothSel->SetCurSel(SMOOTH_NONE);

	pComboSmoothItem->ResetContent();
	pComboSmoothItem->InsertString(SMOOTH_ALL,"ALL");
	pComboSmoothItem->InsertString(SMOOTH_HUE,"HUE");
	pComboSmoothItem->InsertString(SMOOTH_LUMA,"LUMA");
	pComboSmoothItem->InsertString(SMOOTH_SAT,"SAT");
	pComboSmoothItem->SetCurSel(SMOOTH_ALL);
}

void CColorlutDlg::SetLutEnCheckBox(BOOL bEnable)
{
	m_bLUTen=bEnable;
	((CButton*)GetDlgItem(IDC_CHK_LUT_EN))->SetCheck(m_bLUTen);
}

void CColorlutDlg::InitLutTablePoint()
{
	int st_sLevel[11];
	int i;
	int nValue=0;

	if(g_tooltype==TYPE_FPGA && SatBitType==1)
	{
		for(i=0;i<11;i++)
		{
			if(nValue<256)
				nValue = nValue+32;
			else
				nValue = nValue+64;
			
			st_sLevel[i]=nValue;
		}
	}
	else
	{
		for(i=0;i<11;i++)
		{
			nValue = nValue+64;
			st_sLevel[i]=nValue;
		}
	}

	for(int PicIdx=LUTPIC1;PicIdx<LUTPIC_TOTAL;PicIdx++)
	{
		for(i=0;i<32;i++)
		{
			ptHue[PicIdx][i].x=st_hLevel[i]*4;
			ptHue[PicIdx][i].y=0;

			ptLuma[PicIdx][i].x=st_hLevel[i]*4;
			ptLuma[PicIdx][i].y=0;

			ptSat[PicIdx][i].x=st_hLevel[i]*4;
			ptSat[PicIdx][i].y=0;
		}
		#ifdef extend_lut
		for(i=0;i<16;i++)
		{
			pt_LH_Hue[PicIdx][i].x=st_vLevel[i]*4;
			pt_LH_Hue[PicIdx][i].y=0;

			pt_LL_Luma[PicIdx][i].x=st_vLevel[i]*4;
			pt_LL_Luma[PicIdx][i].y=0;

			pt_LS_Sat[PicIdx][i].x=st_vLevel[i]*4;
			pt_LS_Sat[PicIdx][i].y=0;	
		}
		for(i=0;i<11;i++)
		{
			pt_SH_Hue[PicIdx][i].x=st_sLevel[i]*2;
			pt_SH_Hue[PicIdx][i].y=0;

			pt_SL_Luma[PicIdx][i].x=st_sLevel[i]*2;
			pt_SL_Luma[PicIdx][i].y=0;

			pt_SS_Sat[PicIdx][i].x=st_sLevel[i]*2;
			pt_SS_Sat[PicIdx][i].y=0;
		}
		#endif
	}
}

void CColorlutDlg::SetLayerValue(int DlgType,int s_layer1,int s_layer2,int d_layer1,int d_layer2)
{
	int LutRange= GetLutRange(DlgType);
	
	if((s_layer1!=d_layer1)||(s_layer2!=d_layer2))
	{
		for(int i=0;i<LutRange;i++)
		{
			if(DlgType==LUT_HUE)
			{
				m_colorLutData.lut[src_index].m_LutOffset[d_layer1][d_layer2][i].Hoffset=m_colorLutData.lut[src_index].m_LutOffset[s_layer1][s_layer2][i].Hoffset;
				CheckSyncToTV(i,d_layer2,d_layer1);
			}
			else if(DlgType==LUT_LUMA)
			{
				m_colorLutData.lut[src_index].m_LutOffset[d_layer1][d_layer2][i].Yoffset=m_colorLutData.lut[src_index].m_LutOffset[s_layer1][s_layer2][i].Yoffset;
				CheckSyncToTV(i,d_layer2,d_layer1);
			}
			else if(DlgType==LUT_SAT)
			{
				m_colorLutData.lut[src_index].m_LutOffset[d_layer1][d_layer2][i].Soffset=m_colorLutData.lut[src_index].m_LutOffset[s_layer1][s_layer2][i].Soffset;
				CheckSyncToTV(i,d_layer2,d_layer1);
			}
			else if(DlgType==LUT_LUMA_HUE)
			{
				m_colorLutData.lut[src_index].m_LutOffset[i][d_layer1][d_layer2].Hoffset=m_colorLutData.lut[src_index].m_LutOffset[i][s_layer1][s_layer2].Hoffset;
				CheckSyncToTV(d_layer2,d_layer1,i);
			}
			else if(DlgType==LUT_LUMA_LUMA)
			{
				m_colorLutData.lut[src_index].m_LutOffset[i][d_layer1][d_layer2].Yoffset=m_colorLutData.lut[src_index].m_LutOffset[i][s_layer1][s_layer2].Yoffset;
				CheckSyncToTV(d_layer2,d_layer1,i);
			}
			else if(DlgType==LUT_LUMA_SAT)
			{
				m_colorLutData.lut[src_index].m_LutOffset[i][d_layer1][d_layer2].Soffset=m_colorLutData.lut[src_index].m_LutOffset[i][s_layer1][s_layer2].Soffset;
				CheckSyncToTV(d_layer2,d_layer1,i);
			}
			else if(DlgType==LUT_SAT_HUE)
			{
				m_colorLutData.lut[src_index].m_LutOffset[d_layer1][i][d_layer2].Hoffset=m_colorLutData.lut[src_index].m_LutOffset[s_layer1][i][s_layer2].Hoffset;
				CheckSyncToTV(d_layer2,i,d_layer1);
			}
			else if(DlgType==LUT_SAT_LUMA)
			{
				m_colorLutData.lut[src_index].m_LutOffset[d_layer1][i][d_layer2].Yoffset=m_colorLutData.lut[src_index].m_LutOffset[s_layer1][i][s_layer2].Yoffset;
				CheckSyncToTV(d_layer2,i,d_layer1);
			}
			else
			{
				m_colorLutData.lut[src_index].m_LutOffset[d_layer1][i][d_layer2].Soffset=m_colorLutData.lut[src_index].m_LutOffset[s_layer1][i][s_layer2].Soffset;
				CheckSyncToTV(d_layer2,i,d_layer1);
			}
		}
	}
}

void CColorlutDlg::UpdateSubPage(int nTab)
{
	SetTableLayerValue();
	if(m_LutStyle==0)
	{
		g_pLutSimple->SetReferPosValueFromTable(GetSatIndex());
		g_pLutSimple->Draw();
	}
	else
	{
		switch(nTab)
		{
			case LUT_HUE:
					g_pLUTHUE->UpdateColor(GetDlgItemInt(IDC_LUT_GETCOLOR_Y),GetDlgItemInt(IDC_LUT_GETCOLOR_Sat));
					g_pLUTHUE->Draw();
					break;
			case LUT_LUMA:
					g_pLUTLUMA->UpdateColor(GetDlgItemInt(IDC_LUT_GETCOLOR_Y),GetDlgItemInt(IDC_LUT_GETCOLOR_Sat));
					g_pLUTLUMA->Draw();
					break;
			case LUT_SAT:
					g_pLUTSAT->UpdateColor(GetDlgItemInt(IDC_LUT_GETCOLOR_Y),GetDlgItemInt(IDC_LUT_GETCOLOR_Sat));
					g_pLUTSAT->Draw();
					break;
			#ifdef extend_lut
			case LUT_LUMA_HUE:
					g_pLUTLUMA_HUE->UpdateColor(m_nGetColorHue,GetDlgItemInt(IDC_LUT_GETCOLOR_Sat));
					g_pLUTLUMA_HUE->Draw();
					break;
			case LUT_LUMA_LUMA:
					g_pLUTLUMA_LUMA->UpdateColor(m_nGetColorHue,GetDlgItemInt(IDC_LUT_GETCOLOR_Sat));
					g_pLUTLUMA_LUMA->Draw();
					break;
			case LUT_LUMA_SAT:
					g_pLUTLUMA_SAT->UpdateColor(m_nGetColorHue,GetDlgItemInt(IDC_LUT_GETCOLOR_Sat));
					g_pLUTLUMA_SAT->Draw();
					break;
			case LUT_SAT_HUE:
					g_pLUTSAT_HUE->UpdateColor(GetDlgItemInt(IDC_LUT_GETCOLOR_Y),m_nGetColorHue);
					g_pLUTSAT_HUE->Draw();
					break;	
			case LUT_SAT_LUMA:
					g_pLUTSAT_LUMA->UpdateColor(GetDlgItemInt(IDC_LUT_GETCOLOR_Y),m_nGetColorHue);
					g_pLUTSAT_LUMA->Draw();
					break;
			case LUT_SAT_SAT:
					g_pLUTSAT_SAT->UpdateColor(GetDlgItemInt(IDC_LUT_GETCOLOR_Y),m_nGetColorHue);
					g_pLUTSAT_SAT->Draw();
					break;
			#endif
		}
	}
} 

void CColorlutDlg::SetLutTabDialogName()
{
	m_LUT.DeleteAllItems();
	if(m_LutStyle==0)
	{
		char szDlgName[3][32] = { "Hue", "Luma", "Saturation"};	
		for (int i = 0; i < 3; i++)
		{
			if(g_tooltype==TYPE_BASIC && i==1)
				continue;
			m_LUT.InsertItem(i, szDlgName[i]);
		}
	}
	else
	{
		char szDlgName[9][32] = { "HUE-HUE", "HUE-Luma", "HUE-Saturation","LUMA-HUE","LUMA-LUMA","LUMA-SAT","SAT-HUE","SAT-LUMA","SAT-SAT"};
		for (int i = 0; i < 9; i++)
			m_LUT.InsertItem(i, szDlgName[i]);
	}
}

void CColorlutDlg::InitLutTabDialogData()
{
	if(m_pDlgLUT[m_nCurTab]->m_hWnd)
	{
		m_pDlgLUT[m_nCurTab]->ShowWindow(SW_HIDE);
		m_pDlgLUT[m_nCurTab]->DestroyWindow();
	}

	if(m_LutStyle==0)
	{
		m_pDlgLUT[0] = new CColorLUTSimple;
		m_pDlgLUT[1] = new CColorLUTSimple;
		m_pDlgLUT[2] = new CColorLUTSimple;
	}
	else
	{
		m_pDlgLUT[0] = new LUTHUE;
		m_pDlgLUT[1] = new LUTLUMA;
		m_pDlgLUT[2] = new LUTSAT;
	}
	m_nCurTab = 0;
	m_LUT.SetCurSel(m_nCurTab);
	CreateSubWindow(0);
}

void CColorlutDlg::SetLutStyle(int StyleID)
{
	if(StyleID==IDC_SIMPLE_LUT)
	{
		((CButton*)GetDlgItem(IDC_SIMPLE_LUT))->SetCheck(1);
		m_LutStyle=0;
	}
	else
	{
		((CButton*)GetDlgItem(IDC_PROFESSION_LUT))->SetCheck(1);
		m_LutStyle=1;
	}
	ColorLut_InitStepArray();
	SetLutTabDialogName();
	InitLutTabDialogData();
}

void CColorlutDlg::InitRangeComboBox()
{
	CComboBox* ComboBoxMin = (CComboBox*)GetDlgItem(IDC_COMBO_HUE_MIN);
	CComboBox* ComboBoxMax = (CComboBox*)GetDlgItem(IDC_COMBO_HUEMAX);
	CString str;
	int i;
	ComboBoxMin->ResetContent();
	ComboBoxMax->ResetContent();
	for(i=0;i<32;i++)
	{
		str.Format("%d",i);
		ComboBoxMin->InsertString(i,str);
		ComboBoxMax->InsertString(i,str);
	}

	ComboBoxMin->SetCurSel(0);
	ComboBoxMax->SetCurSel(31);
	ComboBoxMin->ShowWindow(SW_HIDE);
	ComboBoxMax->ShowWindow(SW_HIDE);

	ComboBoxMin = (CComboBox*)GetDlgItem(IDC_COMBO_LUMA_MIN);
	ComboBoxMax = (CComboBox*)GetDlgItem(IDC_COMBO_LUMA_MAX);
	ComboBoxMin->ResetContent();
	ComboBoxMax->ResetContent();
	for(i=0;i<15;i++)
	{
		str.Format("%d",i+1);
		ComboBoxMin->InsertString(i,str);
		ComboBoxMax->InsertString(i,str);
	}
	ComboBoxMin->SetCurSel(0);
	ComboBoxMax->SetCurSel(14);
	ComboBoxMin->ShowWindow(SW_HIDE);
	ComboBoxMax->ShowWindow(SW_HIDE);
	ComboBoxMin = (CComboBox*)GetDlgItem(IDC_COMBO_SAT_MIN);
	ComboBoxMax = (CComboBox*)GetDlgItem(IDC_COMBO_SATMAX);
	ComboBoxMin->ResetContent();
	ComboBoxMax->ResetContent();
	for(i=0;i<11;i++)
	{
		str.Format("%d",i);
		ComboBoxMin->InsertString(i,str);
		ComboBoxMax->InsertString(i,str);
	}
	ComboBoxMin->SetCurSel(0);
	ComboBoxMax->SetCurSel(10);
	ComboBoxMin->ShowWindow(SW_HIDE);
	ComboBoxMax->ShowWindow(SW_HIDE);

	(CButton *)GetDlgItem(IDC_BTN_RANGESET)->ShowWindow(SW_HIDE);
}

void CColorlutDlg::InitHueDiffComboBox()
{
	CComboBox* ComboBoxHueDiff = (CComboBox*)GetDlgItem(IDC_COMBO_HUEDIFF);
	CString str;
	ComboBoxHueDiff->InsertString(0,"Hue Diff");
	ComboBoxHueDiff->InsertString(1, "Hue Diff*1.5");
	ComboBoxHueDiff->InsertString(2,"Hue Diff*2");
	ComboBoxHueDiff->InsertString(3, "Hue Diff*2.5");
	//ComboBoxHueDiff->InsertString(2,"Hue Diff*4");
	//ComboBoxHueDiff->InsertString(3,"Hue Diff*8");
	TRACE("InitHueDiffComboBox m_HueScale=%d",m_HueScale);
	ComboBoxHueDiff->SetCurSel(m_HueScale);
}

int GetHwAddr(int HValue,int SValue,int YValue,int AddrOffset,int type)
{
	int Addr=0;
	//TRACE("H=%d S=%d Y=%d",HValue,SValue,YValue);
	if(type==1)
	{
		Addr = HValue + (SValue<<4) + (96*YValue);
		if(Addr>767)
			Addr = 767;
	}
	else if(type==2)
	{
		Addr = HValue + (SValue<<4) + (80*YValue);
		if(Addr>639)
			Addr = 639;
	}

	Addr = (AddrOffset << 10) | Addr;
	//TRACE("%d",Addr);
	return Addr;
}

int Get64HwAddr(int HValue,int SValue,int YValue,int AddrOffset,int type)
{
	int Addr=0;
	if(type==1)
	{
		Addr = HValue + (SValue<<5) + (192*YValue);
		if(Addr>1535)
			Addr = 1535;
	}
	else if(type==2)
	{
		Addr = HValue + (SValue<<5) + (160*YValue);
		if(Addr>1279)
			Addr = 1279;
	}
	//TRACE("H=%d S=%d Y=%d %d",HValue,SValue,YValue,Addr);
	Addr = (AddrOffset << 11) | Addr;

	//TRACE("%d",Addr);
	return Addr;
}

void Get64HueMapValue(int Index,int *index_hue_e,int *index_hue_o,int *hue_e)
{
	*hue_e = (Index%2 ==0) ?1 :0;
	
	if(Index>=63)
		*index_hue_e=0;
	else if(*hue_e==0)
		*index_hue_e = (Index+1)/2;
	else
		*index_hue_e = Index/2;

	if(Index>=64)
		*index_hue_o=31;
	else
		*index_hue_o= Index/2;
}

void GetHueMapValue(int Index,int *index_hue_e,int *index_hue_o,int *hue_e)
{
	int HueValue;
	int index_hue;
	int BaseHueValue=45;

	if(Index>31)
		Index=Index-32;

	HueValue = Index*BaseHueValue;
	
	index_hue=(HueValue*91+32)/4096;

	*hue_e = (index_hue%2 ==0) ?1 :0;
	
	if(index_hue>=31)
		*index_hue_e=0;
	else if(*hue_e==0)
		*index_hue_e = (index_hue+1)/2;
	else
		*index_hue_e = index_hue/2;

	if(index_hue>=32)
		*index_hue_o=15;
	else
		*index_hue_o= index_hue/2;
	
	//TRACE("hue %d %d %d",*index_hue_e,*index_hue_o,*hue_e);
}

void GetLumaMapValue(int Index,int *index_luma_e,int *index_luma_o,int *luma_e)
{	
	int LumaValue;
	int index_luma;
	int BaseLumaValue=64;

	LumaValue = (Index+1)*BaseLumaValue;

	//if(LumaValue>1023)
		//LumaValue=1023;
	
	index_luma = LumaValue/64;

	*luma_e = (index_luma%2 ==0) ?1 :0;

	if(*luma_e==0)
		*index_luma_e = (index_luma+1)/2 - 1;
	else
		*index_luma_e = index_luma/2 - 1;

	*index_luma_o = index_luma/2;

	//TRACE("luma %d %d %d",*index_luma_e,*index_luma_o,*luma_e);

}

void GetSatMapValue(int Index,int *index_sat_e,int *index_sat_o,int *sat_e)
{
	int SatValue;
	int index_sat;
	int BaseSatValue=64;
	
	SatValue = Index*BaseSatValue+64;   //64~704
	
	index_sat = (SatValue-64)/64;

	*sat_e = (index_sat%2==1) ?1 :0;

	*index_sat_e = 	index_sat/2;

	if(*sat_e==1)
		*index_sat_o=(index_sat+1)/2;
	else
		*index_sat_o= index_sat/2;


	if (*index_sat_e>4)
		*index_sat_e = 4;

	if (*index_sat_o>5)
		*index_sat_o = 5;

	//TRACE("sat %d %d %d",*index_sat_e,*index_sat_o,*sat_e);	
}

int CColorlutDlg::GetLutHw64Address(int HueIndex,int SatIndex,int LumaIndex)
{
	int dwAddr=0;

	int hw_hue_e;
	int hw_hue_o;
	int hue_e;

	int hw_luma_e;
	int hw_luma_o;
	int luma_e;

	int hw_sat_e;
	int hw_sat_o;
	int sat_e;

	Get64HueMapValue(HueIndex,&hw_hue_e,&hw_hue_o,&hue_e);
	GetLumaMapValue(LumaIndex,&hw_luma_e,&hw_luma_o,&luma_e);
	GetSatMapValue(SatIndex,&hw_sat_e,&hw_sat_o,&sat_e);
	
	if ((hue_e==1)&& (sat_e==1) &&( luma_e==1))
	   dwAddr = Get64HwAddr(hw_hue_e,hw_sat_e,hw_luma_e,0,2);
	else if ((hue_e==1)&& (sat_e==1) &&(luma_e==0))
	   dwAddr = Get64HwAddr(hw_hue_e,hw_sat_e,hw_luma_o,1,2);
	else if ((hue_e==1)&& (sat_e==0) &&(luma_e==1))
	   dwAddr = Get64HwAddr(hw_hue_e,hw_sat_o,hw_luma_e,2,1);
	else if ((hue_e==1)&& (sat_e==0) &&(luma_e==0))
	   dwAddr = Get64HwAddr(hw_hue_e,hw_sat_o,hw_luma_o,3,1);
	else if ((hue_e==0)&& (sat_e==1) &&(luma_e==1))
	   dwAddr = Get64HwAddr(hw_hue_o,hw_sat_e,hw_luma_e,4,2);
	else if ((hue_e==0)&& (sat_e==1) &&(luma_e==0))
	   dwAddr = Get64HwAddr(hw_hue_o,hw_sat_e,hw_luma_o,5,2);
	else if ((hue_e==0)&& (sat_e==0) &&(luma_e==1))
	   dwAddr = Get64HwAddr(hw_hue_o,hw_sat_o,hw_luma_e,6,1);
	else if ((hue_e==0)&& (sat_e==0) &&(luma_e==0))
	   dwAddr = Get64HwAddr(hw_hue_o,hw_sat_o,hw_luma_o,7,1);

	return dwAddr;


}

int CColorlutDlg::GetLutHwAddress(int HueIndex,int SatIndex,int LumaIndex)
{
	int dwAddr=0;

	int hw_hue_e;
	int hw_hue_o;
	int hue_e;

	int hw_luma_e;
	int hw_luma_o;
	int luma_e;

	int hw_sat_e;
	int hw_sat_o;
	int sat_e;

	GetHueMapValue(HueIndex,&hw_hue_e,&hw_hue_o,&hue_e);
	GetLumaMapValue(LumaIndex,&hw_luma_e,&hw_luma_o,&luma_e);
	GetSatMapValue(SatIndex,&hw_sat_e,&hw_sat_o,&sat_e);
	
	if ((hue_e==1)&& (sat_e==1) &&( luma_e==1))
	   dwAddr = GetHwAddr(hw_hue_e,hw_sat_e,hw_luma_e,0,2);
	else if ((hue_e==1)&& (sat_e==1) &&(luma_e==0))
	   dwAddr = GetHwAddr(hw_hue_e,hw_sat_e,hw_luma_o,1,2);
	else if ((hue_e==1)&& (sat_e==0) &&(luma_e==1))
	   dwAddr = GetHwAddr(hw_hue_e,hw_sat_o,hw_luma_e,2,1);
	else if ((hue_e==1)&& (sat_e==0) &&(luma_e==0))
	   dwAddr = GetHwAddr(hw_hue_e,hw_sat_o,hw_luma_o,3,1);
	else if ((hue_e==0)&& (sat_e==1) &&(luma_e==1))
	   dwAddr = GetHwAddr(hw_hue_o,hw_sat_e,hw_luma_e,4,2);
	else if ((hue_e==0)&& (sat_e==1) &&(luma_e==0))
	   dwAddr = GetHwAddr(hw_hue_o,hw_sat_e,hw_luma_o,5,2);
	else if ((hue_e==0)&& (sat_e==0) &&(luma_e==1))
	   dwAddr = GetHwAddr(hw_hue_o,hw_sat_o,hw_luma_e,6,1);
	else if ((hue_e==0)&& (sat_e==0) &&(luma_e==0))
	   dwAddr = GetHwAddr(hw_hue_o,hw_sat_o,hw_luma_o,7,1);

	return dwAddr;


}
void CColorlutDlg::CheckRegionSet(DWORD *dwOffset)
{
	int HueMin=((CComboBox*)GetDlgItem(IDC_COMBO_HUE_MIN))->GetCurSel();
	int HueMax=((CComboBox*)GetDlgItem(IDC_COMBO_HUEMAX))->GetCurSel();
	int LumaMin=((CComboBox*)GetDlgItem(IDC_COMBO_LUMA_MIN))->GetCurSel();  //It need from 1,because range is from 64.
	int LumaMax=((CComboBox*)GetDlgItem(IDC_COMBO_LUMA_MAX))->GetCurSel();
	int SatMin=((CComboBox*)GetDlgItem(IDC_COMBO_SAT_MIN))->GetCurSel();
	int SatMax=((CComboBox*)GetDlgItem(IDC_COMBO_SATMAX))->GetCurSel();
	int dwAddr;

	if(g_CFrmConnect->m_bTvConnect)
	{
		g_CFrmConnect->WriteByteByAddr(0x5840cb50,0x3);
	}

	if(HueMin>HueMax)
	{
		HueMax=HueMax+32;
	}

	for(int HueIndex=HueMin;HueIndex<=HueMax;HueIndex++)
	{
		for(int LumaIndex=LumaMin;LumaIndex<=LumaMax;LumaIndex++)
		{
			for(int SatIndex=SatMin;SatIndex<=SatMax;SatIndex++)
			{
				dwAddr = GetLutHwAddress(HueIndex,SatIndex,LumaIndex);
				dwOffset[dwAddr]=0x8020;
			}
		}
	}
	m_BtnRegion=FALSE;

}
void CColorlutDlg::OnBtnRangeSet() 
{	
	m_BtnRegion=TRUE;
	SetLutToTV(1);
	
}

void CColorlutDlg::OnSelchangeComboHuediff() 
{
	INT SetValue;
	m_HueScale=((CComboBox*)GetDlgItem(IDC_COMBO_HUEDIFF))->GetCurSel();
	if(g_CFrmConnect->m_bTvConnect)
	{
		SetValue = ((g_CFrmConnect->ReadRegByAddr(0x5840cb54)&0xfffffffc)|m_HueScale);
		g_CFrmConnect->WriteRegByAddr(0x5840cb54,SetValue);
		SetLutToTV(1);
	}
}
