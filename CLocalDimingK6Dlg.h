#pragma once

typedef struct {
    uint8_t temporal_filter_en;             // 范围: [0, 1]
    uint8_t inverse_mapping_function_en;    // 范围: [0, 1]
    uint8_t dark_zone_detect_en;            // 范围: [0, 1]
    uint8_t scene_change_detect_en;         // 范围: [0, 1]
    uint8_t dehalo_en;                      // 范围: [0, 1]
    uint8_t post_process_en;                // 范围: [0, 1]
    uint8_t backlight_boost_en;             // 范围: [0, 1]
    uint8_t sync_bl_pxl_comp_en;            // 范围: [0, 1]

    uint8_t iir_strg_des;                   // 范围: [0, 255]
    uint8_t iir_strg_asc;                   // 范围: [0, 255]
    uint32_t iir_thr_des;                   // 范围: [0, 65535] (超出uint8范围，使用uint32_t)
    uint32_t iir_thr_asc;                   // 范围: [0, 65535] (超出uint8范围，使用uint32_t)
    uint32_t iir_limit_des;                 // 范围: [0, 65535] (超出uint8范围，使用uint32_t)
    uint32_t iir_limit_asc;                 // 范围: [0, 65535] (超出uint8范围，使用uint32_t)

    uint8_t zwv_weight;                     // 范围: [0, 255]
    uint8_t mid_pixel_percent;              // 范围: [0, 255]
    uint8_t top_pixel_percent;              // 范围: [0, 255]
    uint8_t black_bar_top_range;            // 范围: [0, 255]
    uint8_t black_bar_bot_range;            // 范围: [0, 255]
    uint8_t pure_color_cnt_thr_ratio;       // 范围: [0, 255]

    uint8_t dark_bin_thrs;                  // 范围: [0, 15]
    uint8_t dark_req_level_thrs;            // 范围: [0, 15]

    uint8_t imf_chip_ratio;                 // 范围: [0, 255]
    uint8_t imf_dark_weight;                // 范围: [0, 255]
    uint8_t imf_down_sample_mode;           // 范围: [0, 1]
    uint8_t imf_dark_mapping_mode;          // 范围: [0, 1]
    uint8_t imf_iir_strength;               // 范围: [0, 7]

    uint8_t global_gain_correction_en;      // 范围: [0, 1]
    uint8_t declination_mode;               // 范围: [0, 1]

    uint8_t sc_detect_bb_diff_shft;         // 范围: [0, 3]
    uint8_t sc_detect_sel;                  // 范围: [0, 3]

    uint8_t global_gain_local_luma_en;      // 范围: [0, 1]
    uint8_t global_pixel_comp_bypass;       // 范围: [0, 1]

    uint32_t sc_detect_frame_bl_diff_sum_thr; // 范围: [0, 1677215] (超出uint8范围，使用uint32_t)
    uint16_t sc_detect_bl_coring;           // 范围: [0, 65535] (超出uint8范围，使用uint32_t)

    uint8_t sc_detect_hist_thr;             // 范围: [0, 255]
    uint8_t sc_detect_frame_hist_diff_sum_thr; // 范围: [0, 255]

    uint8_t halo_port;                      // 范围: [0, 255]
    uint32_t max_brightness_ratio;          // 范围: [0, 65535] (超出uint8范围，使用uint32_t)

    uint8_t declination_depth_hor;          // 范围: [0, 255]
    uint8_t declination_depth_ver;          // 范围: [0, 255]

    uint8_t global_gain_clip_correct;       // 范围: [0, 31]

    uint8_t backlight_boost_strength;       // 范围: [0, 15]
    uint8_t backlight_boost_dark_lvl;       // 范围: [0, 15]

    uint8_t pxl_comp_gain_ctrl;             // 范围: [0, 255]
    uint8_t contrast_weight;                // 范围: [0, 255]

    uint8_t pxl_compen_bypass;              // 范围: [0, 63]
    uint8_t spi_intp_mode;                  // 范围: [0, 1]
    uint8_t spi_gain_ctrl;                  // 范围: [0, 255]
    uint16_t max_brightness_coring;
} local_diming_cfg_t;
#define ARRAY_SIZE 48

// 数据结构：3组，每组48个uint8_t元素
typedef struct {
    uint8_t wk[ARRAY_SIZE];  // 白平衡组
    uint8_t md[ARRAY_SIZE];  // 中间组
    uint8_t st[ARRAY_SIZE];  // 标准组
} ConfigData;
// CLocalDimingK6Dlg 对话框

class CLocalDimingK6Dlg : public CDialog
{
	DECLARE_DYNAMIC(CLocalDimingK6Dlg)

public:
	CLocalDimingK6Dlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CLocalDimingK6Dlg();
    void ParseParameters(uint8_t* xml_data, local_diming_cfg_t* pt_para);
    bool readXml(const char* filePath, ConfigData* outData);
    void configDataInit(ConfigData* data);
    void SetScrollRange();
    void UpdateValue();
	void GetUIData();
    CString GetXmlPath();
    bool ImportXml(int nSelection);
    bool ExportXml();
    ConfigData m_configXmlData;
    local_diming_cfg_t m_strDimingCfg;
    CComboBox m_comboBox;
// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_LOCAL_DIMING_K6 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
    afx_msg void OnBnClickedBtnGetValue();
    afx_msg void OnBnClickedBtnSetValue();
    afx_msg void OnBnClickedBtnLdExportvalue();
    afx_msg void OnBnClickedBtnLdImportvalue();
    afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
    virtual BOOL OnInitDialog();
    afx_msg void OnCbnSelchangeComboLdLevel();
};
