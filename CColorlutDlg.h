#if !defined(AFX_COLORLUT_H__6B043BCC_059C_49D6_BE0A_DC2FAC0DA388__INCLUDED_)
#define AFX_COLORLUT_H__6B043BCC_059C_49D6_BE0A_DC2FAC0DA388__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// colorlut.h : header file
//
#include "VirtualPanelDlg.h"
#include "ColorLUTLib.h"
#include "ParamDefine.h"
#define extend_lut
/////////////////////////////////////////////////////////////////////////////
// colorlut dialog



static int st_hLevel[32] = {0, 11, 23, 34, 45, 56, 68, 79, 90, 101, 113, 124, 135, 146, 158,
	169, 180, 191, 203, 214, 225, 236, 248, 259, 270, 281, 293, 304, 315, 326, 338,349};
static int st_vLevel[16] = {16, 32, 48, 64, 80, 96, 112, 128, 144, 160 ,176, 192, 208, 224, 240, 256};
static int st_nCubePtCount[8] = {640, 640, 768, 768, 640, 640, 768, 768}; //EvenOdd block Count
static int st_n64BitCubePtCount[16] = {640, 640,640, 640, 768, 768,768, 768, 640, 640,640, 640, 768, 768, 768, 768}; //64bit EvenOdd block Count

#define LUT_HEAD_ID		0x54554c //T=0x54 U=0x55 L=0x4c 
#define m_Global_S_offset 8

typedef struct _LUT_BIN_SUB_HEAD
{
	DWORD dwOffset;
	DWORD dwTableSize;
	DWORD dwCRC;
	DWORD dwReserved;
}LUT531_BIN_SUB_HEAD;

typedef struct _LUT_BIN_HEAD
{
	char szVer[4];
	DWORD dwFileSize;
	WORD wIndexOffset;
	WORD wHeadLength;
	BYTE byTableCount;
	BYTE bySourceCount;
	BYTE HueScale;
	BYTE SatScale;
	BYTE bySrcIndex[MAP_SRC_NUM];
	unsigned char ucReserved1[48-MAP_SRC_NUM];
	char szTag[32];
	LUT531_BIN_SUB_HEAD subHead[MAP_SRCINDEX_MAX_NUM];
}LUT_BIN_HEAD;

typedef struct _LUT_BIN_END
{
	unsigned char ucReserved[12];
	DWORD dwCRC;
}LUT_BIN_END;


typedef struct _UserRecord
{
	int nTable;
	COLOR_LUT last;
	int IsSmooth;
}UserRecord;

typedef struct _LutValue{
	DWORD value;
	int x;
	int y;
	int z;
}LutValue;
//#define selectrange
class CColorlutDlg : public CDialog
{
// Construction
public:
	CColorlutDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CColorlutDlg();
	void CreateSubWindow(int nTabIndex);
	static void CALLBACK GetDataCall(CWnd* pParentWnd);
	void SortLUTV3(IN DWORD (&dwOffset)[16][11][32], OUT DWORD *dwOffsetSort);
	void SortLUT64Bit(IN DWORD (&dwOffset)[16][11][64], OUT DWORD *dwOffsetSort);
	BOOL CalcDiff64Bit(int index,IN LUT_OFFSET (&ptLUTout)[16][11][64], OUT DWORD (&dwOffset)[16][11][64]);
	BOOL CalcDiffV3(int index, IN LUT_OFFSET (&ptLUTout)[16][11][32], OUT DWORD (&dwOffset)[16][11][32]);
	BOOL SaveLutBin(LPCTSTR lpszFileName, LPCTSTR lpszTagName, DWORD* pdwCRC/*=NULL*/);
	int HW_Saturation(int B,int R);
	DWORD HW_Hue(int B,int R);
	DWORD HW_Arctan(DWORD X);

	int GetPivotAddressFromXYZ(int H, int S, int Y);
	DWORD GetAddressFromXYZ(IN int nIdx_x_Cb, IN int nIdx_y_Cr, IN int nIdx_z_Y) ;// Idx = 0~16
	void GetXYZFromAddress(IN DWORD dwAddress, OUT int &nIdx_x_Cb, OUT int &nIdx_y_Cr, OUT int &nIdx_z_Y);
	void GetColor(BOOL bResetPos); 
	void CheckSyncToTV(int H, int S , int Y);
	void SetLutEnable(int bEnable);
	CVirtualPanelDlg m_dlgVirtualPanel;
	colorlut_common m_colorLutData;
	COLOR_REG colorReg;
#ifdef extend_lut 
	CDialog *m_pDlgLUT[9];
#else
	CDialog *m_pDlgLUT[3];
#endif
	DWORD m_PivotAddr[8];
	int m_nCurTab;
	CPoint ptHue[LUTPIC_TOTAL][32];
	CPoint ptLuma[LUTPIC_TOTAL][32];
	CPoint ptSat[LUTPIC_TOTAL][32];
#ifdef extend_lut 
	CPoint pt_LH_Hue[LUTPIC_TOTAL][16];
	CPoint pt_LL_Luma[LUTPIC_TOTAL][16];
	CPoint pt_LS_Sat[LUTPIC_TOTAL][16];

