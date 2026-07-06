// 3DLUT/C3DLutSubPageRGBCalibrationCfg.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutSubPageRGBCalibrationCfg.h"
#include "../Log/AppLogger.h"
#include "Lut3DUtil.h"

// C3DLutSubPageRGBCalibrationCfg 对话框

IMPLEMENT_DYNAMIC(C3DLutSubPageRGBCalibrationCfg, CDialogEx)

C3DLutSubPageRGBCalibrationCfg::C3DLutSubPageRGBCalibrationCfg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG, pParent)
{
	// DCI-P3
	m_rgbCaliDataInArr[0].sample_level = 6;
	m_rgbCaliDataInArr[0].output_LUT_lvl = 17;
	m_rgbCaliDataInArr[0].target_gamma = 2.2;
	m_rgbCaliDataInArr[0].target_red_x = 0.68;
	m_rgbCaliDataInArr[0].target_red_y = 0.32;
	m_rgbCaliDataInArr[0].target_green_x = 0.265;
	m_rgbCaliDataInArr[0].target_green_y = 0.69;
	m_rgbCaliDataInArr[0].target_blue_x = 0.15;
	m_rgbCaliDataInArr[0].target_blue_y = 0.06;
	m_rgbCaliDataInArr[0].target_white_x = 0.2993;
	m_rgbCaliDataInArr[0].target_white_y = 0.3106;

	m_rgbCaliDataInArr[0].JNCD_thr = 3;
	m_rgbCaliDataInArr[0].CT_thr = 100;
	m_rgbCaliDataInArr[0].target_CT = 7500;
	m_rgbCaliDataInArr[0].alpha = 0.8;

	// sRGB
	m_rgbCaliDataInArr[1].sample_level = 6;
	m_rgbCaliDataInArr[1].output_LUT_lvl = 17;
	m_rgbCaliDataInArr[1].target_gamma = 2.2;
	m_rgbCaliDataInArr[1].target_red_x = 0.64;
	m_rgbCaliDataInArr[1].target_red_y = 0.33;
	m_rgbCaliDataInArr[1].target_green_x = 0.3;
	m_rgbCaliDataInArr[1].target_green_y = 0.6;
	m_rgbCaliDataInArr[1].target_blue_x = 0.15;
	m_rgbCaliDataInArr[1].target_blue_y = 0.06;
	m_rgbCaliDataInArr[1].target_white_x = 0.3127;
	m_rgbCaliDataInArr[1].target_white_y = 0.329;

	m_rgbCaliDataInArr[1].JNCD_thr = 3;
	m_rgbCaliDataInArr[1].CT_thr = 100;
	m_rgbCaliDataInArr[1].target_CT = 6500;
	m_rgbCaliDataInArr[1].alpha = 0.8;
}

C3DLutSubPageRGBCalibrationCfg::~C3DLutSubPageRGBCalibrationCfg()
{
}

void C3DLutSubPageRGBCalibrationCfg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_TABLE, m_editTable);
	DDX_Control(pDX, IDC_LIST_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_TABLE_POINT_NUMBER, m_editTableCheckPoint);
	DDX_Control(pDX, IDC_LIST_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_TABLE_COEF, m_editTableCoef);
}


BEGIN_MESSAGE_MAP(C3DLutSubPageRGBCalibrationCfg, CDialogEx)
	ON_CBN_SELCHANGE(IDC_COMBO_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG, &C3DLutSubPageRGBCalibrationCfg::OnSelchangeCombo3dlutSubpageRgbCalibrationCfg)
	ON_CBN_SELCHANGE(IDC_COMBO_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_MODE, &C3DLutSubPageRGBCalibrationCfg::OnSelchangeCombo3dlutSubpageRgbCalibrationCfgMode)
	ON_BN_CLICKED(IDC_CHECK_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_CHECK_FLAG, &C3DLutSubPageRGBCalibrationCfg::OnClickedCheck3dlutSubpageRgbCalibrationCfgCheckFlag)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_IMPORT, &C3DLutSubPageRGBCalibrationCfg::OnClickedButton3dlutSubpageRgbCalibrationCfgImport)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_EXPORT, &C3DLutSubPageRGBCalibrationCfg::OnClickedButton3dlutSubpageRgbCalibrationCfgExport)
