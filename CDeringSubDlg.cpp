// CDeringSubDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CDeringSubDlg.h"
#include "CDeringDlg.h"

// CDeringSubDlg 对话框
extern CDeringDlg* g_pDeringDlg;
IMPLEMENT_DYNAMIC(CDeringSubDlg, CDialog)
extern CDeringSubDlg* g_pDeringSub;
extern CFrmConnect* g_CFrmConnect;
static int getTh2(int gain1, int gain2, int th1, int slope) {
	if (slope <= 0) return 0;
	return th1 + 64 * ((gain1 - gain2) / slope);
}
static int getSlope(int gain1, int gain2, int th1, int th2) {
	if (th2 <= th1) return 0;
	return int(((gain1 - gain2) / (th2 - th1)) * 64);
}
CDeringSubDlg::CDeringSubDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_DERING_CURVE, pParent)
{
	c[0] = RGB(120, 120, 255);
	c[1] = RGB(255, 0, 0);
	c[2] = RGB(0, 255, 0);

}

CDeringSubDlg::~CDeringSubDlg()
{
}

void CDeringSubDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHECK_DERING_EN, m_chkEnable);
	DDX_Control(pDX, IDC_SLIDER_SNR_TH1, m_sliderTh1);
	DDX_Control(pDX, IDC_SLIDER_SNR_TH2, m_sliderTh2);
}


BEGIN_MESSAGE_MAP(CDeringSubDlg, CDialog)
	ON_NOTIFY(TRBN_THUMBPOSCHANGING, IDC_SLIDER_SNR_TH1, &CDeringSubDlg::OnTRBNThumbPosChangingSliderSnrTh1)
	ON_NOTIFY(TRBN_THUMBPOSCHANGING, IDC_SLIDER_SNR_TH2, &CDeringSubDlg::OnTRBNThumbPosChangingSliderSnrTh2)
	ON_NOTIFY(TRBN_THUMBPOSCHANGING, IDC_SLIDER_SNR_GAIN1, &CDeringSubDlg::OnTRBNThumbPosChangingSliderSnrGain1)
	ON_NOTIFY(TRBN_THUMBPOSCHANGING, IDC_SLIDER_SNR_GAIN2, &CDeringSubDlg::OnTRBNThumbPosChangingSliderSnrGain2)

	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_VARR_MED_RSH, &CDeringSubDlg::OnDeltaposSpinVarrMedRsh)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_VARR_SNR_RSH, &CDeringSubDlg::OnDeltaposSpinVarrSnrRsh)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CONR_MAX, &CDeringSubDlg::OnDeltaposSpinConrMax)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LUMA_AFA, &CDeringSubDlg::OnDeltaposSpinLumaAfa)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LUMA_SLP, &CDeringSubDlg::OnDeltaposSpinLumaSlp)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LUMA_MAX, &CDeringSubDlg::OnDeltaposSpinLumaMax)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LUMA_COR, &CDeringSubDlg::OnDeltaposSpinLumaCor)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_EDGE_GAIN0, &CDeringSubDlg::OnDeltaposSpinEdgeGain0)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_EDGE_GAIN1, &CDeringSubDlg::OnDeltaposSpinEdgeGain1)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_EDGE_GAIN2, &CDeringSubDlg::OnDeltaposSpinEdgeGain2)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_EDGE_RSH, &CDeringSubDlg::OnDeltaposSpinEdgeRsh)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_EDGE_MAX, &CDeringSubDlg::OnDeltaposSpinEdgeMax)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSAT_COR, &CDeringSubDlg::OnDeltaposSpinCsatCor)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSAT_GAIN, &CDeringSubDlg::OnDeltaposSpinCsatGain)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CSAT_MAX, &CDeringSubDlg::OnDeltaposSpinCsatMax)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CONFIG, &CDeringSubDlg::OnDeltaposSpinConfig)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_ALPHA_GAIN, &CDeringSubDlg::OnDeltaposSpinAlphaGain)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_ALPHA_DBG, &CDeringSubDlg::OnDeltaposSpinAlphaDbg)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_ALPHA_DBG_TH, &CDeringSubDlg::OnDeltaposSpinAlphaDbgTh)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SNR_SEL, &CDeringSubDlg::OnDeltaposSpinSnrSel)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MID_PXL, &CDeringSubDlg::OnDeltaposSpinMidPxl)
	ON_WM_VSCROLL()
END_MESSAGE_MAP()


// CDeringSubDlg 消息处理程序


void CDeringSubDlg::OnTRBNThumbPosChangingSliderSnrTh1(NMHDR* pNMHDR, LRESULT* pResult)
{
	// 此功能要求 Windows Vista 或更高版本。
	// _WIN32_WINNT 符号必须 >= 0x0600。
	NMTRBTHUMBPOSCHANGING* pNMTPC = reinterpret_cast<NMTRBTHUMBPOSCHANGING*>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码

	*pResult = 0;
	CString pos = "";
	pos.Format("%d", pNMTPC->dwPos);
	g_pDeringDlg->m_Dering_data.snr_th1 = pNMTPC->dwPos;
	SetDlgItemText(IDC_STATIC_DR_TH1, pos);


}
void CDeringSubDlg::initCtrlData()

