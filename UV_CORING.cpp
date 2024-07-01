/*
*SPDX-FileContributor:  UV_CORING implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "UV_CORING.h"
#include "UV_Function.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// UV_CORING dialog
UV_CORING *g_pUV_CORING;

extern UV_Function *g_UV_Function;
extern CFrmConnect *g_CFrmConnect;

void UV_CORING::DrawBG(CMemDCEx &MemDC)
{
	
	char szText_x[100];
	CRect rectText;
	MemDC.SetCoord(cX0, cY0, cX1, cY1);
	MemDC.SetTextColor(RGB(255,0,0));
	MemDC.DrawValueColorLine(0, 0, 0, 30, PS_SOLID, 2, RGB(96,96,96));
	MemDC.DrawValueColorLine(0, 0, 30, 0, PS_SOLID, 2, RGB(96,96,96));
	int i;
	for(i=0;i<=28;i+=4)
	{	
		MemDC.DrawValueColorLine( i, 0,  i, 0.5, PS_SOLID, 2, RGB(96,96,96));
		MemDC.DrawValueColorLine( 0, i,  0.5, i, PS_SOLID, 2, RGB(96,96,96));
		sprintf_s(szText_x, "%d", i);
		if(i>0)
		rectText.SetRect(MemDC.ValueToPoint(i-0.2, -11), MemDC.ValueToPoint(i+1, 10));
		MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,255,255));
	}
		sprintf_s(szText_x, "Sati");
		rectText.SetRect(MemDC.ValueToPoint(30, -10.5), MemDC.ValueToPoint(31, 10));
		MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
		sprintf_s(szText_x, "Sato");
		rectText.SetRect(MemDC.ValueToPoint(-1, -10.5+30), MemDC.ValueToPoint(1, 10+30));
		MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
}

void UV_CORING::Draw_UV_Coring_Curve()
{
	int iSrcIdxSel = g_UV_Function->m_nUV_Function_SrcIdxSel;
//	if (m_bPreventDraw) return;
	int i;
	CString strText;
	CPoint pt;
	char szText_x[100];
	CRect rectText;
	CMemDCEx MemDC(GetDlgItem(IDC_Frame_UV_CORING));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	//MemDC.SetCoord(m_rectUV_Coring.left, m_rectUV_Coring.top, m_rectUV_Coring.right, m_rectUV_Coring.bottom);
	MemDC.SetCoord(cX0, cY0, cX1, cY1);
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	DrawBG(MemDC);
	uv_coring_param* pUvcoring = &(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring);
	for (i = 0; i < 7; i++)
	{

		MemDC.EllipseValueEx((i+1)*4, pUvcoring->uv_coring_sat[m_bSatIndex][i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);

		if(i==0)
		MemDC.DrawValueColorLine(0, 0, (i+1)*4, pUvcoring->uv_coring_sat[m_bSatIndex][i], PS_SOLID, 2, RGB(0,120,120));
		if(i) 
		{
			MemDC.DrawValueColorLine(i*4, pUvcoring->uv_coring_sat[m_bSatIndex][i-1], (i+1)*4, pUvcoring->uv_coring_sat[m_bSatIndex][i], PS_SOLID, 2, RGB(0,120,120));	
		}
		switch(i)
		{
		case 0:
			sprintf_s(szText_x, "a");
			break;
		case 1:
			sprintf_s(szText_x, "b");
			break;
		case 2:
			sprintf_s(szText_x, "c");
			break;
		case 3:
			sprintf_s(szText_x, "d");
			break;
		case 4:
			sprintf_s(szText_x, "e");
			break;
		case 5:
			sprintf_s(szText_x, "f");
			break;
		case 6:
			sprintf_s(szText_x, "g");
			MemDC.DrawValueColorLine(0, pUvcoring->uv_coring_sat[m_bSatIndex][i], (i+1)*4, pUvcoring->uv_coring_sat[m_bSatIndex][i], PS_DASH, 0.2, RGB(245,245,245));
			break;
		}
			rectText.SetRect(MemDC.ValueToPoint(((i+1)*4-1), -8+pUvcoring->uv_coring_sat[m_bSatIndex][i]), MemDC.ValueToPoint(((i+1)*4+1), 10+pUvcoring->uv_coring_sat[m_bSatIndex][i]));
			MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(0,255,255));
			sprintf_s(szText_x, "%d",pUvcoring->uv_coring_sat[m_bSatIndex][i]);
			rectText.SetRect(MemDC.ValueToPoint(((i+1)*4), -8+pUvcoring->uv_coring_sat[m_bSatIndex][i]), MemDC.ValueToPoint(((i+1)*4+1), 10+pUvcoring->uv_coring_sat[m_bSatIndex][i]));
			MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
	}//~for

	//lo, hi, lo1, hi1
	if(m_bSatIndex == UVCORING_SAT_1)
	{
		sprintf_s(szText_x, "SAT 1");
		rectText.SetRect(MemDC.ValueToPoint(14, 31), MemDC.ValueToPoint(18, 30));
		MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
	}
	else if(m_bSatIndex == UVCORING_SAT_2)
	{
		sprintf_s(szText_x, "SAT 2");
		rectText.SetRect(MemDC.ValueToPoint(14, 31), MemDC.ValueToPoint(18, 30));
		MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
	}
	else if(m_bSatIndex == UVCORING_SAT_3)
	{
		sprintf_s(szText_x, "SAT 3");
		rectText.SetRect(MemDC.ValueToPoint(14, 31), MemDC.ValueToPoint(18, 30));
		MemDC.DrawColorText(szText_x,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
	}

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_a))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][0]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_b))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][1]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_c))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][2]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_d))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][3]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_e))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][4]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_f))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][5]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_g))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][6]);
}

UV_CORING::UV_CORING(CWnd* pParent /*=NULL*/)
	: CDialog(UV_CORING::IDD, pParent)
{
	int i, uv_doring_defaultvalue;
	g_pUV_CORING = (UV_CORING *)this;

	//uv_doring_defaultvalue = 0xE6290644;//default value = 4, 8, 12, 16, 20,24,28
	cX0=-5;
	cY0=-5;
	cX1=32;
	cY1=32;
	//{{AFX_DATA_INIT(UV_CORING)
	m_bCheck_UVCoringEn = FALSE;
	//}}AFX_DATA_INIT
}


