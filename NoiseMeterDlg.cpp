// NoiseMeterDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "NoiseMeterDlg.h"
#include "NoiseReductionDlg.h"

// NoiseMeterDlg 对话框

IMPLEMENT_DYNAMIC(NoiseMeterDlg, CDialog)
NoiseMeterDlg* g_pNoiseMeterDlg;
extern CNoiseReductionDlg* g_pNoiseReduction; //NR_TAB_SEL_NR
extern CFrmConnect* g_CFrmConnect;
NoiseMeterDlg::NoiseMeterDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(NoiseMeterDlg::IDD, pParent)
{
    g_pNoiseMeterDlg = this;
    memset(&m_strNmConfigXml, 0, sizeof(NM_CONFIG)*3*6);
    InitNmConfig();
}
void NoiseMeterDlg::InitNmConfig()
{
    // 1. 基础使能与控制
    m_strNmConfig.enable = 1;           // nm_en
    m_strNmConfig.ctrl_mode = 1;        // nm_ctrl_mode

    // 2. 增益参数
    m_strNmConfig.meat_mt_gain = 16;    // nm_meat_mt_gain
    m_strNmConfig.raw_mt_gain = 16;     // nm_raw_mt_gain

    // 3. 噪声增益数组 (nm_noise_gain_0 ~ nm_noise_gain_5)
    m_strNmConfig.noise_gain[0] = 16;
    m_strNmConfig.noise_gain[1] = 16;
    m_strNmConfig.noise_gain[2] = 16;
    m_strNmConfig.noise_gain[3] = 16;
    m_strNmConfig.noise_gain[4] = 16;
    m_strNmConfig.noise_gain[5] = 16;

    // 4. 当前帧平坦区阈值 (nm_cur_flat_thd0 ~ nm_cur_flat_thd5)
    m_strNmConfig.cur_flat_thd[0] = 9;
    m_strNmConfig.cur_flat_thd[1] = 12;
    m_strNmConfig.cur_flat_thd[2] = 15;
    m_strNmConfig.cur_flat_thd[3] = 21;
    m_strNmConfig.cur_flat_thd[4] = 28;
    m_strNmConfig.cur_flat_thd[5] = 36;

    // 5. 参考帧平坦区阈值 (nm_ref_flat_thd0 ~ nm_ref_flat_thd5)
    m_strNmConfig.ref_flat_thd[0] = 9;
    m_strNmConfig.ref_flat_thd[1] = 12;
    m_strNmConfig.ref_flat_thd[2] = 15;
    m_strNmConfig.ref_flat_thd[3] = 21;
    m_strNmConfig.ref_flat_thd[4] = 28;
    m_strNmConfig.ref_flat_thd[5] = 36;

    // 6. 垂直方向/虚拟寄存器参数
    m_strNmConfig.v_pxl_num_prop = 15;          // v_nm_pxl_num_prop

    // v_nm_cur_flat_thd0 ~ v_nm_cur_flat_thd5 -> v_cur_flat_thd[]
    m_strNmConfig.v_cur_flat_thd[0] = 9;
    m_strNmConfig.v_cur_flat_thd[1] = 12;
    m_strNmConfig.v_cur_flat_thd[2] = 15;
    m_strNmConfig.v_cur_flat_thd[3] = 21;
    m_strNmConfig.v_cur_flat_thd[4] = 28;
    m_strNmConfig.v_cur_flat_thd[5] = 36;

    // v_nm_ref_flat_thd0 ~ v_nm_ref_flat_thd5 -> v_ref_flat_thd[]
    m_strNmConfig.v_ref_flat_thd[0] = 9;
    m_strNmConfig.v_ref_flat_thd[1] = 12;
    m_strNmConfig.v_ref_flat_thd[2] = 15;
    m_strNmConfig.v_ref_flat_thd[3] = 21;
    m_strNmConfig.v_ref_flat_thd[4] = 28;
    m_strNmConfig.v_ref_flat_thd[5] = 36;

    m_strNmConfig.v_less_const_core = 55;       // v_nm_less_contst_core

   
}
NoiseMeterDlg::~NoiseMeterDlg()
{
}
void NoiseMeterDlg::GetUIData()
{
    // 1. 基础控制参数
    // 注意：UpdateUI 中 IDC_EDIT_MEAN_MT_GAIN 被错误地赋值为 ctrl_mode，这里假设它实际对应 meat_mt_gain
    // 如果 IDC_EDIT_NM_CTRL_MODE 是 ComboBox，请使用 GetCurSel()，如果是 Edit 则使用 GetDlgItemInt
    m_strNmConfig.ctrl_mode = GetDlgItemInt(IDC_EDIT_NM_CTRL_MODE);
    m_strNmConfig.meat_mt_gain = GetDlgItemInt(IDC_EDIT_MEAN_MT_GAIN);
    m_strNmConfig.raw_mt_gain = GetDlgItemInt(IDC_EDIT_RAW_MT_GAIN);
    // raw_mt_gain 在 UpdateUI 中未出现，如果界面上有对应的 Edit 控件（例如 IDC_EDIT_RAW_MT_GAIN），请取消注释并修改 ID
    // m_strNmConfig.raw_mt_gain = GetDlgItemInt(IDC_EDIT_RAW_MT_GAIN);

    // 2. 噪声增益数组 noise_gain[6]
    m_strNmConfig.noise_gain[0] = GetDlgItemInt(IDC_EDIT_GAIN0);
    m_strNmConfig.noise_gain[1] = GetDlgItemInt(IDC_EDIT_GAIN1);
    m_strNmConfig.noise_gain[2] = GetDlgItemInt(IDC_EDIT_GAIN2);
    m_strNmConfig.noise_gain[3] = GetDlgItemInt(IDC_EDIT_GAIN3);
    m_strNmConfig.noise_gain[4] = GetDlgItemInt(IDC_EDIT_GAIN4);
    m_strNmConfig.noise_gain[5] = GetDlgItemInt(IDC_EDIT_GAIN5);

    // 3. 当前帧平坦区阈值 cur_flat_thd[6]
    m_strNmConfig.cur_flat_thd[0] = GetDlgItemInt(IDC_EDIT_NM_CUR_FLAG_THD0);
    m_strNmConfig.cur_flat_thd[1] = GetDlgItemInt(IDC_EDIT_NM_CUR_FLAG_THD1);
    m_strNmConfig.cur_flat_thd[2] = GetDlgItemInt(IDC_EDIT_NM_CUR_FLAG_THD2);
    m_strNmConfig.cur_flat_thd[3] = GetDlgItemInt(IDC_EDIT_NM_CUR_FLAG_THD3);
    m_strNmConfig.cur_flat_thd[4] = GetDlgItemInt(IDC_EDIT_NM_CUR_FLAG_THD4);
    m_strNmConfig.cur_flat_thd[5] = GetDlgItemInt(IDC_EDIT_NM_CUR_FLAG_THD5);

    // 4. 参考帧平坦区阈值 ref_flat_thd[6]
    m_strNmConfig.ref_flat_thd[0] = GetDlgItemInt(IDC_EDIT_NM_REF_FLAG_THD0);
    m_strNmConfig.ref_flat_thd[1] = GetDlgItemInt(IDC_EDIT_NM_REF_FLAG_THD1);
    m_strNmConfig.ref_flat_thd[2] = GetDlgItemInt(IDC_EDIT_NM_REF_FLAG_THD2);
    m_strNmConfig.ref_flat_thd[3] = GetDlgItemInt(IDC_EDIT_NM_REF_FLAG_THD3);
    m_strNmConfig.ref_flat_thd[4] = GetDlgItemInt(IDC_EDIT_NM_REF_FLAG_THD4);
    m_strNmConfig.ref_flat_thd[5] = GetDlgItemInt(IDC_EDIT_NM_REF_FLAG_THD5);

    // 5. 垂直方向/虚拟寄存器参数

    // v_cur_flat_thd[6]
    m_strNmConfig.v_cur_flat_thd[0] = GetDlgItemInt(IDC_EDIT_CUR_THD0);
    m_strNmConfig.v_cur_flat_thd[1] = GetDlgItemInt(IDC_EDIT_CUR_THD1);
    m_strNmConfig.v_cur_flat_thd[2] = GetDlgItemInt(IDC_EDIT_CUR_THD2);
    m_strNmConfig.v_cur_flat_thd[3] = GetDlgItemInt(IDC_EDIT_CUR_THD3);
    m_strNmConfig.v_cur_flat_thd[4] = GetDlgItemInt(IDC_EDIT_CUR_THD4);
    m_strNmConfig.v_cur_flat_thd[5] = GetDlgItemInt(IDC_EDIT_CUR_THD5);

    // v_ref_flat_thd[6]
    m_strNmConfig.v_ref_flat_thd[0] = GetDlgItemInt(IDC_EDIT_REF_TH0);
    m_strNmConfig.v_ref_flat_thd[1] = GetDlgItemInt(IDC_EDIT_REF_TH1);
    m_strNmConfig.v_ref_flat_thd[2] = GetDlgItemInt(IDC_EDIT_REF_TH2);
    m_strNmConfig.v_ref_flat_thd[3] = GetDlgItemInt(IDC_EDIT_REF_TH3);
    m_strNmConfig.v_ref_flat_thd[4] = GetDlgItemInt(IDC_EDIT_REF_TH4);
    m_strNmConfig.v_ref_flat_thd[5] = GetDlgItemInt(IDC_EDIT_REF_TH5);

    // 其他未在 UpdateUI 中显示但结构体中存在的字段，如果界面上有对应控件，请在此添加
    // 例如:
    m_strNmConfig.enable = ((CButton*)GetDlgItem(IDC_CHECK_NM_EN))->GetCheck();
    m_strNmConfig.nm_direct = (((CButton*)GetDlgItem(IDC_CHECK_STOP_NM_CALC))->GetCheck() == BST_CHECKED) ? 1 : 0;
     //m_strNmConfig.v_pxl_num_prop = GetDlgItemInt(IDC_EDIT_V_PXL_NUM_PROP);
     m_strNmConfig.v_less_const_core = GetDlgItemInt(IDC_EDIT_LESS_CORE);
     int tableIdx = g_pNoiseReduction->m_nNRMapIdxSel;
     int modeIdx = m_ctrlCombox.GetCurSel();
     memcpy(&m_strNmConfigXml[modeIdx][tableIdx], &m_strNmConfig, sizeof(NM_CONFIG));
}
void NoiseMeterDlg::UpdateUI()
{
    ((CButton*)GetDlgItem(IDC_CHECK_NM_EN))->SetCheck(m_strNmConfig.enable);
    ((CButton*)GetDlgItem(IDC_CHECK_STOP_NM_CALC))->SetCheck(m_strNmConfig.nm_direct);
    SetDlgItemInt(IDC_EDIT_NM_CTRL_MODE, m_strNmConfig.ctrl_mode);
    SetDlgItemInt(IDC_EDIT_MEAN_MT_GAIN, m_strNmConfig.meat_mt_gain);
    SetDlgItemInt(IDC_EDIT_RAW_MT_GAIN, m_strNmConfig.raw_mt_gain);
    SetDlgItemInt(IDC_EDIT_LESS_CORE, m_strNmConfig.v_less_const_core);
    SetDlgItemInt(IDC_EDIT_GAIN0, m_strNmConfig.noise_gain[0]);
    SetDlgItemInt(IDC_EDIT_GAIN1, m_strNmConfig.noise_gain[1]);
    SetDlgItemInt(IDC_EDIT_GAIN2, m_strNmConfig.noise_gain[2]);
    SetDlgItemInt(IDC_EDIT_GAIN3, m_strNmConfig.noise_gain[3]);
    SetDlgItemInt(IDC_EDIT_GAIN4, m_strNmConfig.noise_gain[4]);
    SetDlgItemInt(IDC_EDIT_GAIN5, m_strNmConfig.noise_gain[5]);
    SetDlgItemInt(IDC_EDIT_NM_CUR_FLAG_THD0, m_strNmConfig.cur_flat_thd[0]);
    SetDlgItemInt(IDC_EDIT_NM_CUR_FLAG_THD1, m_strNmConfig.cur_flat_thd[1]);
    SetDlgItemInt(IDC_EDIT_NM_CUR_FLAG_THD2, m_strNmConfig.cur_flat_thd[2]);
    SetDlgItemInt(IDC_EDIT_NM_CUR_FLAG_THD3, m_strNmConfig.cur_flat_thd[3]);
    SetDlgItemInt(IDC_EDIT_NM_CUR_FLAG_THD4, m_strNmConfig.cur_flat_thd[4]);
    SetDlgItemInt(IDC_EDIT_NM_CUR_FLAG_THD5, m_strNmConfig.cur_flat_thd[5]);

    SetDlgItemInt(IDC_EDIT_NM_REF_FLAG_THD0, m_strNmConfig.ref_flat_thd[0]);
    SetDlgItemInt(IDC_EDIT_NM_REF_FLAG_THD1, m_strNmConfig.ref_flat_thd[1]);
    SetDlgItemInt(IDC_EDIT_NM_REF_FLAG_THD2, m_strNmConfig.ref_flat_thd[2]);
    SetDlgItemInt(IDC_EDIT_NM_REF_FLAG_THD3, m_strNmConfig.ref_flat_thd[3]);
    SetDlgItemInt(IDC_EDIT_NM_REF_FLAG_THD4, m_strNmConfig.ref_flat_thd[4]);
    SetDlgItemInt(IDC_EDIT_NM_REF_FLAG_THD5, m_strNmConfig.ref_flat_thd[5]);

    SetDlgItemInt(IDC_EDIT_CUR_THD0, m_strNmConfig.v_cur_flat_thd[0]);
    SetDlgItemInt(IDC_EDIT_CUR_THD1, m_strNmConfig.v_cur_flat_thd[1]);
    SetDlgItemInt(IDC_EDIT_CUR_THD2, m_strNmConfig.v_cur_flat_thd[2]);
    SetDlgItemInt(IDC_EDIT_CUR_THD3, m_strNmConfig.v_cur_flat_thd[3]);
    SetDlgItemInt(IDC_EDIT_CUR_THD4, m_strNmConfig.v_cur_flat_thd[4]);
    SetDlgItemInt(IDC_EDIT_CUR_THD5, m_strNmConfig.v_cur_flat_thd[5]);

    
    SetDlgItemInt(IDC_EDIT_REF_TH0, m_strNmConfig.v_ref_flat_thd[0]);
    SetDlgItemInt(IDC_EDIT_REF_TH1, m_strNmConfig.v_ref_flat_thd[1]);
    SetDlgItemInt(IDC_EDIT_REF_TH2, m_strNmConfig.v_ref_flat_thd[2]);
    SetDlgItemInt(IDC_EDIT_REF_TH3, m_strNmConfig.v_ref_flat_thd[3]);
    SetDlgItemInt(IDC_EDIT_REF_TH4, m_strNmConfig.v_ref_flat_thd[4]);
    SetDlgItemInt(IDC_EDIT_REF_TH5, m_strNmConfig.v_ref_flat_thd[5]);
    /*
    SetDlgItemInt(IDC_EDIT_ALPHA_INIT, m_strNmConfig.[0]);
    SetDlgItemInt(IDC_EDIT_Z_ALPHA_INIT, m_strNmConfig.v_ref_flat_thd[1]);
    SetDlgItemInt(IDC_EDIT_SLP_S, m_strNmConfig.v_ref_flat_thd[2]);
    SetDlgItemInt(IDC_EDIT_Z_SLP_S, m_strNmConfig.v_ref_flat_thd[3]);
    SetDlgItemInt(IDC_EDIT_Z_C_SLP_S, m_strNmConfig.v_ref_flat_thd[4]);
    SetDlgItemInt(IDC_EDIT_C_SLP_S, m_strNmConfig.slp);*/
}
void NoiseMeterDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_COMBO_LEVEL_BOX, m_ctrlCombox);

}


