/*
*SPDX-FileContributor:  ColorLutSimple implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "ColorLUTSimple.h"
#include "ColorLUTLib.h"
#include "CColorlutDlg.h"
extern CFrmConnect *g_CFrmConnect;
extern CColorlutDlg* g_pColorLut;
extern int src_index;
extern int SatBitType;
CColorLUTSimple * g_pLutSimple;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define TargetNum 15
/////////////////////////////////////////////////////////////////////////////
// CColorLUTSimple dialog


CColorLUTSimple::CColorLUTSimple(CWnd* pParent /*=NULL*/)
	: CDialog(CColorLUTSimple::IDD, pParent)
{
	LeftTop.x = 100;
	LeftTop.y = 485;
	RightBottom.x = 1450;
	RightBottom.y = 30;
	InitUserData();
}


void CColorLUTSimple::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CColorLUTSimple)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CColorLUTSimple, CDialog)
	//{{AFX_MSG_MAP(CColorLUTSimple)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_DESTROY()
	ON_CBN_SELCHANGE(IDC_COMBO_SAT_LAYER, OnSelchangeComboSatLayer)
	ON_NOTIFY(UDN_DELTAPOS, IDC_LUT_ADJUST, OnLutAdjust)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CColorLUTSimple message handlers

void CColorLUTSimple::OnPaint() 
{
	CPaintDC dc(this); // device context for painting	
	Draw();
}

void CColorLUTSimple::InitUserData()
{
	UserSel.IsClick=FALSE;
	UserSel.Xidx=0;
	UserSel.Yidx=0;
	UserSel.nValue=0;

	for(int x=0;x<64;x++)
	{
		for(int y=0;y<16;y++)
		{
			Refer64BitPosValue[x][y]=0;
		}
	}
}

void CColorLUTSimple::SetPictureBound(CMemDCEx &MemDC,CPoint *StartPos,int *Width,int *Height)
{
	CPoint EndPos;

	MemDC->SetCoord(0,0,400,552);
	MemDC->SelectObject(GetStockObject(DEFAULT_GUI_FONT));

	*StartPos = MemDC->ValueToPoint(40,40);
	
	EndPos = MemDC->ValueToPoint(400,552);
	
	*Width = abs(EndPos.x - StartPos->x);
	*Height = abs(EndPos.y - StartPos->y);
}

int CColorLUTSimple::GetPicHueValue(int nMaxWidth,int nMaxHeigth,int PosX,int PosY)
{
	int dH=0;
	if(g_pColorLut->m_nCurTab==0)
	{
		dH = (double)360*PosX/nMaxWidth;
		
		if   (((dH+15)-32*PosY/nMaxHeigth)<0)       
				dH=(double)((dH+15)-32*PosY/nMaxHeigth)+360;
		else if (((dH+15)-32*PosY/nMaxHeigth)>360)  
				dH=(double)((dH+15)-32*PosY/nMaxHeigth)-360;
		else                                                 
				dH=(double)((dH+15)-32*PosY/nMaxHeigth);
	}
	else
	{
		dH = (double)360*PosX/nMaxWidth;
	}
	return dH;
}

int CColorLUTSimple::GetPicLumaValue(int nMaxWidth,int nMaxHeigth,int PosX,int PosY)
{
	int dV=0;
	int LumaLayer = 16-(PosY/(nMaxHeigth/16));

	if(g_pColorLut->m_nCurTab==1)
	{
		dV = (double)st_vLevel[LumaLayer]*4;

		if (((dV+32*4)-64*PosY*4/nMaxHeigth)<0)
			  dV = 0;
		else if (((dV+32*4)-64*PosY*4/nMaxHeigth)>1023)
			  dV = 1023;
        else
			  dV = ((dV+32*4)-64*PosY*4/nMaxHeigth);
	}
	else
	{
		dV = (double)st_vLevel[LumaLayer]*4;
	}
	return dV;
}

int CColorLUTSimple::GetPicSatValue(int nMaxWidth,int nMaxHeigth,int PosX,int PosY)
{
	int dS=0;
	int SatIndex = GetSatIndex();

	if(g_pColorLut->m_nCurTab==0)
	{
		dS=g_pColorLut->m_nGetColorSat+96;
	}
	else if(g_pColorLut->m_nCurTab==1)
	{
		dS=(g_pColorLut->m_nGetColorSat)-PosY/nMaxHeigth+96;
	}
	else if(g_pColorLut->m_nCurTab==2)
	{
		dS=g_pColorLut->m_nGetColorSat*(32*(nMaxHeigth-PosY)/nMaxHeigth+8)/16+96;
	}
	return dS;
}

