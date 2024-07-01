/*
*SPDX-FileContributor:  LUTLUMA implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "LUTLUMA.h"
#include "CColorlutDlg.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern int src_index;
extern int SatBitType;
/////////////////////////////////////////////////////////////////////////////
// LUTLUMA dialog
extern CColorlutDlg* g_pColorLut;
LUTLUMA *g_pLUTLUMA=NULL;

void LUTLUMA::InitVariableDefault()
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
	cY0=-36;
	cX1=1500;
	cY1=33;
	cMin=-32;
	cMax=31;
}

void LUTLUMA::SetAllLumaSel()
{
	((CComboBox*)GetDlgItem(IDC_CBOLUMA_LUMA000))->SetCurSel(nLumaIdx[LUTPIC1]);
	((CComboBox*)GetDlgItem(IDC_CBOLUMA_LUMA001))->SetCurSel(nLumaIdx[LUTPIC2]);
	((CComboBox*)GetDlgItem(IDC_CBOLUMA_LUMA010))->SetCurSel(nLumaIdx[LUTPIC3]);
	((CComboBox*)GetDlgItem(IDC_CBOLUMA_LUMA011))->SetCurSel(nLumaIdx[LUTPIC4]);
}

void LUTLUMA::SetAllSatSel()
{
	((CComboBox*)GetDlgItem(IDC_CBOLUMA_SAT000))->SetCurSel(nSatIdx[LUTPIC1]);
	((CComboBox*)GetDlgItem(IDC_CBOLUMA_SAT001))->SetCurSel(nSatIdx[LUTPIC2]);
	((CComboBox*)GetDlgItem(IDC_CBOLUMA_SAT010))->SetCurSel(nSatIdx[LUTPIC3]);
	((CComboBox*)GetDlgItem(IDC_CBOLUMA_SAT011))->SetCurSel(nSatIdx[LUTPIC4]);
}

void LUTLUMA::InitComboSatLayer(int ComboxID,DWORD nSel)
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


void LUTLUMA::InitAllSatCombobox()
{
	InitComboSatLayer(IDC_CBOLUMA_SAT000,nSatIdx[LUTPIC1]);
	InitComboSatLayer(IDC_CBOLUMA_SAT001,nSatIdx[LUTPIC2]);
	InitComboSatLayer(IDC_CBOLUMA_SAT010,nSatIdx[LUTPIC3]);
	InitComboSatLayer(IDC_CBOLUMA_SAT011,nSatIdx[LUTPIC4]);
}

LUTLUMA::LUTLUMA(CWnd* pParent /*=NULL*/)
	: CDialog(LUTLUMA::IDD, pParent)
{
	//{{AFX_DATA_INIT(LUTLUMA)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	g_pLUTLUMA = (LUTLUMA*) this;
	InitVariableDefault();
	memset(mSel,0,sizeof(USER_SEL_DATA)*LUTPIC_TOTAL);

}


void LUTLUMA::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(LUTLUMA)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(LUTLUMA, CDialog)
	//{{AFX_MSG_MAP(LUTLUMA)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// LUTLUMA message handlers

BOOL LUTLUMA::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	for(int Idx=LUTPIC1;Idx<LUTPIC_TOTAL;Idx++)
	{
		GetDlgItem(GetDlgItemID(Idx,LUT_LUMA))->GetWindowRect(&m_luma[Idx]);
		this->ScreenToClient(&m_luma[Idx]);
	}
	ResetUserSelPoint();
	InitAllSatCombobox();
	memset(mSel,0,sizeof(USER_SEL_DATA)*LUTPIC_TOTAL);
	UpdateColor(g_pColorLut->GetDlgItemInt(IDC_LUT_GETCOLOR_Y),g_pColorLut->GetDlgItemInt(IDC_LUT_GETCOLOR_Sat));
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void LUTLUMA::DrawUserSetting(CMemDCEx &MemDC,int index,int Y,int S)
{
	CPoint pt[32];
	char buf[40];
	CRect rectText;
	int i;

	memcpy(&pt,&g_pColorLut->ptLuma[index],sizeof(pt));

	for(i=0;i<32;i++)
	{
		pt[i].y=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[Y][S][i].Yoffset;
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
	sprintf(buf, "%d",g_pColorLut->m_nGetColorHue);
	rectText.SetRect(MemDC.ValueToPoint(g_pColorLut->m_nGetColorHue*4-30,-5), MemDC.ValueToPoint(g_pColorLut->m_nGetColorHue*4+100, 0));
	MemDC.DrawColorText(buf,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,255,0));
	MemDC.EllipseValueEx(g_pColorLut->m_nGetColorHue*4, 0, 1, CONST_COLOR_R, CONST_COLOR_R, 3);
	memcpy(&g_pColorLut->ptLuma[index],pt,sizeof(pt));
}