BEGIN_MESSAGE_MAP(NoiseMeterDlg, CDialog)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_CHECK_NM_EN, &NoiseMeterDlg::OnBnClickedCheck1)
    ON_BN_CLICKED(IDC_CHECK_STOP_NM_CALC, &NoiseMeterDlg::OnBnClickedCheckStopNmCalc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CTRL_MODE, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MEAN_MT_GAIN, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_RAW_MT_GAIN, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_GAIN0, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_GAIN1, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_GAIN2, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_GAIN3, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_GAIN4, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_GAIN5, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_NM_CUR_THD0, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_NM_CUR_THD1, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_NM_CUR_THD2, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_NM_CUR_THD3, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_NM_CUR_THD4, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_NM_CUR_THD5, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_NM_REF_THD0, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_NM_REF_THD1, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_NM_REF_THD2, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_NM_REF_THD3, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_NM_REF_THD4, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_NM_REF_THD5, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CUR_THD0, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CUR_THD1, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CUR_THD2, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CUR_THD3, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CUR_THD4, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CUR_THD5, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_REF_THD0, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_REF_THD1, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_REF_THD2, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_REF_THD3, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_REF_THD4, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_REF_THD5, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LESS_CORE, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_ALPHA_INIT, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_Z_ALPHA_INIT, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SLP_S, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_C_SLP_S, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_Z_SLP_S, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_Z_C_SLP_S, &NoiseMeterDlg::OnDeltaposSpinFunc)
    ON_CBN_SELCHANGE(IDC_COMBO_LEVEL_BOX, &NoiseMeterDlg::OnCbnSelchangeComboLevelBox)
