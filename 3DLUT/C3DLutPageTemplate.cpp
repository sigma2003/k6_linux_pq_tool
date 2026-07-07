// 3dlut/C3DLutPageTemplate.cpp: 实现文件
//

#include "stdafx.h"
#include "math.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutPageTemplate.h"
#include "GlobalDataOf3DLut.h"
#include "Lut3DUtil.h"
#include "../Log/AppLogger.h"

// 自定义消息
#define WM_THREAD_PROGRESS_HSV_CALIBRATION (WM_USER + 199)
#define WM_THREAD_COMPLETE_HVS_CALIBRATION (WM_USER + 200)
#define WM_THREAD_EXCEPTION_HVS_CALIBRATION (WM_USER + 201)

extern CFrmConnect* g_CFrmConnect;

C3DLutPageTemplate* C3DLutPageTemplate::p_pageTemplateSingleton = nullptr;

// C3DLutPageTemplate 对话框

IMPLEMENT_DYNAMIC(C3DLutPageTemplate, CDialogEx)

C3DLutPageTemplate::C3DLutPageTemplate(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_PAGE_TEMPLATE, pParent)
	, m_tabSubPageLumaBin0(0)
	, m_tabSubPageLumaBin1(1)
	, m_tabSubPageLumaBin2(2)
	, m_tabSubPageLumaBin3(3)
{
	p_pageTemplateSingleton = this;

	// 该界面需要LutTable数据，指向同一块内存
	m_tabSubPageLoopHsvTuning.SetDataLutTable(&m_lut3DMainData.lut_tables);
}

C3DLutPageTemplate::~C3DLutPageTemplate()
{
}

void C3DLutPageTemplate::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB_3DLUT_PAGE_TEMPLATE_TAB, m_tabCtrlSubPage);
	DDX_Control(pDX, IDC_LIST_3DLUT_PAGE_TEMPLATE_RIGHT_TABLE, m_lutTable);
}


BEGIN_MESSAGE_MAP(C3DLutPageTemplate, CDialogEx)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_3DLUT_PAGE_TEMPLATE_TAB, &C3DLutPageTemplate::OnSelchangeTab3dlutPageTemplateTab)
	ON_WM_DESTROY()
	ON_CBN_SELCHANGE(IDC_COMBO_3DLUT_PAGE_TEMPLATE_TABLE_INDEX, &C3DLutPageTemplate::OnSelchangeCombo3dlutPageTemplateTableIndex)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_EXPORTTUNING, &C3DLutPageTemplate::OnClickedButton3dlutPageTemplateExporttuning)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_IMPORTTUNING, &C3DLutPageTemplate::OnClickedButton3dlutPageTemplateImporttuning)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_IMPORTRGB, &C3DLutPageTemplate::OnClickedButton3dlutPageTemplateImportrgb)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_EXPORTRGB, &C3DLutPageTemplate::OnClickedButton3dlutPageTemplateExportrgb)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_CALI, &C3DLutPageTemplate::OnClickedButton3dlutPageTemplateCali)
	ON_MESSAGE(WM_THREAD_PROGRESS_HSV_CALIBRATION, &C3DLutPageTemplate::OnThreadProgressHsvCalibration)
	ON_MESSAGE(WM_THREAD_COMPLETE_HVS_CALIBRATION, &C3DLutPageTemplate::OnThreadCompleteHsvCalibration)
	ON_MESSAGE(WM_THREAD_EXCEPTION_HVS_CALIBRATION, &C3DLutPageTemplate::OnThreadExceptionHsvCalibration)
	ON_CBN_SELCHANGE(IDC_COMBO_3DLUT_PAGE_TEMPLATE_CALI_RESULTS, &C3DLutPageTemplate::OnSelchangeCombo3dlutPageTemplateCaliResults)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_UNCALI, &C3DLutPageTemplate::OnClickedButton3dlutPageTemplateUncali)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_RECALI, &C3DLutPageTemplate::OnClickedButton3dlutPageTemplateRecali)
END_MESSAGE_MAP()

void C3DLutPageTemplate::InitTabItem(int tabIdx, CString tabName, UINT nIDTemplate, CDialogEx& tabContent) {
	// 插入tab页签
	m_tabCtrlSubPage.InsertItem(tabIdx, tabName);

	// 创建tab内容
	tabContent.Create(nIDTemplate, &m_tabCtrlSubPage);

	// 计算tab可视化区域
	CRect clientRect;
	m_tabCtrlSubPage.GetClientRect(&clientRect);
	m_tabCtrlSubPage.AdjustRect(FALSE, &clientRect);
	// clientRect.DeflateRect(4, 4);

	tabContent.MoveWindow(&clientRect);
	tabContent.ShowWindow(tabIdx == 0 ? SW_SHOW : SW_HIDE);

	// 加入tab列表
	m_tabSubPageList.push_back(&tabContent);
}

void C3DLutPageTemplate::InitComboItem()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_PAGE_TEMPLATE_TABLE_INDEX);
	pCombo->ResetContent();

	for (int i = 0; i < m_nLutTableCnt; i++) {
		CString comboName;
		comboName.Format(_T("Lut Table%d"), i);
		pCombo->AddString(comboName);
	}

	pCombo->SetCurSel(0);
}

void C3DLutPageTemplate::InitCheckBoxItem()
{
	((CButton*)GetDlgItem(IDC_CHECK_3DLUT_PAGE_TEMPLATE_MERGECALI))->SetCheck(m_lut3DMainData.info.common.calibration_enable);
	((CButton*)GetDlgItem(IDC_CHECK_3DLUT_PAGE_TEMPLATE_MERGEHSV))->SetCheck(m_lut3DMainData.info.common.hsv_enable);
	((CButton*)GetDlgItem(IDC_CHECK_3DLUT_PAGE_TEMPLATE_MERGESKIN))->SetCheck(m_lut3DMainData.info.common.protect_enable);
}

