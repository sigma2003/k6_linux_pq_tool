/*
*SPDX-FileContributor:  LUTSAT implementation, modify the read/write register address and function.
*/
#if !defined(AFX_LUTSAT_H__5DA4E151_A264_461B_971A_8C117B5F9316__INCLUDED_)
#define AFX_LUTSAT_H__5DA4E151_A264_461B_971A_8C117B5F9316__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LUTSAT.h : header file
//
#include "ColorLUTLib.h"
/////////////////////////////////////////////////////////////////////////////
// LUTSAT dialog

class LUTSAT : public CDialog
{
// Construction
public:
	LUTSAT(CWnd* pParent = NULL);   // standard constructor
	void DrawBG_SAT(CMemDCEx &MemDC,int index);
	void Draw();	
	void UpdateColor(int LUMA,int SAT);
	CRect m_sat[LUTPIC_TOTAL];
	//int m_x0,m_x1,m_y0,m_y1;
	int cX0,cY0,cX1,cY1,cMin,cMax;
	USER_SEL_DATA mSel[LUTPIC_TOTAL];
	
	int CopyLayer(int SRC,int DEST);
// Dialog Data
	//{{AFX_DATA(LUTSAT)
	enum { IDD = IDD_LUT_SATURATION };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(LUTSAT)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	int nLumaIdx[LUTPIC_TOTAL];
	int	nSatIdx[LUTPIC_TOTAL];
	void InitVariableDefault();
	void SetAllLumaSel();
	void SetAllSatSel();
	void OnRButtonDown(UINT nFlags, CPoint point);
	void DrawBMPColor(BITMAP *bmp,int nLayer,int nS,int nStartX,int nStartY,int nMaxWidth,int nMaxHeigth);
	void DrawBMPContent(CMemDCEx &MemDC);
	void DrawUserSetting(CMemDCEx &MemDC,int index,int Y,int S);
	
	void CopyOneLayer(int DESC,int s_luma_layer,int s_sat_layer);
	void InitComboSatLayer(int ComboxID,DWORD nSel);
	void InitAllSatCombobox();
	// Generated message map functions
	//{{AFX_MSG(LUTSAT)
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

#endif // !defined(AFX_LUTSAT_H__5DA4E151_A264_461B_971A_8C117B5F9316__INCLUDED_)