{
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER_SNR_TH1))->SetRange(0, 255);
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER_SNR_TH2))->SetRange(0, 255);
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER_SNR_GAIN1))->SetRange(0, 255);
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER_SNR_GAIN2))->SetRange(0, 255);
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER_SNR_TH1))->SetPos(10);
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER_SNR_GAIN1))->SetPos(50);
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER_SNR_TH2))->SetPos(50);
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER_SNR_GAIN2))->SetPos(10);

   
	UpdateValue();

}

BOOL CDeringSubDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  在此添加额外的初始化
	m_nPtSel = 0;
	m_bMouseDown_POSTDCTI = FALSE;
	GetDlgItem(IDC_PIC_GAMMAP_CURVE_LINE)->GetWindowRect(&m_rect_POSTDCTI);
	this->ScreenToClient(&m_rect_POSTDCTI);

	x[0] = 0;
	y[0] = g_pDeringDlg->m_Dering_data.snr_gain1;
	x[1] = g_pDeringDlg->m_Dering_data.snr_th1;
	y[1] = g_pDeringDlg->m_Dering_data.snr_gain1;
	x[2] = getTh2(g_pDeringDlg->m_Dering_data.snr_gain1, g_pDeringDlg->m_Dering_data.snr_gain2, g_pDeringDlg->m_Dering_data.snr_th1, g_pDeringDlg->m_Dering_data.snr_slope);
	y[2] = g_pDeringDlg->m_Dering_data.snr_gain2;
	x[3] = 255;
	y[3] = g_pDeringDlg->m_Dering_data.snr_gain2;
	aPOSTDCTIx[0] = x[0];
	aPOSTDCTIy[0] = y[0];
	aPOSTDCTIx[1] = x[1];
	aPOSTDCTIy[1] = y[1];
	aPOSTDCTIx[2] = x[2];
	aPOSTDCTIy[2] = y[2];
	aPOSTDCTIx[3] = x[3];
	aPOSTDCTIy[3] = y[3];
	initCtrlData();
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}


BOOL CDeringSubDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_LBUTTONDOWN && pMsg->wParam == MK_LBUTTON)
	{
		//m_nSetPtSelTNR = 0xff;
	}
	else if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE) return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}


BOOL CDeringSubDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
	// TODO: 在此添加专用代码和/或调用基类

	return CDialog::OnCommand(wParam, lParam);
}


void CDeringSubDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 在此处添加消息处理程序代码
	// 不为绘图消息调用 CDialog::OnPaint

	DrawCurve();
}