void CColorLUTSimple::DrawBMPColor(BITMAP *bmp,CPoint StartPos,int nMaxWidth,int nMaxHeigth)
{
	double dH, dS, dV;
	int x,y;
	COLORRGB rgbout;
	
	for (x = 1; x <= nMaxWidth; x++)
	{
		for (y = 1; y <= nMaxHeigth; y++)
		{
			dH = GetPicHueValue(nMaxWidth,bmp->bmHeight,x,y);
			dV = GetPicLumaValue(nMaxWidth,bmp->bmHeight,x,y);	
			dS = GetPicSatValue(nMaxWidth,bmp->bmHeight,x,y);		

			HSI2RGB(dH, dS, dV, rgbout.dR, rgbout.dG, rgbout.dB);
			
			CheckRGBRange(&rgbout);

			((DWORD*)bmp->bmBits)[(y+10)*bmp->bmWidth+(x+40)] = RGB(rgbout.dB, rgbout.dG, rgbout.dR);

		}
	}
}

int CColorLUTSimple::GetHLevelPosition(int nLevel)
{
	if(GetHueBitLevel()==64)
		return ((360*nLevel)/GetHueBitLevel());
	else
		return (360/GetHueBitLevel())*nLevel;
}

int GetVLevelPosition(int nLevel)
{
	return (544/16)*nLevel;
}

void CColorLUTSimple::DrawHueValueLabel(CMemDCEx *MemDC)
{
	int i;
	CRect rectText;
	int LevelPos;

	for(i=0;i<GetHueBitLevel();i++)
	{
		if((i%4)==0)
		{
			char buf[50];
			sprintf(buf, "%d",(360*i)/GetHueBitLevel());
			LevelPos = GetHLevelPosition(i);
			
			if(GetHueBitLevel()==64)
				rectText.SetRect(MemDC->ValueToPoint(30+LevelPos,25), MemDC->ValueToPoint(60+LevelPos,15));
			else
				rectText.SetRect(MemDC->ValueToPoint(35+LevelPos,25), MemDC->ValueToPoint(60+LevelPos,15));
			MemDC->DrawColorText(buf,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,255,255));
		}
	}

	rectText.SetRect(MemDC->ValueToPoint(380,25), MemDC->ValueToPoint(400,15));

	MemDC->DrawColorText("HUE",rectText,DT_LEFT | DT_VCENTER, RGB(0,255,255));

}

void DrawLumaValueLabel(CMemDCEx *MemDC)
{
	int i;
	CRect rectText;
	int LevelPos;
	for(i=0;i<15;i++)
	{
		char buf[50];
		sprintf(buf, "%d",st_vLevel[i]*4);
		LevelPos = GetVLevelPosition(i);
		rectText.SetRect(MemDC->ValueToPoint(10,40+LevelPos), MemDC->ValueToPoint(30,50+LevelPos));
		MemDC->DrawColorText(buf,rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE, RGB(255,255,255));
	}

	rectText.SetRect(MemDC->ValueToPoint(3,547), MemDC->ValueToPoint(35,522));
	MemDC->DrawColorText("LUMA",rectText,DT_LEFT | DT_VCENTER, RGB(0,255,255));
}

int GetReferLumaIndex(int nLayer)
{
	int ReferLayer=0;
	if(nLayer==0)
		ReferLayer=1;
	else if(nLayer==1)
		ReferLayer=3;
	else if(nLayer==2)
		ReferLayer=6;
	else if(nLayer==3)
		ReferLayer=10;
	else if(nLayer==4)
		ReferLayer=14;
	
	return ReferLayer;
}

void CColorLUTSimple::DrawBMPContent(CMemDCEx *MemDC,CPoint StartPos,int nMaxWidth,int nMaxHeigth)
{
	int i,j=1;
	int LevelPos;
	
	DrawHueValueLabel(MemDC);
	DrawLumaValueLabel(MemDC);

	for(i=0; i<16; i=i++)
	{
		LevelPos = GetVLevelPosition(i);
		MemDC->DrawValueColorLine(27, 30+LevelPos, 387, 30+LevelPos, PS_SOLID, 2, RGB(96,96,96));
	}
}


