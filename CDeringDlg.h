#pragma once

#include"CDeringSubDlg.h"
#define XML_ITEM_MAX_VALUE 10
typedef struct _dering_data_t {
	bool dering_en;
	unsigned char  penalty_config;
	unsigned char  varr_med_rsh;
	unsigned char  varr_snr_rsh;
	unsigned char  conr_max;
	unsigned char  luma_afa;
	unsigned char  luma_slp;
	unsigned char  luma_max;
	unsigned char  luma_cor;
	unsigned char  edge_gain0;
	unsigned char  edge_gain1;
	unsigned char  edge_gain2;
	unsigned char  edge_rsh;
	unsigned char  edge_max;
	unsigned char  csat_cor;
	unsigned char  csat_gain;
	unsigned char  csat_max;
	unsigned char  alpha_gain;
	unsigned char  alpha_dbg;
	unsigned char  alpha_dbg_th;
	unsigned char  snr_sel;
	bool snr_chk_middle_pxl;
	unsigned char  snr_th1;
	unsigned char  snr_gain1;
	unsigned char  snr_gain2;
	unsigned char  snr_slope;
}DERING, * LPDERING;
// CDeringDlg 对话框
typedef struct  input_mapping_table {
	char name[100];
	unsigned int value;
}MAP_ITEM,*LPMAPITEM;

typedef struct  _dering_xml_data {
	int dering_num;
	int map_num;
	MAP_ITEM map_item[XML_ITEM_MAX_VALUE];
	DERING dering_list[XML_ITEM_MAX_VALUE];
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
