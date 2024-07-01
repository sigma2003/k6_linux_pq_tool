/*
*SPDX-FileContributor:  LUTLUMASAT implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "LUTLUMA_SAT.h"
#include "CColorlutDlg.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLUTLUMA_SAT dialog
extern CColorlutDlg* g_pColorLut;
extern int src_index;
extern int SatBitType;
CLUTLUMA_SAT *g_pLUTLUMA_SAT=NULL;


void CLUTLUMA_SAT::InitVariableDefault()
{
	cX0=-20;
	cY0=-12;
	cX1=1074;
	cY1=24;
	cMin=-8;
	cMax=23;
	nHueIdx[LUTPIC1]=0;
	nHueIdx[LUTPIC2]=1;
	nHueIdx[LUTPIC3]=0;
	nHueIdx[LUTPIC4]=1;
	nSatIdx[LUTPIC1]=0;
	nSatIdx[LUTPIC2]=0;
	nSatIdx[LUTPIC3]=1;
	nSatIdx[LUTPIC4]=1;
}

CLUTLUMA_SAT::CLUTLUMA_SAT(CWnd* pParent /*=NULL*/)
	: CDialog(CLUTLUMA_SAT::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLUTLUMA_SAT)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	g_pLUTLUMA_SAT = (CLUTLUMA_SAT*) this;
	
	InitVariableDefault();
	memset(mSel,0,sizeof(USER_SEL_DATA)*LUTPIC_TOTAL);
}


void CLUTLUMA_SAT::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLUTLUMA_SAT)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLUTLUMA_SAT, CDialog)
	//{{AFX_MSG_MAP(CLUTLUMA_SAT)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLUTLUMA_SAT message handlers
BOOL CLUTLUMA_SAT::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	for(int Idx=LUTPIC1;Idx<LUTPIC_TOTAL;Idx++)
	{
		GetDlgItem(GetDlgItemID(Idx,LUT_LUMA_SAT))->GetWindowRect(&m_sat[Idx]);
		this->ScreenToClient(&m_sat[Idx]);
	}
	ResetUserSelPoint();
	InitAllSatCombobox();
	memset(mSel,0,sizeof(USER_SEL_DATA)*LUTPIC_TOTAL);
	UpdateColor(g_pColorLut->m_nGetColorHue,g_pColorLut->GetDlgItemInt(IDC_LUT_GETCOLOR_Sat));
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CLUTLUMA_SAT::SetAllHueSel()
{
	((CComboBox*)GetDlgItem(IDC_CMOLS_HUE000))->SetCurSel(nHueIdx[LUTPIC1]);
	((CComboBox*)GetDlgItem(IDC_CMOLS_HUE001))->SetCurSel(nHueIdx[LUTPIC2]);
	((CComboBox*)GetDlgItem(IDC_CMOLS_HUE010))->SetCurSel(nHueIdx[LUTPIC3]);
	((CComboBox*)GetDlgItem(IDC_CMOLS_HUE011))->SetCurSel(nHueIdx[LUTPIC4]);
}

void CLUTLUMA_SAT::SetAllSatSel()
{
	((CComboBox*)GetDlgItem(IDC_CMOLS_SAT000))->SetCurSel(nSatIdx[LUTPIC1]);
	((CComboBox*)GetDlgItem(IDC_CMOLS_SAT001))->SetCurSel(nSatIdx[LUTPIC2]);
	((CComboBox*)GetDlgItem(IDC_CMOLS_SAT010))->SetCurSel(nSatIdx[LUTPIC3]);
	((CComboBox*)GetDlgItem(IDC_CMOLS_SAT011))->SetCurSel(nSatIdx[LUTPIC4]);
}

void CLUTLUMA_SAT::InitComboSatLayer(int ComboxID,DWORD nSel)
{
	CComboBox* pSatLayer = (CComboBox*)GetDlgItem(ComboxID);
	CString str;
	pSatLayer->ResetContent();


	if(g_tooltype==TYPE_FPGA && SatBitType==1)
	{
		int nValue=0;
		for(int index=0; index<11;index++)
		{
			if(nValue<256)
				nValue = nValue+32;
			else
				nValue = nValue+64;

			str.Format("%d",nValue);
			pSatLayer->InsertString(index,str);
		}
	}
	else
	{
		for(int index=0; index<11;index++)
		{
			str.Format("%d",index*64+64);
			pSatLayer->InsertString(index,str);
		}
	}

	pSatLayer->SetCurSel(nSel);
}


