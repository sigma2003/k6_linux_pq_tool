/*
*SPDX-FileContributor:  ColorLut implementation, modify the read/write register function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CColorlutDlg.h"
#include "ColorLUTLib.h"

extern CColorlutDlg* g_pColorLut;
extern int src_index;
extern int SatBitType;

int Weight1=3,Weight2=2,Weight3=1,Weight4=2,Weight5=1;
int bUserClick=FALSE;
USER_SEL_RANGE SelRange;
int IsUserUsePos=FALSE;
int SelectPoint[LUTPIC_TOTAL][32]={0};
int PointGap[32]={0};

int ComboxHue=0,ComboxLuma=0,ComboxSat=0;
int CurrentPosValue;

int HueBitLevel=32;

int GetDlgItemID(int PicIdx,int DlgIndex)
{
	int ret;
	switch(DlgIndex)
	{
		case LUT_HUE:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_LUT_HUE000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_LUT_HUE001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_LUT_HUE010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_LUT_HUE011;
			break;
		}
		case LUT_LUMA:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_LUT_LUMA000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_LUT_LUMA001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_LUT_LUMA010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_LUT_LUMA011;
			break;
		}
		case LUT_SAT:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_LUT_SAT000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_LUT_SAT001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_LUT_SAT010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_LUT_SAT011;
			break;
		}
		case LUT_LUMA_HUE:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_LUTLH_HUE000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_LUTLH_HUE001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_LUTLH_HUE010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_LUTLH_HUE011;
			break;
		}
		case LUT_LUMA_LUMA:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_LUTLL_LUMA000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_LUTLL_LUMA001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_LUTLL_LUMA010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_LUTLL_LUMA011;
			break;
		}
		case LUT_LUMA_SAT:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_LUTLS_SAT000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_LUTLS_SAT001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_LUTLS_SAT010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_LUTLS_SAT011;
			break;
		}
		case LUT_SAT_HUE:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_LUTSH_HUE000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_LUTSH_HUE001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_LUTSH_HUE010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_LUTSH_HUE011;
			break;
		}
		case LUT_SAT_LUMA:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_LUTSL_LUMA000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_LUTSL_LUMA001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_LUTSL_LUMA010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_LUTSL_LUMA011;
			break;
		}
		case LUT_SAT_SAT:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_LUTSS_SAT000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_LUTSS_SAT001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_LUTSS_SAT010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_LUTSS_SAT011;
			break;
		}
	}
	return ret;
}

int GetComboHUEID(int PicIdx,int DlgIndex)
{
	int ret;
	switch(DlgIndex)
	{
		case LUT_LUMA_HUE:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_CMOLH_HUE000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_CMOLH_HUE001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_CMOLH_HUE010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_CMOLH_HUE011;
			break;
		}
		case LUT_LUMA_LUMA:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_CMOLL_HUE000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_CMOLL_HUE001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_CMOLL_HUE010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_CMOLL_HUE011;
			break;
		}
		case LUT_LUMA_SAT:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_CMOLS_HUE000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_CMOLS_HUE001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_CMOLS_HUE010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_CMOLS_HUE011;
			break;
		}
		case LUT_SAT_HUE:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_CMOSH_HUE000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_CMOSH_HUE001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_CMOSH_HUE010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_CMOSH_HUE011;
			break;
		}
		case LUT_SAT_LUMA:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_CMOSL_HUE000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_CMOSL_HUE001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_CMOSL_HUE010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_CMOSL_HUE011;
			break;
		}
		case LUT_SAT_SAT:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_CMOSS_HUE000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_CMOSS_HUE001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_CMOSS_HUE010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_CMOSS_HUE011;
			break;
		}
	}
	return ret;
}

int GetComboLUMAID(int PicIdx,int DlgIndex)
{
	int ret;
	switch(DlgIndex)
	{
		case LUT_HUE:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_COMBO_LUMA000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_COMBO_LUMA001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_COMBO_LUMA010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_COMBO_LUMA011;
			break;
		}
		case LUT_LUMA:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_CBOLUMA_LUMA000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_CBOLUMA_LUMA001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_CBOLUMA_LUMA010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_CBOLUMA_LUMA011;
			break;
		}
		case LUT_SAT:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_CBOSAT_LUMA000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_CBOSAT_LUMA001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_CBOSAT_LUMA010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_CBOSAT_LUMA011;
			break;
		}
		case LUT_SAT_HUE:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_CMOSH_LUMA000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_CMOSH_LUMA001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_CMOSH_LUMA010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_CMOSH_LUMA011;
			break;
		}
		case LUT_SAT_LUMA:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_CMOSL_LUMA000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_CMOSL_LUMA001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_CMOSL_LUMA010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_CMOSL_LUMA011;
			break;
		}
		case LUT_SAT_SAT:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_CMOSS_LUMA000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_CMOSS_LUMA001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_CMOSS_LUMA010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_CMOSS_LUMA011;
			break;
		}
	}
	return ret;
}

int GetComboSATID(int PicIdx,int DlgIndex)
{
	int ret;
	
	switch(DlgIndex)
	{
		case LUT_HUE:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_COMBO_SAT000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_COMBO_SAT001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_COMBO_SAT010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_COMBO_SAT011;
			break;
		}
		case LUT_LUMA:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_CBOLUMA_SAT000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_CBOLUMA_SAT001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_CBOLUMA_SAT010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_CBOLUMA_SAT011;
			break;
		}
		case LUT_SAT:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_CBOSAT_SAT000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_CBOSAT_SAT001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_CBOSAT_SAT010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_CBOSAT_SAT011;
			break;
		}
		case LUT_LUMA_HUE:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_CMOLH_SAT000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_CMOLH_SAT001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_CMOLH_SAT010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_CMOLH_SAT011;
			break;
		}
		case LUT_LUMA_LUMA:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_CMOLL_SAT000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_CMOLL_SAT001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_CMOLL_SAT010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_CMOLL_SAT011;
			break;
		}
		case LUT_LUMA_SAT:
		{
			if(PicIdx==LUTPIC1)
				ret = IDC_CMOLS_SAT000;
			else if(PicIdx==LUTPIC2)
				ret = IDC_CMOLS_SAT001;
			else if(PicIdx==LUTPIC3)
				ret = IDC_CMOLS_SAT010;
			else if(PicIdx==LUTPIC4)
				ret = IDC_CMOLS_SAT011;
			break;
		}
	}
	return ret;
}

int GetLutTableItemIdx(CPoint point)
{
	if((point.x>15 && point.y>50) && (point.x<305 && point.y<410))
		return LUTPIC1;
	else if((point.x>330 && point.y>50) && (point.x<630 && point.y<410))
		return LUTPIC2;
	else if((point.x>15 && point.y>460) && (point.x<305 && point.y<820))
		return LUTPIC3;
	else if((point.x>330 && point.y>460) && (point.x<630 && point.y<820))
		return LUTPIC4;
	else
		return LUTPIC_TOTAL;
}

void GetRGBFromYUV(int nY,int nU,int nV,int *nR,int *nG,int *nB)
{
	*nR = (nY + 1.140*nV)*4;
	*nG = (nY - 0.395*nU - 0.581*nV)*4;
	*nB = (nY + 2.032*nU)*4;

	if (*nR < 0) *nR = 0;
	if (*nG < 0) *nG = 0;
	if (*nB < 0) *nB = 0;
	if (*nR > 1044480) *nR = 1044480;
	if (*nG > 1044480) *nG = 1044480;
	if (*nB > 1044480) *nB = 1044480;
}

CPoint GetTablePointValue(int DlgIdx,int ItemIdx,int PointIdx)
{
	CPoint pt;
	if(DlgIdx==LUT_HUE)
	{	
		pt = g_pColorLut->ptHue[ItemIdx][PointIdx];
	}
	else if(DlgIdx==LUT_LUMA)
	{
		pt = g_pColorLut->ptLuma[ItemIdx][PointIdx];
	}
	else if(DlgIdx==LUT_SAT)
	{
		pt = g_pColorLut->ptSat[ItemIdx][PointIdx];
	}
	else if(DlgIdx==LUT_LUMA_HUE)
	{
		pt = g_pColorLut->pt_LH_Hue[ItemIdx][PointIdx];
	}
	else if(DlgIdx==LUT_LUMA_LUMA)
	{
		pt = g_pColorLut->pt_LL_Luma[ItemIdx][PointIdx];
	}
	else if(DlgIdx==LUT_LUMA_SAT)
	{
		pt = g_pColorLut->pt_LS_Sat[ItemIdx][PointIdx];
	}
	else if(DlgIdx==LUT_SAT_HUE)
	{
		pt = g_pColorLut->pt_SH_Hue[ItemIdx][PointIdx];
	}
	else if(DlgIdx==LUT_SAT_LUMA)
	{
		pt = g_pColorLut->pt_SL_Luma[ItemIdx][PointIdx];
	}
	else
	{
		pt = g_pColorLut->pt_SS_Sat[ItemIdx][PointIdx];
	}
	return pt;
}

void SetUserClick(int value)
{
	bUserClick=value;
}

int GetUserClick()
{
	return bUserClick;
}

int CheckUserClick(int DlgIdx,int ItemIdx,int PointIdx,DPOINT UserPoint)
{
	int ret=FALSE;
	CPoint DlgPt;
	DlgPt = GetTablePointValue(DlgIdx,ItemIdx,PointIdx);
	
	if(abs(DlgPt.x-UserPoint.x)<15 && abs(DlgPt.y-UserPoint.y)<2)
	{
		SetUserClick(TRUE);
		ret=TRUE;
	}
	return ret;
}

void GetPictureBound(CMemDCEx &MemDC,int *nStartX,int *nMaxWidth,int *nStartY,int *nMaxHeigth,int YStart,int YEnd)
{
	CPoint pt;

	pt = MemDC.ValueToPoint(0, 1395);
	*nStartX = pt.x;

	pt = MemDC.ValueToPoint(1395, 0);
	*nMaxWidth = pt.x - *nStartX;

	pt=MemDC.ValueToPoint(YStart,YStart);
	*nStartY = pt.y;
	
	pt=MemDC.ValueToPoint(YEnd, YEnd);
	*nMaxHeigth = pt.y - *nStartY;

}

void GetSatBound(CMemDCEx &MemDC,int *nStartX,int *nMaxWidth,int *nStartY,int *nMaxHeigth,int YStart,int YEnd)
{
	CPoint pt;

	pt = MemDC.ValueToPoint(0, 1000);
	*nStartX = pt.x;

	pt = MemDC.ValueToPoint(1000, 0);
	*nMaxWidth = pt.x - *nStartX;

	pt=MemDC.ValueToPoint(YStart,YStart);
	*nStartY = pt.y;
	
	pt=MemDC.ValueToPoint(YEnd, YEnd);
	*nMaxHeigth = pt.y - *nStartY;
}

void SetRMenuContent(CMenu *SubMenu,int ItemIdx)
{
	SubMenu->CreatePopupMenu();

	if(ItemIdx!=LUTPIC1)
		SubMenu->AppendMenu(MF_STRING,RMENU_CP_LU, "Copy to Left-Up");
	if(ItemIdx!=LUTPIC2)
		SubMenu->AppendMenu(MF_STRING,RMENU_CP_RU, "Copy to Right-Up");
	if(ItemIdx!=LUTPIC3)
		SubMenu->AppendMenu(MF_STRING,RMENU_CP_LD, "Copy to Left-Down");
	if(ItemIdx!=LUTPIC4)
		SubMenu->AppendMenu(MF_STRING,RMENU_CP_RD, "Copy to Right-Down");

	SubMenu->AppendMenu(MF_STRING,RMENU_CP_ALL, "Copy to All");
	
	SubMenu->AppendMenu(MF_SEPARATOR);
	
	SubMenu->InsertMenu(5,MF_BYPOSITION | MF_POPUP,(UINT)SubMenu->m_hMenu,"Smooth Range");
	SubMenu->GetSubMenu(5)->AppendMenu(MF_STRING | ((g_pColorLut->m_SmoothRange==3)?MFS_CHECKED:0),RMENU_SMOOTH_RANGE_3,"3");
	SubMenu->GetSubMenu(5)->AppendMenu(MF_STRING | ((g_pColorLut->m_SmoothRange==5)?MFS_CHECKED:0),RMENU_SMOOTH_RANGE_5,"5");
	SubMenu->GetSubMenu(5)->AppendMenu(MF_STRING | ((g_pColorLut->m_SmoothRange==7)?MFS_CHECKED:0),RMENU_SMOOTH_RANGE_7,"7");
	SubMenu->GetSubMenu(5)->AppendMenu(MF_STRING | ((g_pColorLut->m_SmoothRange==9)?MFS_CHECKED:0),RMENU_SMOOTH_RANGE_9,"9");
	SubMenu->GetSubMenu(5)->AppendMenu(MF_STRING | ((g_pColorLut->m_SmoothRange==11)?MFS_CHECKED:0),RMENU_SMOOTH_RANGE_11,"11");
	SubMenu->GetSubMenu(5)->AppendMenu(MF_STRING | ((g_pColorLut->m_SmoothRange==13)?MFS_CHECKED:0),RMENU_SMOOTH_RANGE_13,"13");
	SubMenu->GetSubMenu(5)->AppendMenu(MF_STRING | ((g_pColorLut->m_SmoothRange==15)?MFS_CHECKED:0),RMENU_SMOOTH_RANGE_15,"15");
	SubMenu->GetSubMenu(5)->AppendMenu(MF_STRING | ((g_pColorLut->m_SmoothRange==255)?MFS_CHECKED:0),RMENU_SMOOTH_RANGE_ALL,"All");


	SubMenu->AppendMenu(MF_STRING | (g_pColorLut->m_bsmoothfilteren?MFS_CHECKED:0),RMENU_SMOOTH_FILTER,"Smooth Filter Enable");
	SubMenu->AppendMenu(MF_STRING | (g_pColorLut->m_ShowRGBOverRange?MFS_CHECKED:0),RMENU_RGB_OVER_RANGE,"Show RGB Over Range");
	/*SubMenu->AppendMenu(MF_STRING,RMENU_SMOOTH_L, "Set Value Smooth(L)");
	SubMenu->AppendMenu(MF_STRING,RMENU_SMOOTH_M, "Set Value Smooth(M)");
	SubMenu->AppendMenu(MF_STRING,RMENU_SMOOTH_S, "Set Value Smooth(S)");*/

}

