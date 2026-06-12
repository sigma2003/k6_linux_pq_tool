// LocalConstrast\CLocalContrastChromaProveDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "..\ColorAdjustTool.h"
#include "afxdialogex.h"
#include "CLocalContrastChromaProveDlg.h"

namespace LocalContrastChromaProve {

	double RatioMapping(int t, int chromaX0, int chromaX1, int chromaGainMin, int chromaGainMax, int chromaS1)
	{
		double gainOut = 0;

		if (t <= chromaX0)
		{
			gainOut = chromaGainMin;
		}
		else if (t <= chromaX1)
		{
			gainOut = chromaGainMin + 1.0 * chromaS1 * (chromaGainMax - chromaGainMin) * (t - chromaX0) / (chromaX1 - chromaX0);
		}
		else
		{
			gainOut = chromaGainMax;
		}

		if (gainOut < chromaGainMin) {
			gainOut = chromaGainMin;
		}
		else if (gainOut > chromaGainMax)
		{
			gainOut = chromaGainMax;
		}

		return gainOut + INT_ONE;
	}

	void GraphPointConstrain(int dragIndex, int proposedX, int proposedY, std::vector<XYChartPoint>& points) {

		if (dragIndex < 0 || dragIndex >= static_cast<int>(points.size()))
		{
			return;
		}

		// 该场景有两个点，纵坐标不能修改
		int x0 = points[0].x;
		int x1 = points[1].x;

		if (dragIndex == 0) {
			x0 = proposedX;
		}
		else if (dragIndex == 1) {
			x1 = proposedX;
		}
		else {
			// 不应该出现
			return;
		}

		// 0<= lc_chroma_prove_x0 < lc_chroma_prove_x1 <= 1024
		if (x0 >= x1)
		{
			if (dragIndex == 0)
			{
				x0 = x1 - 1;
			}
			else
			{
				x1 = x0 + 1;
			}
		}
		if (x0 < 0)
		{
			x0 = 0;
		}
		if (x1 > 1024)
		{
			x1 = 1024;
		}

		points[0].x = x0;
		points[1].x = x1;
	}
}

// CLocalContrastChromaProveDlg 对话框

IMPLEMENT_DYNAMIC(CLocalContrastChromaProveDlg, CDialogEx)

CLocalContrastChromaProveDlg::CLocalContrastChromaProveDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_LOCAL_CONTRAST_CHROMA_PROVE, pParent)
{

}

CLocalContrastChromaProveDlg::~CLocalContrastChromaProveDlg()
{
}

void CLocalContrastChromaProveDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_LOCAL_CONSTRAST_CHROMA_PROVE_CURVE, m_curveChromaProve);
}


BEGIN_MESSAGE_MAP(CLocalContrastChromaProveDlg, CDialogEx)
	ON_WM_HSCROLL()
	ON_CBN_SELCHANGE(IDC_COMBO_LOCAL_CONTRAST_REG_LUMA_LEVEL_SELECTED, &CLocalContrastChromaProveDlg::OnSelchangeComboLocalContrastRegLumaLevelSelected)
END_MESSAGE_MAP()


// CLocalContrastChromaProveDlg 消息处理程序

BOOL CLocalContrastChromaProveDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化	
	UpdateUi();

	/* 图形相关设置 */
	m_curveChromaProve.SetXAxisMinValue(BIT_10_MIN);
	m_curveChromaProve.SetXAxisMaxValue(INT_ONE);
	m_curveChromaProve.SetXAxisStep(256);

	m_curveChromaProve.SetYAxisMinValue(0);
	m_curveChromaProve.SetYAxisMaxValue(200);
	m_curveChromaProve.SetYAxisStep(25);

	m_curveChromaProve.SetYAxisDisplayScale(m_chromaGraphScale);

	int defaultY0 = CalcGraphY(chromaX0);
	int defaultY1 = CalcGraphY(chromaX1);
	std::vector<XYChartPoint> pts = { {chromaX0, defaultY0}, {chromaX1, defaultY1 } };
	m_curveChromaProve.SetData(pts);

	// 启用延长线
	m_curveChromaProve.SetEnableExtensionLine(true);

	// 注册数据点约束回调
	m_curveChromaProve.SetOnPointDragConstrain(LocalContrastChromaProve::GraphPointConstrain);

	// 注册数据点变动回调
	m_curveChromaProve.SetOnPointChanged([this](int index, int x, int y)
		{
			GraphPointChanged(index, x, y);
		}

		/* 图形相关设置 */
	);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

