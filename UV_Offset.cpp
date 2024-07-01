/*
*SPDX-FileContributor:  UV_Offset implementation, modify the read/write register address and function.
*/

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "UV_Offset.h"
#include "UV_Function.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

UV_Offset *g_UV_Offset;
extern UV_Function *g_UV_Function;
extern CFrmConnect *g_CFrmConnect;

/////////////////////////////////////////////////////////////////////////////
// UV_Offset dialog


UV_Offset::UV_Offset(CWnd* pParent /*=NULL*/)
	: CDialog(UV_Offset::IDD, pParent)
{
	//{{AFX_DATA_INIT(UV_Offset)
	m_UVOffsetCbCrSel = -1;
	//}}AFX_DATA_INIT

	g_UV_Offset = (UV_Offset *)this;

	colorref[0] = RGB(0,187,255);
	colorref[1] = RGB(255,0,0);
	colorref[2] = RGB(0,255,0);
}


void UV_Offset::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(UV_Offset)
	DDX_Radio(pDX, IDC_RADIO_UV_OFFSET_CB, m_UVOffsetCbCrSel);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(UV_Offset, CDialog)
	//{{AFX_MSG_MAP(UV_Offset)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// UV_Offset message handlers

BOOL UV_Offset::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	int iSrcIdxSel = g_UV_Function->m_nUV_Function_SrcIdxSel;
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
		case CBN_SELCHANGE:
			if(nCtrlID == IDC_COMBO_UV_OFFSET_METHOD_SELECT)
			{
				g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.m_UVOffsetMethodSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			}
			Draw();
			break;
		case BN_CLICKED:	
			if(nCtrlID == IDC_RADIO_UV_OFFSET_CB || nCtrlID == IDC_RADIO_UV_OFFSET_CR)
			{
				if(nCtrlID == IDC_RADIO_UV_OFFSET_CB)
				{
					m_UVOffsetCbCrSel = UVOffset_CB;	
				}
				else
				{
					m_UVOffsetCbCrSel = UVOffset_CR;	
				}
				Draw();
			}
			if(nCtrlID == IDC_CHECK_UV_OFFSET_EN)
			{
				g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.m_UVOffsetEn = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
			}
			break;
	}

	
	if(g_CFrmConnect->m_bTvConnect && g_UV_Function->m_UV_Function_Sync)
	{
		SetValue();
	}
	return CDialog::OnCommand(wParam, lParam);
}

BOOL UV_Offset::OnInitDialog() 
{
	int iSrcIdxSel = g_UV_Function->m_nUV_Function_SrcIdxSel;
	CDialog::OnInitDialog();
	UpdataFrameValue();
	m_bMouseDown_UV_Offset = FALSE;
	m_UVOffsetCbCrSel = UVOffset_CB;
	m_nUVOffsetPointSel = 0;

	GetDlgItem(IDC_Frame_UV_OFFSET)->GetWindowRect(&m_rect_UVOffset);
	this->ScreenToClient(&m_rect_UVOffset);
	
	((CComboBox*)GetDlgItem(IDC_COMBO_UV_OFFSET_METHOD_SELECT))->SetCurSel(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.m_UVOffsetMethodSel);
	((CButton*)GetDlgItem(IDC_RADIO_UV_OFFSET_CB))->SetCheck(m_UVOffsetCbCrSel == UVOffset_CB);
	((CButton*)GetDlgItem(IDC_RADIO_UV_OFFSET_CR))->SetCheck(m_UVOffsetCbCrSel == UVOffset_CR);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void UV_Offset::UpdataFrameValue(void)
{
	int iSrcIdxSel;
	if(g_UV_Function == NULL)
	{
		iSrcIdxSel = 0;
	}
	else
	{
		iSrcIdxSel = g_UV_Function->m_nUV_Function_SrcIdxSel;
	}

	//Mehtod 1 : only y coordinate
	UVOffsetFrame_y[UVOffset_Method_1][UVOffset_CB][0] = g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_cb[0];
	UVOffsetFrame_y[UVOffset_Method_1][UVOffset_CR][0] = g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_cr[0];

	//Mehtod 2
	UVOffsetFrame_x[UVOffset_Method_2][0] = 0; //x0
	UVOffsetFrame_x[UVOffset_Method_2][1] = g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_lumi_low; //x1
	UVOffsetFrame_x[UVOffset_Method_2][2] = g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_lumi_high; //x2
	//Cb
	UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CB][0] = g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_cb[1]; //y0
	UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CB][1] = g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_cb[1]; //y1 = y0
	UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CB][2] = 0; //y3
	//Cr
	UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CR][0] = g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_cr[1]; //y0
	UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CR][1] = g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_cr[1]; //y1 = y0
	UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CR][2] = 0; //y3

	//Method 3
	UVOffsetFrame_x[UVOffset_Method_3][0] = g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_sat_low_low2; //x0
	UVOffsetFrame_x[UVOffset_Method_3][1] = g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_sat_low_low; //x1
	UVOffsetFrame_x[UVOffset_Method_3][2] = g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_sat_low; //x2
	UVOffsetFrame_x[UVOffset_Method_3][3] = g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_sat_high; //x3
	//Cb
	UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CB][0] = g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_sat_offset_cb; //y0
	UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CB][1] = g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_offset_cb; //y1
	UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CB][2] = g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_offset_cb; //y2
	UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CB][3] = 0; //y3 always = 0 by hw
	//Cr
	UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CR][0] = g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_sat_offset_cr; //y0
	UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CR][1] = g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_offset_cr; //y1
	UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CR][2] = g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_offset_cr; //y2
	UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CR][3] = 0; //y3 always = 0 by hw
	
}