END_MESSAGE_MAP()


// NoiseMeterDlg 消息处理程序


void NoiseMeterDlg::OnBnClickedCheck1()
{
    m_strNmConfig.enable = IsDlgButtonChecked(IDC_CHECK_NM_EN);
    int tableIdx = g_pNoiseReduction->m_nNRMapIdxSel;
    int modeIdx = m_ctrlCombox.GetCurSel();
    memcpy(&m_strNmConfigXml[modeIdx][tableIdx] ,&m_strNmConfig, sizeof(NM_CONFIG));
}

void NoiseMeterDlg::OnBnClickedCheckStopNmCalc()
{
    m_strNmConfig.nm_direct = IsDlgButtonChecked(IDC_CHECK_STOP_NM_CALC) ? 1 : 0;
    int tableIdx = g_pNoiseReduction->m_nNRMapIdxSel;
    int modeIdx = m_ctrlCombox.GetCurSel();
    if (modeIdx >= 0)
        memcpy(&m_strNmConfigXml[modeIdx][tableIdx], &m_strNmConfig, sizeof(NM_CONFIG));
}

void NoiseMeterDlg::GetValue()
{
    if (!g_CFrmConnect->m_bTvConnect)
    {
        AfxMessageBox("Please connect TV first.");
        return;
    }
    BOOL bRet = g_CFrmConnect->ReadTuningModule(E_NOISE_METER, BSL_CMD_READ_TUNING_MODULE, &m_strNmConfig, sizeof(NM_CONFIG));
    if (bRet != sizeof(NM_CONFIG)) {
        AfxMessageBox("Read Noise Meter parameter Failed!");
    }
    else {
        AfxMessageBox("Read Noise Meter Successed!");
        int tableIdx = g_pNoiseReduction->m_nNRMapIdxSel;
        int modeIdx = m_ctrlCombox.GetCurSel();
        if (modeIdx >= 0)
            memcpy(&m_strNmConfigXml[modeIdx][tableIdx], &m_strNmConfig, sizeof(NM_CONFIG));
    }
    UpdateUI();
    RefreshTNRCurveData();
}
void NoiseMeterDlg::SetValue()
{
    GetUIData();
    int size = sizeof(NM_CONFIG);

    BOOL bRet = g_CFrmConnect->WriteTuningModule(E_NOISE_METER, BSL_CMD_WRITE_TUNING_MODULE, &m_strNmConfig, sizeof(NM_CONFIG));
    if (!bRet)
    {
        AfxMessageBox("Write Noise Meter parameter Failed!");
    }
    else
    {
        AfxMessageBox("Write Noise Meter Successed!");
    }
}

