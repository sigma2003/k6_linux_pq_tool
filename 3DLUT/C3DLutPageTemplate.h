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
	virtual BOOL OnInitDialog();
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);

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

	// 右侧表格控件
	C3DLutControlEditTable m_lutTable;

	// 内存数据结构
	Lut3DMain m_lut3DMainData = {};

	// 右侧lut table数量
	int m_nLutTableCnt = 8;
	
	void InitTabItem(int tabIdx, CString tabName, UINT nIDTemplate, CDialogEx& tabContent);
	void InitComboItem();
	void InitCheckBoxItem();

	void UpdateLutTable();
public:	
	afx_msg void OnSelchangeTab3dlutPageTemplateTab(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDestroy();
	afx_msg void OnSelchangeCombo3dlutPageTemplateTableIndex();
	afx_msg void OnClickedButton3dlutPageTemplateExporttuning();
	afx_msg void OnClickedButton3dlutPageTemplateImporttuning();

	void SetMemory(Lut3DMain* pLut3DMainData);
	void UpdateUi();
	void Bit32ToInfo();
	void SetCalibrationInfo();	

	void GetMemory(Lut3DMain* pLut3DMainData);
	void InfoToBit32();
	void GetCalibrationInfo();
};
