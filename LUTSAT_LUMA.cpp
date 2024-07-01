/*
*SPDX-FileContributor:  LUTSATLUMA implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "LUTSAT_LUMA.h"
#include "CColorlutDlg.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern int src_index;
extern int SatBitType;
/////////////////////////////////////////////////////////////////////////////
// CLUT_SAT_LUMA dialog
extern CColorlutDlg* g_pColorLut;
CLUTSAT_LUMA *g_pLUTSAT_LUMA=NULL;

void CLUTSAT_LUMA::InitVariableDefault()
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
	cY0=-36;
	cY1=33;
	cMin=-32;
	cMax=31;
	nHueIdx[0]=0;
	nHueIdx[1]=1;
	nHueIdx[2]=0;
	nHueIdx[3]=1;
	nLumaIdx[0]=0;
	nLumaIdx[1]=0;
	nLumaIdx[2]=1;
	nLumaIdx[3]=1;
}

void CLUTSAT_LUMA::SetAllLumaSel()
{
	((CComboBox*)GetDlgItem(IDC_CMOSL_LUMA000))->SetCurSel(nLumaIdx[LUTPIC1]);
	((CComboBox*)GetDlgItem(IDC_CMOSL_LUMA001))->SetCurSel(nLumaIdx[LUTPIC2]);
	((CComboBox*)GetDlgItem(IDC_CMOSL_LUMA010))->SetCurSel(nLumaIdx[LUTPIC3]);
	((CComboBox*)GetDlgItem(IDC_CMOSL_LUMA011))->SetCurSel(nLumaIdx[LUTPIC4]);
}

void CLUTSAT_LUMA::SetAllHueSel()
{
	((CComboBox*)GetDlgItem(IDC_CMOSL_HUE000))->SetCurSel(nHueIdx[LUTPIC1]);
	((CComboBox*)GetDlgItem(IDC_CMOSL_HUE001))->SetCurSel(nHueIdx[LUTPIC2]);
	((CComboBox*)GetDlgItem(IDC_CMOSL_HUE010))->SetCurSel(nHueIdx[LUTPIC3]);
	((CComboBox*)GetDlgItem(IDC_CMOSL_HUE011))->SetCurSel(nHueIdx[LUTPIC4]);
}

CLUTSAT_LUMA::CLUTSAT_LUMA(CWnd* pParent /*=NULL*/)
	: CDialog(CLUTSAT_LUMA::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLUT_SAT_LUMA)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	g_pLUTSAT_LUMA = (CLUTSAT_LUMA*) this;
	InitVariableDefault();
	memset(mSel,0,sizeof(USER_SEL_DATA)*LUTPIC_TOTAL);
}


void CLUTSAT_LUMA::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLUT_SAT_LUMA)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLUTSAT_LUMA, CDialog)
	//{{AFX_MSG_MAP(CLUT_SAT_LUMA)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLUTSAT_LUMA message handlers
BOOL CLUTSAT_LUMA::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	for(int Idx=LUTPIC1;Idx<LUTPIC_TOTAL;Idx++)
	{
		GetDlgItem(GetDlgItemID(Idx,LUT_SAT_LUMA))->GetWindowRect(&m_luma[Idx]);
		this->ScreenToClient(&m_luma[Idx]);
	}
	ResetUserSelPoint();
	memset(mSel,0,sizeof(USER_SEL_DATA)*LUTPIC_TOTAL);
	UpdateColor(g_pColorLut->GetDlgItemInt(IDC_LUT_GETCOLOR_Y),g_pColorLut->m_nGetColorHue);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CLUTSAT_LUMA::DrawUserSetting(CMemDCEx &MemDC,int index,int Y,int H)
{

	CPoint pt[32];
	char buf[40];
	CRect rectText;
	int i;

	memcpy(&pt,&g_pColorLut->pt_SL_Luma[index],sizeof(pt));

	for(i=0;i<11;i++)
	{
		pt[i].y=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[Y][i][H].Yoffset;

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
	memcpy(&g_pColorLut->pt_SL_Luma[index],pt,sizeof(pt));
}

void CLUTSAT_LUMA::DrawBMPColor(BITMAP *bmp,int nLayer1,int nLayer2,int nStartX,int nStartY,int nMaxWidth,int nMaxHeigth)
{
	int x, y;
	double dH, dS, dV;
	COLORRGB rgbout;
	for (x = 1; x <= nMaxWidth; x++)
	{
		for (y = 1; y <= nMaxHeigth; y++)
		{

			dH = nLayer2*360/32;//(double)360*x/nMaxWidth;
			
			dV = (double)st_vLevel[nLayer1]*4;
			if (((dV+32*4)-64*y*4/nMaxHeigth)<0)
				  dV = 0;
			else if (((dV+32*4)-64*y*4/nMaxHeigth)>1023)
				  dV = 1023;
            else
				  dV = ((dV+32*4)-64*y*4/nMaxHeigth);
			//dS = 384-((double) (384-383)*y/nMaxHeigth);
			dS=640*x/nMaxWidth;
 
			HSI2RGB(dH, dS, dV, rgbout.dR, rgbout.dG, rgbout.dB);
			
			CheckRGBRange(&rgbout);
				
			((DWORD*)bmp->bmBits)[(y+nStartY)*bmp->bmWidth+(x+nStartX)] = RGB(rgbout.dB, rgbout.dG, rgbout.dR);
//		fprintf(fp,"(%d.%d)=%d\n",x,y,((DWORD*)bmp.bmBits)[(y+nStartY)*bmp.bmWidth+(x+nStartX)]);
		}
	}
}

void CLUTSAT_LUMA::DrawBMPContent(CMemDCEx &MemDC)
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
			//TRACE("tx=%d\n",tx);
			sprintf(buf, "%d",tx);
			rectText.SetRect(MemDC.ValueToPoint((tx*2)-100,cMin), MemDC.ValueToPoint((tx*2)+100,cMin-4));
			MemDC.DrawColorText(buf,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,255,255));
		}
	}
}