BOOL C3DLutPageTemplate::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	InitTabItem(0, _T("Luma Bin 0"), IDD_DIALOG_3DLUT_SUBPAGE_LUMABIN, m_tabSubPageLumaBin0);
	InitTabItem(1, _T("Luma Bin 1"), IDD_DIALOG_3DLUT_SUBPAGE_LUMABIN, m_tabSubPageLumaBin1);
	InitTabItem(2, _T("Luma Bin 2"), IDD_DIALOG_3DLUT_SUBPAGE_LUMABIN, m_tabSubPageLumaBin2);
	InitTabItem(3, _T("Luma Bin 3"), IDD_DIALOG_3DLUT_SUBPAGE_LUMABIN, m_tabSubPageLumaBin3);
	InitTabItem(4, _T("Hue Offset"), IDD_DIALOG_3DLUT_SUBPAGE_HUEOFFSET, m_tabSubPageHueOffset);
	InitTabItem(5, _T("RGB Calibration Cfg"), IDD_DIALOG_3DLUT_SUBPAGE_RGB_CALIBRATION_CFG, m_tabSubPageRGBCali);
	InitTabItem(6, _T("Color Protect"), IDD_DIALOG_3DLUT_SUBPAGE_COLOR_PROTECT, m_tabSubPageColorProtect);
	InitTabItem(7, _T("Loop HSV Tuning"), IDD_DIALOG_3DLUT_SUBPAGE_LOOP_HSV_TUNING, m_tabSubPageLoopHsvTuning);

	// 与需求方确认该界面不实现
	// InitTabItem(8, _T("Read Color Value"), IDD_DIALOG_3DLUT_SUBPAGE_READ_COLOR_VALUE, m_tabSubPageReadColorValue);

	InitComboItem();

	InitCheckBoxItem();

	// 右上按钮组状态，默认禁用
	GetDlgItem(IDC_COMBO_3DLUT_PAGE_TEMPLATE_CALI_RESULTS)->EnableWindow(FALSE);
	GetDlgItem(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_UNCALI)->EnableWindow(FALSE);
	GetDlgItem(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_RECALI)->EnableWindow(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void C3DLutPageTemplate::OnSelchangeTab3dlutPageTemplateTab(NMHDR* pNMHDR, LRESULT* pResult)
{
	// TODO: 在此添加控件通知处理程序代码
	UNREFERENCED_PARAMETER(pNMHDR);

	int selectedIndex = m_tabCtrlSubPage.GetCurSel();
	for (int i = 0; i < static_cast<int>(m_tabSubPageList.size()); i++) {
		m_tabSubPageList[i]->ShowWindow(i == selectedIndex ? SW_SHOW : SW_HIDE);
	}

	*pResult = 0;
}

void C3DLutPageTemplate::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 在此处添加消息处理程序代码
	for (auto* pPage : m_tabSubPageList) {
		pPage->DestroyWindow();  // 销毁窗口
	}
	m_tabSubPageList.clear();

	m_tabCtrlSubPage.DeleteAllItems();
}

void C3DLutPageTemplate::UpdateLutTable()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_PAGE_TEMPLATE_TABLE_INDEX);
	int tableIdx = pCombo->GetCurSel();

	if (tableIdx < 0 || tableIdx >= m_nLutTableCnt)
	{
		return;
	}

	Dpy3DLut* pDpy3DLutArr[] = { m_lut3DMainData.lut_tables.lut0 ,
		m_lut3DMainData.lut_tables.lut1,
		m_lut3DMainData.lut_tables.lut2 ,
		m_lut3DMainData.lut_tables.lut3 ,
		m_lut3DMainData.lut_tables.lut4 ,
		m_lut3DMainData.lut_tables.lut5 ,
		m_lut3DMainData.lut_tables.lut6 ,
		m_lut3DMainData.lut_tables.lut7
	};

	size_t nDpy3DLutArr[] = { _countof(m_lut3DMainData.lut_tables.lut0),
		_countof(m_lut3DMainData.lut_tables.lut1),
		_countof(m_lut3DMainData.lut_tables.lut2),
		_countof(m_lut3DMainData.lut_tables.lut3),
		_countof(m_lut3DMainData.lut_tables.lut4),
		_countof(m_lut3DMainData.lut_tables.lut5),
		_countof(m_lut3DMainData.lut_tables.lut6),
		_countof(m_lut3DMainData.lut_tables.lut7)
	};

	Dpy3DLut* pLutTable = pDpy3DLutArr[tableIdx];
	size_t nLutTableLen = nDpy3DLutArr[tableIdx];

	std::vector<std::vector<CString>> tableBody;
	for (int i = 0; i < nLutTableLen; i++) {
		CString rowIdx;
		CString colR;
		CString colG;
		CString colB;

		rowIdx.Format(_T("%d"), i);
		colR.Format(_T("%d"), pLutTable[i].r);
		colG.Format(_T("%d"), pLutTable[i].g);
		colB.Format(_T("%d"), pLutTable[i].b);

		tableBody.push_back({ rowIdx, colR, colG, colB });
	}

	m_lutTable.SetTableData(
		std::vector<CString>{_T(""), _T("R"), _T("G"), _T("B")},
		tableBody
	);
}

void C3DLutPageTemplate::OnSelchangeCombo3dlutPageTemplateTableIndex()
{
	// TODO: 在此添加控件通知处理程序代码
	LOG_INFO(_T("Click Lut Table Index comboBox."));
	UpdateLutTable();
}

void C3DLutPageTemplate::SetMemory(Lut3DMain* pLut3DMainData)
{
	memcpy(&m_lut3DMainData, pLut3DMainData, sizeof(Lut3DMain));

	// 拆分&设置Luma Bin 0~3 / Hue Offset数据
	Bit32ToInfo();
	SetCalibrationInfo();

	// 设置Color Protect数据
	m_tabSubPageColorProtect.SetData(m_lut3DMainData.info.color_protect);
}

void C3DLutPageTemplate::UpdateUi()
{
	// 更新右侧Lut Table
	UpdateLutTable();

	// 更新左侧Tab页签		
	m_tabSubPageLumaBin0.UpdateUi();
	m_tabSubPageLumaBin1.UpdateUi();
	m_tabSubPageLumaBin2.UpdateUi();
	m_tabSubPageLumaBin3.UpdateUi();

	m_tabSubPageHueOffset.UpdateUi();
	m_tabSubPageColorProtect.UpdateUi();

	// 更新上方CheckBox
	InitCheckBoxItem();
}

void C3DLutPageTemplate::Bit32ToInfo()
{
	int hueIdx = 0;
	int satIdx = 0;
	int lumIdx = 0;

	for (int infoIdx = 1; infoIdx < 1025; infoIdx++)
	{
		m_lut3DMainData.info.tuning_info[infoIdx - 1].hue_idx = hueIdx;
		m_lut3DMainData.info.tuning_info[infoIdx - 1].sat_idx = satIdx;
		m_lut3DMainData.info.tuning_info[infoIdx - 1].luma_idx = lumIdx;

		lumIdx++;
		if (lumIdx % 4 == 0)
		{
			lumIdx = 0;
		}

		if (infoIdx % 32 == 0)
		{
			hueIdx++;
		}

		if (infoIdx % 4 == 0)
		{
			satIdx++;
			if (satIdx == 8)
			{
				satIdx = 0;
			}
		}
	}
}

