#if !defined(AFX_LUTHUE_H__B6D60DEB_C4DA_436A_A732_40200EC8AD9E__INCLUDED_)
#define AFX_LUTHUE_H__B6D60DEB_C4DA_436A_A732_40200EC8AD9E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LUTHUE.h : header file
//
#include "ColorLUTLib.h"

/////////////////////////////////////////////////////////////////////////////
// LUTHUE dialog

class LUTHUE : public CDialog
{
// Construction
public:
	LUTHUE(CWnd* pParent = NULL);   // standard constructor

	void DrawBG_HUE(CMemDCEx &MemDC,int index);
	void Draw();
	CRect m_hue[LUTPIC_TOTAL];
	//int m_Sel,m_draw;
	USER_SEL_DATA mSel[LUTPIC_TOTAL];

	int cX0,cY0,cX1,cY1,cMin,cMax;
	void UpdateColor(int LUMA,int SAT);
	void CopyLayer(int SRC,int DEST);	
// Dialog Data
	//{{AFX_DATA(LUTHUE)
	enum { IDD = IDD_LUT_HUE };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(LUTHUE)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	int nLumaIdx[LUTPIC_TOTAL];
	int	nSatIdx[LUTPIC_TOTAL];
	void SetAllLumaSel();
	void SetAllSatSel();
	void InitVariableDefault();
	//void GetPictureBound(CMemDCEx &MemDC,int *nStartX,int *nMaxWidth,int *nStartY,int *nMaxHeigth);
	void DrawBMPColor(BITMAP *bmp,int nLayer,int nS,int nStartX,int nStartY,int nMaxWidth,int nMaxHeigth);
	void DrawBMPContent(CMemDCEx &MemDC);
	void DrawUserSetting(CMemDCEx &MemDC,int index,int Y,int S);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void CopyOneLayer(int DESC,int s_luma_layer,int s_sat_layer);
	void InitComboSatLayer(int ComboxID,DWORD nSel);
	void InitAllSatCombobox();
	// Generated message map functions
	//{{AFX_MSG(LUTHUE)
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

#endif // !defined(AFX_LUTHUE_H__B6D60DEB_C4DA_436A_A732_40200EC8AD9E__INCLUDED_)