void UV_CORING::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(UV_CORING)
	DDX_Check(pDX, IDC_CHECK_UVCoring_en, m_bCheck_UVCoringEn);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(UV_CORING, CDialog)
	//{{AFX_MSG_MAP(UV_CORING)
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_HSCROLL()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// UV_CORING message handlers

BOOL UV_CORING::OnInitDialog() 
{
	int iSrcIdxSel = g_UV_Function->m_nUV_Function_SrcIdxSel;

	CDialog::OnInitDialog();
	//CDialog::OnInitDialog();
	GetDlgItem(IDC_Frame_UV_CORING)->GetWindowRect(&m_rectUV_Coring);
	this->ScreenToClient(&m_rectUV_Coring);
	m_bMouseDownUVCoring=FALSE;
	m_nPtSel=0;
	m_bSatIndex = UVCORING_SAT_1;
	uv_coring_param* pUvcoring = &(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_a))->SetScrollRange(0, 7, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_b))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_c))->SetScrollRange(0, 31, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_d))->SetScrollRange(0, 31, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_e))->SetScrollRange(0, 31, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_f))->SetScrollRange(0, 31, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_g))->SetScrollRange(0, 31, TRUE);
	
	((CButton*)GetDlgItem(IDC_CHECK_UVCoring_en))->SetCheck(pUvcoring->uv_coring_en);
	((CButton*)GetDlgItem(IDC_CHECK_UVCORING_OPT))->SetCheck(pUvcoring->uv_coring_opt);
	
	SetDlgItemInt(IDC_UV_CORING_A, pUvcoring->uv_coring_sat[m_bSatIndex][0]);
	SetDlgItemInt(IDC_UV_CORING_B, pUvcoring->uv_coring_sat[m_bSatIndex][1]);
	SetDlgItemInt(IDC_UV_CORING_C, pUvcoring->uv_coring_sat[m_bSatIndex][2]);
	SetDlgItemInt(IDC_UV_CORING_D, pUvcoring->uv_coring_sat[m_bSatIndex][3]);
	SetDlgItemInt(IDC_UV_CORING_E, pUvcoring->uv_coring_sat[m_bSatIndex][4]);
	SetDlgItemInt(IDC_UV_CORING_F, pUvcoring->uv_coring_sat[m_bSatIndex][5]);
	SetDlgItemInt(IDC_UV_CORING_G, pUvcoring->uv_coring_sat[m_bSatIndex][6]);
	SetDlgItemInt(IDC_EDIT_UV_CORING_LUMA_TH_LO, pUvcoring->luma_th_lo[0]);
	SetDlgItemInt(IDC_EDIT_UV_CORING_LUMA_TH_LO_1, pUvcoring->luma_th_lo[1]);
	SetDlgItemInt(IDC_EDIT_UV_CORING_LUMA_TH_HI, pUvcoring->luma_th_hi[0]);
	SetDlgItemInt(IDC_EDIT_UV_CORING_LUMA_TH_HI_1, pUvcoring->luma_th_hi[1]);
	SetDlgItemInt(IDC_EDIT_UV_CORING_BLEND_SLOPE, pUvcoring->luma_blend_slope[0]);
	SetDlgItemInt(IDC_EDIT_UV_CORING_BLEND_SLOPE_1, pUvcoring->luma_blend_slope[1]);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_a))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][0]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_b))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][1]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_c))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][2]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_d))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][3]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_e))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][4]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_f))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][5]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_g))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][6]);

	((CButton*)GetDlgItem(IDC_UVCORING_SAT1))->SetCheck(m_bSatIndex == UVCORING_SAT_1);
	((CButton*)GetDlgItem(IDC_UVCORING_SAT2))->SetCheck(m_bSatIndex == UVCORING_SAT_2);
	((CButton*)GetDlgItem(IDC_UVCORING_SAT3))->SetCheck(m_bSatIndex == UVCORING_SAT_3);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void UV_CORING::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
		Draw_UV_Coring_Curve();
	
	// Do not call CDialog::OnPaint() for painting messages
}

