/*
*SPDX-FileContributor:  LUTLUMAHUE implementation, modify the read/write register address and function.
*/
#if !defined(AFX_LUTLUMA_HUE_HUE_H__A79736D7_6828_4F69_A381_64893DE09E6B__INCLUDED_)
#define AFX_LUTLUMA_HUE_HUE_H__A79736D7_6828_4F69_A381_64893DE09E6B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LUTLUMA_HUE.h : header file
//
#include "ColorLUTLib.h"
/////////////////////////////////////////////////////////////////////////////
// CLUTLUMA_HUE dialog

class CLUTLUMA_HUE : public CDialog
{
// Construction
public:
	CLUTLUMA_HUE(CWnd* pParent = NULL);   // standard constructor

	void DrawBG_HUE(CMemDCEx &MemDC,int index);
	void Draw();
	void UpdateColor(int LUMA,int SAT);
	
	CRect m_hue[LUTPIC_TOTAL];
	int cX0,cY0,cX1,cY1,cMin,cMax;
	USER_SEL_DATA mSel[LUTPIC_TOTAL];
	int CopyLayer(int SRC,int DEST);
	
// Dialog Data
	//{{AFX_DATA(CLUTLUMA_HUE)
	enum { IDD = IDD_LUT_LUMA_HUE };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLUTLUMA_HUE)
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
	void CopyOneLayer(int DESC,int s_hue_layer,int s_sat_layer);
	void DrawBMPColor(BITMAP *bmp,int nLayer,int nS,int nStartX,int nStartY,int nMaxWidth,int nMaxHeigth);
	void DrawBMPContent(CMemDCEx &MemDC);
	void DrawUserSetting(CMemDCEx &MemDC,int index,int S,int H);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void InitComboSatLayer(int ComboxID,DWORD nSel);
	void InitAllSatCombobox();
	// Generated message map functions
	//{{AFX_MSG(CLUTLUMA_HUE)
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

#endif // !defined(AFX_LUTLUMA_HUE_H__A79736D7_6828_4F69_A381_64893DE09E6B__INCLUDED_)
