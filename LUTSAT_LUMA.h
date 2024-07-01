/*
*SPDX-FileContributor:  LUTSATLUMA implementation, modify the read/write register address and function.
*/
#if !defined(AFX_LUT_SAT_LUMA_H__BBF17972_B782_41D1_B49A_E63A8B33157D__INCLUDED_)
#define AFX_LUT_SAT_LUMA_H__BBF17972_B782_41D1_B49A_E63A8B33157D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LUT_SAT_LUMA.h : header file
//
#include "ColorLUTLib.h"
/////////////////////////////////////////////////////////////////////////////
// CLUT_SAT_LUMA dialog

class CLUTSAT_LUMA : public CDialog
{
// Construction
public:
	CLUTSAT_LUMA(CWnd* pParent = NULL);   // standard constructor
	void DrawBG_LUMA(CMemDCEx &MemDC,int index);
	void Draw();	
	void UpdateColor(int LUMA,int SAT);
	CRect m_luma[LUTPIC_TOTAL];
	int cX0,cY0,cX1,cY1,cMin,cMax;
	USER_SEL_DATA mSel[LUTPIC_TOTAL];
	int CopyLayer(int SRC,int DEST);
// Dialog Data
	//{{AFX_DATA(CLUTSAT_LUMA)
	enum { IDD = IDD_LUT_SAT_LUMA };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLUTSAT_LUMA)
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
	void DrawBMPColor(BITMAP *bmp,int nLayer1,int nLayer2,int nStartX,int nStartY,int nMaxWidth,int nMaxHeigth);
	void DrawBMPContent(CMemDCEx &MemDC);
	void SetAllLumaSel();
	void SetAllHueSel();
	void CopyOneLayer(int DESC,int s_luma_layer,int s_hue_layer);
	void OnRButtonDown(UINT nFlags, CPoint point);
	// Generated message map functions
	//{{AFX_MSG(CLUTSAT_LUMA)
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

#endif // !defined(AFX_LUT_SAT_LUMA_H__BBF17972_B782_41D1_B49A_E63A8B33157D__INCLUDED_)