void UV_CORING::SelectPt_UV_Coring(CPoint point)
{
	uv_coring_param* pUvcoring = &(g_UV_Function->m_UvData.uvtable[g_UV_Function->m_nUV_Function_SrcIdxSel].uvcoring);
	
	CCalcDCValue calcDC(GetDlgItem(IDC_Frame_UV_CORING));
	calcDC.SetCoord(cX0, cY0, cX1, cY1);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	int dTolerance = 2;

	//DSSHARPDKBASE *dsshrpdkBase = &m_dsshrpdkData[m_nSrcSelect];
	
	int i;
	for (i = 0; i < 6; i++) //HW ask not to adjust 7th point 
	{
		if (abs(((i+1)*4)-dpoint.x)<dTolerance && abs(pUvcoring->uv_coring_sat[m_bSatIndex][i]-dpoint.y)<dTolerance)
		{
			m_nPtSel = i;
			m_bMouseDownUVCoring = TRUE;
			break;
		}
	}
}

void UV_CORING::UpdateUI()
{
	char szText[32];
	int iSrcIdxSel = g_UV_Function->m_nUV_Function_SrcIdxSel;
	uv_coring_param* pUvcoring = &(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring);
	((CButton*)GetDlgItem(IDC_UVCORING_SAT1))->SetCheck(m_bSatIndex == UVCORING_SAT_1);
	((CButton*)GetDlgItem(IDC_UVCORING_SAT2))->SetCheck(m_bSatIndex == UVCORING_SAT_2);
	((CButton*)GetDlgItem(IDC_UVCORING_SAT3))->SetCheck(m_bSatIndex == UVCORING_SAT_3);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_a))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][0]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_b))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][1]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_c))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][2]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_d))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][3]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_e))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][4]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_f))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][5]);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_g))->SetScrollPos(pUvcoring->uv_coring_sat[m_bSatIndex][6]);
	SetDlgItemInt(IDC_UV_CORING_A, pUvcoring->uv_coring_sat[m_bSatIndex][0]);
	SetDlgItemInt(IDC_UV_CORING_B, pUvcoring->uv_coring_sat[m_bSatIndex][1]);
	SetDlgItemInt(IDC_UV_CORING_C, pUvcoring->uv_coring_sat[m_bSatIndex][2]);
	SetDlgItemInt(IDC_UV_CORING_D, pUvcoring->uv_coring_sat[m_bSatIndex][3]);
	SetDlgItemInt(IDC_UV_CORING_E, pUvcoring->uv_coring_sat[m_bSatIndex][4]);
	SetDlgItemInt(IDC_UV_CORING_F, pUvcoring->uv_coring_sat[m_bSatIndex][5]);
	SetDlgItemInt(IDC_UV_CORING_G, pUvcoring->uv_coring_sat[m_bSatIndex][6]);
	SetDlgItemInt(IDC_EDIT_UV_CORING_LUMA_TH_LO, pUvcoring->luma_th_lo[0]);
	SetDlgItemInt(IDC_EDIT_UV_CORING_LUMA_TH_LO_1, pUvcoring->luma_th_lo[1]);
	SetDlgItemInt(IDC_EDIT_UV_CORING_LUMA_TH_HI, pUvcoring->luma_th_hi[0]);
	SetDlgItemInt(IDC_EDIT_UV_CORING_LUMA_TH_HI_1, pUvcoring->luma_th_hi[1]);
	sprintf_s(szText, "%d", pUvcoring->luma_blend_slope[0]);
	SetDlgItemText(IDC_EDIT_UV_CORING_BLEND_SLOPE, szText);
	sprintf_s(szText, "%d", pUvcoring->luma_blend_slope[1]);
	SetDlgItemText(IDC_EDIT_UV_CORING_BLEND_SLOPE_1, szText);
	((CButton*)GetDlgItem(IDC_CHECK_UVCoring_en))->SetCheck(pUvcoring->uv_coring_en); //
	((CButton*)GetDlgItem(IDC_CHECK_UVCORING_OPT))->SetCheck(pUvcoring->uv_coring_opt);
	Draw_UV_Coring_Curve();
}