void CDeringSubDlg::ComputeXY()
{
	int th2 = getTh2(g_pDeringDlg->m_Dering_data.snr_gain1, g_pDeringDlg->m_Dering_data.snr_gain2, g_pDeringDlg->m_Dering_data.snr_th1, g_pDeringDlg->m_Dering_data.snr_slope);
	switch (m_nPtSel)
	{
	case 1:
	case 2:
		g_pDeringDlg->m_Dering_data.snr_gain1 = y[1];
		g_pDeringDlg->m_Dering_data.snr_gain2 = y[2];
		g_pDeringDlg->m_Dering_data.snr_th1 = x[1];
		g_pDeringDlg->m_Dering_data.snr_slope = getSlope(y[1],y[2],x[1],x[2]);
        th2 =  getTh2(y[1], y[2], x[1], g_pDeringDlg->m_Dering_data.snr_slope);
		nP1 = x[1];//aPREDCTIx[1];s

		nP3 = x[3];//aPREDCTIx[3];

		//--------------------------------------------
		break;
	case 0:
	case 3:

		g_pDeringDlg->m_Dering_data.snr_gain2 = y[3];
		g_pDeringDlg->m_Dering_data.snr_gain1 = y[0];
		nP1 = x[1];//aPREDCTIx[1];

		nP3 = x[3];//aPREDCTIx[3];

		break;
	}
	TRACE("P1=%d,P2=%d,P3=%d\n", nP1, x[2], nP3);


	if (g_pDeringDlg->m_Dering_data.snr_gain1 <= g_pDeringDlg->m_Dering_data.snr_gain2) g_pDeringDlg->m_Dering_data.snr_gain2 = g_pDeringDlg->m_Dering_data.snr_gain1;


	g_pDeringDlg->m_Dering_data.snr_th1 = x[1];
	g_pDeringDlg->m_Dering_data.snr_slope = getSlope(y[1], y[2], x[1], x[2]);
	if (g_pDeringDlg->m_Dering_data.snr_th1 < 0) g_pDeringDlg->m_Dering_data.snr_th1 = 0;
	if (g_pDeringDlg->m_Dering_data.snr_th1 > 255) g_pDeringDlg->m_Dering_data.snr_th1 = 255;
	if (th2 < g_pDeringDlg->m_Dering_data.snr_th1) g_pDeringDlg->m_Dering_data.snr_th1 = th2;
	/*
	if (nP1 < m_PostDCTIReg.modePara.nTh0) nP1 = m_PostDCTIReg.modePara.nTh0;if (nP1 > 255) nP1 = 255;
	if (m_PostDCTIReg.modePara.nTh1 < nP1) m_PostDCTIReg.modePara.nTh1 = nP1;if (m_PostDCTIReg.modePara.nTh1 > 255) m_PostDCTIReg.modePara.nTh1 = 255;
	if (nP3 < m_PostDCTIReg.modePara.nTh1) nP3 = m_PostDCTIReg.modePara.nTh1;if (nP3 > 255) nP3 = 255;

	if (nP1 == m_PostDCTIReg.modePara.nTh0)
		m_PostDCTIReg.modePara.nSlope0 = 0;//0xfff;
	else
		m_PostDCTIReg.modePara.nSlope0 = ((m_PostDCTIReg.modePara.nGain_1 - m_PostDCTIReg.modePara.nGain_0) << 6) / (nP1 - m_PostDCTIReg.modePara.nTh0);

	if (m_PostDCTIReg.modePara.nTh1 == nP3)
		m_PostDCTIReg.modePara.nSlope1 = 0;//0xfff;
	else
		m_PostDCTIReg.modePara.nSlope1 = ((m_PostDCTIReg.modePara.nGain_1 - m_PostDCTIReg.modePara.nGain_2) << 6) / (nP3 - m_PostDCTIReg.modePara.nTh1);
	TRACE("P0=%d,P1=%d,P2=%d,P3=%d\n", m_PostDCTIReg.modePara.nTh0, nP1, m_PostDCTIReg.modePara.nTh1, nP3);*/



	x[0] = 0;
	y[0] = g_pDeringDlg->m_Dering_data.snr_gain1;
	x[1] = nP1;
	y[1] = g_pDeringDlg->m_Dering_data.snr_gain1;
	x[2] = th2;
	y[2] = g_pDeringDlg->m_Dering_data.snr_gain2;
	x[3] = 255;
	y[3] = g_pDeringDlg->m_Dering_data.snr_gain2;



	aPOSTDCTIx[0] = x[0];
	aPOSTDCTIy[0] = y[0];
	aPOSTDCTIx[1] = x[1];
	aPOSTDCTIy[1] = y[1];
	aPOSTDCTIx[2] = x[2];
	aPOSTDCTIy[2] = y[2];
	aPOSTDCTIx[3] = x[3];
	aPOSTDCTIy[3] = y[3];

	//Data_SetValueToDlgItem(0xff,TRUE);
}
void CDeringSubDlg::DrawFG(CMemDCEx& MemDC_IDC_FRAME_POST_DCTI)
{

	int i, j;

	for (i = 0;i < 1;i++)
	{
		int mG0, mG1, mG2, mP0, mP1, mP2, mP3, mS0, mS1;
		
		mG0 = g_pDeringDlg->m_Dering_data.snr_gain1;
		mG1 = g_pDeringDlg->m_Dering_data.snr_gain2;
		mP0 = g_pDeringDlg->m_Dering_data.snr_th1;
		mS0 = g_pDeringDlg->m_Dering_data.snr_slope;

		if (mS0 == 0)
			mP1 = mP0;
		else
			mP1 = getTh2(mG0, mG1, mP0, mS0);


		x[0] = 0;
		y[0] = mG0;
		x[1] = mP0;
		y[1] = mG0;
		x[2] = mP1;
		y[2] = mG1;
		x[3] = 255;
		y[3] = mG1;
	}	


		for (i = 0;i < 4;i++)
		{
			
				if (i < 3)
					MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(x[i], y[i], x[i + 1], y[i + 1], PS_SOLID, 1, c[1]);
				switch (i)
				{
				case 0:
					MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(0, y[i], x[i], y[i], PS_DOT, 1, c[0]);//绢絬-c_gain_0	
					break;
				case 1:
					MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(x[i], y[i], 255, y[i], PS_DOT, 1, c[2]);
				case 2:

				case 3:
					MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(x[i], y[i], 255, y[i], PS_DOT, 1, c[2]);//绢絬-c_gain_2 (x3,y3)-(255,y3)
					break;
				}
			
		}
	
	//-----------------------------------------------------------------------------------
	for (i = 0;i < 4;i++)
	{

		MemDC_IDC_FRAME_POST_DCTI.EllipseValueEx(aPOSTDCTIx[i], aPOSTDCTIy[i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);
		MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(0, aPOSTDCTIy[i], 255, aPOSTDCTIy[i], PS_DOT, 1, RGB(96, 96, 96));

		sprintf(szText, "%3d", aPOSTDCTIy[i]);
		rectText.SetRect(MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(-12, aPOSTDCTIy[i] - 16), MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(10, aPOSTDCTIy[i] + 16));
		MemDC_IDC_FRAME_POST_DCTI.DrawColorText(szText, rectText, DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(0, 255, 0));
		MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(aPOSTDCTIx[i], 0, aPOSTDCTIx[i], aPOSTDCTIy[i], PS_DOT, 1, RGB(96, 96, 96));//a?e?uc_th0	(x0,0)-(x0,y0)
		if (i < 3)
			MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(aPOSTDCTIx[i], aPOSTDCTIy[i], aPOSTDCTIx[i + 1], aPOSTDCTIy[i + 1], PS_SOLID, 2, c[nSharpness_Strength]);//∮⊙?uc_slope0	
		//}
		switch (i)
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

		case 3:
			//sprintf(szText, "nTh_diff1");
			MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(aPOSTDCTIx[i], aPOSTDCTIy[i], 255, aPOSTDCTIy[i], PS_SOLID, 2, c[nSharpness_Strength]);//?i?u-c_gain_2 (x3,y3)-(255,y3)
			break;
		}
		sprintf(szText, "%d", aPOSTDCTIx[i]);
		rectText.SetRect(MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(aPOSTDCTIx[i] - 5, -20), MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(aPOSTDCTIx[i] + 10, 10));
		MemDC_IDC_FRAME_POST_DCTI.DrawColorText(szText, rectText, DT_LEFT | DT_VCENTER | DT_SINGLELINE, c[nSharpness_Strength]);
	}

}
void CDeringSubDlg::DrawBG(CMemDCEx& MemDC_IDC_FRAME_POST_DCTI)
{
	MemDC_IDC_FRAME_POST_DCTI.SetBkMode(TRANSPARENT);
	MemDC_IDC_FRAME_POST_DCTI.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC_IDC_FRAME_POST_DCTI.SetCoord(-20, -20, 280, 280);
	MemDC_IDC_FRAME_POST_DCTI.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(0, 0, 280, 0, PS_SOLID, 2, RGB(96, 96, 96));//x
	MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(0, 0, 0, 280, PS_SOLID, 2, RGB(96, 96, 96));//y
	MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(255, 0, 255, 2, PS_SOLID, 4, RGB(96, 96, 96));//x
	MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(0, 255, 2, 255, PS_SOLID, 2, RGB(96, 96, 96));//y
	sprintf_s(szText, "%d", 255);
	rectText.SetRect(MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(250, -20), MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(260, 10));
	MemDC_IDC_FRAME_POST_DCTI.DrawColorText(szText, rectText, DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255, 0, 0));
	sprintf_s(szText, "%d", 255);
	rectText.SetRect(MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(-12, 255 - 16), MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(10, 255 + 16));
	MemDC_IDC_FRAME_POST_DCTI.DrawColorText(szText, rectText, DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255, 0, 0));

}


void CDeringSubDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (m_rect_POSTDCTI.PtInRect(point))
		SelectPt_POSTDCTI(point);
	CDialog::OnLButtonDown(nFlags, point);
}


void CDeringSubDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (m_bMouseDown_POSTDCTI)
	{
		//UpdateHW();
	}
	//SetValuetoTableVar();
	//Data_SetValueToDlgItem(0xff, TRUE);
	m_bMouseDown_POSTDCTI = FALSE;
	CDialog::OnLButtonUp(nFlags, point);
}


void CDeringSubDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (m_rect_POSTDCTI.PtInRect(point))
		MovePoint(point);
	CDialog::OnMouseMove(nFlags, point);
}
void CDeringSubDlg::SelectPt_POSTDCTI(CPoint point)
{
	CCalcDCValue calcDC(GetDlgItem(IDC_PIC_GAMMAP_CURVE_LINE));
	calcDC.SetCoord(-20, -20, 280, 280);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	int dTolerance = 10;
	TRACE("SelectPt_PREDCTI:(%f,%f)\n", dpoint.x, dpoint.y);
	int i;
	for (i = 0; i < 4; i++)
	{
		if (abs(aPOSTDCTIx[i] - dpoint.x) < dTolerance && abs(aPOSTDCTIy[i] - dpoint.y) < dTolerance)
		{
			m_nPtSel = i;
			m_bMouseDown_POSTDCTI = TRUE;
			TRACE("m_bMouseDownUVCoring = TRUE,m_nPtSel=%d\n", m_nPtSel);
			break;
		}
	}
}
void CDeringSubDlg::DrawCurve()
{
	CMemDCEx MemDC_IDC_FRAME_POST_DCTI(GetDlgItem(IDC_PIC_GAMMAP_CURVE_LINE));
	DrawBG(MemDC_IDC_FRAME_POST_DCTI);
	DrawFG(MemDC_IDC_FRAME_POST_DCTI);
}
void CDeringSubDlg::MovePoint(CPoint point)
{

	CCalcDCValue calcDC(GetDlgItem(IDC_PIC_GAMMAP_CURVE_LINE));
	calcDC.SetCoord(-20, -20, 280, 280);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);


	if (m_bMouseDown_POSTDCTI)
	{

		TRACE("\n..3......dpoint.x=%f,dpoint.y=%f\n", dpoint.x, dpoint.y);

		x[m_nPtSel] = max(0, min(ROUND(dpoint.x), 255));
		y[m_nPtSel] = max(0, min(ROUND(dpoint.y), 255));

		aPOSTDCTIx[m_nPtSel] = max(0, min(ROUND(dpoint.x), 255));
		aPOSTDCTIy[m_nPtSel] = max(0, min(ROUND(dpoint.y), 255));
		ComputeXY();
		UpdateValue();
		//Data_SetValueToDlgItem(0xff, TRUE);
		TRACE("aPREDCTIy[%d]=%d.,dpoint.y=%d....2\n", m_nPtSel, aPOSTDCTIy[m_nPtSel], dpoint.y);
		DrawCurve();
	}
}
void CDeringSubDlg::UpdateValue()
{
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER_SNR_TH1))->SetPos(g_pDeringDlg->m_Dering_data.snr_th1);
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER_SNR_GAIN1))->SetPos(g_pDeringDlg->m_Dering_data.snr_gain1);
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER_SNR_TH2))->SetPos(getTh2(g_pDeringDlg->m_Dering_data.snr_gain1, g_pDeringDlg->m_Dering_data.snr_gain2, g_pDeringDlg->m_Dering_data.snr_th1, g_pDeringDlg->m_Dering_data.snr_slope));
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER_SNR_GAIN2))->SetPos(g_pDeringDlg->m_Dering_data.snr_gain2);
	m_chkEnable.SetCheck(g_pDeringDlg->m_Dering_data.dering_en);
	SetDlgItemInt(IDC_EDIT_VARR_MED_RSH, g_pDeringDlg->m_Dering_data.varr_med_rsh);
	SetDlgItemInt(IDC_EDIT_VARR_SNR_RSH, g_pDeringDlg->m_Dering_data.varr_snr_rsh);
	SetDlgItemInt(IDC_EDIT_CONR_MAX, g_pDeringDlg->m_Dering_data.conr_max);
	SetDlgItemInt(IDC_EDIT_LUMA_AFA, g_pDeringDlg->m_Dering_data.luma_afa);
	SetDlgItemInt(IDC_EDIT_LUMA_SLP, g_pDeringDlg->m_Dering_data.luma_slp);
	SetDlgItemInt(IDC_EDIT_LUMA_MAX, g_pDeringDlg->m_Dering_data.luma_max);
	SetDlgItemInt(IDC_EDIT_LUMA_COR, g_pDeringDlg->m_Dering_data.luma_cor);
	SetDlgItemInt(IDC_EDIT_EDGE_GAIN0, g_pDeringDlg->m_Dering_data.edge_gain0);
	SetDlgItemInt(IDC_EDIT_EDGE_GAIN1, g_pDeringDlg->m_Dering_data.edge_gain1);
	SetDlgItemInt(IDC_EDIT_EDGE_GAIN2, g_pDeringDlg->m_Dering_data.edge_gain2);
	SetDlgItemInt(IDC_EDIT_EDGE_RSH, g_pDeringDlg->m_Dering_data.edge_rsh);
	SetDlgItemInt(IDC_EDIT_EDGE_MAX, g_pDeringDlg->m_Dering_data.edge_max);
	SetDlgItemInt(IDC_EDIT_CSAT_COR, g_pDeringDlg->m_Dering_data.csat_cor);
	SetDlgItemInt(IDC_EDIT_CSAT_GAIN, g_pDeringDlg->m_Dering_data.csat_gain);
	SetDlgItemInt(IDC_EDIT_CSAT_MAX, g_pDeringDlg->m_Dering_data.csat_max);
	SetDlgItemInt(IDC_EDIT_PENALTY_CFG, g_pDeringDlg->m_Dering_data.penalty_config);
	SetDlgItemInt(IDC_EDIT_ALPHA_GAIN, g_pDeringDlg->m_Dering_data.alpha_gain);
	SetDlgItemInt(IDC_EDIT_ALPHA_DBG, g_pDeringDlg->m_Dering_data.alpha_dbg);
	SetDlgItemInt(IDC_EDIT_ALPHA_DBG_TH, g_pDeringDlg->m_Dering_data.alpha_dbg_th);
	SetDlgItemInt(IDC_EDIT_SNR_SEL, g_pDeringDlg->m_Dering_data.snr_sel);
	SetDlgItemInt(IDC_EDIT_MID_PXL, g_pDeringDlg->m_Dering_data.snr_chk_middle_pxl);


}
void CDeringSubDlg::GetDlgItemValue()
{
	g_pDeringDlg->m_Dering_data.snr_th1 = ((CSliderCtrl*)GetDlgItem(IDC_SLIDER_SNR_TH1))->GetPos();
	g_pDeringDlg->m_Dering_data.snr_gain1 = ((CSliderCtrl*)GetDlgItem(IDC_SLIDER_SNR_GAIN1))->GetPos();
	g_pDeringDlg->m_Dering_data.snr_gain2 = ((CSliderCtrl*)GetDlgItem(IDC_SLIDER_SNR_GAIN2))->GetPos();
	g_pDeringDlg->m_Dering_data.snr_slope = getSlope(g_pDeringDlg->m_Dering_data.snr_gain1, g_pDeringDlg->m_Dering_data.snr_gain2, g_pDeringDlg->m_Dering_data.snr_th1, ((CSliderCtrl*)GetDlgItem(IDC_SLIDER_SNR_TH2))->GetPos());
	g_pDeringDlg->m_Dering_data.dering_en = m_chkEnable.GetCheck();
	g_pDeringDlg->m_Dering_data.varr_med_rsh = GetDlgItemInt(IDC_EDIT_VARR_MED_RSH);
    g_pDeringDlg->m_Dering_data.varr_snr_rsh = GetDlgItemInt(IDC_EDIT_VARR_SNR_RSH);
    g_pDeringDlg->m_Dering_data.conr_max = GetDlgItemInt(IDC_EDIT_CONR_MAX);
    g_pDeringDlg->m_Dering_data.luma_afa = GetDlgItemInt(IDC_EDIT_LUMA_AFA);
    g_pDeringDlg->m_Dering_data.luma_slp = GetDlgItemInt(IDC_EDIT_LUMA_SLP);
    g_pDeringDlg->m_Dering_data.luma_max = GetDlgItemInt(IDC_EDIT_LUMA_MAX);
    g_pDeringDlg->m_Dering_data.luma_cor = GetDlgItemInt(IDC_EDIT_LUMA_COR);
    g_pDeringDlg->m_Dering_data.edge_gain0 = GetDlgItemInt(IDC_EDIT_EDGE_GAIN0);
	g_pDeringDlg->m_Dering_data.edge_gain1 = GetDlgItemInt(IDC_EDIT_EDGE_GAIN1);
	g_pDeringDlg->m_Dering_data.edge_gain2 = GetDlgItemInt(IDC_EDIT_EDGE_GAIN2);
	g_pDeringDlg->m_Dering_data.edge_rsh = GetDlgItemInt(IDC_EDIT_EDGE_RSH);
	g_pDeringDlg->m_Dering_data.edge_max = GetDlgItemInt(IDC_EDIT_EDGE_MAX);
	g_pDeringDlg->m_Dering_data.csat_cor = GetDlgItemInt(IDC_EDIT_CSAT_COR);
	g_pDeringDlg->m_Dering_data.csat_gain = GetDlgItemInt(IDC_EDIT_CSAT_GAIN);
	g_pDeringDlg->m_Dering_data.csat_max = GetDlgItemInt(IDC_EDIT_CSAT_MAX);
	g_pDeringDlg->m_Dering_data.penalty_config = GetDlgItemInt(IDC_EDIT_PENALTY_CFG);
	g_pDeringDlg->m_Dering_data.alpha_gain = GetDlgItemInt(IDC_EDIT_ALPHA_GAIN);
	g_pDeringDlg->m_Dering_data.alpha_dbg = GetDlgItemInt(IDC_EDIT_ALPHA_DBG);
	g_pDeringDlg->m_Dering_data.alpha_dbg_th = GetDlgItemInt(IDC_EDIT_ALPHA_DBG_TH);
	g_pDeringDlg->m_Dering_data.snr_sel = GetDlgItemInt(IDC_EDIT_SNR_SEL);
	g_pDeringDlg->m_Dering_data.snr_chk_middle_pxl = GetDlgItemInt(IDC_EDIT_MID_PXL);
}
void CDeringSubDlg::OnDeltaposSpinVarrMedRsh(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码

	if (pNMUpDown->iDelta < 0)
	{
		if (g_pDeringDlg->m_Dering_data.varr_med_rsh < 255){
            g_pDeringDlg->m_Dering_data.varr_med_rsh++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.varr_med_rsh > 0) {
            g_pDeringDlg->m_Dering_data.varr_med_rsh--;
		}
	}
	UpdateValue();
}