void C3DLutPageTemplate::SetCalibrationInfo()
{
	float step = GlobalDataOf3DLut::GetInstance().GetStepHueOffset();

	// Hue Offset界面操作是整数
	Lut3DHsvItemDataOffsetHue dataHueOffset[32];

	// Luma和Satbin界面操作是小数
	Lut3DHsvItemData dataLuma[4][32];
	Lut3DHsvItemData dataSatbin[4][8][32];

	for (int i = 0; i < _countof(m_lut3DMainData.info.tuning_info); i++)
	{
		Lut3DHsvTuningInfo info = m_lut3DMainData.info.tuning_info[i];
		int hueIdx = info.hue_idx;
		int satIdx = info.sat_idx;
		int lumIdx = info.luma_idx;

		dataSatbin[lumIdx][satIdx][hueIdx].dx = hueIdx;
		dataSatbin[lumIdx][satIdx][hueIdx].value = info.sat;

		if (satIdx == 0)
		{
			dataLuma[lumIdx][hueIdx].dx = hueIdx;
			dataLuma[lumIdx][hueIdx].value = info.luma;
		}

		if (i % 32 == 0)
		{
			dataHueOffset[hueIdx].dx = hueIdx;
			dataHueOffset[hueIdx].value = int(info.hue_offset / step);
		}
	}

	m_tabSubPageLumaBin0.SetDataLuma(&dataLuma[0][0], 32);
	m_tabSubPageLumaBin1.SetDataLuma(&dataLuma[1][0], 32);
	m_tabSubPageLumaBin2.SetDataLuma(&dataLuma[2][0], 32);
	m_tabSubPageLumaBin3.SetDataLuma(&dataLuma[3][0], 32);

	m_tabSubPageLumaBin0.SetDataSatbin(&dataSatbin[0][0][0], 8, 32);
	m_tabSubPageLumaBin1.SetDataSatbin(&dataSatbin[1][0][0], 8, 32);
	m_tabSubPageLumaBin2.SetDataSatbin(&dataSatbin[2][0][0], 8, 32);
	m_tabSubPageLumaBin3.SetDataSatbin(&dataSatbin[3][0][0], 8, 32);

	m_tabSubPageHueOffset.SetData(dataHueOffset, 32);
}

BOOL C3DLutPageTemplate::OnCommand(WPARAM wParam, LPARAM lParam)
{
	// TODO: 在此添加专用代码和/或调用基类
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
	case BN_CLICKED: // 点击CheckBox
		if (nCtrlID == IDC_CHECK_3DLUT_PAGE_TEMPLATE_MERGECALI)
		{
			m_lut3DMainData.info.common.calibration_enable = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_3DLUT_PAGE_TEMPLATE_MERGEHSV)
		{
			m_lut3DMainData.info.common.hsv_enable = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_3DLUT_PAGE_TEMPLATE_MERGESKIN)
		{
			m_lut3DMainData.info.common.protect_enable = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_3DLUT_PAGE_TEMPLATE_LUMALOCK)
		{
			BOOL enable = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
			GlobalDataOf3DLut::GetInstance().SetTopLumaLock(enable);
		}
		else if (nCtrlID == IDC_CHECK_3DLUT_PAGE_TEMPLATE_HUELOCK)
		{
			BOOL enable = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
			GlobalDataOf3DLut::GetInstance().SetTopHueLock(enable);
		}
		break;
	default:
		break;
	}
	return CDialogEx::OnCommand(wParam, lParam);
}

void C3DLutPageTemplate::GetMemory(Lut3DMain* pLut3DMainData)
{
	/*
	info:
	{
		hsv: [1024]
		tuning_info: [1024]
		color_protect: {hue_th1, hue_th2, ...}
		common: {calibration_enable, hsv_enable, protect_enable}
	}
	lut_tables: [长度不一样] * 8
	*/

	// 获取info.tuning_info
	GetCalibrationInfo();
	InfoToBit32();

	// 获取info.color_protect
	m_lut3DMainData.info.color_protect = m_tabSubPageColorProtect.GetData();

	// 获取info.common, 界面与当前内存值m_lut3DMainData一致

	// 获取lut_tables, 可能被校准
	memcpy(&pLut3DMainData->lut_tables, &m_lut3DMainData.lut_tables, sizeof(m_lut3DMainData.lut_tables));

	// 赋值
	memcpy(pLut3DMainData, &m_lut3DMainData, sizeof(Lut3DMain));
}

void C3DLutPageTemplate::InfoToBit32()
{
	// 计算HSV, 暂未找到使用场景
}

void C3DLutPageTemplate::GetCalibrationInfo()
{
	float step = GlobalDataOf3DLut::GetInstance().GetStepHueOffset();

	// Hue Offset界面操作是整数
	Lut3DHsvItemDataOffsetHue dataHueOffset[32];

	// Luma和Satbin界面操作是小数
	Lut3DHsvItemData dataLuma[4][32];
	Lut3DHsvItemData dataSatbin[4][8][32];

	m_tabSubPageLumaBin0.GetDataLuma(&dataLuma[0][0], 32);
	m_tabSubPageLumaBin1.GetDataLuma(&dataLuma[1][0], 32);
	m_tabSubPageLumaBin2.GetDataLuma(&dataLuma[2][0], 32);
	m_tabSubPageLumaBin3.GetDataLuma(&dataLuma[3][0], 32);

	m_tabSubPageLumaBin0.GetDataSatbin(&dataSatbin[0][0][0], 8, 32);
	m_tabSubPageLumaBin1.GetDataSatbin(&dataSatbin[1][0][0], 8, 32);
	m_tabSubPageLumaBin2.GetDataSatbin(&dataSatbin[2][0][0], 8, 32);
	m_tabSubPageLumaBin3.GetDataSatbin(&dataSatbin[3][0][0], 8, 32);

	m_tabSubPageHueOffset.GetData(dataHueOffset, 32);

	int hueIdx = 0;
	int satIdx = 0;
	int lumIdx = 0;

	for (int i = 1; i < _countof(m_lut3DMainData.info.tuning_info) + 1; i++)
	{
		Lut3DHsvTuningInfo* info = &m_lut3DMainData.info.tuning_info[i - 1];
		info->hue_idx = hueIdx;
		info->sat_idx = satIdx;
		info->luma_idx = lumIdx;

		info->hue_offset = dataHueOffset[hueIdx].value * step;
		info->sat = round(dataSatbin[lumIdx][satIdx][hueIdx].value * 100) / 100; // 保留两位小数
		info->luma = dataLuma[lumIdx][hueIdx].value;

		lumIdx++;
		if (lumIdx % 4 == 0)
		{
			lumIdx = 0;
		}

		if (i % 32 == 0)
		{
			hueIdx++;
		}

		if (i % 4 == 0)
		{
			satIdx++;
			if (satIdx == 8)
			{
				satIdx = 0;
			}
		}
	}
}

