// CLocalContrastDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "..\ColorAdjustTool.h"
//#include "afxdialogex.h"
#include "CLocalContrastDlg.h"
#include "LCUtil.h"
#include "..\Log\AppLogger.h"

#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

extern CFrmConnect* g_CFrmConnect;

// CLocalContrastDlg 对话框

IMPLEMENT_DYNAMIC(CLocalContrastDlg, CDialog)

CLocalContrastDlg::CLocalContrastDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_LOCAL_CONTRAST, pParent)
{
	memset(m_localContrastPara, 0, sizeof(m_localContrastPara));
	SetLocalContrastParaDefault();

	m_nDataSize = sizeof(LocalContrastPara);

	LocalContrastPara* currentContrastPara = &m_localContrastPara[m_localContrastTableIdx];
	m_chromaProveDlg.setMemory(currentContrastPara);
	m_pureLumaDlg.setMemory(currentContrastPara);
}

CLocalContrastDlg::~CLocalContrastDlg()
{
}

void CLocalContrastDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB_LOCALCONTRAST_CURVE, m_tabLocalContrastCurve);
}


BEGIN_MESSAGE_MAP(CLocalContrastDlg, CDialog)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_LOCALCONTRAST_CURVE, &CLocalContrastDlg::OnSelchangeTabLocalcontrastCurve)
	ON_CBN_SELCHANGE(IDC_COMBO_NR_SRC, &CLocalContrastDlg::OnSelchangeComboNrSrc)
	ON_CBN_SELCHANGE(IDC_COMBO_NR_SRC_INDEX, &CLocalContrastDlg::OnSelchangeComboNrSrcIndex)
	ON_BN_CLICKED(IDC_BTB_SET_INDEX, &CLocalContrastDlg::OnClickedBtbSetIndex)
	ON_BN_CLICKED(IDC_BTN_SET_VALUE, &CLocalContrastDlg::OnClickedBtnSetValue)
	ON_BN_CLICKED(IDC_BTN_GET_VALUE, &CLocalContrastDlg::OnClickedBtnGetValue)
	ON_BN_CLICKED(IDC_BTN_APPLY_ALL, &CLocalContrastDlg::OnClickedBtnApplyAll)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO, &CLocalContrastDlg::OnClickedBtnApplyTo)
	ON_BN_CLICKED(IDC_BTN_NR_ImportValue, &CLocalContrastDlg::OnClickedBtnNrImportvalue)
	ON_BN_CLICKED(IDC_BTN_NR_ExportValue, &CLocalContrastDlg::OnClickedBtnNrExportvalue)
	ON_BN_CLICKED(IDC_CHECK_SYNC, &CLocalContrastDlg::OnClickedCheckSync)
	ON_BN_CLICKED(IDC_BUTTON_NR_WRITEXML, &CLocalContrastDlg::OnClickedButtonNrWritexml)
END_MESSAGE_MAP()


// CLocalContrastDlg 消息处理程序
void CLocalContrastDlg::InitTabItem(int tabIdx, CString tabName, CDialogEx& dialog, UINT templateId) {
	m_tabLocalContrastCurve.InsertItem(tabIdx, tabName);

	CRect rect;
	m_tabLocalContrastCurve.GetClientRect(&rect);
	m_tabLocalContrastCurve.AdjustRect(FALSE, &rect);

	if (dialog.Create(templateId, &m_tabLocalContrastCurve)) {
		dialog.MoveWindow(&rect);
	}
}

void CLocalContrastDlg::ShowTabDlg(int tabIdx)
{
	m_chromaProveDlg.ShowWindow(tabIdx == 0 ? SW_SHOW : SW_HIDE);
	m_pureLumaDlg.ShowWindow(tabIdx == 1 ? SW_SHOW : SW_HIDE);
}

void CLocalContrastDlg::OnInitOperationPanel()
{
	// 初始化Table Index
	CComboBox* pComboTableIndex = (CComboBox*)GetDlgItem(IDC_COMBO_NR_SRC_INDEX);
	CString tabFormat;
	for (int i = 0; i < LOCAL_CONTRAST_TABLE_NUM; i++) {
		tabFormat.Format(_T("%d"), i);
		pComboTableIndex->AddString(tabFormat);
	}

	pComboTableIndex->SetCurSel(0);
	m_localContrastTableIdx = 0;
}

void CLocalContrastDlg::OnInitBindSourcePanel(BOOL init)
{
	// 初始化Bind - Source下拉框
	CComboBox* pComboSource = (CComboBox*)GetDlgItem(IDC_COMBO_NR_SRC);
	pComboSource->ResetContent();

	for (int i = 0; i < LOCAL_CONTRAST_SOURCE_NUM; i++) {
		int tableIndex = m_bindSource[i].tableIndex;
		CString sourceName = m_bindSource[i].name;

		CString comboText;
		comboText.Format("%d:%s", tableIndex, sourceName);

		pComboSource->AddString(comboText);
	}

	// 初始化BInd - Source下拉框
	pComboSource->SetCurSel(m_localContrastSourceIdx);

	// 初始化Bind - Index编辑框
	SetDlgItemInt(IDC_EDIT_NR_SRC_INDEX, m_bindSource[m_localContrastSourceIdx].tableIndex);

}

static void LcKernelToReg(const LocalContrastKernelCfg& k, LocalContrastReg& r)
{
	LocalContrastHwParaCommon& c = r.hw_para_common;
	c.lc_enable = k.lc_enable;
	c.lc_bypass = k.lc_bypass;
	c.lc_before_eq = k.lc_before_eq;
	c.lc_bl_zone_hor_num = k.lc_bl_zone_hor_num;
	c.lc_bl_zone_ver_num = k.lc_bl_zone_ver_num;
	c.lc_chroma_gain_max = k.lc_chroma_gain_max;
	c.lc_chroma_gain_min = k.lc_chroma_gain_min;
	c.reg_chroma_prove_en = k.reg_chroma_prove_en;
	c.reg_chroma_prove_x0 = k.reg_chroma_prove_x1;
	c.reg_chroma_prove_x1 = k.reg_chroma_prove_x2;
	c.reg_chroma_prove_s0 = k.reg_chroma_prove_s0;
	c.reg_chroma_prove_s1 = k.reg_chroma_prove_s1;
	c.decrease_luma_c_enhance_en = k.decrease_luma_c_enhance_en;
	c.hist_filter_en = k.hist_filter_en;
	c.hist_filter_num = k.hist_filter_num;
	c.hist_denominator_bit0 = k.hist_denominator_bit0;
	c.hist_denominator_bit1 = k.hist_denominator_bit1;
	c.hist_denominator_bit2 = k.hist_denominator_bit2;
	c.hist_denominator_bit3 = k.hist_denominator_bit3;
	c.curve_lope = k.lc_curve_slope;
	r.hw_para_mode.reg_luma_level = k.lc_lum_level;
	r.reg_luma_level_selected = k.lc_level;
}

static void LcRegToKernel(const LocalContrastReg& r, LocalContrastKernelCfg& k)
{
	const LocalContrastHwParaCommon& c = r.hw_para_common;
	k.lc_enable = c.lc_enable;
	k.lc_bypass = c.lc_bypass;
	k.lc_before_eq = c.lc_before_eq;
	k.lc_bl_zone_hor_num = c.lc_bl_zone_hor_num;
	k.lc_bl_zone_ver_num = c.lc_bl_zone_ver_num;
	k.lc_chroma_gain_max = c.lc_chroma_gain_max;
	k.lc_chroma_gain_min = c.lc_chroma_gain_min;
	k.reg_chroma_prove_en = (UINT8)c.reg_chroma_prove_en;
	k.reg_chroma_prove_x1 = c.reg_chroma_prove_x0;
	k.reg_chroma_prove_x2 = c.reg_chroma_prove_x1;
	k.reg_chroma_prove_s0 = c.reg_chroma_prove_s0;
	k.reg_chroma_prove_s1 = c.reg_chroma_prove_s1;
	k.decrease_luma_c_enhance_en = c.decrease_luma_c_enhance_en;
	k.hist_filter_en = c.hist_filter_en;
	k.hist_filter_num = c.hist_filter_num;
	k.hist_denominator_bit0 = c.hist_denominator_bit0;
	k.hist_denominator_bit1 = c.hist_denominator_bit1;
	k.hist_denominator_bit2 = c.hist_denominator_bit2;
	k.hist_denominator_bit3 = c.hist_denominator_bit3;
	k.lc_curve_slope = c.curve_lope;
	k.lc_lum_level = r.hw_para_mode.reg_luma_level;
	k.lc_level = r.reg_luma_level_selected;
}

