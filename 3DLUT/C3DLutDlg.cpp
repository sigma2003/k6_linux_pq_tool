// 3dlut\C3DLutDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutDlg.h"
#include "Lut3DUtil.h"
#include "../Log/AppLogger.h"

extern CFrmConnect* g_CFrmConnect;

// C3DLutDlg 对话框

IMPLEMENT_DYNAMIC(C3DLutDlg, CDialogEx)

C3DLutDlg::C3DLutDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_LAYOUT_MAIN, pParent)
{
	// 构造默认数据
	for (int i = 0; i < OPERATION_TABLE_NUM; i++)
	{
		m_lut3DMainData[i].info.color_protect.hue_th1 = 0.0;
		m_lut3DMainData[i].info.color_protect.hue_th2 = 60.0;
		m_lut3DMainData[i].info.color_protect.sat_th1 = 0.3;
		m_lut3DMainData[i].info.color_protect.sat_th2 = 0.8;
		m_lut3DMainData[i].info.color_protect.luma_th1 = 0.2;
		m_lut3DMainData[i].info.color_protect.luma_th2 = 0.8;
		m_lut3DMainData[i].info.color_protect.sat_slope1 = 1.0;
		m_lut3DMainData[i].info.color_protect.sat_slope2 = 0.9;
		m_lut3DMainData[i].info.color_protect.luma_slope1 = 1.0;
		m_lut3DMainData[i].info.color_protect.luma_slope2 = 1.1;

		m_lut3DMainData[i].info.common.calibration_enable = FALSE;
		m_lut3DMainData[i].info.common.hsv_enable = TRUE;
		m_lut3DMainData[i].info.common.protect_enable = FALSE;

		for (int j = 0; j < 1024; j++)
		{
			m_lut3DMainData[i].info.tuning_info[j].hue_offset = 0.0;
			m_lut3DMainData[i].info.tuning_info[j].sat = 1.0;

			/* index: 0,    1,    2,    3    */
			/* value: 0.25, 0.50, 0.75, 1.00 */
			int lumaStep = j % 4;
			m_lut3DMainData[i].info.tuning_info[j].luma = 0.25 * (lumaStep + 1);
		}
	}
}

C3DLutDlg::~C3DLutDlg()
{
}

void C3DLutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_3DLUT_LAYOUT_MAIN_PICTURECONTROL, m_pictureControlSwitch);
}


BEGIN_MESSAGE_MAP(C3DLutDlg, CDialogEx)
	ON_CBN_SELCHANGE(IDC_COMBO_3DLUT_LAYOUT_MAIN_TYPE, &C3DLutDlg::OnSelchangeCombo3dlutLayoutMainType)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_LAYOUT_MAIN_IMPORT, &C3DLutDlg::OnClickedButton3dlutLayoutMainImport)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_LAYOUT_MAIN_EXPORT, &C3DLutDlg::OnClickedButton3dlutLayoutMainExport)
	ON_CBN_SELCHANGE(IDC_COMBO_3DLUT_LAYOUT_MAIN_SOURCE, &C3DLutDlg::OnSelchangeCombo3dlutLayoutMainSource)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_LAYOUT_MAIN_SET_INDEX, &C3DLutDlg::OnClickedButton3dlutLayoutMainSetIndex)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_LAYOUT_MAIN_APPLY_ALL, &C3DLutDlg::OnClickedButton3dlutLayoutMainApplyAll)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_LAYOUT_MAIN_APPLY_TO, &C3DLutDlg::OnClickedButton3dlutLayoutMainApplyTo)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_LAYOUT_MAIN_SET_VALUE, &C3DLutDlg::OnClickedButton3dlutLayoutMainSetValue)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_LAYOUT_MAIN_GET_VALUE, &C3DLutDlg::OnClickedButton3dlutLayoutMainGetValue)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_LAYOUT_MAIN_WRITE_XML, &C3DLutDlg::OnClickedButton3dlutLayoutMainWriteXml)