/// <summary>
/// 更新UI，不包括Graph图形
/// </summary>
void CLocalContrastChromaProveDlg::UpdateUi() {
	// 复选框
	((CButton*)GetDlgItem(IDC_CHECK_LOCAL_CONTRAST_REG_LOCAL_CONTRAST_ENABLE))->SetCheck(m_pLocalContrastPara->hw_para_common.lc_enable);
	((CButton*)GetDlgItem(IDC_CHECK_LOCAL_CONTRAST_REG_LOCAL_CONTRAST_BYPASS))->SetCheck(m_pLocalContrastPara->hw_para_common.lc_bypass);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_REG_BL_ZONE_HOR_NUM))->SetScrollRange(BIT_5_MIN, BIT_5_MAX, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_REG_BL_ZONE_HOR_NUM))->SetScrollPos(m_pLocalContrastPara->hw_para_common.lc_bl_zone_hor_num, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_REG_BL_ZONE_HOR_NUM))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_REG_BL_ZONE_HOR_NUM, m_pLocalContrastPara->hw_para_common.lc_bl_zone_hor_num);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_REG_BL_ZONE_VER_NUM))->SetScrollRange(BIT_4_MIN, BIT_4_MAX, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_REG_BL_ZONE_VER_NUM))->SetScrollPos(m_pLocalContrastPara->hw_para_common.lc_bl_zone_ver_num, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_REG_BL_ZONE_VER_NUM))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_REG_BL_ZONE_VER_NUM, m_pLocalContrastPara->hw_para_common.lc_bl_zone_ver_num);

	// 下拉框，选择Reg Luma Level级别，XML文件无该字段。界面上，0: 关闭，1: weak，2: medium，3: strong。XML数组没有关闭这个维度
	{
		int comboList[] = { 0, 1, 2, 3 };
		CString comboNameList[] = { _T("close"), _T("weak"), _T("medium"), _T("strong") };
		CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_LOCAL_CONTRAST_REG_LUMA_LEVEL_SELECTED);
		pCombo->ResetContent();

		for (int i = 0; i < 4; i++)
		{
			CString comboItem;
			comboItem.Format("%d:%s", comboList[i], comboNameList[i]);
			pCombo->AddString(comboItem);
		}

		if (m_pLocalContrastPara->reg_luma_level_selected < 4)
		{
			pCombo->SetCurSel(m_pLocalContrastPara->reg_luma_level_selected);
		}
	}

	// 滑动条
	if (m_pLocalContrastPara->reg_luma_level_selected < 4)
	{
		// weak/medium/strong 用一个滑动条可视化
		UpdateRegLumaLevel();
	}

	// 复选框
	((CButton*)GetDlgItem(IDC_CHECK_LOCAL_CONTRAST_CHROMA_PROVE_EN))->SetCheck(m_pLocalContrastPara->hw_para_common.reg_chroma_prove_en);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_CHROMA_GAIN_MIN))->SetScrollRange(BIT_10_MIN, BIT_10_MAX, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_CHROMA_GAIN_MIN))->SetScrollPos(m_pLocalContrastPara->hw_para_common.lc_chroma_gain_min, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_CHROMA_GAIN_MIN))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_CHROMA_GAIN_MIN, m_pLocalContrastPara->hw_para_common.lc_chroma_gain_min);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_CHROMA_GAIN_MAX))->SetScrollRange(BIT_10_MIN, BIT_10_MAX, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_CHROMA_GAIN_MAX))->SetScrollPos(m_pLocalContrastPara->hw_para_common.lc_chroma_gain_max, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_CHROMA_GAIN_MAX))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_CHROMA_GAIN_MAX, m_pLocalContrastPara->hw_para_common.lc_chroma_gain_max);

	// 滑动条，X0和X1
	UpdateX();

	// 滚动条，S0
	UpdateS0();

	// 滚动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_CHROMA_PROVE_S1))->SetScrollRange(BIT_4_MIN, BIT_4_MAX, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_CHROMA_PROVE_S1))->SetScrollPos(m_pLocalContrastPara->hw_para_common.reg_chroma_prove_s1, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_CHROMA_PROVE_S1))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_CHROMA_PROVE_S1, m_pLocalContrastPara->hw_para_common.reg_chroma_prove_s1);

	// 复选框
	((CButton*)GetDlgItem(IDC_CHECK_LOCAL_CONTRAST_REG_LC_BEFORE_EQ))->SetCheck(m_pLocalContrastPara->hw_para_common.lc_before_eq);
	((CButton*)GetDlgItem(IDC_CHECK_LOCAL_CONTRAST_REG_DEC_LUMA_ENHANCE_C_EN))->SetCheck(m_pLocalContrastPara->hw_para_common.decrease_luma_c_enhance_en);
	((CButton*)GetDlgItem(IDC_CHECK_LOCAL_CONTRAST_HIST_FILTER_EN))->SetCheck(m_pLocalContrastPara->hw_para_common.hist_filter_en);

	// 下拉框
	int comboList[] = { 0, 1 };
	CString comboNameList[] = { _T("[1 2 1]"), _T("[1 1 1 1]") };
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_LOCAL_CONTRAST_HIST_FILTER_NUM);
	pCombo->ResetContent();

	int defaultIdx = -1;
	for (int i = 0; i < sizeof(comboList) / sizeof(comboList[0]); i++) {
		CString comboItem;
		comboItem.Format("%d:%s", comboList[i], comboNameList[i]);
		pCombo->AddString(comboItem);

		if (comboList[i] == m_pLocalContrastPara->hw_para_common.hist_filter_num) {
			defaultIdx = i;
		}
	}

	if (defaultIdx != -1) {
		pCombo->SetCurSel(defaultIdx);
	}

	// 滚动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT0))->SetScrollRange(BIT_4_MIN, BIT_4_MAX, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT0))->SetScrollPos(m_pLocalContrastPara->hw_para_common.hist_denominator_bit0, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT0))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT0, m_pLocalContrastPara->hw_para_common.hist_denominator_bit0);

	// 滚动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT1))->SetScrollRange(BIT_4_MIN, BIT_4_MAX, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT1))->SetScrollPos(m_pLocalContrastPara->hw_para_common.hist_denominator_bit1, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT1))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT1, m_pLocalContrastPara->hw_para_common.hist_denominator_bit1);

	// 滚动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT2))->SetScrollRange(BIT_4_MIN, BIT_4_MAX, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT2))->SetScrollPos(m_pLocalContrastPara->hw_para_common.hist_denominator_bit2, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT2))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT2, m_pLocalContrastPara->hw_para_common.hist_denominator_bit2);

	// 滚动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT3))->SetScrollRange(BIT_4_MIN, BIT_4_MAX, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT3))->SetScrollPos(m_pLocalContrastPara->hw_para_common.hist_denominator_bit3, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT3))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT3, m_pLocalContrastPara->hw_para_common.hist_denominator_bit3);
}

void CLocalContrastChromaProveDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	int iPos = pScrollBar->GetScrollPos();

	switch (nSBCode) {
	case SB_LINERIGHT:
		iPos += 1;
		break;
	case SB_LINELEFT:
		iPos -= 1;
		break;
	case SB_PAGERIGHT:
		iPos += 3;
		break;
	case SB_PAGELEFT:
		iPos -= 3;
		break;
	case SB_THUMBTRACK:
		iPos = nPos;
		break;
	case SB_ENDSCROLL:
		CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
		return;
	}

	switch (pScrollBar->GetDlgCtrlID())
	{
	case IDC_SCROLLBAR_LOCAL_CONTRAST_REG_BL_ZONE_HOR_NUM:
		LIMIT_RANGE(iPos, BIT_5_MIN, BIT_5_MAX);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_REG_BL_ZONE_HOR_NUM, iPos);
		m_pLocalContrastPara->hw_para_common.lc_bl_zone_hor_num = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_REG_BL_ZONE_VER_NUM:
		LIMIT_RANGE(iPos, BIT_4_MIN, BIT_4_MAX);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_REG_BL_ZONE_VER_NUM, iPos);
		m_pLocalContrastPara->hw_para_common.lc_bl_zone_ver_num = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_REG_LUMA_LEVEL0:
		LIMIT_RANGE(iPos, BIT_10_MIN, BIT_10_MAX);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_REG_LUMA_LEVEL0, iPos);
		if (m_pLocalContrastPara->reg_luma_level_selected >= 1 && m_pLocalContrastPara->reg_luma_level_selected <= 3)
		{
			m_pLocalContrastPara->hw_para_mode[m_pLocalContrastPara->reg_luma_level_selected - 1].reg_luma_level = iPos;
		}
		else
		{
			CString msg;
			msg.Format("Reg luma level selected must be between 1 and 3, current value %d\n", m_pLocalContrastPara->reg_luma_level_selected);
			AfxMessageBox(msg, MB_ICONERROR);

			CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
			return;
		}
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_CHROMA_GAIN_MIN:
		LIMIT_RANGE(iPos, BIT_10_MIN, BIT_10_MAX);

		if (iPos > m_pLocalContrastPara->hw_para_common.lc_chroma_gain_max) {
			iPos = m_pLocalContrastPara->hw_para_common.lc_chroma_gain_max;
		}

		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_CHROMA_GAIN_MIN, iPos);
		m_pLocalContrastPara->hw_para_common.lc_chroma_gain_min = iPos;
		break;
	case IDC_SCROLLBAR_LOCAL_CONTRAST_CHROMA_GAIN_MAX:
		LIMIT_RANGE(iPos, BIT_10_MIN, BIT_10_MAX);

		if (iPos < m_pLocalContrastPara->hw_para_common.lc_chroma_gain_min) {
			iPos = m_pLocalContrastPara->hw_para_common.lc_chroma_gain_min;
		}

		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_CHROMA_GAIN_MAX, iPos);
		m_pLocalContrastPara->hw_para_common.lc_chroma_gain_max = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_CHROMA_PROVE_X0:
		LIMIT_RANGE(iPos, BIT_10_MIN, BIT_10_MAX);

		if (iPos >= m_pLocalContrastPara->hw_para_common.reg_chroma_prove_x1) {
			iPos = m_pLocalContrastPara->hw_para_common.reg_chroma_prove_x1 - 1;
		}

		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_CHROMA_PROVE_X0, iPos);
		m_pLocalContrastPara->hw_para_common.reg_chroma_prove_x0 = iPos;

		// 计算S0
		m_pLocalContrastPara->hw_para_common.reg_chroma_prove_s0 = CalcChromaProveS0();
		UpdateS0();

		UpdateGraph();

		break;
	case IDC_SCROLLBAR_LOCAL_CONTRAST_CHROMA_PROVE_X1:
		LIMIT_RANGE(iPos, BIT_10_MIN, BIT_10_MAX);

		if (iPos <= m_pLocalContrastPara->hw_para_common.reg_chroma_prove_x0) {
			iPos = m_pLocalContrastPara->hw_para_common.reg_chroma_prove_x0 + 1;
		}

		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_CHROMA_PROVE_X1, iPos);
		m_pLocalContrastPara->hw_para_common.reg_chroma_prove_x1 = iPos;

		// 计算S0
		m_pLocalContrastPara->hw_para_common.reg_chroma_prove_s0 = CalcChromaProveS0();
		UpdateS0();

		UpdateGraph();

		break;

		// case IDC_SCROLLBAR_LOCAL_CONTRAST_CHROMA_PROVE_S0: // 计算结果，不受用户控制

	case IDC_SCROLLBAR_LOCAL_CONTRAST_CHROMA_PROVE_S1:
		LIMIT_RANGE(iPos, BIT_4_MIN, BIT_4_MAX);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_CHROMA_PROVE_S1, iPos);
		m_pLocalContrastPara->hw_para_common.reg_chroma_prove_s1 = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT0:
		LIMIT_RANGE(iPos, BIT_4_MIN, BIT_4_MAX);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT0, iPos);
		m_pLocalContrastPara->hw_para_common.hist_denominator_bit0 = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT1:
		LIMIT_RANGE(iPos, BIT_4_MIN, BIT_4_MAX);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT1, iPos);
		m_pLocalContrastPara->hw_para_common.hist_denominator_bit1 = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT2:
		LIMIT_RANGE(iPos, BIT_4_MIN, BIT_4_MAX);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT2, iPos);
		m_pLocalContrastPara->hw_para_common.hist_denominator_bit2 = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT3:
		LIMIT_RANGE(iPos, BIT_4_MIN, BIT_4_MAX);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_HIST_DENOMINATOR_BIT3, iPos);
		m_pLocalContrastPara->hw_para_common.hist_denominator_bit3 = iPos;
		break;

	default:
		CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
		return;
	}

	pScrollBar->SetScrollPos(iPos);

	// 调用主Dialog的函数，自动Set Value
	if (m_lcDlgDelegate->GetSyncDelegate()) {
		m_lcDlgDelegate->SetValueDelegate();
	}

	CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CLocalContrastChromaProveDlg::setMemory(LocalContrastPara* pLocalContrastPara) {
	m_pLocalContrastPara = pLocalContrastPara;
}

BOOL CLocalContrastChromaProveDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 在此添加专用代码和/或调用基类
	if (pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN))
		return TRUE;
	else
		return CDialogEx::PreTranslateMessage(pMsg);
}

/// <summary>
/// 计算S0，MIN(1023, int (2^15 /( chroma_prove_x1- chroma_prove_x0)))
/// </summary>
/// <returns></returns>
UINT16 CLocalContrastChromaProveDlg::CalcChromaProveS0()
{
	UINT16 x0 = m_pLocalContrastPara->hw_para_common.reg_chroma_prove_x0;
	UINT16 x1 = m_pLocalContrastPara->hw_para_common.reg_chroma_prove_x1;

	// lc_chroma_prove_s = MIN(1023, int (2^15 /( chroma_prove_x1- chroma_prove_x0)))
	return min(1023, 32768 / (x1 - x0));
}

/// <summary>
/// 只更新X0和X1
/// </summary>
void CLocalContrastChromaProveDlg::UpdateX()
{
	// 滚动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_CHROMA_PROVE_X0))->SetScrollRange(BIT_10_MIN, BIT_10_MAX, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_CHROMA_PROVE_X0))->SetScrollPos(m_pLocalContrastPara->hw_para_common.reg_chroma_prove_x0, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_CHROMA_PROVE_X0))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_CHROMA_PROVE_X0, m_pLocalContrastPara->hw_para_common.reg_chroma_prove_x0);

	// 滚动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_CHROMA_PROVE_X1))->SetScrollRange(BIT_10_MIN, BIT_10_MAX, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_CHROMA_PROVE_X1))->SetScrollPos(m_pLocalContrastPara->hw_para_common.reg_chroma_prove_x1, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_CHROMA_PROVE_X1))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_CHROMA_PROVE_X1, m_pLocalContrastPara->hw_para_common.reg_chroma_prove_x1);
}

