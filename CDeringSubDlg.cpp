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
	return th1 +  (64 * (gain1 - gain2)) / slope;
}
static int getSlope(int gain1, int gain2, int th1, int th2) {
	if (th2 <= th1) return 0;
	return ((gain1 - gain2) * 64 )/ (th2 - th1);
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
	DDX_Control(pDX, IDC_SCROLLBAR_SNR_TH2, m_ScTh2);
}


BEGIN_MESSAGE_MAP(CDeringSubDlg, CDialog)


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
	ON_WM_HSCROLL()
	ON_EN_CHANGE(IDC_EDIT_VARR_MED_RSH, &CDeringSubDlg::OnEnChangeEditVarrMedRsh)
	ON_EN_CHANGE(IDC_EDIT_VARR_SNR_RSH, &CDeringSubDlg::OnEnChangeEditVarrSnrRsh)
	ON_EN_CHANGE(IDC_EDIT_CONR_MAX, &CDeringSubDlg::OnEnChangeEditConrMax)
	ON_EN_CHANGE(IDC_EDIT_LUMA_AFA, &CDeringSubDlg::OnEnChangeEditLumaAfa)
	ON_EN_CHANGE(IDC_EDIT_LUMA_SLP, &CDeringSubDlg::OnEnChangeEditLumaSlp)
	ON_EN_CHANGE(IDC_EDIT_LUMA_MAX, &CDeringSubDlg::OnEnChangeEditLumaMax)
	ON_EN_CHANGE(IDC_EDIT_LUMA_COR, &CDeringSubDlg::OnEnChangeEditLumaCor)
	ON_EN_CHANGE(IDC_EDIT_EDGE_GAIN0, &CDeringSubDlg::OnEnChangeEditEdgeGain0)
	ON_EN_CHANGE(IDC_EDIT_EDGE_GAIN1, &CDeringSubDlg::OnEnChangeEditEdgeGain1)
	ON_EN_CHANGE(IDC_EDIT_EDGE_GAIN2, &CDeringSubDlg::OnEnChangeEditEdgeGain2)
	ON_EN_CHANGE(IDC_EDIT_EDGE_RSH, &CDeringSubDlg::OnEnChangeEditEdgeRsh)
	ON_EN_CHANGE(IDC_EDIT_EDGE_MAX, &CDeringSubDlg::OnEnChangeEditEdgeMax)
	ON_EN_CHANGE(IDC_EDIT_CSAT_COR, &CDeringSubDlg::OnEnChangeEditCsatCor)
	ON_EN_CHANGE(IDC_EDIT_CSAT_GAIN, &CDeringSubDlg::OnEnChangeEditCsatGain)
	ON_EN_CHANGE(IDC_EDIT_CSAT_MAX, &CDeringSubDlg::OnEnChangeEditCsatMax)
	ON_EN_CHANGE(IDC_EDIT_PENALTY_CFG, &CDeringSubDlg::OnEnChangeEditPenaltyCfg)
	ON_EN_CHANGE(IDC_EDIT_ALPHA_GAIN, &CDeringSubDlg::OnEnChangeEditAlphaGain)
	ON_EN_CHANGE(IDC_EDIT_ALPHA_DBG, &CDeringSubDlg::OnEnChangeEditAlphaDbg)
	ON_EN_CHANGE(IDC_EDIT_ALPHA_DBG_TH, &CDeringSubDlg::OnEnChangeEditAlphaDbgTh)
	ON_EN_CHANGE(IDC_EDIT_SNR_SEL, &CDeringSubDlg::OnEnChangeEditSnrSel)
	ON_EN_CHANGE(IDC_EDIT_MID_PXL, &CDeringSubDlg::OnEnChangeEditMidPxl)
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
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_TH1))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_TH2))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_GAIN1))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_GAIN2))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_SLOPE))->SetScrollRange(0, 4095);
   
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
	ComputeXY();
	DrawCurve();
}


