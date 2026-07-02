// LocalConstrast\CLocalContrastPureLumaDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "..\ColorAdjustTool.h"
#include "afxdialogex.h"
#include "CLocalContrastPureLumaDlg.h"

namespace LocalContrastPureLuma {
	/// <summary>
	/// X轴约束关系：0 <= th0 < th1 < th2 < th3 <= 256
	/// Y轴约束关系：0 <= gain0 < gain1 < gain2 <= 256，和默认值逻辑对不上，暂时不加。th1和th2的Y轴都是gain1，加这个条件
	/// </summary>
	/// <param name="dragIndex"></param>
	/// <param name="proposedX"></param>
	/// <param name="proposedY"></param>
	/// <param name="points"></param>
	void GraphPointConstrain(int dragIndex, int proposedX, int proposedY, std::vector<XYChartPoint>& points)
	{
		if (dragIndex < 0 || dragIndex >= static_cast<int>(points.size()) || static_cast<int>(points.size()) != 4)
		{
			return;
		}

		// 首尾追加边界元素，便于计算
		std::vector<XYChartPoint> tempPoints(6);
		for (int i = 0; i < 6; i++) {
			if (i == 0) {
				// 正常值可以取到0，边界用-1
				tempPoints[i].x = -1;
				tempPoints[i].y = -1;
				continue;
			}

			if (i == 5) {
				// 正常值可以取到256，边界用257
				tempPoints[i].x = 257;
				tempPoints[i].y = 257;
				continue;
			}

			tempPoints[i].x = points[i - 1].x;
			tempPoints[i].y = points[i - 1].y;

			if (i == dragIndex + 1)
			{
				tempPoints[i].x = proposedX;
				tempPoints[i].y = proposedY;
			}
		}

		// 只计算本次变化的数据点
		int realIndex = dragIndex + 1;

		int curX = tempPoints[realIndex].x; // 拖动的X
		int curY = tempPoints[realIndex].y; // 拖动的Y

		int beforeX = tempPoints[realIndex - 1].x;
		int beforeY = tempPoints[realIndex - 1].y;

		int afterX = tempPoints[realIndex + 1].x;
		int afterY = tempPoints[realIndex + 1].y;

		// 保证beforeX < curX < afterX，同时保证了范围在[0, 256]
		if (curX <= beforeX) {
			curX = beforeX + 1;
		}

		if (curX >= afterX) {
			curX = afterX - 1;
		}

		// 保证 0 <= curY <= 256
		if (curY < 0) {
			curY = 0;
		}

		if (curY > 256) {
			curY = 256;
		}

		// 保证原来th1和th2的纵坐标相同，此时realIndex是2和3
		if (realIndex == 2)
		{
			// 后面的Y一起动
			afterY = curY;
		}
		else if (realIndex == 3)
		{
			// 前面的Y一起动
			beforeY = curY;
		}

		tempPoints[realIndex].x = curX;
		tempPoints[realIndex].y = curY;
		// tempPoints[realIndex - 1].x = beforeX;
		tempPoints[realIndex - 1].y = beforeY;
		// tempPoints[realIndex + 1].x = afterX;
		tempPoints[realIndex + 1].y = afterY;

		// 拷贝计算结果到原数组
		for (int i = 0; i < 4; i++)
		{
			points[i].x = tempPoints[i + 1].x;
			points[i].y = tempPoints[i + 1].y;
		}
	}
}

// CLocalContrastPureLumaDlg 对话框

IMPLEMENT_DYNAMIC(CLocalContrastPureLumaDlg, CDialogEx)

CLocalContrastPureLumaDlg::CLocalContrastPureLumaDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_LOCAL_CONTRAST_PURE_LUMA, pParent)
{

}

CLocalContrastPureLumaDlg::~CLocalContrastPureLumaDlg()
{
}

void CLocalContrastPureLumaDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_CURVE, m_curvePureLuma);
}


BEGIN_MESSAGE_MAP(CLocalContrastPureLumaDlg, CDialogEx)
	ON_WM_HSCROLL()
	ON_CBN_SELCHANGE(IDC_COMBO_LOCAL_CONTRAST_SW_CONFIG, &CLocalContrastPureLumaDlg::OnSelchangeComboLocalContrastSwConfig)