BOOL CLocalContrastDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	// TODO:  在此添加额外的初始化

	// 初始化主窗口顶部
	OnInitOperationPanel();
	OnInitBindSourcePanel();

	// 初始化Tab页签
	InitTabItem(0, _T("Hardware"), m_chromaProveDlg, IDD_DIALOG_LOCAL_CONTRAST_CHROMA_PROVE);
	InitTabItem(1, _T("Software"), m_pureLumaDlg, IDD_DIALOG_LOCAL_CONTRAST_PURE_LUMA);
	ShowTabDlg(0);

	// 向子窗口传递Memroy
	SwitchMemoryTable();

	// 向子窗口传递主窗口指针，调用Set Value
	m_chromaProveDlg.SetLCDlgDelegate(this);
	m_pureLumaDlg.SetLCDlgDelegate(this);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void CLocalContrastDlg::OnSelchangeTabLocalcontrastCurve(NMHDR* pNMHDR, LRESULT* pResult)
{
	// TODO: 在此添加控件通知处理程序代码
	UNREFERENCED_PARAMETER(pNMHDR);

	ShowTabDlg(m_tabLocalContrastCurve.GetCurSel());

	*pResult = 0;
}

void CLocalContrastDlg::SwitchMemoryTable()
{
	if (m_localContrastTableIdx >= LOCAL_CONTRAST_TABLE_NUM || m_localContrastTableIdx < 0) {
		CString msg;
		msg.Format("Local Contrast mode must be between 0 and %d, current value: %d\n", LOCAL_CONTRAST_TABLE_NUM - 1, m_localContrastTableIdx);
		AfxMessageBox(msg, MB_ICONERROR);
		return;
	}

	// 当前数据结构传给子对话框
	LocalContrastPara* currentContrastPara = &m_localContrastPara[m_localContrastTableIdx];
	m_chromaProveDlg.setMemory(currentContrastPara);
	m_pureLumaDlg.setMemory(currentContrastPara);

	m_chromaProveDlg.UpdateUi();
	m_pureLumaDlg.UpdateUi();

	m_chromaProveDlg.UpdateGraph();
	m_pureLumaDlg.UpdateGraph();

	// 调试模式
	if (DEBUG) {
		LCUtil::InitCompareBase(*currentContrastPara);
	}
}

/// <summary>
/// Source选择下拉框
/// </summary>
void CLocalContrastDlg::OnSelchangeComboNrSrc()
{
	// TODO: 在此添加控件通知处理程序代码
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_NR_SRC);
	m_localContrastSourceIdx = pCombo->GetCurSel();

	// 设置Index编辑框的值
	int bindSourceIndex = m_bindSource[m_localContrastSourceIdx].tableIndex;
	SetDlgItemInt(IDC_EDIT_NR_SRC_INDEX, bindSourceIndex);
}

/// <summary>
/// Table Index选择下拉框
/// </summary>
void CLocalContrastDlg::OnSelchangeComboNrSrcIndex()
{
	// TODO: 在此添加控件通知处理程序代码
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_NR_SRC_INDEX);
	m_localContrastTableIdx = pCombo->GetCurSel();

	// 向tab页签，传递对应table数据
	SwitchMemoryTable();
}

/// <summary>
/// Set Index按钮
/// </summary>
void CLocalContrastDlg::OnClickedBtbSetIndex()
{
	// 编辑框输入的idx
	int idx = GetDlgItemInt(IDC_EDIT_NR_SRC_INDEX);
	if (idx < 0 || idx >= LOCAL_CONTRAST_TABLE_NUM) {
		CString msg;
		msg.Format("Local Contrast table index must be between 0 and %d, current value: %d\n", LOCAL_CONTRAST_TABLE_NUM - 1, idx);
		AfxMessageBox(msg, MB_ICONERROR);
		return;
	}

	// 下拉框选择中的idx
	int comboIdx = ((CComboBox*)GetDlgItem(IDC_COMBO_NR_SRC))->GetCurSel();

	// 设置内存值
	m_bindSource[comboIdx].tableIndex = idx;

	// 刷新Source界面
	OnInitBindSourcePanel(FALSE);
}

void CLocalContrastDlg::SetLocalContrastParaDefault()
{
	for (int i = 0; i < LOCAL_CONTRAST_TABLE_NUM; i++)
	{
		LocalContrastPara* pCurLocalContrast = &m_localContrastPara[i];
		pCurLocalContrast->hw_para_common.lc_enable = TRUE;
		pCurLocalContrast->hw_para_common.lc_bypass = TRUE;

		// 这两个要显示
		pCurLocalContrast->hw_para_common.lc_bl_zone_hor_num = 16;
		pCurLocalContrast->hw_para_common.lc_bl_zone_ver_num = 12;
		// 三个滑动条，通过下拉框控制
		pCurLocalContrast->hw_para_mode[0].reg_luma_level = 1023;
		pCurLocalContrast->hw_para_mode[1].reg_luma_level = 1023;
		pCurLocalContrast->hw_para_mode[2].reg_luma_level = 1023;
		pCurLocalContrast->reg_luma_level_selected = 0;

		pCurLocalContrast->hw_para_common.reg_chroma_prove_en = FALSE;
		pCurLocalContrast->hw_para_common.lc_chroma_gain_min = 20;
		pCurLocalContrast->hw_para_common.lc_chroma_gain_max = 512;
		// 图形
		pCurLocalContrast->hw_para_common.reg_chroma_prove_x0 = 200;
		pCurLocalContrast->hw_para_common.reg_chroma_prove_x1 = 500;
		pCurLocalContrast->hw_para_common.reg_chroma_prove_s0 = 163;
		pCurLocalContrast->hw_para_common.reg_chroma_prove_s1 = 1;

		pCurLocalContrast->hw_para_common.lc_before_eq = FALSE;
		pCurLocalContrast->hw_para_common.decrease_luma_c_enhance_en = FALSE;
		pCurLocalContrast->hw_para_common.hist_filter_en = FALSE;
		pCurLocalContrast->hw_para_common.hist_filter_num = 0;
		pCurLocalContrast->hw_para_common.hist_denominator_bit0 = 4;
		pCurLocalContrast->hw_para_common.hist_denominator_bit1 = 8;
		pCurLocalContrast->hw_para_common.hist_denominator_bit2 = 9;
		pCurLocalContrast->hw_para_common.hist_denominator_bit3 = 11;

		for (int i = 0; i < 4; i++)
		{
			for (int j = 0; j < 15; j++) {
				pCurLocalContrast->hw_para_common.curve_lope.curve_slope[i][j] = 12;
			}
		}

		pCurLocalContrast->sw_para_common.LC_Ratio[0] = 358;
		pCurLocalContrast->sw_para_common.LC_Ratio[1] = 154;
		pCurLocalContrast->sw_para_common.LC_Ratio[2] = 307;
		pCurLocalContrast->sw_para_common.LC_Ratio[3] = 205;
		pCurLocalContrast->sw_para_common.LC_Ratio[4] = 300;
		pCurLocalContrast->sw_para_common.LC_Ratio[5] = 300;
		pCurLocalContrast->sw_para_common.VarCondEn[0] = 1;
		pCurLocalContrast->sw_para_common.VarCondEn[1] = 1;
		pCurLocalContrast->sw_para_common.VarCondEn[2] = 1;
		pCurLocalContrast->sw_para_common.VarCondEn[3] = 1;
		pCurLocalContrast->sw_para_common.VarCondEn[4] = 1;
		pCurLocalContrast->sw_para_common.VarCondEn[5] = 0;
		pCurLocalContrast->sw_para_common.VarCondEn[6] = 0;
		pCurLocalContrast->sw_para_common.VarCondEn[7] = 0;
		pCurLocalContrast->sw_para_common.LC_Factor[0] = 180;
		pCurLocalContrast->sw_para_common.LC_Factor[1] = 175;
		pCurLocalContrast->sw_para_common.LC_Factor[2] = 200;
		pCurLocalContrast->sw_para_common.LC_Factor[3] = 512;
		pCurLocalContrast->sw_para_common.LC_Factor[4] = 512;

		pCurLocalContrast->sw_para_common.LC_Filter_Alpha_Temporal = 192;
		pCurLocalContrast->sw_para_common.LC_Filter_Temporal_Diff_Max = 15;
		pCurLocalContrast->sw_para_common.LC_Filter_Temporal_Diff_Min = 2;
		pCurLocalContrast->sw_para_common.LC_Filter_Alpha_Spatial = 256;
		pCurLocalContrast->sw_para_common.LC_BLK_Spatial_Filter_En = TRUE;
		pCurLocalContrast->sw_para_common.LC_BLK_Spatial_Filter_N = 3;
		pCurLocalContrast->sw_para_common.LC_BLK_Pure_Color_Filter_En = TRUE;
		pCurLocalContrast->sw_para_common.LC_BLK_Pure_Color_Filter_N = 3;
		// 图形
		pCurLocalContrast->sw_para_common.LC_BLK_Pure_Gain[0] = 0;
		pCurLocalContrast->sw_para_common.LC_BLK_Pure_Gain[1] = 256;
		pCurLocalContrast->sw_para_common.LC_BLK_Pure_Gain[2] = 0;
		pCurLocalContrast->sw_para_common.LC_BLK_Pure_Luma_Th[0] = 30;
		pCurLocalContrast->sw_para_common.LC_BLK_Pure_Luma_Th[1] = 70;
		pCurLocalContrast->sw_para_common.LC_BLK_Pure_Luma_Th[2] = 130;
		pCurLocalContrast->sw_para_common.LC_BLK_Pure_Luma_Th[3] = 170;

		pCurLocalContrast->sw_para_common.LC_BLK_Pure_Color_Degrade_Global_En = TRUE;
		pCurLocalContrast->sw_para_common.LC_BLK_Pure_Color_Th[0] = 64;
		pCurLocalContrast->sw_para_common.LC_BLK_Pure_Color_Th[1] = 128;
		pCurLocalContrast->sw_para_common.LC_BLK_Pure_Color_Global_Alpha[0] = 0;
		pCurLocalContrast->sw_para_common.LC_BLK_Pure_Color_Global_Alpha[1] = 256;
		pCurLocalContrast->sw_para_common.Default_Contrast_En = FALSE;

		pCurLocalContrast->sw_para_mode[0].Default_Contrast_Alpha[0] = 128;
		pCurLocalContrast->sw_para_mode[0].Default_Contrast_Alpha[1] = 128;
		pCurLocalContrast->sw_para_mode[0].Default_Contrast_Alpha[2] = 128;
		pCurLocalContrast->sw_para_mode[0].Default_Contrast_Alpha[3] = 128;
		pCurLocalContrast->sw_para_mode[0].BLK_EQ_Strength[0] = 120;
		pCurLocalContrast->sw_para_mode[0].BLK_EQ_Strength[1] = 120;
		pCurLocalContrast->sw_para_mode[0].BLK_EQ_Strength[2] = 120;
		pCurLocalContrast->sw_para_mode[0].BLK_EQ_Strength[3] = 128;
		pCurLocalContrast->sw_para_mode[0].Global_EQ_Strength[0] = 40;
		pCurLocalContrast->sw_para_mode[0].Global_EQ_Strength[1] = 100;
		pCurLocalContrast->sw_para_mode[0].Global_EQ_Strength[2] = 100;
		pCurLocalContrast->sw_para_mode[0].Global_EQ_Strength[3] = 128;
		pCurLocalContrast->sw_para_mode[1].Default_Contrast_Alpha[0] = 128;
		pCurLocalContrast->sw_para_mode[1].Default_Contrast_Alpha[1] = 128;
		pCurLocalContrast->sw_para_mode[1].Default_Contrast_Alpha[2] = 128;
		pCurLocalContrast->sw_para_mode[1].Default_Contrast_Alpha[3] = 128;
		pCurLocalContrast->sw_para_mode[1].BLK_EQ_Strength[0] = 120;
		pCurLocalContrast->sw_para_mode[1].BLK_EQ_Strength[1] = 120;
		pCurLocalContrast->sw_para_mode[1].BLK_EQ_Strength[2] = 120;
		pCurLocalContrast->sw_para_mode[1].BLK_EQ_Strength[3] = 128;
		pCurLocalContrast->sw_para_mode[1].Global_EQ_Strength[0] = 40;
		pCurLocalContrast->sw_para_mode[1].Global_EQ_Strength[1] = 100;
		pCurLocalContrast->sw_para_mode[1].Global_EQ_Strength[2] = 100;
		pCurLocalContrast->sw_para_mode[1].Global_EQ_Strength[3] = 128;
		pCurLocalContrast->sw_para_mode[2].Default_Contrast_Alpha[0] = 128;
		pCurLocalContrast->sw_para_mode[2].Default_Contrast_Alpha[1] = 128;
		pCurLocalContrast->sw_para_mode[2].Default_Contrast_Alpha[2] = 128;
		pCurLocalContrast->sw_para_mode[2].Default_Contrast_Alpha[3] = 128;
		pCurLocalContrast->sw_para_mode[2].BLK_EQ_Strength[0] = 120;
		pCurLocalContrast->sw_para_mode[2].BLK_EQ_Strength[1] = 120;
		pCurLocalContrast->sw_para_mode[2].BLK_EQ_Strength[2] = 120;
		pCurLocalContrast->sw_para_mode[2].BLK_EQ_Strength[3] = 128;
		pCurLocalContrast->sw_para_mode[2].Global_EQ_Strength[0] = 40;
		pCurLocalContrast->sw_para_mode[2].Global_EQ_Strength[1] = 100;
		pCurLocalContrast->sw_para_mode[2].Global_EQ_Strength[2] = 100;
		pCurLocalContrast->sw_para_mode[2].Global_EQ_Strength[3] = 128;

		pCurLocalContrast->sw_para_common.Dark_Th = 64;
		pCurLocalContrast->sw_para_common.Bright_Th = 192;
		pCurLocalContrast->sw_para_common.Dark_Alpha = 140;
		pCurLocalContrast->sw_para_common.Bright_Alpha = 116;

		pCurLocalContrast->sw_para_common.Blk_SC_Detect_En = FALSE;
		pCurLocalContrast->sw_para_common.BLK_Use_Global_Scene_Alpha_En = FALSE;
		pCurLocalContrast->sw_para_common.Global_Use_Global_Scene_Alpha_En = FALSE;
		pCurLocalContrast->sw_para_common.BLK_Brightness_Adj_En = FALSE;
		pCurLocalContrast->sw_para_common.Global_Brightness_Adj_en = FALSE;
	}
}

