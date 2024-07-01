/*
*SPDX-FileContributor:  LUMASAT implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "LUTSAT.h"
#include "CColorlutDlg.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// LUTSAT dialog
extern CColorlutDlg* g_pColorLut;
extern int src_index;
extern int SatBitType;
LUTSAT *g_pLUTSAT=NULL;

void LUTSAT::InitVariableDefault()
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
	cY0=-12;
	cX1=1500;
	cY1=24;
	cMin=-8;
	cMax=23;
}

void LUTSAT::SetAllLumaSel()
{
	((CComboBox*)GetDlgItem(IDC_CBOSAT_LUMA000))->SetCurSel(nLumaIdx[LUTPIC1]);
	((CComboBox*)GetDlgItem(IDC_CBOSAT_LUMA001))->SetCurSel(nLumaIdx[LUTPIC2]);
	((CComboBox*)GetDlgItem(IDC_CBOSAT_LUMA010))->SetCurSel(nLumaIdx[LUTPIC3]);
	((CComboBox*)GetDlgItem(IDC_CBOSAT_LUMA011))->SetCurSel(nLumaIdx[LUTPIC4]);
}

void LUTSAT::SetAllSatSel()
{
	((CComboBox*)GetDlgItem(IDC_CBOSAT_SAT000))->SetCurSel(nSatIdx[LUTPIC1]);
	((CComboBox*)GetDlgItem(IDC_CBOSAT_SAT001))->SetCurSel(nSatIdx[LUTPIC2]);
	((CComboBox*)GetDlgItem(IDC_CBOSAT_SAT010))->SetCurSel(nSatIdx[LUTPIC3]);
	((CComboBox*)GetDlgItem(IDC_CBOSAT_SAT011))->SetCurSel(nSatIdx[LUTPIC4]);
}

void LUTSAT::InitComboSatLayer(int ComboxID,DWORD nSel)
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


void LUTSAT::InitAllSatCombobox()
{
	InitComboSatLayer(IDC_CBOSAT_SAT000,nSatIdx[LUTPIC1]);
	InitComboSatLayer(IDC_CBOSAT_SAT001,nSatIdx[LUTPIC2]);
	InitComboSatLayer(IDC_CBOSAT_SAT010,nSatIdx[LUTPIC3]);
	InitComboSatLayer(IDC_CBOSAT_SAT011,nSatIdx[LUTPIC4]);
}

LUTSAT::LUTSAT(CWnd* pParent /*=NULL*/)
	: CDialog(LUTSAT::IDD, pParent)
{
	//{{AFX_DATA_INIT(LUTListCtrlExSAT)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	g_pLUTSAT = (LUTSAT*) this;

	InitVariableDefault();
	memset(mSel,0,sizeof(USER_SEL_DATA)*LUTPIC_TOTAL);
}


void LUTSAT::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(LUTSAT)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(LUTSAT, CDialog)
	//{{AFX_MSG_MAP(LUTSAT)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// LUTSAT message handlers

BOOL LUTSAT::OnInitDialog() 
{
	CDialog::OnInitDialog();

	for(int Idx=LUTPIC1;Idx<LUTPIC_TOTAL;Idx++)
	{
		GetDlgItem(GetDlgItemID(Idx,LUT_SAT))->GetWindowRect(&m_sat[Idx]);
		this->ScreenToClient(&m_sat[Idx]);
	}
	
	ResetUserSelPoint();
	InitAllSatCombobox();
	memset(mSel,0,sizeof(USER_SEL_DATA)*LUTPIC_TOTAL);
	UpdateColor(g_pColorLut->GetDlgItemInt(IDC_LUT_GETCOLOR_Y),g_pColorLut->GetDlgItemInt(IDC_LUT_GETCOLOR_Sat));
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void LUTSAT::DrawUserSetting(CMemDCEx &MemDC,int index,int Y,int S)
{
	CPoint pt[32];
	char buf[40];
	CRect rectText;
	int i;

	memcpy(&pt,&g_pColorLut->ptSat[index],sizeof(pt));

	for(i=0;i<32;i++)
	{
		pt[i].y=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[Y][S][i].Soffset;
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

	memcpy(&g_pColorLut->ptSat[index],pt,sizeof(pt));
}

void LUTSAT::DrawBMPColor(BITMAP *bmp,int nLayer,int nS,int nStartX,int nStartY,int nMaxWidth,int nMaxHeigth)
{
	int x, y;
	double dH, dS, dV;
	COLORRGB rgbout;

	for (x = 1; x <= nMaxWidth; x++)
	{
		for (y = 1; y <= nMaxHeigth; y++)
		{
			dV = (double)st_vLevel[nLayer]*4;

			dS=nS*64*(32*(nMaxHeigth-y)/nMaxHeigth+8)/16;

			dH = (double)360*x/nMaxWidth;

			HSI2RGB(dH, dS, dV, rgbout.dR, rgbout.dG, rgbout.dB);

			((DWORD*)bmp->bmBits)[(y+nStartY)*bmp->bmWidth+(x+nStartX)] = RGB(rgbout.dB, rgbout.dG, rgbout.dR);
		}
	}
}

void LUTSAT::DrawBMPContent(CMemDCEx &MemDC)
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
			rectText.SetRect(MemDC.ValueToPoint(tx*4-20,cMin), MemDC.ValueToPoint(tx*4+100,cMin-4));
			MemDC.DrawColorText(buf,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,255,255));
		}
	}
}