int GetYSHRange(int index_YSH)
{
	int ret=0;
	if(index_YSH==0)
		ret = 32;
	else if(index_YSH==1)
		ret = 11;
	else if(index_YSH==2)
		ret = 16;

	return ret;
}

int GetLutRange(int DlgType)
{
	int ret=0;
	if(DlgType==LUT_HUE || DlgType==LUT_LUMA || DlgType==LUT_SAT)
		ret=32;
	else if(DlgType==LUT_LUMA_HUE || DlgType==LUT_LUMA_LUMA || DlgType==LUT_LUMA_SAT)
		ret=16;
	else if(DlgType==LUT_SAT_HUE || DlgType==LUT_SAT_LUMA || DlgType==LUT_SAT_SAT)
		ret=11;

	return ret;
}

void CheckRGBRange(COLORRGB *BmpColor)
{
	if(g_pColorLut->m_ShowRGBOverRange)
	{
		if(BmpColor->dR>255 || BmpColor->dG>255 || BmpColor->dB>255)
		{
			BmpColor->dR=255;
			BmpColor->dG=255;
			BmpColor->dB=0;
		}
	}
}

int GetFilterValue(int FilterType,int Y,int S,int H)
{
	int ret=0;
	if(FilterType==SMOOTH_HUE)
	{
		ret= g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[Y][S][H].Hoffset;
	}
	else if(FilterType==SMOOTH_SAT)
	{
		ret= g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[Y][S][H].Soffset;
	}
	else if(FilterType==SMOOTH_LUMA)
	{
		ret= g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[Y][S][H].Yoffset;
	}

	TRACE("FilterType=%d Y=%d S=%d H=%d ret=%d",FilterType,Y,S,H,ret);
	return ret;
}