END_MESSAGE_MAP()


// CLocalContrastPureLumaDlg 消息处理程序

BOOL CLocalContrastPureLumaDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	UpdateUi();

	/* 图形相关设置 */
	m_curvePureLuma.SetXAxisMinValue(NUM_0);
	m_curvePureLuma.SetXAxisMaxValue(NUM_256);
	m_curvePureLuma.SetXAxisStep(32);

	m_curvePureLuma.SetYAxisMinValue(NUM_0);
	m_curvePureLuma.SetYAxisMaxValue(NUM_256 * 2);
	m_curvePureLuma.SetYAxisStep(NUM_256);

	std::vector<XYChartPoint> pts = { {30,0},{70, 256},{130, 256},{170, 0} };
	m_curvePureLuma.SetData(pts);

	// 注册数据点约束回调
	m_curvePureLuma.SetOnPointDragConstrain(LocalContrastPureLuma::GraphPointConstrain);

	// 注册数据点变动回调
	m_curvePureLuma.SetOnPointChanged([this](int index, int x, int y)
		{
			GraphPointChanged(index, x, y);
		}
	);

	/* 图形相关设置 */

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void CLocalContrastPureLumaDlg::setMemory(LocalContrastPara* pLocalContrastPara)
{
	m_pLocalContrastPara = pLocalContrastPara;
}