void UV_Offset::Set_LocalVar_to_TableVar(void)
{
	int iSrcIdxSel;	
	if(g_UV_Function == NULL)
	{
		iSrcIdxSel = 0;
	}
	else
	{
		iSrcIdxSel = g_UV_Function->m_nUV_Function_SrcIdxSel;
	}

	//Mehtod 1 : only y coordinate
	g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_cb[0] = UVOffsetFrame_y[UVOffset_Method_1][UVOffset_CB][0];
	g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_cr[0] = UVOffsetFrame_y[UVOffset_Method_1][UVOffset_CR][0];

	//Mehtod 2
	g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_lumi_low = UVOffsetFrame_x[UVOffset_Method_2][1]; //x1
	g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_lumi_high = UVOffsetFrame_x[UVOffset_Method_2][2]; //x2
	//Cb
	g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_cb[1] = UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CB][0]; //y0
	g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_cb[1] = UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CB][1]; //y1 = y0
	
	//Cr
	g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_cr[1] = UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CR][0]; //y0
	g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_cr[1] = UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CR][1]; //y1 = y0

	//Method 3
	g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_sat_low_low2 = UVOffsetFrame_x[UVOffset_Method_3][0]; //x0
	g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_sat_low_low = UVOffsetFrame_x[UVOffset_Method_3][1]; //x1
	g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_sat_low = UVOffsetFrame_x[UVOffset_Method_3][2]; //x2
	g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_off_sat_high = UVOffsetFrame_x[UVOffset_Method_3][3]; //x3
	
	//Cb
	g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_sat_offset_cb = UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CB][0]; //y0
	g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_offset_cb = UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CB][1]; //y1
	g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_offset_cb = UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CB][2]; //y2

	//Cr
	g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_sat_offset_cr = UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CR][0]; //y0
	g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_offset_cr = UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CR][1]; //y1
	g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_offset_cr = UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CR][2]; //y2
	
}

void UV_Offset::UpdateUI()
{
	int iSrcIdxSel = g_UV_Function->m_nUV_Function_SrcIdxSel;
	
	UpdataFrameValue();
	CMemDCEx MemDC_IDC_FRAME_UV_OFFSET(GetDlgItem(IDC_Frame_UV_OFFSET));
	DrawBG(MemDC_IDC_FRAME_UV_OFFSET);
	DrawFG(MemDC_IDC_FRAME_UV_OFFSET);
	((CButton*)GetDlgItem(IDC_CHECK_UV_OFFSET_EN))->SetCheck(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.m_UVOffsetEn);
}

void UV_Offset::OnPaint() 
{
	
	CPaintDC dc(this); // device context for painting

	UpdateUI();
	
	// Do not call CDialog::OnPaint() for painting messages
}

