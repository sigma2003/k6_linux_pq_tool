/*
*SPDX-FileContributor:  LUTHUE implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "LUTHUE.h"
#include "LUTLUMA.h"
#include "CColorlutDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// LUTHUE dialog
extern CColorlutDlg* g_pColorLut;
extern int src_index;
extern int SatBitType;
LUTHUE *g_pLUTHUE=NULL;

void InitUserSelData()
{
	memset(g_pLUTHUE->mSel,0,sizeof(USER_SEL_DATA)*LUTPIC_TOTAL);
}

void LUTHUE::InitVariableDefault()
{
	nLumaIdx[LUTPIC1]=0;
	nLumaIdx[LUTPIC2]=1;
	nLumaIdx[LUTPIC3]=0;
	nLumaIdx[LUTPIC4]=1;
	nSatIdx[LUTPIC1]=0;
	nSatIdx[LUTPIC2]=0;
	nSatIdx[LUTPIC3]=1;
	nSatIdx[LUTPIC4]=1;
	cX0=-50;
	cY0=-20;
	cX1=1500;
	cY1=16;
	cMin=-16;
	cMax=15;
}

void LUTHUE::SetAllLumaSel()
{
	((CComboBox*)GetDlgItem(IDC_COMBO_LUMA000))->SetCurSel(nLumaIdx[LUTPIC1]);
	((CComboBox*)GetDlgItem(IDC_COMBO_LUMA001))->SetCurSel(nLumaIdx[LUTPIC2]);
	((CComboBox*)GetDlgItem(IDC_COMBO_LUMA010))->SetCurSel(nLumaIdx[LUTPIC3]);
	((CComboBox*)GetDlgItem(IDC_COMBO_LUMA011))->SetCurSel(nLumaIdx[LUTPIC4]);
}

void LUTHUE::SetAllSatSel()
{
	((CComboBox*)GetDlgItem(IDC_COMBO_SAT000))->SetCurSel(nSatIdx[LUTPIC1]);
	((CComboBox*)GetDlgItem(IDC_COMBO_SAT001))->SetCurSel(nSatIdx[LUTPIC2]);
	((CComboBox*)GetDlgItem(IDC_COMBO_SAT010))->SetCurSel(nSatIdx[LUTPIC3]);
	((CComboBox*)GetDlgItem(IDC_COMBO_SAT011))->SetCurSel(nSatIdx[LUTPIC4]);
}

void LUTHUE::InitComboSatLayer(int ComboxID,DWORD nSel)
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


void LUTHUE::InitAllSatCombobox()
{
	InitComboSatLayer(IDC_COMBO_SAT000,nSatIdx[LUTPIC1]);
	InitComboSatLayer(IDC_COMBO_SAT001,nSatIdx[LUTPIC2]);
	InitComboSatLayer(IDC_COMBO_SAT010,nSatIdx[LUTPIC3]);
	InitComboSatLayer(IDC_COMBO_SAT011,nSatIdx[LUTPIC4]);
}

LUTHUE::LUTHUE(CWnd* pParent /*=NULL*/)
	: CDialog(LUTHUE::IDD, pParent)
{
	//{{AFX_DATA_INIT(LUTHUE)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	g_pLUTHUE = (LUTHUE*) this;
	InitVariableDefault();
	memset(mSel,0,sizeof(USER_SEL_DATA)*LUTPIC_TOTAL);
}


void LUTHUE::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(LUTHUE)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(LUTHUE, CDialog)
	//{{AFX_MSG_MAP(LUTHUE)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// LUTHUE message handlers

