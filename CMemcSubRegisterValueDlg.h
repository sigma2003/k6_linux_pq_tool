#pragma once
#include "afxdialogex.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
#include <map>
using namespace std;
using namespace pugi;
// CMemcSubRegisterValueDlg 对话框

struct SearchInfo {
	int index;
	int modeIndex;
	int paramIndex;
	CString modeName;
	CString params;
};
struct ParamInfo {
	std::string name;
	std::string value;
	int decValue;
	unsigned int addr;
	int bitStart;
	int bitEnd;
};
class CMemcSubRegisterValueDlg : public CDialog
{
	DECLARE_DYNAMIC(CMemcSubRegisterValueDlg)

public:
	CMemcSubRegisterValueDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CMemcSubRegisterValueDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_MEMC_REGISTER_SET };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	CListBox mListCtrlMode;
	CListBox mListCtrlParameters;
	CEdit mEtDecValue;
	CEdit mEtValue;
	CEdit mEtBitStart;
	CEdit mEtBitEnd;
	CEdit mEtAddr;
	CEdit mCtrlEtSearch;
	INT16 m_ValueCtrlIds[32];
	INT16 m_BitCtrlIds[32];
	afx_msg void OnBnClickedButtonMemcRegisterSave();
	afx_msg void OnBnClickedButtonMemcRegisterSet();
	virtual BOOL OnInitDialog();
	DWORD GetPosBitValue(int start, int end);
	void SetPosBitValue(int start, int end,INT32 value);
public:
	BOOL LoadXml();
	BOOL SetValueToDut(DWORD addr, DWORD value);
	BOOL GetValueFromTV(DWORD addr, int start, int end, INT32& value);
	DWORD getAddrValue(CString name,DWORD addr,DWORD value);
	void InitDocMemcXml();
	void updateDocData();
	void ExtractParamInfo(const pugi::xml_node& root);
public:
	xml_document m_docMemc;
	char m_strXmlPath[256];
	CList< xml_node, xml_node&> m_listMode;
	CList< xml_node, xml_node&> m_listParam;
	xml_node *m_nodeCurSelMode;
	xml_node* m_nodeCurSelParam;
	int m_intCurSelModeIndex;
	int m_intCurSelParamIndex;
	CList<CString> m_strList;
	CStringArray unDownList;
	int searchResult;
	int showCurrentResult;
	CList<SearchInfo> m_searchList;
	map<int ,CList<int>> m_mapSearchMap;
	afx_msg void OnLbnSelchangeListMemcRegisterMode();
	afx_msg void OnLbnSelchangeListMemcRegisterParameters();
	afx_msg void OnBnClickedButtonSearch();


	afx_msg void OnEnChangeEditMemcRegisterDecValue();
//	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
//	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
//	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnHotKey(UINT nHotKeyId, UINT nKey1, UINT nKey2);
	CStatic m_staAddr;
	CStatic m_staBitEnd;
	CStatic m_staBitStart;
//	CListCtrl m_listCtrlBinValue;
//	afx_msg void OnPaint();
	afx_msg void OnEnChangeEditRegisterMemcValue();
	afx_msg void OnBnClickedButtonMemcRExport();
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	afx_msg void OnBnClickedButtonMemcSetModeValue();
	afx_msg void OnBnClickedButtonMemcSetAllValue();
	afx_msg void OnBnClickedButtonMemcRegGetValue();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnBnClickedButtonMemcSearchResultNext();
	afx_msg void OnBnClickedButtonMemcGetAllValue();
};