void CLocalContrastDlg::OnClickedBtnSetValue()
{
	// TODO: 在此添加控件通知处理程序代码
	if (g_bThreadRunning) {
		AfxMessageBox("Background thread is running, try again later.", MB_ICONERROR);
		return;
	}

	if (!g_CFrmConnect->m_bTvConnect) {
		AfxMessageBox("Please check TV is connected.", MB_ICONERROR);
		return;
	}

	SetValue();
}

void CLocalContrastDlg::OnClickedBtnGetValue()
{
	// TODO: 在此添加控件通知处理程序代码
	if (g_bThreadRunning) {
		AfxMessageBox("Background thread is running, try again later.", MB_ICONERROR);
		return;
	}

	if (!g_CFrmConnect->m_bTvConnect) {
		AfxMessageBox("Please check TV is connected.", MB_ICONERROR);
		return;
	}

	GetValue();
}

/// <summary>
/// 当前配置的Source，同步到其他Source
/// </summary>
void CLocalContrastDlg::OnClickedBtnApplyAll()
{
	// TODO: 在此添加控件通知处理程序代码
	if (IDYES != AfxMessageBox(_T("Do you want to apply the setting to all source?"), MB_YESNO | MB_ICONQUESTION))
	{
		return;
	}

	// 10个Source对应6个Table，遍历Table
	for (int i = 0; i < LOCAL_CONTRAST_TABLE_NUM; i++)
	{
		if (i == m_localContrastTableIdx) {
			// 不更新自己
			continue;
		}

		memcpy(&m_localContrastPara[i], &m_localContrastPara[m_localContrastTableIdx], m_nDataSize);
	}

	AfxMessageBox("Apply all Local Contrast parameter Succeeded!", MB_ICONINFORMATION);
}

void CLocalContrastDlg::OnClickedBtnApplyTo()
{
	// TODO: 在此添加控件通知处理程序代码
	CMenu menu;
	if (!menu.CreatePopupMenu())
	{
		return;
	}

	int i;
	for (i = 0; i < LOCAL_CONTRAST_TABLE_NUM; i++) {
		if (i == m_localContrastTableIdx) {
			// 当前操作的Table Index不被Apply to
			continue;
		}

		CString menuItemName;
		menuItemName.Format(_T("Table Index: %d"), i);
		menu.AppendMenu(MF_STRING, 100 + i, menuItemName);
	}

	menu.AppendMenu(MF_SEPARATOR);
	menu.AppendMenu(MF_STRING, 100 + i, _T("All Index"));

	CPoint pt;
	::GetCursorPos(&pt);

	const UINT cmd = menu.TrackPopupMenu(
		TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RIGHTBUTTON | TPM_RETURNCMD,
		pt.x, pt.y,
		this,
		nullptr);

	if (cmd == 0)
	{
		return;
	}

	int tableIndex = cmd % 100;
	if (tableIndex >= LOCAL_CONTRAST_TABLE_NUM + 1 || tableIndex < 0) {
		CString errMsg;
		errMsg.Format(_T("Table index must be between 0 and %d, but got %d"), LOCAL_CONTRAST_TABLE_NUM + 1, tableIndex);
		AfxMessageBox(errMsg, MB_ICONERROR);
		return;
	}

	if (tableIndex == LOCAL_CONTRAST_TABLE_NUM) {
		OnClickedBtnApplyAll();
	}
	else {
		memcpy(&m_localContrastPara[tableIndex], &m_localContrastPara[m_localContrastTableIdx], m_nDataSize);

		CString msg;
		msg.Format("Apply parameters from table index %d to %d Succeeded", m_localContrastTableIdx, tableIndex);
		AfxMessageBox(msg, MB_ICONINFORMATION);
	}
}