BOOL LUTHUE::OnInitDialog() 
{
	CDialog::OnInitDialog();

	for(int Idx=LUTPIC1;Idx<LUTPIC_TOTAL;Idx++)
	{
		GetDlgItem(GetDlgItemID(Idx,LUT_HUE))->GetWindowRect(&m_hue[Idx]);
		this->ScreenToClient(&m_hue[Idx]);
	}

	InitUserSelData();
	InitAllSatCombobox();
	ResetUserSelPoint();
	UpdateColor(g_pColorLut->GetDlgItemInt(IDC_LUT_GETCOLOR_Y),g_pColorLut->GetDlgItemInt(IDC_LUT_GETCOLOR_Sat));
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void LUTHUE::DrawUserSetting(CMemDCEx &MemDC,int index,int Y,int S)
{
	CPoint pt[32];
	char buf[40];
	CRect rectText;
	int i;

	memcpy(pt,g_pColorLut->ptHue[index],sizeof(CPoint)*32);

	for(i=0;i<32;i++)
	{
		pt[i].y=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[Y][S][i].Hoffset;
	}

	for(i=0;i<32;i++)
	{
		if(IsUserSelectPoint(index,i))
		{
			SetUserCanUsePos(TRUE);
			MemDC.EllipseValueEx(pt[i].x,pt[i].y, 1, CONST_COLOR_C, CONST_COLOR_C, 3);
		}
		else if((i==(g_pColorLut->m_nGetColorHue*4/45))||(i==((g_pColorLut->m_nGetColorHue*4/45)+1)))
		{
			MemDC.DrawValueColorLine(i*45, cMin, i*45, cMax, PS_DOT, 1, RGB(96,96,96));
			MemDC.EllipseValueEx(pt[i].x,pt[i].y, 1, CONST_COLOR_G, CONST_COLOR_G, 3);
		}//if
		else
		{
			MemDC.EllipseValueEx(pt[i].x,pt[i].y, 1, CONST_COLOR_W, CONST_COLOR_W, 3);
		}
	}//for

	sprintf_s(buf, "%d",g_pColorLut->m_nGetColorHue);
	rectText.SetRect(MemDC.ValueToPoint(g_pColorLut->m_nGetColorHue*4-30,-5), MemDC.ValueToPoint(g_pColorLut->m_nGetColorHue*4+100, 0));
	MemDC.DrawColorText(buf,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,255,0));
	MemDC.EllipseValueEx(g_pColorLut->m_nGetColorHue*4, 0, 1, CONST_COLOR_R, CONST_COLOR_R, 3);
	memcpy(g_pColorLut->ptHue[index],pt,sizeof(CPoint)*32);
}

void LUTHUE::DrawBMPColor(BITMAP *bmp,int nLayer,int nS,int nStartX,int nStartY,int nMaxWidth,int nMaxHeigth)
{
	int x, y;
	double dH, dS, dV;
	COLORRGB rgbout;
	for (x = 1; x <= nMaxWidth; x++)
	{
		for (y = 1; y <= nMaxHeigth; y++)
		{

			dH = (double)360*x/nMaxWidth;
			
			if   (((dH+15)-32*y/nMaxHeigth)<0)       
					dH=(double)((dH+15)-32*y/nMaxHeigth)+360;
			else if (((dH+15)-32*y/nMaxHeigth)>360)  
					dH=(double)((dH+15)-32*y/nMaxHeigth)-360;
			else                                                 
					dH=(double)((dH+15)-32*y/nMaxHeigth);
			
			dV = (double)st_vLevel[nLayer]*4;
			
			dS=nS*64;		

			HSI2RGB(dH, dS, dV, rgbout.dR, rgbout.dG, rgbout.dB);
			
			CheckRGBRange(&rgbout);
			//if (32 == bmp.bmBitsPixel)
			((DWORD*)bmp->bmBits)[(y+nStartY)*bmp->bmWidth+(x+nStartX)] = RGB(rgbout.dB, rgbout.dG, rgbout.dR);
			//else
			//	((WORD*)bmp.bmBits)[(y+nStartY)*bmp.bmWidth+(x+nStartX)] = RGB16_565(nB>>2, nG>>2, nR>>2);
		}
	}
}

void LUTHUE::DrawBMPContent(CMemDCEx &MemDC)
{
	int i;
	char buf[40];
	CRect rectText;

	MemDC.DrawValueColorLine(0, 0, 1395, 0, PS_SOLID, 2, RGB(96,96,96));
	
	for(i=-16;i<15;i++)
	{
		MemDC.DrawValueColorLine(0, i, 1395, i, PS_DOT, 1, RGB(96,96,96));
	}

	for(i=0;i<32;i++)
	{
		if((i%4)==0)
		{
			int tx=(i*45/4);
			sprintf(buf, "%d",tx);
			rectText.SetRect(MemDC.ValueToPoint(tx*4-20,-30), MemDC.ValueToPoint(tx*4+100,-5));
			MemDC.DrawColorText(buf,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,255,255));
		}
	}
}

void LUTHUE::DrawBG_HUE(CMemDCEx &MemDC,int index)
{
//	return;//0328
	BITMAP bmp;

	int nStartX,nMaxWidth;
	int nStartY,nMaxHeigth;
	int nLayer;
	int nS;

	MemDC.GetBitmap(&bmp, TRUE, TRUE);

	MemDC.SetCoord(cX0,cY0,cX1,cY1);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));

	GetPictureBound(MemDC,&nStartX,&nMaxWidth,&nStartY,&nMaxHeigth,cMax,cMin);


