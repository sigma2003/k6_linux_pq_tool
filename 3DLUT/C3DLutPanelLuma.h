#pragma once
#include "afxdialogex.h"
#include "C3DLutControlLineChart.h"

namespace C3DLutPanelLumaNS {
	void GraphPointConstrain(int dragIndex, int proposedX, int proposedY, std::vector<XY3DLutChartPoint>& points);
}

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
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
private:
	C3DLutControlLineChart m_lineChart;

	void GraphPointChanged(int index, int x, int y);
public:
	afx_msg void OnBnClickedButton3dlutPanelLumaReset();	
	afx_msg void OnSize(UINT nType, int cx, int cy);
};
