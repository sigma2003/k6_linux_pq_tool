#pragma once


#define X_MAXVAL 1023
#define Y_MAXVAL 1023
// CDejaggySub2 对话框
#define MAP_THR_NUM 5
#define TMAP_X_NUM 6
#define MAP_Y_NUM 6
#define DJY_SUB1_CURVE_NUM 4

typedef struct _DJY_SET__
{
	int x[MAP_THR_NUM + 1];//Thr5 don't save to bin
	int y[TMAP_X_NUM];
	int s[MAP_Y_NUM + 1];//Fac6 don't save to bin
}DJY_SET_2;
// CDejaggySub1 对话框

class CDejaggySub1 : public CDialog
{
	DECLARE_DYNAMIC(CDejaggySub1)

public:
	CDejaggySub1(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CDejaggySub1();
	CString m_strCurveTitle[DJY_SUB1_CURVE_NUM];


// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_DJG_SUB1 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	CComboBox m_cmbCurveType;
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	CScrollBar m_scrollX0;
	CScrollBar m_scrollX1;
	CScrollBar m_scrollY0;
	CScrollBar m_scrollY1;
	CScrollBar m_scrollS0;

	CRect m_rectCur;
	CPoint m_ptDropCur;
	int m_nCurIdx;
	DJY_SET_2 m_DJYSet[DJY_SUB1_CURVE_NUM];
	BYTE m_nSetPtSel;
	BOOL m_bDropStart, m_bMovePt;
	int m_nSetPtSelTNR;
	BOOL CheckRange(CPoint point);
	void DrawDJYMapCurve();
	BOOL CheckIsPoint(CPoint point);
	double TransferValue(BOOL bPointToValue, double value);
	virtual BOOL OnInitDialog();
	void GetUIValue();
	void SetUIValue(int tabIdx, int idx);
	void GenerateData();
	afx_msg void OnCbnSelchangeComboCurveType();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
};