	CPoint pt_SH_Hue[LUTPIC_TOTAL][11];
	CPoint pt_SL_Luma[LUTPIC_TOTAL][11];
	CPoint pt_SS_Sat[LUTPIC_TOTAL][11];

#endif	
	LUT_OFFSET lut64bit[16][11][64];
	BYTE m_bySrcIndex[MAP_SRC_NUM];
	int m_nColLutSrcSel;
	BYTE m_SatScale;
	void LoadLutFromFileDialog(int nSelection = 100);
	void LoadLutXml(int nSelection);
	void OnButtonSetToXml();
	void SortOffsetToLutPt(IN DWORD *dwOffsetSort, OUT LUT_OFFSET (&ptLUTout)[16][11][32]);
	void Sort64bitOffsetToLutPt(IN DWORD *dw64bitOffsetSort, OUT LUT_OFFSET (&ptLUTout)[16][11][64]);
	BOOL CheckTotalTableFileCRC(FILE *fp, OUT DWORD *pdwCRCOut/*=NULL*/);
	BOOL CheckSingleTableCRC(FILE *fp, int nOffset, int nSize, DWORD dwCRCInput);
	void GetLutFromTV();
	void SetLutToTV(BOOL bWriteAll/*=TRUE*/);
	char* GetXmlPathFromTV();
	void LoadLutFromTVShadow();
	void SetLUT_Hvalue(int index,int H,int S,int Y ,int Value);
	void SetLUT_Svalue(int index,int H,int S,int Y ,int Value);
	void SetLUT_Yvalue(int index,int H,int S,int Y ,int Value);
	void SetUserActionStep(int TableIdx);
	//void SetTmpSelect(int nSelect);
	void UpdateTable(int nSel);
	void SetLUT_Smooth_Filter(int FilterType,int index_YSH,int Y,int S,int H);
	void SetLayerValue(int DlgType,int s_layer1,int s_layer2,int d_layer1,int d_layer2);
	void ColorLut_SetFilterOffsetValue(int FilterType,int Y,int S,int H,int SetValue);
	void ColorLut_GetFilterValue(int FilterType,int index_YSH,int Y,int S,int H,int *CenterValue,int *LeftValue,int *RightValue);
	void ColorLut_SetValue(int FilterType,int Y,int S,int H,int SetValue);
	void GetStage1Color();
	void TransTableBySatScale(int index,int SatScale);
	void CheckRegionSet(DWORD *dwOffset);
#ifdef selectrange 
	CPoint m_ptSelStart;
	CPoint m_ptSelEnd;
#endif
// Dialog Data
	//{{AFX_DATA(colorlut)
	enum { IDD = IDD_DIALOG_COLOR_LUT };
	CTabCtrl	m_LUT;
	UINT		m_X;
	UINT		m_Y;
	int		m_nGetColorB;
	int		m_nGetColorG;
	int		m_nGetColorR;
	int		m_nGetColorHue;
	int		m_nGetColorSat;
	int		m_nGetColorY;
	CString	m_LUTtag;
	CString	m_LUTcrc;
	BOOL	m_bAddCRCtoFileName;
	BOOL	m_bSyncWithTV;
	BOOL	m_bLUTen;
	BOOL	m_bsmoothfilteren;
	BOOL	m_ShowRGBOverRange;
	int		m_SmoothRange;
	int		m_SmoothItem;
	int		m_LutStyle;
	int		m_BtnRegion;
	BOOL m_bShowPointValue;
	int		m_nGetColorSatS1;
	int		m_nGetColorHueS1;
	int		m_nGetColorYS1;
	CString	m_process;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(colorlut)
	public:
	virtual BOOL DestroyWindow();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	void *Dlgptr;
	COLOR_LUT Originlut[MAP_SRCINDEX_MAX_NUM];
	void InitSmoothComboBox();
	void InitSourceComboBox();
	void InitRangeComboBox();
	void InitHueDiffComboBox();
	void InitLutTablePoint();
	void InitLutTabDialogData();
	void SetLutTabDialogName();
	void SetLutEnCheckBox(BOOL bEnable);
	void UpdateSubPage(int nTab);
	void SetLutStyle(int StyleID);
	int GetLutHwAddress(int HueIndex,int SatIndex,int LumaIndex);
	int GetLutHw64Address(int HueIndex,int SatIndex,int LumaIndex);
	void Calc64BitValue(DWORD (*Output)[15872]);
	// Generated message map functions
	//{{AFX_MSG(colorlut)
	afx_msg void OnSelchangeTabColorLut(NMHDR* pNMHDR, LRESULT* pResult);
	virtual BOOL OnInitDialog();
	afx_msg void OnLutVirtualPanel();
	afx_msg void OnBUTTONLUTSetIndex();
	afx_msg void OnBtnLoadLutXml();
	afx_msg void OnBtnLutReset();
	afx_msg void OnButtonSetToTv();
	afx_msg void OnBtnApply();
	afx_msg void OnBtnUndo();
	afx_msg void OnBtnRedo();
	afx_msg void OnBtnSetPointSmooth();
	afx_msg void OnBtnGetFromTv();
	afx_msg void OnBtnRangeSet();
	afx_msg void OnSelchangeComboHuediff();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COLORLUT_H__6B043BCC_059C_49D6_BE0A_DC2FAC0DA388__INCLUDED_)