END_MESSAGE_MAP()


// C3DLutDlg 消息处理程序

BOOL C3DLutDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	// TODO:  在此添加额外的初始化

	// 设置内存数据
	Lut3DMain* pCurSelLut3DMain = &m_lut3DMainData[0];
	m_page3DLutPageTemplate.SetMemory(pCurSelLut3DMain);

	OnInitOperation();
	OnInitBindSource();
	OnInitPageTemplate();

	m_page3DLutPageTemplate.UpdateUi();

	// Enable复选框与S6发送/读取逻辑不同，暂不实现
	GetDlgItem(IDC_CHECK_3DLUT_LAYOUT_MAIN_ENABLE)->ShowWindow(SW_HIDE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void C3DLutDlg::OnSelchangeCombo3dlutLayoutMainType()
{
	// TODO: 在此添加控件通知处理程序代码
	CComboBox* pComboTableIndex = (CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_LAYOUT_MAIN_TYPE);
	int tableIndex = pComboTableIndex->GetCurSel();

	Lut3DMain* pCurSelLut3DMain = &m_lut3DMainData[tableIndex];

	m_page3DLutPageTemplate.SetMemory(pCurSelLut3DMain);
	m_page3DLutPageTemplate.UpdateUi();
}

void C3DLutDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 在此处添加消息处理程序代码
}

void C3DLutDlg::OnInitOperation()
{
	// 初始化Table Index
	CComboBox* pComboTableIndex = (CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_LAYOUT_MAIN_TYPE);
	CString tabFormat;
	for (int i = 0; i < OPERATION_TABLE_NUM; i++) {
		tabFormat.Format(_T("%d"), i);
		pComboTableIndex->AddString(tabFormat);
	}

	pComboTableIndex->SetCurSel(0);
}

void C3DLutDlg::OnInitPageTemplate()
{
	// Picture Control绑定界面
	m_page3DLutPageTemplate.Create(IDD_DIALOG_3DLUT_PAGE_TEMPLATE, &m_pictureControlSwitch);

	CRect rect;
	GetDlgItem(IDC_STATIC_3DLUT_LAYOUT_MAIN_PICTURECONTROL)->GetClientRect(&rect);

	m_page3DLutPageTemplate.MoveWindow(&rect);
	m_page3DLutPageTemplate.ShowWindow(SW_SHOW);
}

void C3DLutDlg::OnClickedButton3dlutLayoutMainImport()
{
	// TODO: 在此添加控件通知处理程序代码
	LOG_INFO(_T("Click Import button."));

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
		// 更新上方Bind Source区域
		OnInitBindSource();

		// 更新整个下方区域
		OnSelchangeCombo3dlutLayoutMainType();

		CString logMsg = _T("Import 3DLut parameter Succeeded!");
		AfxMessageBox(logMsg, MB_ICONINFORMATION);
		LOG_INFO(logMsg);
	}
	else {
		CString logMsg = _T("Import 3DLut parameter Failed!");
		AfxMessageBox(logMsg, MB_ICONERROR);
		LOG_ERROR(logMsg);
	}
}