END_MESSAGE_MAP()


// C3DLutSubPageRGBCalibrationCfg 消息处理程序

void C3DLutSubPageRGBCalibrationCfg::InitComboBoxColorSpace()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG);
	pCombo->ResetContent();
	pCombo->AddString(_T("DCI-P3"));
	pCombo->AddString(_T("sRGB"));
	pCombo->SetCurSel(0);
}

void C3DLutSubPageRGBCalibrationCfg::InitComboBoxCalibrationMode()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_MODE);
	pCombo->ResetContent();
	pCombo->AddString(_T("Default"));
	pCombo->AddString(_T("JNCD"));
	pCombo->AddString(_T("Fast Calibration"));
	pCombo->AddString(_T("CCM"));
	pCombo->SetCurSel(0);
}

void C3DLutSubPageRGBCalibrationCfg::UpdateTableColorSpace(int comboColorSpaceIdx, int comboCaliModeIdx)
{
	std::vector<std::vector<CString>> tableBody;
	CString valueStr;

	// 0
	valueStr.Format(_T("%d"), m_rgbCaliDataInArr[comboColorSpaceIdx].sample_level);
	tableBody.push_back({ _T("sample level"), valueStr });
	// 1
	valueStr.Format(_T("%d"), m_rgbCaliDataInArr[comboColorSpaceIdx].output_LUT_lvl);
	tableBody.push_back({ _T("3d lut level"), valueStr });
	// 2
	valueStr.Format(_T("%.4f"), m_rgbCaliDataInArr[comboColorSpaceIdx].target_gamma);
	tableBody.push_back({ _T("target gamut gamma"), valueStr });
	// 3
	valueStr.Format(_T("%.4f"), m_rgbCaliDataInArr[comboColorSpaceIdx].target_red_x);
	tableBody.push_back({ _T("target gamut red CIE x"), valueStr });
	// 4
	valueStr.Format(_T("%.4f"), m_rgbCaliDataInArr[comboColorSpaceIdx].target_red_y);
	tableBody.push_back({ _T("target gamut red CIE y"), valueStr });
	// 5
	valueStr.Format(_T("%.4f"), m_rgbCaliDataInArr[comboColorSpaceIdx].target_green_x);
	tableBody.push_back({ _T("target gamut green CIE x"), valueStr });
	// 6
	valueStr.Format(_T("%.4f"), m_rgbCaliDataInArr[comboColorSpaceIdx].target_green_y);
	tableBody.push_back({ _T("target gamut green CIE y"), valueStr });
	// 7
	valueStr.Format(_T("%.4f"), m_rgbCaliDataInArr[comboColorSpaceIdx].target_blue_x);
	tableBody.push_back({ _T("target gamut blue CIE x"), valueStr });
	// 8
	valueStr.Format(_T("%.4f"), m_rgbCaliDataInArr[comboColorSpaceIdx].target_blue_y);
	tableBody.push_back({ _T("target gamut blue CIE y"), valueStr });
	// 9
	valueStr.Format(_T("%.4f"), m_rgbCaliDataInArr[comboColorSpaceIdx].target_white_x);
	tableBody.push_back({ _T("target gamut white CIE x"), valueStr });
	// 10
	valueStr.Format(_T("%.4f"), m_rgbCaliDataInArr[comboColorSpaceIdx].target_white_y);
	tableBody.push_back({ _T("target gamut white CIE y"), valueStr });

	switch (comboCaliModeIdx)
	{
	case 0:
		/* Default: Visible 0~10 */
		break;
	case 1:
		/* JNCD: Visible 0~11 */

		// 11
		valueStr.Format(_T("%.4f"), m_rgbCaliDataInArr[comboColorSpaceIdx].JNCD_thr);
		tableBody.push_back({ _T("JNCD Tolerance"), valueStr });

		break;
	case 2:
		/* Fast Calibration: Visible 0~14 */

		// 11
		valueStr.Format(_T("%.4f"), m_rgbCaliDataInArr[comboColorSpaceIdx].JNCD_thr);
		tableBody.push_back({ _T("JNCD Tolerance"), valueStr });
		// 12
		valueStr.Format(_T("%.4f"), m_rgbCaliDataInArr[comboColorSpaceIdx].CT_thr);
		tableBody.push_back({ _T("Color Temporature Tolerance"), valueStr });
		// 13
		valueStr.Format(_T("%.4f"), m_rgbCaliDataInArr[comboColorSpaceIdx].target_CT);
		tableBody.push_back({ _T("Target Color Temperature"), valueStr });
		// 14
		valueStr.Format(_T("%.4f"), m_rgbCaliDataInArr[comboColorSpaceIdx].alpha);
		tableBody.push_back({ _T("alpha"), valueStr });

		break;
	case 3:
		/* CCM: Visible 0~10 */
		break;
	default:
		/* 非法值 */
		return;
	}

	m_editTable.SetTableData(
		std::vector<CString>{_T(""), _T("")},
		tableBody
	);

	m_editTable.SetEditableColumn(1);

	m_editTable.SetCellValueChangingCallback(
		[this](int row, int column, const CString& oldText, CString& newText)
		{
			return CellValueChangingCallbackOfColorSpace(row, column, oldText, newText);
		});

	m_editTable.SetCellValueChangedCallback(
		[this](int row, int column, const CString& oldText, const CString& newText)
		{
			CellValueChangedCallbackOfColorSpace(row, column, oldText, newText);
		}
	);
}