void CDeringSubDlg::ComputeXY()
{
	int i, j;


		int mG0, mG1, mG2, mP0, mP1, mP2, mP3, mS0, mS1;

		mG0 = g_pDeringDlg->m_Dering_data.snr_gain1;
		mG1 = g_pDeringDlg->m_Dering_data.snr_gain2;
		mP0 = g_pDeringDlg->m_Dering_data.snr_th1;
		mS0 = g_pDeringDlg->m_Dering_data.snr_slope;
		mP1 = m_ScTh2.GetScrollPos();


		x[0] = 0;
		y[0] = mG0;
		x[1] = mP0;
		y[1] = mG0;
		x[2] = mP1;
		y[2] = mG1;
		x[3] = 255;
		y[3] = mG1;
	

	//Data_SetValueToDlgItem(0xff,TRUE);
}
void CDeringSubDlg::DrawFG(CMemDCEx& MemDC_IDC_FRAME_POST_DCTI)
{

	

		MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(x[0], y[0], x[1], y[1], PS_SOLID, 3, c[1]);
		MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(x[1], y[1], x[2], y[2], PS_SOLID, 3, c[1]);
		MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(x[2], y[2], x[3], y[3], PS_SOLID, 3, c[1]);


		MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(x[1], 0, x[ 1], y[ 1], PS_DOT, 1, c[2]);

		MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(x[2], 0, x[2], y[2], PS_DOT, 1, c[2]);
		MemDC_IDC_FRAME_POST_DCTI.DrawValueColorLine(0, y[2], x[2], y[2], PS_DOT, 1, c[2]);
		sprintf_s(szText, "%d", y[1]);
		rectText.SetRect(MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(-12, y[1] - 16), MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(10, y[1] + 16));
		MemDC_IDC_FRAME_POST_DCTI.DrawColorText(szText, rectText, DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255, 0, 0));
		sprintf_s(szText, "%d", y[2]);
		rectText.SetRect(MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(-12, y[2] - 16), MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(10, y[2] + 16));
		MemDC_IDC_FRAME_POST_DCTI.DrawColorText(szText, rectText, DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255, 0, 0));


		sprintf_s(szText, "%d", x[1]);
		rectText.SetRect(MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(x[1],- 16), MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(x[1]+10, 0));
		MemDC_IDC_FRAME_POST_DCTI.DrawColorText(szText, rectText, DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255, 0, 0));
		sprintf_s(szText, "%d", x[2]);
		rectText.SetRect(MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(x[2], - 16), MemDC_IDC_FRAME_POST_DCTI.ValueToPoint(x[2]+10,0));
		MemDC_IDC_FRAME_POST_DCTI.DrawColorText(szText, rectText, DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255, 0, 0));
	//-----------------------------------------------------------------------------------
	/*for (i = 0;i < 4;i++)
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
	}*/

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
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_TH1))->SetScrollPos(g_pDeringDlg->m_Dering_data.snr_th1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_TH2))->SetScrollPos(getTh2(g_pDeringDlg->m_Dering_data.snr_gain1, g_pDeringDlg->m_Dering_data.snr_gain2, g_pDeringDlg->m_Dering_data.snr_th1, g_pDeringDlg->m_Dering_data.snr_slope));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_GAIN1))->SetScrollPos(g_pDeringDlg->m_Dering_data.snr_gain1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_GAIN2))->SetScrollPos(g_pDeringDlg->m_Dering_data.snr_gain2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_SLOPE))->SetScrollPos(g_pDeringDlg->m_Dering_data.snr_slope);
	SetDlgItemInt(IDC_EDIT_SNR_GAIN1, g_pDeringDlg->m_Dering_data.snr_gain1);
	SetDlgItemInt(IDC_EDIT_SNR_GAIN2, g_pDeringDlg->m_Dering_data.snr_gain2);
	SetDlgItemInt(IDC_EDIT_SNR_TH1, g_pDeringDlg->m_Dering_data.snr_th1);
	SetDlgItemInt(IDC_EDIT_SNR_TH2, ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_TH2))->GetScrollPos());
	SetDlgItemInt(IDC_EDIT_SNR_SLOPE, g_pDeringDlg->m_Dering_data.snr_slope);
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



	// 如果 Th2 是由 Slope 决定的（即 Th2 是只读结果），则需要同步更新 Th2 Slider
	// 但根据现有代码，Th2 似乎是一个可拖动的点，Slope 是结果。
	// 如果需求是“拖动 Th2 改变 Slope”，则上述逻辑正确。
	// 如果需求是“拖动 Slope 改变 Th2”，则需要在 Slope ScrollBar 的消息中处理。
	// 此处假设 Th2 是独立控制点，Slope 是派生值。

	ComputeXY();
	DrawCurve();
}
void CDeringSubDlg::GetDlgItemValue()
{
	g_pDeringDlg->m_Dering_data.snr_th1 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_TH1))->GetScrollPos();
	g_pDeringDlg->m_Dering_data.snr_gain1 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_GAIN1))->GetScrollPos();
	g_pDeringDlg->m_Dering_data.snr_gain2 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_GAIN2))->GetScrollPos();
	g_pDeringDlg->m_Dering_data.snr_slope = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_SLOPE))->GetScrollPos();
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
	if (pNMUpDown->iDelta < 0)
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
	if (pNMUpDown->iDelta < 0)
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
	if (pNMUpDown->iDelta < 0)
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
	if (pNMUpDown->iDelta < 0)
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
	if (pNMUpDown->iDelta < 0)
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
	if (pNMUpDown->iDelta < 0)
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
	if (pNMUpDown->iDelta < 0)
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
	if (pNMUpDown->iDelta < 0)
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
	if (pNMUpDown->iDelta < 0)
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
	if (pNMUpDown->iDelta < 0)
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
	if (pNMUpDown->iDelta < 0)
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
	if (pNMUpDown->iDelta < 0)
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
	if (pNMUpDown->iDelta < 0)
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
	if (pNMUpDown->iDelta < 0)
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
	if (pNMUpDown->iDelta < 0)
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
	if (pNMUpDown->iDelta < 0)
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
	if (pNMUpDown->iDelta < 0)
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
	if (pNMUpDown->iDelta < 0)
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


void CDeringSubDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	int iPos = pScrollBar->GetScrollPos();
	int iID = pScrollBar->GetDlgCtrlID();

	switch (nSBCode)
	{
	case SB_LINERIGHT:
	case SB_PAGERIGHT:
		iPos += 1;
		break;
	case SB_LINELEFT:
	case SB_PAGELEFT:
		iPos -= 1;
		break;
	case SB_THUMBTRACK:
		iPos = nPos;
		break;
	case SB_ENDSCROLL:
		break;
	default:
		break;
	}

	// 获取当前其他相关控件的值，用于后续校验
	CScrollBar* pScTh1 = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_TH1);
	CScrollBar* pScGain1 = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_GAIN1);
	CScrollBar* pScGain2 = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_GAIN2);
	CScrollBar* pScTh2 = (CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_TH2);
	int curTh1 = pScTh1 ? pScTh1->GetScrollPos() : g_pDeringDlg->m_Dering_data.snr_th1;
	int curGain1 = pScGain1 ? pScGain1->GetScrollPos() : g_pDeringDlg->m_Dering_data.snr_gain1;
	int curGain2 = pScGain2 ? pScGain2->GetScrollPos() : g_pDeringDlg->m_Dering_data.snr_gain2;
	int curTh2 = m_ScTh2.GetScrollPos();
	pScrollBar->SetScrollPos(iPos);
	int nValue = pScrollBar->GetScrollPos();
	int latestGain1 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_GAIN1))->GetScrollPos();
	char szText[32];
	sprintf(szText, "%d", nValue);
	
	switch (iID)
	{
	case IDC_SCROLLBAR_SNR_TH1:
		// 约束：Th1 <= Th2
		// 获取当前 Th2 的位置
		curTh2 = m_ScTh2.GetScrollPos();
		if (nValue > curTh2) {
			nValue = curTh2; // 如果 Th1 超过 Th2，强制限制为 Th2
			pScrollBar->SetScrollPos(nValue);
			sprintf(szText, "%d", nValue);
		}
		g_pDeringDlg->m_Dering_data.snr_th1 = nValue;
		SetDlgItemText(IDC_EDIT_SNR_TH1, szText);
		break;

	case IDC_SCROLLBAR_SNR_TH2:
		// 约束：Th2 >= Th1
		// 注意：这里使用 curTh1 (可能是刚更新过的)
		if (nValue < curTh1) {
			nValue = curTh1; // 如果 Th2 小于 Th1，强制限制为 Th1
			pScrollBar->SetScrollPos(nValue);
			sprintf(szText, "%d", nValue);
		}
		// Th2 通常不直接存储到结构体，而是作为计算 Slope 的参数，或者通过 getTh2 反推
		// 这里主要更新界面显示，实际逻辑依赖 Slope 计算
		SetDlgItemText(IDC_EDIT_SNR_TH2, szText);
		break;

	case IDC_SCROLLBAR_SNR_GAIN1:
		// 约束：Gain1 >= Gain2
		if (nValue < curGain2) {
			nValue = curGain2;
			pScrollBar->SetScrollPos(nValue);
			sprintf(szText, "%d", nValue);
		}
		g_pDeringDlg->m_Dering_data.snr_gain1 = nValue;
		SetDlgItemText(IDC_EDIT_SNR_GAIN1, szText);
		break;

	case IDC_SCROLLBAR_SNR_GAIN2:
		// 约束：Gain2 <= Gain1
		// 重新获取 Gain1 的最新位置，防止同步问题

		if (nValue > latestGain1) {
			nValue = latestGain1;
			pScrollBar->SetScrollPos(nValue);
			sprintf(szText, "%d", nValue);
		}
		g_pDeringDlg->m_Dering_data.snr_gain2 = nValue;
		SetDlgItemText(IDC_EDIT_SNR_GAIN2, szText);
		break;

	default:
		break;
	}

	// 统一计算 Slope 和更新相关显示
	// 获取最新的 Th2 位置（可能已被校验修改）
	int finalTh2 = m_ScTh2.GetScrollPos();
	int finalTh1 = g_pDeringDlg->m_Dering_data.snr_th1;
	int finalGain1 = g_pDeringDlg->m_Dering_data.snr_gain1;
	int finalGain2 = g_pDeringDlg->m_Dering_data.snr_gain2;

	// 计算 Slope: slope = (gain1 - gain2) * 64 / (th2 - th1)
	// 注意：如果 th2 == th1，getSlope 返回 0
	int calculatedSlope = getSlope(finalGain1, finalGain2, finalTh1, finalTh2);

	// 限制 Slope 范围 [0, 4095]
	if (calculatedSlope < 0) calculatedSlope = 0;
	if (calculatedSlope > 4095) calculatedSlope = 4095;

	g_pDeringDlg->m_Dering_data.snr_slope = calculatedSlope;

	// 更新 Slope 控件
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_SLOPE))->SetScrollPos(calculatedSlope);
	SetDlgItemInt(IDC_EDIT_SNR_SLOPE, calculatedSlope);

	// 如果 Th2 是由 Slope 决定的（即 Th2 是只读结果），则需要同步更新 Th2 Slider
	// 但根据现有代码，Th2 似乎是一个可拖动的点，Slope 是结果。
	// 如果需求是“拖动 Th2 改变 Slope”，则上述逻辑正确。
	// 如果需求是“拖动 Slope 改变 Th2”，则需要在 Slope ScrollBar 的消息中处理。
	// 此处假设 Th2 是独立控制点，Slope 是派生值。

	ComputeXY();
	DrawCurve();

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