void C3DLutPageTemplate::OnClickedButton3dlutPageTemplateExporttuning()
{
	// TODO: 在此添加控件通知处理程序代码
	LOG_INFO(_T("Click Export Tuning Info button."));

	CFileDialog dlg(FALSE, _T("txt"), _T("TuningInfo.txt"),
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
		_T("Tuning Info Files (*.txt)|*.txt||"), this);

	if (IDOK != dlg.DoModal())
	{
		return;
	}

	CString pathName = dlg.GetPathName();

	// 获取数据
	GetCalibrationInfo();

	// 写入文件
	CStdioFile file;
	if (file.Open(pathName, CFile::modeCreate | CFile::modeWrite | CFile::typeText))
	{
		for (int i = 0; i < _countof(m_lut3DMainData.info.tuning_info); i++)
		{
			CString lineStr;

			lineStr.Format(_T("%d %d %d %.4f %.4f %.4f\n"), m_lut3DMainData.info.tuning_info[i].hue_idx,
				m_lut3DMainData.info.tuning_info[i].sat_idx,
				m_lut3DMainData.info.tuning_info[i].luma_idx,
				m_lut3DMainData.info.tuning_info[i].hue_offset,
				m_lut3DMainData.info.tuning_info[i].sat,
				m_lut3DMainData.info.tuning_info[i].luma);

			file.WriteString(lineStr);
		}

		file.Close();
	}

	CString logMsg = _T("Export Tuning Info Succeeded!");
	AfxMessageBox(logMsg, MB_ICONINFORMATION);
	LOG_INFO(logMsg);
}

void C3DLutPageTemplate::OnClickedButton3dlutPageTemplateImporttuning()
{
	// TODO: 在此添加控件通知处理程序代码
	LOG_INFO(_T("Click Import Tuning Info button."));

	CFileDialog dlg(TRUE, _T("txt"), NULL, OFN_FILEMUSTEXIST, _T("Tuning Info Files (*.txt)|*.txt||"), this);
	if (IDOK != dlg.DoModal())
	{
		return;
	}
	// 临时保存txt内容
	Lut3DHsvTuningInfo tuning_info[1024];

	CString strFilePath = dlg.GetPathName();
	CStdioFile file;
	if (file.Open(strFilePath, CFile::modeRead | CFile::typeText))
	{
		CString lineStr;
		int i = 0;
		while (file.ReadString(lineStr))
		{
			int n1, n2, n3;
			float f1, f2, f3;

			int nResult = _stscanf_s(lineStr, _T("%d %d %d %f %f %f"), &n1, &n2, &n3, &f1, &f2, &f3);
			if (nResult != 6)
			{
				CString msg;
				msg.Format(_T("Import TuningInfo.txt Failed. Bad format: %s"), lineStr);
				AfxMessageBox(msg);
				return;
			}

			if (i >= _countof(tuning_info))
			{
				CString msg;
				msg.Format(_T("Import TuningInfo.txt Failed. Lenght of TuningInfo.txt should be %d, current value is %d"),
					_countof(tuning_info),
					i);
				AfxMessageBox(msg);
				return;
			}

			tuning_info[i].hue_idx = n1;
			tuning_info[i].sat_idx = n2;
			tuning_info[i].luma_idx = n3;
			tuning_info[i].hue_offset = f1;
			tuning_info[i].sat = f2;
			tuning_info[i].luma = f3;

			i++;
		}
		file.Close();

		// txt内容复制到正式内存
		memcpy(m_lut3DMainData.info.tuning_info, tuning_info, sizeof(tuning_info));

		// 设置数据
		SetCalibrationInfo();

		// 刷新界面
		UpdateUi();
	}

	CString logMsg = _T("Import TuningInfo.txt Succeeded!");
	AfxMessageBox(logMsg, MB_ICONINFORMATION);
	LOG_INFO(logMsg);
}

void C3DLutPageTemplate::OnClickedButton3dlutPageTemplateExportrgb()
{
	// TODO: 在此添加控件通知处理程序代码
	LOG_INFO(_T("Click Export Rgb Measure button."));

	CFileDialog dlg(FALSE, _T("csv"), _T("RgbMeasureInfo.csv"),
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
		file.WriteString(_T("r,g,b,x,y,lv\n"));

		for (int i = 0; i < m_nMeasureResultListCount; i++)
		{
			ULONG r, g, b;
			getRGBFromI(m_measureResultList[i].color, r, g, b);

			CString line;
			line.Format(_T("%lu,%lu,%lu,%.4f,%.4f,%.4f\n"), r, g, b,
				m_measureResultList[i].x, m_measureResultList[i].y, m_measureResultList[i].lv);

			file.WriteString(line);
		}
		file.Close();
	}

	CString logMsg = _T("Export RGB Measure Succeeded!");
	AfxMessageBox(logMsg, MB_ICONINFORMATION);
	LOG_INFO(logMsg);
}

void C3DLutPageTemplate::getRGBFromI(ULONG inRGB, ULONG& outR, ULONG& outG, ULONG& outB)
{
	outB = (inRGB >> 16) & 255;
	outG = (inRGB >> 8) & 255;
	outR = inRGB & 255;
}

ULONG C3DLutPageTemplate::getIFromRGB(ULONG red, ULONG green, ULONG blue)
{
	return (blue << 16) + (green << 8) + red;
}

void C3DLutPageTemplate::OnClickedButton3dlutPageTemplateImportrgb()
{
	// TODO: 在此添加控件通知处理程序代码
	LOG_INFO(_T("Click Import Rgb Measure button."));

	CFileDialog dlg(TRUE, _T("csv"), NULL, OFN_FILEMUSTEXIST, _T("RGB Measure Files (*.csv)|*.csv||"), this);
	if (IDOK != dlg.DoModal())
	{
		return;
	}

	CString strFilePath = dlg.GetPathName();

	memset(m_measureResultList, 0, sizeof(m_measureResultList));
	m_nMeasureResultListIndex = 0; // 接收索引置为0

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

			ULONG red, green, blue;
			float x, y, lv;
			int nResult = _stscanf_s(lineStr, _T("%lu,%lu,%lu,%f,%f,%f"), &red, &green, &blue, &x, &y, &lv);

			m_measureResultList[idx].index = idx;
			m_measureResultList[idx].color = getIFromRGB(red, green, blue);
			m_measureResultList[idx].x = x;
			m_measureResultList[idx].y = y;
			m_measureResultList[idx].lv = lv;

			idx++;
		}

		file.Close();

		// 数据个数
		m_nMeasureResultListCount = idx;

		// 设置RGB Calibration Cfg的Sample Level
		int sampleValue = int(round(pow(m_nMeasureResultListCount - 4, 1.0 / 3)));
		m_tabSubPageRGBCali.SetDataSampleLevel(sampleValue);
	}

	CString logMsg = _T("Import RGB Measure Succeeded!");
	AfxMessageBox(logMsg, MB_ICONINFORMATION);
	LOG_INFO(logMsg);
}