void CColorLUTSimple::SetReferPosValueFromTable(int SatLayer)
{
	int xAxis,yAxis;
	int LumaIndex;
	int LutValue;

	for(xAxis=0;xAxis<GetHueBitLevel();xAxis++)
	{
		for(yAxis=0;yAxis<15;yAxis++)
		{
			LumaIndex = yAxis;//GetReferLumaIndex(yAxis);
			if(g_pColorLut->m_nCurTab==0)
			{
				if(GetHueBitLevel()==64)
					LutValue=g_pColorLut->lut64bit[LumaIndex][SatLayer][xAxis].Hoffset;
				else
					LutValue=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[LumaIndex][SatLayer][xAxis].Hoffset;
			}
			else if(g_pColorLut->m_nCurTab==1)
			{
				if(GetHueBitLevel()==64)
					LutValue=g_pColorLut->lut64bit[LumaIndex][SatLayer][xAxis].Yoffset;
				else
					LutValue=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[LumaIndex][SatLayer][xAxis].Yoffset;
			}
			else
			{
				if(GetHueBitLevel()==64)
					LutValue=g_pColorLut->lut64bit[LumaIndex][SatLayer][xAxis].Soffset;
				else
					LutValue=g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[LumaIndex][SatLayer][xAxis].Soffset;
			}
			
			if(GetHueBitLevel()==64)
				Refer64BitPosValue[xAxis][yAxis] = LutValue;
			else
				ReferPosValue[xAxis][yAxis]=LutValue;
		}
	}
		
	((CComboBox *)GetDlgItem(IDC_COMBO_SAT_LAYER))->SetCurSel(SatLayer);
}

void CColorLUTSimple::SetTableFromReferValue(int SatLayer)
{
	int xAxis,yAxis;
	int LumaIndex;
	int LutValue;
	
	for(xAxis=0;xAxis<32;xAxis++)
	{
		for(yAxis=0;yAxis<16;yAxis++)
		{
			LumaIndex = yAxis;
			if(GetHueBitLevel()==64)
				LutValue =Refer64BitPosValue[xAxis*2][yAxis];
			else
				LutValue =ReferPosValue[xAxis][yAxis];

			if(g_pColorLut->m_nCurTab==0)
			{
				g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[LumaIndex][SatLayer][xAxis].Hoffset=LutValue;
			}
			else if(g_pColorLut->m_nCurTab==1)
			{
				g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[LumaIndex][SatLayer][xAxis].Yoffset=LutValue;
			}
			else
			{
				g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[LumaIndex][SatLayer][xAxis].Soffset=LutValue;
			}
		}
	}
}

void CColorLUTSimple::SetReferPosValue(int xAxis,int yAxis,int nValue)
{
	if(GetHueBitLevel()==64)
		Refer64BitPosValue[xAxis][yAxis] = nValue;
	else
		ReferPosValue[xAxis][yAxis] = nValue;
}

int CColorLUTSimple::GetReferPosValue(int xAxis,int yAxis)
{
	if(GetHueBitLevel()==64)
		return Refer64BitPosValue[xAxis][yAxis];
	else
		return ReferPosValue[xAxis][yAxis];
}