/*

void CDeringSubDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	int iPos = pScrollBar->GetScrollPos();
	int iID = pScrollBar->GetDlgCtrlID();

	switch (nSBCode)
	{
	case SB_LINERIGHT:
	case SB_PAGERIGHT:
		iPos += 1;
		break;
	case SB_LINELEFT:
	case SB_PAGELEFT:
		iPos -= 1;
		break;
	case SB_THUMBTRACK:
		iPos = nPos;
		break;
	case SB_ENDSCROLL:
		break;
	default:
		;
	}
	pScrollBar->SetScrollPos(iPos);
	int nValue = pScrollBar->GetScrollPos();

	// 更新对应的EDIT控件

    // 更新对应的EDIT控件
	int currentGain1 = g_pDeringDlg->m_Dering_data.snr_gain1;
	int currentGain2 = g_pDeringDlg->m_Dering_data.snr_gain2;
    UINT nEditID = 0;
	char szText[32];
	sprintf(szText, "%d", nValue);
	switch (iID) {
	case IDC_SCROLLBAR_SNR_TH1:
		g_pDeringDlg->m_Dering_data.snr_th1 = nValue;
		if (nValue >= m_ScTh2.GetScrollPos()) {
			nValue = m_ScTh2.GetScrollPos();
			sprintf(szText, "%d", nValue);
			pScrollBar->SetScrollPos(nValue);
		}
		SetDlgItemText(IDC_EDIT_SNR_TH1, szText);
		break;
	case IDC_SCROLLBAR_SNR_TH2:

		SetDlgItemText(IDC_EDIT_SNR_TH2, szText);
		//g_pDeringDlg->m_Dering_data.snr_gain1 = nValue;
		break;
	case IDC_SCROLLBAR_SNR_GAIN1:
		if (nValue < g_pDeringDlg->m_Dering_data.snr_gain1) {
			nValue = g_pDeringDlg->m_Dering_data.snr_gain2+1;
			pScrollBar->SetScrollPos(nValue);
			sprintf(szText, "%d", nValue);
		}
		g_pDeringDlg->m_Dering_data.snr_gain1 = nValue;
		SetDlgItemText(IDC_EDIT_SNR_GAIN1, szText);
		break;
	case IDC_SCROLLBAR_SNR_GAIN2:
		if (nValue >= g_pDeringDlg->m_Dering_data.snr_gain1) {
			nValue = g_pDeringDlg->m_Dering_data.snr_gain1;
			pScrollBar->SetScrollPos(g_pDeringDlg->m_Dering_data.snr_gain1);
			sprintf(szText, "%d", nValue);
		}
		g_pDeringDlg->m_Dering_data.snr_gain2 = nValue;
		SetDlgItemText(IDC_EDIT_SNR_GAIN2, szText);
		break;
	}

	g_pDeringDlg->m_Dering_data.snr_slope = getSlope(g_pDeringDlg->m_Dering_data.snr_gain1,
		g_pDeringDlg->m_Dering_data.snr_gain2,
		g_pDeringDlg->m_Dering_data.snr_th1,
		m_ScTh2.GetScrollPos());
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SNR_SLOPE))->SetScrollPos(g_pDeringDlg->m_Dering_data.snr_slope);
	SetDlgItemInt(IDC_EDIT_SNR_SLOPE, g_pDeringDlg->m_Dering_data.snr_slope);
	ComputeXY();
	DrawCurve();
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}
*/
void CDeringSubDlg::setEditRange(UINT nID, int nMin, int nMax) {
	CString strValue;
	CEdit* m_edit = (CEdit*)GetDlgItem(nID);
	m_edit->GetWindowText(strValue);

	// 如果输入为空，直接返回
	if (strValue.IsEmpty())
		return;

	// 2. 将文本转换为整数（可以根据需要改为浮点数）
	int nValue = _ttoi(strValue);


	// 3. 检查范围
	if (nValue < nMin || nValue > nMax)
	{
		// 方式A：弹出警告（可能过于频繁）
		// AfxMessageBox(_T("请输入 10 到 100 之间的整数！"));

		// 方式B：自动修正为边界值（更友好）
		// 这里简单地将值裁剪到范围内并更新控件
		nValue = max(nMin, min(nMax, nValue));
		strValue.Format(_T("%d"), nValue);
		m_edit->SetWindowText(strValue);

		// 将光标移到末尾，方便用户继续编辑
		m_edit->SetSel(strValue.GetLength(), strValue.GetLength());
	}
}
void CDeringSubDlg::OnEnChangeEditVarrMedRsh()
{
	setEditRange( IDC_EDIT_VARR_MED_RSH, 0, 15);
}


