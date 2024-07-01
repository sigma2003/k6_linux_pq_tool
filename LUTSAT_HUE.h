/*
*SPDX-FileContributor:  LUTSATHUE implementation, modify the read/write register address and function.
*/
#if !defined(AFX_LUTSAT_HUE_H__C082988C_51C5_473F_AFAF_771C13E9933B__INCLUDED_)
#define AFX_LUTSAT_HUE_H__C082988C_51C5_473F_AFAF_771C13E9933B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LUTSAT_HUE.h : header file
//
#include "ColorLUTLib.h"
/////////////////////////////////////////////////////////////////////////////
// CLUT_SAT_HUE dialog

class CLUTSAT_HUE : public CDialog
{
// Construction
public:
	CLUTSAT_HUE(CWnd* pParent = NULL);   // standard constructor

	void DrawBG_HUE(CMemDCEx &MemDC,int index);
	void Draw();
	CRect m_hue[LUTPIC_TOTAL];
	USER_SEL_DATA mSel[LUTPIC_TOTAL];
	int cX0,cY0,cX1,cY1,cMin,cMax;
	
	void UpdateColor(int LUMA,int SAT);
	int CopyLayer(int SRC,int DEST);
// Dialog Data
	//{{AFX_DATA(CLUTSAT_HUE)
	enum { IDD = IDD_LUT_SAT_HUE };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLUTSAT_HUE)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	int nHueIdx[LUTPIC_TOTAL];
	int	nLumaIdx[LUTPIC_TOTAL];

	void InitVariableDefault();
	void DrawUserSetting(CMemDCEx &MemDC,int index,int Y,int H);
	void DrawBMPColor(BITMAP *bmp,int nLayer,int nS,int nStartX,int nStartY,int nMaxWidth,int nMaxHeigth);
	void DrawBMPContent(CMemDCEx &MemDC);
	void SetAllLumaSel();
	void SetAllHueSel();
	void CopyOneLayer(int DESC,int s_luma_layer,int s_hue_layer);
	void OnRButtonDown(UINT nFlags, CPoint point);
	// Generated message map functions
	//{{AFX_MSG(CLUTSAT_HUE)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFXLUT_SAT_HUE_H__C082988C_51C5_473F_AFAF_771C13E9933B__INCLUDED_)