BOOL C3DLutDlg::ImportXml(int nSelection)
{
	char xmlPath[MAX_PATH] = "";
	if (nSelection == 100) {
		CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST, _T("3D Lut Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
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
			_tcscat(xmlPath, _T("\\enhance\\3dlut.xml"));
			if (FILE* file = fopen(xmlPath, "r")) {
				fclose(file);
			}
			else {
				AfxMessageBox("Get TV 3DLut XML Failed!", MB_ICONERROR);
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
	m_lutXmlMeta.nMajorVersion = atoi(enhance.attribute("major_version").value());

	enhance = enhance.next_sibling();
	char* ptr;
	m_lutXmlMeta.version = strtoul(enhance.attribute("version").value(), &ptr, 10);

	enhance = enhance.next_sibling();
	m_lutXmlMeta.chipVersion = enhance.attribute("chip_version").value();

	//input_mapping_table
	xml_node input_mapping_table_node = root.find_child_by_attribute("mode", "Name", "input_mapping_table");

	xml_node paramnode = input_mapping_table_node.first_child();
	m_bindSource[0].tableIndex = atoi(paramnode.attribute("DecValue").value());

	for (int srcidx = 1; srcidx < LUT_SOURCE_NUM; srcidx++)
	{
		paramnode = paramnode.next_sibling();
		m_bindSource[srcidx].tableIndex = atoi(paramnode.attribute("DecValue").value());
	}

	// ====> table 0~5
	for (int tabIdx = 0; tabIdx < OPERATION_TABLE_NUM; tabIdx++)
	{
		// table
		xml_node tab = root.find_child_by_attribute("table", "Name", tablist[tabIdx].c_str());

		// ====> lut_table 0~7
		xml_node lut_table = tab.first_child();
		for (int lutTableIdx = 0; lutTableIdx < LUT_TABLE_NUM; lutTableIdx++)
		{
			DecontructXmlLutTable(tabIdx, lutTableIdx, lut_table);
			lut_table = lut_table.next_sibling();
		}

		// info
		xml_node info = lut_table;

		// ====> common
		xml_node common = info.first_child();
		{
			xml_node param = common.first_child();

			m_lut3DMainData[tabIdx].info.common.calibration_enable = atoi(param.attribute("calibration_enable").value());
			param = param.next_sibling();

			m_lut3DMainData[tabIdx].info.common.hsv_enable = atoi(param.attribute("hsv_enable").value());
			param = param.next_sibling();

			m_lut3DMainData[tabIdx].info.common.protect_enable = atoi(param.attribute("protect_enable").value());
		}
		// ====> hsv
		xml_node hsv = common.next_sibling();
		{
			xml_node param = hsv.first_child();

			for (int i = 0; i < 1024; i++)
			{
				m_lut3DMainData[tabIdx].info.tuning_info[i].hue_offset = atof(param.attribute("hue_offset").value());
				m_lut3DMainData[tabIdx].info.tuning_info[i].sat = atof(param.attribute("sat").value());
				m_lut3DMainData[tabIdx].info.tuning_info[i].luma = atof(param.attribute("luma").value());

				param = param.next_sibling();
			}
		}

		// ====> color protect
		xml_node color_protect = hsv.next_sibling();
		{
			xml_node param = color_protect.first_child();

			m_lut3DMainData[tabIdx].info.color_protect.hue_th1 = atof(param.attribute("hue_th1").value());
			param = param.next_sibling();

			m_lut3DMainData[tabIdx].info.color_protect.hue_th2 = atof(param.attribute("hue_th2").value());
			param = param.next_sibling();

			m_lut3DMainData[tabIdx].info.color_protect.sat_th1 = atof(param.attribute("sat_th1").value());
			param = param.next_sibling();

			m_lut3DMainData[tabIdx].info.color_protect.sat_th2 = atof(param.attribute("sat_th2").value());
			param = param.next_sibling();

			m_lut3DMainData[tabIdx].info.color_protect.luma_th1 = atof(param.attribute("luma_th1").value());
			param = param.next_sibling();

			m_lut3DMainData[tabIdx].info.color_protect.luma_th2 = atof(param.attribute("luma_th2").value());
			param = param.next_sibling();

			m_lut3DMainData[tabIdx].info.color_protect.sat_slope1 = atof(param.attribute("sat_slope1").value());
			param = param.next_sibling();

			m_lut3DMainData[tabIdx].info.color_protect.sat_slope2 = atof(param.attribute("sat_slope2").value());
			param = param.next_sibling();

			m_lut3DMainData[tabIdx].info.color_protect.luma_slope1 = atof(param.attribute("luma_slope1").value());
			param = param.next_sibling();

			m_lut3DMainData[tabIdx].info.color_protect.luma_slope2 = atof(param.attribute("luma_slope2").value());
		}
	}

	return TRUE;
}

void C3DLutDlg::DecontructXmlLutTable(int tableIdx, int lutTableIdx, xml_node& lutTableXmlNode)
{
	Dpy3DLut* pLutTables[] = { m_lut3DMainData[tableIdx].lut_tables.lut0,
		m_lut3DMainData[tableIdx].lut_tables.lut1,
		m_lut3DMainData[tableIdx].lut_tables.lut2,
		m_lut3DMainData[tableIdx].lut_tables.lut3,
		m_lut3DMainData[tableIdx].lut_tables.lut4,
		m_lut3DMainData[tableIdx].lut_tables.lut5,
		m_lut3DMainData[tableIdx].lut_tables.lut6,
		m_lut3DMainData[tableIdx].lut_tables.lut7
	};

	size_t nLutTables[] = { _countof(m_lut3DMainData[tableIdx].lut_tables.lut0),
		_countof(m_lut3DMainData[tableIdx].lut_tables.lut1),
		_countof(m_lut3DMainData[tableIdx].lut_tables.lut2),
		_countof(m_lut3DMainData[tableIdx].lut_tables.lut3),
		_countof(m_lut3DMainData[tableIdx].lut_tables.lut4),
		_countof(m_lut3DMainData[tableIdx].lut_tables.lut5),
		_countof(m_lut3DMainData[tableIdx].lut_tables.lut6),
		_countof(m_lut3DMainData[tableIdx].lut_tables.lut7)
	};

	Dpy3DLut* pLutTable = pLutTables[lutTableIdx];
	size_t nLutTable = nLutTables[lutTableIdx];

	xml_node param = lutTableXmlNode.first_child();
	int i = 0;

	do {
		pLutTable[i].r = atoi(param.attribute("r").value());
		pLutTable[i].g = atoi(param.attribute("g").value());
		pLutTable[i].b = atoi(param.attribute("b").value());

		param = param.next_sibling();
		i++;
	} while (param != nullptr && i < nLutTable);
}

void C3DLutDlg::OnClickedButton3dlutLayoutMainExport()
{
	// TODO: 在此添加控件通知处理程序代码
	LOG_INFO(_T("Click Export button."));

	CComboBox* pComboTableIndex = (CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_LAYOUT_MAIN_TYPE);
	int tableIndex = pComboTableIndex->GetCurSel();

	Lut3DMain* pCurSelLut3DMain = &m_lut3DMainData[tableIndex];
	m_page3DLutPageTemplate.GetMemory(pCurSelLut3DMain);

	BOOL bRet = ExportXml();
	if (bRet)
	{
		CString logMsg = _T("Export 3D Lut parameter Succeeded!");
		AfxMessageBox(logMsg, MB_ICONINFORMATION);
		LOG_INFO(logMsg);
	}
	else
	{
		CString logMsg = _T("Export 3D Lut parameter Failed!");
		AfxMessageBox(logMsg, MB_ICONERROR);
		LOG_ERROR(logMsg);
	}
}

BOOL C3DLutDlg::ExportXml()
{
	CFileDialog dlg(FALSE, _T("xml"), _T("3dlut.xml"),
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
		_T("3D Lut Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);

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

BOOL C3DLutDlg::SaveXmlToLocal(CString pathName)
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
	enhance0.append_attribute("major_version") = m_lutXmlMeta.nMajorVersion;

	xml_node enhance1 = root.append_child("enhance");
	enhance1.append_attribute("version") = GetCurrentTimeByMinite();

	xml_node enhance2 = root.append_child("enhance");
	enhance2.append_attribute("chip_version") = m_lutXmlMeta.chipVersion;

	//input_mapping_table
	xml_node input_mapping_table_node = root.append_child("mode");
	input_mapping_table_node.append_attribute("Name") = "input_mapping_table";

	for (int i = 0; i < LUT_SOURCE_NUM; i++)
	{
		xml_node param_node = input_mapping_table_node.append_child("param");
		param_node.append_attribute("Name") = m_bindSource[i].name;
		param_node.append_attribute("DecValue") = m_bindSource[i].tableIndex;
	}

	for (int i = 0; i < OPERATION_TABLE_NUM; i++)
	{
		xml_node table_node = root.append_child("table");

		CString tabIdxStr;
		tabIdxStr.Format("tab_idx_%d", i);
		table_node.append_attribute("Name") = tabIdxStr;

		// <lut_table0~7>
		Dpy3DLut* lutTables[8] = {
			m_lut3DMainData[i].lut_tables.lut0,
			m_lut3DMainData[i].lut_tables.lut1,
			m_lut3DMainData[i].lut_tables.lut2,
			m_lut3DMainData[i].lut_tables.lut3,
			m_lut3DMainData[i].lut_tables.lut4,
			m_lut3DMainData[i].lut_tables.lut5,
			m_lut3DMainData[i].lut_tables.lut6,
			m_lut3DMainData[i].lut_tables.lut7
		};

		size_t lutTablesLen[8] = {
			_countof(m_lut3DMainData[i].lut_tables.lut0),
			_countof(m_lut3DMainData[i].lut_tables.lut1),
			_countof(m_lut3DMainData[i].lut_tables.lut2),
			_countof(m_lut3DMainData[i].lut_tables.lut3),
			_countof(m_lut3DMainData[i].lut_tables.lut4),
			_countof(m_lut3DMainData[i].lut_tables.lut5),
			_countof(m_lut3DMainData[i].lut_tables.lut6),
			_countof(m_lut3DMainData[i].lut_tables.lut7)
		};

		for (int j = 0; j < LUT_TABLE_NUM; j++)
		{
			CString lutTableIdxStr;
			lutTableIdxStr.Format(_T("lut_table%d"), j);
			xml_node lut_table_node = table_node.append_child(lutTableIdxStr);

			ContructXmlParamNodeOfLutTable(lutTables[j],
				lutTablesLen[j],
				lut_table_node);
		}

		// <info>
		xml_node info = table_node.append_child("info");

		// <common>
		xml_node common = info.append_child("common");
		{
			common.append_child("param").append_attribute("calibration_enable") = m_lut3DMainData[i].info.common.calibration_enable;
			common.append_child("param").append_attribute("hsv_enable") = m_lut3DMainData[i].info.common.hsv_enable;
			common.append_child("param").append_attribute("protect_enable") = m_lut3DMainData[i].info.common.protect_enable;
		}

		// <hsv>
		xml_node hsv = info.append_child("hsv");
		for (int j = 0; j < 1024; j++)
		{
			xml_node param = hsv.append_child("param");
			param.append_attribute("hue_offset") = Lut3DUtil::FormatFloat(m_lut3DMainData[i].info.tuning_info[j].hue_offset, 4);
			param.append_attribute("sat") = Lut3DUtil::FormatFloat(m_lut3DMainData[i].info.tuning_info[j].sat, 4);
			param.append_attribute("luma") = Lut3DUtil::FormatFloat(m_lut3DMainData[i].info.tuning_info[j].luma, 4);
		}

		// <color_protect>
		xml_node color_protect = info.append_child("color_protect");
		{
			color_protect.append_child("param").append_attribute("hue_th1") = Lut3DUtil::FormatFloat(m_lut3DMainData[i].info.color_protect.hue_th1, 0);
			color_protect.append_child("param").append_attribute("hue_th2") = Lut3DUtil::FormatFloat(m_lut3DMainData[i].info.color_protect.hue_th2, 0);
			color_protect.append_child("param").append_attribute("sat_th1") = Lut3DUtil::FormatFloat(m_lut3DMainData[i].info.color_protect.sat_th1, 1);
			color_protect.append_child("param").append_attribute("sat_th2") = Lut3DUtil::FormatFloat(m_lut3DMainData[i].info.color_protect.sat_th2, 1);
			color_protect.append_child("param").append_attribute("luma_th1") = Lut3DUtil::FormatFloat(m_lut3DMainData[i].info.color_protect.luma_th1, 1);
			color_protect.append_child("param").append_attribute("luma_th2") = Lut3DUtil::FormatFloat(m_lut3DMainData[i].info.color_protect.luma_th2, 1);
			color_protect.append_child("param").append_attribute("sat_slope1") = Lut3DUtil::FormatFloat(m_lut3DMainData[i].info.color_protect.sat_slope1, 1);
			color_protect.append_child("param").append_attribute("sat_slope2") = Lut3DUtil::FormatFloat(m_lut3DMainData[i].info.color_protect.sat_slope2, 1);
			color_protect.append_child("param").append_attribute("luma_slope1") = Lut3DUtil::FormatFloat(m_lut3DMainData[i].info.color_protect.luma_slope1, 1);
			color_protect.append_child("param").append_attribute("luma_slope2") = Lut3DUtil::FormatFloat(m_lut3DMainData[i].info.color_protect.luma_slope2, 1);
		}
	}

	//Save Xml file
	if (!doc.save_file(pathName))
	{
		return FALSE;
	}

	return TRUE;
}

void C3DLutDlg::ContructXmlParamNodeOfLutTable(Dpy3DLut* lutTableData, size_t lutTableDataLen, xml_node& lutTableNode)
{
	for (int i = 0; i < lutTableDataLen; i++)
	{
		xml_node node = lutTableNode.append_child("param");
		node.append_attribute("r") = lutTableData[i].r;
		node.append_attribute("g") = lutTableData[i].g;
		node.append_attribute("b") = lutTableData[i].b;
	}
}

void C3DLutDlg::OnInitBindSource()
{
	CComboBox* pComboSource = (CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_LAYOUT_MAIN_SOURCE);
	pComboSource->ResetContent();

	for (int i = 0; i < LUT_SOURCE_NUM; i++)
	{
		int tableIndex = m_bindSource[i].tableIndex;
		CString sourceName = m_bindSource[i].name;

		CString comboText;
		comboText.Format("%d:%s", tableIndex, sourceName);

		pComboSource->AddString(comboText);
	}

	pComboSource->SetCurSel(m_3dLutSourceIdx);

	SetDlgItemInt(IDC_EDIT_3DLUT_LAYOUT_MAIN_INDEX, m_bindSource[m_3dLutSourceIdx].tableIndex);
}

void C3DLutDlg::OnSelchangeCombo3dlutLayoutMainSource()
{
	// TODO: 在此添加控件通知处理程序代码
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_LAYOUT_MAIN_SOURCE);
	m_3dLutSourceIdx = pCombo->GetCurSel();

	// 设置Index编辑框的值
	int bindSourceIndex = m_bindSource[m_3dLutSourceIdx].tableIndex;
	SetDlgItemInt(IDC_EDIT_3DLUT_LAYOUT_MAIN_INDEX, bindSourceIndex);
}

void C3DLutDlg::OnClickedButton3dlutLayoutMainSetIndex()
{
	// TODO: 在此添加控件通知处理程序代码
	LOG_INFO(_T("Click Set Index button."));

	// 编辑框输入的idx
	int idx = GetDlgItemInt(IDC_EDIT_3DLUT_LAYOUT_MAIN_INDEX);
	if (idx < 0 || idx >= OPERATION_TABLE_NUM) {
		CString msg;
		msg.Format("3D Lut table index must be between 0 and %d, current value: %d\n", OPERATION_TABLE_NUM - 1, idx);
		AfxMessageBox(msg, MB_ICONERROR);
		return;
	}

	// 下拉框选择中的idx
	int comboIdx = ((CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_LAYOUT_MAIN_SOURCE))->GetCurSel();

	// 设置内存值
	m_bindSource[comboIdx].tableIndex = idx;

	OnInitBindSource();

	LOG_INFO(_T("Set Index complete."));
}

void C3DLutDlg::OnClickedButton3dlutLayoutMainApplyAll()
{
	// TODO: 在此添加控件通知处理程序代码
	LOG_INFO(_T("Click Apply All button."));

	if (IDYES != AfxMessageBox(_T("Do you want to apply the setting to all source?"), MB_YESNO | MB_ICONQUESTION))
	{
		return;
	}

	CComboBox* pComboTableIndex = (CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_LAYOUT_MAIN_TYPE);
	int operationTableIdx = pComboTableIndex->GetCurSel();

	// 收集当前Operation Table Id对应的数据
	Lut3DMain* pCurSelLut3DMain = &m_lut3DMainData[operationTableIdx];
	m_page3DLutPageTemplate.GetMemory(pCurSelLut3DMain);

	// 10个Source对应6个Table，遍历Table
	for (int i = 0; i < OPERATION_TABLE_NUM; i++)
	{
		if (i == operationTableIdx) {
			// 不更新自己
			continue;
		}

		memcpy(&m_lut3DMainData[i], &m_lut3DMainData[operationTableIdx], sizeof(Lut3DMain));
	}

	CString logMsg = _T("Apply all 3D Lut parameter Succeeded!");
	AfxMessageBox(logMsg, MB_ICONINFORMATION);
	LOG_INFO(logMsg);
}

void C3DLutDlg::OnClickedButton3dlutLayoutMainApplyTo()
{
	// TODO: 在此添加控件通知处理程序代码
	LOG_INFO(_T("Click Apply To button."));

	CMenu menu;
	if (!menu.CreatePopupMenu())
	{
		return;
	}

	CComboBox* pComboTableIndex = (CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_LAYOUT_MAIN_TYPE);
	int operationTableIdx = pComboTableIndex->GetCurSel();

	int i;
	for (i = 0; i < OPERATION_TABLE_NUM; i++) {
		if (i == operationTableIdx) {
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
	if (tableIndex >= OPERATION_TABLE_NUM + 1 || tableIndex < 0) {
		CString errMsg;
		errMsg.Format(_T("Table index must be between 0 and %d, but got %d"), OPERATION_TABLE_NUM + 1, tableIndex);
		AfxMessageBox(errMsg, MB_ICONERROR);
		return;
	}

	if (tableIndex == OPERATION_TABLE_NUM) {
		LOG_INFO(_T("Trigger Apply All button from Apply To."));
		OnClickedButton3dlutLayoutMainApplyAll();
	}
	else {
		Lut3DMain* pCurSelLut3DMain = &m_lut3DMainData[operationTableIdx];
		m_page3DLutPageTemplate.GetMemory(pCurSelLut3DMain);

		memcpy(&m_lut3DMainData[tableIndex], &m_lut3DMainData[operationTableIdx], sizeof(Lut3DMain));

		CString msg;
		msg.Format("Apply parameters from table index %d to %d Succeeded.", operationTableIdx, tableIndex);
		AfxMessageBox(msg, MB_ICONINFORMATION);
		LOG_INFO(msg);
	}
}

void C3DLutDlg::OnClickedButton3dlutLayoutMainSetValue()
{
	// TODO: 在此添加控件通知处理程序代码
	LOG_INFO(_T("Click Set Value button."));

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

void C3DLutDlg::OnClickedButton3dlutLayoutMainGetValue()
{
	// TODO: 在此添加控件通知处理程序代码
	LOG_INFO(_T("Click Get Value button."));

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

void C3DLutDlg::SetValue()
{
	CComboBox* pComboTableIndex = (CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_LAYOUT_MAIN_TYPE);
	int operationTableIdx = pComboTableIndex->GetCurSel();
	Dpy3DLutData sendLutData;

	m_page3DLutPageTemplate.GetMemory(&m_lut3DMainData[operationTableIdx]);
	// 拷贝本地数据到临时内存
	memcpy(&sendLutData, &m_lut3DMainData[operationTableIdx].lut_tables, sizeof(Dpy3DLutData));

	LOG_INFO(_T("Write 3D Lut parameter Start."));

	BOOL bRet = g_CFrmConnect->WriteTuningModule(E_DPY_3D_LUT,
		BSL_CMD_WRITE_TUNING_MODULE,
		&sendLutData,
		sizeof(Dpy3DLutData));

	if (!bRet)
	{
		CString logMsg = _T("Write 3D Lut parameter Failed!");
		AfxMessageBox(logMsg, MB_ICONERROR);
		LOG_ERROR(logMsg);
	}
	else
	{
		CString logMsg = _T("Write 3D Lut parameter Succeeded!");
		AfxMessageBox(logMsg, MB_ICONINFORMATION);
		LOG_INFO(logMsg);
	}
}

void C3DLutDlg::GetValue()
{
	Dpy3DLutData recvLutData;
	LOG_INFO(_T("Read 3D Lut parameter Start."));

	INT nRet = g_CFrmConnect->ReadTuningModule(E_DPY_3D_LUT,
		BSL_CMD_READ_TUNING_MODULE,
		&recvLutData,
		sizeof(Dpy3DLutData));

	if (nRet != sizeof(Dpy3DLutData))
	{
		CString logMsg = _T("Read 3D Lut parameter Failed!");
		AfxMessageBox(logMsg, MB_ICONERROR);
		LOG_ERROR(logMsg);

		return;
	}

	CComboBox* pComboTableIndex = (CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_LAYOUT_MAIN_TYPE);
	int operationTableIdx = pComboTableIndex->GetCurSel();

	// 拷贝寄存器数据到本地内存
	memcpy(&m_lut3DMainData[operationTableIdx].lut_tables, &recvLutData, sizeof(Dpy3DLutData));

	// 设置界面数据并刷新
	m_page3DLutPageTemplate.SetMemory(&m_lut3DMainData[operationTableIdx]);
	m_page3DLutPageTemplate.UpdateUi();

	CString logMsg = _T("Read 3D Lut parameter Succeeded!");
	AfxMessageBox(logMsg, MB_ICONINFORMATION);
	LOG_INFO(logMsg);
}

void C3DLutDlg::OnClickedButton3dlutLayoutMainWriteXml()
{
	// TODO: 在此添加控件通知处理程序代码
	LOG_INFO(_T("Click Write Xml button."));

	if (g_bThreadRunning) {
		AfxMessageBox("Background thread is running, try again later.", MB_ICONERROR);
		return;
	}

	if (!g_CFrmConnect->m_bTvConnect) {
		AfxMessageBox("Please check TV is connected.", MB_ICONERROR);
		return;
	}

	TCHAR xmlPath[MAX_PATH] = {};
	if (!GetExeFilePath(xmlPath, _T("3dlut.xml"), MAX_PATH))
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
	pushXmlCmd.Format(_T("adb push \"%s\" /data/3dlut.xml"), xmlPath);

	CString cmds[] = {
		_T("adb root") ,
		_T("adb shell setenforce 0"),
		_T("adb remount"),
		pushXmlCmd,
		_T("adb shell sync"),
		_T("adb shell setprop debug.3dlut.xmlread 1"),
		_T("adb shell sync")
	};

	for (int i = 0; i < sizeof(cmds) / sizeof(cmds[0]); i++)
	{
		int ret = system(cmds[i]);
		if (ret != 0) {
			CString msg;
			msg.Format(_T("Execute cmd Failed: %s"), cmds[i]);
			AfxMessageBox(msg, MB_ICONERROR);
			return;
		}
	}

	CString logMsg = _T("Write xml Succeeded!");
	AfxMessageBox(logMsg, MB_ICONINFORMATION);
	LOG_INFO(logMsg);
}
