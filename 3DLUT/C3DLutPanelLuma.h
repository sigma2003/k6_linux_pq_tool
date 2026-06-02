#pragma once
#include "afxdialogex.h"
#include "C3DLutControlLineChart.h"

// C3DLutPanelLuma 对话框

class C3DLutPanelLuma : public CDialogEx
{
	DECLARE_DYNAMIC(C3DLutPanelLuma)

public:
	C3DLutPanelLuma(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~C3DLutPanelLuma();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_3DLUT_PANEL_LUMA };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
private:
	C3DLutControlLineChart m_lineChart;
public:
	afx_msg void OnBnClickedButton3dlutPanelLumaReset();
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
};