void UV_CORING::SetValue()
{
	//if(!g_CFrmConnect->m_bTvConnect)
	//{
	//	AfxMessageBox("Please connect TV first.");
	//	return;
	//}
	//int iSrcIdxSel = g_UV_Function->m_nUV_Function_SrcIdxSel;
	//uv_coring* pUvcoring = &(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring);

	//int uv1 = pUvcoring->uv_coring_sat[UVCORING_SAT_1][0]+(pUvcoring->uv_coring_sat[UVCORING_SAT_1][1]<<3)+(pUvcoring->uv_coring_sat[UVCORING_SAT_1][2]<<7)+(pUvcoring->uv_coring_sat[UVCORING_SAT_1][3]<<12)+(pUvcoring->uv_coring_sat[UVCORING_SAT_1][4]<<17)+(pUvcoring->uv_coring_sat[UVCORING_SAT_1][5]<<22)+(pUvcoring->uv_coring_sat[UVCORING_SAT_1][6]<<27);
	//int uv2 = pUvcoring->uv_coring_sat[UVCORING_SAT_2][0]+(pUvcoring->uv_coring_sat[UVCORING_SAT_2][1]<<3)+(pUvcoring->uv_coring_sat[UVCORING_SAT_2][2]<<7)+(pUvcoring->uv_coring_sat[UVCORING_SAT_2][3]<<12)+(pUvcoring->uv_coring_sat[UVCORING_SAT_2][4]<<17)+(pUvcoring->uv_coring_sat[UVCORING_SAT_2][5]<<22)+(pUvcoring->uv_coring_sat[UVCORING_SAT_2][6]<<27);
	//int uv3 = pUvcoring->uv_coring_sat[UVCORING_SAT_3][0]+(pUvcoring->uv_coring_sat[UVCORING_SAT_3][1]<<3)+(pUvcoring->uv_coring_sat[UVCORING_SAT_3][2]<<7)+(pUvcoring->uv_coring_sat[UVCORING_SAT_3][3]<<12)+(pUvcoring->uv_coring_sat[UVCORING_SAT_3][4]<<17)+(pUvcoring->uv_coring_sat[UVCORING_SAT_3][5]<<22)+(pUvcoring->uv_coring_sat[UVCORING_SAT_3][6]<<27);
 //	g_CFrmConnect->WriteByteByAddr(reg_uv_coring_en, (g_CFrmConnect->ReadByteByAddr(reg_uv_coring_en) & 0xfb) + pUvcoring->uv_coring_en<<2);
	//g_CFrmConnect->WriteByteByAddr(reg_uv_coring_en, (g_CFrmConnect->ReadByteByAddr(reg_uv_coring_en) & 0xdf) + pUvcoring->uv_coring_opt<<5);
 //	g_CFrmConnect->WriteRegByAddr(reg_uv_coring_1,uv1);
 //	g_CFrmConnect->WriteRegByAddr(reg_uv_coring_2, uv2);
 //	g_CFrmConnect->WriteRegByAddr(reg_uv_coring_3, uv3);
 //	g_CFrmConnect->WriteByteByAddr(reg_uv_coring_lu_th_lo, pUvcoring->luma_th_lo[0]);
 //	g_CFrmConnect->WriteByteByAddr(reg_uv_coring_lu_th_hi, pUvcoring->luma_th_hi[0]);
 //	g_CFrmConnect->WriteByteByAddr(reg_uv_coring_lu_th_lo1, pUvcoring->luma_th_lo[1]);
 //	g_CFrmConnect->WriteByteByAddr(reg_uv_coring_lu_th_hi1, pUvcoring->luma_th_hi[1]);
 //	g_CFrmConnect->WriteRegByAddr(reg_uv_coring_blend_slope, (g_CFrmConnect->ReadRegByAddr(reg_uv_coring_blend_slope)&0xff800000) + pUvcoring->uv_coring_param[6]);
 //	g_CFrmConnect->WriteRegByAddr(reg_uv_coring_blend_slope_1, (g_CFrmConnect->ReadRegByAddr(reg_uv_coring_blend_slope_1)&0xff800000) + pUvcoring->uv_coring_param[7]);
}

