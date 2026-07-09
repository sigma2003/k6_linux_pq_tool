#pragma once
//#include "afxdialogex.h"
#define X_MAXVAL 255
#include "pugixml.hpp"
#include "pugiconfig.hpp"
struct gain_core {
	unsigned int gain;
	unsigned int core;
};

struct mapping_curve {
	unsigned int map_x[5];
	int map_k[4];
	unsigned int map_y[5];
	unsigned int map_min;
	unsigned int map_max;
};

struct cbcruv_para {
	unsigned int cb_stt_idx;
	unsigned int cb_end_idx;
	unsigned int cr_stt_idx;
	unsigned int cr_end_idx;
	unsigned int uv_bld_str;
	unsigned int uv_ls_en;
	unsigned int uv_lr_en;
};

typedef struct mnr_data_t {
	unsigned int mnr_en;
	unsigned int strength;
	unsigned int demo_en;
	unsigned int demo_mode;
	unsigned int demo_pos;
	unsigned int debug_mode_en;
	unsigned int debug_mode;
	unsigned int ls_str;
	unsigned int exmt_range;
	unsigned int det_range;
	unsigned int ls_grad_ratio;
	unsigned int flt_out_lmt;
	struct gain_core grad_s;
	struct gain_core grad_l;
	struct gain_core sg;
	struct mapping_curve sg2idx;
	struct gain_core lg;
	struct mapping_curve lg2idx;
	struct mapping_curve grad2wt;
	struct mapping_curve dir_str;
	unsigned int lr_en;
	unsigned int lr_dstb_thd0;
	unsigned int lr_dstb_thd1;
	unsigned int lr_dstb_thd2;
	unsigned int lr_grad_core;
	unsigned int lr_grad_thd0;
	unsigned int lr_grad_thd1;
	unsigned int lr_grad_thd2;
	unsigned int lr_sml_min0;
	unsigned int lr_sml_min1;
	unsigned int lr_sml_max0;
	unsigned int lr_grad_x_gain;
	unsigned int lr_grad_y_gain;
	unsigned int lr_map_lut[8];
	unsigned int winstr_map_lut[4][8];
	unsigned int detail_ptt_en;
	unsigned int detail_type;
	unsigned int hline_cnt;
	unsigned int hline_grad_thd;
	unsigned int hline_pxl_thd;
	unsigned int vline_cnt;
	unsigned int vline_cnt1;
	unsigned int vline_grad_min;
	unsigned int vline_grad_max;
	unsigned int vline_pxl_thd;
	unsigned int vline_hit_thd;
	unsigned int vline_pxl_low_thd;
	unsigned int vline_pxl_high_thd;
	unsigned int vline_cnt_thd;
	unsigned int uv_update_en;
	struct cbcruv_para para[4];
}MNR,*LP_MNR;
// CMnrDlg 对话框

class CMnrDlg : public CDialog
{
	DECLARE_DYNAMIC(CMnrDlg)

public:
	CMnrDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CMnrDlg();
	MNR m_structMNRXml[6];
	MNR m_structMNRCur;
	int m_nCurCurveIndex;
	int m_cbCurIndex;
	int m_nLutCtrId[8];
	int m_nWinStrLutCtrId[4][8];
	struct mapping_curve* m_pCurveParams = NULL;
	struct cbcruv_para* m_pCbCruvParams = NULL;
	void UpdateUI();
	void GetUIData();
	void SetValue();
	void GetValue();
	void InitCtrl();
	void InitGernal();
	void InitLR();
	void InitLut();
	void InitCbCruv();
	void InitVline();
	void InitWinStrLutCtrlIds();
	void DrawCurve();
	void ComputeSlope();
	bool ImportXml(const CString&  filepath);

	CString GetXmlPath();
	CPoint m_ptCurve[7];
	int m_nDm_str_weak[10];
	int m_nDm_str_strong[10];
	CRect m_rectCur;
	CPoint m_ptDropCur;
	BYTE m_nSetPtSel;
	BOOL m_bDropStart, m_bMovePt;
	pugi::xml_document m_importXmlDoc;
	BYTE m_byNRSrcIndex[MAP_SRC_NUM];
	void ComputeData();
	double TransferValue(BOOL bPointToValue, double value);
// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_MNR };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	int m_nCurveType;
	int m_nCbIndex;
	CComboBox m_cmbCurveType;
	CComboBox m_cmbCbCruvIndex;
	afx_msg void OnBnClickedBtnSetValue();
	afx_msg void OnBnClickedBtnGetValue();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual BOOL OnInitDialog();
	afx_msg void OnCbnSelchangeComboCbIndex();
	afx_msg void OnCbnSelchangeComboCurveType();
	afx_msg void OnPaint();

	CComboBox m_cmbMnrSRC_Index;
	afx_msg void OnCbnSelchangeComboNrSrcIndex();
	afx_msg void OnBnClickedBtnNrImportvalue();
	afx_msg void OnBnClickedBtnNrExportvalue();
};