void SetTableLayerValue()
{
	ComboxHue = g_pColorLut->m_nGetColorHue;
	ComboxLuma = g_pColorLut->m_nGetColorY;
	ComboxSat = g_pColorLut->m_nGetColorSat;
	
	ComboxLuma=(ComboxLuma/64)-1;
	if (ComboxLuma<0) ComboxLuma=0;
	
	ComboxHue=ComboxHue/11;//ComboxHue*4/45;
	
	if(g_tooltype==TYPE_FPGA && SatBitType==1)
	{
		if(ComboxSat<=256)
			ComboxSat=(ComboxSat/32)-1;
		else
			ComboxSat=8+((ComboxSat-256)/64);
	}
	else
		ComboxSat=(ComboxSat/64)-1;

	if (ComboxSat<0) ComboxSat=0;
	if (ComboxSat>10) ComboxSat=10;

	if(g_pColorLut->m_LutStyle==0)
		SetCurrentPosValue();
}

void SetCurrentPosValue()
{
	if(g_pColorLut->m_nCurTab==0)
	{
		CurrentPosValue = g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[ComboxLuma][ComboxSat][ComboxHue].Hoffset;
	}
	else if(g_pColorLut->m_nCurTab==1)
	{
		CurrentPosValue = g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[ComboxLuma][ComboxSat][ComboxHue].Yoffset;
	}
	else
	{
		CurrentPosValue = g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[ComboxLuma][ComboxSat][ComboxHue].Soffset;
	}
}