BOOL NoiseMeterDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    // TODO:  在此添加额外的初始化
    m_ctrlCombox.AddString("weak");
    m_ctrlCombox.AddString("medium");
    m_ctrlCombox.AddString("strong");
    UpdateUI();
    RefreshTNRCurveData();
    return TRUE;  // return TRUE unless you set the focus to a control
    // 异常: OCX 属性页应返回 FALSE
}
void NoiseMeterDlg::SetXmlData() {
    int tableIdx = g_pNoiseReduction->m_nNRMapIdxSel;
    int modeIdx = m_ctrlCombox.GetCurSel();
    memcpy(&m_strNmConfig, &m_strNmConfigXml[modeIdx][tableIdx],sizeof(NM_CONFIG));
    UpdateUI();
}
void NoiseMeterDlg::OnDeltaposSpinFunc(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

    // pNMUpDown->iDelta: 负数表示向下点击（减少），正数表示向上点击（增加）
    // 通常 Spin 控件步长为 1，所以 delta 通常为 -1 或 1

    int nDelta = pNMUpDown->iDelta;
    int nCurVal = 0;
    int nNewVal = 0;
    UINT nEditID = 0; // 对应的 Edit 控件 ID

    // 获取触发事件的 Spin 控件 ID
    UINT nSpinID = pNMUpDown->hdr.idFrom;

    switch (nSpinID)
    {
    case IDC_SPIN_CTRL_MODE:
        nEditID = IDC_EDIT_NM_CTRL_MODE;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        // 可选：添加范围限制，例如 0-3
        // if (nNewVal < 0) nNewVal = 0; if (nNewVal > 3) nNewVal = 3;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.ctrl_mode = nNewVal;
        break;

    case IDC_SPIN_MEAN_MT_GAIN: // 注意：UpdateUI 中此 Edit 对应 meat_mt_gain
        nEditID = IDC_EDIT_MEAN_MT_GAIN;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        if (nNewVal < 0) nNewVal = 0; // 示例：最小值限制
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.meat_mt_gain = nNewVal;
        break;

    case IDC_SPIN_RAW_MT_GAIN:
        // 假设有一个 IDC_EDIT_RAW_MT_GAIN，如果没有请在资源中添加或复用其他逻辑
        // 此处假设存在该 Edit 控件
        nEditID = IDC_EDIT_RAW_MT_GAIN;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        if (nNewVal < 0) nNewVal = 0;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.raw_mt_gain = nNewVal;
        break;

        // --- Noise Gain Array [0-5] ---
    case IDC_SPIN_GAIN0:
        nEditID = IDC_EDIT_GAIN0;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.noise_gain[0] = nNewVal;
        break;
    case IDC_SPIN_GAIN1:
        nEditID = IDC_EDIT_GAIN1;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.noise_gain[1] = nNewVal;
        break;
    case IDC_SPIN_GAIN2:
        nEditID = IDC_EDIT_GAIN2;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.noise_gain[2] = nNewVal;
        break;
    case IDC_SPIN_GAIN3:
        nEditID = IDC_EDIT_GAIN3;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.noise_gain[3] = nNewVal;
        break;
    case IDC_SPIN_GAIN4:
        nEditID = IDC_EDIT_GAIN4;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.noise_gain[4] = nNewVal;
        break;
    case IDC_SPIN_GAIN5:
        nEditID = IDC_EDIT_GAIN5;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.noise_gain[5] = nNewVal;
        break;

        // --- Cur Flat Thd Array [0-5] ---
    case IDC_SPIN_NM_CUR_THD0:
        nEditID = IDC_EDIT_NM_CUR_FLAG_THD0;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.cur_flat_thd[0] = nNewVal;
        break;
    case IDC_SPIN_NM_CUR_THD1:
        nEditID = IDC_EDIT_NM_CUR_FLAG_THD1;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.cur_flat_thd[1] = nNewVal;
        break;
    case IDC_SPIN_NM_CUR_THD2:
        nEditID = IDC_EDIT_NM_CUR_FLAG_THD2;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.cur_flat_thd[2] = nNewVal;
        break;
    case IDC_SPIN_NM_CUR_THD3:
        nEditID = IDC_EDIT_NM_CUR_FLAG_THD3;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.cur_flat_thd[3] = nNewVal;
        break;
    case IDC_SPIN_NM_CUR_THD4:
        nEditID = IDC_EDIT_NM_CUR_FLAG_THD4;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.cur_flat_thd[4] = nNewVal;
        break;
    case IDC_SPIN_NM_CUR_THD5:
        nEditID = IDC_EDIT_NM_CUR_FLAG_THD5;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.cur_flat_thd[5] = nNewVal;
        break;

        // --- Ref Flat Thd Array [0-5] ---
    case IDC_SPIN_NM_REF_THD0:
        nEditID = IDC_EDIT_NM_REF_FLAG_THD0;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.ref_flat_thd[0] = nNewVal;
        break;
    case IDC_SPIN_NM_REF_THD1:
        nEditID = IDC_EDIT_NM_REF_FLAG_THD1;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.ref_flat_thd[1] = nNewVal;
        break;
    case IDC_SPIN_NM_REF_THD2:
        nEditID = IDC_EDIT_NM_REF_FLAG_THD2;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.ref_flat_thd[2] = nNewVal;
        break;
    case IDC_SPIN_NM_REF_THD3:
        nEditID = IDC_EDIT_NM_REF_FLAG_THD3;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.ref_flat_thd[3] = nNewVal;
        break;
    case IDC_SPIN_NM_REF_THD4:
        nEditID = IDC_EDIT_NM_REF_FLAG_THD4;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.ref_flat_thd[4] = nNewVal;
        break;
    case IDC_SPIN_NM_REF_THD5:
        nEditID = IDC_EDIT_NM_REF_FLAG_THD5;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.ref_flat_thd[5] = nNewVal;
        break;

        // --- V Cur Thd Array [0-5] ---
    case IDC_SPIN_CUR_THD0:
        nEditID = IDC_EDIT_CUR_THD0;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.v_cur_flat_thd[0] = nNewVal;
        break;
    case IDC_SPIN_CUR_THD1:
        nEditID = IDC_EDIT_CUR_THD1;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.v_cur_flat_thd[1] = nNewVal;
        break;
    case IDC_SPIN_CUR_THD2:
        nEditID = IDC_EDIT_CUR_THD2;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.v_cur_flat_thd[2] = nNewVal;
        break;
    case IDC_SPIN_CUR_THD3:
        nEditID = IDC_EDIT_CUR_THD3;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.v_cur_flat_thd[3] = nNewVal;
        break;
    case IDC_SPIN_CUR_THD4:
        nEditID = IDC_EDIT_CUR_THD4;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.v_cur_flat_thd[4] = nNewVal;
        break;
    case IDC_SPIN_CUR_THD5:
        nEditID = IDC_EDIT_CUR_THD5;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.v_cur_flat_thd[5] = nNewVal;
        break;

        // --- V Ref Thd Array [0-5] ---
    case IDC_SPIN_REF_THD0:
        nEditID = IDC_EDIT_REF_TH0;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.v_ref_flat_thd[0] = nNewVal;
        break;
    case IDC_SPIN_REF_THD1:
        nEditID = IDC_EDIT_REF_TH1;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.v_ref_flat_thd[1] = nNewVal;
        break;
    case IDC_SPIN_REF_THD2:
        nEditID = IDC_EDIT_REF_TH2;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.v_ref_flat_thd[2] = nNewVal;
        break;
    case IDC_SPIN_REF_THD3:
        nEditID = IDC_EDIT_REF_TH3;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.v_ref_flat_thd[3] = nNewVal;
        break;
    case IDC_SPIN_REF_THD4:
        nEditID = IDC_EDIT_REF_TH4;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.v_ref_flat_thd[4] = nNewVal;
        break;
    case IDC_SPIN_REF_THD5:
        nEditID = IDC_EDIT_REF_TH5;
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.v_ref_flat_thd[5] = nNewVal;
        break;

         // --- Other Params ---
    case IDC_SPIN_LESS_CORE:
        nEditID = IDC_EDIT_LESS_CORE; // 假设 Edit ID
        nCurVal = GetDlgItemInt(nEditID);
        nNewVal = nCurVal + nDelta;
        SetDlgItemInt(nEditID, nNewVal);
        m_strNmConfig.v_less_const_core = nNewVal;
        break;

        // 以下参数在 NM_CONFIG 结构体中未定义，如果结构体中有对应字段请取消注释并修改
     /*
        case IDC_SPIN_ALPHA_INIT:
            // m_strNmConfig.alpha_init += nDelta;
            break;
        case IDC_SPIN_Z_ALPHA_INIT:
            // m_strNmConfig.z_alpha_init += nDelta;
            break;
        case IDC_SPIN_SLP_S:
            // m_strNmConfig.slp_s += nDelta;
            break;
        case IDC_SPIN_C_SLP_S:
            // m_strNmConfig.c_slp_s += nDelta;
            break;
        case IDC_SPIN_Z_SLP_S:
            // m_strNmConfig.z_slp_s += nDelta;
            break;
        case IDC_SPIN_Z_C_SLP_S:
            // m_strNmConfig.z_c_slp_s += nDelta;
            break;
        */

    default:
        break;
    }
    int tableIdx = g_pNoiseReduction->m_nNRMapIdxSel;
    int modeIdx = m_ctrlCombox.GetCurSel();
    //memcpy(&m_strNmConfig, &m_strNmConfigXml[modeIdx][tableIdx], sizeof(NM_CONFIG));
    memcpy(&m_strNmConfigXml[modeIdx][tableIdx], &m_strNmConfig, sizeof(NM_CONFIG));
    *pResult = 0;
}
/*
void NoiseMeterDlg::OnDeltaposSpinCtrlMode(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinMeanMtGain(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinRawMtGain(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinGain0(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinGain1(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinGain2(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinGain3(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinGain4(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinGain5(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinNmCurThd0(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinNmCurThd1(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinNmCurThd2(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinNmCurThd3(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinNmCurThd4(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinNmCurThd5(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinNmRefThd0(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinNmRefThd1(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinNmRefThd2(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinNmRefThd3(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinNmRefThd4(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinNmRefThd5(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinCurThd0(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinCurThd1(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinCurThd2(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinCurThd3(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinCurThd4(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinCurThd5(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinRefThd0(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinRefThd1(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinRefThd2(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinRefThd3(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}





void NoiseMeterDlg::OnDeltaposSpinRefThd5(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinLessCore(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinAlphaInit(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinZAlphaInit(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinSlpS(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinCSlpS(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinZSlpS(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}


void NoiseMeterDlg::OnDeltaposSpinZCSlpS(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}
*/
void NoiseMeterDlg::setLevel(int idx) {
    if (idx > 2) {
        return;
    }
    int tableIdx = g_pNoiseReduction->m_nNRMapIdxSel;
    m_ctrlCombox.SetCurSel(idx);
    int modeIdx = m_ctrlCombox.GetCurSel();
    memcpy(&m_strNmConfig, &m_strNmConfigXml[modeIdx][tableIdx], sizeof(NM_CONFIG));
    UpdateUI();
}