void CLUTLUMA_SAT::InitAllSatCombobox()
{
	InitComboSatLayer(IDC_CMOLS_SAT000,nSatIdx[LUTPIC1]);
	InitComboSatLayer(IDC_CMOLS_SAT001,nSatIdx[LUTPIC2]);
	InitComboSatLayer(IDC_CMOLS_SAT010,nSatIdx[LUTPIC3]);
	InitComboSatLayer(IDC_CMOLS_SAT011,nSatIdx[LUTPIC4]);
}

void CLUTLUMA_SAT::DrawUserSetting(CMemDCEx &MemDC,int index,int S,int H)
{

	CPoint pt[16];
	char buf[40];
	CRect rectText;
	int i;

	memcpy(&pt,&g_pColorLut->pt_LS_Sat[index],sizeof(pt));

	for(i=0;i<16;i++)
	{
		pt[i].y=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[i][S][H].Soffset;

		if(IsUserSelectPoint(index,i))
		{
			SetUserCanUsePos(TRUE);
			MemDC.EllipseValueEx(pt[i].x,pt[i].y, 1, CONST_COLOR_C, CONST_COLOR_C, 3);
		}
		else if(abs(pt[i].x - g_pColorLut->m_nGetColorY)<=64)
		{
			MemDC.DrawValueColorLine(i*64, cMin, i*64, cMax, PS_DOT, 1, RGB(96,96,96));
			MemDC.EllipseValueEx(pt[i].x,pt[i].y, 1, CONST_COLOR_G, CONST_COLOR_G, 3);
		}//if
		else
		{
			MemDC.EllipseValueEx(pt[i].x,pt[i].y, 1, CONST_COLOR_W, CONST_COLOR_W, 3);
		}
	}//for
	sprintf(buf, "%d",g_pColorLut->m_nGetColorY);
	rectText.SetRect(MemDC.ValueToPoint(g_pColorLut->m_nGetColorY-30,-5), MemDC.ValueToPoint(g_pColorLut->m_nGetColorY+30, 0));
	MemDC.DrawColorText(buf,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,255,0));
	MemDC.EllipseValueEx(g_pColorLut->m_nGetColorY, 0, 1, CONST_COLOR_R, CONST_COLOR_R, 3);

	memcpy(&g_pColorLut->pt_LS_Sat[index],&pt,sizeof(pt));
}

void CLUTLUMA_SAT::DrawBMPColor(BITMAP *bmp,int nLayer,int nS,int nStartX,int nStartY,int nMaxWidth,int nMaxHeigth)
{
	int x, y;
	double dH, dS, dV;
	double rate;
	COLORRGB rgbout;

	for (y = 1; y <= nMaxHeigth; y++)
	{		
		for (x = 1; x <= nMaxWidth; x++)
		{

			dV=(double)1024*x/nMaxWidth; 
                                              
    	    dH=(double)(nLayer*360/32);

			rate = ((double)(nMaxHeigth-y))/((double)nMaxHeigth);
			
			dS=nS*((double)(32*rate+8)/16);
			
			//TRACE("%f",rate);
			

			HSI2RGB(dH, dS, dV, rgbout.dR, rgbout.dG, rgbout.dB);
			CheckRGBRange(&rgbout);
			
			((DWORD*)bmp->bmBits)[(y+nStartY)*bmp->bmWidth+(x)] = RGB(rgbout.dB, rgbout.dG, rgbout.dR);
		}
	}
}