void CDeringSubDlg::OnDeltaposSpinVarrSnrRsh(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	if (pNMUpDown->iDelta > 0)
	{
		if (g_pDeringDlg->m_Dering_data.varr_snr_rsh < 255) {
			g_pDeringDlg->m_Dering_data.varr_snr_rsh++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.varr_snr_rsh > 0) {
			g_pDeringDlg->m_Dering_data.varr_snr_rsh--;
		}
	}
	UpdateValue();
}


void CDeringSubDlg::OnDeltaposSpinConrMax(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	if (pNMUpDown->iDelta > 0)
	{
		if (g_pDeringDlg->m_Dering_data.conr_max < 255) {
			g_pDeringDlg->m_Dering_data.conr_max++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.conr_max > 0) {
			g_pDeringDlg->m_Dering_data.conr_max--;
		}
	}
	UpdateValue();
}


void CDeringSubDlg::OnDeltaposSpinLumaAfa(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	if (pNMUpDown->iDelta > 0)
	{
		if (g_pDeringDlg->m_Dering_data.luma_afa < 255) {
			g_pDeringDlg->m_Dering_data.luma_afa++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.luma_afa > 0) {
			g_pDeringDlg->m_Dering_data.luma_afa--;
		}
	}
	UpdateValue();
}


void CDeringSubDlg::OnDeltaposSpinLumaSlp(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	if (pNMUpDown->iDelta > 0)
	{
		if (g_pDeringDlg->m_Dering_data.luma_slp < 255) {
			g_pDeringDlg->m_Dering_data.luma_slp++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.luma_slp > 0) {
			g_pDeringDlg->m_Dering_data.luma_slp--;
		}
	}
	UpdateValue();
}