//--------------------Draw BG color ---------------------------------------
	nLayer=((CComboBox*)GetDlgItem(GetComboLUMAID(index,LUT_HUE)))->GetCurSel();
	nS=((CComboBox*)GetDlgItem(GetComboSATID(index,LUT_HUE)))->GetCurSel();

	if (nLayer > 15) 
		nLayer = 15;
	else if (nLayer < 0) 
		nLayer = 0;

	DrawBMPColor(&bmp,nLayer,nS,nStartX,nStartY,nMaxWidth,nMaxHeigth);
	MemDC.UpdateBmpDataToMemDC();
//--------------------------------------------------------------------------------------
	DrawBMPContent(MemDC);
	DrawUserSelRange(MemDC,index);
	DrawUserSetting(MemDC,index,nLayer,nS);
}


void LUTHUE::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
//	return;//0328
	Draw();
	// Do not call CDialog::OnPaint() for painting messages
}


void LUTHUE::Draw()
{

	CMemDCEx MemDC_HUE000(GetDlgItem(IDC_LUT_HUE000));
	CMemDCEx MemDC_HUE001(GetDlgItem(IDC_LUT_HUE001));
	CMemDCEx MemDC_HUE010(GetDlgItem(IDC_LUT_HUE010));
	CMemDCEx MemDC_HUE011(GetDlgItem(IDC_LUT_HUE011));
	DrawBG_HUE(MemDC_HUE000,0);
	DrawBG_HUE(MemDC_HUE001,1);
	DrawBG_HUE(MemDC_HUE010,2);
	DrawBG_HUE(MemDC_HUE011,3);

}