void LUTLUMA::DrawBMPColor(BITMAP *bmp,int nLayer,int nS,int nStartX,int nStartY,int nMaxWidth,int nMaxHeigth)
{
	int x, y;
	double dH, dS, dV;
	COLORRGB rgbout;
	
	for (x = 1; x <= nMaxWidth; x++)
	{
		for (y = 1; y <= nMaxHeigth; y++)
		{
			dV = (double)st_vLevel[nLayer]*4;

			if (((dV+32*4)-64*y*4/nMaxHeigth)<0)
				  dV = 0;
			else if (((dV+32*4)-64*y*4/nMaxHeigth)>1023)
				  dV = 1023;
            else
				  dV = ((dV+32*4)-64*y*4/nMaxHeigth);

			//dS = 384-((double) (384-383)*y/nMaxHeigth);
			dS=(nS*64)-y/nMaxHeigth;
			dH = (double)360*x/nMaxWidth;	

			HSI2RGB(dH, dS, dV, rgbout.dR, rgbout.dG, rgbout.dB);
			CheckRGBRange(&rgbout);
			
			//if (32 == bmp.bmBitsPixel)
			((DWORD*)bmp->bmBits)[(y+nStartY)*bmp->bmWidth+(x+nStartX)] = RGB(rgbout.dB, rgbout.dG, rgbout.dR);
			//else
			//	((WORD*)bmp.bmBits)[(y+nStartY)*bmp.bmWidth+(x+nStartX)] = RGB16_565(nB>>2, nG>>2, nR>>2);
		}
	}
}

void LUTLUMA::DrawBMPContent(CMemDCEx &MemDC)
{
	int i;
	char buf[40];
	CRect rectText;
	
	MemDC.DrawValueColorLine(0, 0, 1395, 0, PS_SOLID, 2, RGB(96,96,96));

	for(i=cMin;i<cMax;i++)
	{
		MemDC.DrawValueColorLine(0, i, 1395, i, PS_DOT, 1, RGB(96,96,96));
	}

	for(i=0;i<32;i++)
	{
		if((i%4)==0)
		{
			int tx=(i*45/4);
			sprintf(buf, "%d",tx);
			rectText.SetRect(MemDC.ValueToPoint(tx*4-20,-32), MemDC.ValueToPoint(tx*4+100,-36));
			MemDC.DrawColorText(buf,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,255,255));
		}
	}
}

void LUTLUMA::DrawBG_LUMA(CMemDCEx &MemDC,int index)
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

	nLayer=((CComboBox*)GetDlgItem(GetComboLUMAID(index,LUT_LUMA)))->GetCurSel();
	nS=((CComboBox*)GetDlgItem(GetComboSATID(index,LUT_LUMA)))->GetCurSel();


//--------------------Draw BG color ---------------------------------------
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

void LUTLUMA::Draw()
{
	CMemDCEx MemDC_LUMA000(GetDlgItem(IDC_LUT_LUMA000));
	CMemDCEx MemDC_LUMA001(GetDlgItem(IDC_LUT_LUMA001));
	CMemDCEx MemDC_LUMA010(GetDlgItem(IDC_LUT_LUMA010));
	CMemDCEx MemDC_LUMA011(GetDlgItem(IDC_LUT_LUMA011));
	DrawBG_LUMA(MemDC_LUMA000,0);
	DrawBG_LUMA(MemDC_LUMA001,1);
	DrawBG_LUMA(MemDC_LUMA010,2);
	DrawBG_LUMA(MemDC_LUMA011,3);
}


void LUTLUMA::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	Draw();
	
	// Do not call CDialog::OnPaint() for painting messages
}

