#pragma once
#include "afxdialogex.h"
#include "C3DLutControlLineChart.h"
#include "C3DLutControlEditTable.h"
#include "DataStruct.h"

namespace C3DLutPanelSatbinNS {
	void GraphPointConstrain(int dragIndex, int proposedX, int proposedY, std::vector<XY3DLutChartPoint>& points);

	typedef struct lut_3d_hsv_item_data_display {
		int dx;
		int value;
	} Lut3DHsvItemDataDisplay;
}

// C3DLutPanelSatbin 对话框

class C3DLutPanelSatbin : public CDialogEx
{
	DECLARE_DYNAMIC(C3DLutPanelSatbin)

public:
	C3DLutPanelSatbin(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~C3DLutPanelSatbin();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_3DLUT_PANEL_SATBIN_ITEM };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	DECLARE_MESSAGE_MAP()
private:
	// 折线图控件
	C3DLutControlLineChart m_pictureControlLineChart;

	// 表格控件
	C3DLutControlEditTable m_listEditTable;

	// 内存数据结构，外部传入
	Lut3DHsv_32* m_pLut3DHsv;

	// 内存数据结构，数组长度
	const int m_nLut3DHsvLength = 32;

	// 打桩，注意删除
	Lut3DHsv_32  m_lut3DHsvMock = {};

	CRect tableInitRect;
	CRect buttonInitRect;
	CRect graphInitRect;

	void GraphPointChanged(int index, int x, int y);
	void TablePointChanged(int row, int column, const CString& oldText, const CString& newText);

public:
	afx_msg void OnDestroy();	
	afx_msg void OnClickedButton3dlutPanelSatbinToggleContent();
};
