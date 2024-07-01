/*
*SPDX-FileContributor:  LUTSATSAT implementation, modify the read/write register address and function.
*/

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "LUTSAT_SAT.h"
#include "CColorlutDlg.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLUTSAT_SAT dialog
extern CColorlutDlg* g_pColorLut;
extern int src_index;
extern int SatBitType;
CLUTSAT_SAT *g_pLUTSAT_SAT=NULL;


void CLUTSAT_SAT::InitVariableDefault()
{
	
	if(g_tooltype==TYPE_FPGA && SatBitType==1)
	{
		cX0=-50;
		cX1=1000;
	}
	else
	{
		cX0=-50;
		cX1=1500;
	}
	cY0=-12;
	cY1=24;
	cMin=-8;
	cMax=23;

	nHueIdx[LUTPIC1]=0;
	nHueIdx[LUTPIC2]=1;
	nHueIdx[LUTPIC3]=0;
	nHueIdx[LUTPIC4]=1;
	nLumaIdx[LUTPIC1]=0;
	nLumaIdx[LUTPIC2]=0;
	nLumaIdx[LUTPIC3]=1;
	nLumaIdx[LUTPIC4]=1;
}

void CLUTSAT_SAT::SetAllLumaSel()
{
	((CComboBox*)GetDlgItem(IDC_CMOSS_LUMA000))->SetCurSel(nLumaIdx[LUTPIC1]);
	((CComboBox*)GetDlgItem(IDC_CMOSS_LUMA001))->SetCurSel(nLumaIdx[LUTPIC2]);
	((CComboBox*)GetDlgItem(IDC_CMOSS_LUMA010))->SetCurSel(nLumaIdx[LUTPIC3]);
	((CComboBox*)GetDlgItem(IDC_CMOSS_LUMA011))->SetCurSel(nLumaIdx[LUTPIC4]);
}

void CLUTSAT_SAT::SetAllHueSel()
{
	((CComboBox*)GetDlgItem(IDC_CMOSS_HUE000))->SetCurSel(nHueIdx[LUTPIC1]);
	((CComboBox*)GetDlgItem(IDC_CMOSS_HUE001))->SetCurSel(nHueIdx[LUTPIC2]);
	((CComboBox*)GetDlgItem(IDC_CMOSS_HUE010))->SetCurSel(nHueIdx[LUTPIC3]);
	((CComboBox*)GetDlgItem(IDC_CMOSS_HUE011))->SetCurSel(nHueIdx[LUTPIC4]);
}

CLUTSAT_SAT::CLUTSAT_SAT(CWnd* pParent /*=NULL*/)
	: CDialog(CLUTSAT_SAT::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLUT_SAT_SAT)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	g_pLUTSAT_SAT = (CLUTSAT_SAT*) this;
	InitVariableDefault();
	memset(mSel,0,sizeof(USER_SEL_DATA)*LUTPIC_TOTAL);
}


void CLUTSAT_SAT::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLUTSAT_SAT)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLUTSAT_SAT, CDialog)
	//{{AFX_MSG_MAP(CLUTSAT_SAT)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLUT_SAT_SAT message handlers
BOOL CLUTSAT_SAT::OnInitDialog() 
{
	CDialog::OnInitDialog();

	for(int Idx=LUTPIC1;Idx<LUTPIC_TOTAL;Idx++)
	{
		GetDlgItem(GetDlgItemID(Idx,LUT_SAT_SAT))->GetWindowRect(&m_sat[Idx]);
		this->ScreenToClient(&m_sat[Idx]);
	}
	ResetUserSelPoint();
	memset(mSel,0,sizeof(USER_SEL_DATA)*LUTPIC_TOTAL);
	UpdateColor(g_pColorLut->GetDlgItemInt(IDC_LUT_GETCOLOR_Y),g_pColorLut->m_nGetColorHue);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CLUTSAT_SAT::DrawUserSetting(CMemDCEx &MemDC,int index,int Y,int H)
{

	CPoint pt[32];
	char buf[40];
	CRect rectText;
	int i;

	memcpy(&pt,&g_pColorLut->pt_SS_Sat[index],sizeof(pt));

	for(i=0;i<11;i++)
	{
		pt[i].y=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[Y][i][H].Soffset;

		if(IsUserSelectPoint(index,i))
		{
			SetUserCanUsePos(TRUE);
			MemDC.EllipseValueEx(pt[i].x,pt[i].y, 1, CONST_COLOR_C, CONST_COLOR_C, 3);
		}
		else if(abs((pt[i].x/2)-g_pColorLut->m_nGetColorSat)<=64)
		{
			MemDC.DrawValueColorLine(i*64, cMin, i*64, cMax, PS_DOT, 1, RGB(96,96,96));
			MemDC.EllipseValueEx(pt[i].x,pt[i].y, 1, CONST_COLOR_G, CONST_COLOR_G, 3);
		}//if
		else
		{
			MemDC.EllipseValueEx(pt[i].x,pt[i].y, 1, CONST_COLOR_W, CONST_COLOR_W, 3);
		}
	}//for
	sprintf(buf, "%d",g_pColorLut->m_nGetColorSat);
	rectText.SetRect(MemDC.ValueToPoint(g_pColorLut->m_nGetColorSat*2-50,-5), MemDC.ValueToPoint(g_pColorLut->m_nGetColorSat*2+50, 0));
	MemDC.DrawColorText(buf,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,255,0));
	MemDC.EllipseValueEx(g_pColorLut->m_nGetColorSat*2, 0, 1, CONST_COLOR_R, CONST_COLOR_R, 3);


	memcpy(&g_pColorLut->pt_SS_Sat[index],pt,sizeof(pt));

}

