#pragma once
#include "afxdialogex.h"
#include "C3DLutControlLineChart.h"
#include "C3DLutControlEditTable.h"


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

	DECLARE_MESSAGE_MAP()
private:
	C3DLutControlLineChart m_pictureControlLineChart;
	C3DLutControlEditTable m_listEditTable;
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
};