void CDeringSubDlg::OnEnChangeEditVarrSnrRsh()
{
	// *_varr_penalty_snr_rsh: [0, 15]
	setEditRange(IDC_EDIT_VARR_SNR_RSH, 0, 15);
}

void CDeringSubDlg::OnEnChangeEditConrMax()
{
	// *_conr_penalty_max: [0, 255]
	setEditRange(IDC_EDIT_CONR_MAX, 0, 255);
}

void CDeringSubDlg::OnEnChangeEditLumaAfa()
{
	// *_luma_penalty_afa: [0, 7]
	setEditRange(IDC_EDIT_LUMA_AFA, 0, 7);
}

void CDeringSubDlg::OnEnChangeEditLumaSlp()
{
	// *_luma_penalty_slp: [0, 255]
	setEditRange(IDC_EDIT_LUMA_SLP, 0, 255);
}

void CDeringSubDlg::OnEnChangeEditLumaMax()
{
	// *_luma_penalty_max: [0, 255]
	setEditRange(IDC_EDIT_LUMA_MAX, 0, 255);
}

void CDeringSubDlg::OnEnChangeEditLumaCor()
{
	// *_luma_penalty_cor: [0, 255]
	setEditRange(IDC_EDIT_LUMA_COR, 0, 255);
}