void CColorLUTSimple::DrawUserPoint(CMemDCEx *MemDC)
{
	
	int xAxis,yAxis,xPos,yPos;
	int CurrHue = GetHueIndex();
	int CurrLuma = GetLumaIndex();
	char buf[50];
	CRect rectText;
	
	for(xAxis=0;xAxis<GetHueBitLevel();xAxis++)
	{
		for(yAxis=0;yAxis<15;yAxis++)
		{
			//yPos = GetVLevelPosition(GetReferLumaIndex(yAxis))+30+GetValueMappingPos(ReferPosValue[xAxis][yAxis]);
			if(GetHueBitLevel()==64)
			{
				xPos = GetHLevelPosition(xAxis)+30;
				yPos = GetVLevelPosition(yAxis)+30 +GetValueMappingPos(Refer64BitPosValue[xAxis][yAxis]);
			}
			else
			{
				xPos = GetHLevelPosition(xAxis)+40;
				yPos = GetVLevelPosition(yAxis)+30 +GetValueMappingPos(ReferPosValue[xAxis][yAxis]);
			}

			if(UserSel.Xidx!=xAxis || UserSel.Yidx!=yAxis)
				MemDC->EllipseValueEx(xPos,yPos, 1, CONST_COLOR_Y, CONST_COLOR_Y, 3);
			else
				MemDC->EllipseValueEx(xPos,yPos, 1, CONST_COLOR_B, CONST_COLOR_B, 3);
			
			if((UserSel.Xidx==xAxis && UserSel.Yidx==yAxis) || g_pColorLut->m_bShowPointValue)
			{
				sprintf(buf, "%d",GetReferPosValue(xAxis,yAxis));
				rectText.SetRect(MemDC->ValueToPoint(xPos-5,yPos+5), MemDC->ValueToPoint(xPos+5,yPos+15));
				MemDC->DrawColorText(buf,rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE, RGB(255,255,255));
			}
		}
	}

	if(((CComboBox *)GetDlgItem(IDC_COMBO_SAT_LAYER))->GetCurSel() == GetSatIndex())
	{
		if(GetHueBitLevel()==64)
		{
			CurrHue = (g_pColorLut->m_nGetColorHue*64)/360;
			xPos = GetHLevelPosition(CurrHue)+30;
		}
		else
			xPos = GetHLevelPosition(CurrHue)+40;
		yPos = GetVLevelPosition(CurrLuma)+30;

		if(xPos>387)
			xPos = 387;
		if(yPos>540)
			yPos = 540;
		MemDC->EllipseValueEx(xPos,yPos, 1, CONST_COLOR_R, CONST_COLOR_R, 3);
	}
}


void CColorLUTSimple::Draw() 
{
	CMemDCEx MemDC_LUT(GetDlgItem(IDC_All_LUT)); 
	BITMAP bmp;
	CPoint StartPos;
	int nMaxWidth,nMaxHeigth;
	if(GetDlgItem(IDC_All_LUT))
	{
		MemDC_LUT.GetBitmap(&bmp, TRUE, TRUE);
		SetPictureBound(MemDC_LUT,&StartPos,&nMaxWidth,&nMaxHeigth);
		DrawBMPColor(&bmp,StartPos,nMaxWidth,nMaxHeigth);
		MemDC_LUT.UpdateBmpDataToMemDC();
		DrawBMPContent(&MemDC_LUT,StartPos,nMaxWidth,nMaxHeigth);
		DrawUserPoint(&MemDC_LUT);
	}
}

int CColorLUTSimple::CheckUserClick(CPoint ClickPos,int CheckPosX,int CheckPosY)
{
	CPoint pt;
	int ret=FALSE;
	int vPos;

	vPos = GetVLevelPosition(CheckPosY)+GetValueMappingPos(GetReferPosValue(CheckPosX,CheckPosY));
	pt = GetUserMappingPos(GetHLevelPosition(CheckPosX),vPos);
	
	if(abs(ClickPos.x-pt.x)<=3 && abs(ClickPos.y-pt.y)<=3)
	{
		ret = TRUE;
	}
	return ret;
}

CPoint CColorLUTSimple::GetUserMappingPos(int HPos,int VPos)
{
	CCalcDCValue calcDC(GetDlgItem(IDC_All_LUT)); 
	calcDC.SetCoord(0,0,400,552);
	
	if(GetHueBitLevel()==64)
		return calcDC.ValueToPoint(HPos+40,VPos-10);
	else
		return calcDC.ValueToPoint(HPos+50,VPos-10);
}

void CheckValueRange(int *SetValue)
{
	if(g_pColorLut->m_nCurTab==0)
	{	
		if(*SetValue>=15) *SetValue=15;	
		if(*SetValue<-16) *SetValue=-16;
	}
	else if(g_pColorLut->m_nCurTab==2)
	{
		if(*SetValue>=23) *SetValue=23;	
		if(*SetValue<-8) *SetValue=-8;
	}
	else
	{
		if(*SetValue>=31) *SetValue=31;	
		if(*SetValue<-32) *SetValue=-32;
	}
}

int CColorLUTSimple::GetGapMappingValue(int nGap)
{
	int MapValue;
	if(g_pColorLut->m_nCurTab==0 || g_pColorLut->m_nCurTab==2)
	{
		MapValue = nGap/2;
	}
	else
	{
		MapValue = nGap;
	}

	CheckValueRange(&MapValue);
	return MapValue;
}

