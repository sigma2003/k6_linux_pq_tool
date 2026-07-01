#pragma once


#define DR_MAP_THR_NUM 5

// CDeringSubDlg 对话框

class CDeringSubDlg : public CDialog
{
	DECLARE_DYNAMIC(CDeringSubDlg)

public:
	CDeringSubDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CDeringSubDlg();
	void UpdateValue();
	void GetDlgItemValue();


	int x[4], y[4];
	int aPOSTDCTIx[4];
	int aPOSTDCTIy[4];
	int nSharpness_Strength = 1;
	char szText[100];
	CRect rectText;
	COLORREF c[3];
	CRect m_rect_POSTDCTI;
	int m_nPtSel;
	bool m_bMouseDown_POSTDCTI;
	int nP1, nP3;

// 对话框数据
//#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_DERING_CURVE };
//#endif
private:
	void initCtrlData();
	void DrawCurve();
	void DrawBG(CMemDCEx& MemDC_IDC_FRAME_POST_DCTI);
	void DrawFG(CMemDCEx& MemDC_IDC_FRAME_POST_DCTI);
	void SelectPt_POSTDCTI(CPoint point);
	void MovePoint(CPoint point);
	void ComputeXY();
	void setEditRange(UINT nID, int nMin, int nMax);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnTRBNThumbPosChangingSliderSnrTh1(NMHDR* pNMHDR, LRESULT* pResult);
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	afx_msg void OnPaint();

	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnDeltaposSpinVarrMedRsh(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinVarrSnrRsh(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinConrMax(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinLumaAfa(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinLumaSlp(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinLumaMax(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinLumaCor(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinEdgeGain0(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinEdgeGain1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinEdgeGain2(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinEdgeRsh(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinEdgeMax(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinCsatCor(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinCsatGain(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinCsatMax(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinConfig(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinAlphaGain(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinAlphaDbg(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinAlphaDbgTh(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinSnrSel(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinMidPxl(NMHDR* pNMHDR, LRESULT* pResult);
	CButton m_chkEnable;
	CSliderCtrl m_sliderTh1;
	CSliderCtrl m_sliderTh2;
//	afx_msg void OnNMCustomdrawSliderSnrTh1(NMHDR* pNMHDR, LRESULT* pResult);

	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	CScrollBar m_ScTh2;
	afx_msg void OnEnChangeEditVarrMedRsh();
	afx_msg void OnEnChangeEditVarrSnrRsh();
	afx_msg void OnEnChangeEditConrMax();
	afx_msg void OnEnChangeEditLumaAfa();
	afx_msg void OnEnChangeEditLumaSlp();
	afx_msg void OnEnChangeEditLumaMax();
	afx_msg void OnEnChangeEditLumaCor();
	afx_msg void OnEnChangeEditEdgeGain0();
	afx_msg void OnEnChangeEditEdgeGain1();
	afx_msg void OnEnChangeEditEdgeGain2();
	afx_msg void OnEnChangeEditEdgeRsh();
	afx_msg void OnEnChangeEditEdgeMax();
	afx_msg void OnEnChangeEditCsatCor();
	afx_msg void OnEnChangeEditCsatGain();
	afx_msg void OnEnChangeEditCsatMax();
	afx_msg void OnEnChangeEditPenaltyCfg();
	afx_msg void OnEnChangeEditAlphaGain();
	afx_msg void OnEnChangeEditAlphaDbg();
	afx_msg void OnEnChangeEditAlphaDbgTh();
	afx_msg void OnEnChangeEditSnrSel();
	afx_msg void OnEnChangeEditMidPxl();
};