void CLUTSAT_LUMA::DrawBG_LUMA(CMemDCEx &MemDC,int index)
{

	BITMAP bmp;
	int nStartX,nMaxWidth;
	int nStartY,nMaxHeigth;
	int nY;
	int nH;
	
	MemDC.GetBitmap(&bmp, TRUE, TRUE);
	MemDC.SetCoord(cX0,cY0,cX1,cY1);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	
	if(g_tooltype==TYPE_FPGA && SatBitType==1)
		GetSatBound(MemDC,&nStartX,&nMaxWidth,&nStartY,&nMaxHeigth,cMax,cMin);
	else
		GetPictureBound(MemDC,&nStartX,&nMaxWidth,&nStartY,&nMaxHeigth,cMax,cMin);

//----------Draw BG Color ---------------------------------

	nH=((CComboBox*)GetDlgItem(GetComboHUEID(index,LUT_SAT_LUMA)))->GetCurSel();
	nY=((CComboBox*)GetDlgItem(GetComboLUMAID(index,LUT_SAT_LUMA)))->GetCurSel();

//--------------------Draw BG color ---------------------------------------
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

void CLUTSAT_LUMA::OnPaint() 
{
	CPaintDC dc(this); // device context for painting	
	Draw();
	// Do not call CDialog::OnPaint() for painting messages
}

void CLUTSAT_LUMA::Draw()
{
	CMemDCEx MemDC_LUMA000(GetDlgItem(IDC_LUTSL_LUMA000));
	CMemDCEx MemDC_LUMA001(GetDlgItem(IDC_LUTSL_LUMA001));
	CMemDCEx MemDC_LUMA010(GetDlgItem(IDC_LUTSL_LUMA010));
	CMemDCEx MemDC_LUMA011(GetDlgItem(IDC_LUTSL_LUMA011));
	DrawBG_LUMA(MemDC_LUMA000,0);
	DrawBG_LUMA(MemDC_LUMA001,1);
	DrawBG_LUMA(MemDC_LUMA010,2);
	DrawBG_LUMA(MemDC_LUMA011,3);
}

void CLUTSAT_LUMA::OnLButtonDown(UINT nFlags, CPoint point) 
{
	
	for(int ItemIdx=0;ItemIdx<4;ItemIdx++)
	{
		
		if(m_luma[ItemIdx].PtInRect(point))
		{
			CCalcDCValue calcDC(GetDlgItem(GetDlgItemID(ItemIdx,LUT_SAT_LUMA)));
			calcDC.SetCoord(cX0,cY0,cX1,cY1);
			DPOINT dpoint = calcDC.PointToValue(point, TRUE);

			for(int PointIdx=0;PointIdx<12;PointIdx++)
			{
				if (CheckUserClick(LUT_SAT_LUMA,ItemIdx,PointIdx,dpoint))
				{
					mSel[ItemIdx].IsSelect=1;
					mSel[ItemIdx].SelPt=PointIdx;
					CountPointGap(LUT_SAT_LUMA,ItemIdx,PointIdx);
					break;
				}
			}

			if(mSel[ItemIdx].IsSelect==0)
			{	
				SetUserSelRange(TRUE,ItemIdx,dpoint,TRUE);
			}
		}
	}
	//----------------------------------------------------------------
	CDialog::OnLButtonDown(nFlags, point);
}


void CLUTSAT_LUMA::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if(GetUserClick())
	{
		g_pColorLut->SetUserActionStep(LUT_SAT_LUMA);
		g_pColorLut->GetStage1Color();
		SetUserClick(FALSE);
	}

	CheckUserSelPoint(LUT_SAT_LUMA);
	ResetUserSelRange();
	memset(mSel,0,sizeof(USER_SEL_DATA)*LUTPIC_TOTAL);
	Draw();
	
	CDialog::OnLButtonUp(nFlags, point);
}