void UV_Offset::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rect_UVOffset.PtInRect(point))
		SelectPt(point);
	
	CDialog::OnLButtonDown(nFlags, point);
}

void UV_Offset::OnLButtonUp(UINT nFlags, CPoint point) 
{
	m_bMouseDown_UV_Offset = FALSE;
	
	CDialog::OnLButtonUp(nFlags, point);
}

void UV_Offset::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (m_rect_UVOffset.PtInRect(point))
		MovePoint(point);	
	
	CDialog::OnMouseMove(nFlags, point);
}

void UV_Offset::SelectPt(CPoint point)
{
	int iSrcIdxSel = g_UV_Function->m_nUV_Function_SrcIdxSel;
	CCalcDCValue calcDC_UVOffset(GetDlgItem(IDC_Frame_UV_OFFSET));
	calcDC_UVOffset.SetCoord(-80, -80, 1050, 1050);
	DPOINT dpoint = calcDC_UVOffset.PointToValue(point, TRUE);
	int dTolerance = 20;
	
	int i;
	if(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.m_UVOffsetMethodSel == UVOffset_Method_1)
	{
		if (abs(UVOffsetFrame_y[UVOffset_Method_1][m_UVOffsetCbCrSel][0]-dpoint.y)<dTolerance)
		{
			m_nUVOffsetPointSel = 0;
			m_bMouseDown_UV_Offset = TRUE;
		}	
	}
	else if(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.m_UVOffsetMethodSel == UVOffset_Method_2)
	{
		if ((abs(UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][0]-dpoint.y) <= dTolerance))
		{
			m_nUVOffsetPointSel = 0;
			m_bMouseDown_UV_Offset = TRUE;
		}		
		
		if (abs(UVOffsetFrame_x[UVOffset_Method_2][1]-dpoint.x)<dTolerance && abs(UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][1]-dpoint.y)<dTolerance)
		{
			m_nUVOffsetPointSel = 1;
			m_bMouseDown_UV_Offset = TRUE;
		}

		if (abs(UVOffsetFrame_x[UVOffset_Method_2][2]-dpoint.x)<dTolerance && abs(UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][2]-dpoint.y)<dTolerance)
		{
			m_nUVOffsetPointSel = 2;
			m_bMouseDown_UV_Offset = TRUE;
		}
	}
	else
	{
		
		for (i = 0; i < 4; i++)
		{
			if (abs(UVOffsetFrame_x[UVOffset_Method_3][i]-dpoint.x)<dTolerance && abs(UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i]-dpoint.y)<dTolerance)
			{
				m_nUVOffsetPointSel = i;
				m_bMouseDown_UV_Offset = TRUE;
			}
		}
	}

}