void CLUTSAT_SAT::DrawBMPColor(BITMAP *bmp,int nLayer1,int nLayer2,int nStartX,int nStartY,int nMaxWidth,int nMaxHeigth)
{
	int x, y;
	double dH, dS, dV;
	COLORRGB rgbout;
	for (x = 1; x <= nMaxWidth; x++)
	{
		for (y = 1; y <= nMaxHeigth; y++)
		{

			dH = nLayer2*360/32;
			
			if   (((dH+15)-32*y/nMaxHeigth)<0)       
				dH=(double)((dH+15)-32*y/nMaxHeigth)+360;
			else if (((dH+15)-32*y/nMaxHeigth)>360)  
				dH=(double)((dH+15)-32*y/nMaxHeigth)-360;
			else
				dH=(double)((dH+15)-32*y/nMaxHeigth);
			
			dV = (double)st_vLevel[nLayer1]*4;

			dS=640*x/nMaxWidth;
 
			HSI2RGB(dH, dS, dV, rgbout.dR, rgbout.dG, rgbout.dB);
			CheckRGBRange(&rgbout);

			((DWORD*)bmp->bmBits)[(y+nStartY)*bmp->bmWidth+(x+nStartX)] = RGB(rgbout.dB, rgbout.dG, rgbout.dR);
		}
	}
}

void CLUTSAT_SAT::DrawBMPContent(CMemDCEx &MemDC)
{
	int i;
	char buf[40];
	CRect rectText;
	
	MemDC.DrawValueColorLine(0, 0, 1395, 0, PS_SOLID, 2, RGB(96,96,96));

	for(i=cMin;i<cMax;i++)
	{
		MemDC.DrawValueColorLine(0, i, 1395, i, PS_DOT, 1, RGB(96,96,96));
	}
	if(g_tooltype==TYPE_FPGA && SatBitType==1)
	{
		for(i=0;i<16;i++)
		{
			if((i%2)==0)
			{
				int tx=((i+1)*32);
				sprintf(buf, "%d",tx);
				rectText.SetRect(MemDC.ValueToPoint((tx*2)-50,cMin), MemDC.ValueToPoint((tx*2)+50,cMin-4));
				MemDC.DrawColorText(buf,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,255,255));
			}
		}
	}
	else
	{
		for(i=0;i<11;i=i+2)
		{
			int tx=((i+1)*64);
			sprintf(buf, "%d",tx);
			rectText.SetRect(MemDC.ValueToPoint(tx*2-50,cMin), MemDC.ValueToPoint(tx*2+50,cMin-4));
			MemDC.DrawColorText(buf,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,255,255));
		}
	}
}