void C3DLutPageTemplate::TransferData(LPBYTE buf, UINT len, UINT nCookie, UINT eUIDataID)
{
	if (p_pageTemplateSingleton->m_nMeasureResultListIndex >= MEASURE_RESV_ITEM_LEN)
	{
		return;
	}

	memmove(&p_pageTemplateSingleton->m_measureResultList[p_pageTemplateSingleton->m_nMeasureResultListIndex], buf, len);
	p_pageTemplateSingleton->m_nMeasureResultListIndex++;
}

void C3DLutPageTemplate::UpdateProgress(UINT nProgress, UINT nCookie, UINT eUIProcessID)
{
	int progress = int(nProgress * 50.0 / 100);
	CString msgProgress;
	msgProgress.Format(_T("Calibration Progress(Register) %d%%"), progress);

	DebugLogPrint(_T("%s\r\n"), msgProgress);

	if (nProgress == 100)
	{
		// 触发OnCompleteMeasureData()线程处理
		p_pageTemplateSingleton->OnCompleteMeasureData();
	}
}

void C3DLutPageTemplate::OutputText(LPCTSTR lpszStr, UINT nCookie, UINT eUITextID)
{
	DebugLogPrint(lpszStr);
}

void C3DLutPageTemplate::OnClickedButton3dlutPageTemplateCali()
{
	// TODO: 在此添加控件通知处理程序代码
	LOG_INFO(_T("Click Calitration button."));

	BOOL useRGBMeasureFile = ((CButton*)GetDlgItem(IDC_CHECK_3DLUT_PAGE_TEMPLATE_USERGB))->GetCheck();
	if (useRGBMeasureFile && m_lut3DMainData.info.common.calibration_enable && m_nMeasureResultListCount)
	{
		// OnCompleteMeasureData中，对calibration_enable判断，用到m_measureResultList
		CString logMsg = _T("Please Import Local RgbMeasureFile");
		AfxMessageBox(logMsg, MB_ICONERROR);
		LOG_ERROR(logMsg);

		return;
	}

	GetDlgItem(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_CALI)->EnableWindow(FALSE);
	if (!useRGBMeasureFile && m_lut3DMainData.info.common.calibration_enable)
	{
		if (m_calibrationCurrentRunType == E_CALI_LAST)
		{
			LOG_INFO(_T("Register UI Interface."));
			g_CFrmConnect->RegisterUIInterface(OutputText, UpdateProgress, TransferData);

			ULONG* points = nullptr;
			BOOL ret = CreateMeasureData(points, m_nMeasureResultListCount);
			if (!ret) {
				CString logMsg = _T("Create Measure Data failed!");
				AfxMessageBox(logMsg);
				LOG_ERROR(logMsg);

				GetDlgItem(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_CALI)->EnableWindow(TRUE);
				return;
			}

			CString logMsg;
			logMsg.Format(_T("Set Point, measure result list count: %d."), m_nMeasureResultListCount);
			LOG_INFO(logMsg);

			g_CFrmConnect->SetPoint(E_MEASURE, points, m_nMeasureResultListCount);

			delete[] points;
			points = nullptr;

			LOG_INFO(_T("Start Calitration."));
			ret = g_CFrmConnect->StartCali(E_MEASURE, NULL);
			if (ret)
			{
				m_calibrationCurrentRunType = E_MEASURE;
				GetDlgItem(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_CALI)->SetWindowTextA(_T("Stop"));
				LOG_INFO(_T("Calibration state is Stop."));
			}
			else
			{
				m_nMeasureResultListCount = 0;

				CString logMsg = _T("Please Connect CA and Dut!");
				AfxMessageBox(logMsg, MB_ICONERROR);
				LOG_INFO(logMsg);
			}
		}
		else {
			LOG_INFO(_T("Stop Calibration."));
			g_CFrmConnect->StopCali(E_MEASURE);
		}

		GetDlgItem(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_CALI)->EnableWindow(TRUE);
	}
	else
	{
		/* OnCompleteMeasureData中调用Kernel接口 */
		LOG_INFO(_T("Trigger function: OnCompleteMeasureData"));
		OnCompleteMeasureData();
	}
}

BOOL C3DLutPageTemplate::CreateMeasureData(ULONG*& pMeasureData, int& measureDataCount)
{
	int caliMode = m_tabSubPageRGBCali.GetDataCalibrationMode();
	int sampleLevel = m_tabSubPageRGBCali.GetDataSampleLevel();
	int idx = 0;

	if (caliMode != 2)
	{
		LOG_INFO(_T("Calibration Mode is not 2."));

		// 不是Fast Calibration
		measureDataCount = 4 + sampleLevel * sampleLevel * sampleLevel;
		pMeasureData = new ULONG[measureDataCount];

		memset(m_measureResultList, 0, sizeof(m_measureResultList));
		m_nMeasureResultListIndex = 0;

		pMeasureData[idx] = getIFromRGB(255, 0, 0);
		idx++;

		pMeasureData[idx] = getIFromRGB(0, 255, 0);
		idx++;

		pMeasureData[idx] = getIFromRGB(0, 0, 255);
		idx++;

		pMeasureData[idx] = getIFromRGB(255, 255, 255);
		idx++;

		if (caliMode == 3)
		{
			// CCM
			LOG_INFO(_T("Calibration Mode is 3."));
			measureDataCount = 4;
			return TRUE;
		}

		if (sampleLevel == 1)
		{
			CString logMsg = _T("Sample level cannot be 1.");
			AfxMessageBox(logMsg);
			LOG_ERROR(logMsg);

			delete[]pMeasureData;
			return FALSE;
		}

		for (int i = 0; i < sampleLevel; i++)
		{
			for (int j = 0; j < sampleLevel; j++)
			{
				for (int k = 0; k < sampleLevel; k++)
				{
					double r = i * 1.0 / (sampleLevel - 1) * 255.0;
					double g = j * 1.0 / (sampleLevel - 1) * 255.0;
					double b = k * 1.0 / (sampleLevel - 1) * 255.0;

					pMeasureData[idx] = getIFromRGB(int(r), int(g), int(b));
					idx++;
				}
			}
		}

		LOG_INFO(_T("Create Measure Data Success."));
		return TRUE;
	}
	else
	{
		LOG_INFO(_T("Calibration Mode is 2."));

		// Fast Calibration
		if (sampleLevel % 2 != 0)
		{
			CString msg;
			msg.Format(_T("Sample level must be even number, current value %d"), sampleLevel);
			AfxMessageBox(msg);
			LOG_ERROR(msg);

			delete[]pMeasureData;
			return FALSE;
		}

		measureDataCount = 4 + sampleLevel * sampleLevel * sampleLevel;
		pMeasureData = new ULONG[measureDataCount];

		memset(m_measureResultList, 0, sizeof(m_measureResultList));
		m_nMeasureResultListIndex = 0;

		pMeasureData[idx] = getIFromRGB(255, 0, 0);
		idx++;

		pMeasureData[idx] = getIFromRGB(0, 255, 0);
		idx++;

		pMeasureData[idx] = getIFromRGB(0, 0, 255);
		idx++;

		pMeasureData[idx] = getIFromRGB(255, 255, 255);
		idx++;

		if (sampleLevel == 2)
		{
			CString logMsg = _T("Sample level cannot be 2.");
			AfxMessageBox(logMsg);
			LOG_ERROR(logMsg);

			delete[]pMeasureData;
			return FALSE;
		}

		int l = sampleLevel / 2;
		for (int i = 0; i < sampleLevel; i++)
		{
			for (int j = 0; j < sampleLevel; j++)
			{
				for (int k = 0; k < sampleLevel; k++)
				{
					int r, g, b;

					if (i < l)
					{
						r = 0 + 127 / (l - 1) * i;
					}
					else
					{
						r = 129 + 127 / (l - 1) * (i - 1);
					}

					if (j < 1)
					{
						g = 0 + 127 / (l - 1) * j;
					}
					else
					{
						g = 129 + 127 / (l - 1) * (j - l);
					}

					if (k < 1)
					{
						b = 0 + 127 / (l - 1) * k;
					}
					else
					{
						b = 129 + 127 / (l - 1) * (k - l);
					}

					pMeasureData[idx] = getIFromRGB(r, g, b);
					idx++;
				}
			}
		}

		LOG_INFO(_T("Create Measure Data Success."));
		return TRUE;
	}
}