/// <summary>
/// 更新UI界面，除了Graph图形
/// </summary>
void CLocalContrastPureLumaDlg::UpdateUi()
{
	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_FILTER_PLPHA_TEMPORAL))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_FILTER_PLPHA_TEMPORAL))->SetScrollPos(m_pLocalContrastPara->sw_para_common.LC_Filter_Alpha_Temporal, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_LC_FILTER_PLPHA_TEMPORAL))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_FILTER_PLPHA_TEMPORAL, m_pLocalContrastPara->sw_para_common.LC_Filter_Alpha_Temporal);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_FILTER_TEMPORAL_DIFF_MAX))->SetScrollRange(NUM_0, NUM_128, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_FILTER_TEMPORAL_DIFF_MAX))->SetScrollPos(m_pLocalContrastPara->sw_para_common.LC_Filter_Temporal_Diff_Max, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_LC_FILTER_TEMPORAL_DIFF_MAX))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_FILTER_TEMPORAL_DIFF_MAX, m_pLocalContrastPara->sw_para_common.LC_Filter_Temporal_Diff_Max);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_FILTER_TEMPORAL_DIFF_MIN))->SetScrollRange(NUM_0, NUM_128, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_FILTER_TEMPORAL_DIFF_MIN))->SetScrollPos(m_pLocalContrastPara->sw_para_common.LC_Filter_Temporal_Diff_Min, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_LC_FILTER_TEMPORAL_DIFF_MIN))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_FILTER_TEMPORAL_DIFF_MIN, m_pLocalContrastPara->sw_para_common.LC_Filter_Temporal_Diff_Min);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_FILTER_ALPHA_SPATIAL))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_FILTER_ALPHA_SPATIAL))->SetScrollPos(m_pLocalContrastPara->sw_para_common.LC_Filter_Alpha_Spatial, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_LC_FILTER_ALPHA_SPATIAL))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_FILTER_ALPHA_SPATIAL, m_pLocalContrastPara->sw_para_common.LC_Filter_Alpha_Spatial);

	// 复选框
	((CButton*)GetDlgItem(IDC_CHECK_LOCAL_CONTRAST_LC_BLK_SPATIAL_FILTER_EN))->SetCheck(m_pLocalContrastPara->sw_para_common.LC_BLK_Spatial_Filter_En);

	// 下拉框
	int comboList[] = { 3, 5 };
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_LOCAL_CONTRAST_LC_BLK_SPATIAL_FILTER_N);
	pCombo->ResetContent();

	int defaultIdx = -1;
	for (int i = 0; i < sizeof(comboList) / sizeof(comboList[0]); i++) {
		CString comboItem;
		comboItem.Format("%d", comboList[i]);
		pCombo->AddString(comboItem);

		if (comboList[i] == m_pLocalContrastPara->sw_para_common.LC_BLK_Spatial_Filter_N) {
			defaultIdx = i;
		}
	}

	if (defaultIdx != -1) {
		pCombo->SetCurSel(defaultIdx);
	}

	// 复选框
	((CButton*)GetDlgItem(IDC_CHECK_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_FILTER_EN))->SetCheck(m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Color_Filter_En);

	// 下拉框
	int comboColorList[] = { 3, 5 };
	CComboBox* pComboColor = (CComboBox*)GetDlgItem(IDC_COMBO_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_FILTER_N);
	pComboColor->ResetContent();

	int defaultColorIdx = -1;
	for (int i = 0; i < sizeof(comboColorList) / sizeof(comboColorList[0]); i++) {
		CString comboItem;
		comboItem.Format("%d", comboColorList[i]);
		pComboColor->AddString(comboItem);

		if (comboColorList[i] == m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Color_Filter_N) {
			defaultColorIdx = i;
		}
	}

	if (defaultColorIdx != -1) {
		pComboColor->SetCurSel(defaultColorIdx);
	}

	UpdateUiRelatedToGraph();

	// 复选框
	((CButton*)GetDlgItem(IDC_CHECK_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_DEGRADE_GLOBAL_EN))->SetCheck(m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Color_Degrade_Global_En);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_TH0))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_TH0))->SetScrollPos(m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Color_Th[0], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_TH0))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_TH0, m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Color_Th[0]);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_TH1))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_TH1))->SetScrollPos(m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Color_Th[1], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_TH1))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_TH1, m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Color_Th[1]);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_GLOBAL_ALPHA0))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_GLOBAL_ALPHA0))->SetScrollPos(m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Color_Global_Alpha[0], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_GLOBAL_ALPHA0))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_GLOBAL_ALPHA0, m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Color_Global_Alpha[0]);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_GLOBAL_ALPHA1))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_GLOBAL_ALPHA1))->SetScrollPos(m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Color_Global_Alpha[1], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_GLOBAL_ALPHA1))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_GLOBAL_ALPHA1, m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Color_Global_Alpha[1]);

	// 复选框
	((CButton*)GetDlgItem(IDC_CHECK_LOCAL_CONTRAST_DEFAULT_CONTRAST_EN))->SetCheck(m_pLocalContrastPara->sw_para_common.Default_Contrast_En);

	// 下拉框
	CComboBox* pComboSwConfig = (CComboBox*)GetDlgItem(IDC_COMBO_LOCAL_CONTRAST_SW_CONFIG);
	pComboSwConfig->ResetContent();

	CString comboSwConfigNames[MODE_NUM] = { _T("weak"),_T("medium") ,_T("strong") };
	for (int i = 0; i < MODE_NUM; i++) {
		CString comboItem;
		comboItem.Format("%d:%s", i, comboSwConfigNames[i]);
		pComboSwConfig->AddString(comboItem);
	}
	pComboSwConfig->SetCurSel(m_swConfigIdx);

	UpdateUiSwConfig();

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_DARK_TH))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_DARK_TH))->SetScrollPos(m_pLocalContrastPara->sw_para_common.Dark_Th, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_DARK_TH))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_DARK_TH, m_pLocalContrastPara->sw_para_common.Dark_Th);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_BRIGHT_TH))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_BRIGHT_TH))->SetScrollPos(m_pLocalContrastPara->sw_para_common.Bright_Th, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_BRIGHT_TH))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_BRIGHT_TH, m_pLocalContrastPara->sw_para_common.Bright_Th);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_DARK_ALPHA))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_DARK_ALPHA))->SetScrollPos(m_pLocalContrastPara->sw_para_common.Dark_Alpha, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_DARK_ALPHA))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_DARK_ALPHA, m_pLocalContrastPara->sw_para_common.Dark_Alpha);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_BRIGHT_DARK))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_BRIGHT_DARK))->SetScrollPos(m_pLocalContrastPara->sw_para_common.Bright_Alpha, TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_BRIGHT_ALPHA))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_BRIGHT_ALPHA, m_pLocalContrastPara->sw_para_common.Bright_Alpha);

	// 复选框
	((CButton*)GetDlgItem(IDC_CHECK_LOCAL_CONTRAST_BLK_SC_DETECT_EN))->SetCheck(m_pLocalContrastPara->sw_para_common.Blk_SC_Detect_En);
	((CButton*)GetDlgItem(IDC_CHECK_LOCAL_CONTRAST_BLK_USE_GLOBAL_SCENE_ALPHA_EN))->SetCheck(m_pLocalContrastPara->sw_para_common.BLK_Use_Global_Scene_Alpha_En);
	((CButton*)GetDlgItem(IDC_CHECK_LOCAL_CONTRAST_GLOBAL_USE_GLOBAL_SCENE_ALPHA_EN))->SetCheck(m_pLocalContrastPara->sw_para_common.Global_Use_Global_Scene_Alpha_En);
	((CButton*)GetDlgItem(IDC_CHECK_LOCAL_CONTRAST_BLK_BRIGHTNESS_ADJ_EN))->SetCheck(m_pLocalContrastPara->sw_para_common.BLK_Brightness_Adj_En);
	((CButton*)GetDlgItem(IDC_CHECK_LOCAL_CONTRAST_GLOBAL_BRIGHTNESS_ADJ_EN))->SetCheck(m_pLocalContrastPara->sw_para_common.Global_Brightness_Adj_en);

}