void CLUTLUMA_SAT::DrawBMPContent(CMemDCEx &MemDC)
{
	int i;
	char buf[40];
	CRect rectText;
	MemDC.DrawValueColorLine(0, 0, 1024, 0, PS_SOLID, 2, RGB(96,96,96));

	for(i=cMin;i<cMax;i++)
	{
		MemDC.DrawValueColorLine(0, i, 1024, i, PS_DOT, 1, RGB(96,96,96));
	}

	for(i=0;i<16;i++)
	{
		if((i%2)==1)//!Lq3Ic3?Uao|r
		{
			int tx=(i*64);
			sprintf(buf, "%d",tx);
			rectText.SetRect(MemDC.ValueToPoint((i)*64-40,cMin), MemDC.ValueToPoint((i)*64+100,cMin-4));
			MemDC.DrawColorText(buf,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,255,255));
		}
	}

	sprintf(buf, "%d",g_pColorLut->m_nGetColorY);
	rectText.SetRect(MemDC.ValueToPoint(g_pColorLut->m_nGetColorY*64-30,-5), MemDC.ValueToPoint(g_pColorLut->m_nGetColorY*64+100, 0));
	MemDC.DrawColorText(buf,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,255,0));
}

void CLUTLUMA_SAT::DrawBG_SAT(CMemDCEx &MemDC,int index)
{

	BITMAP bmp;
	int nStartX,nMaxWidth;
	int nStartY,nMaxHeigth;
	int nLayer;
	int nS;

	MemDC.GetBitmap(&bmp, TRUE, TRUE);
	MemDC.SetCoord(cX0,cY0,cX1,cY1);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));

	GetPictureBound(MemDC,&nStartX,&nMaxWidth,&nStartY,&nMaxHeigth,cMax,cMin);

//----------Draw BG Color ---------------------------------
	nLayer=((CComboBox*)GetDlgItem(GetComboHUEID(index,LUT_LUMA_SAT)))->GetCurSel();
	nS=((CComboBox*)GetDlgItem(GetComboSATID(index,LUT_LUMA_SAT)))->GetCurSel();
	
	if (nLayer > 31) 
		nLayer = 31;
	else if (nLayer < 0) 
		nLayer = 0;
	
	DrawBMPColor(&bmp,nLayer,nS*64,nStartX,nStartY,nMaxWidth,nMaxHeigth);
	MemDC.UpdateBmpDataToMemDC();
//--------------------------------------------------------------------------------------
	
	DrawBMPContent(MemDC);
	DrawUserSelRange(MemDC,index);
	DrawUserSetting(MemDC,index,nS,nLayer);

}

void CLUTLUMA_SAT::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	Draw();	
	// Do not call CDialog::OnPaint() for painting messages
}

void CLUTLUMA_SAT::Draw()
{
	CMemDCEx MemDC_SAT000(GetDlgItem(IDC_LUTLS_SAT000));
	CMemDCEx MemDC_SAT001(GetDlgItem(IDC_LUTLS_SAT001));
	CMemDCEx MemDC_SAT010(GetDlgItem(IDC_LUTLS_SAT010));
	CMemDCEx MemDC_SAT011(GetDlgItem(IDC_LUTLS_SAT011));
	DrawBG_SAT(MemDC_SAT000,0);
	DrawBG_SAT(MemDC_SAT001,1);
	DrawBG_SAT(MemDC_SAT010,2);
	DrawBG_SAT(MemDC_SAT011,3);
}

void CLUTLUMA_SAT::OnLButtonDown(UINT nFlags, CPoint point) 
{
	for(int ItemIdx=0;ItemIdx<4;ItemIdx++)
	{
		if(m_sat[ItemIdx].PtInRect(point))
		{
			CCalcDCValue calcDC(GetDlgItem(GetDlgItemID(ItemIdx,LUT_LUMA_SAT)));
			calcDC.SetCoord(cX0,cY0,cX1,cY1);
			DPOINT dpoint = calcDC.PointToValue(point, TRUE);
			
			for(int PointIdx=0;PointIdx<16;PointIdx++)
			{
				if (CheckUserClick(LUT_LUMA_SAT,ItemIdx,PointIdx,dpoint))
				{
					mSel[ItemIdx].IsSelect=1;
					mSel[ItemIdx].SelPt=PointIdx;
					CountPointGap(LUT_LUMA_SAT,ItemIdx,PointIdx);
					break;
				}
			}
			if(mSel[ItemIdx].IsSelect==0)
			{	
				SetUserSelRange(TRUE,ItemIdx,dpoint,TRUE);
			}
		}
	}
	
	CDialog::OnLButtonDown(nFlags, point);
}

