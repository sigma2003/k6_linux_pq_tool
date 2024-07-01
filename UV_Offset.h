/*
*SPDX-FileContributor:  UV_Offset implementation, modify the read/write register address and function.
*/
#if !defined(AFX_UV_OFFSET_H__BB47C33A_611A_4487_8484_6DDE982E3CE8__INCLUDED_)
#define AFX_UV_OFFSET_H__BB47C33A_611A_4487_8484_6DDE982E3CE8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// UV_Offset.h : header file
//
#include "ParamDefine.h"
//UV Offset(dpy_reg_wrap)
#define reg_uv_offset_en 0x5810C600 // [0]
#define reg_uvoffset_method_select 0x5810C601 // [2:0]
#define reg_off_lumi_low 0x5810C604 // [9:0]
#define reg_off_lumi_high 0x5810C608 // [9:0]
#define reg_uv_off_cb 0x5810C60c // [9:0]
#define reg_slope_maxrgb_cb 0x5810C610 // [10:0]
#define reg_uv_off_cr 0x5810C614 // [9:0]
#define reg_slope_maxrgb_cr 0x5810C618 // [10:0]
#define reg_off_sat_low_low2 0x5810C61c // [9:0]
#define reg_off_sat_low_low 0x5810C620 // [9:0]
#define reg_off_sat_low 0x5810C624 // [9:0]
#define reg_off_sat_high 0x5810C628 // [9:0]
#define reg_uv_sat_offset_cb 0x5810C62c // [9:0]
#define reg_uv_offset_cb 0x5810C630 // [9:0]
#define reg_slope_sat_cb2 0x5810C634 // [10:0]
#define reg_slope_sat_cb 0x5810C638 // [10:0]
#define reg_uv_sat_offset_cr 0x5810C63c // [9:0]
#define reg_uv_offset_cr 0x5810C640 // [9:0]
#define reg_slope_sat_cr2 0x5810C644 // [10:0]
#define reg_slope_sat_cr 0x5810C648 // [10:0]

enum{
    UVOffset_Method_1,
    UVOffset_Method_2,
    UVOffset_Method_3,
    UVOffset_Method_MAX,
};

enum{
    UVOffset_CB,
    UVOffset_CR,
    UVOffset_CBCR_NUM,
};

/////////////////////////////////////////////////////////////////////////////
// UV_Offset dialog

class UV_Offset:public CDialog
{
// Construction
public:
	UV_Offset(CWnd* pParent = NULL);   // standard constructor
	void Draw(void); 
	void DrawBG(CMemDCEx &MemDC);
	void DrawFG(CMemDCEx &MemDC);
      void SelectPt(CPoint point);
      void MovePoint(CPoint point);
      int CalcSlope(int Xdist, int Ydist);
      void UpdataFrameValue(void);
      void SetValue(void);
      void GetValue(void); 
      void Set_LocalVar_to_TableVar(void);
      int UVOffsetFrame_x[UVOffset_Method_MAX][4], UVOffsetFrame_y[UVOffset_Method_MAX][UVOffset_CBCR_NUM][4];
      char szText[100];
      CRect rectText;
      COLORREF colorref[3];
      CRect m_rect_UVOffset;
      int m_nUVOffsetPointSel;
      bool m_bMouseDown_UV_Offset;

      void UpdateUI();
// Dialog Data
	//{{AFX_DATA(UV_Offset)
	enum { IDD = IDD_DIALOG_UV_OFFSET };
	int		m_UVOffsetCbCrSel;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(UV_Offset)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(UV_Offset)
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

#endif // !defined(AFX_UV_OFFSET_H__BB47C33A_611A_4487_8484_6DDE982E3CE8__INCLUDED_)
