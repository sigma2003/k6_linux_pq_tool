#pragma once

#include "CDejaggySub1.h"
#include "CDejaggySub2.h"

typedef struct { 
    int16_t slope_x0;
    int16_t slope_x1;
    int16_t slope_y0;
    int16_t slope_y1;
    int32_t slope_s0;
} djy_config_2;

typedef struct {
    int16_t slope_x0;
    int16_t slope_x1;
    int16_t slope_x2;
    int16_t slope_x3;
    int16_t slope_y0;
    int16_t slope_y1;
    int16_t slope_y3;
    int32_t slope_s0;
    int32_t slope_s2;
} djy_config_3;
typedef struct _djy_data {
    /* --- 基础使能 --- */
    char reg_djg_enable;           // 总使能开关

    /* --- 投影 (Projection) 相关斜率 --- */
    int16_t reg_djg_prj_slope_x0;
    int16_t reg_djg_prj_slope_x1;
    int16_t reg_djg_prj_slope_y0;
    int16_t reg_djg_prj_slope_y1;
    int32_t reg_djg_prj_slope_s0;

    /* --- 全局磁化 (Global Mag) 相关斜率 --- */
    int16_t reg_djg_gmag_slope_x0;
    int16_t reg_djg_gmag_slope_x1;
    int16_t reg_djg_gmag_slope_y0;
    int16_t reg_djg_gmag_slope_y1;
    int32_t reg_djg_gmag_slope_s0;

    /* --- 全局磁化映射 (Global Mag Map) 相关斜率 --- */
    int16_t reg_djg_gmag_map_slope_x0;
    int16_t reg_djg_gmag_map_slope_x1;
    int16_t reg_djg_gmag_map_slope_y0;
    int16_t reg_djg_gmag_map_slope_y1;
    int32_t reg_djg_gmag_map_slope_s0;

    /* --- 最大梯度 (Max Gradient) 相关斜率 --- */
    int16_t reg_djg_gra_max_slope_x0;
    int16_t reg_djg_gra_max_slope_x1;
    int16_t reg_djg_gra_max_slope_y0;
    int16_t reg_djg_gra_max_slope_y1;
    int32_t reg_djg_gra_max_slope_s0;

    /* --- 颜色保护 (Color Protect) 使能 --- */
    char reg_djg_clr_prct_enable;

    /* --- 颜色保护 (Cb) 斜率 --- */
    int16_t reg_djg_clr_prct_cb_slope_x0;
    int16_t reg_djg_clr_prct_cb_slope_x1;
    int16_t reg_djg_clr_prct_cb_slope_x2;
    int16_t reg_djg_clr_prct_cb_slope_x3;
    int16_t reg_djg_clr_prct_cb_slope_y1;
    int16_t reg_djg_clr_prct_cb_slope_y0;
    int16_t reg_djg_clr_prct_cb_slope_y3; // 注意：原列表跳过了 y2，此处保持原样
    int32_t reg_djg_clr_prct_cb_slope_s0;
    int32_t reg_djg_clr_prct_cb_slope_s2; // 注意：原列表跳过了 s1，此处保持原样

    /* --- 颜色保护 (Cr) 斜率 --- */
    int16_t reg_djg_clr_prct_cr_slope_x0;
    int16_t reg_djg_clr_prct_cr_slope_x1;
    int16_t reg_djg_clr_prct_cr_slope_x2;
    int16_t reg_djg_clr_prct_cr_slope_x3;
    int16_t reg_djg_clr_prct_cr_slope_y0;
    int16_t reg_djg_clr_prct_cr_slope_y1;
    int16_t reg_djg_clr_prct_cr_slope_y3; // 注意：原列表跳过了 y2，此处保持原样
    int32_t reg_djg_clr_prct_cr_slope_s0;
    int32_t reg_djg_clr_prct_cr_slope_s2; // 注意：原列表跳过了 s1，此处保持原样

    /* --- 最终增益 --- */
    int16_t reg_djg_final_gain;

} DEJAGGY ,*LPDEJAGGY;

typedef struct _djy_data_ {
    char reg_djg_enable;
    djy_config_2 config_2[4];
    char reg_djg_clr_prct_enable;
    djy_config_3 config_3[2];
    int16_t reg_djg_final_gain;
}DEJAGGY_ARR, * LPDEJAGGY_ARR;

#define DEJAGGY_XML_MAX_ITEM 64
typedef struct  _mapping_table {
    char name[100];
    unsigned int value;
}MAPITEM, * LPMAP_ITEM;

typedef struct  _xml_data {
    unsigned int map_num;
    unsigned int data_num;
    MAPITEM map_item[DEJAGGY_XML_MAX_ITEM];
    DEJAGGY_ARR dejaggy_arr[DEJAGGY_XML_MAX_ITEM];

}XML_DATA, * LPXMLDATA;
// CDejaggyDlg 对话框

class CDejaggyDlg : public CDialog
{
	DECLARE_DYNAMIC(CDejaggyDlg)
    friend class CDejaggySub1;
    friend class CDejaggySub2;
public:
	CDejaggyDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CDejaggyDlg();
	void CreateSubDlg();
	CString GetXmlPath();
    BOOL ImportXml(int nSelection = 100);
    BOOL ExportXml();
    XML_DATA m_strXmlData;
    DEJAGGY m_strDejaggy;
    DEJAGGY_ARR m_DejaggyArr;
    CDejaggySub1 m_dlgDjySub1;
    CDejaggySub2 m_dlgDjySub2;
    void ChangeTabSel(int nIndex);
    BOOL ReadXml(CString path, LPXMLDATA pData);
    BOOL WriteXml(CString path, LPXMLDATA pData);
    void SetValue();
    void GetValue();
    void UpdateUI(int tableIdx);
    void ConvertDejaggyToArr(const DEJAGGY& srcDejaggy, DEJAGGY_ARR& dstArr);
    void ConvertArrToDejaggy(const DEJAGGY_ARR& srcArr, DEJAGGY& dstDejaggy);
// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_DJY };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	CTabCtrl m_tabDjy;
 
    virtual BOOL OnInitDialog();
//    afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
    CButton m_btnEnable;
    CScrollBar m_ScrollBarFinalGain;
    CEdit m_editFinalGain;
    int m_nTableIdx;
    afx_msg void OnBnClickedBtnNrImportvalue();
    afx_msg void OnBnClickedBtnNrExportvalue();
    afx_msg void OnBnClickedBtnSetValue();
    afx_msg void OnBnClickedBtnGetValue();
    CComboBox m_cmbTableIdx;
    CComboBox m_cmbSource;
    afx_msg void OnBnClickedBtbSetIndex();
    CEdit m_editIndex;
    afx_msg void OnTcnSelchangeTabDjyCurveNew(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnCbnSelchangeComboNrSrc();
    afx_msg void OnCbnSelchangeComboNrSrcIndex();
    afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
    afx_msg void OnBnClickedCheckEnable();
};