/// <summary>
/// 只更新S0控件
/// </summary>
void CLocalContrastChromaProveDlg::UpdateS0()
{
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_CHROMA_PROVE_S0))->SetScrollRange(BIT_10_MIN, BIT_10_MAX, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_CHROMA_PROVE_S0))->SetScrollPos(m_pLocalContrastPara->hw_para_common.reg_chroma_prove_s0, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_CHROMA_PROVE_S0))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_CHROMA_PROVE_S0, m_pLocalContrastPara->hw_para_common.reg_chroma_prove_s0);
}

BOOL CLocalContrastChromaProveDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
	// TODO: 在此添加专用代码和/或调用基类
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
	case CBN_SELCHANGE: // 下拉框选择变化
		if (nCtrlID == IDC_COMBO_LOCAL_CONTRAST_HIST_FILTER_NUM)
		{
			m_pLocalContrastPara->hw_para_common.hist_filter_num = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else
		{
			return CDialogEx::OnCommand(wParam, lParam);
		}
		break;
	case BN_CLICKED: // 按钮点击
		if (nCtrlID == IDC_CHECK_LOCAL_CONTRAST_REG_LOCAL_CONTRAST_ENABLE) {
			m_pLocalContrastPara->hw_para_common.lc_enable = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_LOCAL_CONTRAST_REG_LOCAL_CONTRAST_BYPASS) {
			m_pLocalContrastPara->hw_para_common.lc_bypass = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_LOCAL_CONTRAST_CHROMA_PROVE_EN) {
			m_pLocalContrastPara->hw_para_common.reg_chroma_prove_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_LOCAL_CONTRAST_REG_LC_BEFORE_EQ) {
			m_pLocalContrastPara->hw_para_common.lc_before_eq = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_LOCAL_CONTRAST_REG_DEC_LUMA_ENHANCE_C_EN) {
			m_pLocalContrastPara->hw_para_common.decrease_luma_c_enhance_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_LOCAL_CONTRAST_HIST_FILTER_EN) {
			m_pLocalContrastPara->hw_para_common.hist_filter_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else
		{
			return CDialogEx::OnCommand(wParam, lParam);
		}
		break;
	default:
		return CDialogEx::OnCommand(wParam, lParam);
	}

	// 调用主Dialog的函数，自动Set Value
	if (m_lcDlgDelegate->GetSyncDelegate()) {
		m_lcDlgDelegate->SetValueDelegate();
	}

	return CDialogEx::OnCommand(wParam, lParam);
}

