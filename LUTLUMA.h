/*
*SPDX-FileContributor: LUTLUMA implementation, modify the read/write register address and function.
*/
#if !defined(AFX_LUTLUMA_H__6E0B7418_D9D6_465C_B381_CE3E4F9560C7__INCLUDED_)
#define AFX_LUTLUMA_H__6E0B7418_D9D6_465C_B381_CE3E4F9560C7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LUTLUMA.h : header file
//
#include "ColorLUTLib.h"
/////////////////////////////////////////////////////////////////////////////
// LUTLUMA dialog

class LUTLUMA : public CDialog
{
// Construction
public:
	LUTLUMA(CWnd* pParent = NULL);   // standard constructor
	void DrawBG_LUMA(CMemDCEx &MemDC,int index);
	void Draw();	
	void UpdateColor(int LUMA,int SAT);
	//CRect m_luma000,m_luma001,m_luma010,m_luma011;
	CRect m_luma[LUTPIC_TOTAL];
	int cX0,cY0,cX1,cY1,cMin,cMax;
	USER_SEL_DATA mSel[LUTPIC_TOTAL];
	int CopyLayer(int SRC,int DEST);

// Dialog Data
	//{{AFX_DATA(LUTLUMA)
	enum { IDD = IDD_LUT_LUMA };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(LUTLUMA)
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
	void CopyOneLayer(int DESC,int s_luma_layer,int s_sat_layer);
	void DrawBMPColor(BITMAP *bmp,int nLayer,int nS,int nStartX,int nStartY,int nMaxWidth,int nMaxHeigth);
	void DrawBMPContent(CMemDCEx &MemDC);
	void DrawUserSetting(CMemDCEx &MemDC,int index,int Y,int S);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void InitComboSatLayer(int ComboxID,DWORD nSel);
	void InitAllSatCombobox();
	// Generated message map functions
	//{{AFX_MSG(LUTLUMA)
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

#endif // !defined(AFX_LUTLUMA_H__6E0B7418_D9D6_465C_B381_CE3E4F9560C7__INCLUDED_)
