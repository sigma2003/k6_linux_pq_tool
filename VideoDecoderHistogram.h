#if !defined(AFX_VIDEODECODERHISTOGRAM_H__27948258_1C96_402A_8AA6_4F0FD6FC3265__INCLUDED_)
#define AFX_VIDEODECODERHISTOGRAM_H__27948258_1C96_402A_8AA6_4F0FD6FC3265__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// VideoDecoderHistogram.h : header file
//

enum{
    Histogram_Luma,
    Histogram_Cb,
    Histogram_Cr,
    Histogram_Saturation,
    Histogram_Num
};

/////////////////////////////////////////////////////////////////////////////
// VideoDecoderHistogram dialog

class VideoDecoderHistogram : public CDialog
{
// Construction
public:
	VideoDecoderHistogram(CWnd* pParent = NULL);   // standard constructor
       virtual void UpdateUI();
       CMemDCEx m_MemDCLuma, m_MemDCSat, m_MemDCCb, m_MemDCCr;
       CRect m_rectHistLuma, m_rectHistSat, m_rectHistCb, m_rectHistCr;
// Dialog Data
	//{{AFX_DATA(VideoDecoderHistogram)
	enum { IDD = IDD_DIALOG_VD_HISTOGRAM };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(VideoDecoderHistogram)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
       long int m_nRegDec[16], m_nBinIndex[16], m_nRegDecOld[16], m_bBinSel[16];
       double m_dHistogram[Histogram_Num][16], m_dHistogramPer[Histogram_Num][16];
       unsigned long m_ulHistogramTotal[Histogram_Num];
       BYTE m_Stage_Selection;
	// Generated message map functions
	//{{AFX_MSG(VideoDecoderHistogram)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	afx_msg void OnButtonHistogramGetValue();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	void draw(CMemDCEx &MemDC, BYTE bFrameType);
       void GetHistogram(void);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VIDEODECODERHISTOGRAM_H__27948258_1C96_402A_8AA6_4F0FD6FC3265__INCLUDED_)