int GetCurrentPosValue()
{
	return CurrentPosValue;
}

void GetSmoothHRange(int IndexYSH, int *Start,int *End)
{
	if(IndexYSH==0 || g_pColorLut->m_SmoothRange==255)
	{
		*Start = 0;
		*End = 31;
	}
	else if(IndexYSH==1)
	{
		*Start = ComboxHue - g_pColorLut->m_SmoothRange/2;
		*End = ComboxHue + g_pColorLut->m_SmoothRange/2;
	}
	else
	{
		*Start = ComboxLuma - g_pColorLut->m_SmoothRange/2;
		*End = ComboxLuma + g_pColorLut->m_SmoothRange/2;
	}

	if(*Start<0)
		*Start=0;
	else if (*End>31)
		*End=31;
}

void GetSmoothYRange(int IndexYSH, int *Start,int *End)
{
	if(IndexYSH==1 || g_pColorLut->m_SmoothRange==255)
	{
		*Start = 0;
		*End = 15;
	}
	else
	{
		*Start = ComboxLuma - g_pColorLut->m_SmoothRange/2;
		*End = ComboxLuma + g_pColorLut->m_SmoothRange/2;
	}

	if(*Start<0)
		*Start=0;
	else if (*End>15)
		*End=15;
}

void GetSmoothSRange(int IndexYSH, int *Start,int *End)
{
	if(IndexYSH==2 || g_pColorLut->m_SmoothRange==255)
	{
		*Start = 0;
		*End = 11;
	}
	else
	{
		*Start = ComboxSat - g_pColorLut->m_SmoothRange/2;
		*End = ComboxSat + g_pColorLut->m_SmoothRange/2;
	}

	if(*Start<0)
		*Start=0;
	else if (*End>11)
		*End=11;
}

