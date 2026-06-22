#pragma once
#include "afxdialogex.h"
#include "DataStruct.h"
#include "C3DLutControlLineChart.h"
#include "C3DLutControlEditTable.h"

// C3DLutSubPageHueOffset 对话框
namespace C3DLutSubPageHueOffsetNS {
	void GraphPointConstrain(int dragIndex, int proposedX, int proposedY, std::vector<XY3DLutChartPoint>& points);
}

class C3DLutSubPageHueOffset : public CDialogEx
{
	DECLARE_DYNAMIC(C3DLutSubPageHueOffset)

public:
	C3DLutSubPageHueOffset(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~C3DLutSubPageHueOffset();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_3DLUT_SUBPAGE_HUEOFFSET };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	DECLARE_MESSAGE_MAP()

private:
	C3DLutControlLineChart m_lineChart;
	C3DLutControlEditTable m_listEditTable;

	Lut3DHsvItemDataOffsetHue m_lut3DHsvOffsetHue[32] = {};

	CRect tableInitRect;
	CRect buttonInitRect;
	CRect graphInitRect;

	void GraphPointChanged(int index, int x, int y);
	void TablePointChanged(int row, int column, const CString& oldText, const CString& newText);
	void UpdateGraphYAxis();

	void UpdateGraph();
	void UpdateTable();
public:	
	afx_msg void OnKillfocusEdit3dlutSubpageHueoffsetHuemin();
	afx_msg void OnClickedButton3dlutSubpageHueoffsetExpand();
	afx_msg void OnKillfocusEdit3dlutSubpageHueoffsetHuemax();
	afx_msg void OnKillfocusEdit3dlutSubpageHueoffsetStep();
	afx_msg void OnClickedCheck3dlutSubpageHueoffsetHuelock();

	void SetData(Lut3DHsvItemDataOffsetHue* dataOffsetHue, int size);
	void UpdateUi();

	void GetData(Lut3DHsvItemDataOffsetHue* dataOffsetHue, int size);
};
