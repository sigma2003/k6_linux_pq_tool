/*
*SPDX-FileContributor:  LUTLUMASAT implementation, modify the read/write register address and function.
*/
#if !defined(AFX_LUTLUMA_SAT_H__D32FA1F5_53AD_48BE_8D5D_3C33F3E8DA68__INCLUDED_)
#define AFX_LUTLUMA_SAT_H__D32FA1F5_53AD_48BE_8D5D_3C33F3E8DA68__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LUTLUMA_SAT.h : header file
//
#include "ColorLUTLib.h"
/////////////////////////////////////////////////////////////////////////////
// CLUTLUMA_SAT dialog

class CLUTLUMA_SAT : public CDialog
{
// Construction
public:
	CLUTLUMA_SAT(CWnd* pParent = NULL);   // standard constructor
	void DrawBG_SAT(CMemDCEx &MemDC,int index);
	void Draw();	
	void UpdateColor(int LUMA,int SAT);
	CRect m_sat[LUTPIC_TOTAL];
	int cX0,cY0,cX1,cY1,cMin,cMax;
	USER_SEL_DATA mSel[LUTPIC_TOTAL];
	int CopyLayer(int SRC,int DEST);
// Dialog Data
	//{{AFX_DATA(CLUTLUMA_SAT)
	enum { IDD = IDD_LUT_LUMA_SAT };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLUTLUMA_SAT)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	int nHueIdx[LUTPIC_TOTAL];
	int	nSatIdx[LUTPIC_TOTAL];
	void InitVariableDefault();
	void SetAllHueSel();
	void SetAllSatSel();
	void DrawBMPColor(BITMAP *bmp,int nLayer,int nS,int nStartX,int nStartY,int nMaxWidth,int nMaxHeigth);
	void DrawBMPContent(CMemDCEx &MemDC);
	void DrawUserSetting(CMemDCEx &MemDC,int index,int S,int H);
	void CopyOneLayer(int DESC,int s_sat_layer,int s_hue_layer);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void InitComboSatLayer(int ComboxID,DWORD nSel);
	void InitAllSatCombobox();
	// Generated message map functions
	//{{AFX_MSG(CLUTLUMA_SAT)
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

#endif // !defined(AFX_LUTLUMA_SAT_H__D32FA1F5_53AD_48BE_8D5D_3C33F3E8DA68__INCLUDED_)