void C3DLutSubPageRGBCalibrationCfg::UpdateHiddenControl(int comboCaliModeIdx)
{
	switch (comboCaliModeIdx) {
	case 0:
	case 1:
	{
		// 复选框check flag
		GetDlgItem(IDC_CHECK_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_CHECK_FLAG)->ShowWindow(SW_HIDE);
		// 表格COFE
		GetDlgItem(IDC_LIST_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_TABLE_COEF)->ShowWindow(SW_HIDE);

		// 标签Check Point Number
		GetDlgItem(IDC_STATIC_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_CHECK_POINT_NUMBER)->ShowWindow(SW_HIDE);
		// 编辑框Check Point Number
		GetDlgItem(IDC_EDIT_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_POINT_NUMBER)->ShowWindow(SW_HIDE);

		// 表格RGB
		GetDlgItem(IDC_LIST_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_TABLE_POINT_NUMBER)->ShowWindow(SW_HIDE);
		// 按钮Import
		GetDlgItem(IDC_BUTTON_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_IMPORT)->ShowWindow(SW_HIDE);
		// 按钮Export
		GetDlgItem(IDC_BUTTON_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_EXPORT)->ShowWindow(SW_HIDE);

		break;
	}
	case 2:
	{
		// 复选框check flag
		GetDlgItem(IDC_CHECK_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_CHECK_FLAG)->ShowWindow(SW_HIDE);
		// 表格COFE
		GetDlgItem(IDC_LIST_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_TABLE_COEF)->ShowWindow(SW_HIDE);

		// 标签Check Point Number
		GetDlgItem(IDC_STATIC_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_CHECK_POINT_NUMBER)->ShowWindow(SW_SHOW); // SHOW
		// 编辑框Check Point Number
		GetDlgItem(IDC_EDIT_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_POINT_NUMBER)->ShowWindow(SW_SHOW); // SHOW

		// 表格RGB
		GetDlgItem(IDC_LIST_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_TABLE_POINT_NUMBER)->ShowWindow(SW_SHOW); // SHOW
		// 按钮Import
		GetDlgItem(IDC_BUTTON_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_IMPORT)->ShowWindow(SW_SHOW); // SHOW
		// 按钮Export
		GetDlgItem(IDC_BUTTON_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_EXPORT)->ShowWindow(SW_SHOW); // SHOW

		break;
	}
	case 3:
	{
		// 复选框check flag
		GetDlgItem(IDC_CHECK_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_CHECK_FLAG)->ShowWindow(SW_SHOW); // SHOW
		// 表格COFE
		GetDlgItem(IDC_LIST_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_TABLE_COEF)->ShowWindow(SW_SHOW); // SHOW

		OnClickedCheck3dlutSubpageRgbCalibrationCfgCheckFlag();

		// 标签Check Point Number
		GetDlgItem(IDC_STATIC_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_CHECK_POINT_NUMBER)->ShowWindow(SW_HIDE);
		// 编辑框Check Point Number
		GetDlgItem(IDC_EDIT_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_POINT_NUMBER)->ShowWindow(SW_HIDE);

		// 表格RGB
		GetDlgItem(IDC_LIST_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_TABLE_POINT_NUMBER)->ShowWindow(SW_HIDE);
		// 按钮Import
		GetDlgItem(IDC_BUTTON_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_IMPORT)->ShowWindow(SW_HIDE);
		// 按钮Export
		GetDlgItem(IDC_BUTTON_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_EXPORT)->ShowWindow(SW_HIDE);
		break;
	}

	default:
		break;
	}


}