void NoiseMeterDlg::OnCbnSelchangeComboLevelBox()
{
    int tableIdx = g_pNoiseReduction->m_nNRMapIdxSel;
    int modeIdx = m_ctrlCombox.GetCurSel();
    memcpy(&m_strNmConfig, &m_strNmConfigXml[modeIdx][tableIdx], sizeof(NM_CONFIG));
    UpdateUI();
}
void NoiseMeterDlg::RefreshTNRCurveData()
{
    if (!g_CFrmConnect->m_bTvConnect)
        return;

    g_CFrmConnect->ReadTuningModule(E_TNR,  BSL_CMD_READ_TUNING_MODULE, &m_tnrRegTNR,  sizeof(TNR_REG));
    g_CFrmConnect->ReadTuningModule(E_TNRZ, BSL_CMD_READ_TUNING_MODULE, &m_tnrRegTNRZ, sizeof(TNR_REG));

    Invalidate();
}

void NoiseMeterDlg::CalcTNRCurvePoints(const TNR_PARA &para, int *thrArr, int *facArr)
{
    const int div = 32;

    thrArr[0] = para.th_0;
    thrArr[1] = para.th_1;
    thrArr[2] = para.th_2;
    thrArr[3] = para.th_3;
    thrArr[4] = para.th_4;
    thrArr[5] = TNR_THR_MAXVAL;

    facArr[0] = para.fac_0;
    facArr[1] = para.fac_1;
    facArr[2] = para.fac_2;
    facArr[3] = para.fac_3;
    facArr[4] = para.fac_4;
    facArr[5] = para.fac_5;

    int value = para.slp_5 * (thrArr[5] - thrArr[4]) / div + facArr[5];
    if (value > TNR_FAC_MAXVAL)
    {
        facArr[6] = TNR_FAC_MAXVAL;
        thrArr[5] = (facArr[6] - facArr[5]) * div / para.slp_5 + thrArr[4];
    }
    else
    {
        facArr[6] = value;
    }
}
double NoiseMeterDlg::TransferValue(BOOL bPointToValue, double value)
{
    if (bPointToValue)
    {
        if (value <= TNR_FAC_MAXVAL*2/3)
            value = value*3/4;
        else
        {
            value = value-(TNR_FAC_MAXVAL*2/3);
            value = (TNR_FAC_MAXVAL/2)+(value*3/2);
        }
    }
    else
    {
        if (value <= TNR_FAC_MAXVAL/2)
            value = value*4/3;
        else
        {
            value = value-((TNR_FAC_MAXVAL+1)/2);
            value = (TNR_FAC_MAXVAL*2/3)+value*2/3;
        }
    }
    return value;
}

