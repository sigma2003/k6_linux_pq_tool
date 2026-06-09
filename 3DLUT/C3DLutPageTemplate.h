#pragma once
#include "afxdialogex.h"
#include "C3DLutSubPageLumaBin.h"
#include "C3DLutSubPageHueOffset.h"
#include "C3DLutSubPageRGBCalibrationCfg.h"
#include "C3DLutSubPageColorProtect.h"
#include "C3DLutSubPageLoopHsvTuning.h"
#include "C3DLutSubPageReadColorValue.h"

// C3DLutPageTemplate 对话框

class C3DLutPageTemplate : public CDialogEx
{
	DECLARE_DYNAMIC(C3DLutPageTemplate)

public:
	C3DLutPageTemplate(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~C3DLutPageTemplate();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_3DLUT_PAGE_TEMPLATE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
private:
	CTabCtrl m_tabCtrlSubPage;

	C3DLutSubPageLumaBin m_tabSubPageLumaBin0;
	C3DLutSubPageLumaBin m_tabSubPageLumaBin1;
	C3DLutSubPageLumaBin m_tabSubPageLumaBin2;
	C3DLutSubPageLumaBin m_tabSubPageLumaBin3;
	C3DLutSubPageHueOffset m_tabSubPageHueOffset;
	C3DLutSubPageRGBCalibrationCfg m_tabSubPageRGBCali;
	C3DLutSubPageColorProtect m_tabSubPageColorProtect;
	C3DLutSubPageLoopHsvTuning m_tabSubPageLoopHsvTuning;
	C3DLutSubPageReadColorValue m_tabSubPageReadColorValue;

	std::vector<CDialogEx *> m_tabSubPageList;

	void InitTabItem(int tabIdx, CString tabName, UINT nIDTemplate, CDialogEx& tabContent);
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeTab3dlutPageTemplateTab(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDestroy();
};