void CLocalContrastPureLumaDlg::UpdateUiRelatedToGraph() {
	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_GAIN0))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_GAIN0))->SetScrollPos(m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Gain[0], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_GAIN0))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_GAIN0, m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Gain[0]);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_GAIN1))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_GAIN1))->SetScrollPos(m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Gain[1], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_GAIN1))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_GAIN1, m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Gain[1]);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_GAIN2))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_GAIN2))->SetScrollPos(m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Gain[2], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_GAIN2))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_GAIN2, m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Gain[2]);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH0))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH0))->SetScrollPos(m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[0], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH0))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH0, m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[0]);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH1))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH1))->SetScrollPos(m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[1], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH1))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH1, m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[1]);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH2))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH2))->SetScrollPos(m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[2], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH2))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH2, m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[2]);

	// 滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH3))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH3))->SetScrollPos(m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[3], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH3))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH3, m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[3]);

}

void CLocalContrastPureLumaDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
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
	case IDC_SCROLLBAR_LOCAL_CONTRAST_LC_FILTER_PLPHA_TEMPORAL:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_FILTER_PLPHA_TEMPORAL, iPos);
		m_pLocalContrastPara->sw_para_common.LC_Filter_Alpha_Temporal = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_LC_FILTER_TEMPORAL_DIFF_MAX:
		LIMIT_RANGE(iPos, NUM_0, NUM_128);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_FILTER_TEMPORAL_DIFF_MAX, iPos);
		m_pLocalContrastPara->sw_para_common.LC_Filter_Temporal_Diff_Max = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_LC_FILTER_TEMPORAL_DIFF_MIN:
		LIMIT_RANGE(iPos, NUM_0, NUM_128);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_FILTER_TEMPORAL_DIFF_MIN, iPos);
		m_pLocalContrastPara->sw_para_common.LC_Filter_Temporal_Diff_Min = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_LC_FILTER_ALPHA_SPATIAL:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_FILTER_ALPHA_SPATIAL, iPos);
		m_pLocalContrastPara->sw_para_common.LC_Filter_Alpha_Spatial = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_GAIN0:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);

		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_GAIN0, iPos);
		m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Gain[0] = iPos;

		UpdateGraph();
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_GAIN1:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);

		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_GAIN1, iPos);
		m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Gain[1] = iPos;

		UpdateGraph();
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_GAIN2:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);

		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_GAIN2, iPos);
		m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Gain[2] = iPos;

		UpdateGraph();
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH0:
	{
		int limitMax = m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[1] - 1;
		LIMIT_RANGE(iPos, NUM_0, limitMax);

		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH0, iPos);
		m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[0] = iPos;

		UpdateGraph();
		break;
	}

	case IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH1:
	{
		int limitMin = m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[0] + 1;
		int limitMax = m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[2] - 1;
		LIMIT_RANGE(iPos, limitMin, limitMax);

		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH1, iPos);
		m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[1] = iPos;

		UpdateGraph();
		break;
	}

	case IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH2:
	{
		int limitMin = m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[1] + 1;
		int limitMax = m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[3] - 1;
		LIMIT_RANGE(iPos, limitMin, limitMax);

		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH2, iPos);
		m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[2] = iPos;

		UpdateGraph();
		break;
	}

	case IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH3:
	{
		int limitMin = m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[2] + 1;
		LIMIT_RANGE(iPos, limitMin, NUM_256);

		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_LUMA_TH3, iPos);
		m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[3] = iPos;

		UpdateGraph();
		break;
	}

	case IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_TH0:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_TH0, iPos);
		m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Color_Th[0] = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_TH1:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_TH1, iPos);
		m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Color_Th[1] = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_GLOBAL_ALPHA0:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_GLOBAL_ALPHA0, iPos);
		m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Color_Global_Alpha[0] = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_GLOBAL_ALPHA1:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_GLOBAL_ALPHA1, iPos);
		m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Color_Global_Alpha[1] = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA0:
		LIMIT_RANGE(iPos, NUM_0, NUM_256 - 1);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA0, iPos);
		m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Default_Contrast_Alpha[0] = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA1:
		LIMIT_RANGE(iPos, NUM_0, NUM_256 - 1);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA1, iPos);
		m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Default_Contrast_Alpha[1] = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA2:
		LIMIT_RANGE(iPos, NUM_0, NUM_256 - 1);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA2, iPos);
		m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Default_Contrast_Alpha[2] = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA3:
		LIMIT_RANGE(iPos, NUM_0, NUM_256 - 1);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA3, iPos);
		m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Default_Contrast_Alpha[3] = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_BLK_EQ_STRENGTH0:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_BLK_EQ_STRENGTH0, iPos);
		m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].BLK_EQ_Strength[0] = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_BLK_EQ_STRENGTH1:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_BLK_EQ_STRENGTH1, iPos);
		m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].BLK_EQ_Strength[1] = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_BLK_EQ_STRENGTH2:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_BLK_EQ_STRENGTH2, iPos);
		m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].BLK_EQ_Strength[2] = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_BLK_EQ_STRENGTH3:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_BLK_EQ_STRENGTH3, iPos);
		m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].BLK_EQ_Strength[3] = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH0:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH0, iPos);
		m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Global_EQ_Strength[0] = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH1:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH1, iPos);
		m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Global_EQ_Strength[1] = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH2:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH2, iPos);
		m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Global_EQ_Strength[2] = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH3:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH3, iPos);
		m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Global_EQ_Strength[3] = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_DARK_TH:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_DARK_TH, iPos);
		m_pLocalContrastPara->sw_para_common.Dark_Th = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_BRIGHT_TH:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_BRIGHT_TH, iPos);
		m_pLocalContrastPara->sw_para_common.Bright_Th = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_DARK_ALPHA:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_DARK_ALPHA, iPos);
		m_pLocalContrastPara->sw_para_common.Dark_Alpha = iPos;
		break;

	case IDC_SCROLLBAR_LOCAL_CONTRAST_BRIGHT_DARK:
		LIMIT_RANGE(iPos, NUM_0, NUM_256);
		SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_BRIGHT_ALPHA, iPos);
		m_pLocalContrastPara->sw_para_common.Bright_Alpha = iPos;
		break;

	default:
		CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
		return;
	}

	pScrollBar->SetScrollPos(iPos);

	//// 调用主Dialog的函数，自动Set Value
	//if (m_lcDlgDelegate->GetSyncDelegate()) {
	//	m_lcDlgDelegate->SetValueDelegate();
	//}

	CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL CLocalContrastPureLumaDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 在此添加专用代码和/或调用基类
	if (pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN))
		return TRUE;
	else
		return CDialogEx::PreTranslateMessage(pMsg);
}

