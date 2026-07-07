// 3DLUT/C3DLutSubPageColorProtect.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutSubPageColorProtect.h"
#include "Lut3DUtil.h"


// C3DLutSubPageColorProtect 对话框

IMPLEMENT_DYNAMIC(C3DLutSubPageColorProtect, CDialogEx)

C3DLutSubPageColorProtect::C3DLutSubPageColorProtect(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_SUBPAGE_COLOR_PROTECT, pParent)
{
}

C3DLutSubPageColorProtect::~C3DLutSubPageColorProtect()
{
}

void C3DLutSubPageColorProtect::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(C3DLutSubPageColorProtect, CDialogEx)
	ON_EN_KILLFOCUS(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_HUE_TH1, &C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectHueTh1)
	ON_EN_KILLFOCUS(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_HUE_TH2, &C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectHueTh2)
	ON_EN_KILLFOCUS(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_SAT_TH1, &C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectSatTh1)
	ON_EN_KILLFOCUS(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_SAT_TH2, &C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectSatTh2)
	ON_EN_KILLFOCUS(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_LUMA_TH1, &C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectLumaTh1)
	ON_EN_KILLFOCUS(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_LUMA_TH2, &C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectLumaTh2)
	ON_EN_KILLFOCUS(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_SAT_SLOPE1, &C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectSatSlope1)
	ON_EN_KILLFOCUS(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_SAT_SLOPE2, &C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectSatSlope2)
	ON_EN_KILLFOCUS(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_LUMA_SLOPE1, &C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectLumaSlope1)
	ON_EN_KILLFOCUS(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_LUMA_SLOPE2, &C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectLumaSlope2)
END_MESSAGE_MAP()


// C3DLutSubPageColorProtect 消息处理程序

BOOL C3DLutSubPageColorProtect::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	UpdateUi();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void C3DLutSubPageColorProtect::SetItemText(UINT nID, float value, int decimalPlace)
{
	CString valTxt = Lut3DUtil::FormatFloat(value, decimalPlace);
	SetDlgItemText(nID, valTxt);
}

void C3DLutSubPageColorProtect::SetData(Lut3DColorProtect data)
{
	m_lut3DColorProtect = data;
}

void C3DLutSubPageColorProtect::UpdateUi()
{
	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_HUE_TH1, m_lut3DColorProtect.hue_th1, 0);
	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_HUE_TH2, m_lut3DColorProtect.hue_th2, 0);

	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_SAT_TH1, m_lut3DColorProtect.sat_th1, 1);
	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_SAT_TH2, m_lut3DColorProtect.sat_th2, 1);

	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_LUMA_TH1, m_lut3DColorProtect.luma_th1, 1);
	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_LUMA_TH2, m_lut3DColorProtect.luma_th2, 1);

	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_SAT_SLOPE1, m_lut3DColorProtect.sat_slope1, 1);
	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_SAT_SLOPE2, m_lut3DColorProtect.sat_slope2, 1);

	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_LUMA_SLOPE1, m_lut3DColorProtect.luma_slope1, 1);
	SetItemText(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_LUMA_SLOPE2, m_lut3DColorProtect.luma_slope2, 1);
}

Lut3DColorProtect C3DLutSubPageColorProtect::GetData()
{
	return m_lut3DColorProtect;
}

/// <summary>
/// 保留指定位数, 其他截断
/// </summary>
/// <param name="nID">控件ID</param>
/// <param name="decimalPlace">小数位数</param>
void C3DLutSubPageColorProtect::FormatInput(int nID, int decimalPlace, float& valueUpdating)
{
	CString text;
	GetDlgItemText(nID, text);

	double factor = pow(10.0, decimalPlace);
	double value = ((int)(_ttof(text) * factor)) / factor; // 指定小数位数后截断

	CString newText = Lut3DUtil::FormatFloat(value, decimalPlace);
	if (text != newText)
	{
		// 设置界面
		SetDlgItemText(nID, newText);
	}

	// 设置内存数据
	valueUpdating = value;
}

void C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectHueTh1()
{
	// TODO: 在此添加控件通知处理程序代码	
	FormatInput(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_HUE_TH1, 0, m_lut3DColorProtect.hue_th1);
}

void C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectHueTh2()
{
	// TODO: 在此添加控件通知处理程序代码
	FormatInput(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_HUE_TH2, 0, m_lut3DColorProtect.hue_th2);
}

void C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectSatTh1()
{
	// TODO: 在此添加控件通知处理程序代码
	FormatInput(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_SAT_TH1, 1, m_lut3DColorProtect.sat_th1);
}

void C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectSatTh2()
{
	// TODO: 在此添加控件通知处理程序代码
	FormatInput(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_SAT_TH2, 1, m_lut3DColorProtect.sat_th2);
}

void C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectLumaTh1()
{
	// TODO: 在此添加控件通知处理程序代码
	FormatInput(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_LUMA_TH1, 1, m_lut3DColorProtect.luma_th1);
}

void C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectLumaTh2()
{
	// TODO: 在此添加控件通知处理程序代码
	FormatInput(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_LUMA_TH2, 1, m_lut3DColorProtect.luma_th2);
}

void C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectSatSlope1()
{
	// TODO: 在此添加控件通知处理程序代码
	FormatInput(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_SAT_SLOPE1, 1, m_lut3DColorProtect.sat_slope1);
}

void C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectSatSlope2()
{
	// TODO: 在此添加控件通知处理程序代码
	FormatInput(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_SAT_SLOPE2, 1, m_lut3DColorProtect.sat_slope2);
}

void C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectLumaSlope1()
{
	// TODO: 在此添加控件通知处理程序代码
	FormatInput(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_LUMA_SLOPE1, 1, m_lut3DColorProtect.luma_slope1);
}

void C3DLutSubPageColorProtect::OnKillfocusEdit3dlutSubpageColorProtectLumaSlope2()
{
	// TODO: 在此添加控件通知处理程序代码
	FormatInput(IDC_EDIT_3DLUT_SUBPAGE_COLOR_PROTECT_LUMA_SLOPE2, 1, m_lut3DColorProtect.luma_slope2);
}

BOOL C3DLutSubPageColorProtect::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 在此添加专用代码和/或调用基类
	if (pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN))
		return TRUE;
	else
		return CDialogEx::PreTranslateMessage(pMsg);
}