void LUTHUE::OnLButtonDown(UINT nFlags, CPoint point) 
{
	for(int ItemIdx=0;ItemIdx<4;ItemIdx++)
	{
		if(m_hue[ItemIdx].PtInRect(point))
		{
			CCalcDCValue calcDC(GetDlgItem(GetDlgItemID(ItemIdx,LUT_HUE)));
			calcDC.SetCoord(cX0,cY0,cX1,cY1);
			DPOINT dpoint = calcDC.PointToValue(point, TRUE);
			for(int PointIdx=0;PointIdx<32;PointIdx++)
			{
				if(CheckUserClick(LUT_HUE,ItemIdx,PointIdx,dpoint))
				{
					g_pLUTHUE->mSel[ItemIdx].IsSelect = 1;
					g_pLUTHUE->mSel[ItemIdx].SelPt = PointIdx;
					
					CountPointGap(LUT_HUE,ItemIdx,PointIdx);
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

void LUTHUE::OnLButtonUp(UINT nFlags, CPoint point) 
{	
	if(GetUserClick())
	{
		g_pColorLut->SetUserActionStep(LUT_HUE);
		g_pColorLut->GetStage1Color();
		SetUserClick(FALSE);
	}
	CheckUserSelPoint(LUT_HUE);
	ResetUserSelRange();

	InitUserSelData();
	Draw();

	CDialog::OnLButtonUp(nFlags, point);
}

void LUTHUE::OnMouseMove(UINT nFlags, CPoint point) 
{
	//int cH=((g_pColorLut->m_nGetColorHue))/45;

	for(int PicIdx=LUTPIC1; PicIdx<LUTPIC_TOTAL; PicIdx++)
	{
		int cY=((CComboBox*)GetDlgItem(GetComboLUMAID(PicIdx,LUT_HUE)))->GetCurSel();
		int cS=((CComboBox*)GetDlgItem(GetComboSATID(PicIdx,LUT_HUE)))->GetCurSel();
		int SelectPoint = mSel[PicIdx].SelPt;
		
		CCalcDCValue calcDC(GetDlgItem(GetDlgItemID(PicIdx,LUT_HUE)));
		calcDC.SetCoord(cX0,cY0,cX1,cY1);

		DPOINT dpoint = calcDC.PointToValue(point, TRUE);
		if(mSel[PicIdx].IsSelect)
		{
			g_pColorLut->SetLUT_Hvalue(src_index,SelectPoint,cS,cY,dpoint.y);
			g_pColorLut->ptHue[PicIdx][SelectPoint].y=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[cY][cS][SelectPoint].Hoffset;//dpoint.y;
			
			if(IsUserCanUsePos())
			{
				for(int PointIdx=0;PointIdx<32;PointIdx++)
				{
					if(IsUserSelectPoint(PicIdx,PointIdx))
					{
						g_pColorLut->SetLUT_Hvalue(src_index,PointIdx,cS,cY,dpoint.y+GetPointGap(PointIdx));
						g_pColorLut->ptHue[PicIdx][PointIdx].y=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[cY][cS][PointIdx].Hoffset;
					}
				}
			}
			else
			{
				if(g_pColorLut->m_bsmoothfilteren)
					g_pColorLut->SetLUT_Smooth_Filter(SMOOTH_HUE,0,cY,cS,SelectPoint);
			}
		}
		else if(m_hue[PicIdx].PtInRect(point) && IsUserSelRange(PicIdx))
		{	
			SetUserSelRange(TRUE,PicIdx,dpoint,FALSE);
		}

		if(mSel[PicIdx].IsSelect || IsUserSelRange(PicIdx))
		{
			CMemDCEx MemDC_HUE(GetDlgItem(GetDlgItemID(PicIdx,LUT_HUE)));
			DrawBG_HUE(MemDC_HUE,PicIdx);
			break;
		}
	}

	CDialog::OnMouseMove(nFlags, point);
}

BOOL LUTHUE::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	TRACE("1.%d.....\n",nCtrlID);
	
	switch (wNotify)
	{
		case CBN_SELCHANGE:
		{
			for(int idx=LUTPIC1;idx<LUTPIC_TOTAL;idx++)
			{
				if(nCtrlID==GetComboLUMAID(idx,LUT_HUE))
				{
					nLumaIdx[idx]=((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
					break;
				}
				else if(nCtrlID==GetComboSATID(idx,LUT_HUE))
				{
					nSatIdx[idx]=((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
					break;
				}
			}
			Draw();
			break;
		}
		
		case BN_CLICKED:
		{
			break;
		}
	}
	
	return CDialog::OnCommand(wParam, lParam);
}


void LUTHUE::UpdateColor(int LUMA,int SAT)
{
	LUMA=(LUMA/64)-1;
	if (LUMA<0) LUMA=0;

	nLumaIdx[LUTPIC1] = LUMA;
	nLumaIdx[LUTPIC2] = (LUMA+1)%16;
	nLumaIdx[LUTPIC3] = LUMA;
	nLumaIdx[LUTPIC4] = (LUMA+1)%16;

	nSatIdx[LUTPIC1] = GetSatIndex();
	nSatIdx[LUTPIC2] = GetSatIndex();
	nSatIdx[LUTPIC3] = GetSatIndex()+1;
	nSatIdx[LUTPIC4] = GetSatIndex()+1;

	SetTableLayerValue();
	SetAllLumaSel();
	SetAllSatSel();
}

void LUTHUE::CopyOneLayer(int DESC,int s_luma_layer,int s_sat_layer)
{
	int d_luma_layer,d_sat_layer;
	d_luma_layer=((CComboBox*)g_pLUTHUE->GetDlgItem(GetComboLUMAID(DESC,LUT_HUE)))->GetCurSel();
	d_sat_layer=((CComboBox*)g_pLUTHUE->GetDlgItem(GetComboSATID(DESC,LUT_HUE)))->GetCurSel();
	
	g_pColorLut->SetLayerValue(LUT_HUE,s_luma_layer,s_sat_layer,d_luma_layer,d_sat_layer);
}

void LUTHUE::CopyLayer(int SRC, int DESC)
{
	int s_luma_layer,s_sat_layer;
	//sprintf(buf,"SRC=%d,DESC=%d",SRC,DESC);

	s_luma_layer=((CComboBox*)GetDlgItem(GetComboLUMAID(SRC,LUT_HUE)))->GetCurSel();
	s_sat_layer=((CComboBox*)GetDlgItem(GetComboSATID(SRC,LUT_HUE)))->GetCurSel();

	if(DESC!=4)  //all do
	{
		CopyOneLayer(DESC,s_luma_layer,s_sat_layer);
	}
	else
	{
		CopyOneLayer(0,s_luma_layer,s_sat_layer);
		CopyOneLayer(1,s_luma_layer,s_sat_layer);
		CopyOneLayer(2,s_luma_layer,s_sat_layer);
		CopyOneLayer(3,s_luma_layer,s_sat_layer);
	}
	g_pColorLut->SetUserActionStep(LUT_HUE);
	Draw();
}

void LUTHUE::OnRButtonDown(UINT nFlags, CPoint point)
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

		TRACE("nSelection=%d",nSelection);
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