void NoiseMeterDlg::DrawTNRCurve(UINT nCtrlID, const int *thrArr, const int *facArr, COLORREF penColor)
{
    CMemDCEx MemDC(GetDlgItem(nCtrlID), GetSysColor(COLOR_ACTIVEBORDER));
    MemDC.SetCoord(0, 0, TNR_THR_MAXVAL+1, TNR_FAC_MAXVAL);

    double thrVal = 0, facVal;
    for (int j = 0; j < TNR_MAP_SLP_NUM+1; j++)
    {
        thrVal = (j > 0) ? (double)thrArr[j-1] : 0;
        facVal = TransferValue(FALSE, (double)facArr[j]);

        if (j != TNR_MAP_SLP_NUM)
        {
            double nextThr = (double)thrArr[j];
            double nextFac = TransferValue(FALSE, (double)facArr[j+1]);
            MemDC.DrawValueColorLine(thrVal, facVal, nextThr, nextFac, PS_SOLID, 2, penColor);
        }

        CPoint pt = MemDC.ValueToPoint(thrVal, facVal);
        CRect rectPoint(pt.x-3, pt.y-3, pt.x+3, pt.y+3);
        MemDC.FillRectColor(rectPoint, penColor);
    }
}

void NoiseMeterDlg::OnPaint()
{
    CPaintDC dc(this); // device context for painting

    int thrTNR[6], facTNR[7];
    CalcTNRCurvePoints(m_tnrRegTNR.tnr_para, thrTNR, facTNR);
    DrawTNRCurve(IDC_TNR_MAP_CURVE1, thrTNR, facTNR, RGB(205, 0, 0));

    int thrTNRZ[6], facTNRZ[7];
    CalcTNRCurvePoints(m_tnrRegTNRZ.tnr_para, thrTNRZ, facTNRZ);
    DrawTNRCurve(IDC_TNRZ_MAP_CURVE1, thrTNRZ, facTNRZ, RGB(0, 0, 255));

}