void CLUTLUMA_SAT::OnLButtonUp(UINT nFlags, CPoint point) 
{

	if(GetUserClick())
	{
		g_pColorLut->SetUserActionStep(LUT_LUMA_SAT);
		g_pColorLut->GetStage1Color();
		SetUserClick(FALSE);
	}

	CheckUserSelPoint(LUT_LUMA_SAT);
	ResetUserSelRange();
	memset(mSel,0,sizeof(USER_SEL_DATA)*LUTPIC_TOTAL);
	Draw();
	
	CDialog::OnLButtonUp(nFlags, point);
}


void CLUTLUMA_SAT::OnMouseMove(UINT nFlags, CPoint point) 
{

	for(int PicIdx=LUTPIC1; PicIdx<LUTPIC_TOTAL; PicIdx++)
	{
		int cH=((CComboBox*)GetDlgItem(GetComboHUEID(PicIdx,LUT_LUMA_SAT)))->GetCurSel();
		int cS=((CComboBox*)GetDlgItem(GetComboSATID(PicIdx,LUT_LUMA_SAT)))->GetCurSel();
		int cY=mSel[PicIdx].SelPt;
		
		CCalcDCValue calcDC(GetDlgItem(GetDlgItemID(PicIdx,LUT_LUMA_SAT)));
		calcDC.SetCoord(cX0,cY0,cX1,cY1);
		DPOINT dpoint = calcDC.PointToValue(point, TRUE);
		
		if(mSel[PicIdx].IsSelect)
		{
			g_pColorLut->SetLUT_Svalue(src_index,cH,cS,cY,dpoint.y);
			g_pColorLut->pt_LS_Sat[PicIdx][cY].y=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[cY][cS][cH].Soffset;
			
			if(IsUserCanUsePos())
			{
				for(int PointIdx=0;PointIdx<16;PointIdx++)
				{
					if(IsUserSelectPoint(PicIdx,PointIdx))
					{
						g_pColorLut->SetLUT_Svalue(src_index,cH,cS,PointIdx,dpoint.y+GetPointGap(PointIdx));
						g_pColorLut->pt_LS_Sat[PicIdx][PointIdx].y=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[PointIdx][cS][cH].Soffset;
					}
				}
			}
			else
			{
				if(g_pColorLut->m_bsmoothfilteren)
					g_pColorLut->SetLUT_Smooth_Filter(SMOOTH_SAT,2,cY,cS,cH);
			}
		}

		else if(m_sat[PicIdx].PtInRect(point) && IsUserSelRange(PicIdx))
		{	
			SetUserSelRange(TRUE,PicIdx,dpoint,FALSE);
		}

		if(mSel[PicIdx].IsSelect || IsUserSelRange(PicIdx))
		{
			CMemDCEx MemDC_SAT(GetDlgItem(GetDlgItemID(PicIdx,LUT_LUMA_SAT)));
			DrawBG_SAT(MemDC_SAT,PicIdx);
			break;
		}
	}
	
	CDialog::OnMouseMove(nFlags, point);
}