void CLUTSAT_LUMA::OnMouseMove(UINT nFlags, CPoint point) 
{
	for(int PicIdx=LUTPIC1; PicIdx<LUTPIC_TOTAL; PicIdx++)
	{
		int cH=((CComboBox*)GetDlgItem(GetComboHUEID(PicIdx,LUT_SAT_LUMA)))->GetCurSel();
		int cY=((CComboBox*)GetDlgItem(GetComboLUMAID(PicIdx,LUT_SAT_LUMA)))->GetCurSel();
		int cS=mSel[PicIdx].SelPt;
		CCalcDCValue calcDC(GetDlgItem(GetDlgItemID(PicIdx,LUT_SAT_LUMA)));
		calcDC.SetCoord(cX0,cY0,cX1,cY1);
		DPOINT dpoint = calcDC.PointToValue(point, TRUE);
		
		if(mSel[PicIdx].IsSelect)
		{
			g_pColorLut->SetLUT_Yvalue(src_index,cH,cS,cY,dpoint.y);
			g_pColorLut->pt_SL_Luma[PicIdx][cS].y=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[cY][cS][cH].Yoffset;//dpoint.y;
			
			if(IsUserCanUsePos())
			{
				for(int PointIdx=0;PointIdx<11;PointIdx++)
				{
					if(IsUserSelectPoint(PicIdx,PointIdx))
					{
						g_pColorLut->SetLUT_Yvalue(src_index,cH,PointIdx,cY,dpoint.y+GetPointGap(PointIdx));
						g_pColorLut->pt_SL_Luma[PicIdx][PointIdx].y=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[cY][PointIdx][cH].Yoffset;//dpoint.y;
					}
				}
			}
			else
			{
				if(g_pColorLut->m_bsmoothfilteren)
					g_pColorLut->SetLUT_Smooth_Filter(SMOOTH_LUMA,1,cY,cS,cH);
			}
		}
		else if(m_luma[PicIdx].PtInRect(point) && IsUserSelRange(PicIdx))
		{	
			SetUserSelRange(TRUE,PicIdx,dpoint,FALSE);
		}

		if(mSel[PicIdx].IsSelect || IsUserSelRange(PicIdx))
		{
			CMemDCEx MemDC_LUMA(GetDlgItem(GetDlgItemID(PicIdx,LUT_SAT_LUMA)));
			DrawBG_LUMA(MemDC_LUMA,PicIdx);
			break;
		}
	}
	
	CDialog::OnMouseMove(nFlags, point);
}


BOOL CLUTSAT_LUMA::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	switch (wNotify)
	{
		case CBN_SELCHANGE:
		{
			for(int idx=LUTPIC1;idx<LUTPIC_TOTAL;idx++)
			{
				if(nCtrlID==GetComboLUMAID(idx,LUT_SAT_LUMA))
				{
					nLumaIdx[idx]=((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
				}
				else if(nCtrlID==GetComboHUEID(idx,LUT_SAT_LUMA))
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


void CLUTSAT_LUMA::UpdateColor(int LUMA,int HUE)
{
	LUMA=(LUMA/64)-1;
	if (LUMA<0) LUMA=0;
	HUE=HUE*4/45;

	TRACE("Hue=%d Luma=%d",HUE,LUMA);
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

void CLUTSAT_LUMA::CopyOneLayer(int DESC,int s_luma_layer,int s_hue_layer)
{
	int d_luma_layer,d_hue_layer;
	d_luma_layer=((CComboBox*)GetDlgItem(GetComboLUMAID(DESC,LUT_SAT_LUMA)))->GetCurSel();
	d_hue_layer=((CComboBox*)GetDlgItem(GetComboHUEID(DESC,LUT_SAT_LUMA)))->GetCurSel();
	
	g_pColorLut->SetLayerValue(LUT_SAT_LUMA,s_luma_layer,s_hue_layer,d_luma_layer,d_hue_layer);
}

int CLUTSAT_LUMA::CopyLayer(int SRC, int DESC)
{
	int s_luma_layer,s_hue_layer;

	s_luma_layer=((CComboBox*)GetDlgItem(GetComboLUMAID(SRC,LUT_SAT_LUMA)))->GetCurSel();
	s_hue_layer=((CComboBox*)GetDlgItem(GetComboHUEID(SRC,LUT_SAT_LUMA)))->GetCurSel();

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

	g_pColorLut->SetUserActionStep(LUT_SAT_LUMA);
	Draw();
	return 0;

}

void CLUTSAT_LUMA::OnRButtonDown(UINT nFlags, CPoint point)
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