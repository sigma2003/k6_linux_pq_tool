// NoiseMeterDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "NoiseMeterDlg.h"


// NoiseMeterDlg 对话框

IMPLEMENT_DYNAMIC(NoiseMeterDlg, CDialog)
extern CFrmConnect* g_CFrmConnect;
NoiseMeterDlg::NoiseMeterDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(NoiseMeterDlg::IDD, pParent)
{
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
    // m_strNmConfig.enable = ((CButton*)GetDlgItem(IDC_CHECK_NM_EN))->GetCheck();
    // m_strNmConfig.v_pxl_num_prop = GetDlgItemInt(IDC_EDIT_V_PXL_NUM_PROP);
    // m_strNmConfig.v_less_const_core = GetDlgItemInt(IDC_EDIT_V_LESS_CONST_CORE);
}
void NoiseMeterDlg::UpdateUI()
{
    SetDlgItemInt(IDC_EDIT_NM_CTRL_MODE, m_strNmConfig.ctrl_mode);
    SetDlgItemInt(IDC_EDIT_MEAN_MT_GAIN, m_strNmConfig.ctrl_mode);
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
}


BEGIN_MESSAGE_MAP(NoiseMeterDlg, CDialog)
	ON_BN_CLICKED(IDC_CHECK_NM_EN, &NoiseMeterDlg::OnBnClickedCheck1)
END_MESSAGE_MAP()


// NoiseMeterDlg 消息处理程序


void NoiseMeterDlg::OnBnClickedCheck1()
{
	// TODO: 在此添加控件通知处理程序代码
}
void NoiseMeterDlg::GetValue()
{
    if (!g_CFrmConnect->m_bTvConnect)
    {
        AfxMessageBox("Please connect TV first.");
        return;
    }
    BOOL bRet = g_CFrmConnect->m_pfReadTuningModule(E_NOISE_METER, BSL_CMD_READ_TUNING_MODULE, &m_strNmConfig, sizeof(NM_CONFIG));
    if (bRet != sizeof(NM_CONFIG)) {
        AfxMessageBox("Read Noise Meter parameter Failed!");
    }
    else {
        AfxMessageBox("Read Noise Meter Successed!");
    }
    UpdateUI();
}
void NoiseMeterDlg::SetValue()
{
    GetUIData();
    if (!g_CFrmConnect->m_bTvConnect)
    {
        AfxMessageBox("Please connect TV first.");
        return;
    }
    BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_NOISE_METER, BSL_CMD_WRITE_TUNING_MODULE, &m_strNmConfig, sizeof(NM_CONFIG));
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
    UpdateUI();
    return TRUE;  // return TRUE unless you set the focus to a control
    // 异常: OCX 属性页应返回 FALSE
}
