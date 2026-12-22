#pragma once
#include "NoiseReductionNewSub2Dlg.h"

#define MOTION_BIN_NUM    16
#define MEAN_MT_BIN_NUM    16
#define LUMA_BIN_NUM    32
#define NOISE_BIN_NUM    16

typedef struct  {
    unsigned int noise_sum[6];
    unsigned int  noise_num[6];
    unsigned int  noise_point[6];
    unsigned int  luma_hist[LUMA_BIN_NUM];
    unsigned int  mean_MT_hist[MEAN_MT_BIN_NUM];
    unsigned int  raw_MT_hist[MEAN_MT_BIN_NUM];
    unsigned int  noise_hist[6][NOISE_BIN_NUM];
} nm_table;
// NoiseMeterDlg 对话框
typedef struct nm_para {
    int nm_direct;
    int enable;                 // 模块使能：0-关闭，1-开启
    int meat_mt_gain;           // 图像细节增益（肉眼看）
    int raw_mt_gain;            // 原始数据细节增益
    int noise_gain[6];          // 噪声增益，针对不同频段或等级，共6级
    int ctrl_mode;              // 控制模式：0-手动，1-自动
    int cur_flat_thd[6];        // 当前帧平坦区阈值，6级
    int ref_flat_thd[6];        // 参考帧平坦区阈值，6级
    int v_pxl_num_prop;         // 像素数量属性/垂直方向像素数量比例
    int v_cur_flat_thd[6];      // 垂直方向当前帧平坦区阈值，6级
    int v_ref_flat_thd[6];      // 垂直方向参考帧平坦区阈值，6级
    int v_less_const_core;      // 垂直方向弱约束核心参数
    int v_glb_mt_level;         // 垂直方向全局运动等级
    int v_noise_level;          // 垂直方向噪声等级
    int v_less_const_level;     // 垂直方向弱约束等级
    int v_conf;  
    nm_table nm_ref;
    int width;
    int height;// 垂直方向配置参数
} NM_CONFIG,*LPNM_CONFIG;
class NoiseMeterDlg : public CDialog
{
	DECLARE_DYNAMIC(NoiseMeterDlg)

public:
	NoiseMeterDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~NoiseMeterDlg();
    NM_CONFIG m_strNmConfig;
    NM_CONFIG m_strNmConfigXml[3][6];
    void UpdateUI();
    void  SetValue();
    void GetValue();
    void GetUIData();
    void SetXmlData();
    void setLevel(int idx);
    BYTE m_byNRSrcIndex[MAP_SRC_NUM];
    TNR_REG m_tnrRegTNR;
    TNR_REG m_tnrRegTNRZ;
    void RefreshTNRCurveData();
    void CalcTNRCurvePoints(const TNR_PARA &para, int *thrArr, int *facArr);
    void DrawTNRCurve(UINT nCtrlID, const int *thrArr, const int *facArr, COLORREF penColor);
    double TransferValue(BOOL bPointToValue, double value);
// 对话框数据
	//#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_NR_NEW_SUB4 };
//#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedCheck1();
    afx_msg void OnBnClickedCheckStopNmCalc();
    void InitNmConfig();
    virtual BOOL OnInitDialog();
    afx_msg void OnPaint();
    afx_msg void OnDeltaposSpinFunc(NMHDR* pNMHDR, LRESULT* pResult);
    /*afx_msg void OnDeltaposSpinCtrlMode(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinMeanMtGain(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinRawMtGain(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinGain0(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinGain1(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinGain2(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinGain3(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinGain4(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinGain5(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinNmCurThd0(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinNmCurThd1(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinNmCurThd2(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinNmCurThd3(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinNmCurThd4(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinNmCurThd5(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinNmRefThd0(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinNmRefThd1(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinNmRefThd2(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinNmRefThd3(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinNmRefThd4(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinNmRefThd5(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinCurThd0(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinCurThd1(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinCurThd2(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinCurThd3(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinCurThd4(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinCurThd5(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinRefThd0(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinRefThd1(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinRefThd2(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinRefThd3(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinRefThd4(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinRefThd5(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinLessCore(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinAlphaInit(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinZAlphaInit(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinSlpS(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinCSlpS(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinZSlpS(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaposSpinZCSlpS(NMHDR* pNMHDR, LRESULT* pResult);*/
    CComboBox m_ctrlCombox;
    afx_msg void OnCbnSelchangeComboLevelBox();

};