BOOL C3DLutSubPageRGBCalibrationCfg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	InitComboBoxColorSpace();
	InitComboBoxCalibrationMode();

	UpdateTableColorSpace(0, 0);
	UpdateHiddenControl(0);

	UpdateTableCoef();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void C3DLutSubPageRGBCalibrationCfg::OnSelchangeCombo3dlutSubpageRgbCalibrationCfg()
{
	// TODO: 在此添加控件通知处理程序代码	
	UpdateUi();

}

void C3DLutSubPageRGBCalibrationCfg::OnSelchangeCombo3dlutSubpageRgbCalibrationCfgMode()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateUi();
}

void C3DLutSubPageRGBCalibrationCfg::OnClickedCheck3dlutSubpageRgbCalibrationCfgCheckFlag()
{
	// 根据复选 框决定是否禁用 表格COFE
	int checkedOfCheckFlag = ((CButton*)GetDlgItem(IDC_CHECK_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_CHECK_FLAG))->GetCheck();
	GetDlgItem(IDC_LIST_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_TABLE_COEF)->EnableWindow(checkedOfCheckFlag);
}

bool C3DLutSubPageRGBCalibrationCfg::CellValueChangingCallbackOfColorSpace(int row, int column, const CString& oldText, CString& newText)
{
	switch (row)
	{
	case 0:
		// sample level, 根据代码逻辑该值不能为负数
		FormatInputInt(0, newText);
		break;
	case 1:
		// 3d lut level
		FormatInputInt(INT_MIN, newText);
		break;
	case 2:
	case 3:
	case 4:
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
		FormatInputFloat(4, newText);
	default:
		break;
	}

	return true;
}

void C3DLutSubPageRGBCalibrationCfg::FormatInputFloat(int decimalPlace, CString& valueUpdating)
{
	double factor = pow(10.0, decimalPlace);
	double value = ((int)(_ttof(valueUpdating) * factor)) / factor; // 指定小数位数后截断

	CString newText = Lut3DUtil::FormatFloat(value, decimalPlace);

	if (newText != valueUpdating)
	{
		valueUpdating = newText;
	}
}

void C3DLutSubPageRGBCalibrationCfg::FormatInputInt(int minValue, CString& valueUpdating)
{
	int value = _ttoi(valueUpdating); // 小数位截断

	if (value < minValue)
	{
		value = minValue;
	}

	CString newText;
	newText.Format(_T("%d"), value);

	if (newText != valueUpdating)
	{
		valueUpdating = newText;
	}
}

BOOL C3DLutSubPageRGBCalibrationCfg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 在此添加专用代码和/或调用基类
	if (pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN))
		return TRUE;
	else
		return CDialogEx::PreTranslateMessage(pMsg);
}

void C3DLutSubPageRGBCalibrationCfg::CellValueChangedCallbackOfColorSpace(int row, int column, const CString& oldText, const CString& newText)
{
	int comboColorSpaceIdx = ((CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG))->GetCurSel();

	switch (row)
	{
	case 0:
		AssignInt(0, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].sample_level);
		break;
	case 1:
		AssignInt(INT_MIN, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].output_LUT_lvl);
		break;
	case 2:
		AssignFloat(4, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].target_gamma);
		break;
	case 3:
		AssignDouble(4, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].target_red_x);
		break;
	case 4:
		AssignDouble(4, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].target_red_y);
		break;
	case 5:
		AssignDouble(4, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].target_green_x);
		break;
	case 6:
		AssignDouble(4, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].target_green_y);
		break;
	case 7:
		AssignDouble(4, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].target_blue_x);
		break;
	case 8:
		AssignDouble(4, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].target_blue_y);
		break;
	case 9:
		AssignDouble(4, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].target_white_x);
		break;
	case 10:
		AssignDouble(4, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].target_white_y);
		break;
	case 11:
		AssignFloat(4, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].JNCD_thr);
		break;
	case 12:
		AssignFloat(4, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].CT_thr);
		break;
	case 13:
		AssignFloat(4, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].target_CT);
		break;
	case 14:
		AssignFloat(4, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].alpha);
		break;
	default:
		break;
	}
}

