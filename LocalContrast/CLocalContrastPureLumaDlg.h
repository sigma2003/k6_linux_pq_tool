#pragma once
#include "afxdialogex.h"
#include "ParamDefine.h"
#include "XYChartStatic.h"
#include "ILCDlgDelegate.h"

// CLocalContrastPureLumaDlg 对话框
#define NUM_256 256
#define NUM_128 128
#define NUM_0 0
#define NUM_512 512

#define MODE_NUM 3

namespace LocalContrastPureLuma {
	void GraphPointConstrain(int dragIndex, int proposedX, int proposedY, std::vector<XYChartPoint>& points);
}

class CLocalContrastPureLumaDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CLocalContrastPureLumaDlg)

public:
	CLocalContrastPureLumaDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CLocalContrastPureLumaDlg();

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_LOCAL_CONTRAST_PURE_LUMA };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()
private:
	// 内存
	LocalContrastPara* m_pLocalContrastPara;

	int m_swConfigIdx = 0;

	// 图形
	CXYChartStatic m_curvePureLuma;

	// LC主对话框
	ILCDlgDelegate* m_lcDlgDelegate = nullptr;

	void UpdateUiSwConfig();
	void GraphPointChanged(int index, int x, int y);
	void UpdateUiRelatedToGraph();
public:
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnSelchangeComboLocalContrastSwConfig();

	void setMemory(LocalContrastPara* pLocalContrastPara);
	void UpdateUi();
	void UpdateGraph();

	void SetLCDlgDelegate(ILCDlgDelegate* pDlg);
};
