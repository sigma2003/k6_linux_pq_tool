#pragma once
#include "afxdialogex.h"
#include "ParamDefine.h"
#include "XYChartStatic.h"
#include "ILCDlgDelegate.h"

// CLocalContrastChromaProveDlg 对话框
#define BIT_10_MIN 0
#define BIT_10_MAX 1023
#define BIT_4_MIN 0
#define BIT_4_MAX 15
#define BIT_5_MIN 0
#define BIT_5_MAX 31

namespace LocalContrastChromaProve {
	void GraphPointConstrain(int dragIndex, int proposedX, int proposedY, std::vector<XYChartPoint>& points);
}

class CLocalContrastChromaProveDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CLocalContrastChromaProveDlg)

public:
	CLocalContrastChromaProveDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CLocalContrastChromaProveDlg();

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_LOCAL_CONTRAST_CHROMA_PROVE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	DECLARE_MESSAGE_MAP()
private:
	// 内存数据结构
	LocalContrastPara* m_pLocalContrastPara;

	// 图形
	CXYChartStatic m_curveChromaProve;

	// LC主对话框
	ILCDlgDelegate* m_lcDlgDelegate = nullptr;

	UINT16 CalcChromaProveS0();
	void UpdateS0();
	void GraphPointChanged(int index, int x, int y);
	void UpdateRegLumaLevel();

public:
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnSelchangeComboLocalContrastRegLumaLevelSelected();

	void setMemory(LocalContrastPara* pLocalContrastPara);
	void UpdateUi();
	void UpdateGraph();

	void SetLCDlgDelegate(ILCDlgDelegate* pDlg);
};