void C3DLutSubPageRGBCalibrationCfg::AssignFloat(int decimalPlace, CString valueStr, float& valueUpdating)
{
	double factor = pow(10.0, decimalPlace);
	double value = ((int)(_ttof(valueStr) * factor)) / factor; // 指定小数位数后截断
	valueUpdating = value;
}

void C3DLutSubPageRGBCalibrationCfg::AssignDouble(int decimalPlace, CString valueStr, double& valueUpdating)
{
	double factor = pow(10.0, decimalPlace);
	double value = ((int)(_ttof(valueStr) * factor)) / factor; // 指定小数位数后截断
	valueUpdating = value;
}

void C3DLutSubPageRGBCalibrationCfg::AssignInt(int minValue, CString valueStr, int& valueUpdating)
{
	int value = _ttoi(valueStr); // 小数位截断

	if (value < minValue)
	{
		value = minValue;
	}

	valueUpdating = value;
}

void C3DLutSubPageRGBCalibrationCfg::OnClickedButton3dlutSubpageRgbCalibrationCfgImport()
{
	// TODO: 在此添加控件通知处理程序代码
	CFileDialog dlg(TRUE, _T("csv"), NULL, OFN_FILEMUSTEXIST, _T("RGB Measure Files (*.csv)|*.csv||"), this);
	if (IDOK != dlg.DoModal())
	{
		return;
	}

	CString strFilePath = dlg.GetPathName();

	memset(&m_checkPoint, 0, sizeof(m_checkPoint));
	m_nCheckPointNum = 0;

	CStdioFile file;
	if (file.Open(strFilePath, CFile::modeRead | CFile::typeText))
	{
		CString lineStr;
		int idx = -1;
		while (file.ReadString(lineStr))
		{
			if (idx == -1)
			{
				// 忽略表头
				idx++;
				continue;
			}

			if (idx >= _countof(m_checkPoint.check_color))
			{
				// 防止数据越界
				break;
			}

			int r, g, b;
			int nResult = _stscanf_s(lineStr, _T("%d,%d,%d"), &r, &g, &b);

			m_checkPoint.check_color[idx].r = r;
			m_checkPoint.check_color[idx].g = g;
			m_checkPoint.check_color[idx].b = b;

			idx++;
		}

		// 数据数量
		m_nCheckPointNum = idx;
	}

	// 更新表格
	UpdateTableCheckPoint();

	AfxMessageBox("Import RGB Measure Succeeded!", MB_ICONINFORMATION);
}

void C3DLutSubPageRGBCalibrationCfg::UpdateTableCheckPoint()
{
	std::vector<std::vector<CString>> tableBody;

	for (int i = 0; i < m_nCheckPointNum; i++)
	{
		CString rStr, gStr, bStr;
		rStr.Format(_T("%d"), m_checkPoint.check_color[i].r);
		gStr.Format(_T("%d"), m_checkPoint.check_color[i].g);
		bStr.Format(_T("%d"), m_checkPoint.check_color[i].b);
		tableBody.push_back({ rStr, gStr, bStr });
	}

	// 更新表格显示
	m_editTableCheckPoint.SetTableData(
		std::vector<CString>{_T("R"), _T("G"), _T("B")},
		tableBody
	);

	// 更新界面显示的数量
	SetDlgItemInt(IDC_EDIT_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_POINT_NUMBER, m_nCheckPointNum);
}