void CDeringSubDlg::OnDeltaposSpinLumaMax(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	if (pNMUpDown->iDelta > 0)
	{
		if (g_pDeringDlg->m_Dering_data.luma_max < 255) {
			g_pDeringDlg->m_Dering_data.luma_max++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.luma_max > 0) {
			g_pDeringDlg->m_Dering_data.luma_max--;
		}
	}
	UpdateValue();
}


void CDeringSubDlg::OnDeltaposSpinLumaCor(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	if (pNMUpDown->iDelta > 0)
	{
		if (g_pDeringDlg->m_Dering_data.luma_cor < 255) {
			g_pDeringDlg->m_Dering_data.luma_cor++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.luma_cor > 0) {
			g_pDeringDlg->m_Dering_data.luma_cor--;
		}
	}
	UpdateValue();
}


void CDeringSubDlg::OnDeltaposSpinEdgeGain0(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	if (pNMUpDown->iDelta > 0)
	{
		if (g_pDeringDlg->m_Dering_data.edge_gain0 < 255) {
			g_pDeringDlg->m_Dering_data.edge_gain0++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.edge_gain0 > 0) {
			g_pDeringDlg->m_Dering_data.edge_gain0--;
		}
	}
	UpdateValue();
}


void CDeringSubDlg::OnDeltaposSpinEdgeGain1(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	if (pNMUpDown->iDelta > 0)
	{
		if (g_pDeringDlg->m_Dering_data.edge_gain1 < 255) {
			g_pDeringDlg->m_Dering_data.edge_gain1++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.edge_gain1 > 0) {
			g_pDeringDlg->m_Dering_data.edge_gain1--;
		}
	}
	UpdateValue();
}


