#if !defined(AFX_VIDEODECODERLUMAADJUST_H__7B39A50C_B6D9_4C9E_B865_0969BD67034F__INCLUDED_)
#define AFX_VIDEODECODERLUMAADJUST_H__7B39A50C_B6D9_4C9E_B865_0969BD67034F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// VideoDecoderLumaAdjust.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderLumaAdjust dialog

class CVideoDecoderLumaAdjust : public CDialog
{
// Construction
private:
	BOOL bOpenHideItem;
public:
	CVideoDecoderLumaAdjust(CWnd* pParent = NULL);   // standard constructor
	friend class CVideoDecoderDlg;
	BOOL UpdateValue(int nIDC, BYTE value);
	void SetValue(int nIDC, int nItem);
	void Draw_Status_L_Pic();
	void Draw_Status_M_Pic();
	void Draw_Status_H_Pic();
	void Draw_Status_Normal_Pic();
	void Draw_Status_Noisy_Pic();
// Dialog Data
	//{{AFX_DATA(CVideoDecoderLumaAdjust)
	enum { IDD = IDD_DIALOG_VD_Luma_Adjust };
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVideoDecoderLumaAdjust)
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
	//{{AFX_MSG(CVideoDecoderLumaAdjust)
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnPaint();
	void OpenHideItem();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VIDEODECODERLUMAADJUST_H__7B39A50C_B6D9_4C9E_B865_0969BD67034F__INCLUDED_)