void CLUTSAT_SAT::DrawBG_SAT(CMemDCEx &MemDC,int index)
{

	BITMAP bmp;
	int nStartX,nMaxWidth;
	int nStartY,nMaxHeigth;
	int nH;
	int nY;
	
	
	MemDC.GetBitmap(&bmp, TRUE, TRUE);
	MemDC.SetCoord(cX0,cY0,cX1,cY1);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	
	if(g_tooltype==TYPE_FPGA && SatBitType==1)
		GetSatBound(MemDC,&nStartX,&nMaxWidth,&nStartY,&nMaxHeigth,cMax,cMin);
	else	
		GetPictureBound(MemDC,&nStartX,&nMaxWidth,&nStartY,&nMaxHeigth,cMax,cMin);

//----------Draw BG Color ---------------------------------
	nH=((CComboBox*)GetDlgItem(GetComboHUEID(index,LUT_SAT_SAT)))->GetCurSel();
	nY=((CComboBox*)GetDlgItem(GetComboLUMAID(index,LUT_SAT_SAT)))->GetCurSel();

	if (nY > 15) 
		nY = 15;
	else if (nY < 0) 
		nY = 0;
	
	if (nH > 31) 
		nH = 31;
	else if (nH < 0) 
		nH = 0;
	
	DrawBMPColor(&bmp,nY,nH,nStartX,nStartY,nMaxWidth,nMaxHeigth);
	MemDC.UpdateBmpDataToMemDC();
//--------------------------------------------------------------------------------------
	DrawBMPContent(MemDC);
	DrawUserSelRange(MemDC,index);
	DrawUserSetting(MemDC,index,nY,nH);
}

void CLUTSAT_SAT::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	Draw();	
	// Do not call CDialog::OnPaint() for painting messages
}

void CLUTSAT_SAT::Draw()
{
	CMemDCEx MemDC_SAT000(GetDlgItem(IDC_LUTSS_SAT000));
	CMemDCEx MemDC_SAT001(GetDlgItem(IDC_LUTSS_SAT001));
	CMemDCEx MemDC_SAT010(GetDlgItem(IDC_LUTSS_SAT010));
	CMemDCEx MemDC_SAT011(GetDlgItem(IDC_LUTSS_SAT011));
	DrawBG_SAT(MemDC_SAT000,0);
	DrawBG_SAT(MemDC_SAT001,1);
	DrawBG_SAT(MemDC_SAT010,2);
	DrawBG_SAT(MemDC_SAT011,3);
}