int CColorLUTSimple::GetValueMappingPos(int vValue)
{
	int MapPos;
	if(g_pColorLut->m_nCurTab==0||g_pColorLut->m_nCurTab==2)
	{
		MapPos = vValue*2;
	}
	else
	{
		MapPos = vValue;
	}
	return MapPos;
}


void SetLinkedPos(int type,int Y,int S,int H,int SetValue)
{
	int Satdirect;

	for(Satdirect=0;Satdirect<11;Satdirect++)
	{
		g_pColorLut->ColorLut_SetValue(type,Y,Satdirect,H,SetValue);
	}
}

void CColorLUTSimple::SetSmoothFilter(int FilterType,int Y,int S,int H)
{
	int Gap=0,idx;
	int RefValue= GetFilterValue(FilterType,Y,S,H);
	int NextLayer=UserSel.Yidx+1;
	int NextLayerValue=GetFilterValue(FilterType,NextLayer,S,H);
	int LastLayer=UserSel.Yidx-1;
	int LastLayerValue=GetFilterValue(FilterType,LastLayer,S,H);
	int SetValue;

	if(NextLayer!=0 && LastLayer!=0)
	{
		Gap = NextLayer-Y;		
		for(idx=1;idx<Gap;idx++)
		{
			SetValue = ((RefValue*(Gap-idx))/Gap)+((NextLayerValue*idx)/Gap);
			g_pColorLut->ColorLut_SetValue(FilterType,Y+idx,S,H,SetValue);
			SetLinkedPos(FilterType,Y+idx,S,H,SetValue);
		}
		
		Gap = Y-LastLayer;
		for(idx=1;idx<Gap;idx++)
		{
			SetValue =((LastLayerValue*(Gap-idx))/Gap)+((RefValue*idx)/Gap);
			g_pColorLut->ColorLut_SetValue(FilterType,LastLayer+idx,S,H,SetValue);
			SetLinkedPos(FilterType,LastLayer+idx,S,H,SetValue);
		}
	}
	else if(NextLayer==0)
	{
		for(idx=(Y+1);idx<16;idx++)
		{
			SetValue = RefValue/2;
			g_pColorLut->ColorLut_SetValue(FilterType,idx,S,H,SetValue);
			SetLinkedPos(FilterType,idx,S,H,SetValue);
		}
		Gap = Y-LastLayer;
		for(idx=1;idx<Gap;idx++)
		{
			SetValue =((LastLayerValue*(Gap-idx))/Gap)+((RefValue*idx)/Gap);
			g_pColorLut->ColorLut_SetValue(FilterType,LastLayer+idx,S,H,SetValue);
			SetLinkedPos(FilterType,LastLayer+idx,S,H,SetValue);
		}
	}
	else if(LastLayer==0)
	{
		Gap = NextLayer-Y;		
		for(idx=1;idx<Gap;idx++)
		{
			SetValue = ((RefValue*(Gap-idx))/Gap)+((NextLayerValue*idx)/Gap);
			g_pColorLut->ColorLut_SetValue(FilterType,Y+idx,S,H,SetValue);
			SetLinkedPos(FilterType,Y+idx,S,H,SetValue);
		}
		for(idx=0;idx<Y;idx++)
		{
			SetValue = RefValue/2;
			g_pColorLut->ColorLut_SetValue(FilterType,idx,S,H,SetValue);
			SetLinkedPos(FilterType,idx,S,H,SetValue);
		}
	}
}


int GetNextTargetLayer(int UserSelIdx,int FilterType,int S,int H)
{
	int NextIdx=UserSelIdx+1;
	int NextIdxLayer=0;
	int NextValue=0;
	while(NextIdx<TargetNum)
	{
		NextIdxLayer = NextIdx;
		NextValue=GetFilterValue(FilterType,NextIdx,S,H);
		NextIdx++;
		if(NextValue!=0)
			break;
	}

	return NextIdxLayer;
}

int GetLastTargetLayer(int UserSelIdx,int FilterType,int S,int H)
{
	int LastIdx=UserSelIdx-1;
	int LastIdxLayer=0;
	int LastValue=0;
	while(LastIdx>=0)
	{
		LastIdxLayer = LastIdx;
		LastValue=GetFilterValue(FilterType,LastIdx,S,H);
		LastIdx--;
		if(LastValue!=0)
			break;
	}

	return LastIdxLayer;
}