void UV_Offset::MovePoint(CPoint point)
{	
	int iSrcIdxSel = g_UV_Function->m_nUV_Function_SrcIdxSel;
	CCalcDCValue calcDC_UVOffset(GetDlgItem(IDC_Frame_UV_OFFSET));
	calcDC_UVOffset.SetCoord(-80, -80, 1050, 1050);
	DPOINT dpoint = calcDC_UVOffset.PointToValue(point, TRUE);
	int Xdist, Ydist;

	if(!m_bMouseDown_UV_Offset) 
		return;
		
	if(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.m_UVOffsetMethodSel == UVOffset_Method_1)
	{
		UVOffsetFrame_y[UVOffset_Method_1][m_UVOffsetCbCrSel][0] = max(0, min(ROUND(dpoint.y), 1023));

		
		//Set_LocalVar_to_TableVar();
		//SetValue(IDC_FRAME_PEAK_LTI_PEAKING, NULL);
		Draw();
	}
	else if(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.m_UVOffsetMethodSel == UVOffset_Method_2)
	{
		if(m_nUVOffsetPointSel == 0)
		{
			UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][m_nUVOffsetPointSel] = max(0, min(ROUND(dpoint.y), 1023));
			UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][1] = UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][0]; //y1 = y0
		}

		if(m_nUVOffsetPointSel == 1)
		{
			UVOffsetFrame_x[UVOffset_Method_2][m_nUVOffsetPointSel] = max(0, min(ROUND(dpoint.x), 1023));
			UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][m_nUVOffsetPointSel] = max(0, min(ROUND(dpoint.y), 1023));
			UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][0] = UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][1]; //y0 = y1
		}

		if(m_nUVOffsetPointSel == 2)
		{
			UVOffsetFrame_x[UVOffset_Method_2][m_nUVOffsetPointSel] = max(UVOffsetFrame_x[UVOffset_Method_2][m_nUVOffsetPointSel-1], min(ROUND(dpoint.x), 1023));
			UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][2] = 0;
		}

		//calculate slope
		if(m_UVOffsetCbCrSel == UVOffset_CB)
		{
			Xdist = UVOffsetFrame_x[UVOffset_Method_2][2] - UVOffsetFrame_x[UVOffset_Method_2][1];
			Ydist = UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CB][1];
			g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_slope_maxrgb_cb = CalcSlope(Xdist, Ydist);
		}
		else
		{
			Xdist = UVOffsetFrame_x[UVOffset_Method_2][2] - UVOffsetFrame_x[UVOffset_Method_2][1];
			Ydist = UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CR][1];
			g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_slope_maxrgb_cr = CalcSlope(Xdist, Ydist);
		}
	}
	else
	{
		
		UVOffsetFrame_x[UVOffset_Method_3][m_nUVOffsetPointSel] = max(0, min(ROUND(dpoint.x), 1023)); // memory for the point on the frame

		if(m_nUVOffsetPointSel == 3)
		{
			UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][3] = 0; //y3 always = 0 
		}
		else
		{
			UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][m_nUVOffsetPointSel] = max(0, min(ROUND(dpoint.y), 1023));
		}

		if(m_nUVOffsetPointSel == 1)//point 1 & point 2 share the same y coordinate
		{
			UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][2] = UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][1] ;
		}
		else if(m_nUVOffsetPointSel == 2)
		{
			UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][1]  = UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][2] ;
		}

		if(m_UVOffsetCbCrSel == UVOffset_CB)
		{
			Xdist = UVOffsetFrame_x[UVOffset_Method_3][1] - UVOffsetFrame_x[UVOffset_Method_3][0];
			Ydist = UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CB][1] - UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CB][0];
			g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_slope_sat_cb2 = CalcSlope(Xdist, Ydist);

			Xdist = UVOffsetFrame_x[UVOffset_Method_3][3] - UVOffsetFrame_x[UVOffset_Method_3][2];
			Ydist = UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CB][2];
			g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_slope_sat_cb = CalcSlope(Xdist, Ydist);
		}
		else
		{
			Xdist = UVOffsetFrame_x[UVOffset_Method_3][1] - UVOffsetFrame_x[UVOffset_Method_3][0];
			Ydist = UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CR][1] - UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CR][0];
			g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_slope_sat_cr2 = CalcSlope(Xdist, Ydist);

			Xdist = UVOffsetFrame_x[UVOffset_Method_3][3] - UVOffsetFrame_x[UVOffset_Method_3][2];
			Ydist = UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CR][2];
			g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.uv_slope_sat_cr = CalcSlope(Xdist, Ydist);
		}
	}

	if(g_CFrmConnect->m_bTvConnect && g_UV_Function->m_UV_Function_Sync)
	{	
		SetValue();
	}
	Set_LocalVar_to_TableVar();
	Draw();
}

void UV_Offset::Draw(void) 
{
	CMemDCEx MemDC_IDC_FRAME_UV_OFFSET(GetDlgItem(IDC_Frame_UV_OFFSET));
	DrawBG(MemDC_IDC_FRAME_UV_OFFSET);
	DrawFG(MemDC_IDC_FRAME_UV_OFFSET);
}