void CLocalContrastPureLumaDlg::OnSelchangeComboLocalContrastSwConfig()
{
	// TODO: 在此添加控件通知处理程序代码
	m_swConfigIdx = ((CComboBox*)GetDlgItem(IDC_COMBO_LOCAL_CONTRAST_SW_CONFIG))->GetCurSel();

	UpdateUiSwConfig();
}

void CLocalContrastPureLumaDlg::UpdateUiSwConfig()
{
	// 下拉框控制的滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA0))->SetScrollRange(NUM_0, NUM_256 - 1, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA0))->SetScrollPos(m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Default_Contrast_Alpha[0], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA0))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA0, m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Default_Contrast_Alpha[0]);

	// 下拉框控制的滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA1))->SetScrollRange(NUM_0, NUM_256 - 1, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA1))->SetScrollPos(m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Default_Contrast_Alpha[1], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA1))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA1, m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Default_Contrast_Alpha[1]);

	// 下拉框控制的滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA2))->SetScrollRange(NUM_0, NUM_256 - 1, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA2))->SetScrollPos(m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Default_Contrast_Alpha[2], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA2))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA2, m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Default_Contrast_Alpha[2]);

	// 下拉框控制的滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA3))->SetScrollRange(NUM_0, NUM_256 - 1, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA3))->SetScrollPos(m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Default_Contrast_Alpha[3], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA3))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_DEFAULT_CONTRAST_ALPHA3, m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Default_Contrast_Alpha[3]);

	// 下拉框控制的滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_BLK_EQ_STRENGTH0))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_BLK_EQ_STRENGTH0))->SetScrollPos(m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].BLK_EQ_Strength[0], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_BLK_EQ_STRENGTH0))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_BLK_EQ_STRENGTH0, m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].BLK_EQ_Strength[0]);

	// 下拉框控制的滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_BLK_EQ_STRENGTH1))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_BLK_EQ_STRENGTH1))->SetScrollPos(m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].BLK_EQ_Strength[1], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_BLK_EQ_STRENGTH1))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_BLK_EQ_STRENGTH1, m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].BLK_EQ_Strength[1]);

	// 下拉框控制的滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_BLK_EQ_STRENGTH2))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_BLK_EQ_STRENGTH2))->SetScrollPos(m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].BLK_EQ_Strength[2], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_BLK_EQ_STRENGTH2))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_BLK_EQ_STRENGTH2, m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].BLK_EQ_Strength[2]);

	// 下拉框控制的滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_BLK_EQ_STRENGTH3))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_BLK_EQ_STRENGTH3))->SetScrollPos(m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].BLK_EQ_Strength[3], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_BLK_EQ_STRENGTH3))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_BLK_EQ_STRENGTH3, m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].BLK_EQ_Strength[3]);

	// 下拉框控制的滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH0))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH0))->SetScrollPos(m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Global_EQ_Strength[0], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH0))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH0, m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Global_EQ_Strength[0]);

	// 下拉框控制的滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH1))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH1))->SetScrollPos(m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Global_EQ_Strength[1], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH1))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH1, m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Global_EQ_Strength[1]);

	// 下拉框控制的滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH2))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH2))->SetScrollPos(m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Global_EQ_Strength[2], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH2))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH2, m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Global_EQ_Strength[2]);

	// 下拉框控制的滑动条
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH3))->SetScrollRange(NUM_0, NUM_256, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH3))->SetScrollPos(m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Global_EQ_Strength[3], TRUE);
	((CEdit*)GetDlgItem(IDC_EDIT_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH3))->SetReadOnly(TRUE);
	SetDlgItemInt(IDC_EDIT_LOCAL_CONTRAST_GLOBAL_EQ_STRENGTH3, m_pLocalContrastPara->sw_para_mode[m_swConfigIdx].Global_EQ_Strength[3]);
}

BOOL CLocalContrastPureLumaDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
	// TODO: 在此添加专用代码和/或调用基类
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
	case CBN_SELCHANGE: // 下拉框选择变化
		if (nCtrlID == IDC_COMBO_LOCAL_CONTRAST_LC_BLK_SPATIAL_FILTER_N)
		{
			int idx = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			int comboList[] = { 3, 5 };
			m_pLocalContrastPara->sw_para_common.LC_BLK_Spatial_Filter_N = comboList[idx];
		}
		else if (nCtrlID == IDC_COMBO_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_FILTER_N)
		{
			int idx = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			int comboList[] = { 3, 5 };
			m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Color_Filter_N = comboList[idx];
		}
		else
		{
			return CDialogEx::OnCommand(wParam, lParam);
		}

		break;

	case BN_CLICKED: // 按钮点击
		if (nCtrlID == IDC_CHECK_LOCAL_CONTRAST_LC_BLK_SPATIAL_FILTER_EN) {
			m_pLocalContrastPara->sw_para_common.LC_BLK_Spatial_Filter_En = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_LOCAL_CONTRAST_LC_BLK_PURE_COLOR_FILTER_EN) {
			m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Color_Filter_En = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_LOCAL_CONTRAST_DEFAULT_CONTRAST_EN) {
			m_pLocalContrastPara->sw_para_common.Default_Contrast_En = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_LOCAL_CONTRAST_BLK_SC_DETECT_EN) {
			m_pLocalContrastPara->sw_para_common.Blk_SC_Detect_En = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_LOCAL_CONTRAST_BLK_USE_GLOBAL_SCENE_ALPHA_EN) {
			m_pLocalContrastPara->sw_para_common.BLK_Use_Global_Scene_Alpha_En = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_LOCAL_CONTRAST_GLOBAL_USE_GLOBAL_SCENE_ALPHA_EN) {
			m_pLocalContrastPara->sw_para_common.Global_Use_Global_Scene_Alpha_En = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_LOCAL_CONTRAST_BLK_BRIGHTNESS_ADJ_EN) {
			m_pLocalContrastPara->sw_para_common.BLK_Brightness_Adj_En = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_LOCAL_CONTRAST_GLOBAL_BRIGHTNESS_ADJ_EN) {
			m_pLocalContrastPara->sw_para_common.Global_Brightness_Adj_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else {
			return CDialogEx::OnCommand(wParam, lParam);
		}

		break;
	default:
		return CDialogEx::OnCommand(wParam, lParam);
	}

	//// 调用主Dialog的函数，自动Set Value
	//if (m_lcDlgDelegate->GetSyncDelegate()) {
	//	m_lcDlgDelegate->SetValueDelegate();
	//}

	return CDialogEx::OnCommand(wParam, lParam);
}

