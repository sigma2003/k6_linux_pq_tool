#pragma once


#define X_MAXVAL 1023
#define Y_MAXVAL 1023
// CDejaggySub2 对话框
#define MAP_THR_NUM 5
#define TMAP_X_NUM 6
#define MAP_Y_NUM 6

typedef struct _DJY_SET_
{
	int x[MAP_THR_NUM + 1];//Thr5 don't save to bin
	int y[TMAP_X_NUM];
	int s[MAP_Y_NUM + 1];//Fac6 don't save to bin
}DJY_SET;
class CDejaggySub2 : public CDialog
{
	DECLARE_DYNAMIC(CDejaggySub2)

public:
	CDejaggySub2(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CDejaggySub2();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_DJG_SUB2 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	CComboBox m_cmbCurveType;
	CButton m_chkEnable;
	CScrollBar m_scrollX0;
	CScrollBar m_scrollX1;
	CScrollBar m_scrollX2;
	CScrollBar m_scrollX3;
	CScrollBar m_scrollY0;
	CScrollBar m_scrollY1;
	CScrollBar m_scrollY3;
	CScrollBar m_scrollS0;
	CScrollBar m_scrollS2;
	int x[6], y[6];
	CRect m_rectCur;
	CPoint m_ptDropCur;
	int m_nCurIdx;
	DJY_SET m_DJYSet[2];
	BYTE m_nSetPtSel;
	BOOL m_bDropStart, m_bMovePt;
	int m_nSetPtSelTNR;
	BOOL CheckRange(CPoint point);
	void DrawDJYMapCurve();
	BOOL CheckIsPoint(CPoint point);
	void SetScrollRange();
	virtual BOOL OnInitDialog();
	void GenerateData();
	void UpdateUI(int tableIdx, int idx);
	double TransferValue(BOOL bPointToValue, double value);
	afx_msg void OnCbnSelchangeComboCurveType();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
//	afx_msg void OnMove(int x, int y);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnBnClickedCheckEnable();
};