void LUTSAT::DrawBG_SAT(CMemDCEx &MemDC,int index)
{

	BITMAP bmp;
	int nStartX,nStartY;
	int nMaxWidth,nMaxHeigth;
	int nLayer;
	int nS;	

	
	MemDC.GetBitmap(&bmp, TRUE, TRUE);
	MemDC.SetCoord(cX0,cY0,cX1,cY1);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));

	GetPictureBound(MemDC,&nStartX,&nMaxWidth,&nStartY,&nMaxHeigth,cMax,cMin);

//----------Draw BG Color ---------------------------------

	nLayer=((CComboBox*)GetDlgItem(GetComboLUMAID(index,LUT_SAT)))->GetCurSel();
	nS=((CComboBox*)GetDlgItem(GetComboSATID(index,LUT_SAT)))->GetCurSel();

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

void LUTSAT::Draw()
{
	CMemDCEx MemDC_SAT000(GetDlgItem(IDC_LUT_SAT000));
	CMemDCEx MemDC_SAT001(GetDlgItem(IDC_LUT_SAT001));
	CMemDCEx MemDC_SAT010(GetDlgItem(IDC_LUT_SAT010));
	CMemDCEx MemDC_SAT011(GetDlgItem(IDC_LUT_SAT011));
	DrawBG_SAT(MemDC_SAT000,0);
	DrawBG_SAT(MemDC_SAT001,1);
	DrawBG_SAT(MemDC_SAT010,2);
	DrawBG_SAT(MemDC_SAT011,3);
}


void LUTSAT::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	Draw();
	// Do not call CDialog::OnPaint() for painting messages
}

void LUTSAT::OnLButtonDown(UINT nFlags, CPoint point) 
{
	for(int ItemIdx=0;ItemIdx<4;ItemIdx++)
	{
		if(m_sat[ItemIdx].PtInRect(point))
		{
			TRACE("ItemIdx = %d",ItemIdx);
			CCalcDCValue calcDC(GetDlgItem(GetDlgItemID(ItemIdx,LUT_SAT)));
			calcDC.SetCoord(cX0,cY0,cX1,cY1);
			DPOINT dpoint = calcDC.PointToValue(point, TRUE);
			
			for(int PointIdx=0;PointIdx<32;PointIdx++)
			{
				if (CheckUserClick(LUT_SAT,ItemIdx,PointIdx,dpoint))
				{
					
					mSel[ItemIdx].IsSelect=1;
					mSel[ItemIdx].SelPt=PointIdx;
					CountPointGap(LUT_SAT,ItemIdx,PointIdx);
					break;
				}//if
			}//for
			
			if(mSel[ItemIdx].IsSelect==0)
			{	
				SetUserSelRange(TRUE,ItemIdx,dpoint,TRUE);
			}
		}
	}

	CDialog::OnLButtonDown(nFlags, point);
}

void LUTSAT::OnLButtonUp(UINT nFlags, CPoint point) 
{

	if(GetUserClick())
	{
		g_pColorLut->SetUserActionStep(LUT_SAT);
		SetUserClick(FALSE);
	}

	CheckUserSelPoint(LUT_SAT);
	ResetUserSelRange();
	memset(mSel,0,sizeof(USER_SEL_DATA)*LUTPIC_TOTAL);
	Draw();
	
	CDialog::OnLButtonUp(nFlags, point);
}


