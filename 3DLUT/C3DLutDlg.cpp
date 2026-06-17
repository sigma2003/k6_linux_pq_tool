// 3dlut\C3DLutDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutDlg.h"

extern CFrmConnect* g_CFrmConnect;

// C3DLutDlg 对话框

IMPLEMENT_DYNAMIC(C3DLutDlg, CDialogEx)

C3DLutDlg::C3DLutDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_LAYOUT_MAIN, pParent)
{
	// 构造默认参数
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
END_MESSAGE_MAP()


// C3DLutDlg 消息处理程序

BOOL C3DLutDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	// TODO:  在此添加额外的初始化

	// 设置内存数据
	Lut3DMain* pCurSelLut3DMain = &m_lut3DMainData[0];
	m_page3DLutPageTemplate.SetMemory(pCurSelLut3DMain, true);

	OnInitOperation();
	OnInitPageTemplate();
	
	m_page3DLutPageTemplate.UpdateUi();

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
		m_page3DLutPageTemplate.UpdateUi();

		AfxMessageBox(_T("Import 3DLut parameter Succeeded!"), MB_ICONINFORMATION);
	}
	else {
		AfxMessageBox(_T("Import 3DLut parameter Failed!"), MB_ICONERROR);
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
			system("adb pull /vendor/etc/enhance " + g_strXmldic);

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