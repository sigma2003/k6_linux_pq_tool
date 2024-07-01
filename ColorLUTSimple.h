#if !defined(AFX_COLORLUTSIMPLE_H__EA87BD8D_A219_4FF5_85B3_C8BA43402601__INCLUDED_)
#define AFX_COLORLUTSIMPLE_H__EA87BD8D_A219_4FF5_85B3_C8BA43402601__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ColorLUTSimple.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CColorLUTSimple dialog

typedef struct _USER_SEL_Point
{
	int IsClick;
	int Xidx;
	int Yidx;
	int nValue;
	CPoint CenterPos;
}USER_SEL_Point;

enum{
	UIState,
	TableState,
};

class CColorLUTSimple : public CDialog
{
// Construction
public:
	CColorLUTSimple(CWnd* pParent = NULL);   // standard constructor
	void SetReferPosValueFromTable(int SatLayer);
	CPoint GetUserMappingPos(int HPos,int VPos);
	void Draw();
// Dialog Data
	//{{AFX_DATA(CColorLUTSimple)
	enum { IDD = IDD_DIALOG_SIMPLE_LUT };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CColorLUTSimple)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	void DrawBMPColor(BITMAP *bmp,CPoint StartPos,int nMaxWidth,int nMaxHeigth);
	void DrawBMPContent(CMemDCEx *MemDC,CPoint StartPos,int nMaxWidth,int nMaxHeigth);
	void DrawUserPoint(CMemDCEx *MemDC);
	
	int GetPicHueValue(int nMaxWidth,int nMaxHeigth,int PosX,int PosY);
	int GetPicLumaValue(int nMaxWidth,int nMaxHeigth,int PosX,int PosY);
	int GetPicSatValue(int nMaxWidth,int nMaxHeigth,int PosX,int PosY);
	int GetValueMappingPos(int vValue);
	int GetLutValue();
	int GetGapMappingValue(int nGap);
	void SetNewSmoothFilter(int FilterType,int Y,int S,int H);
	void SetPictureBound(CMemDCEx &MemDC,CPoint *StartPos,int *Width,int *Height);
	void SetTableFromReferValue(int SatLayer);
	void SetReferPosValue(int xAxis,int yAxis,int nValue);
	int  GetReferPosValue(int xAxis,int yAxis);
	void SetLutValue(int SetValue);
	
	int CheckUserClick(CPoint ClickPos,int CheckPosX,int CheckPosY);
	void SetSmoothFilter(int FilterType,int Y,int S,int H);

	void InitUserData();
	void InitComboSatLayer();

	void SetUserPoint(int State,int SetValue);
	void SetHueBitRadio(int HueBitID);
	
	void DrawHueValueLabel(CMemDCEx *MemDC);
	int GetHLevelPosition(int nLevel);
	int ReferPosValue[32][16];
	int Refer64BitPosValue[64][16];
	USER_SEL_Point UserSel;
	CPoint LeftTop;
	CPoint RightBottom;
	// Generated message map functions
	//{{AFX_MSG(CColorLUTSimple)
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	virtual BOOL OnInitDialog();
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnDestroy();
	afx_msg void OnSelchangeComboSatLayer();
	afx_msg void OnLutAdjust(NMHDR *pNMHDR, LRESULT *pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COLORLUTSIMPLE_H__EA87BD8D_A219_4FF5_85B3_C8BA43402601__INCLUDED_)