void C3DLutSubPageRGBCalibrationCfg::OnClickedButton3dlutSubpageRgbCalibrationCfgExport()
{
	// TODO: 在此添加控件通知处理程序代码
	CFileDialog dlg(FALSE, _T("csv"), NULL,
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
		_T("RGB Measure Files (*.csv)|*.csv||"), this);

	if (IDOK != dlg.DoModal())
	{
		return;
	}

	CString pathName = dlg.GetPathName();

	// 写入文件
	CStdioFile file;
	if (file.Open(pathName, CFile::modeCreate | CFile::modeWrite | CFile::typeText))
	{
		file.WriteString(_T("R,G,B\n"));

		for (int i = 0; i < m_nCheckPointNum; i++)
		{
			CString line;
			line.Format(_T("%d,%d,%d\n"), m_checkPoint.check_color[i].r,
				m_checkPoint.check_color[i].g,
				m_checkPoint.check_color[i].b);

			file.WriteString(line);
		}

		file.Close();
	}

	AfxMessageBox("Export RGB Measure Succeeded!", MB_ICONINFORMATION);
}

void C3DLutSubPageRGBCalibrationCfg::GetDataRgbCaliDataIn(RgbCaliDataIn* pRgbCaliDataIn)
{
	int comboColorSpaceIdx = ((CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG))->GetCurSel();
	int comboCaliModeIdx = ((CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_MODE))->GetCurSel();

	pRgbCaliDataIn->sample_level = m_rgbCaliDataInArr[comboColorSpaceIdx].sample_level;
	pRgbCaliDataIn->output_LUT_lvl = m_rgbCaliDataInArr[comboColorSpaceIdx].output_LUT_lvl;
	pRgbCaliDataIn->target_gamma = m_rgbCaliDataInArr[comboColorSpaceIdx].target_gamma;
	pRgbCaliDataIn->target_red_x = m_rgbCaliDataInArr[comboColorSpaceIdx].target_red_x;
	pRgbCaliDataIn->target_red_y = m_rgbCaliDataInArr[comboColorSpaceIdx].target_red_y;
	pRgbCaliDataIn->target_green_x = m_rgbCaliDataInArr[comboColorSpaceIdx].target_green_x;
	pRgbCaliDataIn->target_green_y = m_rgbCaliDataInArr[comboColorSpaceIdx].target_green_y;
	pRgbCaliDataIn->target_blue_x = m_rgbCaliDataInArr[comboColorSpaceIdx].target_blue_x;
	pRgbCaliDataIn->target_blue_y = m_rgbCaliDataInArr[comboColorSpaceIdx].target_blue_y;
	pRgbCaliDataIn->target_white_x = m_rgbCaliDataInArr[comboColorSpaceIdx].target_white_x;
	pRgbCaliDataIn->target_white_y = m_rgbCaliDataInArr[comboColorSpaceIdx].target_white_y;
	pRgbCaliDataIn->calib_mode = m_rgbCaliDataInArr[comboColorSpaceIdx].calib_mode;
	pRgbCaliDataIn->fast_mode_cp_num = m_rgbCaliDataInArr[comboColorSpaceIdx].fast_mode_cp_num;
	pRgbCaliDataIn->JNCD_thr = m_rgbCaliDataInArr[comboColorSpaceIdx].JNCD_thr;
	pRgbCaliDataIn->CT_thr = m_rgbCaliDataInArr[comboColorSpaceIdx].CT_thr;
	pRgbCaliDataIn->target_CT = m_rgbCaliDataInArr[comboColorSpaceIdx].target_CT;

	// coef不赋值

	int checkedOfCheckFlag = ((CButton*)GetDlgItem(IDC_CHECK_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_CHECK_FLAG))->GetCheck();
	pRgbCaliDataIn->check_flag = checkedOfCheckFlag;

	if (comboCaliModeIdx == 2)
	{
		// Fast Calibration
		pRgbCaliDataIn->alpha = m_rgbCaliDataInArr[comboColorSpaceIdx].alpha;
	}
}

void C3DLutSubPageRGBCalibrationCfg::GetDataCheckPoint(CheckPoint* pCheckPoint)
{
	for (int i = 0; i < m_nCheckPointNum; i++)
	{
		pCheckPoint->check_color[i].r = m_checkPoint.check_color[i].r;
		pCheckPoint->check_color[i].g = m_checkPoint.check_color[i].g;
		pCheckPoint->check_color[i].b = m_checkPoint.check_color[i].b;
	}
}

int C3DLutSubPageRGBCalibrationCfg::GetDataColorSpace()
{
	int comboColorSpaceIdx = ((CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG))->GetCurSel();
	return comboColorSpaceIdx;
}

