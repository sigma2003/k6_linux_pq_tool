/*
*SPDX-FileContributor:  UV_CORING implementation, modify the read/write register address and function.
*/
#if !defined(AFX_UV_CORING_H__1ACA54BF_B803_4A0C_A14F_450063955C78__INCLUDED_)
#define AFX_UV_CORING_H__1ACA54BF_B803_4A0C_A14F_450063955C78__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// UV_CORING.h : header file
//
#include "ParamDefine.h"
/////////////////////////////////////////////////////////////////////////////
// UV_CORING dialog
#define reg_uv_coring_en				0x5840cb5b //[2]

enum { 
	UVCORING_SAT_1,
	UVCORING_SAT_2,
	UVCORING_SAT_3,
	UVCORING_SAT_END
};

class UV_CORING : public CDialog
{
// Construction
public:
	UV_CORING(CWnd* pParent = NULL);   // standard constructor
	void DrawBG(CMemDCEx &MemDC);
	void Draw_UV_Coring_Curve();
	void MovePoint(CPoint point);
	void SelectPt_UV_Coring(CPoint point);
    int CalcSlope(int hi, int lo);
    void GetValue();  
	void SetValue();
	CDC m_Logo_UVCORING_MemDC;
	CRect m_rectUV_Coring;

	int m_nPtSel;
	bool m_bMouseDownUVCoring;
	void UpdateUI();

	void ComputeUVCoring();
	int cX0,cX1,cY0,cY1;
	
// Dialog Data
	//{{AFX_DATA(UV_CORING)
	enum { IDD = IDD_DIALOG_UV_CORING };
	BOOL	m_bCheck_UVCoringEn;
	BYTE m_bSatIndex;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(UV_CORING)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(UV_CORING)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_UV_CORING_H__1ACA54BF_B803_4A0C_A14F_450063955C78__INCLUDED_)