void CLocalContrastChromaProveDlg::GraphPointChanged(int index, int x, int y) {
	if (index == 0) {
		// X0
		m_pLocalContrastPara->hw_para_common.reg_chroma_prove_x0 = x;
	}
	else if (index == 1)
	{
		// X1
		m_pLocalContrastPara->hw_para_common.reg_chroma_prove_x1 = x;
	}
	UpdateX();

	// S0
	m_pLocalContrastPara->hw_para_common.reg_chroma_prove_s0 = CalcChromaProveS0();
	UpdateS0();
}

/// <summary>
/// 只更新Graph图形
/// </summary>
void CLocalContrastChromaProveDlg::UpdateGraph() {
	int x0 = m_pLocalContrastPara->hw_para_common.reg_chroma_prove_x0;
	int y0 = m_curveChromaProve.GetPoint(0).y;
	m_curveChromaProve.SetPoint(0, x0, y0, false);

	int x1 = m_pLocalContrastPara->hw_para_common.reg_chroma_prove_x1;
	int y1 = m_curveChromaProve.GetPoint(1).y;
	m_curveChromaProve.SetPoint(1, x1, y1, false);
}

void CLocalContrastChromaProveDlg::SetLCDlgDelegate(ILCDlgDelegate* pDlg)
{
	m_lcDlgDelegate = pDlg;
}

void CLocalContrastChromaProveDlg::OnSelchangeComboLocalContrastRegLumaLevelSelected()
{
	// TODO: 在此添加控件通知处理程序代码
	m_pLocalContrastPara->reg_luma_level_selected = ((CComboBox*)GetDlgItem(IDC_COMBO_LOCAL_CONTRAST_REG_LUMA_LEVEL_SELECTED))->GetCurSel();

	UpdateRegLumaLevel();

}

void CLocalContrastChromaProveDlg::UpdateRegLumaLevel()
{
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_REG_LUMA_LEVEL0))->SetScrollRange(BIT_10_MIN, BIT_10_MAX, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_REG_LUMA_LEVEL0))->SetReadOnly(TRUE);

	int regLumaLevelSelected = m_pLocalContrastPara->reg_luma_level_selected;
	if (regLumaLevelSelected == 0) {
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_REG_LUMA_LEVEL0))->EnableWindow(FALSE);
		return;
	}

	if (regLumaLevelSelected < 1 || regLumaLevelSelected > 3)
	{
		CString msg;
		msg.Format("Reg luma level selected must be between 1 and 3, current value %d\n", regLumaLevelSelected);
		AfxMessageBox(msg, MB_ICONERROR);
		return;
	}

	UINT16 levelValue = m_pLocalContrastPara->hw_para_mode[regLumaLevelSelected - 1].reg_luma_level;
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_REG_LUMA_LEVEL0))->EnableWindow(TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_REG_LUMA_LEVEL0))->SetScrollPos(levelValue, TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_REG_LUMA_LEVEL0, levelValue);
}

int CLocalContrastChromaProveDlg::CalcGraphY(int x)
{
	double y = LocalContrastChromaProve::RatioMapping(x, chromaX0, chromaX1, chromaGainMin, chromaGainMax, chromaS1);

	return round(1.0 * y * m_chromaGraphScale / INT_ONE);
}