void UV_CORING::GetValue() 
{	
 //	if(!g_CFrmConnect->m_bTvConnect)
 // 	{
 // 		AfxMessageBox("Please connect TV first.");
 // 		return;
 // 	}
 //	int iSrcIdxSel = g_UV_Function->m_nUV_Function_SrcIdxSel;
	//uv_coring* pUvcoring = &(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring);
 //	pUvcoring->uv_coring_en = (g_CFrmConnect->ReadByteByAddr(reg_uv_coring_en)&0x4)>>2;
 //	pUvcoring->uv_coring_opt =(g_CFrmConnect->ReadByteByAddr(reg_uv_coring_en)&0x20)>>5;
 //	
	//int nUVCoring_1 = g_CFrmConnect->ReadRegByAddr(reg_uv_coring_1);
 //	int nUVCoring_2 = g_CFrmConnect->ReadRegByAddr(reg_uv_coring_2);
 //	int nUVCoring_3 = g_CFrmConnect->ReadRegByAddr(reg_uv_coring_3);
 //
 //	pUvcoring->luma_th_lo[0] = g_CFrmConnect->ReadByteByAddr(reg_uv_coring_lu_th_lo);
 //	pUvcoring->luma_th_hi[0] = g_CFrmConnect->ReadByteByAddr(reg_uv_coring_lu_th_hi);
 //	pUvcoring->luma_th_lo[1] = g_CFrmConnect->ReadByteByAddr(reg_uv_coring_lu_th_lo1);
 //	pUvcoring->luma_th_hi[1] = g_CFrmConnect->ReadByteByAddr(reg_uv_coring_lu_th_hi1);
 //	pUvcoring->uv_coring_param[6] = g_CFrmConnect->ReadRegByAddr(reg_uv_coring_blend_slope)&0x7FFFFF ;
 //	pUvcoring->uv_coring_param[7]= g_CFrmConnect->ReadRegByAddr(reg_uv_coring_blend_slope_1)&0x7FFFFF ;
 //	
	////Compute uv_coring_sat
 //	pUvcoring->uv_coring_sat[UVCORING_SAT_1][0] = nUVCoring_1&0x7;//a--[02:00]			3bits
	//pUvcoring->uv_coring_sat[UVCORING_SAT_1][1] = nUVCoring_1&0xf;//b--[06:03]		4bits
	//pUvcoring->uv_coring_sat[UVCORING_SAT_1][2] = nUVCoring_1&0x1f;//c--[11:07]		5bits
	//pUvcoring->uv_coring_sat[UVCORING_SAT_1][3] = nUVCoring_1&0x1f;//d---[16:12]	5bits
	//pUvcoring->uv_coring_sat[UVCORING_SAT_1][4] = nUVCoring_1&0x1f;//e----[21:17]	5bits
	//pUvcoring->uv_coring_sat[UVCORING_SAT_1][5] = nUVCoring_1&0x1f;//f----[26:22]	5bits
	//pUvcoring->uv_coring_sat[UVCORING_SAT_1][6] = nUVCoring_1&0x1f;//g----[31:27]	5bits

	//pUvcoring->uv_coring_sat[UVCORING_SAT_2][0]=nUVCoring_2&0x7;//a--[02:00]			3bits
	//pUvcoring->uv_coring_sat[UVCORING_SAT_2][1]=(nUVCoring_2>>3)&0xf;//b--[06:03]		4bits
	//pUvcoring->uv_coring_sat[UVCORING_SAT_2][2]=(nUVCoring_2>>7)&0x1f;//c--[11:07]		5bits
	//pUvcoring->uv_coring_sat[UVCORING_SAT_2][3]=(nUVCoring_2>>12)&0x1f;//d---[16:12]	5bits
	//pUvcoring->uv_coring_sat[UVCORING_SAT_2][4]=(nUVCoring_2>>17)&0x1f;//e----[21:17]	5bits
	//pUvcoring->uv_coring_sat[UVCORING_SAT_2][5]=(nUVCoring_2>>22)&0x1f;//f----[26:22]	5bits
	//pUvcoring->uv_coring_sat[UVCORING_SAT_2][6]=(nUVCoring_2>>27)&0x1f;//g----[31:27]	5bits

	//pUvcoring->uv_coring_sat[UVCORING_SAT_3][0]=nUVCoring_3&0x7;//a--[02:00]			3bits
	//pUvcoring->uv_coring_sat[UVCORING_SAT_3][1]=(nUVCoring_3>>3)&0xf;//b--[06:03]		4bits
	//pUvcoring->uv_coring_sat[UVCORING_SAT_3][2]=(nUVCoring_3>>7)&0x1f;//c--[11:07]		5bits
	//pUvcoring->uv_coring_sat[UVCORING_SAT_3][3]=(nUVCoring_3>>12)&0x1f;//d---[16:12]	5bits
	//pUvcoring->uv_coring_sat[UVCORING_SAT_3][4]=(nUVCoring_3>>17)&0x1f;//e----[21:17]	5bits
	//pUvcoring->uv_coring_sat[UVCORING_SAT_3][5]=(nUVCoring_3>>22)&0x1f;//f----[26:22]	5bits
	//pUvcoring->uv_coring_sat[UVCORING_SAT_3][6]=(nUVCoring_3>>27)&0x1f;//g----[31:27]	5bits

	//UpdateUI();
}