void C3DLutPageTemplate::OnCompleteMeasureData()
{
	// 线程中释放
	HsvCalibrationThreadParam* param = new HsvCalibrationThreadParam();

	/* FLAG MERGE: 三个复选框 */
	param->flagMerge.flag_merge_calibration = m_lut3DMainData.info.common.calibration_enable;
	param->flagMerge.flag_merge_hsv_tuning = m_lut3DMainData.info.common.hsv_enable;
	param->flagMerge.flag_merge_skin_protection = m_lut3DMainData.info.common.protect_enable;

	/* RGB Calibration Cfg界面数据, sample value, ... */
	m_tabSubPageRGBCali.GetDataRgbCaliDataIn(&param->rgbCaliDataIn);

	/* 缓存特有参数 */
	param->colorSpace = m_tabSubPageRGBCali.GetDataColorSpace();

	/* Tuning Info数据, hue_idx, sat_idx, ..., 调用GetCalibrationInfo() */
	GetCalibrationInfo(); // 存储于m_lut3DMainData.info.tuning_info
	memcpy(param->tuning_info, m_lut3DMainData.info.tuning_info, sizeof(param->tuning_info));

	/* Color Protect界面数据, hue_th1, ...*/
	param->color_protect = m_tabSubPageColorProtect.GetData();

	/* RGB Calibration Cfg界面数据, CheckPoint数据 */
	m_tabSubPageRGBCali.GetDataCheckPoint(&param->checkPoint);

	/* 缓存特有参数 */
	param->checkPointNum = m_tabSubPageRGBCali.GetDataCheckPointNum();

	/* RGB Measure导入数据,  */
	memcpy(param->measureResultList, m_measureResultList, sizeof(param->measureResultList));

	/* 窗口句柄 */
	param->hWnd = GetSafeHwnd();

	// 添加输入缓存
	m_vectorOfHsvCalibrationThreadIn.push_back(*param);

	/* 线程: 内部调用Kernel函数 */
	LOG_INFO(_T("Start HSV Calibration Thread."));
	AfxBeginThread(HSVCalibrationThread, param);
}

UINT C3DLutPageTemplate::HSVCalibrationThread(LPVOID pParam)
{
	HsvCalibrationThreadParam* pThreadParam = (HsvCalibrationThreadParam*)pParam;
	if (!pThreadParam)
	{
		//::PostMessage(pThreadParam->hWnd,
		//	WM_THREAD_COMPLETE_HVS_CALIBRATION,
		//	(WPARAM)1,
		//	(LPARAM)nullptr);

		return 1;
	}

	int rgbCaliDataOutLen = (int)pow(pThreadParam->rgbCaliDataIn.output_LUT_lvl, 3);
	// 本线程中释放
	RgbCaliDataOut* pRgbCaliDataOut = new RgbCaliDataOut[rgbCaliDataOutLen];
	// 线程外释放!
	Data3DLutN6pro* pData3DLutN6pro = new Data3DLutN6pro;

	UINT err = 0;
	try {
		if (pThreadParam->flagMerge.flag_merge_calibration == 1)
		{
			// progress 55%
			::PostMessage(pThreadParam->hWnd,
				WM_THREAD_PROGRESS_HSV_CALIBRATION,
				(WPARAM)55,
				(LPARAM)0);

			g_CFrmConnect->CalibrateHsvRgb(
				pThreadParam->measureResultList,
				pThreadParam->measureResultListCount,
				&pThreadParam->rgbCaliDataIn,
				&pThreadParam->checkPoint,
				pRgbCaliDataOut
			);
		}

		// progress 75%
		::PostMessage(pThreadParam->hWnd,
			WM_THREAD_PROGRESS_HSV_CALIBRATION,
			(WPARAM)75,
			(LPARAM)0);

		g_CFrmConnect->CalibrateHsvRgbLutN6pro(
			&pThreadParam->flagMerge,
			pThreadParam->tuning_info,
			pRgbCaliDataOut,
			&pThreadParam->color_protect,
			pData3DLutN6pro
		);

		// progress 95%
		::PostMessage(pThreadParam->hWnd,
			WM_THREAD_PROGRESS_HSV_CALIBRATION,
			(WPARAM)95,
			(LPARAM)0);
	}
	catch (CException* e)
	{
		err = 2;

		CString* msg = new CString;
		msg->Format(_T("occur HSVCalibrationThread exception!"));
		::PostMessage(pThreadParam->hWnd,
			WM_THREAD_EXCEPTION_HVS_CALIBRATION,
			(WPARAM)msg,
			(LPARAM)0);

		e->Delete();
	}
	catch (const std::exception& e)
	{
		err = 3;

		CString* msg = new CString;
		msg->Format(_T("occur HSVCalibrationThread exception! %s"), _T(e.what()));
		::PostMessage(pThreadParam->hWnd,
			WM_THREAD_EXCEPTION_HVS_CALIBRATION,
			(WPARAM)msg,
			(LPARAM)0);

	}
	catch (...)
	{
		err = 4;

		CString* msg = new CString;
		msg->Format(_T("occur HSVCalibrationThread exception! Unknown"));
		::PostMessage(pThreadParam->hWnd,
			WM_THREAD_EXCEPTION_HVS_CALIBRATION,
			(WPARAM)msg,
			(LPARAM)0);
	}

	::PostMessage(pThreadParam->hWnd,
		WM_THREAD_COMPLETE_HVS_CALIBRATION,
		(WPARAM)err,
		(LPARAM)pData3DLutN6pro);

	delete pThreadParam;
	pThreadParam = nullptr;

	delete[] pRgbCaliDataOut;
	pRgbCaliDataOut = nullptr;

	return err;
}

