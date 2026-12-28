#pragma once

#define X_MAXVAL 255
#include "CDecontourXml.h"
typedef unsigned char      uint08_t;
typedef struct {//glod para
    uint08_t level_idx;
    uint08_t dbg;
    uint08_t en;
    uint08_t intp_diff_gain;
    uint08_t grid_diff_gain;
    uint08_t pixl_diff_gain;
    uint08_t ctr_diff_gain;
    uint08_t dta_diff_gain;
    uint08_t ctr_pxl_thr;
    uint08_t ctr_var_thr;
    uint08_t mix_th1;
    uint08_t mix_gain1;
    uint08_t mix_gain2;
    uint16_t luma_slope;
    uint16_t mix_slope;
    uint08_t luma_th1;
    uint08_t luma_gain1;
    uint08_t luma_gain2;
    uint08_t global_th1;
    uint08_t global_gain1;
    uint08_t global_gain2;
    uint16_t global_slope;
    uint16_t iter_slope;
    uint08_t iter_th1;
    uint08_t iter_gain1;
    uint08_t iter_gain2;
    uint08_t med_mix_th1;
    uint08_t med_mix_th2;
    uint08_t idiff_acc_gain;
    uint08_t gflat_cnt_gain;
    uint08_t med_iter;
    uint08_t coring_th1;
    uint08_t coring_gain1;
    uint08_t coring_gain2;
    uint08_t med_flat_th;
    uint08_t med_glow_th;
    uint08_t med_ghigh_th;
    uint08_t intp_cor_th;
    uint08_t mmdiff_cor_th;
    uint08_t coring_gain_mmdiff;
    uint08_t coring_gain_luma;
    uint16_t coring_slope;
    uint16_t grid_slope;
    uint08_t grid_th1;
    uint08_t grid_gain1;
    uint08_t grid_gain2;
    uint08_t sobel_th1;
    uint08_t sobel_th2;
    uint16_t scn_stb_th;
    uint08_t scn_cnt_mode;
    uint08_t edge_cnt_th1;
    uint08_t edge_cnt_th2;
    uint16_t glow_cnt_th;
    uint16_t grid_coring_slope;
    uint08_t grid_coring_th1;
    uint08_t grid_coring_gain1;
    uint08_t grid_coring_gain2;
    uint08_t cnt_flat_th;
    uint08_t map_flat_th;
    uint08_t avg_bi_diff_th;
    uint08_t bi_diff_ubnd;
    uint08_t bi_diff_adap_th1;
    uint08_t bi_diff_adap_gain1;
    uint08_t bi_diff_adap_gain2;
    uint16_t bi_diff_adap_slope;
    uint08_t bi_diff_map_gain1;
    uint08_t bi_diff_map_gain2;
    uint08_t bi_diff_mot_th1;
    uint08_t bi_diff_mot_gain1;
    uint08_t bi_diff_mot_gain2;
    uint16_t bi_diff_mot_slope;
    uint16_t coring_var_pen;
}DCTR_DATA, *LPDCTR_DATA;


typedef struct { 
    uint08_t th1;
    uint08_t gain1;
    uint08_t gain2;
    short slope;
    uint08_t th2;

}CUVRE_CONFIG;

class CDecontourDlg : public CDialog
{
	DECLARE_DYNAMIC(CDecontourDlg)

public:
	CDecontourDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CDecontourDlg();
    CDecontourXml mXmlHandler;
	LP_DEC_XML_DATA m_pXmlData;
    DCTR_DATA m_strDctr;
    CUVRE_CONFIG m_strCuvreConfig[9];



    void  ComputeData();
    void DrawCurve();
    int ComputeSlope();
    double TransferValue(BOOL bPointToValue, double value);
    CPoint m_ptCurve[4];
    CRect m_rectCur;
    CPoint m_ptDropCur;
    BYTE m_nSetPtSel;
    BOOL m_bDropStart, m_bMovePt;
// 对话框数据
//#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_DECONTOUR };
//#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	afx_msg void OnSetValue();
	afx_msg void OnGetValue();
	afx_msg void OnReadXml();
	afx_msg void OnWriteXml();
	afx_msg void OnApplyAll();
	afx_msg void OnApplyTo();
	afx_msg void OnApplyCurrent();
	afx_msg void OnSetIndex();
	afx_msg void OnResumeNradjust();
	afx_msg void OnBTNNRExportValue();
	afx_msg void OnBTNNRImportValue();
	DECLARE_MESSAGE_MAP()
public:
    CComboBox m_cmbCurveType;
private:

	void InitialValue();
	void GetValue();
	void SetValue();
	void SetDlgItem();
	void ApplyToIndex(int srcIdx, int typeIdx);
	CString GetXmlPath();

	BOOL ImportXml(int nSelection = 100);
	BOOL ExportXml();
    void UpdateDctrFromCurveConfig();
    void DctrToMode(MODE_DCTR* dst, const DCTR_DATA* src);
    void ModeToDctr(DCTR_DATA* dst, const MODE_DCTR* src);
    void UpdateCurveConfig();
    void UpdateUI();
    void GetUIData();
    void FillXmlCombo();
    void LoadTable();
    void SaveTable();


public:
	virtual BOOL OnInitDialog();

	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
    afx_msg void OnPaint();
    afx_msg void OnCbnSelchangeComboCurveType();
    CComboBox m_cmbSource;
    afx_msg void OnBnClickedCheckDctrEnable();
    afx_msg void OnBnClickedCheckDbg();
    CComboBox m_cmbTableIdx;
    int m_nTableIdx;
    int m_nLevelIdx;
    int m_nSourceIdx;
    afx_msg void OnCbnSelchangeComboNrSrcIndex();
    afx_msg void OnCbnSelchangeComboNrSrc();
    CComboBox m_cmbDpyDctrDbg;
    afx_msg void OnCbnSelchangeComboDpyDctrDbg();
    CComboBox m_cmbWeightLevel;
    afx_msg void OnCbnSelchangeComboWeight();
};
