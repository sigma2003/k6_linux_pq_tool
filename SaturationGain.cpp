/*
*SPDX-FileContributor:  CSaturationGainDlg implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "SaturationGain.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// SaturationGain dialog

CSaturationGainDlg *gSaturationGain;
extern CFrmConnect *g_CFrmConnect;

CSaturationGainDlg::CSaturationGainDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSaturationGainDlg::IDD, pParent)
{

	gSaturationGain = (CSaturationGainDlg *)this;
	int i,j;
	m_nPtSel=0;
	cX0=-50;
	cY0=-25;
	cX1=1080;
	cY1=285;
	m_bMouseDown=FALSE;
	for(i=0;i<17;i++)
	{	 
		sat_gain[i]=0;
	}
	InitialMapSrcIndex(m_saturationGainData.input_mapping);
	m_nSatGainSrcSel = MAP_SRC_DTV_SD;
	m_nSatGainSrcIdxSel = m_saturationGainData.input_mapping[m_nSatGainSrcSel];

	InitUIMapping();
	//{{AFX_DATA_INIT(SATURATIONGAIN)
	m_bSyncWithTV = FALSE;
	//}}AFX_DATA_INIT

	for (i = 0; i < MAP_SRCINDEX_MAX_NUM_EIGHT; i++)
	{
		m_saturationGainData.satGainData[i].bDpySatEn = 0;
		m_saturationGainData.satGainData[i].bDpySatOpt= 0;
		m_saturationGainData.satGainData[i].nDpySatAll= 64;
		m_saturationGainData.satGainData[i].nDpyHue= 0;
		
		m_saturationGainData.satGainData[i].sat_gain_0=64;
		m_saturationGainData.satGainData[i].sat_gain_1=64;
		m_saturationGainData.satGainData[i].sat_gain_2=64;
		m_saturationGainData.satGainData[i].sat_gain_3=64;
		m_saturationGainData.satGainData[i].sat_gain_4=64;
		m_saturationGainData.satGainData[i].sat_gain_5=64;
		m_saturationGainData.satGainData[i].sat_gain_6=64;
		m_saturationGainData.satGainData[i].sat_gain_7=64;
		m_saturationGainData.satGainData[i].sat_gain_8=64;
		m_saturationGainData.satGainData[i].sat_gain_9=64;
		m_saturationGainData.satGainData[i].sat_gain_10=64;
		m_saturationGainData.satGainData[i].sat_gain_11=64;
		m_saturationGainData.satGainData[i].sat_gain_12=64;
		m_saturationGainData.satGainData[i].sat_gain_13=64;
		m_saturationGainData.satGainData[i].sat_gain_14=64;
		m_saturationGainData.satGainData[i].sat_gain_15=64;
		m_saturationGainData.satGainData[i].sat_gain_16=64;
	}
	
}

void CSaturationGainDlg::InitUIMapping()
{
	SatMap[0].EditID = IDC_EDIT_dpy_sat_g0;
	SatMap[1].EditID = IDC_EDIT_dpy_sat_g1;
	SatMap[2].EditID = IDC_EDIT_dpy_sat_g2;
	SatMap[3].EditID = IDC_EDIT_dpy_sat_g3;
	SatMap[4].EditID = IDC_EDIT_dpy_sat_g4;
	SatMap[5].EditID = IDC_EDIT_dpy_sat_g5;
	SatMap[6].EditID = IDC_EDIT_dpy_sat_g6;
	SatMap[7].EditID = IDC_EDIT_dpy_sat_g7;
	SatMap[8].EditID = IDC_EDIT_dpy_sat_g8;
	SatMap[9].EditID = IDC_EDIT_dpy_sat_g9;
	SatMap[10].EditID = IDC_EDIT_dpy_sat_g10;
	SatMap[11].EditID = IDC_EDIT_dpy_sat_g11;
	SatMap[12].EditID = IDC_EDIT_dpy_sat_g12;
	SatMap[13].EditID = IDC_EDIT_dpy_sat_g13;
	SatMap[14].EditID = IDC_EDIT_dpy_sat_g14;
	SatMap[15].EditID = IDC_EDIT_dpy_sat_g15;
	SatMap[16].EditID = IDC_EDIT_dpy_sat_g16;

	SatMap[0].ScrollID = IDC_SCB_dpy_sat_g0;
	SatMap[1].ScrollID = IDC_SCB_dpy_sat_g1;
	SatMap[2].ScrollID = IDC_SCB_dpy_sat_g2;
	SatMap[3].ScrollID = IDC_SCB_dpy_sat_g3;
	SatMap[4].ScrollID = IDC_SCB_dpy_sat_g4;
	SatMap[5].ScrollID = IDC_SCB_dpy_sat_g5;
	SatMap[6].ScrollID = IDC_SCB_dpy_sat_g6;
	SatMap[7].ScrollID = IDC_SCB_dpy_sat_g7;
	SatMap[8].ScrollID = IDC_SCB_dpy_sat_g8;
	SatMap[9].ScrollID = IDC_SCB_dpy_sat_g9;
	SatMap[10].ScrollID = IDC_SCB_dpy_sat_g10;
	SatMap[11].ScrollID = IDC_SCB_dpy_sat_g11;
	SatMap[12].ScrollID = IDC_SCB_dpy_sat_g12;
	SatMap[13].ScrollID = IDC_SCB_dpy_sat_g13;
	SatMap[14].ScrollID = IDC_SCB_dpy_sat_g14;
	SatMap[15].ScrollID = IDC_SCB_dpy_sat_g15;
	SatMap[16].ScrollID = IDC_SCB_dpy_sat_g16;
}

void CSaturationGainDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(SATURATIONGAIN)
	DDX_Check(pDX, IDC_CHK_SATGAIN_SYNC, m_bSyncWithTV);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSaturationGainDlg, CDialog)
	//{{AFX_MSG_MAP(SATURATIONGAIN)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_BUTTON_SetIndex, OnBUTTONSetIndex)
	ON_BN_CLICKED(IDC_BTN_WRITETOTV, OnBtnWritetotv)
	ON_BN_CLICKED(IDC_BTN_SAT_GETFROMTV, OnBtnSatGetfromtv)
	ON_BN_CLICKED(IDC_BTN_SATGAIN_ImportValue, OnBtnSATGAINImportValue)
	ON_BN_CLICKED(IDC_BTN_SATGAIN_ExportValue, OnBtnSATGAINExportValue)
	ON_BN_CLICKED(IDC_BTN_SATGAIN_READXML, OnBTNReadXml)
	ON_BN_CLICKED(IDC_BTN_SATGAIN_WRITEXML, OnBTNWriteXml)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// SATURATIONGAIN message handlers


void CSaturationGainDlg::DrawBG(CMemDCEx &MemDC)
{
	
	char szText_x[100];
	CRect rectText;
	MemDC.SetCoord(cX0, cY0, cX1, cY1);
	MemDC.SetTextColor(RGB(255,0,0));
	MemDC.DrawValueColorLine(0, 0, 0, 260, PS_SOLID, 2, RGB(96,96,96));
	MemDC.DrawValueColorLine(0, 0, 1030, 0, PS_SOLID, 2, RGB(96,96,96));
	int i;
	for(i=0;i<1025;i+=64)
	{	
		MemDC.DrawValueColorLine( i, 0,  i, 4, PS_SOLID, 2, RGB(96,96,96));
		MemDC.DrawValueColorLine( i, 0,  i, 255, PS_DOT, 1, RGB(96,96,96));
		sprintf_s(szText_x, "%d", i);
		if(i>0)
		rectText.SetRect(MemDC.ValueToPoint(i-25, -20), MemDC.ValueToPoint(i+35, 10));
		MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,255,255));
	}
		sprintf_s(szText_x, "2*Satutation/Luma");
		rectText.SetRect(MemDC.ValueToPoint(800, -10), MemDC.ValueToPoint(1050, -30));
		MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
		//sprintf_s(szText_x, "Sato");
		//rectText.SetRect(MemDC.ValueToPoint(-1, -10.5+30), MemDC.ValueToPoint(1, 10+30));
		//MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
}

void CSaturationGainDlg::DrawFG(CMemDCEx &MemDC)
{
	bDpySatEn = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].bDpySatEn;
	bDpySatOpt = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].bDpySatOpt;
	nDpySatAll = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].nDpySatAll;
	nDpyHue = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].nDpyHue;
		
	//sat_gain[0] = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].sat_gain_0;
	//sat_gain[1] = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].sat_gain_1;
	//sat_gain[2] = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].sat_gain_2;
	//sat_gain[3] = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].sat_gain_3;
	//sat_gain[4] = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].sat_gain_4;
	//sat_gain[5] = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].sat_gain_5;
	//sat_gain[6] = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].sat_gain_6;
	//sat_gain[7] = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].sat_gain_7;
	//sat_gain[8] = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].sat_gain_8;
	//sat_gain[9] = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].sat_gain_9;
	//sat_gain[10] = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].sat_gain_10;
	//sat_gain[11] = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].sat_gain_11;
	//sat_gain[12] = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].sat_gain_12;
	//sat_gain[13] = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].sat_gain_13;
	//sat_gain[14] = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].sat_gain_14;
	//sat_gain[15] = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].sat_gain_15;
	//sat_gain[16] = m_saturationGainData.satGainData[m_nSatGainSrcIdxSel].sat_gain_16;
	
	CRect rectText;
	int i;
	for (i = 0; i <17; i++)
	{
		//TRACE("sat_gain[%d]=%d\n",i,sat_gain[i]);
		MemDC.EllipseValueEx((i)*64, sat_gain[i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);
		if(i) 
		{
		MemDC.DrawValueColorLine((i-1)*64, sat_gain[i-1], (i)*64, sat_gain[i], PS_SOLID, 2, RGB(0,120,120));
		}
		sprintf_s(szText_x, "G%02d",i);
		rectText.SetRect(MemDC.ValueToPoint(((i)*64-30), -10.2+sat_gain[i]), MemDC.ValueToPoint(((i)*64+40), 20+sat_gain[i]));
		MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(0,255,255));
		sprintf_s(szText_x, "%d",sat_gain[i]);
		rectText.SetRect(MemDC.ValueToPoint(((i)*64-25), 5+sat_gain[i]), MemDC.ValueToPoint(((i)*64+40), 20+sat_gain[i]));
		MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
	}//for
}

void CSaturationGainDlg::DrawUI()
{
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_SATURATIONGAIN));
	DrawBG(MemDC);
	DrawFG(MemDC);
}

void CSaturationGainDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	DrawUI();
	// Do not call CDialog::OnPaint() for painting messages
}

void CSaturationGainDlg::GetInitialValue(BOOL bFromVIPTable)
{
	int i,j = m_nSatGainSrcIdxSel;

	if(!bFromVIPTable)
	{
		INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_SATGAIN, BSL_CMD_READ_TUNING_MODULE, &m_saturationGainData.satGainData[j], sizeof(SatgainData));
		if (nRet != sizeof(SatgainData))
		{
			AfxMessageBox("Read SatGain From TV Failed!");
			return;
		}
		else
		{
			AfxMessageBox("Read SatGain From TV Successed!");
		}

	}
	sat_gain[0] = m_saturationGainData.satGainData[j].sat_gain_0;
	sat_gain[1] = m_saturationGainData.satGainData[j].sat_gain_1;
	sat_gain[2] = m_saturationGainData.satGainData[j].sat_gain_2;
	sat_gain[3] = m_saturationGainData.satGainData[j].sat_gain_3;
	sat_gain[4] = m_saturationGainData.satGainData[j].sat_gain_4;
	sat_gain[5] = m_saturationGainData.satGainData[j].sat_gain_5;
	sat_gain[6] = m_saturationGainData.satGainData[j].sat_gain_6;
	sat_gain[7] = m_saturationGainData.satGainData[j].sat_gain_7;
	sat_gain[8] = m_saturationGainData.satGainData[j].sat_gain_8;
	sat_gain[9] = m_saturationGainData.satGainData[j].sat_gain_9;
	sat_gain[10] = m_saturationGainData.satGainData[j].sat_gain_10;
	sat_gain[11] = m_saturationGainData.satGainData[j].sat_gain_11;
	sat_gain[12] = m_saturationGainData.satGainData[j].sat_gain_12;
	sat_gain[13] = m_saturationGainData.satGainData[j].sat_gain_13;
	sat_gain[14] = m_saturationGainData.satGainData[j].sat_gain_14;
	sat_gain[15] = m_saturationGainData.satGainData[j].sat_gain_15;
	sat_gain[16] = m_saturationGainData.satGainData[j].sat_gain_16;

	bDpySatEn=m_saturationGainData.satGainData[j].bDpySatEn;
	bDpySatOpt=m_saturationGainData.satGainData[j].bDpySatOpt;
	nDpySatAll=m_saturationGainData.satGainData[j].nDpySatAll;
	nDpyHue=m_saturationGainData.satGainData[j].nDpyHue;
}

void CSaturationGainDlg::SetEditBoxValue(int EditID,int value)
{
	if(GetDlgItem(EditID))
	{
		SetDlgItemInt(EditID,value);
	}
}

int CSaturationGainDlg::GetEditBoxValue(int EditID)
{
	if(GetDlgItem(EditID))
	{
		if(GetDlgItemInt(EditID)<=255)
			return GetDlgItemInt(EditID);
		else
			return 255;
	}
	return 0;
}

void CSaturationGainDlg::SetScrollBarValue(int ScrollBarID,int value)
{
	if(GetDlgItem(ScrollBarID))
	{
		if(GetScrollBarValue(ScrollBarID)!=value)
			((CScrollBar*)GetDlgItem(ScrollBarID))->SetScrollPos(value);
	}
}

int CSaturationGainDlg::GetScrollBarValue(int ScrollBarID)
{
	if(GetDlgItem(ScrollBarID))
	{
		((CScrollBar*)GetDlgItem(ScrollBarID))->GetScrollPos();
	}
	return 0;
}

BOOL CSaturationGainDlg::OnInitDialog() 
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_Saturation_SrcSel);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_SATGAIN_SRC_INDEX);

	CDialog::OnInitDialog();

	
	GetDlgItem(IDC_FRAME_SATURATIONGAIN)->GetWindowRect(&mrectSaturation);
	this->ScreenToClient(&mrectSaturation);


	//==== Set the scroll bar and editbox range====
	for(int index=0;index<17;index++)
	{
		((CScrollBar*)GetDlgItem(SatMap[index].ScrollID))->SetScrollRange(0,255,TRUE);
		((CEdit*)GetDlgItem(SatMap[index].EditID))->SetLimitText(3);
	}
	((CScrollBar*)GetDlgItem(IDC_SCB_dpy_sat_all))->SetScrollRange(0,255,TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCB_dpy_hue))->SetScrollRange(0,255,TRUE);

	((CEdit*)GetDlgItem(IDC_EDIT_dpy_sat_all))->SetLimitText(3);
	((CEdit*)GetDlgItem(IDC_EDIT_dpy_hue))->SetLimitText(3);


	//==== Init and set source information====
	InitialComboMapSrcIndex(pComboSrcIndex, m_saturationGainData.input_mapping, FALSE);
	pComboSrcIndex->SetCurSel(m_nSatGainSrcIdxSel);
	InitialComboMapSrc(pCombo, m_saturationGainData.input_mapping, TRUE);
	pCombo->SetCurSel(m_nSatGainSrcSel);
	SetDlgItemInt(IDC_EDIT_Saturation_index, m_saturationGainData.input_mapping[m_nSatGainSrcSel]);
	
	//==== Set Value====
	GetInitialValue(1);//0:from HW,1:From VIP table ----- 
	UpdateEditBoxValue();
	UpdateScrollBarValue();
	
	((CButton*)GetDlgItem(IDC_CHECK_DPY_SAT_EN))->SetCheck(bDpySatEn);
	((CButton*)GetDlgItem(IDC_CHECK_DPY_SAT_OPT))->SetCheck(bDpySatOpt);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CSaturationGainDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	TRACE("OnLButtonDown==>\n");
	if (mrectSaturation.PtInRect(point))
		SelectPt(point);
	
	CDialog::OnLButtonDown(nFlags, point);
}

void CSaturationGainDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	m_bMouseDown = FALSE;
	
	CDialog::OnLButtonUp(nFlags, point);
}

void CSaturationGainDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (mrectSaturation.PtInRect(point))
		MovePoint(point);	
	CDialog::OnMouseMove(nFlags, point);
}

void CSaturationGainDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int iPos = pScrollBar->GetScrollPos();
	int iID = pScrollBar->GetDlgCtrlID();
	int i, j = m_nSatGainSrcIdxSel;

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

	if(nSBCode != SB_ENDSCROLL)
	{
		for(i=0;i<17;i++)
		{
			if(iID == SatMap[i].ScrollID)
			{
				SetDlgItemInt(SatMap[i].EditID,pScrollBar->GetScrollPos());
				sat_gain[i]=pScrollBar->GetScrollPos();

				m_saturationGainData.satGainData[j].sat_gain_0 = sat_gain[0];
				m_saturationGainData.satGainData[j].sat_gain_1 = sat_gain[1];
				m_saturationGainData.satGainData[j].sat_gain_2 = sat_gain[2];
				m_saturationGainData.satGainData[j].sat_gain_3 = sat_gain[3];
				m_saturationGainData.satGainData[j].sat_gain_4 = sat_gain[4];
				m_saturationGainData.satGainData[j].sat_gain_5 = sat_gain[5];
				m_saturationGainData.satGainData[j].sat_gain_6 = sat_gain[6];
				m_saturationGainData.satGainData[j].sat_gain_7 = sat_gain[7];
				m_saturationGainData.satGainData[j].sat_gain_8 = sat_gain[8];
				m_saturationGainData.satGainData[j].sat_gain_9 = sat_gain[9];
				m_saturationGainData.satGainData[j].sat_gain_10 = sat_gain[10];
				m_saturationGainData.satGainData[j].sat_gain_11 = sat_gain[11];
				m_saturationGainData.satGainData[j].sat_gain_12 = sat_gain[12];
				m_saturationGainData.satGainData[j].sat_gain_13 = sat_gain[13];
				m_saturationGainData.satGainData[j].sat_gain_14 = sat_gain[14];
				m_saturationGainData.satGainData[j].sat_gain_15 = sat_gain[15];
				m_saturationGainData.satGainData[j].sat_gain_16 = sat_gain[16];
				break;
			}
			else if(iID==IDC_SCB_dpy_sat_all)
			{
				nDpySatAll=pScrollBar->GetScrollPos();
				SetDlgItemInt(IDC_EDIT_dpy_sat_all,nDpySatAll);
				m_saturationGainData.satGainData[j].nDpySatAll=nDpySatAll;
				break;
			}
			else if(iID==IDC_SCB_dpy_hue)
			{
				nDpyHue=pScrollBar->GetScrollPos();
				SetDlgItemInt(IDC_EDIT_dpy_hue,nDpyHue);
				m_saturationGainData.satGainData[j].nDpyHue=nDpyHue;
				break;
			}
		}

		UpdateHW();
		DrawUI();
	}
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}


void CSaturationGainDlg::UpdateHW()
{
	int j = m_nSatGainSrcIdxSel;
	
	m_saturationGainData.satGainData[j].sat_gain_0 = sat_gain[0];
	m_saturationGainData.satGainData[j].sat_gain_1 = sat_gain[1];
	m_saturationGainData.satGainData[j].sat_gain_2 = sat_gain[2];
	m_saturationGainData.satGainData[j].sat_gain_3 = sat_gain[3];
	m_saturationGainData.satGainData[j].sat_gain_4 = sat_gain[4];
	m_saturationGainData.satGainData[j].sat_gain_5 = sat_gain[5];
	m_saturationGainData.satGainData[j].sat_gain_6 = sat_gain[6];
	m_saturationGainData.satGainData[j].sat_gain_7 = sat_gain[7];
	m_saturationGainData.satGainData[j].sat_gain_8 = sat_gain[8];
	m_saturationGainData.satGainData[j].sat_gain_9 = sat_gain[9];
	m_saturationGainData.satGainData[j].sat_gain_10 = sat_gain[10];
	m_saturationGainData.satGainData[j].sat_gain_11 = sat_gain[11];
	m_saturationGainData.satGainData[j].sat_gain_12 = sat_gain[12];
	m_saturationGainData.satGainData[j].sat_gain_13 = sat_gain[13];
	m_saturationGainData.satGainData[j].sat_gain_14 = sat_gain[14];
	m_saturationGainData.satGainData[j].sat_gain_15 = sat_gain[15];
	m_saturationGainData.satGainData[j].sat_gain_16 = sat_gain[16];
	m_saturationGainData.satGainData[j].bDpySatEn=((CButton*)GetDlgItem(IDC_CHECK_DPY_SAT_EN))->GetCheck();
	m_saturationGainData.satGainData[j].bDpySatOpt=((CButton*)GetDlgItem(IDC_CHECK_DPY_SAT_OPT))->GetCheck();//bDpySatOpt;
	m_saturationGainData.satGainData[j].nDpyHue=GetDlgItemInt(IDC_EDIT_dpy_hue);
	m_saturationGainData.satGainData[j].nDpySatAll=GetDlgItemInt(IDC_EDIT_dpy_sat_all);
	
	if (g_CFrmConnect->m_bTvConnect & m_bSyncWithTV)
	{
		BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_SATGAIN, BSL_CMD_WRITE_TUNING_MODULE, &(m_saturationGainData.satGainData[j]), sizeof(SatgainData));
		if (!bRet)
		{
			AfxMessageBox("UpdateHW Failed!");
			return;
		}	
	}
}

void CSaturationGainDlg::UpdateScrollBarValue()
{
	for(int index=0;index<17;index++)
	{
		SetScrollBarValue(SatMap[index].ScrollID,sat_gain[index]);
	}
	SetScrollBarValue(IDC_SCB_dpy_sat_all,nDpySatAll);
	SetScrollBarValue(IDC_SCB_dpy_hue,nDpyHue);
}

void CSaturationGainDlg::UpdateEditBoxValue()
{
	for(int index=0;index<17;index++)
	{
		SetEditBoxValue(SatMap[index].EditID,sat_gain[index]);
	}
	SetEditBoxValue(IDC_EDIT_dpy_sat_all,nDpySatAll);
	SetEditBoxValue(IDC_EDIT_dpy_hue,nDpyHue);
}

BOOL CSaturationGainDlg::CheckEditBoxChange(int EditID,int OriginalValue)
{
	BOOL bChange=FALSE;
	if(GetEditBoxValue(EditID)!=OriginalValue)
	{
		bChange=TRUE;
	}
	return bChange;
}

BOOL CSaturationGainDlg::SetEditBoxChange(int CtrlID)
{
	BOOL bChange=FALSE;
	int index;

	if(CtrlID==IDC_EDIT_dpy_sat_all)
	{
		if(CheckEditBoxChange(IDC_EDIT_dpy_sat_all,nDpySatAll))
		{
			nDpySatAll = GetEditBoxValue(IDC_EDIT_dpy_sat_all);
			bChange=TRUE;
		}
	}
	else if(CtrlID==IDC_EDIT_dpy_hue)
	{
		if(CheckEditBoxChange(IDC_EDIT_dpy_hue,nDpyHue))
		{
			nDpyHue = GetEditBoxValue(IDC_EDIT_dpy_hue);
			bChange=TRUE;
		}
	}
	else
	{
		for(index=0;index<17;index++)
		{
			if(CtrlID==SatMap[index].EditID)
			{
				if(CheckEditBoxChange(SatMap[index].EditID,sat_gain[index]))
				{
					sat_gain[index]=GetEditBoxValue(SatMap[index].EditID);
					bChange=TRUE;
				}
				break;
			}
		}
	}
	return bChange;
}

BOOL CSaturationGainDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	int j = m_nSatGainSrcIdxSel;
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_SATGAIN_SRC_INDEX);

	switch (wNotify)
	{	
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_SATGAIN_SRC_INDEX)
		{
			int nSel = pComboSrcIndex->GetCurSel();
			if (m_nSatGainSrcIdxSel == nSel) break;
			m_nSatGainSrcIdxSel = nSel;
			GetInitialValue(1);
			DrawUI();
			UpdateEditBoxValue();
			UpdateScrollBarValue();
			((CButton*)GetDlgItem(IDC_CHECK_DPY_SAT_EN))->SetCheck(bDpySatEn);
			((CButton*)GetDlgItem(IDC_CHECK_DPY_SAT_OPT))->SetCheck(bDpySatOpt);
		}
		else if (nCtrlID == IDC_COMBO_Saturation_SrcSel)
		{
			m_nSatGainSrcSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			SetDlgItemInt(IDC_EDIT_Saturation_index, m_saturationGainData.input_mapping[m_nSatGainSrcSel]);
		}
		break;
	case BN_CLICKED:
		switch(nCtrlID)
		{
			case IDC_CHECK_DPY_SAT_EN:
				bDpySatEn=((CButton*)GetDlgItem(IDC_CHECK_DPY_SAT_EN))->GetCheck();
				m_saturationGainData.satGainData[j].bDpySatEn=bDpySatEn;
				if(g_CFrmConnect->m_bTvConnect && m_bSyncWithTV)
					g_CFrmConnect->WriteRegByAddr(reg_dpy_sat_en,(g_CFrmConnect->ReadRegByAddr(reg_dpy_sat_en)&0xfeffffff)+(m_saturationGainData.satGainData[j].bDpySatEn<<24));
					
				break;
			case IDC_CHECK_DPY_SAT_OPT:
				bDpySatOpt=((CButton*)GetDlgItem(IDC_CHECK_DPY_SAT_OPT))->GetCheck();
				m_saturationGainData.satGainData[j].bDpySatOpt=bDpySatOpt;
				if(g_CFrmConnect->m_bTvConnect && m_bSyncWithTV)
					g_CFrmConnect->WriteRegByAddr(reg_dpy_sat_opt, (g_CFrmConnect->ReadRegByAddr(reg_dpy_sat_opt)&0xfdffffff)+(m_saturationGainData.satGainData[j].bDpySatOpt<<25));
					
				break;
			case IDC_CHK_SATGAIN_SYNC:
				  m_bSyncWithTV=((CButton*)GetDlgItem(IDC_CHK_SATGAIN_SYNC))->GetCheck();	
				  if(m_bSyncWithTV)
				  {
					  if (!g_CFrmConnect->m_bTvConnect)
						  AfxMessageBox("Attention!!TV connection Still not link!!");
				  }
			default:
				break;
		}
		break;
	case CBN_DROPDOWN:
		if (nCtrlID == IDC_COMBO_SATGAIN_SRC_INDEX)
		{
			InitialComboMapSrcIndex(pComboSrcIndex, m_saturationGainData.input_mapping, TRUE);
			pComboSrcIndex->SetCurSel(m_nSatGainSrcIdxSel);
			AutoSetComboWidth(pComboSrcIndex, this);
		}
		break;
	case CBN_CLOSEUP:
		if (nCtrlID == IDC_COMBO_SATGAIN_SRC_INDEX)
		{
			int nIndex = pComboSrcIndex->GetCurSel();
			InitialComboMapSrcIndex(pComboSrcIndex, m_saturationGainData.input_mapping, FALSE);
			pComboSrcIndex->SetCurSel(nIndex);
		}
		break;
	case EN_CHANGE:
		if(SetEditBoxChange(nCtrlID))
		{
			DrawUI();	
			UpdateScrollBarValue();
		}
		break;
	}
	
	return CDialog::OnCommand(wParam, lParam);
}


void CSaturationGainDlg::SelectPt(CPoint point)
{
	
	CCalcDCValue calcDC(GetDlgItem(IDC_FRAME_SATURATIONGAIN));
	calcDC.SetCoord(cX0, cY0, cX1, cY1);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	int dTolerance = 10;
	

	TRACE("SelectPt_UV_Coring:1..(%f,%f)\n",dpoint.x,dpoint.y);

	//DSSHARPDKBASE *dsshrpdkBase = &m_dsshrpdkData[m_nSrcSelect];
	
	int i;
	for (i = 0; i < 17; i++)
	{
		if (abs(((i)*64)-dpoint.x)<dTolerance && abs(sat_gain[i]-dpoint.y)<dTolerance)
		{
			m_nPtSel = i;
			m_bMouseDown = TRUE;
			//TRACE("m_bMouseDownUVCoring = TRUE,m_nPtSel=%d\n",m_nPtSel);
			break;
		}
	}
}


void CSaturationGainDlg::MovePoint(CPoint point)
{
	
	CCalcDCValue calcDC(GetDlgItem(IDC_FRAME_SATURATIONGAIN));
	calcDC.SetCoord(cX0, cY0, cX1, cY1);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);

	if (m_bMouseDown)
	{
		
		//TRACE("\n..3......dpoint.x=%f,dpoint.y=%f\n",dpoint.x,dpoint.y);
		sat_gain[m_nPtSel] = max(0, min(ROUND(dpoint.y), 255));
		
		UpdateHW();
		DrawUI();
		UpdateEditBoxValue();
		UpdateScrollBarValue();
	}

}

void CSaturationGainDlg::OnBUTTONSetIndex() 
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_Saturation_SrcSel);
	int nIndex = GetDlgItemInt(IDC_EDIT_Saturation_index);

	if (nIndex >= MAP_SRCINDEX_MAX_NUM_EIGHT)
	{
		AfxMessageBox("we only have 0~7 tables!! retry again.");
		return;
	}
	m_saturationGainData.input_mapping[m_nSatGainSrcSel] = nIndex;
	InitialComboMapSrc(pCombo, m_saturationGainData.input_mapping, TRUE);
	pCombo->SetCurSel(m_nSatGainSrcSel);
}

BOOL CSaturationGainDlg::PreTranslateMessage(MSG* pMsg) 
{	
	if(pMsg->wParam==VK_RETURN)
	{
		OnBUTTONSetIndex();

		sat_gain[0]=GetDlgItemInt(IDC_EDIT_dpy_sat_g0);
		sat_gain[1]=GetDlgItemInt(IDC_EDIT_dpy_sat_g1);
		sat_gain[2]=GetDlgItemInt(IDC_EDIT_dpy_sat_g2);
		sat_gain[3]=GetDlgItemInt(IDC_EDIT_dpy_sat_g3);
		sat_gain[4]=GetDlgItemInt(IDC_EDIT_dpy_sat_g4);
		sat_gain[5]=GetDlgItemInt(IDC_EDIT_dpy_sat_g5);
		sat_gain[6]=GetDlgItemInt(IDC_EDIT_dpy_sat_g6);
		sat_gain[7]=GetDlgItemInt(IDC_EDIT_dpy_sat_g7);
		sat_gain[8]=GetDlgItemInt(IDC_EDIT_dpy_sat_g8);
		sat_gain[9]=GetDlgItemInt(IDC_EDIT_dpy_sat_g9);
		sat_gain[10]=GetDlgItemInt(IDC_EDIT_dpy_sat_g10);
		sat_gain[11]=GetDlgItemInt(IDC_EDIT_dpy_sat_g11);
		sat_gain[12]=GetDlgItemInt(IDC_EDIT_dpy_sat_g12);
		sat_gain[13]=GetDlgItemInt(IDC_EDIT_dpy_sat_g13);
		sat_gain[14]=GetDlgItemInt(IDC_EDIT_dpy_sat_g14);
		sat_gain[15]=GetDlgItemInt(IDC_EDIT_dpy_sat_g15);
		sat_gain[16]=GetDlgItemInt(IDC_EDIT_dpy_sat_g16);
		UpdateHW();
		DrawUI();
		
		return true;
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CSaturationGainDlg::OnBTNWriteXml()
{
	if (g_bThreadRunning) return;
	if (g_CFrmConnect->m_bTvConnect) 

	{
		BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_SATGAIN, BSL_CMD_WRITE_TUNING_MODULE_XML, &(m_saturationGainData), sizeof(Satgain_Common));
		if (!bRet)
		{
			AfxMessageBox("Write SatGain XML Failed!");
		}
		else 
		{
			AfxMessageBox("Write SatGain XML Successed!");
		}
	}
	else
	{
		AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
	}
}

void CSaturationGainDlg::OnBTNReadXml()
{
	if (g_bThreadRunning) return;
	if (g_CFrmConnect->m_bTvConnect) 
	{
		INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_SATGAIN, BSL_CMD_READ_TUNING_MODULE_XML, &m_saturationGainData, sizeof(Satgain_Common));
		if (nRet != sizeof(Satgain_Common))
		{
			AfxMessageBox("Read SatGain XML Failed!");
		}
		else
		{
			AfxMessageBox("Read SatGain XML Successed!");
			GetInitialValue(1);
			((CButton*)GetDlgItem(IDC_CHECK_DPY_SAT_EN))->SetCheck(bDpySatEn);
			((CButton*)GetDlgItem(IDC_CHECK_DPY_SAT_OPT))->SetCheck(bDpySatOpt);
			DrawUI();
			UpdateScrollBarValue();
			UpdateEditBoxValue();
		}
	}
	else
	{
		AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
	}


}

void CSaturationGainDlg::OnBtnWritetotv() 
{
	int j = m_nSatGainSrcIdxSel;

	m_saturationGainData.satGainData[j].sat_gain_0 = sat_gain[0];
	m_saturationGainData.satGainData[j].sat_gain_1 = sat_gain[1];
	m_saturationGainData.satGainData[j].sat_gain_2 = sat_gain[2];
	m_saturationGainData.satGainData[j].sat_gain_3 = sat_gain[3];
	m_saturationGainData.satGainData[j].sat_gain_4 = sat_gain[4];
	m_saturationGainData.satGainData[j].sat_gain_5 = sat_gain[5];
	m_saturationGainData.satGainData[j].sat_gain_6 = sat_gain[6];
	m_saturationGainData.satGainData[j].sat_gain_7 = sat_gain[7];
	m_saturationGainData.satGainData[j].sat_gain_8 = sat_gain[8];
	m_saturationGainData.satGainData[j].sat_gain_9 = sat_gain[9];
	m_saturationGainData.satGainData[j].sat_gain_10 = sat_gain[10];
	m_saturationGainData.satGainData[j].sat_gain_11 = sat_gain[11];
	m_saturationGainData.satGainData[j].sat_gain_12 = sat_gain[12];
	m_saturationGainData.satGainData[j].sat_gain_13 = sat_gain[13];
	m_saturationGainData.satGainData[j].sat_gain_14 = sat_gain[14];
	m_saturationGainData.satGainData[j].sat_gain_15 = sat_gain[15];
	m_saturationGainData.satGainData[j].sat_gain_16 = sat_gain[16];

	m_saturationGainData.satGainData[j].bDpySatEn=((CButton*)GetDlgItem(IDC_CHECK_DPY_SAT_EN))->GetCheck();
	m_saturationGainData.satGainData[j].bDpySatOpt=((CButton*)GetDlgItem(IDC_CHECK_DPY_SAT_OPT))->GetCheck();//bDpySatOpt;
	m_saturationGainData.satGainData[j].nDpyHue=GetDlgItemInt(IDC_EDIT_dpy_hue);
	m_saturationGainData.satGainData[j].nDpySatAll=GetDlgItemInt(IDC_EDIT_dpy_sat_all);

	if (g_CFrmConnect->m_bTvConnect)
	{
		BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_SATGAIN, BSL_CMD_WRITE_TUNING_MODULE, &(m_saturationGainData.satGainData[j]), sizeof(SatgainData));
		if (!bRet)
		{
			AfxMessageBox("Write SatGain to TV Failed!");
			return;
		}
		else
			AfxMessageBox("Write SatGain to TV Successed!");
	}
	else
	{
		AfxMessageBox("Please connect with TV first!!");
	}
}

void CSaturationGainDlg::OnBtnSatGetfromtv() 
{
	if (g_CFrmConnect->m_bTvConnect)
	{
		GetInitialValue(0);//0:from HW,1:From VIP table ----- 
		((CButton*)GetDlgItem(IDC_CHECK_DPY_SAT_EN))->SetCheck(bDpySatEn);
		((CButton*)GetDlgItem(IDC_CHECK_DPY_SAT_OPT))->SetCheck(bDpySatOpt);
		DrawUI();
		UpdateScrollBarValue();
		UpdateEditBoxValue();
	}
	else
	{
		AfxMessageBox("Please connect with TV first!!");
	}
}

CString CSaturationGainDlg::GetXmlPath() {
	CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST, _T("SaturationGain Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
	if (IDOK != dlg.DoModal())
	{
		return "";
	}
	return dlg.GetPathName();
}

void CSaturationGainDlg::OnBtnSATGAINImportValue() 
{   
	char xmlPath[MAX_PATH] = "";
	if (g_CFrmConnect->m_bTvConnect) {
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING, 100, "From File");
		SubMenu.AppendMenu(MF_STRING, 101, "From Current TV");

		POINT curPos;
		::GetCursorPos(&curPos);

		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD, curPos.x, curPos.y, this, NULL);

		switch (nSelection)
		{
		case 100:
			strcpy(xmlPath, GetXmlPath());
			break;
		case 101:
			if (IDOK == AfxMessageBox("It will take several time, OK?", MB_OKCANCEL))
			{
				//获取当前PC的配置
				char g_szXmldic[MAX_PATH];
				GetExeFilePath(g_szXmldic, "", MAX_PATH);
				_tcscat(g_szXmldic, _T("\\template"));
				CString g_strXmldic(g_szXmldic);
				system("adb pull /mnt/vendor/enhance " + g_strXmldic);

				//检测文件是否存在
				strcpy(xmlPath, g_szXmldic);
				_tcscat(xmlPath, _T("\\enhance\\SaturationGain.xml"));
				if (FILE* file = fopen(xmlPath, "r")) {
					fclose(file);
				}
				else {
					AfxMessageBox("Get TV SaturationGain XML Failed!");
					return;
				}
			}
			break;
		}
	}
	else {
		strcpy(xmlPath, GetXmlPath());
	}

	USES_CONVERSION;
	xml_document doc;
	if (!doc.load_file(xmlPath))
	{ //加载xml文件
        	AfxMessageBox(_T("Import SaturationGain Parameter Fail!"));
			return;
    }
	
	//root
	xml_node root = doc.child("root");
	
	xml_node version_node = root.first_child();
	m_saturationGainData.nMajorVersion = version_node.attribute("major_version").value();
	version_node = version_node.next_sibling();
	char* ptr;
	m_saturationGainData.version = strtoul(version_node.attribute("version").value(),&ptr, 10);

	//input_mapping_table
	xml_node input_mapping_table_node = root.child("mode");

	xml_node paramnode = input_mapping_table_node.first_child();
	m_saturationGainData.input_mapping[0] = atoi(paramnode.attribute("DecValue").value());
	
	for (int tabidx = 1; tabidx < MAP_SRC_NUM; tabidx++)
	{
		paramnode = paramnode.next_sibling();
		m_saturationGainData.input_mapping[tabidx] = atoi(paramnode.attribute("DecValue").value());
	}
	
	for(int tabidx = 0; tabidx< MAP_SRCINDEX_MAX_NUM_EIGHT; tabidx++)
	{
		xml_node tab_node = root.find_child_by_attribute("table", "Name", tablist[tabidx].c_str());
		ImportXml(tab_node, tabidx); 
	}

	GetInitialValue(1);//0:from HW,1:From VIP table ----- 
	((CButton*)GetDlgItem(IDC_CHECK_DPY_SAT_EN))->SetCheck(bDpySatEn);
	((CButton*)GetDlgItem(IDC_CHECK_DPY_SAT_OPT))->SetCheck(bDpySatOpt);
	DrawUI();
	UpdateScrollBarValue();
	UpdateEditBoxValue();

	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_Saturation_SrcSel);
	InitialComboMapSrc(pCombo, m_saturationGainData.input_mapping, TRUE);
	pCombo->SetCurSel(m_nSatGainSrcSel);
	CComboBox* pComboSrcIndex = (CComboBox*)GetDlgItem(IDC_COMBO_SATGAIN_SRC_INDEX);
	InitialComboMapSrcIndex(pComboSrcIndex, m_saturationGainData.input_mapping, FALSE);
	pComboSrcIndex->SetCurSel(m_nSatGainSrcIdxSel);
	SetDlgItemInt(IDC_EDIT_Saturation_index, m_saturationGainData.input_mapping[m_nSatGainSrcSel]);

	AfxMessageBox(_T("Import SaturationGain Parameter Successed!"));

}

void CSaturationGainDlg::OnBtnSATGAINExportValue() 
{
	CFileDialog dlg(FALSE, _T("xml"), _T("SaturationGain.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("SaturationGain Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
	if(IDOK != dlg.DoModal())
    {
            AfxMessageBox(_T("Export SaturationGain Parameter Fail!"));
			return;
    }
	//xml	
	xml_document doc;
	//declaration
	xml_node declaration_node = doc.append_child(pugi::node_declaration);
    declaration_node.append_attribute("version") = "1.0";
    declaration_node.append_attribute("encoding") = "UTF-8";
	declaration_node.append_attribute("standalone") = "no";
	//root
	pugi::xml_node root = doc.append_child("root");
	
	xml_node enhance0= root.append_child("enhance");
	enhance0.append_attribute("major_version") = m_saturationGainData.nMajorVersion.GetString();
	
    xml_node enhance1= root.append_child("enhance");
	enhance1.append_attribute("version") = GetCurrentTimeByMinite();
	
	//input_mapping_table
	xml_node input_mapping_table_node = root.append_child("mode");
	input_mapping_table_node.append_attribute("Name") = "input_mapping_table";

	xml_node paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "DTV_SD";
	paramnode.append_attribute("DecValue") = m_saturationGainData.input_mapping[0];

	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "DTV_HD";
	paramnode.append_attribute("DecValue") = m_saturationGainData.input_mapping[1];

	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "DTV_UHD";
	paramnode.append_attribute("DecValue") = m_saturationGainData.input_mapping[2];

	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "HDMI_SD";
	paramnode.append_attribute("DecValue") = m_saturationGainData.input_mapping[3];

	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "HDMI_HD";
	paramnode.append_attribute("DecValue") = m_saturationGainData.input_mapping[4];

	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "HDMI_UHD";
	paramnode.append_attribute("DecValue") = m_saturationGainData.input_mapping[5];

	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "DVI";
	paramnode.append_attribute("DecValue") = m_saturationGainData.input_mapping[6];

	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "JPEG";
	paramnode.append_attribute("DecValue") = m_saturationGainData.input_mapping[7];

	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "NETWORK";
	paramnode.append_attribute("DecValue") = m_saturationGainData.input_mapping[8];

	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "HDR10";
	paramnode.append_attribute("DecValue") = m_saturationGainData.input_mapping[9];

	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "HDR10_PLUS";
	paramnode.append_attribute("DecValue") = m_saturationGainData.input_mapping[10];

	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "HDR_HLG";
	paramnode.append_attribute("DecValue") = m_saturationGainData.input_mapping[11];

	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "HDR_DOLBY";
	paramnode.append_attribute("DecValue") = m_saturationGainData.input_mapping[12];

	
	for(int tabidx = 0; tabidx< MAP_SRCINDEX_MAX_NUM_EIGHT; tabidx++)
	{
		xml_node tab_node = root.append_child("table");
		tab_node.append_attribute("Name") = tablist[tabidx].c_str();
		ExportXml(tab_node, tabidx);        
	}
	
    AfxMessageBox(_T("Export SaturationGain Parameter Successed!"));
    //Save Xml file
    doc.save_file(dlg.GetPathName());
}

void CSaturationGainDlg::ExportXml(xml_node saturation_gain, int tab_idx)
{
	xml_node paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_en";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].bDpySatEn;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_opt";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].bDpySatOpt;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_all";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].nDpySatAll;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "dpy_hue";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].nDpyHue;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_gain_0";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].sat_gain_0;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_gain_1";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].sat_gain_1;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_gain_2";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].sat_gain_2;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_gain_3";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].sat_gain_3;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_gain_4";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].sat_gain_4;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_gain_5";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].sat_gain_5;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_gain_6";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].sat_gain_6;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_gain_7";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].sat_gain_7;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_gain_8";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].sat_gain_8;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_gain_9";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].sat_gain_9;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_gain_10";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].sat_gain_10;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_gain_11";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].sat_gain_11;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_gain_12";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].sat_gain_12;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_gain_13";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].sat_gain_13;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_gain_14";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].sat_gain_14;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_gain_15";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].sat_gain_15;

	paramnode = saturation_gain.append_child("param");
	paramnode.append_attribute("Name") = "sat_gain_16";
	paramnode.append_attribute("DecValue") = m_saturationGainData.satGainData[tab_idx].sat_gain_16;
}


void CSaturationGainDlg::ImportXml(xml_node tab_node, int tab_idx)
{

	xml_node paramnode = tab_node.first_child();
	m_saturationGainData.satGainData[tab_idx].bDpySatEn = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].bDpySatOpt = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].nDpySatAll = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].nDpyHue = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].sat_gain_0 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].sat_gain_1 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].sat_gain_2 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].sat_gain_3 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].sat_gain_4 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].sat_gain_5 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].sat_gain_6 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].sat_gain_7 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].sat_gain_8 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].sat_gain_9 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].sat_gain_10 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].sat_gain_11 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].sat_gain_12 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].sat_gain_13 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].sat_gain_14 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].sat_gain_15 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_saturationGainData.satGainData[tab_idx].sat_gain_16 = atoi(paramnode.attribute("DecValue").value());
}