void UV_CORING::MovePoint(CPoint point)
{
	int iSrcIdxSel = g_UV_Function->m_nUV_Function_SrcIdxSel;
	CCalcDCValue calcDC(GetDlgItem(IDC_Frame_UV_CORING));
	calcDC.SetCoord(cX0, cY0, cX1, cY1);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	int maxvalue;

	switch(m_nPtSel)
	{
	case 0:	
			maxvalue=7;
			break;
	case 1:
			maxvalue=15;
			break;
	default:
			maxvalue=31;
	break;
	}

	if (m_bMouseDownUVCoring)
	{		
		g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][m_nPtSel] = max(0, min(ROUND(dpoint.y), 1023));
		if(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][m_nPtSel]>maxvalue) g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][m_nPtSel]=maxvalue;		
		UpdateUI();
		//SetUVCoringValue();
	}
}

void UV_CORING::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (m_rectUV_Coring.PtInRect(point))
		MovePoint(point);	
	
	CDialog::OnMouseMove(nFlags, point);
}

void UV_CORING::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rectUV_Coring.PtInRect(point))
		SelectPt_UV_Coring(point);
	
	CDialog::OnLButtonDown(nFlags, point);
}

void UV_CORING::OnLButtonUp(UINT nFlags, CPoint point) 
{
	m_bMouseDownUVCoring = FALSE;
	
	CDialog::OnLButtonUp(nFlags, point);
}