void UV_Offset::DrawBG(CMemDCEx &MemDC)
{
	int iSrcIdxSel = g_UV_Function->m_nUV_Function_SrcIdxSel;
	
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(-80, -80, 1050, 1050);
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	MemDC.DrawValueColorLine(0, 0, 1050, 0, PS_SOLID, 2, RGB(96,96,96));//x
	MemDC.DrawValueColorLine(0, 0, 0, 1050, PS_SOLID, 2, RGB(96,96,96));//y
	MemDC.DrawValueColorLine(1050, 0, 1050, 2, PS_SOLID, 4, RGB(96,96,96));//x
	MemDC.DrawValueColorLine(0, 1050, 2, 1050, PS_SOLID, 2, RGB(96,96,96));//y

	if(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.m_UVOffsetMethodSel == UVOffset_Method_1)
	{
		if(m_UVOffsetCbCrSel == UVOffset_CB)
		{
			sprintf(szText, "%s", "cb sel");
		}
		else
		{
			sprintf(szText, "%s", "cr sel");
		}
		rectText.SetRect(MemDC.ValueToPoint(-70, 1020-16), MemDC.ValueToPoint(0, 1020+16));
		MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(96, 96, 96));

		if(m_UVOffsetCbCrSel == UVOffset_CB)
		{
			sprintf(szText, "%s", "cb in");
		}
		else
		{
			sprintf(szText, "%s", "cr in");
		}
		rectText.SetRect(MemDC.ValueToPoint(990, -70), MemDC.ValueToPoint(1040, 0));
		MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(96, 96, 96));
	}
	else if(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.m_UVOffsetMethodSel == UVOffset_Method_2)
	{
		if(m_UVOffsetCbCrSel == UVOffset_CB)
		{
			sprintf(szText, "%s", "uv off cb");
		}
		else
		{
			sprintf(szText, "%s", "uv off cr");
		}
		rectText.SetRect(MemDC.ValueToPoint(10, 1020-16), MemDC.ValueToPoint(110, 1020+16));
		MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(96, 96, 96));

		
		sprintf(szText, "%s", "y in");
		rectText.SetRect(MemDC.ValueToPoint(990, -70), MemDC.ValueToPoint(1040, 0));
		MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(96, 96, 96));
	}
	else
	{
		if(m_UVOffsetCbCrSel == UVOffset_CB)
		{
			sprintf(szText, "%s", "uv off cb");
		}
		else
		{
			sprintf(szText, "%s", "uv off cr");
		}
		rectText.SetRect(MemDC.ValueToPoint(10, 1020-16), MemDC.ValueToPoint(110, 1020+16));
		MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(96, 96, 96));

		
		sprintf(szText, "%s", "SS");
		rectText.SetRect(MemDC.ValueToPoint(990, -70), MemDC.ValueToPoint(1040, 0));
		MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(96, 96, 96));
	}

	
	
}