void C3DLutSubPageRGBCalibrationCfg::SetDataSampleLevel(int sampleValue)
{
	CString sampleValueStr;
	sampleValueStr.Format(_T("%d"), sampleValue);

	m_editTable.SetCellValue(0, 1, sampleValueStr);
}

int C3DLutSubPageRGBCalibrationCfg::GetDataSampleLevel()
{
	int comboColorSpaceIdx = ((CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG))->GetCurSel();
	return m_rgbCaliDataInArr[comboColorSpaceIdx].sample_level;
}

int C3DLutSubPageRGBCalibrationCfg::GetDataCheckPointNum()
{
	return m_nCheckPointNum;
}

void C3DLutSubPageRGBCalibrationCfg::UpdateTableCoef()
{
	std::vector<std::vector<CString>> tableBody;

	int comboColorSpaceIdx = ((CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG))->GetCurSel();

	CString coef00Str, coef01Str, coef02Str;
	coef00Str.Format(_T("%d"), m_rgbCaliDataInArr[comboColorSpaceIdx].coef00);
	coef01Str.Format(_T("%d"), m_rgbCaliDataInArr[comboColorSpaceIdx].coef01);
	coef02Str.Format(_T("%d"), m_rgbCaliDataInArr[comboColorSpaceIdx].coef02);
	tableBody.push_back({ _T("coef0"), coef00Str, coef01Str, coef02Str });

	CString coef10Str, coef11Str, coef12Str;
	coef10Str.Format(_T("%d"), m_rgbCaliDataInArr[comboColorSpaceIdx].coef10);
	coef11Str.Format(_T("%d"), m_rgbCaliDataInArr[comboColorSpaceIdx].coef11);
	coef12Str.Format(_T("%d"), m_rgbCaliDataInArr[comboColorSpaceIdx].coef12);
	tableBody.push_back({ _T("coef1"), coef10Str, coef11Str, coef12Str });

	CString coef20Str, coef21Str, coef22Str;
	coef20Str.Format(_T("%d"), m_rgbCaliDataInArr[comboColorSpaceIdx].coef20);
	coef21Str.Format(_T("%d"), m_rgbCaliDataInArr[comboColorSpaceIdx].coef21);
	coef22Str.Format(_T("%d"), m_rgbCaliDataInArr[comboColorSpaceIdx].coef22);
	tableBody.push_back({ _T("coef2"), coef20Str, coef21Str, coef22Str });

	// 更新表格显示
	m_editTableCoef.SetTableData(
		std::vector<CString>{_T(""), _T("coef0"), _T("coef1"), _T("coef2")},
		tableBody
	);

	m_editTableCoef.SetEditableColumns(std::vector<int>{1, 2, 3});

	m_editTableCoef.SetCellValueChangingCallback(
		[this](int row, int column, const CString& oldText, CString& newText)
		{
			int intValue = _ttoi(newText);
			newText.Format("%d", intValue);
			return true;
		});

	m_editTableCoef.SetCellValueChangedCallback(
		[this](int row, int column, const CString& oldText, const CString& newText)
		{
			int comboColorSpaceIdx = ((CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG))->GetCurSel();

			/* 第一列是列头，索引从1开始 */

			// 第一行
			if (row == 0 && column == 1)
			{
				AssignInt(INT_MIN, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].coef00);
			}
			else if (row == 0 && column == 2)
			{
				AssignInt(INT_MIN, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].coef01);
			}
			else if (row == 0 && column == 3)
			{
				AssignInt(INT_MIN, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].coef02);
			}
			// 第二行
			else if (row == 1 && column == 1)
			{
				AssignInt(INT_MIN, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].coef10);
			}
			else if (row == 1 && column == 2)
			{
				AssignInt(INT_MIN, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].coef11);
			}
			else if (row == 1 && column == 3)
			{
				AssignInt(INT_MIN, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].coef12);
			}
			// 第三行
			else if (row == 2 && column == 1)
			{
				AssignInt(INT_MIN, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].coef20);
			}
			else if (row == 2 && column == 2)
			{
				AssignInt(INT_MIN, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].coef21);
			}
			else if (row == 2 && column == 3)
			{
				AssignInt(INT_MIN, newText, m_rgbCaliDataInArr[comboColorSpaceIdx].coef22);
			}
			else
			{
				// Do Nothing
			}
		}
	);
}