void UV_CORING::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int iSrcIdxSel = g_UV_Function->m_nUV_Function_SrcIdxSel;
	int iPos = pScrollBar->GetScrollPos();
	int iID = pScrollBar->GetDlgCtrlID();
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
	iPos = pScrollBar->GetScrollPos();
	switch(pScrollBar->GetDlgCtrlID())
	{
	case IDC_SCROLLBAR_a://((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CLIP_MODE))->SetScrollRange(0, 3, TRUE);
			g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][0]=iPos;
			SetDlgItemInt(IDC_UV_CORING_A, g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][0]);
		break;
	case IDC_SCROLLBAR_b:
			g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][1]=iPos;
			SetDlgItemInt(IDC_UV_CORING_B, g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][1]);
		break;
	case IDC_SCROLLBAR_c: //IDC_EDIT_SHOOT_TAP, m_ShootTap
			g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][2]=iPos;
			SetDlgItemInt(IDC_UV_CORING_C, g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][2]);
		break;
	case IDC_SCROLLBAR_d:
			g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][3]=iPos;
			SetDlgItemInt(IDC_UV_CORING_D, g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][3]);
			break;
	case IDC_SCROLLBAR_e:
			g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][4]=iPos;
			SetDlgItemInt(IDC_UV_CORING_E, g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][4]);
			break;
	case IDC_SCROLLBAR_f:
			g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][5]=iPos;
			SetDlgItemInt(IDC_UV_CORING_F, g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][5]);
			break;
	case IDC_SCROLLBAR_g:
			g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][6]=iPos;
			SetDlgItemInt(IDC_UV_CORING_G,g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][6]);
			break;
	default:
		break;
	
	}	
	//SetUVCoringValue();
	UpdateUI();
	
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