LRESULT C3DLutPageTemplate::OnThreadProgressHsvCalibration(WPARAM wParam, LPARAM lParam)
{
	int progress = int(wParam);
	CString msgProgress;
	msgProgress.Format(_T("Calibration Progress %d%%"), progress);

	DebugLogPrint(_T("%s\r\n"), msgProgress);
	LOG_INFO(msgProgress);

	return 0;
}

LRESULT C3DLutPageTemplate::OnThreadCompleteHsvCalibration(WPARAM wParam, LPARAM lParam)
{
	int errCode = int(wParam);
	Data3DLutN6pro* pData3DLutN6pro = (Data3DLutN6pro*)lParam;

	GetDlgItem(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_CALI)->EnableWindow(TRUE);

	if (errCode != 0)
	{
		if (pData3DLutN6pro) {
			delete pData3DLutN6pro;
			pData3DLutN6pro = nullptr;
		}

		// 启动线程前m_vectorOfHsvCalibrationThreadIn添加了元素，此处回退
		if (m_vectorOfHsvCalibrationThreadIn.size() > 0)
		{
			m_vectorOfHsvCalibrationThreadIn.pop_back();
		}

		CString logMsg;
		logMsg.Format(_T("HSV Calibration Thread Complete, exit errCode: %d"), errCode);
		AfxMessageBox(logMsg);
		LOG_ERROR(logMsg);
		return 0;
	}

	Apart3DLut(pData3DLutN6pro, RGB_LUT_DATA_LENGTH);

	// 更新右侧表格
	UpdateLutTable();

	// 添加输出缓存
	m_vectorOfHsvCalibrationThreadOut.push_back(*pData3DLutN6pro);

	// 处理右上角按钮状态
	UpdateUiCaliResults();

	CString logMsg = _T("Calibration Progress 100%%\r\n");
	DebugLogPrint(logMsg);
	LOG_INFO(logMsg);

	logMsg = _T("Calibration Complete\r\n");
	DebugLogPrint(logMsg);
	LOG_INFO(logMsg);

	m_calibrationCurrentRunType = E_CALI_LAST;
	GetDlgItem(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_CALI)->SetWindowTextA(_T("Calibration"));

	if (pData3DLutN6pro) {
		delete pData3DLutN6pro;
		pData3DLutN6pro = nullptr;
	}
	return 0;
}

LRESULT C3DLutPageTemplate::OnThreadExceptionHsvCalibration(WPARAM wParam, LPARAM lParam)
{
	CString* msg = (CString*)wParam;

	if (msg != nullptr) {
		AfxMessageBox(*msg);
		LOG_ERROR(*msg);
		delete msg;
	}

	return 0;
}

void C3DLutPageTemplate::Apart3DLut(Data3DLutN6pro* pData3DLutN6pro, int length)
{
	if (length != RGB_LUT_DATA_LENGTH)
	{
		return;
	}

	Apart3DLutItem(1, 1, 1, m_lut3DMainData.lut_tables.lut0, sizeof(m_lut3DMainData.lut_tables.lut0), pData3DLutN6pro, length);
	Apart3DLutItem(1, 1, 0, m_lut3DMainData.lut_tables.lut1, sizeof(m_lut3DMainData.lut_tables.lut1), pData3DLutN6pro, length);
	Apart3DLutItem(1, 0, 1, m_lut3DMainData.lut_tables.lut2, sizeof(m_lut3DMainData.lut_tables.lut2), pData3DLutN6pro, length);
	Apart3DLutItem(1, 0, 0, m_lut3DMainData.lut_tables.lut3, sizeof(m_lut3DMainData.lut_tables.lut3), pData3DLutN6pro, length);
	Apart3DLutItem(0, 1, 1, m_lut3DMainData.lut_tables.lut4, sizeof(m_lut3DMainData.lut_tables.lut4), pData3DLutN6pro, length);
	Apart3DLutItem(0, 1, 0, m_lut3DMainData.lut_tables.lut5, sizeof(m_lut3DMainData.lut_tables.lut5), pData3DLutN6pro, length);
	Apart3DLutItem(0, 0, 1, m_lut3DMainData.lut_tables.lut6, sizeof(m_lut3DMainData.lut_tables.lut6), pData3DLutN6pro, length);
	Apart3DLutItem(0, 0, 0, m_lut3DMainData.lut_tables.lut7, sizeof(m_lut3DMainData.lut_tables.lut7), pData3DLutN6pro, length);
}

void C3DLutPageTemplate::Apart3DLutItem(int rLeft, int gLeft, int bLeft, Dpy3DLut* pLutTable, int lutTableLength,
	Data3DLutN6pro* pDataSource, int sourceLength)
{
	int rgbLutLvl = 17;
	int lutTableIdx = 0;

	for (int r = 0; r < rgbLutLvl; r++)
	{
		for (int g = 0; g < rgbLutLvl; g++)
		{
			for (int b = 0; b < rgbLutLvl; b++)
			{
				if (r % 2 == rLeft && g % 2 == gLeft && b % 2 == bLeft)
				{
					int m = r * rgbLutLvl * rgbLutLvl + g * rgbLutLvl + b;
					if (m >= sourceLength || lutTableIdx >= lutTableLength)
					{
						continue;
					}

					pLutTable[lutTableIdx].r = pDataSource->r[m];
					pLutTable[lutTableIdx].g = pDataSource->g[m];
					pLutTable[lutTableIdx].b = pDataSource->b[m];
					lutTableIdx++;
				}
			}
		}
	}
}

void C3DLutPageTemplate::OnSelchangeCombo3dlutPageTemplateCaliResults()
{
	// TODO: 在此添加控件通知处理程序代码
	LOG_INFO(_T("Click Cali Result comboBox."));

	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_PAGE_TEMPLATE_CALI_RESULTS);
	int currentIdx = pCombo->GetCurSel();

	SetCaliResult(currentIdx);
}

void C3DLutPageTemplate::OnClickedButton3dlutPageTemplateUncali()
{
	// TODO: 在此添加控件通知处理程序代码
	LOG_INFO(_T("Click Undo Calibration Result."));

	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_PAGE_TEMPLATE_CALI_RESULTS);
	int currentIdx = pCombo->GetCurSel() - 1;

	if (currentIdx < 0)
	{
		LOG_ERROR(_T("Undo Calibration Index < 0."));
		return;
	}

	LOG_INFO(_T("Trigger Set Calibration Result."));
	if (SetCaliResult(currentIdx))
	{
		pCombo->SetCurSel(currentIdx);
	}
}