void CDeringSubDlg::OnDeltaposSpinEdgeGain2(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	if (pNMUpDown->iDelta > 0)
	{
		if (g_pDeringDlg->m_Dering_data.edge_gain2 < 255) {
			g_pDeringDlg->m_Dering_data.edge_gain2++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.edge_gain2 > 0) {
			g_pDeringDlg->m_Dering_data.edge_gain2--;
		}
	}
	UpdateValue();

}


void CDeringSubDlg::OnDeltaposSpinEdgeRsh(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	if (pNMUpDown->iDelta > 0)
	{
		if (g_pDeringDlg->m_Dering_data.edge_rsh < 255) {
			g_pDeringDlg->m_Dering_data.edge_rsh++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.edge_rsh > 0) {
			g_pDeringDlg->m_Dering_data.edge_rsh--;
		}
	}
	UpdateValue();
}


void CDeringSubDlg::OnDeltaposSpinEdgeMax(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	if (pNMUpDown->iDelta > 0)
	{
		if (g_pDeringDlg->m_Dering_data.edge_max < 255) {
			g_pDeringDlg->m_Dering_data.edge_max++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.edge_max > 0) {
			g_pDeringDlg->m_Dering_data.edge_max--;
		}
	}
	UpdateValue();
}


void CDeringSubDlg::OnDeltaposSpinCsatCor(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	if (pNMUpDown->iDelta > 0)
	{
		if (g_pDeringDlg->m_Dering_data.csat_cor < 255) {
			g_pDeringDlg->m_Dering_data.csat_cor++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.csat_cor > 0) {
			g_pDeringDlg->m_Dering_data.csat_cor--;
		}
	}
	UpdateValue();
}


void CDeringSubDlg::OnDeltaposSpinCsatGain(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	if (pNMUpDown->iDelta > 0)
	{
		if (g_pDeringDlg->m_Dering_data.csat_gain < 255) {
			g_pDeringDlg->m_Dering_data.csat_gain++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.csat_gain > 0) {
			g_pDeringDlg->m_Dering_data.csat_gain--;
		}
	}
	UpdateValue();
}


void CDeringSubDlg::OnDeltaposSpinCsatMax(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	if (pNMUpDown->iDelta > 0)
	{
		if (g_pDeringDlg->m_Dering_data.csat_max < 255) {
			g_pDeringDlg->m_Dering_data.csat_max++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.csat_max > 0) {
			g_pDeringDlg->m_Dering_data.csat_max--;
		}
	}
	UpdateValue();
}