BOOL CLUTLUMA_SAT::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	switch (wNotify)
	{

	case CBN_SELCHANGE:
	{
		for(int idx=LUTPIC1;idx<LUTPIC_TOTAL;idx++)
		{
			if(nCtrlID==GetComboHUEID(idx,LUT_LUMA_SAT))
			{
				nHueIdx[idx]=((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
				break;
			}
			else if(nCtrlID==GetComboSATID(idx,LUT_LUMA_SAT))
			{
				nSatIdx[idx]=((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
				break;
			}
		}
		Draw();
		break;
	}
	case BN_CLICKED:
			break;	
	}
	
	return CDialog::OnCommand(wParam, lParam);
}

void CLUTLUMA_SAT::UpdateColor(int HUE,int SAT)
{
	HUE/=11;
	SAT=(SAT/64)-1;
	if (SAT<0) SAT=0;

	nHueIdx[LUTPIC1] = HUE;
	nHueIdx[LUTPIC2] = (HUE+1)%32;
	nHueIdx[LUTPIC3] = HUE;
	nHueIdx[LUTPIC4] = (HUE+1)%32;

	nSatIdx[LUTPIC1] = GetSatIndex();
	nSatIdx[LUTPIC2] = GetSatIndex();
	nSatIdx[LUTPIC3] = GetSatIndex()+1;
	nSatIdx[LUTPIC4] = GetSatIndex()+1;

	SetTableLayerValue();
	SetAllHueSel();
	SetAllSatSel();
}

void CLUTLUMA_SAT::CopyOneLayer(int DESC,int s_sat_layer,int s_hue_layer)
{
	int d_hue_layer,d_sat_layer;
	d_hue_layer=((CComboBox*)GetDlgItem(GetComboHUEID(DESC,LUT_LUMA_SAT)))->GetCurSel();
	d_sat_layer=((CComboBox*)GetDlgItem(GetComboSATID(DESC,LUT_LUMA_SAT)))->GetCurSel();
	
	g_pColorLut->SetLayerValue(LUT_LUMA_SAT,s_sat_layer,s_hue_layer,d_sat_layer,d_hue_layer);
}

int CLUTLUMA_SAT::CopyLayer(int SRC, int DESC)
{
	int s_hue_layer,s_sat_layer;

	s_hue_layer=((CComboBox*)GetDlgItem(GetComboHUEID(SRC,LUT_LUMA_SAT)))->GetCurSel();
	s_sat_layer=((CComboBox*)GetDlgItem(GetComboSATID(SRC,LUT_LUMA_SAT)))->GetCurSel();
	
	if(DESC!=4)  //all do
	{
		CopyOneLayer(DESC,s_sat_layer,s_hue_layer);
	}
	else
	{
		CopyOneLayer(0,s_sat_layer,s_hue_layer);
		CopyOneLayer(1,s_sat_layer,s_hue_layer);
		CopyOneLayer(2,s_sat_layer,s_hue_layer);
		CopyOneLayer(3,s_sat_layer,s_hue_layer);
	}
	g_pColorLut->SetUserActionStep(LUT_LUMA_SAT);
	Draw();
	return 0;

}

void CLUTLUMA_SAT::OnRButtonDown(UINT nFlags, CPoint point)
{	
	CMenu RMenu;
	int ItemIdx;

	ItemIdx = GetLutTableItemIdx(point);
	if(ItemIdx!=LUTPIC_TOTAL)
	{
		SetRMenuContent(&RMenu,ItemIdx);

		RECT rect;
		GetWindowRect(&rect);
		int nSelection = RMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL);

		switch(nSelection)
		{
			case RMENU_CP_LU:
			case RMENU_CP_RU:
			case RMENU_CP_LD:
			case RMENU_CP_RD:
			case RMENU_CP_ALL:
			{
				CopyLayer(ItemIdx,nSelection & 0xf);
				break;
			}
			case RMENU_SMOOTH_FILTER:
			{
				g_pColorLut->m_bsmoothfilteren =!g_pColorLut->m_bsmoothfilteren;
				break;
			}
			case RMENU_RGB_OVER_RANGE:
			{
				g_pColorLut->m_ShowRGBOverRange =!g_pColorLut->m_ShowRGBOverRange;
				Draw();
				break;
			}
			case RMENU_SMOOTH_RANGE_3:
			case RMENU_SMOOTH_RANGE_5:
			case RMENU_SMOOTH_RANGE_7:
			case RMENU_SMOOTH_RANGE_9:
			case RMENU_SMOOTH_RANGE_11:
			case RMENU_SMOOTH_RANGE_13:
			case RMENU_SMOOTH_RANGE_15:
			case RMENU_SMOOTH_RANGE_ALL:
			{
				g_pColorLut->m_SmoothRange = nSelection-0x200;
				break;
			}
			default:
			{
				TRACE("Unknown Right Menu Item: %d",nSelection);
				break;
			}
		}
	}
}



