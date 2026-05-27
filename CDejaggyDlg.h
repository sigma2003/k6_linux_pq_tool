#pragma once

#include "CDejaggySub1.h"
typedef struct { 
    int32_t slope_x0;
    int32_t slope_x1;
    int32_t slope_y0;
    int32_t slope_y1;
    int32_t slope_s0;
} djy_config_2;

typedef struct {
    int32_t slope_x0;
    int32_t slope_x1;
    int32_t slope_x2;
    int32_t slope_x3;
    int32_t slope_y0;
    int32_t slope_y1;
    int32_t slope_y2;
    int32_t slope_y3;
    int32_t slope_s0;
    int32_t slope_s2;
} djy_config_3;
typedef struct {
    /* --- 基础使能 --- */
    int32_t reg_djg_enable;           // 总使能开关

    /* --- 投影 (Projection) 相关斜率 --- */
    int32_t reg_djg_prj_slope_x0;
    int32_t reg_djg_prj_slope_x1;
    int32_t reg_djg_prj_slope_y0;
    int32_t reg_djg_prj_slope_y1;
    int32_t reg_djg_prj_slope_s0;

    /* --- 全局磁化 (Global Mag) 相关斜率 --- */
    int32_t reg_djg_gmag_slope_x0;
    int32_t reg_djg_gmag_slope_x1;
    int32_t reg_djg_gmag_slope_y0;
    int32_t reg_djg_gmag_slope_y1;
    int32_t reg_djg_gmag_slope_s0;

    /* --- 全局磁化映射 (Global Mag Map) 相关斜率 --- */
    int32_t reg_djg_gmag_map_slope_x0;
    int32_t reg_djg_gmag_map_slope_x1;
    int32_t reg_djg_gmag_map_slope_y0;
    int32_t reg_djg_gmag_map_slope_y1;
    int32_t reg_djg_gmag_map_slope_s0;

    /* --- 最大梯度 (Max Gradient) 相关斜率 --- */
    int32_t reg_djg_gra_max_slope_x0;
    int32_t reg_djg_gra_max_slope_x1;
    int32_t reg_djg_gra_max_slope_y0;
    int32_t reg_djg_gra_max_slope_y1;
    int32_t reg_djg_gra_max_slope_s0;

    /* --- 颜色保护 (Color Protect) 使能 --- */
    int32_t reg_djg_clr_prct_enable;

    /* --- 颜色保护 (Cb) 斜率 --- */
    int32_t reg_djg_clr_prct_cb_slope_x0;
    int32_t reg_djg_clr_prct_cb_slope_x1;
    int32_t reg_djg_clr_prct_cb_slope_x2;
    int32_t reg_djg_clr_prct_cb_slope_x3;
    int32_t reg_djg_clr_prct_cb_slope_y0;
    int32_t reg_djg_clr_prct_cb_slope_y1;
    int32_t reg_djg_clr_prct_cb_slope_y3; // 注意：原列表跳过了 y2，此处保持原样
    int32_t reg_djg_clr_prct_cb_slope_s0;
    int32_t reg_djg_clr_prct_cb_slope_s2; // 注意：原列表跳过了 s1，此处保持原样

    /* --- 颜色保护 (Cr) 斜率 --- */
    int32_t reg_djg_clr_prct_cr_slope_x0;
    int32_t reg_djg_clr_prct_cr_slope_x1;
    int32_t reg_djg_clr_prct_cr_slope_x2;
    int32_t reg_djg_clr_prct_cr_slope_x3;
    int32_t reg_djg_clr_prct_cr_slope_y0;
    int32_t reg_djg_clr_prct_cr_slope_y1;
    int32_t reg_djg_clr_prct_cr_slope_y3; // 注意：原列表跳过了 y2，此处保持原样
    int32_t reg_djg_clr_prct_cr_slope_s0;
    int32_t reg_djg_clr_prct_cr_slope_s2; // 注意：原列表跳过了 s1，此处保持原样

    /* --- 最终增益 --- */
    int32_t reg_djg_final_gain;

} DEJAGGY ,*LPDEJAGGY;



// CDejaggyDlg 对话框

class CDejaggyDlg : public CDialog
{
	DECLARE_DYNAMIC(CDejaggyDlg)
    friend class CDejaggySub1;
public:
	CDejaggyDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CDejaggyDlg();
	void CreateSubDlg();
	CString GetXmlPath();
    BOOL ImportXml(int nSelection = 100);
    BOOL ExportXml();
    DEJAGGY m_strDejaggy;
    djy_config_2 m_strDjyConfig2[4];
    djy_config_3 m_strDjyConfig3[2];
    CDejaggySub1 m_dlgDjySub1;
    void ChangeTabSel(int nIndex);
    //BOOL ReadXml(CString path, LPDERING_XML_DATA pData);
    //BOOL WriteXml(CString path, LPDERING_XML_DATA pData);
    void SetValue();
    void GetValue();
    void UpdateUI();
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
    afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
};