void CColorLUTSimple::SetNewSmoothFilter(int FilterType,int Y,int S,int H)
{
	int Gap=0,idx;
	int RefValue= GetFilterValue(FilterType,Y,S,H);
	int NextLayer=GetNextTargetLayer(UserSel.Yidx,FilterType,S,H);
	int NextLayerValue=GetFilterValue(FilterType,NextLayer,S,H);
	int LastLayer=GetLastTargetLayer(UserSel.Yidx,FilterType,S,H);
	int LastLayerValue=GetFilterValue(FilterType,LastLayer,S,H);
	int SetValue;
	//TRACE("Next = %d Last=%d",GetNextTargetLayer(UserSel.Yidx,FilterType,S,H),GetLastTargetLayer(UserSel.Yidx,FilterType,S,H));
	if(NextLayer!=0 && LastLayer!=0)
	{
		Gap = NextLayer-Y;		
		for(idx=1;idx<Gap;idx++)
		{
			SetValue = ((RefValue*(Gap-idx))/Gap)+((NextLayerValue*idx)/Gap);
			g_pColorLut->ColorLut_SetValue(FilterType,Y+idx,S,H,SetValue);
			SetLinkedPos(FilterType,Y+idx,S,H,SetValue);
		}
		
		Gap = Y-LastLayer;
		for(idx=1;idx<Gap;idx++)
		{
			SetValue =((LastLayerValue*(Gap-idx))/Gap)+((RefValue*idx)/Gap);
			g_pColorLut->ColorLut_SetValue(FilterType,LastLayer+idx,S,H,SetValue);
			SetLinkedPos(FilterType,LastLayer+idx,S,H,SetValue);
		}
	}
	else if(NextLayer==0)
	{
		for(idx=(Y+1);idx<16;idx++)
		{
			SetValue = RefValue/2;
			g_pColorLut->ColorLut_SetValue(FilterType,idx,S,H,SetValue);
			SetLinkedPos(FilterType,idx,S,H,SetValue);
		}
		Gap = Y-LastLayer;
		for(idx=1;idx<Gap;idx++)
		{
			SetValue =((LastLayerValue*(Gap-idx))/Gap)+((RefValue*idx)/Gap);
			g_pColorLut->ColorLut_SetValue(FilterType,LastLayer+idx,S,H,SetValue);
			SetLinkedPos(FilterType,LastLayer+idx,S,H,SetValue);
		}
	}
	else if(LastLayer==0)
	{
		Gap = NextLayer-Y;
		for(idx=1;idx<Gap;idx++)
		{
			SetValue = ((RefValue*(Gap-idx))/Gap)+((NextLayerValue*idx)/Gap);
			g_pColorLut->ColorLut_SetValue(FilterType,Y+idx,S,H,SetValue);
			SetLinkedPos(FilterType,Y+idx,S,H,SetValue);
		}
		for(idx=0;idx<Y;idx++)
		{
			SetValue = (RefValue*idx)/Y;//RefValue/2;
			g_pColorLut->ColorLut_SetValue(FilterType,idx,S,H,SetValue);
			SetLinkedPos(FilterType,idx,S,H,SetValue);
		}
	}
}


void CColorLUTSimple::SetLutValue(int SetValue)
{
	if(g_pColorLut->m_nCurTab==0)
	{
		g_pColorLut->SetLUT_Hvalue(src_index,UserSel.Xidx,GetSatIndex(),UserSel.Yidx,SetValue);
		SetLinkedPos(SMOOTH_HUE,UserSel.Yidx,GetSatIndex(),UserSel.Xidx,SetValue);
		
		//if(g_pColorLut->m_bsmoothfilteren)
			//SetSmoothFilter(SMOOTH_HUE,UserSel.Yidx,GetSatIndex(),UserSel.Xidx);
	}
	else if(g_pColorLut->m_nCurTab==1)
	{
		g_pColorLut->SetLUT_Yvalue(src_index,UserSel.Xidx,GetSatIndex(),UserSel.Yidx,SetValue);
		SetLinkedPos(SMOOTH_LUMA,UserSel.Yidx,GetSatIndex(),UserSel.Xidx,SetValue);

		if(g_pColorLut->m_bsmoothfilteren)
			SetNewSmoothFilter(SMOOTH_LUMA,UserSel.Yidx,GetSatIndex(),UserSel.Xidx);
	}
	else
	{
		g_pColorLut->SetLUT_Svalue(src_index,UserSel.Xidx,GetSatIndex(),UserSel.Yidx,SetValue);
		SetLinkedPos(SMOOTH_SAT,UserSel.Yidx,GetSatIndex(),UserSel.Xidx,SetValue);

		//if(g_pColorLut->m_bsmoothfilteren)
			//SetSmoothFilter(SMOOTH_SAT,UserSel.Yidx,GetSatIndex(),UserSel.Xidx);
	}
	SetReferPosValueFromTable(GetSatIndex());
}