void CLocalContrastPureLumaDlg::GraphPointChanged(int index, int x, int y)
{
	m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[index] = x;

	switch (index) {
	case 0:
		m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Gain[0] = y;
		break;
	case 1:
	case 2:
		// 对应gain1
		m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Gain[1] = y;
		break;
	case 3:
		m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Gain[2] = y;
		break;
	default:
		break;
	}

	UpdateUiRelatedToGraph();
}

/// <summary>
/// 只更新Graph图形
/// </summary>
void CLocalContrastPureLumaDlg::UpdateGraph()
{
	int x0 = m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[0];
	int y0 = m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Gain[0];
	m_curvePureLuma.SetPoint(0, x0, y0, false);

	int x1 = m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[1];
	int y1 = m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Gain[1];
	m_curvePureLuma.SetPoint(1, x1, y1, false);

	int x2 = m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[2];
	int y2 = m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Gain[1];
	m_curvePureLuma.SetPoint(2, x2, y2, false);

	int x3 = m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Luma_Th[3];
	int y3 = m_pLocalContrastPara->sw_para_common.LC_BLK_Pure_Gain[2];
	m_curvePureLuma.SetPoint(3, x3, y3, false);
}

void CLocalContrastPureLumaDlg::SetLCDlgDelegate(ILCDlgDelegate* pDlg)
{
	m_lcDlgDelegate = pDlg;
}