void LUTSAT::OnMouseMove(UINT nFlags, CPoint point) 
{
	for(int PicIdx=LUTPIC1; PicIdx<LUTPIC_TOTAL; PicIdx++)
	{
		int cY=((CComboBox*)GetDlgItem(GetComboLUMAID(PicIdx,LUT_SAT)))->GetCurSel();
		int cS=((CComboBox*)GetDlgItem(GetComboSATID(PicIdx,LUT_SAT)))->GetCurSel();
		int cH=mSel[PicIdx].SelPt;
		CCalcDCValue calcDC(GetDlgItem(GetDlgItemID(PicIdx,LUT_SAT)));
		calcDC.SetCoord(cX0,cY0,cX1,cY1);
		DPOINT dpoint = calcDC.PointToValue(point, TRUE);
		
		if(mSel[PicIdx].IsSelect)
		{
			g_pColorLut->SetLUT_Svalue(src_index,cH,cS,cY,dpoint.y);
			g_pColorLut->ptSat[PicIdx][cH].y=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[cY][cS][cH].Soffset;
			
			if(IsUserCanUsePos())
			{
				for(int PointIdx=0;PointIdx<32;PointIdx++)
				{
					if(IsUserSelectPoint(PicIdx,PointIdx))
					{
						g_pColorLut->SetLUT_Svalue(src_index,PointIdx,cS,cY,dpoint.y+GetPointGap(PointIdx));
						g_pColorLut->ptSat[PicIdx][PointIdx].y=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[cY][cS][PointIdx].Soffset;
					}
				}
			}
			else
			{
				if(g_pColorLut->m_bsmoothfilteren)
					g_pColorLut->SetLUT_Smooth_Filter(SMOOTH_SAT,0,cY,cS,cH);
			}
		}		
		else if(m_sat[PicIdx].PtInRect(point) && IsUserSelRange(PicIdx))
		{	
			SetUserSelRange(TRUE,PicIdx,dpoint,FALSE);
		}

		if(mSel[PicIdx].IsSelect || IsUserSelRange(PicIdx))
		{
			CMemDCEx MemDC_SAT(GetDlgItem(GetDlgItemID(PicIdx,LUT_SAT)));
			DrawBG_SAT(MemDC_SAT,PicIdx);
			break;
		}
	}

	CDialog::OnMouseMove(nFlags, point);
}

BOOL LUTSAT::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	switch (wNotify)
	{

		case CBN_SELCHANGE:
		{
			for(int idx=LUTPIC1;idx<LUTPIC_TOTAL;idx++)
			{
				if(nCtrlID==GetComboLUMAID(idx,LUT_SAT))
				{
					nLumaIdx[idx]=((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
					break;
				}
				else if(nCtrlID==GetComboSATID(idx,LUT_SAT))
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
void LUTSAT::UpdateColor(int LUMA,int SAT)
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

void LUTSAT::CopyOneLayer(int DESC,int s_luma_layer,int s_sat_layer)
{
	int d_luma_layer,d_sat_layer;
	d_luma_layer=((CComboBox*)g_pLUTSAT->GetDlgItem(GetComboLUMAID(DESC,LUT_SAT)))->GetCurSel();
	d_sat_layer=((CComboBox*)g_pLUTSAT->GetDlgItem(GetComboSATID(DESC,LUT_SAT)))->GetCurSel();

	g_pColorLut->SetLayerValue(LUT_SAT,s_luma_layer,s_sat_layer,d_luma_layer,d_sat_layer);
}

int LUTSAT::CopyLayer(int SRC, int DESC)
{
	int s_luma_layer,s_sat_layer;

	s_luma_layer=((CComboBox*)GetDlgItem(GetComboLUMAID(SRC,LUT_SAT)))->GetCurSel();
	s_sat_layer=((CComboBox*)GetDlgItem(GetComboSATID(SRC,LUT_SAT)))->GetCurSel();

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

	g_pColorLut->SetUserActionStep(LUT_SAT);
	Draw();
	return 0;

}

void LUTSAT::OnRButtonDown(UINT nFlags, CPoint point)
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