void C3DLutPageTemplate::OnClickedButton3dlutPageTemplateRecali()
{
	// TODO: 在此添加控件通知处理程序代码
	LOG_INFO(_T("Click Redo Calibration Result."));

	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_PAGE_TEMPLATE_CALI_RESULTS);
	int currentIdx = pCombo->GetCurSel() + 1;

	if (currentIdx >= m_vectorOfHsvCalibrationThreadIn.size())
	{
		LOG_ERROR(_T("Redo Calibration Index >= size()."));
		return;
	}

	LOG_INFO(_T("Trigger Set Calibration Result."));
	if (SetCaliResult(currentIdx))
	{
		pCombo->SetCurSel(currentIdx);
	}
}

void C3DLutPageTemplate::UpdateUiCaliResults()
{
	int inLen = m_vectorOfHsvCalibrationThreadIn.size();
	int outLen = m_vectorOfHsvCalibrationThreadOut.size();
	if (inLen != outLen)
	{
		// 状态有误, 无法更新 ...
		GetDlgItem(IDC_COMBO_3DLUT_PAGE_TEMPLATE_CALI_RESULTS)->EnableWindow(FALSE);
		GetDlgItem(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_UNCALI)->EnableWindow(FALSE);
		GetDlgItem(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_RECALI)->EnableWindow(FALSE);

		DebugLogPrint(_T("occur UpdateUiCaliResults exception! Cache length are not equal. In=%d, Out=%d\r\n"), inLen, outLen);

		return;
	}

	if (inLen == 0)
	{
		// 初始状态
		GetDlgItem(IDC_COMBO_3DLUT_PAGE_TEMPLATE_CALI_RESULTS)->EnableWindow(FALSE);
		GetDlgItem(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_UNCALI)->EnableWindow(FALSE);
		GetDlgItem(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_RECALI)->EnableWindow(FALSE);
		return;
	}

	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_PAGE_TEMPLATE_CALI_RESULTS);
	// 添加新选项，追加到最后，不是GetCurSel
	int currentIdx = pCombo->GetCount();

	if (inLen - 1 != currentIdx)
	{
		// 状态有误, 无法更新
		GetDlgItem(IDC_COMBO_3DLUT_PAGE_TEMPLATE_CALI_RESULTS)->EnableWindow(FALSE);
		GetDlgItem(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_UNCALI)->EnableWindow(FALSE);
		GetDlgItem(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_RECALI)->EnableWindow(FALSE);

		DebugLogPrint(_T("occur UpdateUiCaliResults exception! Cache length and index mismatch. Cache length=%d, Current index=%d\r\n"), inLen, currentIdx);

		return;
	}

	CString currentIdxStr;
	currentIdxStr.Format(_T("%d"), currentIdx);
	pCombo->AddString(currentIdxStr);

	// 选中最后一个
	pCombo->SetCurSel(currentIdx);

	if (inLen >= 2)
	{
		GetDlgItem(IDC_COMBO_3DLUT_PAGE_TEMPLATE_CALI_RESULTS)->EnableWindow(TRUE);
		GetDlgItem(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_UNCALI)->EnableWindow(TRUE);
		GetDlgItem(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_RECALI)->EnableWindow(TRUE);
	}
	else
	{
		GetDlgItem(IDC_COMBO_3DLUT_PAGE_TEMPLATE_CALI_RESULTS)->EnableWindow(FALSE);
		GetDlgItem(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_UNCALI)->EnableWindow(FALSE);
		GetDlgItem(IDC_BUTTON_3DLUT_PAGE_TEMPLATE_RECALI)->EnableWindow(FALSE);
	}
}

BOOL C3DLutPageTemplate::SetCaliResult(int index)
{
	if (m_vectorOfHsvCalibrationThreadOut.size() != m_vectorOfHsvCalibrationThreadIn.size())
	{
		DebugLogPrint(_T("occur SetCaliResult exception! Cache length are not equal. In=%d, Out=%d\r\n"), m_vectorOfHsvCalibrationThreadIn.size(), m_vectorOfHsvCalibrationThreadOut.size());
		return FALSE;
	}

	if (index < 0 || index >= m_vectorOfHsvCalibrationThreadIn.size())
	{
		CString logMsg;
		logMsg.Format(_T("occur SetCaliResult exception! Index out of range. Index=%d, Cache Length=%d\r\n"), index, m_vectorOfHsvCalibrationThreadIn.size());

		DebugLogPrint(logMsg);
		LOG_ERROR(logMsg);

		return FALSE;
	}

	Data3DLutN6pro calibrationResult = m_vectorOfHsvCalibrationThreadOut[index];

	// 更新数据m_lut3DMainData.lut_tables.lut0~7
	Apart3DLut(&calibrationResult, RGB_LUT_DATA_LENGTH);
	// 更新右侧表格
	UpdateLutTable();

	HsvCalibrationThreadParam calibrationParam = m_vectorOfHsvCalibrationThreadIn[index];

	// 更新数据m_lut3DMainData.info.tuning_info
	memcpy(m_lut3DMainData.info.tuning_info, calibrationParam.tuning_info, sizeof(m_lut3DMainData.info.tuning_info));
	SetCalibrationInfo();
	// 更新LumaBin0~3/HueOff界面
	m_tabSubPageLumaBin0.UpdateUi();
	m_tabSubPageLumaBin1.UpdateUi();
	m_tabSubPageLumaBin2.UpdateUi();
	m_tabSubPageLumaBin3.UpdateUi();
	m_tabSubPageHueOffset.UpdateUi();

	// 更新数据m_lut3DMainData.info.color_protect
	memcpy(&m_lut3DMainData.info.color_protect, &calibrationParam.color_protect, sizeof(Lut3DColorProtect));
	m_tabSubPageColorProtect.SetData(m_lut3DMainData.info.color_protect);
	// 更新Color Protect界面
	m_tabSubPageColorProtect.UpdateUi();

	// 更新数据sample_level等
	m_tabSubPageRGBCali.SetDataRgbCaliDataIn(&calibrationParam.rgbCaliDataIn);
	// 更新数据CheckPoint
	m_tabSubPageRGBCali.SetDataCheckPoint(&calibrationParam.checkPoint, calibrationParam.checkPointNum);
	// 更新数据Color Space下拉框
	m_tabSubPageRGBCali.SetDataColorSpace(calibrationParam.colorSpace);
	// 更新RGB Calibration Cfg界面
	m_tabSubPageRGBCali.UpdateUi();

	// 更新数据enable复选框
	m_lut3DMainData.info.common.calibration_enable = calibrationParam.flagMerge.flag_merge_calibration;
	m_lut3DMainData.info.common.hsv_enable = calibrationParam.flagMerge.flag_merge_hsv_tuning;
	m_lut3DMainData.info.common.protect_enable = calibrationParam.flagMerge.flag_merge_skin_protection;
	// 更新当前界面复选框
	InitCheckBoxItem();

	// 未使用变量存储current cache，界面有体现

	LOG_INFO(_T("Set Calibration Result Complete."));
	return TRUE;
}