void CDeringSubDlg::OnDeltaposSpinConfig(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	if (pNMUpDown->iDelta > 0)
	{
		if (g_pDeringDlg->m_Dering_data.penalty_config < 255) {
			g_pDeringDlg->m_Dering_data.penalty_config++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.penalty_config > 0) {
			g_pDeringDlg->m_Dering_data.penalty_config--;
		}
	}
	UpdateValue();
}


void CDeringSubDlg::OnDeltaposSpinAlphaGain(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	if (pNMUpDown->iDelta > 0)
	{
		if (g_pDeringDlg->m_Dering_data.alpha_gain < 255) {
			g_pDeringDlg->m_Dering_data.alpha_gain++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.alpha_gain > 0) {
			g_pDeringDlg->m_Dering_data.alpha_gain--;
		}
	}
	UpdateValue();
}


void CDeringSubDlg::OnDeltaposSpinAlphaDbg(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	if (pNMUpDown->iDelta > 0)
	{
		if (g_pDeringDlg->m_Dering_data.alpha_dbg < 255) {
			g_pDeringDlg->m_Dering_data.alpha_dbg++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.alpha_dbg > 0) {
			g_pDeringDlg->m_Dering_data.alpha_dbg--;
		}
	}
	UpdateValue();
}


void CDeringSubDlg::OnDeltaposSpinAlphaDbgTh(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	if (pNMUpDown->iDelta > 0)
	{
		if (g_pDeringDlg->m_Dering_data.alpha_dbg_th < 255) {
			g_pDeringDlg->m_Dering_data.alpha_dbg_th++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.alpha_dbg_th > 0) {
			g_pDeringDlg->m_Dering_data.alpha_dbg_th--;
		}
	}
	UpdateValue();
}


void CDeringSubDlg::OnDeltaposSpinSnrSel(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	if (pNMUpDown->iDelta > 0)
	{
		if (g_pDeringDlg->m_Dering_data.snr_sel < 255) {
			g_pDeringDlg->m_Dering_data.snr_sel++;
		}

	}
	else
	{
		if (g_pDeringDlg->m_Dering_data.snr_sel > 0) {
			g_pDeringDlg->m_Dering_data.snr_sel--;
		}
	}
	UpdateValue();
}


void CDeringSubDlg::OnDeltaposSpinMidPxl(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码

	*pResult = 0;
	g_pDeringDlg->m_Dering_data.snr_chk_middle_pxl = !g_pDeringDlg->m_Dering_data.snr_chk_middle_pxl;

	UpdateValue();
}


//void CDeringSubDlg::OnNMCustomdrawSliderSnrTh1(NMHDR* pNMHDR, LRESULT* pResult)
//{
//	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
//	*pResult = 0;
//}


void CDeringSubDlg::OnTRBNThumbPosChangingSliderSnrTh2(NMHDR* pNMHDR, LRESULT* pResult)
{
	// 此功能要求 Windows Vista 或更高版本。
	// _WIN32_WINNT 符号必须 >= 0x0600。
	NMTRBTHUMBPOSCHANGING* pNMTPC = reinterpret_cast<NMTRBTHUMBPOSCHANGING*>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
	g_pDeringDlg->m_Dering_data.snr_slope = getSlope(g_pDeringDlg->m_Dering_data.snr_gain1, g_pDeringDlg->m_Dering_data.snr_gain2, g_pDeringDlg->m_Dering_data.snr_th1, pNMTPC->dwPos);
}


void CDeringSubDlg::OnTRBNThumbPosChangingSliderSnrGain1(NMHDR* pNMHDR, LRESULT* pResult)
{
	// 此功能要求 Windows Vista 或更高版本。
	// _WIN32_WINNT 符号必须 >= 0x0600。
	NMTRBTHUMBPOSCHANGING* pNMTPC = reinterpret_cast<NMTRBTHUMBPOSCHANGING*>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码

	g_pDeringDlg->m_Dering_data.snr_gain1 = pNMTPC->dwPos;
			
	*pResult = 0;
}


void CDeringSubDlg::OnTRBNThumbPosChangingSliderSnrGain2(NMHDR* pNMHDR, LRESULT* pResult)
{
	// 此功能要求 Windows Vista 或更高版本。
	// _WIN32_WINNT 符号必须 >= 0x0600。
	NMTRBTHUMBPOSCHANGING* pNMTPC = reinterpret_cast<NMTRBTHUMBPOSCHANGING*>(pNMHDR);

		
	

	g_pDeringDlg->m_Dering_data.snr_gain2 = pNMTPC->dwPos;
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
}


void CDeringSubDlg::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	g_pDeringDlg->m_Dering_data.snr_gain2 = nPos;
	CDialog::OnVScroll(nSBCode, nPos, pScrollBar);
}