int CColorLUTSimple::GetLutValue()
{
	if(g_pColorLut->m_nCurTab==0)
	{
		return g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[UserSel.Yidx][GetSatIndex()][UserSel.Xidx].Hoffset;
	}
	else if(g_pColorLut->m_nCurTab==1)
	{
		return g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[UserSel.Yidx][GetSatIndex()][UserSel.Xidx].Yoffset;
	}
	else
	{
		return g_pColorLut->m_colorLutData.lut[src_index].m_LutOffset[UserSel.Yidx][GetSatIndex()][UserSel.Xidx].Soffset;
	}
}

void CColorLUTSimple::SetUserPoint(int State,int SetValue)
{
	if(State==UIState)
	{
		TRACE("x=%d y=%d",UserSel.Xidx,UserSel.Yidx);
		SetReferPosValue(UserSel.Xidx,UserSel.Yidx,SetValue);
		UserSel.nValue = SetValue;
	}
	else if(State==TableState)
	{
		SetTableFromReferValue(GetSatIndex());
		SetLutValue(SetValue);
		g_pColorLut->SetUserActionStep(g_pColorLut->m_nCurTab);
	}
}

void CColorLUTSimple::OnLButtonDown(UINT nFlags, CPoint point) 
{
	for(int xAxis=0;xAxis<GetHueBitLevel();xAxis++)
	{
		for(int yAxis=0;yAxis<16;yAxis++)
		{
			if(CheckUserClick(point,xAxis,yAxis))
			{
				UserSel.IsClick=TRUE;
				UserSel.Xidx=xAxis;
				UserSel.Yidx=yAxis;
				UserSel.CenterPos = GetUserMappingPos(GetHLevelPosition(UserSel.Xidx),GetVLevelPosition(UserSel.Yidx));
				UserSel.nValue = GetReferPosValue(UserSel.Xidx,UserSel.Yidx);
				break;
			}
		}
		if(UserSel.IsClick)
			break;
	}

	CDialog::OnLButtonDown(nFlags, point);
}

void CColorLUTSimple::OnMouseMove(UINT nFlags, CPoint point) 
{
	if(UserSel.IsClick)
	{
		int SetValue=GetGapMappingValue(UserSel.CenterPos.y-point.y);
		int ClickPosValue = GetReferPosValue(UserSel.Xidx,UserSel.Yidx);

		if(ClickPosValue!= SetValue)
		{
			SetUserPoint(UIState,SetValue);
			Draw();
		}
	}
	CDialog::OnMouseMove(nFlags, point);
}

void CColorLUTSimple::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if(UserSel.IsClick)
	{
		SetUserPoint(TableState,UserSel.nValue);
	}
	UserSel.IsClick=FALSE;
	//InitUserData();
	Draw();
	CDialog::OnLButtonUp(nFlags, point);
}

void CColorLUTSimple::SetHueBitRadio(int HueBitID)
{
	if(HueBitID==IDC_RADIO_64BIT)
	{
		((CButton*)GetDlgItem(IDC_RADIO_64BIT))->EnableWindow(SW_SHOW);
		((CButton*)GetDlgItem(IDC_RADIO_32BIT))->EnableWindow(SW_HIDE);
		((CButton*)GetDlgItem(IDC_RADIO_64BIT))->SetCheck(TRUE);
		SetHueBitLevel(64);
		if(g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840ca00,((g_CFrmConnect->ReadRegByAddr(0x5840ca00)&0xffffff7f)+(1<<7)));
	}
	else
	{
		((CButton*)GetDlgItem(IDC_RADIO_64BIT))->EnableWindow(SW_SHOW);
		((CButton*)GetDlgItem(IDC_RADIO_32BIT))->SetCheck(TRUE);
		((CButton*)GetDlgItem(IDC_RADIO_64BIT))->EnableWindow(SW_HIDE);
		((CButton*)GetDlgItem(IDC_RADIO_64BIT))->DestroyWindow();
		((CButton*)GetDlgItem(IDC_RADIO_32BIT))->DestroyWindow();
		SetHueBitLevel(32);
		if(g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840ca00,((g_CFrmConnect->ReadRegByAddr(0x5840ca00)&0xffffff7f)));
	}
}