void CLUTSAT_SAT::OnLButtonDown(UINT nFlags, CPoint point) 
{

	for(int ItemIdx=0;ItemIdx<4;ItemIdx++)
	{
		if(m_sat[ItemIdx].PtInRect(point))
		{
			CCalcDCValue calcDC(GetDlgItem(GetDlgItemID(ItemIdx,LUT_SAT_SAT)));
			calcDC.SetCoord(cX0,cY0,cX1,cY1);
			DPOINT dpoint = calcDC.PointToValue(point, TRUE);
			
			for(int PointIdx=0;PointIdx<12;PointIdx++)
			{
				if (CheckUserClick(LUT_SAT_SAT,ItemIdx,PointIdx,dpoint))
				{
					mSel[ItemIdx].IsSelect=1;
					mSel[ItemIdx].SelPt=PointIdx;
					CountPointGap(LUT_SAT_SAT,ItemIdx,PointIdx);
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

void CLUTSAT_SAT::OnLButtonUp(UINT nFlags, CPoint point) 
{

	if(GetUserClick())
	{
		g_pColorLut->SetUserActionStep(LUT_SAT_SAT);
		g_pColorLut->GetStage1Color();
		SetUserClick(FALSE);
	}
	CheckUserSelPoint(LUT_SAT_SAT);
	ResetUserSelRange();
	memset(mSel,0,sizeof(USER_SEL_DATA)*LUTPIC_TOTAL);
	Draw();
	
	CDialog::OnLButtonUp(nFlags, point);
}

void CLUTSAT_SAT::OnMouseMove(UINT nFlags, CPoint point) 
{
	for(int PicIdx=LUTPIC1; PicIdx<LUTPIC_TOTAL; PicIdx++)
	{
		int cH=((CComboBox*)GetDlgItem(GetComboHUEID(PicIdx,LUT_SAT_SAT)))->GetCurSel();
		int cY=((CComboBox*)GetDlgItem(GetComboLUMAID(PicIdx,LUT_SAT_SAT)))->GetCurSel();
		int cS=mSel[PicIdx].SelPt;
		CCalcDCValue calcDC(GetDlgItem(GetDlgItemID(PicIdx,LUT_SAT_SAT)));
		calcDC.SetCoord(cX0,cY0,cX1,cY1);
		DPOINT dpoint = calcDC.PointToValue(point, TRUE);
		
		if(mSel[PicIdx].IsSelect)
		{
			if(IsUserCanUsePos())
			{
				for(int PointIdx=0;PointIdx<11;PointIdx++)
				{
					if(IsUserSelectPoint(PicIdx,PointIdx))
					{ TRACE("%d",dpoint.y);
						g_pColorLut->SetLUT_Svalue(src_index,cH,PointIdx,cY,dpoint.y+GetPointGap(PointIdx));
						g_pColorLut->pt_SS_Sat[PicIdx][PointIdx].y=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[cY][PointIdx][cH].Soffset;
					}
				}
			}
			else
			{
				g_pColorLut->SetLUT_Svalue(src_index,cH,cS,cY,dpoint.y);
				g_pColorLut->pt_SS_Sat[PicIdx][cS].y=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[cY][cS][cH].Soffset;
				
				if(g_pColorLut->m_bsmoothfilteren)
					g_pColorLut->SetLUT_Smooth_Filter(SMOOTH_SAT,1,cY,cS,cH);
			}
		}
		else if(m_sat[PicIdx].PtInRect(point) && IsUserSelRange(PicIdx))
		{	
			SetUserSelRange(TRUE,PicIdx,dpoint,FALSE);
		}

		if(mSel[PicIdx].IsSelect || IsUserSelRange(PicIdx))
		{
			CMemDCEx MemDC_SAT(GetDlgItem(GetDlgItemID(PicIdx,LUT_SAT_SAT)));
			DrawBG_SAT(MemDC_SAT,PicIdx);
			break;
		}
	}
	
	CDialog::OnMouseMove(nFlags, point);
}

BOOL CLUTSAT_SAT::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	switch (wNotify)
	{
		case CBN_SELCHANGE:
		{
			for(int idx=LUTPIC1;idx<LUTPIC_TOTAL;idx++)
			{
				if(nCtrlID==GetComboLUMAID(idx,LUT_SAT_SAT))
				{
					nLumaIdx[idx]=((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
				}
				else if(nCtrlID==GetComboHUEID(idx,LUT_SAT_SAT))
				{
					nHueIdx[idx]=((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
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


void CLUTSAT_SAT::UpdateColor(int LUMA,int HUE)
{

	LUMA=(LUMA/64)-1;
	if (LUMA<0) LUMA=0;
	HUE=HUE*4/45;

	nLumaIdx[LUTPIC1] = LUMA;
	nLumaIdx[LUTPIC2] = LUMA;
	nLumaIdx[LUTPIC3] = (LUMA+1)%16;
	nLumaIdx[LUTPIC4] = (LUMA+1)%16;

	nHueIdx[LUTPIC1] = HUE;
	nHueIdx[LUTPIC2] = (HUE+1)%32;
	nHueIdx[LUTPIC3] = HUE;
	nHueIdx[LUTPIC4] = (HUE+1)%32;

	SetTableLayerValue();
	SetAllLumaSel();
	SetAllHueSel();
}

void CLUTSAT_SAT::CopyOneLayer(int DESC,int s_luma_layer,int s_hue_layer)
{
	int d_luma_layer,d_hue_layer;
	d_luma_layer=((CComboBox*)GetDlgItem(GetComboLUMAID(DESC,LUT_SAT_SAT)))->GetCurSel();
	d_hue_layer=((CComboBox*)GetDlgItem(GetComboHUEID(DESC,LUT_SAT_SAT)))->GetCurSel();
	
	g_pColorLut->SetLayerValue(LUT_SAT_SAT,s_luma_layer,s_hue_layer,d_luma_layer,d_hue_layer);
}

int CLUTSAT_SAT::CopyLayer(int SRC, int DESC)
{
	int s_luma_layer,s_hue_layer;

	s_luma_layer = ((CComboBox*)GetDlgItem(GetComboLUMAID(SRC,LUT_SAT_SAT)))->GetCurSel();
	s_hue_layer=((CComboBox*)GetDlgItem(GetComboHUEID(SRC,LUT_SAT_SAT)))->GetCurSel();
	//sprintf(buf,"SRC=%d,DESC=%d",SRC,DESC);

	if(DESC!=4)  //all do
	{
		CopyOneLayer(DESC,s_luma_layer,s_hue_layer);
	}
	else
	{
		CopyOneLayer(0,s_luma_layer,s_hue_layer);
		CopyOneLayer(1,s_luma_layer,s_hue_layer);
		CopyOneLayer(2,s_luma_layer,s_hue_layer);
		CopyOneLayer(3,s_luma_layer,s_hue_layer);
	}

	g_pColorLut->SetUserActionStep(LUT_SAT_SAT);
	Draw();
	return 0;

}

void CLUTSAT_SAT::OnRButtonDown(UINT nFlags, CPoint point)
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