int GetReferValue(int FilterType,int IndexYSH,int Y,int S,int H)
{
	int ret=0;
	if(IndexYSH==0)
	{
		ret = GetFilterValue(FilterType,ComboxLuma,ComboxSat,H);
	}
	else if(IndexYSH==1)
	{
		ret = GetFilterValue(FilterType,Y,ComboxSat,ComboxHue);
	}
	else
	{
		ret = GetFilterValue(FilterType,ComboxLuma,S,ComboxHue);
	}
	return ret;
}

int GetSatIndex()
{
	return ComboxSat;
}

int GetHueIndex()
{
	return ComboxHue;
}

int GetLumaIndex()
{
	return ComboxLuma;
}


int GetFilterWeight(int IndexYSH,int Y,int S,int H)
{
	int Weight=0;

	if(IndexYSH==0)
	{
		if(abs(ComboxLuma-Y)>abs(ComboxSat-S))
			Weight=abs(ComboxLuma-Y);
		else
			Weight=abs(ComboxSat-S);
	}
	else if(IndexYSH==1)
	{
		if(abs(ComboxHue-H)>abs(ComboxSat-S))
			Weight=abs(ComboxHue-H);
		else
			Weight=abs(ComboxSat-S);
	}
	else
	{
		if(abs(ComboxHue-H)>abs(ComboxLuma-Y))
			Weight=abs(ComboxHue-H);
		else
			Weight=abs(ComboxLuma-Y);
	}
	return Weight;
}

