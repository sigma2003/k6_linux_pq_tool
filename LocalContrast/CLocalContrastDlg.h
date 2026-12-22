#pragma once
//#include "afxdialogex.h"
#include "CLocalContrastPureLumaDlg.h"
#include "CLocalContrastChromaProveDlg.h"
#include "ILCDlgDelegate.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

// CLocalContrastDlg 对话框
#define LOCAL_CONTRAST_TABLE_NUM 6
#define LOCAL_CONTRAST_SOURCE_NUM 10

// 调试开关
#define DEBUG 0

typedef struct tagBindSource {
	CString name;
	int tableIndex;
} BindSource;

typedef struct tagLocalContrastXmlMeta {
	UINT32 nMajorVersion;
	UINT32 version;
} LocalContrastXmlMeta;

// 发送/接收REG数据，字节数被4整除
typedef struct tagLocalContrastReg {
	LocalContrastHwParaCommon hw_para_common;
	LocalContrastHwMode hw_para_mode; // XML中是数组，长度3
	UINT8 reg_luma_level_selected;
	UINT8 reserved[2];
} LocalContrastReg;

class CLocalContrastDlg : public CDialog, public ILCDlgDelegate
{
	DECLARE_DYNAMIC(CLocalContrastDlg)

public:
	CLocalContrastDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CLocalContrastDlg();

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_LOCAL_CONTRAST };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
private:
	// Tab页签控件
	CTabCtrl m_tabLocalContrastCurve;
	// 硬件，第一个页签
	CLocalContrastChromaProveDlg m_chromaProveDlg;
	// 软件，第二个页签
	CLocalContrastPureLumaDlg m_pureLumaDlg;

	// Local Contrast参数数组
	LocalContrastPara m_localContrastPara[LOCAL_CONTRAST_TABLE_NUM];
	// Local Contrast类型长度
	int m_nDataSize;
	LocalContrastKernelCfg m_lcKernel;
	BOOL m_bLcKernelValid;

	// 界面选择索引：Local Contrast参数数组
	int m_localContrastTableIdx = 0;
	// Bind Source数组
	BindSource m_bindSource[LOCAL_CONTRAST_SOURCE_NUM] = {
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
	// 导入XML的附属信息
	LocalContrastXmlMeta m_lcXmlMeta;

	// 界面选择索引：Source数组
	int m_localContrastSourceIdx = 0;
	// 同步复选框
	BOOL m_lcSync = 0;

	void InitTabItem(int tabIdx, CString tabName, CDialogEx& dialog, UINT templateId);
	void ShowTabDlg(int tabIdx);

	void SwitchMemoryTable();
	void OnInitOperationPanel();
	void OnInitBindSourcePanel(BOOL init = TRUE);

	void SetLocalContrastParaDefault();

	void SetValue();
	void GetValue();

	void ContructXmlParamNode(xml_node& parent, CString nodeName, UINT32 nodeValue);
	BOOL ExportXml();

	void DecontructXmlParamNode(xml_node& node, UINT8& nodeValue);
	void DecontructXmlParamNode(xml_node& node, UINT16& nodeValue);
	BOOL ImportXml(int nSelection = 100);

	BOOL SaveXmlToLocal(CString pathName);

public:
	afx_msg void OnSelchangeTabLocalcontrastCurve(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchangeComboNrSrc();
	afx_msg void OnSelchangeComboNrSrcIndex();
	afx_msg void OnClickedBtbSetIndex();
	afx_msg void OnClickedBtnSetValue();
	afx_msg void OnClickedBtnGetValue();
	afx_msg void OnClickedBtnApplyAll();
	afx_msg void OnClickedBtnApplyTo();
	afx_msg void OnClickedBtnNrImportvalue();
	afx_msg void OnClickedBtnNrExportvalue();
	afx_msg void OnClickedCheckSync();
	afx_msg void OnClickedButtonNrWritexml();

	int GetSyncDelegate();
	void SetValueDelegate();	
};