void UV_Offset::DrawFG(CMemDCEx &MemDC)
{
	int i;
	int iSrcIdxSel = g_UV_Function->m_nUV_Function_SrcIdxSel;

	if(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.m_UVOffsetMethodSel == UVOffset_Method_1)
	{
		if(m_UVOffsetCbCrSel == UVOffset_CB)
		{
			//Cb
			MemDC.DrawValueColorLine(0, UVOffsetFrame_y[UVOffset_Method_1][m_UVOffsetCbCrSel][0], 1023, UVOffsetFrame_y[UVOffset_Method_1][m_UVOffsetCbCrSel][0], PS_SOLID, 2, colorref[m_UVOffsetCbCrSel]);
			//Cr
			MemDC.DrawValueColorLine(0, UVOffsetFrame_y[UVOffset_Method_1][UVOffset_CR][0], 1023, UVOffsetFrame_y[UVOffset_Method_1][UVOffset_CR][0], PS_DOT, 1, colorref[UVOffset_CR]);

			sprintf(szText, "%s", "uv off cb");
			rectText.SetRect(MemDC.ValueToPoint(450, UVOffsetFrame_y[UVOffset_Method_1][m_UVOffsetCbCrSel][0]+12), MemDC.ValueToPoint(550, UVOffsetFrame_y[UVOffset_Method_1][m_UVOffsetCbCrSel][0]+42));
			MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(96, 96, 96));
		}
		else
		{
			//Cb
			MemDC.DrawValueColorLine(0, UVOffsetFrame_y[UVOffset_Method_1][UVOffset_CB][0], 1023, UVOffsetFrame_y[UVOffset_Method_1][UVOffset_CB][0], PS_DOT, 1, colorref[UVOffset_CB]);
			//Cr
			MemDC.DrawValueColorLine(0, UVOffsetFrame_y[UVOffset_Method_1][m_UVOffsetCbCrSel][0], 1023, UVOffsetFrame_y[UVOffset_Method_1][m_UVOffsetCbCrSel][0], PS_SOLID, 2, colorref[m_UVOffsetCbCrSel]);

			sprintf(szText, "%s", "uv off cr");
			rectText.SetRect(MemDC.ValueToPoint(450, UVOffsetFrame_y[UVOffset_Method_1][m_UVOffsetCbCrSel][0]+12), MemDC.ValueToPoint(550, UVOffsetFrame_y[UVOffset_Method_1][m_UVOffsetCbCrSel][0]+42));
			MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(96, 96, 96));
		}

		sprintf(szText, "%3d",UVOffsetFrame_y[UVOffset_Method_1][m_UVOffsetCbCrSel][0]);
		rectText.SetRect(MemDC.ValueToPoint(-12, UVOffsetFrame_y[UVOffset_Method_1][m_UVOffsetCbCrSel][0]+5), MemDC.ValueToPoint(28, UVOffsetFrame_y[UVOffset_Method_1][m_UVOffsetCbCrSel][0]+35));
		MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, colorref[m_UVOffsetCbCrSel]);
	}
	else if(g_UV_Function->m_UvData.uvtable[iSrcIdxSel].uvoffset.m_UVOffsetMethodSel == UVOffset_Method_2)
	{
		if(m_UVOffsetCbCrSel == UVOffset_CB)
		{
			for(i=0;i<3;i++)
			{
				//white point
				if(i !=0)
					MemDC.EllipseValueEx(UVOffsetFrame_x[UVOffset_Method_2][i], UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);
			
				//Cb
				MemDC.DrawValueColorLine(0, UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][0], UVOffsetFrame_x[UVOffset_Method_2][0], UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][0], PS_SOLID, 2, colorref[m_UVOffsetCbCrSel]);
				//Cr
				MemDC.DrawValueColorLine(0, UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CR][0], UVOffsetFrame_x[UVOffset_Method_2][0], UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CR][0], PS_DOT, 1, colorref[UVOffset_CR]);
				
				sprintf(szText, "%3d",UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][i]);
				rectText.SetRect(MemDC.ValueToPoint(-12, UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][i]+5), MemDC.ValueToPoint(28, UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][i]+35));
				MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, colorref[m_UVOffsetCbCrSel]);

				MemDC.DrawValueColorLine(UVOffsetFrame_x[UVOffset_Method_2][i], 0, UVOffsetFrame_x[UVOffset_Method_2][i], UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][i], PS_DOT, 1, RGB(96,96,96)); // h dot lint for point 1

				if(i<2)
				{
					MemDC.DrawValueColorLine(UVOffsetFrame_x[UVOffset_Method_2][i], UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][i], UVOffsetFrame_x[UVOffset_Method_2][i+1], UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][i+1], PS_SOLID, 2, colorref[m_UVOffsetCbCrSel]);
					MemDC.DrawValueColorLine(UVOffsetFrame_x[UVOffset_Method_2][i], UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CR][i], UVOffsetFrame_x[UVOffset_Method_2][i+1], UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CR][i+1], PS_DOT, 1, colorref[UVOffset_CR]);
				}

				if(i >= 1)
				{
					sprintf(szText,"%d",UVOffsetFrame_x[UVOffset_Method_2][i]);
					rectText.SetRect(MemDC.ValueToPoint(UVOffsetFrame_x[UVOffset_Method_2][i]-20, -40), MemDC.ValueToPoint(UVOffsetFrame_x[UVOffset_Method_2][i]+20, -15));
					MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, colorref[m_UVOffsetCbCrSel]);
				}
			}
		}
		else
		{
			for(i=0;i<3;i++)
			{
				//white point
				if(i !=0)
					MemDC.EllipseValueEx(UVOffsetFrame_x[UVOffset_Method_2][i], UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);
			
				//Cb
				MemDC.DrawValueColorLine(0, UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][0], UVOffsetFrame_x[UVOffset_Method_2][0], UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][0], PS_SOLID, 2, colorref[m_UVOffsetCbCrSel]);
				//Cr
				MemDC.DrawValueColorLine(0, UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CB][0], UVOffsetFrame_x[UVOffset_Method_2][0], UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CB][0], PS_DOT, 1, colorref[UVOffset_CB]);
				
				sprintf(szText, "%3d",UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][i]);
				rectText.SetRect(MemDC.ValueToPoint(-12, UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][i]+5), MemDC.ValueToPoint(28, UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][i]+35));
				MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, colorref[m_UVOffsetCbCrSel]);

				MemDC.DrawValueColorLine(UVOffsetFrame_x[UVOffset_Method_2][i], 0, UVOffsetFrame_x[UVOffset_Method_2][i], UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][i], PS_DOT, 1, RGB(96,96,96)); // h dot lint for point 1

				if(i<2)
				{
					MemDC.DrawValueColorLine(UVOffsetFrame_x[UVOffset_Method_2][i], UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][i], UVOffsetFrame_x[UVOffset_Method_2][i+1], UVOffsetFrame_y[UVOffset_Method_2][m_UVOffsetCbCrSel][i+1], PS_SOLID, 2, colorref[m_UVOffsetCbCrSel]);
					MemDC.DrawValueColorLine(UVOffsetFrame_x[UVOffset_Method_2][i], UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CB][i], UVOffsetFrame_x[UVOffset_Method_2][i+1], UVOffsetFrame_y[UVOffset_Method_2][UVOffset_CB][i+1], PS_DOT, 1, colorref[UVOffset_CB]);
				}

				if(i >= 1)
				{
					sprintf(szText,"%d",UVOffsetFrame_x[UVOffset_Method_2][i]);
					rectText.SetRect(MemDC.ValueToPoint(UVOffsetFrame_x[UVOffset_Method_2][i]-20, -40), MemDC.ValueToPoint(UVOffsetFrame_x[UVOffset_Method_2][i]+20, -15));
					MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, colorref[m_UVOffsetCbCrSel]);
				}
			}
		}
	}
	else
	{
		if(m_UVOffsetCbCrSel == UVOffset_CB)
		{
			for(i=0;i<4;i++)
			{
				MemDC.EllipseValueEx(UVOffsetFrame_x[UVOffset_Method_3][i], UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);

				MemDC.DrawValueColorLine(0, UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i], 1050, UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i], PS_DOT, 1, RGB(96,96,96));	

				sprintf(szText, "%3d",UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i]);
				rectText.SetRect(MemDC.ValueToPoint(-12, UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i]+5), MemDC.ValueToPoint(28, UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i]+35));
				MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, colorref[m_UVOffsetCbCrSel]);
				
				MemDC.DrawValueColorLine(UVOffsetFrame_x[UVOffset_Method_3][i], 0, UVOffsetFrame_x[UVOffset_Method_3][i], UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i], PS_DOT, 1, RGB(96,96,96));
				if(i<3)
				{
					MemDC.DrawValueColorLine(UVOffsetFrame_x[UVOffset_Method_3][i], UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i], UVOffsetFrame_x[UVOffset_Method_3][i+1], UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i+1], PS_SOLID, 2, colorref[m_UVOffsetCbCrSel]);
					MemDC.DrawValueColorLine(UVOffsetFrame_x[UVOffset_Method_3][i], UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CR][i], UVOffsetFrame_x[UVOffset_Method_3][i+1], UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CR][i+1], PS_DOT, 1, colorref[UVOffset_CR]);
				}

				switch(i)
				{
				case 0:
					MemDC.DrawValueColorLine(0, UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i], UVOffsetFrame_x[UVOffset_Method_3][i], UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i], PS_SOLID, 1, colorref[m_UVOffsetCbCrSel]);
					MemDC.DrawValueColorLine(0, UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CR][i], UVOffsetFrame_x[UVOffset_Method_3][i], UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CR][i], PS_DOT, 1, colorref[UVOffset_CR]);
					break;
				case 1:
				case 2:
					break;
				case 3:
					//sprintf(szText, "nTh_diff1");
					MemDC.DrawValueColorLine(UVOffsetFrame_x[UVOffset_Method_3][i], UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i], 1050, UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i], PS_SOLID, 2, colorref[m_UVOffsetCbCrSel]);
					MemDC.DrawValueColorLine(UVOffsetFrame_x[UVOffset_Method_3][i], UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CR][i], 1050, UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CR][i], PS_DOT, 1, colorref[UVOffset_CR]);
					break;
				}
				
				sprintf(szText,"%d",UVOffsetFrame_x[UVOffset_Method_3][i]);
				rectText.SetRect(MemDC.ValueToPoint(UVOffsetFrame_x[UVOffset_Method_3][i]-20, -40), MemDC.ValueToPoint(UVOffsetFrame_x[UVOffset_Method_3][i]+20, -15));
				MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, colorref[m_UVOffsetCbCrSel]);
			}

			
		}
		else
		{
			for(i=0;i<4;i++)
			{
				MemDC.EllipseValueEx(UVOffsetFrame_x[UVOffset_Method_3][i], UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);
				
				MemDC.DrawValueColorLine(0, UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i], 1050, UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i], PS_DOT, 1, RGB(96,96,96));	
				sprintf(szText, "%3d",UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i]);
				rectText.SetRect(MemDC.ValueToPoint(-12, UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i]+5), MemDC.ValueToPoint(28, UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i]+35));
				MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, colorref[m_UVOffsetCbCrSel]);
				
				MemDC.DrawValueColorLine(UVOffsetFrame_x[UVOffset_Method_3][i], 0, UVOffsetFrame_x[UVOffset_Method_3][i], UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i], PS_DOT, 1, RGB(96,96,96));
				if(i<3)
				{
					MemDC.DrawValueColorLine(UVOffsetFrame_x[UVOffset_Method_3][i], UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i], UVOffsetFrame_x[UVOffset_Method_3][i+1], UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i+1], PS_SOLID, 2, colorref[m_UVOffsetCbCrSel]);
					MemDC.DrawValueColorLine(UVOffsetFrame_x[UVOffset_Method_3][i], UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CB][i], UVOffsetFrame_x[UVOffset_Method_3][i+1], UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CB][i+1], PS_DOT, 1, colorref[UVOffset_CB]);
				}

				switch(i)
				{
				case 0:
					MemDC.DrawValueColorLine(0, UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i], UVOffsetFrame_x[UVOffset_Method_3][i], UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i], PS_SOLID, 1, colorref[m_UVOffsetCbCrSel]);
					MemDC.DrawValueColorLine(0, UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CB][i], UVOffsetFrame_x[UVOffset_Method_3][i], UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CB][i], PS_DOT, 1, colorref[UVOffset_CB]);
					break;
				case 1:
				case 2:
					break;
				case 3:
					//sprintf(szText, "nTh_diff1");
					MemDC.DrawValueColorLine(UVOffsetFrame_x[UVOffset_Method_3][i], UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i], 1050, UVOffsetFrame_y[UVOffset_Method_3][m_UVOffsetCbCrSel][i], PS_SOLID, 2, colorref[m_UVOffsetCbCrSel]);
					MemDC.DrawValueColorLine(UVOffsetFrame_x[UVOffset_Method_3][i], UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CB][i], 1050, UVOffsetFrame_y[UVOffset_Method_3][UVOffset_CB][i], PS_DOT, 1, colorref[UVOffset_CB]);
					break;
				}
				
				sprintf(szText,"%d",UVOffsetFrame_x[UVOffset_Method_3][i]);
				rectText.SetRect(MemDC.ValueToPoint(UVOffsetFrame_x[UVOffset_Method_3][i]-20, -40), MemDC.ValueToPoint(UVOffsetFrame_x[UVOffset_Method_3][i]+20, -15));
				MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, colorref[m_UVOffsetCbCrSel]);
			}
			
		}
		
	
		
	}
}

int UV_Offset::CalcSlope(int Xdist, int Ydist)
{
	if(Xdist>0)
	{
		return (Ydist*1024)/Xdist;
	}
	else
	{
		return 0;
	}
}

void UV_Offset::SetValue(void)
{
 
}

void UV_Offset::GetValue(void) 
{
	UpdateUI();
}