void SetAllPointSmooth(int Item,int strength)
{
	int Center;
	int YRange,SRange,HRange;
	int SetValue;
	int FilterType,IndexYSH;
	int HRangeStart,HRangeEnd;
	int YRangeStart,YRangeEnd;
	int SRangeStart,SRangeEnd;
	int FilterStart=0;
	int Weight;

	if(strength==SMOOTH_L)
		SetSmoothWeight(1,1,8,2,1);
	else if(strength==SMOOTH_M)
		SetSmoothWeight(1,2,16,2,1);
	else
		SetSmoothWeight(1,3,32,2,1);
	
	IndexYSH = g_pColorLut->m_nCurTab/3;
	GetSmoothHRange(IndexYSH, &HRangeStart,&HRangeEnd);
	GetSmoothYRange(IndexYSH, &YRangeStart,&YRangeEnd);
	GetSmoothSRange(IndexYSH, &SRangeStart,&SRangeEnd);


	if(Item!=SMOOTH_ALL)
		FilterStart = Item-1;

	for(FilterType=FilterStart; FilterType<3; FilterType++)
	{
		for (YRange = YRangeStart; YRange <= YRangeEnd; YRange++)
		{
			for (HRange = HRangeStart; HRange <= HRangeEnd; HRange++)
			{
				for (SRange = SRangeStart; SRange<= SRangeEnd; SRange++)
				{
					Center = GetReferValue(FilterType+1,IndexYSH,YRange,SRange,HRange);
					SetValue = GetFilterValue(FilterType+1,YRange,SRange,HRange);
					
					Weight = GetFilterWeight(IndexYSH,YRange,SRange,HRange);

					SetValue = (SetValue*Weight+Center)/(Weight+1);
					g_pColorLut->ColorLut_SetFilterOffsetValue(FilterType+1,YRange,SRange,HRange,SetValue);

				}
			}
		}
		
		if(Item != SMOOTH_ALL)
		{
			break;
		}
	}

// 	if(g_pColorLut->m_bSyncWithTV && Connect)
// 	{
// 		g_pColorLut->SetLutToTV(1);
// 	}
	g_pColorLut->UpdateTable(0xff);

	SetSmoothWeight(3,2,1,0,0);
}

void SetSmoothWeight(int w1,int w2,int w3,int w4,int w5)
{
	Weight1=w1;
	Weight2=w2;
	Weight3=w3;
	Weight4=w4;
	Weight5=w5;
}

int CountSmoothValue(int Center,int *FilterValue,int CurrPos,int Counttype)
{
	int Setvalue;
	int TotalWeight = Weight1+Weight2+Weight3;

	if(Counttype!=STYLE_SIMPLE)
		SetSmoothWeight(3,2,1,0,0);
	else
		SetSmoothWeight(4,1,1,0,0);

	if(CurrPos==0)
	{
		Setvalue = (Weight1*Center+Weight2*FilterValue[CurrPos]+Weight3*FilterValue[CurrPos+1])/TotalWeight;
	}
	else
	{
		Setvalue = (Weight1*FilterValue[CurrPos-1]+Weight2*FilterValue[CurrPos]+Weight3*FilterValue[CurrPos+1])/TotalWeight;
	}
	return Setvalue;
}

void CheckLumaBoundary(int *YValue)
{
	if (*YValue > 31)
		*YValue = 31;
	if(*YValue < -32)
		*YValue = -32;
}

void CheckSATBoundary(int *SValue)
{
	if (*SValue > 31)
		*SValue = 31;
	if(*SValue < 0)
		*SValue = 0;
}

void CheckHueBoundary(int *HValue)
{
	if (*HValue > 15)
		*HValue = 15;
	if(*HValue < -16)
		*HValue = -16;
}

int GetHWTableValue(int H,int S,int Y)
{
	int iHdiff,iSdiff,iYdiff;
	int ret;

	if(GetHueBitLevel()==64)
	{
		iHdiff=g_pColorLut->lut64bit[Y][S][H].Hoffset;
		iSdiff=g_pColorLut->lut64bit[Y][S][H].Soffset+m_Global_S_offset;
		iYdiff=g_pColorLut->lut64bit[Y][S][H].Yoffset;
	}
	else
	{
		iHdiff=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[Y][S][H].Hoffset;
		iSdiff=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[Y][S][H].Soffset+m_Global_S_offset;
		iYdiff=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[Y][S][H].Yoffset;
	}
	
	CheckLumaBoundary(&iYdiff);
	CheckSATBoundary(&iSdiff);
	CheckHueBoundary(&iHdiff);
	
	ret = ((iHdiff&0x1f)<<11)+((iSdiff&0x1f)<<6)+(iYdiff&0x3f);

	return ret;
}