void LUTLUMA::OnLButtonDown(UINT nFlags, CPoint point) 
{
	
	//----------------------------------------------------------------

	for(int ItemIdx=0;ItemIdx<4;ItemIdx++)
	{
		if(m_luma[ItemIdx].PtInRect(point))
		{
			CCalcDCValue calcDC(GetDlgItem(GetDlgItemID(ItemIdx,LUT_LUMA)));
			calcDC.SetCoord(cX0,cY0,cX1,cY1);
			DPOINT dpoint = calcDC.PointToValue(point, TRUE);

			for(int PointIdx=0;PointIdx<32;PointIdx++)
			{
				if(CheckUserClick(LUT_LUMA,ItemIdx,PointIdx,dpoint))
				{
					g_pLUTLUMA->mSel[ItemIdx].IsSelect = 1;
					g_pLUTLUMA->mSel[ItemIdx].SelPt = PointIdx;
					CountPointGap(LUT_LUMA,ItemIdx,PointIdx);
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


void LUTLUMA::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if(GetUserClick())
	{
		g_pColorLut->SetUserActionStep(LUT_LUMA);
		g_pColorLut->GetStage1Color();
		SetUserClick(FALSE);
	}

	CheckUserSelPoint(LUT_LUMA);
	ResetUserSelRange();
	memset(mSel,0,sizeof(USER_SEL_DATA)*LUTPIC_TOTAL);
	Draw();
	
	CDialog::OnLButtonUp(nFlags, point);
}

void LUTLUMA::OnMouseMove(UINT nFlags, CPoint point) 
{
	//int cH=((g_pColorLut->m_nGetColorHue))/45;
	for(int PicIdx=LUTPIC1; PicIdx<LUTPIC_TOTAL; PicIdx++)
	{
		int cY=((CComboBox*)GetDlgItem(GetComboLUMAID(PicIdx,LUT_LUMA)))->GetCurSel();
		int cS=((CComboBox*)GetDlgItem(GetComboSATID(PicIdx,LUT_LUMA)))->GetCurSel();
		int cH=mSel[PicIdx].SelPt;
		CCalcDCValue calcDC(GetDlgItem(GetDlgItemID(PicIdx,LUT_LUMA)));
		calcDC.SetCoord(cX0,cY0,cX1,cY1);
		DPOINT dpoint = calcDC.PointToValue(point, TRUE);
		
		if(mSel[PicIdx].IsSelect)
		{
			g_pColorLut->SetLUT_Yvalue(src_index,cH,cS,cY,dpoint.y);
			g_pColorLut->ptLuma[PicIdx][cH].y=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[cY][cS][cH].Yoffset;//dpoint.y;

			if(IsUserCanUsePos())
			{
				for(int PointIdx=0;PointIdx<32;PointIdx++)
				{
					if(IsUserSelectPoint(PicIdx,PointIdx))
					{
						g_pColorLut->SetLUT_Yvalue(src_index,PointIdx,cS,cY,dpoint.y+GetPointGap(PointIdx));
						g_pColorLut->ptLuma[PicIdx][PointIdx].y=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[cY][cS][PointIdx].Yoffset;
					}
				}
			}
			else
			{
				if(g_pColorLut->m_bsmoothfilteren)
					g_pColorLut->SetLUT_Smooth_Filter(SMOOTH_LUMA,0,cY,cS,cH);
			}
		}
		else if(m_luma[PicIdx].PtInRect(point) && IsUserSelRange(PicIdx))
		{	
			SetUserSelRange(TRUE,PicIdx,dpoint,FALSE);
		}

		if(mSel[PicIdx].IsSelect || IsUserSelRange(PicIdx))
		{
			CMemDCEx MemDC_LUMA(GetDlgItem(GetDlgItemID(PicIdx,LUT_LUMA)));
			DrawBG_LUMA(MemDC_LUMA,PicIdx);
			break;
		}
	}
	
	CDialog::OnMouseMove(nFlags, point);
}

BOOL LUTLUMA::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	switch (wNotify)
	{
		case CBN_SELCHANGE:
		{
			for(int idx=LUTPIC1;idx<LUTPIC_TOTAL;idx++)
			{
				if(nCtrlID==GetComboLUMAID(idx,LUT_LUMA))
				{
					nLumaIdx[idx]=((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
					break;
				}
				else if(nCtrlID==GetComboSATID(idx,LUT_LUMA))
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

void LUTLUMA::UpdateColor(int LUMA,int SAT)
{
	 LUMA=(LUMA/64)-1;
	 if (LUMA<0) LUMA=0;
	 SAT=(SAT/64)-1;
	 if (SAT<0) SAT=0;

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


void LUTLUMA::CopyOneLayer(int DESC,int s_luma_layer,int s_sat_layer)
{
	int d_luma_layer,d_sat_layer;
	d_luma_layer=((CComboBox*)g_pLUTLUMA->GetDlgItem(GetComboLUMAID(DESC,LUT_LUMA)))->GetCurSel();
	d_sat_layer=((CComboBox*)g_pLUTLUMA->GetDlgItem(GetComboSATID(DESC,LUT_LUMA)))->GetCurSel();
	
	g_pColorLut->SetLayerValue(LUT_LUMA,s_luma_layer,s_sat_layer,d_luma_layer,d_sat_layer);
}

int LUTLUMA::CopyLayer(int SRC, int DESC)
{
	int s_luma_layer,s_sat_layer;

	//sprintf(buf,"SRC=%d,DESC=%d",SRC,DESC);

	s_luma_layer=((CComboBox*)GetDlgItem(GetComboLUMAID(SRC,LUT_LUMA)))->GetCurSel();
	s_sat_layer=((CComboBox*)GetDlgItem(GetComboSATID(SRC,LUT_LUMA)))->GetCurSel();

	if(DESC!=4)
	{
		CopyOneLayer(DESC,s_luma_layer,s_sat_layer);
	}
	else //all do
	{
		CopyOneLayer(0,s_luma_layer,s_sat_layer);
		CopyOneLayer(1,s_luma_layer,s_sat_layer);
		CopyOneLayer(2,s_luma_layer,s_sat_layer);
		CopyOneLayer(3,s_luma_layer,s_sat_layer);
	}
	g_pColorLut->SetUserActionStep(LUT_LUMA);
	Draw();
	return 0;

}

void LUTLUMA::OnRButtonDown(UINT nFlags, CPoint point)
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