BOOL CColorLUTSimple::OnInitDialog() 
{
	CDialog::OnInitDialog();
	g_pLutSimple = (CColorLUTSimple*) this;
	InitComboSatLayer();
	if(GetHueBitLevel()==64)
		SetHueBitRadio(IDC_RADIO_64BIT);
	else
		SetHueBitRadio(IDC_RADIO_32BIT);
	SetReferPosValueFromTable(GetSatIndex());
	// TODO: Add extra initialization here
	g_pColorLut->m_bsmoothfilteren = TRUE;
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CColorLUTSimple::OnCommand(WPARAM wParam, LPARAM lParam) 
{	
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	switch (wNotify)
	{
		case BN_CLICKED:
			/*if(nCtrlID==IDC_RADIO_32BIT || nCtrlID==IDC_RADIO_64BIT)
			{
				SetHueBitRadio(nCtrlID);
				g_pColorLut->Transfer32BitTo64Bit();
				SetReferPosValueFromTable(GetSatIndex());
				Draw();
			}*/
			break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void SetSimpleLutRMenu(CMenu *SubMenu)
{
	SubMenu->CreatePopupMenu();
	SubMenu->AppendMenu(MF_STRING | (g_pColorLut->m_bsmoothfilteren?MFS_CHECKED:0),RMENU_SMOOTH_FILTER,"Smooth Filter Enable");
	SubMenu->AppendMenu(MF_STRING | (g_pColorLut->m_bShowPointValue?MFS_CHECKED:0),RMENU_SHOW_POINT_VALUE,"Show Point Value");
}

void CColorLUTSimple::OnRButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	CMenu RMenu;
	RECT rect;
	
	SetSimpleLutRMenu(&RMenu);

	GetWindowRect(&rect);
	int nSelection = RMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL);

	switch(nSelection)
	{
		case RMENU_SMOOTH_FILTER:
		{
			g_pColorLut->m_bsmoothfilteren =!g_pColorLut->m_bsmoothfilteren;
			break;
		}
		case RMENU_SHOW_POINT_VALUE:
		{
			g_pColorLut->m_bShowPointValue = !g_pColorLut->m_bShowPointValue;
			Draw();
			break;
		}
		default:
		{
			TRACE("Unknown Right Menu Item: %d",nSelection);
			break;
		}
	}

	CDialog::OnRButtonDown(nFlags, point);
}

void CColorLUTSimple::OnDestroy() 
{
	g_pColorLut->m_bsmoothfilteren=FALSE;
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
	
}

void CColorLUTSimple::InitComboSatLayer()
{
	CComboBox* pSatLayer = (CComboBox*)GetDlgItem(IDC_COMBO_SAT_LAYER);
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

	pSatLayer->SetCurSel(GetSatIndex());
}

void CColorLUTSimple::OnSelchangeComboSatLayer() 
{
	int nSel = ((CComboBox *)GetDlgItem(IDC_COMBO_SAT_LAYER))->GetCurSel();
	SetReferPosValueFromTable(nSel);
	Draw();
	// TODO: Add your control notification handler code here
}

void CColorLUTSimple::OnLutAdjust(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	int SetValue;
	if(pNMUpDown-> iDelta > 0) // Down
	{
		SetValue=GetReferPosValue(UserSel.Xidx,UserSel.Yidx)-1;
	}
	else if (pNMUpDown-> iDelta <= 0) //Up
	{
		SetValue=GetReferPosValue(UserSel.Xidx,UserSel.Yidx)+1;
	}
	
	CheckValueRange(&SetValue);
	SetUserPoint(UIState,SetValue);
	SetUserPoint(TableState,SetValue);
	Draw();
}