void CLocalContrastDlg::OnClickedBtnNrImportvalue()
{
	// TODO: 在此添加控件通知处理程序代码	
	BOOL bRet = FALSE;
	if (!g_CFrmConnect->m_bTvConnect) {
		bRet = ImportXml();
	}
	else {
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING, 100, "From File");
		SubMenu.AppendMenu(MF_STRING, 101, "From Current TV");

		POINT curPos;
		::GetCursorPos(&curPos);

		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD, curPos.x, curPos.y, this, NULL);

		switch (nSelection)
		{
		case 100:
			bRet = ImportXml(nSelection);
			break;
		case 101:
			if (IDOK == AfxMessageBox("It will take several time, OK?", MB_OKCANCEL))
			{
				bRet = ImportXml(nSelection);
			}
			break;
		}
	}

	if (bRet) {
		// 更新UI
		m_chromaProveDlg.UpdateUi();
		m_pureLumaDlg.UpdateUi();

		m_chromaProveDlg.UpdateGraph();
		m_pureLumaDlg.UpdateGraph();

		OnInitBindSourcePanel();

		AfxMessageBox(_T("Import Local Contrast parameter Succeeded!"), MB_ICONINFORMATION);
	}
	else {
		AfxMessageBox(_T("Import Local Contrast parameter Failed!"), MB_ICONERROR);
	}
}

void CLocalContrastDlg::OnClickedBtnNrExportvalue()
{
	// TODO: 在此添加控件通知处理程序代码
	BOOL bRet = ExportXml();

	if (bRet)
	{
		AfxMessageBox(_T("Export Local Contrast parameter Succeeded!", MB_ICONINFORMATION));
	}
	else
	{
		AfxMessageBox(_T("Export Local Contrast parameter Failed!", MB_ICONERROR));
	}
}

/// <summary>
/// 一次写入一个table
/// </summary>
void CLocalContrastDlg::SetValue() {

	if (DEBUG) {
		CString diffMsg = LCUtil::DumpRegDiffFromLastChange(m_localContrastPara[m_localContrastTableIdx]);

		CString logMsg;
		logMsg.Format("Table Index:%d, Set Value: %s", m_localContrastTableIdx, diffMsg);

		CAppLogger::WriteLine(logMsg);
	}

	LocalContrastReg lcReg{};

	UINT8 regLumaLevelSelected = m_localContrastPara[m_localContrastTableIdx].reg_luma_level_selected;

	lcReg.hw_para_common = m_localContrastPara[m_localContrastTableIdx].hw_para_common;
	lcReg.reg_luma_level_selected = regLumaLevelSelected;

	if (regLumaLevelSelected < 1 || regLumaLevelSelected > 3)
	{
		lcReg.hw_para_mode = {};
	}
	else
	{
		lcReg.hw_para_mode = m_localContrastPara[m_localContrastTableIdx].hw_para_mode[regLumaLevelSelected - 1];
	}

	if (!m_bLcKernelValid)
	{
		INT nRet = g_CFrmConnect->ReadTuningModule(E_LOCAL_CONTRAST, BSL_CMD_READ_TUNING_MODULE, &m_lcKernel, sizeof(m_lcKernel));
		m_bLcKernelValid = (nRet == sizeof(m_lcKernel));
		if (!m_bLcKernelValid)
		{
			AfxMessageBox("Read Local Contrast parameter Failed!", MB_ICONERROR);
			return;
		}
	}
	LcRegToKernel(lcReg, m_lcKernel);

	BOOL bRet = g_CFrmConnect->WriteTuningModule(E_LOCAL_CONTRAST, BSL_CMD_WRITE_TUNING_MODULE, &m_lcKernel, sizeof(m_lcKernel));

	if (!bRet)
	{
		AfxMessageBox("Write Local Contrast parameter Failed!", MB_ICONERROR);
	}
	else
	{
		AfxMessageBox("Write Local Contrast parameter Succeeded!", MB_ICONINFORMATION);
	}
}

void CLocalContrastDlg::GetValue()
{
	LocalContrastReg lcReg{};

	INT nRet = g_CFrmConnect->ReadTuningModule(E_LOCAL_CONTRAST, BSL_CMD_READ_TUNING_MODULE, &m_lcKernel, sizeof(m_lcKernel));
	if (nRet != sizeof(m_lcKernel))
	{
		AfxMessageBox("Read Local Contrast parameter Failed!", MB_ICONERROR);
		return;
	}
	m_bLcKernelValid = TRUE;
	LcKernelToReg(m_lcKernel, lcReg);

	if (lcReg.reg_luma_level_selected < 0 || lcReg.reg_luma_level_selected > 3)
	{
		CString msg;
		msg.Format("Reg luma level selected should be between 0 and 3, current value is %d", lcReg.reg_luma_level_selected);
		AfxMessageBox(msg, MB_ICONERROR);
		return;
	}
	else if (lcReg.reg_luma_level_selected == 0)
	{
		m_localContrastPara[m_localContrastTableIdx].hw_para_common = lcReg.hw_para_common;
		m_localContrastPara[m_localContrastTableIdx].reg_luma_level_selected = lcReg.reg_luma_level_selected;
	}
	else
	{
		m_localContrastPara[m_localContrastTableIdx].hw_para_common = lcReg.hw_para_common;
		m_localContrastPara[m_localContrastTableIdx].reg_luma_level_selected = lcReg.reg_luma_level_selected;

		m_localContrastPara[m_localContrastTableIdx].hw_para_mode[lcReg.reg_luma_level_selected - 1] = lcReg.hw_para_mode;
	}

	if (DEBUG) {
		CString diffMsg = LCUtil::DumpRegDiffFromLastChange(m_localContrastPara[m_localContrastTableIdx]);

		CString logMsg;
		logMsg.Format("Table Index:%d, Get Value: %s", m_localContrastTableIdx, diffMsg);

		CAppLogger::WriteLine(logMsg);
	}

	m_chromaProveDlg.UpdateUi();
	m_pureLumaDlg.UpdateUi();

	m_chromaProveDlg.UpdateGraph();
	m_pureLumaDlg.UpdateGraph();

	AfxMessageBox("Read Local Contrast parameter Succeeded!", MB_ICONINFORMATION);
}

void CLocalContrastDlg::ContructXmlParamNode(xml_node& parent, CString nodeName, UINT32 nodeValue) {
	xml_node node = parent.append_child("param");
	node.append_attribute("Name") = nodeName;
	node.append_attribute("DecValue") = nodeValue;
}

