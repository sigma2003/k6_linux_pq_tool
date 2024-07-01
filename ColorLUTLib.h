#ifndef _STDIO_H
#define _STDIO_H  

typedef struct _USER_SEL_DATA
{
	int IsSelect;
	int SelPt;
}USER_SEL_DATA;

typedef struct _USER_SEL_RANGE
{
	int IsUserClick;
	int PicItemIdx;
	CPoint ClickDownPos;
	CPoint ClickUpPos;
}USER_SEL_RANGE;


enum{
	LUT_HUE,
	LUT_LUMA,
	LUT_SAT,
	LUT_LUMA_HUE,
	LUT_LUMA_LUMA,
	LUT_LUMA_SAT,
	LUT_SAT_HUE,
	LUT_SAT_LUMA,
	LUT_SAT_SAT,
};

/*enum{
	LUT_HFILTER,
	LUT_SFILTER,
	LUT_YFILTER,
};*/

enum{
	LUTPIC1,
	LUTPIC2,
	LUTPIC3,
	LUTPIC4,
	LUTPIC_TOTAL,
};

enum{
	RMENU_CP_LU=0x100,
	RMENU_CP_RU,
	RMENU_CP_LD,
	RMENU_CP_RD,
	RMENU_CP_ALL,
	RMENU_SMOOTH_FILTER,
	RMENU_RGB_OVER_RANGE,
	RMENU_SHOW_POINT_VALUE,
	RMENU_SMOOTH_RANGE_3=0x203,
	RMENU_SMOOTH_RANGE_5=0x205,
	RMENU_SMOOTH_RANGE_7=0x207,
	RMENU_SMOOTH_RANGE_9=0x209,
	RMENU_SMOOTH_RANGE_11=0x20B,
	RMENU_SMOOTH_RANGE_13=0x20D,
	RMENU_SMOOTH_RANGE_15=0x20F,
	RMENU_SMOOTH_RANGE_ALL=0x2ff,
};

enum
{	
	SMOOTH_NONE,
	SMOOTH_S,
	SMOOTH_M,
	SMOOTH_L,
};

enum
{	
	SMOOTH_ALL,
	SMOOTH_HUE,
	SMOOTH_LUMA,
	SMOOTH_SAT,
};

enum
{	
	STYLE_PRO,
	STYLE_SIMPLE,
};

int GetDlgItemID(int PicIdx,int DlgIndex);
int GetComboHUEID(int PicIdx,int DlgIndex);
int GetComboLUMAID(int PicIdx,int DlgIndex);
int GetComboSATID(int PicIdx,int DlgIndex);
int GetLutTableItemIdx(CPoint point);

void GetRGBFromYUV(int nY,int nU,int nV,int *nR,int *nG,int *nB);
int CheckUserClick(int DlgIdx,int ItemIdx,int PointIdx,DPOINT UserPoint);
void GetPictureBound(CMemDCEx &MemDC,int *nStartX,int *nMaxWidth,int *nStartY,int *nMaxHeigth,int YStart,int YEnd);
void GetSatBound(CMemDCEx &MemDC,int *nStartX,int *nMaxWidth,int *nStartY,int *nMaxHeigth,int YStart,int YEnd);
void SetRMenuContent(CMenu *SubMenu,int ItemIdx);

int GetYSHRange(int index_YSH);
int GetLutRange(int DlgType);
void CheckRGBRange(COLORRGB *BmpColor);
int GetFilterValue(int FilterType,int Y,int S,int H);

void CheckHueBoundary(int *HValue);
void CheckSATBoundary(int *SValue);
void CheckLumaBoundary(int *YValue);

void SetUserClick(int value);
int GetUserClick();

int GetHWTableValue(int H,int S,int Y);

void SetSmoothWeight(int w1,int w2,int w3,int w4,int w5);
int CountSmoothValue(int Center,int *FilterValue,int CurrPos,int Counttype);
void SetTableLayerValue();
void SetAllPointSmooth(int Item,int strength);

void SetCurrentPosValue();
int GetCurrentPosValue();

void SetUserSelRange(int IsClick,int PicItem,DPOINT ClickPos,int IsStart);
void ResetUserSelRange();
void ResetUserSelPoint();
int IsUserSelRange(int PicItem);
void DrawUserSelRange(CMemDCEx &MemDC,int PicItem);
void CheckUserSelPoint(int DlgIdx);
int IsUserSelectPoint(int PicIdx, int PointIdx);
void SetUserCanUsePos(int IsUse);
int IsUserCanUsePos();
int GetSatIndex();
int GetHueIndex();
int GetLumaIndex();
void CountPointGap(int DlgIdx,int PicIdx,int SrcPtIdx);
int GetPointGap(int PointIdx);
void SetHueBitLevel(int nLevel);
int GetHueBitLevel();
#endif  