int UV_CORING::CalcSlope(int hi, int lo)
{
	if(hi != lo)
	{
		return (((1024*1000) / (hi - lo)) * 1024)/1000;
	}
	else
		return 0;
}
BOOL UV_CORING::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	int iSrcIdxSel = g_UV_Function->m_nUV_Function_SrcIdxSel;

	switch (wNotify)
	{
	case EN_CHANGE:	
		switch(nCtrlID)
		{
			case IDC_EDIT_UV_CORING_LUMA_TH_LO:
				g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_th_lo[0] = GetDlgItemInt(IDC_EDIT_UV_CORING_LUMA_TH_LO);
				LIMIT_RANGE(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_th_lo[0], 0, 255);
				g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_blend_slope[0] = CalcSlope(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_th_hi[0], g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_th_lo[0]);
				break;	
			case IDC_EDIT_UV_CORING_LUMA_TH_HI:
				g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_th_hi[0] = GetDlgItemInt(IDC_EDIT_UV_CORING_LUMA_TH_HI);
				LIMIT_RANGE(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_th_hi[0], 0, 255);
				g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_blend_slope[0] = CalcSlope(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_th_hi[0], g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_th_lo[0]);
				break;
			case IDC_EDIT_UV_CORING_LUMA_TH_LO_1:
				g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_th_lo[1] = GetDlgItemInt(IDC_EDIT_UV_CORING_LUMA_TH_LO_1);
				LIMIT_RANGE(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_th_lo[1], 0, 255);
				g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_blend_slope[1] = CalcSlope(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_th_hi[1], g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_th_lo[1]);
				break;
			case IDC_EDIT_UV_CORING_LUMA_TH_HI_1:
				g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_th_hi[1] = GetDlgItemInt(IDC_EDIT_UV_CORING_LUMA_TH_HI_1);
				LIMIT_RANGE(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_th_hi[1], 0, 255);
				g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_blend_slope[1] = CalcSlope(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_th_hi[1], g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.luma_th_lo[1]);
				break;
			case IDC_UV_CORING_A:
				g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][0] = GetDlgItemInt(IDC_UV_CORING_A);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_a))->SetScrollPos(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][0]);
				break;
			case IDC_UV_CORING_B:
				g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][1] = GetDlgItemInt(IDC_UV_CORING_B);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_b))->SetScrollPos(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][1]);
				break;
			case IDC_UV_CORING_C:
				g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][2] = GetDlgItemInt(IDC_UV_CORING_C);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_c))->SetScrollPos(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][2]);
				break;
			case IDC_UV_CORING_D:
				g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][3] = GetDlgItemInt(IDC_UV_CORING_D);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_d))->SetScrollPos(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][3]);
				break;
			case IDC_UV_CORING_E:
				g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][4] = GetDlgItemInt(IDC_UV_CORING_E);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_e))->SetScrollPos(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][4]);
				break;
			case IDC_UV_CORING_F:
				g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][5] = GetDlgItemInt(IDC_UV_CORING_F);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_f))->SetScrollPos(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][5]);
				break;
			case IDC_UV_CORING_G:
				g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][6] = GetDlgItemInt(IDC_UV_CORING_G);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_g))->SetScrollPos(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][6]);
				break;
		}

		if(g_CFrmConnect->m_bTvConnect && g_UV_Function->m_UV_Function_Sync)
		{
			SetValue();
		}
		break;
	case BN_CLICKED:
		if(nCtrlID==IDC_CHECK_UVCoring_en)
		{
			g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_en =((CButton*)GetDlgItem(IDC_CHECK_UVCoring_en))->GetCheck();
			if(g_CFrmConnect->m_bTvConnect && g_UV_Function->m_UV_Function_Sync)
			{
				g_CFrmConnect->WriteByteByAddr(reg_uv_coring_en,(g_CFrmConnect->ReadByteByAddr(reg_uv_coring_en)& 0xfb)+(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_en<<2));
			}
		}
		else if(nCtrlID==IDC_CHECK_UVCORING_OPT)
		{
			g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_opt=((CButton*)GetDlgItem(IDC_CHECK_UVCORING_OPT))->GetCheck();
			
			if(g_UV_Function->m_UV_Function_Sync)
			{
				g_CFrmConnect->WriteByteByAddr(reg_uv_coring_en,((g_CFrmConnect->ReadByteByAddr(reg_uv_coring_en)&0xDF))+(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_opt<<5));
			}
		}
		else if(nCtrlID == IDC_UVCORING_SAT1 || nCtrlID == IDC_UVCORING_SAT2 || nCtrlID == IDC_UVCORING_SAT3)
		{
			if(nCtrlID == IDC_UVCORING_SAT1)
			{
				m_bSatIndex = UVCORING_SAT_1;	
			}
			else if(nCtrlID == IDC_UVCORING_SAT2)
			{
				m_bSatIndex = UVCORING_SAT_2;	
			}
			else
			{
				m_bSatIndex = UVCORING_SAT_3;
			}
			
			UpdateUI();
		}
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void UV_CORING::ComputeUVCoring()
{
	
}
BOOL UV_CORING::PreTranslateMessage(MSG* pMsg) 
{
	int iSrcIdxSel = g_UV_Function->m_nUV_Function_SrcIdxSel;
	if(pMsg->wParam==VK_RETURN)
	{
		g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][0]=GetDlgItemInt(IDC_UV_CORING_A);
		g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][1]=GetDlgItemInt(IDC_UV_CORING_B);
		g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][2]=GetDlgItemInt(IDC_UV_CORING_C);
		g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][3]=GetDlgItemInt(IDC_UV_CORING_D);
		g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][4]=GetDlgItemInt(IDC_UV_CORING_E);
		g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][5]=GetDlgItemInt(IDC_UV_CORING_F);
		g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvcoring.uv_coring_sat[m_bSatIndex][6]=GetDlgItemInt(IDC_UV_CORING_G);
		UpdateData(TRUE);
		UpdateUI();
		return true;
	}
	return CDialog::PreTranslateMessage(pMsg);
}