BOOL CLocalContrastDlg::ExportXml()
{
	CFileDialog dlg(FALSE, _T("xml"), _T("local_contrast.xml"),
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
		_T("Local Contrast Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);

	if (IDOK != dlg.DoModal())
	{
		return FALSE;
	}

	CString pathName = dlg.GetPathName();
	if (!SaveXmlToLocal(pathName)) {
		return FALSE;
	}

	return TRUE;
}

BOOL CLocalContrastDlg::SaveXmlToLocal(CString pathName)
{
	xml_document doc;

	//declaration
	xml_node declaration_node = doc.append_child(pugi::node_declaration);
	declaration_node.append_attribute("version") = "1.0";
	declaration_node.append_attribute("encoding") = "UTF-8";
	declaration_node.append_attribute("standalone") = "no";
	//root
	pugi::xml_node root = doc.append_child("root");

	xml_node enhance0 = root.append_child("enhance");
	enhance0.append_attribute("major_version") = m_lcXmlMeta.nMajorVersion;

	xml_node enhance1 = root.append_child("enhance");
	enhance1.append_attribute("version") = GetCurrentTimeByMinite();

	//input_mapping_table
	xml_node input_mapping_table_node = root.append_child("mode");
	input_mapping_table_node.append_attribute("Name") = "input_mapping_table";

	for (int i = 0; i < LOCAL_CONTRAST_SOURCE_NUM; i++)
	{
		xml_node param_node = input_mapping_table_node.append_child("param");
		param_node.append_attribute("Name") = m_bindSource[i].name;
		param_node.append_attribute("DecValue") = m_bindSource[i].tableIndex;
	}

	CString modeList[] = { _T("hw_config"), _T("sw_config") };

	for (int i = 0; i < LOCAL_CONTRAST_TABLE_NUM; i++) {
		// root -> table
		xml_node tab_node = root.append_child("table");

		CString tabIdxStr;
		tabIdxStr.Format("tab_idx_%d", i);
		tab_node.append_attribute("Name") = tabIdxStr;

		for (int modeIdx = 0; modeIdx < std::size(modeList); modeIdx++)
		{
			// table -> mode
			xml_node mode_node = tab_node.append_child("mode");
			mode_node.append_attribute("Name") = modeList[modeIdx];

			// common mode
			xml_node common_config_node = mode_node.append_child("config");
			common_config_node.append_attribute("mode") = "common";

			// weak mode
			xml_node weak_config_node = mode_node.append_child("config");
			weak_config_node.append_attribute("mode") = "weak";

			// medium mode
			xml_node medium_config_node = mode_node.append_child("config");
			medium_config_node.append_attribute("mode") = "medium";

			// strong mode
			xml_node strong_config_node = mode_node.append_child("config");
			strong_config_node.append_attribute("mode") = "strong";


			if (modeIdx == 0) {
				// hw_config -> common
				ContructXmlParamNode(common_config_node, _T("reg_local_contrast_enable"), m_localContrastPara[i].hw_para_common.lc_enable);
				ContructXmlParamNode(common_config_node, _T("reg_local_contrast_bypass"), m_localContrastPara[i].hw_para_common.lc_bypass);
				ContructXmlParamNode(common_config_node, _T("reg_lc_zone_hor_num"), m_localContrastPara[i].hw_para_common.lc_bl_zone_hor_num);
				ContructXmlParamNode(common_config_node, _T("reg_lc_zone_ver_num"), m_localContrastPara[i].hw_para_common.lc_bl_zone_ver_num);
				ContructXmlParamNode(common_config_node, _T("chroma_prove_en"), m_localContrastPara[i].hw_para_common.reg_chroma_prove_en);
				ContructXmlParamNode(common_config_node, _T("chroma_gain_min"), m_localContrastPara[i].hw_para_common.lc_chroma_gain_min);
				ContructXmlParamNode(common_config_node, _T("chroma_gain_max"), m_localContrastPara[i].hw_para_common.lc_chroma_gain_max);

				ContructXmlParamNode(common_config_node, _T("chroma_prove_x0"), m_localContrastPara[i].hw_para_common.reg_chroma_prove_x0);
				ContructXmlParamNode(common_config_node, _T("chroma_prove_x1"), m_localContrastPara[i].hw_para_common.reg_chroma_prove_x1);
				ContructXmlParamNode(common_config_node, _T("chroma_prove_s0"), m_localContrastPara[i].hw_para_common.reg_chroma_prove_s0);
				ContructXmlParamNode(common_config_node, _T("chroma_prove_s1"), m_localContrastPara[i].hw_para_common.reg_chroma_prove_s1);

				ContructXmlParamNode(common_config_node, _T("reg_lc_before_eq"), m_localContrastPara[i].hw_para_common.lc_before_eq);
				ContructXmlParamNode(common_config_node, _T("reg_dec_luma_enhance_c_en"), m_localContrastPara[i].hw_para_common.decrease_luma_c_enhance_en);
				ContructXmlParamNode(common_config_node, _T("hist_filter_en"), m_localContrastPara[i].hw_para_common.hist_filter_en);
				ContructXmlParamNode(common_config_node, _T("hist_filter_num"), m_localContrastPara[i].hw_para_common.hist_filter_num);
				ContructXmlParamNode(common_config_node, _T("hist_denominator_bit0"), m_localContrastPara[i].hw_para_common.hist_denominator_bit0);
				ContructXmlParamNode(common_config_node, _T("hist_denominator_bit1"), m_localContrastPara[i].hw_para_common.hist_denominator_bit1);
				ContructXmlParamNode(common_config_node, _T("hist_denominator_bit2"), m_localContrastPara[i].hw_para_common.hist_denominator_bit2);
				ContructXmlParamNode(common_config_node, _T("hist_denominator_bit3"), m_localContrastPara[i].hw_para_common.hist_denominator_bit3);

				ContructXmlParamNode(common_config_node, _T("lc_c0_slope0"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[0][0]);
				ContructXmlParamNode(common_config_node, _T("lc_c0_slope1"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[0][1]);
				ContructXmlParamNode(common_config_node, _T("lc_c0_slope2"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[0][2]);
				ContructXmlParamNode(common_config_node, _T("lc_c0_slope3"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[0][3]);
				ContructXmlParamNode(common_config_node, _T("lc_c0_slope4"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[0][4]);
				ContructXmlParamNode(common_config_node, _T("lc_c0_slope5"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[0][5]);
				ContructXmlParamNode(common_config_node, _T("lc_c0_slope6"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[0][6]);
				ContructXmlParamNode(common_config_node, _T("lc_c0_slope7"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[0][7]);
				ContructXmlParamNode(common_config_node, _T("lc_c0_slope8"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[0][8]);
				ContructXmlParamNode(common_config_node, _T("lc_c0_slope9"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[0][9]);
				ContructXmlParamNode(common_config_node, _T("lc_c0_slope10"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[0][10]);
				ContructXmlParamNode(common_config_node, _T("lc_c0_slope11"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[0][11]);
				ContructXmlParamNode(common_config_node, _T("lc_c0_slope12"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[0][12]);
				ContructXmlParamNode(common_config_node, _T("lc_c0_slope13"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[0][13]);
				ContructXmlParamNode(common_config_node, _T("lc_c0_slope14"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[0][14]);

				ContructXmlParamNode(common_config_node, _T("lc_c1_slope0"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[1][0]);
				ContructXmlParamNode(common_config_node, _T("lc_c1_slope1"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[1][1]);
				ContructXmlParamNode(common_config_node, _T("lc_c1_slope2"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[1][2]);
				ContructXmlParamNode(common_config_node, _T("lc_c1_slope3"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[1][3]);
				ContructXmlParamNode(common_config_node, _T("lc_c1_slope4"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[1][4]);
				ContructXmlParamNode(common_config_node, _T("lc_c1_slope5"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[1][5]);
				ContructXmlParamNode(common_config_node, _T("lc_c1_slope6"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[1][6]);
				ContructXmlParamNode(common_config_node, _T("lc_c1_slope7"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[1][7]);
				ContructXmlParamNode(common_config_node, _T("lc_c1_slope8"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[1][8]);
				ContructXmlParamNode(common_config_node, _T("lc_c1_slope9"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[1][9]);
				ContructXmlParamNode(common_config_node, _T("lc_c1_slope10"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[1][10]);
				ContructXmlParamNode(common_config_node, _T("lc_c1_slope11"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[1][11]);
				ContructXmlParamNode(common_config_node, _T("lc_c1_slope12"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[1][12]);
				ContructXmlParamNode(common_config_node, _T("lc_c1_slope13"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[1][13]);
				ContructXmlParamNode(common_config_node, _T("lc_c1_slope14"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[1][14]);

				ContructXmlParamNode(common_config_node, _T("lc_c2_slope0"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[2][0]);
				ContructXmlParamNode(common_config_node, _T("lc_c2_slope1"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[2][1]);
				ContructXmlParamNode(common_config_node, _T("lc_c2_slope2"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[2][2]);
				ContructXmlParamNode(common_config_node, _T("lc_c2_slope3"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[2][3]);
				ContructXmlParamNode(common_config_node, _T("lc_c2_slope4"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[2][4]);
				ContructXmlParamNode(common_config_node, _T("lc_c2_slope5"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[2][5]);
				ContructXmlParamNode(common_config_node, _T("lc_c2_slope6"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[2][6]);
				ContructXmlParamNode(common_config_node, _T("lc_c2_slope7"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[2][7]);
				ContructXmlParamNode(common_config_node, _T("lc_c2_slope8"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[2][8]);
				ContructXmlParamNode(common_config_node, _T("lc_c2_slope9"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[2][9]);
				ContructXmlParamNode(common_config_node, _T("lc_c2_slope10"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[2][10]);
				ContructXmlParamNode(common_config_node, _T("lc_c2_slope11"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[2][11]);
				ContructXmlParamNode(common_config_node, _T("lc_c2_slope12"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[2][12]);
				ContructXmlParamNode(common_config_node, _T("lc_c2_slope13"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[2][13]);
				ContructXmlParamNode(common_config_node, _T("lc_c2_slope14"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[2][14]);

				ContructXmlParamNode(common_config_node, _T("lc_c3_slope0"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[3][0]);
				ContructXmlParamNode(common_config_node, _T("lc_c3_slope1"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[3][1]);
				ContructXmlParamNode(common_config_node, _T("lc_c3_slope2"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[3][2]);
				ContructXmlParamNode(common_config_node, _T("lc_c3_slope3"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[3][3]);
				ContructXmlParamNode(common_config_node, _T("lc_c3_slope4"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[3][4]);
				ContructXmlParamNode(common_config_node, _T("lc_c3_slope5"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[3][5]);
				ContructXmlParamNode(common_config_node, _T("lc_c3_slope6"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[3][6]);
				ContructXmlParamNode(common_config_node, _T("lc_c3_slope7"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[3][7]);
				ContructXmlParamNode(common_config_node, _T("lc_c3_slope8"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[3][8]);
				ContructXmlParamNode(common_config_node, _T("lc_c3_slope9"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[3][9]);
				ContructXmlParamNode(common_config_node, _T("lc_c3_slope10"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[3][10]);
				ContructXmlParamNode(common_config_node, _T("lc_c3_slope11"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[3][11]);
				ContructXmlParamNode(common_config_node, _T("lc_c3_slope12"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[3][12]);
				ContructXmlParamNode(common_config_node, _T("lc_c3_slope13"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[3][13]);
				ContructXmlParamNode(common_config_node, _T("lc_c3_slope14"), m_localContrastPara[i].hw_para_common.curve_lope.curve_slope[3][14]);

				// hw_config -> weak
				ContructXmlParamNode(weak_config_node, _T("reg_luma_level"), m_localContrastPara[i].hw_para_mode[0].reg_luma_level);

				// hw_config -> medium
				ContructXmlParamNode(medium_config_node, _T("reg_luma_level"), m_localContrastPara[i].hw_para_mode[1].reg_luma_level);

				// hw_config -> strong
				ContructXmlParamNode(strong_config_node, _T("reg_luma_level"), m_localContrastPara[i].hw_para_mode[2].reg_luma_level);
			}
			else if (modeIdx == 1) {
				// sw_config -> common
				ContructXmlParamNode(common_config_node, _T("LC_Ratio_0"), m_localContrastPara[i].sw_para_common.LC_Ratio[0]);
				ContructXmlParamNode(common_config_node, _T("LC_Ratio_1"), m_localContrastPara[i].sw_para_common.LC_Ratio[1]);
				ContructXmlParamNode(common_config_node, _T("LC_Ratio_2"), m_localContrastPara[i].sw_para_common.LC_Ratio[2]);
				ContructXmlParamNode(common_config_node, _T("LC_Ratio_3"), m_localContrastPara[i].sw_para_common.LC_Ratio[3]);
				ContructXmlParamNode(common_config_node, _T("LC_Ratio_4"), m_localContrastPara[i].sw_para_common.LC_Ratio[4]);
				ContructXmlParamNode(common_config_node, _T("LC_Ratio_5"), m_localContrastPara[i].sw_para_common.LC_Ratio[5]);

				ContructXmlParamNode(common_config_node, _T("VarCondEn_0"), m_localContrastPara[i].sw_para_common.VarCondEn[0]);
				ContructXmlParamNode(common_config_node, _T("VarCondEn_1"), m_localContrastPara[i].sw_para_common.VarCondEn[1]);
				ContructXmlParamNode(common_config_node, _T("VarCondEn_2"), m_localContrastPara[i].sw_para_common.VarCondEn[2]);
				ContructXmlParamNode(common_config_node, _T("VarCondEn_3"), m_localContrastPara[i].sw_para_common.VarCondEn[3]);
				ContructXmlParamNode(common_config_node, _T("VarCondEn_4"), m_localContrastPara[i].sw_para_common.VarCondEn[4]);
				ContructXmlParamNode(common_config_node, _T("VarCondEn_5"), m_localContrastPara[i].sw_para_common.VarCondEn[5]);
				ContructXmlParamNode(common_config_node, _T("VarCondEn_6"), m_localContrastPara[i].sw_para_common.VarCondEn[6]);
				ContructXmlParamNode(common_config_node, _T("VarCondEn_7"), m_localContrastPara[i].sw_para_common.VarCondEn[7]);

				ContructXmlParamNode(common_config_node, _T("LC_Factor_0"), m_localContrastPara[i].sw_para_common.LC_Factor[0]);
				ContructXmlParamNode(common_config_node, _T("LC_Factor_1"), m_localContrastPara[i].sw_para_common.LC_Factor[1]);
				ContructXmlParamNode(common_config_node, _T("LC_Factor_2"), m_localContrastPara[i].sw_para_common.LC_Factor[2]);
				ContructXmlParamNode(common_config_node, _T("LC_Factor_3"), m_localContrastPara[i].sw_para_common.LC_Factor[3]);
				ContructXmlParamNode(common_config_node, _T("LC_Factor_4"), m_localContrastPara[i].sw_para_common.LC_Factor[4]);

				ContructXmlParamNode(common_config_node, _T("LC_Filter_Alpha_Temporal"), m_localContrastPara[i].sw_para_common.LC_Filter_Alpha_Temporal);
				ContructXmlParamNode(common_config_node, _T("LC_Filter_Temporal_Diff_Max"), m_localContrastPara[i].sw_para_common.LC_Filter_Temporal_Diff_Max);
				ContructXmlParamNode(common_config_node, _T("LC_Filter_Temporal_Diff_Min"), m_localContrastPara[i].sw_para_common.LC_Filter_Temporal_Diff_Min);

				ContructXmlParamNode(common_config_node, _T("LC_Filter_Alpha_Spatial"), m_localContrastPara[i].sw_para_common.LC_Filter_Alpha_Spatial);
				ContructXmlParamNode(common_config_node, _T("LC_BLK_Spatial_Filter_En"), m_localContrastPara[i].sw_para_common.LC_BLK_Spatial_Filter_En);
				ContructXmlParamNode(common_config_node, _T("LC_BLK_Spatial_Filter_N"), m_localContrastPara[i].sw_para_common.LC_BLK_Spatial_Filter_N);
				ContructXmlParamNode(common_config_node, _T("LC_BLK_Pure_Color_Filter_En"), m_localContrastPara[i].sw_para_common.LC_BLK_Pure_Color_Filter_En);
				ContructXmlParamNode(common_config_node, _T("LC_BLK_Pure_Color_Filter_N"), m_localContrastPara[i].sw_para_common.LC_BLK_Pure_Color_Filter_N);

				ContructXmlParamNode(common_config_node, _T("LC_BLK_Pure_Gain_0"), m_localContrastPara[i].sw_para_common.LC_BLK_Pure_Gain[0]);
				ContructXmlParamNode(common_config_node, _T("LC_BLK_Pure_Gain_1"), m_localContrastPara[i].sw_para_common.LC_BLK_Pure_Gain[1]);
				ContructXmlParamNode(common_config_node, _T("LC_BLK_Pure_Gain_2"), m_localContrastPara[i].sw_para_common.LC_BLK_Pure_Gain[2]);

				ContructXmlParamNode(common_config_node, _T("LC_BLK_Pure_Luma_Th_0"), m_localContrastPara[i].sw_para_common.LC_BLK_Pure_Luma_Th[0]);
				ContructXmlParamNode(common_config_node, _T("LC_BLK_Pure_Luma_Th_1"), m_localContrastPara[i].sw_para_common.LC_BLK_Pure_Luma_Th[1]);
				ContructXmlParamNode(common_config_node, _T("LC_BLK_Pure_Luma_Th_2"), m_localContrastPara[i].sw_para_common.LC_BLK_Pure_Luma_Th[2]);
				ContructXmlParamNode(common_config_node, _T("LC_BLK_Pure_Luma_Th_3"), m_localContrastPara[i].sw_para_common.LC_BLK_Pure_Luma_Th[3]);

				ContructXmlParamNode(common_config_node, _T("LC_BLK_Pure_Color_Degrade_Global_En"), m_localContrastPara[i].sw_para_common.LC_BLK_Pure_Color_Degrade_Global_En);
				ContructXmlParamNode(common_config_node, _T("LC_BLK_Pure_Color_Th_0"), m_localContrastPara[i].sw_para_common.LC_BLK_Pure_Color_Th[0]);
				ContructXmlParamNode(common_config_node, _T("LC_BLK_Pure_Color_Th_1"), m_localContrastPara[i].sw_para_common.LC_BLK_Pure_Color_Th[1]);
				ContructXmlParamNode(common_config_node, _T("LC_BLK_Pure_Color_Global_Alpha_0"), m_localContrastPara[i].sw_para_common.LC_BLK_Pure_Color_Global_Alpha[0]);
				ContructXmlParamNode(common_config_node, _T("LC_BLK_Pure_Color_Global_Alpha_1"), m_localContrastPara[i].sw_para_common.LC_BLK_Pure_Color_Global_Alpha[1]);

				ContructXmlParamNode(common_config_node, _T("Default_Contrast_En"), m_localContrastPara[i].sw_para_common.Default_Contrast_En);
				ContructXmlParamNode(common_config_node, _T("Dark_Th"), m_localContrastPara[i].sw_para_common.Dark_Th);
				ContructXmlParamNode(common_config_node, _T("Bright_Th"), m_localContrastPara[i].sw_para_common.Bright_Th);
				ContructXmlParamNode(common_config_node, _T("Dark_Alpha"), m_localContrastPara[i].sw_para_common.Dark_Alpha);
				ContructXmlParamNode(common_config_node, _T("Bright_Alpha"), m_localContrastPara[i].sw_para_common.Bright_Alpha);

				ContructXmlParamNode(common_config_node, _T("Blk_SC_Detect_En"), m_localContrastPara[i].sw_para_common.Blk_SC_Detect_En);
				ContructXmlParamNode(common_config_node, _T("BLK_Use_Global_Scene_Alpha_En"), m_localContrastPara[i].sw_para_common.BLK_Use_Global_Scene_Alpha_En);
				ContructXmlParamNode(common_config_node, _T("Global_Use_Global_Scene_Alpha_En"), m_localContrastPara[i].sw_para_common.Global_Use_Global_Scene_Alpha_En);
				ContructXmlParamNode(common_config_node, _T("BLK_Brightness_Adj_En"), m_localContrastPara[i].sw_para_common.BLK_Brightness_Adj_En);
				ContructXmlParamNode(common_config_node, _T("Global_Brightness_Adj_En"), m_localContrastPara[i].sw_para_common.Global_Brightness_Adj_en);

				// hw_config -> weak
				ContructXmlParamNode(weak_config_node, _T("Default_Contrast_Alpha0"), m_localContrastPara[i].sw_para_mode[0].Default_Contrast_Alpha[0]);
				ContructXmlParamNode(weak_config_node, _T("Default_Contrast_Alpha1"), m_localContrastPara[i].sw_para_mode[0].Default_Contrast_Alpha[1]);
				ContructXmlParamNode(weak_config_node, _T("Default_Contrast_Alpha2"), m_localContrastPara[i].sw_para_mode[0].Default_Contrast_Alpha[2]);
				ContructXmlParamNode(weak_config_node, _T("Default_Contrast_Alpha3"), m_localContrastPara[i].sw_para_mode[0].Default_Contrast_Alpha[3]);

				ContructXmlParamNode(weak_config_node, _T("BLK_EQ_Strength0"), m_localContrastPara[i].sw_para_mode[0].BLK_EQ_Strength[0]);
				ContructXmlParamNode(weak_config_node, _T("BLK_EQ_Strength1"), m_localContrastPara[i].sw_para_mode[0].BLK_EQ_Strength[1]);
				ContructXmlParamNode(weak_config_node, _T("BLK_EQ_Strength2"), m_localContrastPara[i].sw_para_mode[0].BLK_EQ_Strength[2]);
				ContructXmlParamNode(weak_config_node, _T("BLK_EQ_Strength3"), m_localContrastPara[i].sw_para_mode[0].BLK_EQ_Strength[3]);

				ContructXmlParamNode(weak_config_node, _T("Global_EQ_Strength0"), m_localContrastPara[i].sw_para_mode[0].Global_EQ_Strength[0]);
				ContructXmlParamNode(weak_config_node, _T("Global_EQ_Strength1"), m_localContrastPara[i].sw_para_mode[0].Global_EQ_Strength[1]);
				ContructXmlParamNode(weak_config_node, _T("Global_EQ_Strength2"), m_localContrastPara[i].sw_para_mode[0].Global_EQ_Strength[2]);
				ContructXmlParamNode(weak_config_node, _T("Global_EQ_Strength3"), m_localContrastPara[i].sw_para_mode[0].Global_EQ_Strength[3]);

				// hw_config -> medium
				ContructXmlParamNode(medium_config_node, _T("Default_Contrast_Alpha0"), m_localContrastPara[i].sw_para_mode[1].Default_Contrast_Alpha[0]);
				ContructXmlParamNode(medium_config_node, _T("Default_Contrast_Alpha1"), m_localContrastPara[i].sw_para_mode[1].Default_Contrast_Alpha[1]);
				ContructXmlParamNode(medium_config_node, _T("Default_Contrast_Alpha2"), m_localContrastPara[i].sw_para_mode[1].Default_Contrast_Alpha[2]);
				ContructXmlParamNode(medium_config_node, _T("Default_Contrast_Alpha3"), m_localContrastPara[i].sw_para_mode[1].Default_Contrast_Alpha[3]);

				ContructXmlParamNode(medium_config_node, _T("BLK_EQ_Strength0"), m_localContrastPara[i].sw_para_mode[1].BLK_EQ_Strength[0]);
				ContructXmlParamNode(medium_config_node, _T("BLK_EQ_Strength1"), m_localContrastPara[i].sw_para_mode[1].BLK_EQ_Strength[1]);
				ContructXmlParamNode(medium_config_node, _T("BLK_EQ_Strength2"), m_localContrastPara[i].sw_para_mode[1].BLK_EQ_Strength[2]);
				ContructXmlParamNode(medium_config_node, _T("BLK_EQ_Strength3"), m_localContrastPara[i].sw_para_mode[1].BLK_EQ_Strength[3]);

				ContructXmlParamNode(medium_config_node, _T("Global_EQ_Strength0"), m_localContrastPara[i].sw_para_mode[1].Global_EQ_Strength[0]);
				ContructXmlParamNode(medium_config_node, _T("Global_EQ_Strength1"), m_localContrastPara[i].sw_para_mode[1].Global_EQ_Strength[1]);
				ContructXmlParamNode(medium_config_node, _T("Global_EQ_Strength2"), m_localContrastPara[i].sw_para_mode[1].Global_EQ_Strength[2]);
				ContructXmlParamNode(medium_config_node, _T("Global_EQ_Strength3"), m_localContrastPara[i].sw_para_mode[1].Global_EQ_Strength[3]);

				// hw_config -> strong
				ContructXmlParamNode(strong_config_node, _T("Default_Contrast_Alpha0"), m_localContrastPara[i].sw_para_mode[2].Default_Contrast_Alpha[0]);
				ContructXmlParamNode(strong_config_node, _T("Default_Contrast_Alpha1"), m_localContrastPara[i].sw_para_mode[2].Default_Contrast_Alpha[1]);
				ContructXmlParamNode(strong_config_node, _T("Default_Contrast_Alpha2"), m_localContrastPara[i].sw_para_mode[2].Default_Contrast_Alpha[2]);
				ContructXmlParamNode(strong_config_node, _T("Default_Contrast_Alpha3"), m_localContrastPara[i].sw_para_mode[2].Default_Contrast_Alpha[3]);

				ContructXmlParamNode(strong_config_node, _T("BLK_EQ_Strength0"), m_localContrastPara[i].sw_para_mode[2].BLK_EQ_Strength[0]);
				ContructXmlParamNode(strong_config_node, _T("BLK_EQ_Strength1"), m_localContrastPara[i].sw_para_mode[2].BLK_EQ_Strength[1]);
				ContructXmlParamNode(strong_config_node, _T("BLK_EQ_Strength2"), m_localContrastPara[i].sw_para_mode[2].BLK_EQ_Strength[2]);
				ContructXmlParamNode(strong_config_node, _T("BLK_EQ_Strength3"), m_localContrastPara[i].sw_para_mode[2].BLK_EQ_Strength[3]);

				ContructXmlParamNode(strong_config_node, _T("Global_EQ_Strength0"), m_localContrastPara[i].sw_para_mode[2].Global_EQ_Strength[0]);
				ContructXmlParamNode(strong_config_node, _T("Global_EQ_Strength1"), m_localContrastPara[i].sw_para_mode[2].Global_EQ_Strength[1]);
				ContructXmlParamNode(strong_config_node, _T("Global_EQ_Strength2"), m_localContrastPara[i].sw_para_mode[2].Global_EQ_Strength[2]);
				ContructXmlParamNode(strong_config_node, _T("Global_EQ_Strength3"), m_localContrastPara[i].sw_para_mode[2].Global_EQ_Strength[3]);
			}
		}
	}

	//Save Xml file
	if (!doc.save_file(pathName))
	{
		return FALSE;
	}

	return TRUE;
}

void CLocalContrastDlg::DecontructXmlParamNode(xml_node& node, UINT8& nodeValue) {
	if (!node) {
		return;
	}

	nodeValue = atoi(node.attribute("DecValue").value());

	node = node.next_sibling();
}

void CLocalContrastDlg::DecontructXmlParamNode(xml_node& node, UINT16& nodeValue) {
	if (!node) {
		return;
	}

	nodeValue = atoi(node.attribute("DecValue").value());

	node = node.next_sibling();
}

BOOL CLocalContrastDlg::ImportXml(int nSelection)
{
	char xmlPath[MAX_PATH] = "";
	if (nSelection == 100) {
		CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST, _T("Local Contrast Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
		if (IDOK != dlg.DoModal())
		{
			return FALSE;
		}
		strcpy(xmlPath, dlg.GetPathName().GetBuffer(0));
	}
	else if (nSelection == 101)
	{
		if (g_CFrmConnect->m_bTvConnect)
		{
			char g_szXmldic[MAX_PATH];
			GetExeFilePath(g_szXmldic, "", MAX_PATH);
			_tcscat(g_szXmldic, _T("\\template"));
			CString g_strXmldic(g_szXmldic);
			//system("adb pull /vendor/etc/enhance " + g_strXmldic);

			strcpy(xmlPath, g_szXmldic);
			_tcscat(xmlPath, _T("\\enhance\\local_contrast.xml"));
			if (FILE* file = fopen(xmlPath, "r")) {
				fclose(file);
			}
			else {
				AfxMessageBox("Get TV Local Contrast XML Failed!", MB_ICONERROR);
				return FALSE;
			}
		}
		else
		{
			AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
			return FALSE;
		}
	}

	// 加载解析xml文件，向内存结构体赋值
	USES_CONVERSION;
	xml_document doc;
	if (!doc.load_file(xmlPath)) {
		return FALSE;
	}

	//root
	xml_node root = doc.child("root");

	xml_node enhance = root.first_child();
	m_lcXmlMeta.nMajorVersion = atoi(enhance.attribute("major_version").value());
	enhance = enhance.next_sibling();
	char* ptr;
	m_lcXmlMeta.version = strtoul(enhance.attribute("version").value(), &ptr, 10);

	//input_mapping_table
	xml_node input_mapping_table_node = root.find_child_by_attribute("mode", "Name", "input_mapping_table");

	xml_node paramnode = input_mapping_table_node.first_child();
	// m_bindSource[0].name = paramnode.attribute("DecValue").value();
	m_bindSource[0].tableIndex = atoi(paramnode.attribute("DecValue").value());

	for (int srcidx = 1; srcidx < LOCAL_CONTRAST_SOURCE_NUM; srcidx++)
	{
		paramnode = paramnode.next_sibling();
		m_bindSource[srcidx].tableIndex = atoi(paramnode.attribute("DecValue").value());
	}

	for (int tabIdx = 0; tabIdx < LOCAL_CONTRAST_TABLE_NUM; tabIdx++)
	{
		// table
		xml_node tab = root.find_child_by_attribute("table", "Name", tablist[tabIdx].c_str());

		// ====> hw config mode
		xml_node config_mode = tab.first_child();

		//// common config
		xml_node config_item = config_mode.first_child();

		paramnode = config_item.first_child();

		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.lc_enable);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.lc_bypass);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.lc_bl_zone_hor_num);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.lc_bl_zone_ver_num);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.reg_chroma_prove_en);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.lc_chroma_gain_min);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.lc_chroma_gain_max);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.reg_chroma_prove_x0);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.reg_chroma_prove_x1);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.reg_chroma_prove_s0);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.reg_chroma_prove_s1);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.lc_before_eq);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.decrease_luma_c_enhance_en);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.hist_filter_en);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.hist_filter_num);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.hist_denominator_bit0);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.hist_denominator_bit1);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.hist_denominator_bit2);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.hist_denominator_bit3);

		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[0][0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[0][1]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[0][2]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[0][3]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[0][4]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[0][5]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[0][6]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[0][7]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[0][8]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[0][9]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[0][10]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[0][11]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[0][12]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[0][13]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[0][14]);

		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[1][0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[1][1]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[1][2]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[1][3]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[1][4]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[1][5]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[1][6]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[1][7]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[1][8]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[1][9]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[1][10]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[1][11]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[1][12]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[1][13]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[1][14]);

		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[2][0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[2][1]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[2][2]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[2][3]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[2][4]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[2][5]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[2][6]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[2][7]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[2][8]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[2][9]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[2][10]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[2][11]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[2][12]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[2][13]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[2][14]);

		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[3][0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[3][1]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[3][2]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[3][3]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[3][4]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[3][5]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[3][6]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[3][7]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[3][8]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[3][9]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[3][10]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[3][11]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[3][12]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[3][13]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].hw_para_common.curve_lope.curve_slope[3][14]);

		// leve selected not in xml !!!!!
		m_localContrastPara[tabIdx].reg_luma_level_selected = 0;

		// weak config
		config_item = config_item.next_sibling();
		DecontructXmlParamNode(config_item.first_child(), m_localContrastPara[tabIdx].hw_para_mode[0].reg_luma_level);

		//// medium config
		config_item = config_item.next_sibling();
		DecontructXmlParamNode(config_item.first_child(), m_localContrastPara[tabIdx].hw_para_mode[1].reg_luma_level);

		//// strong config
		config_item = config_item.next_sibling();
		DecontructXmlParamNode(config_item.first_child(), m_localContrastPara[tabIdx].hw_para_mode[2].reg_luma_level);

		// ====> sw config mode
		config_mode = config_mode.next_sibling();

		//// common config
		config_item = config_mode.first_child();

		paramnode = config_item.first_child();
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_Ratio[0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_Ratio[1]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_Ratio[2]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_Ratio[3]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_Ratio[4]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_Ratio[5]);

		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.VarCondEn[0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.VarCondEn[1]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.VarCondEn[2]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.VarCondEn[3]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.VarCondEn[4]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.VarCondEn[5]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.VarCondEn[6]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.VarCondEn[7]);

		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_Factor[0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_Factor[1]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_Factor[2]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_Factor[3]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_Factor[4]);

		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_Filter_Alpha_Temporal);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_Filter_Temporal_Diff_Max);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_Filter_Temporal_Diff_Min);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_Filter_Alpha_Spatial);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_BLK_Spatial_Filter_En);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_BLK_Spatial_Filter_N);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_BLK_Pure_Color_Filter_En);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_BLK_Pure_Color_Filter_N);

		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_BLK_Pure_Gain[0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_BLK_Pure_Gain[1]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_BLK_Pure_Gain[2]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_BLK_Pure_Luma_Th[0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_BLK_Pure_Luma_Th[1]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_BLK_Pure_Luma_Th[2]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_BLK_Pure_Luma_Th[3]);

		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_BLK_Pure_Color_Degrade_Global_En);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_BLK_Pure_Color_Th[0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_BLK_Pure_Color_Th[1]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_BLK_Pure_Color_Global_Alpha[0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.LC_BLK_Pure_Color_Global_Alpha[1]);

		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.Default_Contrast_En);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.Dark_Th);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.Bright_Th);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.Dark_Alpha);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.Bright_Alpha);

		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.Blk_SC_Detect_En);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.BLK_Use_Global_Scene_Alpha_En);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.Global_Use_Global_Scene_Alpha_En);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.BLK_Brightness_Adj_En);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_common.Global_Brightness_Adj_en);

		//// weak config
		config_item = config_item.next_sibling();

		paramnode = config_item.first_child();
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[0].Default_Contrast_Alpha[0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[0].Default_Contrast_Alpha[1]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[0].Default_Contrast_Alpha[2]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[0].Default_Contrast_Alpha[3]);

		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[0].BLK_EQ_Strength[0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[0].BLK_EQ_Strength[1]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[0].BLK_EQ_Strength[2]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[0].BLK_EQ_Strength[3]);

		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[0].Global_EQ_Strength[0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[0].Global_EQ_Strength[1]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[0].Global_EQ_Strength[2]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[0].Global_EQ_Strength[3]);

		//// medium config
		config_item = config_item.next_sibling();

		paramnode = config_item.first_child();
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[1].Default_Contrast_Alpha[0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[1].Default_Contrast_Alpha[1]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[1].Default_Contrast_Alpha[2]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[1].Default_Contrast_Alpha[3]);

		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[1].BLK_EQ_Strength[0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[1].BLK_EQ_Strength[1]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[1].BLK_EQ_Strength[2]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[1].BLK_EQ_Strength[3]);

		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[1].Global_EQ_Strength[0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[1].Global_EQ_Strength[1]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[1].Global_EQ_Strength[2]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[1].Global_EQ_Strength[3]);

		//// strong config
		config_item = config_item.next_sibling();

		paramnode = config_item.first_child();
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[2].Default_Contrast_Alpha[0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[2].Default_Contrast_Alpha[1]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[2].Default_Contrast_Alpha[2]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[2].Default_Contrast_Alpha[3]);

		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[2].BLK_EQ_Strength[0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[2].BLK_EQ_Strength[1]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[2].BLK_EQ_Strength[2]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[2].BLK_EQ_Strength[3]);

		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[2].Global_EQ_Strength[0]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[2].Global_EQ_Strength[1]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[2].Global_EQ_Strength[2]);
		DecontructXmlParamNode(paramnode, m_localContrastPara[tabIdx].sw_para_mode[2].Global_EQ_Strength[3]);
	}

	return TRUE;
}

void CLocalContrastDlg::OnClickedCheckSync()
{
	// TODO: 在此添加控件通知处理程序代码
	m_lcSync = ((CButton*)GetDlgItem(IDC_CHECK_SYNC))->GetCheck();
}

int CLocalContrastDlg::GetSyncDelegate()
{
	return m_lcSync;
}

void CLocalContrastDlg::SetValueDelegate()
{
	// 相当于点击Set Value按钮
	OnClickedBtnSetValue();
}

void CLocalContrastDlg::OnClickedButtonNrWritexml()
{
	// TODO: 在此添加控件通知处理程序代码
	if (g_bThreadRunning) {
		AfxMessageBox("Background thread is running, try again later.", MB_ICONERROR);
		return;
	}

	if (!g_CFrmConnect->m_bTvConnect) {
		AfxMessageBox("Please check TV is connected.", MB_ICONERROR);
		return;
	}

	TCHAR xmlPath[MAX_PATH] = {};
	if (!GetExeFilePath(xmlPath, _T("local_contrast.xml"), MAX_PATH))
	{
		AfxMessageBox("Get xml path Failed.", MB_ICONERROR);
		return;
	}

	if (!SaveXmlToLocal(xmlPath))
	{
		CString msg;
		msg.Format(_T("Save xml file Failed, path: %s"), xmlPath);
		AfxMessageBox(msg, MB_ICONERROR);
		return;
	}

	// 执行命令push xml
	CString pushXmlCmd;
	pushXmlCmd.Format(_T("adb push \"%s\" /data/local_contrast.xml"), xmlPath);

	CString cmds[] = {
		_T("adb root") ,
		_T("adb shell setenforce 0"),
		_T("adb remount"),
		pushXmlCmd,
		_T("adb shell sync"),
		_T("adb shell setprop debug.localcontrast.xmlread 1"),
		_T("adb shell sync")
	};

	for (int i = 0; i < sizeof(cmds) / sizeof(cmds[0]); i++)
	{
		if (DEBUG)
		{
			CString logMsg;
			logMsg.Format(_T("Exec cmd: %s"), cmds[i]);
			CAppLogger::WriteLine(logMsg);
		}

		int ret = system(cmds[i]);
		if (ret != 0) {
			CString msg;
			msg.Format(_T("Execute cmd Failed: %s"), cmds[i]);
			AfxMessageBox(msg, MB_ICONERROR);
			return;
		}
	}

	AfxMessageBox(_T("Write xml Succeeded!"), MB_ICONINFORMATION);
}
