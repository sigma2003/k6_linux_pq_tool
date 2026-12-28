#pragma once

#include"CDeringSubDlg.h"
#define DERING_XML_MAX_ITEM 64
typedef struct _dering_data_t {
	unsigned short dering_en;
	unsigned short  penalty_config;
	unsigned short  varr_med_rsh;
	unsigned short  varr_snr_rsh;
	unsigned short  conr_max;
	unsigned short  luma_afa;
	unsigned short  luma_slp;
	unsigned short  luma_max;
	unsigned short  luma_cor;
	unsigned short  edge_gain0;
	unsigned short  edge_gain1;
	unsigned short  edge_gain2;
	unsigned short  edge_rsh;
	unsigned short  edge_max;
	unsigned short  csat_cor;
	unsigned short  csat_gain;
	unsigned short  csat_max;
	unsigned short  alpha_gain;
	unsigned short  alpha_dbg;
	unsigned short  alpha_dbg_th;
	unsigned short  snr_sel;
	unsigned short snr_chk_middle_pxl;
	unsigned short  snr_th1;
	unsigned short  snr_gain1;
	unsigned short  snr_gain2;
	unsigned short  snr_slope;
}DERING, * LPDERING;
// CDeringDlg 对话框
typedef struct  input_mapping_table {
	char name[100];
	unsigned int value;
}MAP_ITEM,*LPMAPITEM;

typedef struct  _dering_xml_data {
	int dering_num;
	int map_num;
	MAP_ITEM map_item[DERING_XML_MAX_ITEM];
	DERING dering_list[DERING_XML_MAX_ITEM];
}DERING_XML_DATA,*LPDERING_XML_DATA;

class CDeringDlg : public CDialog
{
	DECLARE_DYNAMIC(CDeringDlg)
public:
	friend class CDeringSubDlg;
	CDeringDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CDeringDlg();
	DERING m_Dering_data;
	CDeringSubDlg m_dlgDreingSub;

	BOOL ImportXml(int nSelection = 100);
	BOOL ExportXml();
	DERING_XML_DATA m_strDeringXmlData;
	int m_nTableSel;
	BOOL ReadXml(CString path, LPDERING_XML_DATA pData);
    BOOL WriteXml(CString path, LPDERING_XML_DATA pData);
	void SetValue();
	void GetValue();
	void UpdateUI();
// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_DERING };
#endif

protected:
	void ChangeTabSel(int nIndex);
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	CTabCtrl m_tabDering;

	void CreateSubDlg();
	CString GetXmlPath();
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnSetValue();
	afx_msg void OnBnClickedBtnGetValue();
	afx_msg void OnBnClickedButtonNrWritexml();
	afx_msg void OnBnClickedButtonNrReadxml();
	afx_msg void OnBnClickedResumeAdjust();
	afx_msg void OnBnClickedBtnApplyTo();
	afx_msg void OnBnClickedBtnApplyCurrent();
	afx_msg void OnCbnSelchangeComboNrSrcIndex();
	afx_msg void OnBnClickedBtnNrImportvalue();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	CComboBox m_cmbTableIndex;
	CComboBox m_cmbDrSrcIndex;
	afx_msg void OnBnClickedBtnNrExportvalue();
	afx_msg void OnBnClickedBtbSetIndex();
	afx_msg void OnCbnSelchangeComboDrSrc();
};
