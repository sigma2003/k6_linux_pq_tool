#if !defined(AFX_VIDEODECODERCHROMAENHANCE_H__E574182B_25E4_4DD5_B959_F9BD593E96A6__INCLUDED_)
#define AFX_VIDEODECODERCHROMAENHANCE_H__E574182B_25E4_4DD5_B959_F9BD593E96A6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// VideoDecoderChromaEnhance.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderChromaEnhance dialog
#define ID_ALL -1

enum
{
	FRAME_ANGLE_LEVEL,
	FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_PRIMARY,
	FRAME_ADAPTIVE_CHROMA_SHARPNESS_CB_SECONDARY,
	FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_PRIMARY,
	FRAME_ADAPTIVE_CHROMA_SHARPNESS_CR_SECONDARY
};

class CVideoDecoderChromaEnhance : public CDialog
{
// Construction
private:
	BOOL bOpenHideItem;
public:
	CVideoDecoderChromaEnhance(CWnd* pParent = NULL);   // standard constructor
	friend class CVideoDecoderDlg;
	BOOL UpdateValue(int nIDC, BYTE value);
	void SetValue(int nIDC, int nItem);
	void Draw_Angle_Level_Curve();
	void Draw_Angle_Level_BG(CMemDCEx &MemDC);
	void Draw_Adaptive_Chroma_Sharpness_Cb_Primary_BG(CMemDCEx &MemDC);
	void Draw_Adaptive_Chroma_Sharpness_Cb_Primary_Curve();
	void Draw_Adaptive_Chroma_Sharpness_Cb_Secondary_BG(CMemDCEx &MemDC);
	void Draw_Adaptive_Chroma_Sharpness_Cb_Secondary_Curve();
	void Draw_Adaptive_Chroma_Sharpness_Cr_Primary_BG(CMemDCEx &MemDC);
	void Draw_Adaptive_Chroma_Sharpness_Cr_Primary_Curve();
	void Draw_Adaptive_Chroma_Sharpness_Cr_Secondary_BG(CMemDCEx &MemDC);
	void Draw_Adaptive_Chroma_Sharpness_Cr_Secondary_Curve();
	void Set_Value_AngleLevel(int nItem);
	void Set_Value_AdaptiveChromaSharpness_Cb_Primary(int nItem);
	void Set_Value_AdaptiveChromaSharpness_Cb_Secondary(int nItem);
	void Set_Value_AdaptiveChromaSharpness_Cr_Primary(int nItem);
	void Set_Value_AdaptiveChromaSharpness_Cr_Secondary(int nItem);
	void Draw_Status_L_Pic();
	void Draw_Status_M_Pic();
	void Draw_Status_H_Pic();
	
	
	void MovePoint(BYTE bFrameId, CPoint point);
	void SelectPt(BYTE bFrameId, CPoint point);
	void OpenHideItem();
	int AngleLevel_xMin, AngleLevel_yMin, AngleLevel_xMax, AngleLevel_yMax;
	int Adaptive_Chroma_Sharpness_Prinary_xMin, Adaptive_Chroma_Sharpness_Prinary_yMin, Adaptive_Chroma_Sharpness_Prinary_xMax, Adaptive_Chroma_Sharpness_Prinary_yMax;	
	int Adaptive_Chroma_Sharpness_Secondary_xMin, Adaptive_Chroma_Sharpness_Secondary_yMin, Adaptive_Chroma_Sharpness_Secondary_xMax, Adaptive_Chroma_Sharpness_Secondary_yMax;	
	CRect m_Rect_Angle_Level, m_Rect_Adaptive_Chroma_Sharpness_Cb_Primary, m_Rect_Adaptive_Chroma_Sharpness_Cb_Secondary, m_Rect_Adaptive_Chroma_Sharpness_Cr_Primary, m_Rect_Adaptive_Chroma_Sharpness_Cr_Secondary;
	int m_nPtSel;
	bool m_bMouseDown;
	CRect m_Rect_Status_L, m_Rect_Status_M, m_Rect_Status_H;
	

// Dialog Data
	//{{AFX_DATA(CVideoDecoderChromaEnhance)
	enum { IDD = IDD_DIALOG_VD_Chroma_Enhance };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVideoDecoderChromaEnhance)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	virtual void UpdateUI(int nID, int nItem);	
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CVideoDecoderChromaEnhance)
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual BOOL OnInitDialog();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VIDEODECODERCHROMAENHANCE_H__E574182B_25E4_4DD5_B959_F9BD593E96A6__INCLUDED_)
