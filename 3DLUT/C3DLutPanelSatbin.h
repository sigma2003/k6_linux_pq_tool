#pragma once
#include "afxdialogex.h"
#include "C3DLutControlLineChart.h"
#include "C3DLutControlEditTable.h"
#include "DataStruct.h"
#include "GlobalDataOf3DLut.h"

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
	C3DLutPanelSatbin(int nLumaBinIdx, int nSatBinIdx, CWnd* pParent = nullptr);   // 标准构造函数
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
	int m_nLumaBinIdx;
	int m_nSatBinIdx;

	// 折线图控件
	C3DLutControlLineChart m_pictureControlLineChart;

	// 表格控件
	C3DLutControlEditTable m_listEditTable;

	const int m_nYAxisDisplayScale = 100;
	Lut3DHsvItemData m_dataSatbin[32] = {};

	CRect tableInitRect;
	CRect buttonInitRect;
	CRect graphInitRect;

	void GraphPointChanged(int index, int x, int y);
	void TablePointChanged(int row, int column, const CString& oldText, const CString& newText);

	void UpdateGraph();
	void UpdateTable();
public:
	afx_msg void OnDestroy();	
	afx_msg void OnClickedButton3dlutPanelSatbinToggleContent();

	void SetData(Lut3DHsvItemData* dataSatbin, int size);
	void UpdateUi();

	void GetData(Lut3DHsvItemData* dataSatbin, int size);
};