void SetUserSelRange(int IsClick,int PicItem,DPOINT ClickPos,int IsStart)
{
	SelRange.IsUserClick = IsClick;
	SelRange.PicItemIdx = PicItem;

	if(IsStart)
	{
		SelRange.ClickDownPos.x = ClickPos.x;
		SelRange.ClickDownPos.y = ClickPos.y;
	}
	else
	{
		SelRange.ClickUpPos.x = ClickPos.x;
		SelRange.ClickUpPos.y = ClickPos.y;
	}
}

void ResetUserSelPoint()
{
	SetUserCanUsePos(FALSE);
	memset(&SelectPoint,0,sizeof(SelectPoint));
}

void ResetUserSelRange()
{
	memset(&SelRange,-1,sizeof(USER_SEL_RANGE));
}

int IsUserSelRange(int PicItem)
{
	if(PicItem==SelRange.PicItemIdx)
	{
		return SelRange.IsUserClick;
	}
	return 0;
}

void DrawUserSelRange(CMemDCEx &MemDC,int PicItem)
{
	if(IsUserSelRange(PicItem))
	{
		MemDC.RectangleColor(CRect(MemDC.ValueToPoint(SelRange.ClickDownPos.x,SelRange.ClickDownPos.y), MemDC.ValueToPoint(SelRange.ClickUpPos.x,SelRange.ClickUpPos.y)), PS_DOT, 1, RGB(0, 255, 255), 0xffffffff);
	}
}

static void GetSelPointRange(CPoint *LeftUp,CPoint *RightDown)
{
	if(SelRange.ClickDownPos.x < SelRange.ClickUpPos.x)
	{	
		LeftUp->x = SelRange.ClickDownPos.x;
		RightDown->x = SelRange.ClickUpPos.x;
	}
	else
	{
		LeftUp->x = SelRange.ClickUpPos.x;
		RightDown->x = SelRange.ClickDownPos.x;
	}

	if(SelRange.ClickDownPos.y >SelRange.ClickUpPos.y)
	{
		LeftUp->y = SelRange.ClickDownPos.y;
		RightDown->y = SelRange.ClickUpPos.y;
	}
	else
	{
		LeftUp->y = SelRange.ClickUpPos.y;
		RightDown->y = SelRange.ClickDownPos.y;
	}

	if(SelRange.ClickUpPos.x==-1 && SelRange.ClickUpPos.y==-1)
	{
		LeftUp->x = 0;
		LeftUp->y = 0;
		RightDown->x = 0;
		RightDown->y = 0;
	}
}

void CheckUserSelPoint(int DlgIdx)
{
	CPoint DlgPt;
	CPoint LeftUp,RightDown;
	int i=0;

	GetSelPointRange(&LeftUp,&RightDown);
	ResetUserSelPoint();	
	for(int PointIdx=0;PointIdx < GetLutRange(DlgIdx); PointIdx++)
	{
		DlgPt = GetTablePointValue(DlgIdx,SelRange.PicItemIdx,PointIdx);

		if((DlgPt.x-LeftUp.x)>0 && (DlgPt.x-RightDown.x)<0 && (DlgPt.y-LeftUp.y )<0 && (DlgPt.y-RightDown.y)>0)
		{
			SelectPoint[SelRange.PicItemIdx][PointIdx]=1;
		}
	}
}

void CountPointGap(int DlgIdx,int PicIdx,int SrcPtIdx)
{
	CPoint SrcPt = GetTablePointValue(DlgIdx,PicIdx,SrcPtIdx);
	CPoint DescPt;

	for(int PointIdx=0;PointIdx < GetLutRange(DlgIdx); PointIdx++)
	{
		DescPt = GetTablePointValue(DlgIdx,PicIdx,PointIdx);
		PointGap[PointIdx]= DescPt.y-SrcPt.y;
	}
}

int GetPointGap(int PointIdx)
{
	return PointGap[PointIdx];
}

int IsUserSelectPoint(int PicIdx, int PointIdx)
{
	return SelectPoint[PicIdx][PointIdx];
}

void SetUserCanUsePos(int IsUse)
{
	IsUserUsePos = IsUse;
}

int IsUserCanUsePos()
{
	return IsUserUsePos;
}

void SetHueBitLevel(int nLevel)
{
	HueBitLevel = nLevel;
}

int GetHueBitLevel()
{
	return HueBitLevel;
}

