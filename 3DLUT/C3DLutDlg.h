#pragma once
#include <vector>
#include <memory>
#include "afxdialogex.h"
#include "C3DLutPageTemplate.h"

#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

// C3DLutDlg 对话框

// 界面左上方Operation下拉框元素数量
#define OPERATION_TABLE_NUM 6

// 界面右上方Bind Source下拉框元素数量
#define LUT_SOURCE_NUM 10

// 界面右侧Lut Table表格数量
#define LUT_TABLE_NUM 8

typedef struct tagLut3DBindSource {
	CString name;
	int tableIndex;
} Lut3DBindSource;

typedef struct tagLut3DXmlMeta {
	UINT32 nMajorVersion;
	UINT32 version;
	CString chipVersion;
} Lut3DXmlMeta;

class C3DLutDlg : public CDialogEx
{
	DECLARE_DYNAMIC(C3DLutDlg)

public:
	C3DLutDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~C3DLutDlg();

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_3DLUT_LAYOUT_MAIN };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnSelchangeCombo3dlutLayoutMainType();
	afx_msg void OnDestroy();
	afx_msg void OnClickedButton3dlutLayoutMainImport();
	afx_msg void OnClickedButton3dlutLayoutMainExport();
	afx_msg void OnSelchangeCombo3dlutLayoutMainSource();
	afx_msg void OnClickedButton3dlutLayoutMainSetIndex();
	afx_msg void OnClickedButton3dlutLayoutMainApplyAll();
	afx_msg void OnClickedButton3dlutLayoutMainApplyTo();
	afx_msg void OnClickedButton3dlutLayoutMainSetValue();
	afx_msg void OnClickedButton3dlutLayoutMainGetValue();
	afx_msg void OnClickedButton3dlutLayoutMainWriteXml();

private:
	// 子界面占位符
	CStatic m_pictureControlSwitch;

	// 子界面对象
	C3DLutPageTemplate m_page3DLutPageTemplate;

	// 内存数据结构，与 Operation区域的Index 对应
	Lut3DMain m_lut3DMainData[OPERATION_TABLE_NUM] = {};

	// 导入XML附属信息
	Lut3DXmlMeta m_lutXmlMeta = {};

	// Bind Source数组
	Lut3DBindSource m_bindSource[LUT_SOURCE_NUM] = {
		{ _T("DTV_SD"), 0 },
		{ _T("DTV_HD"), 0 },
		{ _T("DTV_UHD"), 0 },
		{ _T("HDMI_SD"), 0 },
		{ _T("HDMI_HD"), 0 },
		{ _T("HDMI_UHD"), 0 },
		{ _T("DVI"), 0 },
		{ _T("JPEG"), 0 },
		{ _T("NETWORK"), 0 },
		{ _T("HDR"), 0 }
	};

	// Bind Source下拉框选择id
	int m_3dLutSourceIdx = 0;

	void OnInitOperation();
	void OnInitPageTemplate();
	void OnInitBindSource();

	BOOL ImportXml(int nSelection = 100);
	void DecontructXmlLutTable(int tableIdx, int lutTableIdx, xml_node& lutTableXmlNode);

	BOOL ExportXml();
	BOOL SaveXmlToLocal(CString pathName);
	void ContructXmlParamNodeOfLutTable(Dpy3DLut* lutTableData, size_t lutTableDataLen, xml_node& lutTableNode);

	void SetValue();
	void GetValue();
};