int C3DLutSubPageRGBCalibrationCfg::GetDataCalibrationMode()
{
	int comboCaliModeIdx = ((CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_MODE))->GetCurSel();
	return comboCaliModeIdx;
}

void C3DLutSubPageRGBCalibrationCfg::SetDataRgbCaliDataIn(RgbCaliDataIn* pRgbCaliDataIn)
{
	int comboColorSpaceIdx = ((CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG))->GetCurSel();
	int comboCaliModeIdx = ((CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_MODE))->GetCurSel();

	m_rgbCaliDataInArr[comboColorSpaceIdx].sample_level = pRgbCaliDataIn->sample_level;
	m_rgbCaliDataInArr[comboColorSpaceIdx].output_LUT_lvl = pRgbCaliDataIn->output_LUT_lvl;
	m_rgbCaliDataInArr[comboColorSpaceIdx].target_gamma = pRgbCaliDataIn->target_gamma;
	m_rgbCaliDataInArr[comboColorSpaceIdx].target_red_x = pRgbCaliDataIn->target_red_x;
	m_rgbCaliDataInArr[comboColorSpaceIdx].target_red_y = pRgbCaliDataIn->target_red_y;
	m_rgbCaliDataInArr[comboColorSpaceIdx].target_green_x = pRgbCaliDataIn->target_green_x;
	m_rgbCaliDataInArr[comboColorSpaceIdx].target_green_y = pRgbCaliDataIn->target_green_y;
	m_rgbCaliDataInArr[comboColorSpaceIdx].target_blue_x = pRgbCaliDataIn->target_blue_x;
	m_rgbCaliDataInArr[comboColorSpaceIdx].target_blue_y = pRgbCaliDataIn->target_blue_y;
	m_rgbCaliDataInArr[comboColorSpaceIdx].target_white_x = pRgbCaliDataIn->target_white_x;
	m_rgbCaliDataInArr[comboColorSpaceIdx].target_white_y = pRgbCaliDataIn->target_white_y;
	m_rgbCaliDataInArr[comboColorSpaceIdx].JNCD_thr = pRgbCaliDataIn->JNCD_thr;
	m_rgbCaliDataInArr[comboColorSpaceIdx].CT_thr = pRgbCaliDataIn->CT_thr;
	m_rgbCaliDataInArr[comboColorSpaceIdx].target_CT = pRgbCaliDataIn->target_CT;

	if (comboCaliModeIdx == 2)
	{
		// Fast Calibration
		m_rgbCaliDataInArr[comboColorSpaceIdx].alpha = pRgbCaliDataIn->alpha;
	}

	m_rgbCaliDataInArr[comboColorSpaceIdx].calib_mode = pRgbCaliDataIn->calib_mode;
	m_rgbCaliDataInArr[comboColorSpaceIdx].fast_mode_cp_num = pRgbCaliDataIn->fast_mode_cp_num;
}

void C3DLutSubPageRGBCalibrationCfg::SetDataCheckPoint(CheckPoint* pCheckPoint, int checkPointNum)
{
	m_nCheckPointNum = checkPointNum;

	for (int i = 0; i < m_nCheckPointNum; i++)
	{
		m_checkPoint.check_color[i].r = pCheckPoint->check_color[i].r;
		m_checkPoint.check_color[i].g = pCheckPoint->check_color[i].g;
		m_checkPoint.check_color[i].b = pCheckPoint->check_color[i].b;
	}
}

void C3DLutSubPageRGBCalibrationCfg::UpdateUi()
{
	int comboColorSpaceIdx = ((CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG))->GetCurSel();
	int comboCaliModeIdx = ((CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG_MODE))->GetCurSel();

	UpdateTableColorSpace(comboColorSpaceIdx, comboCaliModeIdx);
	UpdateHiddenControl(comboCaliModeIdx);

	UpdateTableCheckPoint();
}

void C3DLutSubPageRGBCalibrationCfg::SetDataColorSpace(int colorSpace)
{
	((CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG))->SetCurSel(colorSpace);
}