void CDeringSubDlg::OnEnChangeEditEdgeGain0()
{
	// *_edge_penalty_gain0: [0, 15]
	setEditRange(IDC_EDIT_EDGE_GAIN0, 0, 15);
}

void CDeringSubDlg::OnEnChangeEditEdgeGain1()
{
	// *_edge_penalty_gain1: [0, 15]
	setEditRange(IDC_EDIT_EDGE_GAIN1, 0, 15);
}

void CDeringSubDlg::OnEnChangeEditEdgeGain2()
{
	// *_edge_penalty_gain2: [0, 15]
	setEditRange(IDC_EDIT_EDGE_GAIN2, 0, 15);
}

void CDeringSubDlg::OnEnChangeEditEdgeRsh()
{
	// *_edge_penalty_rsh: [0, 15]
	setEditRange(IDC_EDIT_EDGE_RSH, 0, 15);
}

void CDeringSubDlg::OnEnChangeEditEdgeMax()
{
	// *_edge_penalty_max: [0, 255]
	setEditRange(IDC_EDIT_EDGE_MAX, 0, 255);
}

void CDeringSubDlg::OnEnChangeEditCsatCor()
{
	// *_csat_penalty_cor: [0, 255]
	setEditRange(IDC_EDIT_CSAT_COR, 0, 255);
}

void CDeringSubDlg::OnEnChangeEditCsatGain()
{
	// *_csat_penalty_gain: [0, 15]
	setEditRange(IDC_EDIT_CSAT_GAIN, 0, 15);
}

void CDeringSubDlg::OnEnChangeEditCsatMax()
{
	// *_csat_penalty_max: [0, 255]
	setEditRange(IDC_EDIT_CSAT_MAX, 0, 255);
}

void CDeringSubDlg::OnEnChangeEditPenaltyCfg()
{
	// *_penalty_config: [0, 31]
	setEditRange(IDC_EDIT_PENALTY_CFG, 0, 31);
}

void CDeringSubDlg::OnEnChangeEditAlphaGain()
{
	// *_alpha_gain: [0, 255]
	setEditRange(IDC_EDIT_ALPHA_GAIN, 0, 255);
}

void CDeringSubDlg::OnEnChangeEditAlphaDbg()
{
	// *_alpha_dbg: [0, 15]
	setEditRange(IDC_EDIT_ALPHA_DBG, 0, 15);
}

void CDeringSubDlg::OnEnChangeEditAlphaDbgTh()
{
	// *_alpha_ebg_th (alpha_dbg_th): [0, 255]
	setEditRange(IDC_EDIT_ALPHA_DBG_TH, 0, 255);
}

void CDeringSubDlg::OnEnChangeEditSnrSel()
{
	// *_snr_sel: [0, 3]
	setEditRange(IDC_EDIT_SNR_SEL, 0, 3);
}

void CDeringSubDlg::OnEnChangeEditMidPxl()
{
	// *_snr_chk_middle_pxl: [0, 1]
	// 注意：这是一个布尔值，通常用 CheckBox，如果是 Edit 则限制为 0 或 1
	setEditRange(IDC_EDIT_MID_PXL, 0, 1);
}


