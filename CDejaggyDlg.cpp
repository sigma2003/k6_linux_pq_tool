// CDejaggyDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CDejaggyDlg.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;
// CDejaggyDlg 对话框
extern CFrmConnect* g_CFrmConnect;
IMPLEMENT_DYNAMIC(CDejaggyDlg, CDialog)
CDejaggyDlg* g_pDejaggyDlg;
CDejaggyDlg::CDejaggyDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_DJY, pParent)
{
	g_pDejaggyDlg = this;
	m_nTableIdx = 0;
    memset(&m_strDejaggy, 0, sizeof(DEJAGGY));
	memset(&m_strXmlData, 0, sizeof(XML_DATA));
}

CDejaggyDlg::~CDejaggyDlg()
{
}

void CDejaggyDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB_DJY_CURVE_NEW, m_tabDjy);
	DDX_Control(pDX, IDC_CHECK_ENABLE, m_btnEnable);
	DDX_Control(pDX, IDC_SCROLLBAR_FINAL_GAIN, m_ScrollBarFinalGain);
	DDX_Control(pDX, IDC_EDIT_FINAL_GAIN, m_editFinalGain);
	DDX_Control(pDX, IDC_COMBO_NR_SRC_INDEX, m_cmbTableIdx);
	DDX_Control(pDX, IDC_COMBO_NR_SRC, m_cmbSource);
	DDX_Control(pDX, IDC_EDIT_DJY_INDEX_0, m_editIndex);
}


BEGIN_MESSAGE_MAP(CDejaggyDlg, CDialog)
//	ON_WM_VSCROLL()
	ON_BN_CLICKED(IDC_BTN_NR_ImportValue, &CDejaggyDlg::OnBnClickedBtnNrImportvalue)
	ON_BN_CLICKED(IDC_BTN_NR_ExportValue, &CDejaggyDlg::OnBnClickedBtnNrExportvalue)
	ON_BN_CLICKED(IDC_BTN_SET_VALUE, &CDejaggyDlg::OnBnClickedBtnSetValue)
	ON_BN_CLICKED(IDC_BTN_GET_VALUE, &CDejaggyDlg::OnBnClickedBtnGetValue)
	ON_BN_CLICKED(IDC_BTB_SET_INDEX, &CDejaggyDlg::OnBnClickedBtbSetIndex)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_DJY_CURVE_NEW, &CDejaggyDlg::OnTcnSelchangeTabDjyCurveNew)
	ON_CBN_SELCHANGE(IDC_COMBO_NR_SRC, &CDejaggyDlg::OnCbnSelchangeComboNrSrc)
	ON_CBN_SELCHANGE(IDC_COMBO_NR_SRC_INDEX, &CDejaggyDlg::OnCbnSelchangeComboNrSrcIndex)
	ON_WM_HSCROLL()
END_MESSAGE_MAP()
void CDejaggyDlg::ChangeTabSel(int nIndex)
{
	m_tabDjy.SetCurSel(nIndex);
	if (nIndex == 0) {
		m_dlgDjySub1.EnableWindow(TRUE);
		m_dlgDjySub1.ShowWindow(SW_SHOW);
		m_dlgDjySub2.EnableWindow(FALSE);
		m_dlgDjySub2.ShowWindow(SW_HIDE);
	}
	else {
		m_dlgDjySub1.EnableWindow(FALSE);
		m_dlgDjySub1.ShowWindow(SW_HIDE);
		m_dlgDjySub2.EnableWindow(TRUE);
		m_dlgDjySub2.ShowWindow(SW_SHOW);
	}

}

void CDejaggyDlg::CreateSubDlg()
{
	TCHAR szSubName[2][20] = { "2 STAGE CURVE", "Color Protect" };
	CRect rect;
	for (int i = 0; i < 2; i++)
	{
		m_tabDjy.InsertItem(i, szSubName[i]);
	}
	m_tabDjy.GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_tabDjy.AdjustRect(FALSE, &rect);

	m_dlgDjySub1.Create(IDD_DIALOG_DJG_SUB1, this);
	m_dlgDjySub1.MoveWindow(&rect, FALSE);

	m_dlgDjySub2.Create(IDD_DIALOG_DJG_SUB2, this);
	m_dlgDjySub2.MoveWindow(&rect, FALSE);

}

CString CDejaggyDlg::GetXmlPath() {
	CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST, _T("Dejaggy Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
	if (IDOK != dlg.DoModal())
	{
		return "";
	}
	return dlg.GetPathName();
}
BOOL CDejaggyDlg::ExportXml()
{

	CFileDialog dlg(FALSE, _T("xml"), _T("DEJAGGY.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("DEJAGGY Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);

	if (IDOK != dlg.DoModal())
	{
		return FALSE;
	}

	WriteXml(dlg.GetPathName(), &m_strXmlData);
	return TRUE;
}
BOOL CDejaggyDlg::ImportXml(int nSelection)
{
	char xmlPath[MAX_PATH] = "";
	switch (nSelection)
	{
	case 100:
		strcpy(xmlPath, GetXmlPath());
		break;
	case 101:
		if (IDOK == AfxMessageBox("It will take several time, OK?", MB_OKCANCEL))
		{
			//获取当前PC的配置
			char g_szXmldic[MAX_PATH];
			GetExeFilePath(g_szXmldic, "", MAX_PATH);
			_tcscat(g_szXmldic, _T("\\template"));
			CString g_strXmldic(g_szXmldic);
			system("adb root");
			system("adb pull /mnt/vendor/prodnv/enhance/ " + g_strXmldic);

			//检测文件是否存在
			strcpy(xmlPath, g_szXmldic);
			_tcscat(xmlPath, _T("\\enhance\\Dejaggy.xml"));
			if (FILE* file = fopen(xmlPath, "r")) {
				fclose(file);
			}
			else {
				AfxMessageBox("Get TV dejaggy XML Failed!");
				return false;
			}
		}
		break;
	}

	USES_CONVERSION;
	xml_document doc;
	if (!doc.load_file(xmlPath)) { //加载xml文件
		return false;
	}

	return ReadXml(xmlPath, &m_strXmlData);

}
BOOL CDejaggyDlg::WriteXml(CString path, LPXMLDATA pData)
{
	if (!pData) return FALSE;

	pugi::xml_document doc;

	// 1. 添加 XML 声明
	pugi::xml_node declaration = doc.append_child(pugi::node_declaration);
	declaration.append_attribute("version") = "1.0";
	declaration.append_attribute("encoding") = "UTF-8";

	// 2. 创建根节点 <root>
	pugi::xml_node root = doc.append_child("root");
	// 添加enhance节点
	pugi::xml_node enhance1 = root.append_child("enhance");
	enhance1.append_attribute("major_version") = "17";
	CTime time = CTime::GetCurrentTime();

	// 格式化输出
	CString strTime = time.Format("%Y%m%d%H%M%S");
	pugi::xml_node enhance2 = root.append_child("enhance");
	enhance2.append_attribute("version") = strTime;

	pugi::xml_node enhance3 = root.append_child("enhance");
	enhance3.append_attribute("chip_version") = "UIS6761";

	// 3. 写入 Mode/Mapping Table 信息 (<mode>)
	pugi::xml_node modeNode = root.append_child("mode");
	modeNode.append_attribute("Name") = "input_mapping_table";

	for (unsigned int i = 0; i < pData->map_num; ++i)
	{
		pugi::xml_node paramNode = modeNode.append_child("param");
		paramNode.append_attribute("Name") = pData->map_item[i].name;
		paramNode.append_attribute("DecValue") = pData->map_item[i].value;
	}

	// 4. 写入 Decontour/Dejaggy Data (<table>)
	for (unsigned int i = 0; i < pData->data_num; ++i)
	{
		// 创建 table 节点，名称格式参考 ReadXml: "tab_idx_%d"
		char tableName[64];
		sprintf(tableName, "tab_idx_%d", i);
		pugi::xml_node tableNode = root.append_child("table");
		tableNode.append_attribute("Name") = tableName;

		DEJAGGY_ARR& arrData = pData->dejaggy_arr[i];

		// 辅助 lambda 用于添加参数，减少重复代码
		auto addParam = [&](const char* name, int value) {
			pugi::xml_node p = tableNode.append_child("param");
			p.append_attribute("name") = name;
			p.append_attribute("DecValue") = value;
			};

		// --- 基础使能与增益 ---
		addParam("reg_djg_enable", arrData.reg_djg_enable);
		addParam("reg_djg_clr_prct_enable", arrData.reg_djg_clr_prct_enable);
		addParam("reg_djg_final_gain", arrData.reg_djg_final_gain);

		// --- config_2 [0]: Projection (Prj) ---
		addParam("reg_djg_prj_slope_x0", arrData.config_2[0].slope_x0);
		addParam("reg_djg_prj_slope_x1", arrData.config_2[0].slope_x1);
		addParam("reg_djg_prj_slope_y0", arrData.config_2[0].slope_y0);
		addParam("reg_djg_prj_slope_y1", arrData.config_2[0].slope_y1);
		addParam("reg_djg_prj_slope_s0", arrData.config_2[0].slope_s0);

		// --- config_2 [1]: Global Mag (Gmag) ---
		addParam("reg_djg_gmag_slope_x0", arrData.config_2[1].slope_x0);
		addParam("reg_djg_gmag_slope_x1", arrData.config_2[1].slope_x1);
		addParam("reg_djg_gmag_slope_y0", arrData.config_2[1].slope_y0);
		addParam("reg_djg_gmag_slope_y1", arrData.config_2[1].slope_y1);
		addParam("reg_djg_gmag_slope_s0", arrData.config_2[1].slope_s0);

		// --- config_2 [2]: Global Mag Map (Gmag Map) ---
		addParam("reg_djg_gmag_map_slope_x0", arrData.config_2[2].slope_x0);
		addParam("reg_djg_gmag_map_slope_x1", arrData.config_2[2].slope_x1);
		addParam("reg_djg_gmag_map_slope_y0", arrData.config_2[2].slope_y0);
		addParam("reg_djg_gmag_map_slope_y1", arrData.config_2[2].slope_y1);
		addParam("reg_djg_gmag_map_slope_s0", arrData.config_2[2].slope_s0);

		// --- config_2 [3]: Max Gradient (Gra Max) ---
		addParam("reg_djg_gra_max_slope_x0", arrData.config_2[3].slope_x0);
		addParam("reg_djg_gra_max_slope_x1", arrData.config_2[3].slope_x1);
		addParam("reg_djg_gra_max_slope_y0", arrData.config_2[3].slope_y0);
		addParam("reg_djg_gra_max_slope_y1", arrData.config_2[3].slope_y1);
		addParam("reg_djg_gra_max_slope_s0", arrData.config_2[3].slope_s0);

		// --- config_3 [0]: Color Protect Cb ---
		addParam("reg_djg_clr_prct_cb_slope_x0", arrData.config_3[0].slope_x0);
		addParam("reg_djg_clr_prct_cb_slope_x1", arrData.config_3[0].slope_x1);
		addParam("reg_djg_clr_prct_cb_slope_x2", arrData.config_3[0].slope_x2);
		addParam("reg_djg_clr_prct_cb_slope_x3", arrData.config_3[0].slope_x3);
		addParam("reg_djg_clr_prct_cb_slope_y0", arrData.config_3[0].slope_y0);
		addParam("reg_djg_clr_prct_cb_slope_y1", arrData.config_3[0].slope_y1);
		addParam("reg_djg_clr_prct_cb_slope_y3", arrData.config_3[0].slope_y3);
		addParam("reg_djg_clr_prct_cb_slope_s0", arrData.config_3[0].slope_s0);
		addParam("reg_djg_clr_prct_cb_slope_s2", arrData.config_3[0].slope_s2);

		// --- config_3 [1]: Color Protect Cr ---
		addParam("reg_djg_clr_prct_cr_slope_x0", arrData.config_3[1].slope_x0);
		addParam("reg_djg_clr_prct_cr_slope_x1", arrData.config_3[1].slope_x1);
		addParam("reg_djg_clr_prct_cr_slope_x2", arrData.config_3[1].slope_x2);
		addParam("reg_djg_clr_prct_cr_slope_x3", arrData.config_3[1].slope_x3);
		addParam("reg_djg_clr_prct_cr_slope_y0", arrData.config_3[1].slope_y0);
		addParam("reg_djg_clr_prct_cr_slope_y1", arrData.config_3[1].slope_y1);
		addParam("reg_djg_clr_prct_cr_slope_y3", arrData.config_3[1].slope_y3);
		addParam("reg_djg_clr_prct_cr_slope_s0", arrData.config_3[1].slope_s0);
		addParam("reg_djg_clr_prct_cr_slope_s2", arrData.config_3[1].slope_s2);
	}

	// 5. 保存文件
	// pugixml 的 save_file 支持 wchar_t* (CStringW) 或 const char*
	// 如果路径包含中文，建议转换为 UTF-8 或使用 wide string
#ifdef UNICODE
	if (!doc.save_file(path.GetString()))
#else
	if (!doc.save_file(path))
#endif
	{
		AfxMessageBox(_T("Failed to save XML file."));
		return FALSE;
	}

	return TRUE;
}
BOOL CDejaggyDlg::ReadXml(CString path, LPXMLDATA pData)
{
	xml_document doc;
	if (!doc.load_file(path)) { //加载xml文件
		return false;
	}
	xml_node root = doc.child("root");
	pugi::xpath_node_set items = doc.select_nodes("/root/mode/param");
	pData->map_num = items.size();
	int count = 0;
	for (pugi::xpath_node xnode : items) {
		pugi::xml_node item = xnode.node();
		CString name = item.attribute("Name").value();
		int value = item.attribute("DecValue").as_int();

		strcpy(pData->map_item[count++].name, item.attribute("Name").value());
		pData->map_item[count - 1].value = value;
	}

	pugi::xpath_node_set items1 = doc.select_nodes("/root/table");
	pData->data_num = items1.size();
	count = 0;
	for (pugi::xpath_node xnode : items1) {
		pugi::xml_node item = xnode.node();

		CString tableName = item.attribute("Name").as_string();
		int pos = tableName.ReverseFind('_');
		CString it = tableName.Mid(pos + 1);
		int value = _ttoi(it);
		for (pugi::xml_node child : item.children()) {
			if (strcmp(child.attribute("name").as_string(), "reg_djg_enable") == 0) {
				pData->dejaggy_arr[value].reg_djg_enable = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_prj_slope_x0") == 0) {
				pData->dejaggy_arr[value].config_2[0].slope_x0 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_prj_slope_x1") == 0) {
				pData->dejaggy_arr[value].config_2[0].slope_x1 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_prj_slope_y0") == 0) {
				pData->dejaggy_arr[value].config_2[0].slope_y0 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_prj_slope_y1") == 0) {
				pData->dejaggy_arr[value].config_2[0].slope_y1 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_prj_slope_s0") == 0) {
				pData->dejaggy_arr[value].config_2[0].slope_s0 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_gmag_slope_x0") == 0) {
				pData->dejaggy_arr[value].config_2[1].slope_x0 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_gmag_slope_x1") == 0) {
				pData->dejaggy_arr[value].config_2[1].slope_x1 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_gmag_slope_y0") == 0) {
				pData->dejaggy_arr[value].config_2[1].slope_y0 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_gmag_slope_y1") == 0) {
				pData->dejaggy_arr[value].config_2[1].slope_y1 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_gmag_slope_s0") == 0) {
				pData->dejaggy_arr[value].config_2[1].slope_s0 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_gmag_map_slope_x0") == 0) {
				pData->dejaggy_arr[value].config_2[2].slope_x0 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_gmag_map_slope_x1") == 0) {
				pData->dejaggy_arr[value].config_2[2].slope_x1 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_gmag_map_slope_y0") == 0) {
				pData->dejaggy_arr[value].config_2[2].slope_y0 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_gmag_map_slope_y1") == 0) {
				pData->dejaggy_arr[value].config_2[2].slope_y1 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_gmag_map_slope_s0") == 0) {
				pData->dejaggy_arr[value].config_2[2].slope_s0 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_gra_max_slope_x0") == 0) {
				pData->dejaggy_arr[value].config_2[3].slope_x0 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_gra_max_slope_x1") == 0) {
				pData->dejaggy_arr[value].config_2[3].slope_x1 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_gra_max_slope_y0") == 0) {
				pData->dejaggy_arr[value].config_2[3].slope_y0 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_gra_max_slope_y1") == 0) {
				pData->dejaggy_arr[value].config_2[3].slope_y1 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_gra_max_slope_s0") == 0) {
				pData->dejaggy_arr[value].config_2[3].slope_s0 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_clr_prct_enable") == 0) {
				pData->dejaggy_arr[value].reg_djg_clr_prct_enable = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_clr_prct_cb_slope_x0") == 0) {
				pData->dejaggy_arr[value].config_3[0].slope_x0 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_clr_prct_cb_slope_x1") == 0) {
				pData->dejaggy_arr[value].config_3[0].slope_x1 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_clr_prct_cb_slope_x2") == 0) {
				pData->dejaggy_arr[value].config_3[0].slope_x2 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_clr_prct_cb_slope_x3") == 0) {
				pData->dejaggy_arr[value].config_3[0].slope_x3 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_clr_prct_cb_slope_y0") == 0) {
				pData->dejaggy_arr[value].config_3[0].slope_y0 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_clr_prct_cb_slope_y1") == 0) {
				pData->dejaggy_arr[value].config_3[0].slope_y1 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_clr_prct_cb_slope_y3") == 0) {
				pData->dejaggy_arr[value].config_3[0].slope_y3 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_clr_prct_cb_slope_s0") == 0) {
				pData->dejaggy_arr[value].config_3[0].slope_s0 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_clr_prct_cb_slope_s2") == 0) {
				pData->dejaggy_arr[value].config_3[0].slope_s2 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_clr_prct_cr_slope_x0") == 0) {
				pData->dejaggy_arr[value].config_3[1].slope_x0 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_clr_prct_cr_slope_x1") == 0) {
				pData->dejaggy_arr[value].config_3[1].slope_x1 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_clr_prct_cr_slope_x2") == 0) {
				pData->dejaggy_arr[value].config_3[1].slope_x2 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_clr_prct_cr_slope_x3") == 0) {
				pData->dejaggy_arr[value].config_3[1].slope_x3 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_clr_prct_cr_slope_y0") == 0) {
				pData->dejaggy_arr[value].config_3[1].slope_y0 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_clr_prct_cr_slope_y1") == 0) {
				pData->dejaggy_arr[value].config_3[1].slope_y1 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_clr_prct_cr_slope_y3") == 0) {
				pData->dejaggy_arr[value].config_3[1].slope_y3 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_clr_prct_cr_slope_s0") == 0) {
				pData->dejaggy_arr[value].config_3[1].slope_s0 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_clr_prct_cr_slope_s2") == 0) {
				pData->dejaggy_arr[value].config_3[1].slope_s2 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_djg_final_gain") == 0) {
				pData->dejaggy_arr[value].reg_djg_final_gain = child.attribute("DecValue").as_int();
			}
		}

	}
	return true;
}

/**
 * @brief 将 DEJAGGY_ARR (数组结构) 中的指定索引项转换为 DEJAGGY (扁平结构)
 * @param srcArr 源数组结构
 * @param dstDejaggy 目标扁平结构
 * @param index 要转换的索引 (通常对应 m_nTableIdx 或当前选中的 Tab/Combo 索引)
 */
void CDejaggyDlg::ConvertArrToDejaggy(const DEJAGGY_ARR& srcArr, DEJAGGY& dstDejaggy)
{
	// 1. 基础使能
	dstDejaggy.reg_djg_enable = srcArr.reg_djg_enable;
	dstDejaggy.reg_djg_clr_prct_enable = srcArr.reg_djg_clr_prct_enable;
	dstDejaggy.reg_djg_final_gain = srcArr.reg_djg_final_gain;


	// 3. 全局磁化 (Global Mag) - 来自 config_2[idx2] 
	// 注意：DEJAGGY_ARR 中 config_2 有 4 项，DEJAGGY 中有 4 组类似的斜率结构。
	// 通常这 4 组结构分别对应 config_2[0], config_2[1], config_2[2], config_2[3]
	// 因此，不应该只用一个 index，而是应该将所有 config_2 映射到 DEJAGGY 的不同部分。

	// --- 修正逻辑：DEJAGGY 结构体看起来是将所有模块的参数都平铺了。
	// DEJAGGY_ARR 则是将同类结构打包成数组。
	// 映射关系推测如下：

	// config_2[0] -> Projection (Prj)
	dstDejaggy.reg_djg_prj_slope_x0 = srcArr.config_2[0].slope_x0;
	dstDejaggy.reg_djg_prj_slope_x1 = srcArr.config_2[0].slope_x1;
	dstDejaggy.reg_djg_prj_slope_y0 = srcArr.config_2[0].slope_y0;
	dstDejaggy.reg_djg_prj_slope_y1 = srcArr.config_2[0].slope_y1;
	dstDejaggy.reg_djg_prj_slope_s0 = srcArr.config_2[0].slope_s0;

	// config_2[1] -> Global Mag (Gmag)
	dstDejaggy.reg_djg_gmag_slope_x0 = srcArr.config_2[1].slope_x0;
	dstDejaggy.reg_djg_gmag_slope_x1 = srcArr.config_2[1].slope_x1;
	dstDejaggy.reg_djg_gmag_slope_y0 = srcArr.config_2[1].slope_y0;
	dstDejaggy.reg_djg_gmag_slope_y1 = srcArr.config_2[1].slope_y1;
	dstDejaggy.reg_djg_gmag_slope_s0 = srcArr.config_2[1].slope_s0;

	// config_2[2] -> Global Mag Map (Gmag Map)
	dstDejaggy.reg_djg_gmag_map_slope_x0 = srcArr.config_2[2].slope_x0;
	dstDejaggy.reg_djg_gmag_map_slope_x1 = srcArr.config_2[2].slope_x1;
	dstDejaggy.reg_djg_gmag_map_slope_y0 = srcArr.config_2[2].slope_y0;
	dstDejaggy.reg_djg_gmag_map_slope_y1 = srcArr.config_2[2].slope_y1;
	dstDejaggy.reg_djg_gmag_map_slope_s0 = srcArr.config_2[2].slope_s0;

	// config_2[3] -> Max Gradient (Gra Max)
	dstDejaggy.reg_djg_gra_max_slope_x0 = srcArr.config_2[3].slope_x0;
	dstDejaggy.reg_djg_gra_max_slope_x1 = srcArr.config_2[3].slope_x1;
	dstDejaggy.reg_djg_gra_max_slope_y0 = srcArr.config_2[3].slope_y0;
	dstDejaggy.reg_djg_gra_max_slope_y1 = srcArr.config_2[3].slope_y1;
	dstDejaggy.reg_djg_gra_max_slope_s0 = srcArr.config_2[3].slope_s0;

	// config_3[0] -> Color Protect Cb
	dstDejaggy.reg_djg_clr_prct_cb_slope_x0 = srcArr.config_3[0].slope_x0;
	dstDejaggy.reg_djg_clr_prct_cb_slope_x1 = srcArr.config_3[0].slope_x1;
	dstDejaggy.reg_djg_clr_prct_cb_slope_x2 = srcArr.config_3[0].slope_x2;
	dstDejaggy.reg_djg_clr_prct_cb_slope_x3 = srcArr.config_3[0].slope_x3;
	dstDejaggy.reg_djg_clr_prct_cb_slope_y0 = srcArr.config_3[0].slope_y0;
	dstDejaggy.reg_djg_clr_prct_cb_slope_y1 = srcArr.config_3[0].slope_y1;
	dstDejaggy.reg_djg_clr_prct_cb_slope_y3 = srcArr.config_3[0].slope_y3;
	dstDejaggy.reg_djg_clr_prct_cb_slope_s0 = srcArr.config_3[0].slope_s0;
	dstDejaggy.reg_djg_clr_prct_cb_slope_s2 = srcArr.config_3[0].slope_s2;

	// config_3[1] -> Color Protect Cr
	dstDejaggy.reg_djg_clr_prct_cr_slope_x0 = srcArr.config_3[1].slope_x0;
	dstDejaggy.reg_djg_clr_prct_cr_slope_x1 = srcArr.config_3[1].slope_x1;
	dstDejaggy.reg_djg_clr_prct_cr_slope_x2 = srcArr.config_3[1].slope_x2;
	dstDejaggy.reg_djg_clr_prct_cr_slope_x3 = srcArr.config_3[1].slope_x3;
	dstDejaggy.reg_djg_clr_prct_cr_slope_y0 = srcArr.config_3[1].slope_y0;
	dstDejaggy.reg_djg_clr_prct_cr_slope_y1 = srcArr.config_3[1].slope_y1;
	dstDejaggy.reg_djg_clr_prct_cr_slope_y3 = srcArr.config_3[1].slope_y3;
	dstDejaggy.reg_djg_clr_prct_cr_slope_s0 = srcArr.config_3[1].slope_s0;
	dstDejaggy.reg_djg_clr_prct_cr_slope_s2 = srcArr.config_3[1].slope_s2;
}

/**
 * @brief 反向转换：将 DEJAGGY 转换为 DEJAGGY_ARR
 */
void CDejaggyDlg::ConvertDejaggyToArr(const DEJAGGY& srcDejaggy, DEJAGGY_ARR& dstArr)
{
	// 1. 基础字段
	dstArr.reg_djg_enable = srcDejaggy.reg_djg_enable;
	dstArr.reg_djg_clr_prct_enable = srcDejaggy.reg_djg_clr_prct_enable;
	dstArr.reg_djg_final_gain = srcDejaggy.reg_djg_final_gain;

	// 2. config_2 映射
	// [0] Prj
	dstArr.config_2[0].slope_x0 = srcDejaggy.reg_djg_prj_slope_x0;
	dstArr.config_2[0].slope_x1 = srcDejaggy.reg_djg_prj_slope_x1;
	dstArr.config_2[0].slope_y0 = srcDejaggy.reg_djg_prj_slope_y0;
	dstArr.config_2[0].slope_y1 = srcDejaggy.reg_djg_prj_slope_y1;
	dstArr.config_2[0].slope_s0 = srcDejaggy.reg_djg_prj_slope_s0;

	// [1] Gmag
	dstArr.config_2[1].slope_x0 = srcDejaggy.reg_djg_gmag_slope_x0;
	dstArr.config_2[1].slope_x1 = srcDejaggy.reg_djg_gmag_slope_x1;
	dstArr.config_2[1].slope_y0 = srcDejaggy.reg_djg_gmag_slope_y0;
	dstArr.config_2[1].slope_y1 = srcDejaggy.reg_djg_gmag_slope_y1;
	dstArr.config_2[1].slope_s0 = srcDejaggy.reg_djg_gmag_slope_s0;

	// [2] Gmag Map
	dstArr.config_2[2].slope_x0 = srcDejaggy.reg_djg_gmag_map_slope_x0;
	dstArr.config_2[2].slope_x1 = srcDejaggy.reg_djg_gmag_map_slope_x1;
	dstArr.config_2[2].slope_y0 = srcDejaggy.reg_djg_gmag_map_slope_y0;
	dstArr.config_2[2].slope_y1 = srcDejaggy.reg_djg_gmag_map_slope_y1;
	dstArr.config_2[2].slope_s0 = srcDejaggy.reg_djg_gmag_map_slope_s0;

	// [3] Gra Max
	dstArr.config_2[3].slope_x0 = srcDejaggy.reg_djg_gra_max_slope_x0;
	dstArr.config_2[3].slope_x1 = srcDejaggy.reg_djg_gra_max_slope_x1;
	dstArr.config_2[3].slope_y0 = srcDejaggy.reg_djg_gra_max_slope_y0;
	dstArr.config_2[3].slope_y1 = srcDejaggy.reg_djg_gra_max_slope_y1;
	dstArr.config_2[3].slope_s0 = srcDejaggy.reg_djg_gra_max_slope_s0;

	// 3. config_3 映射
	// [0] Cb
	dstArr.config_3[0].slope_x0 = srcDejaggy.reg_djg_clr_prct_cb_slope_x0;
	dstArr.config_3[0].slope_x1 = srcDejaggy.reg_djg_clr_prct_cb_slope_x1;
	dstArr.config_3[0].slope_x2 = srcDejaggy.reg_djg_clr_prct_cb_slope_x2;
	dstArr.config_3[0].slope_x3 = srcDejaggy.reg_djg_clr_prct_cb_slope_x3;
	dstArr.config_3[0].slope_y0 = srcDejaggy.reg_djg_clr_prct_cb_slope_y0;
	dstArr.config_3[0].slope_y1 = srcDejaggy.reg_djg_clr_prct_cb_slope_y1;
	dstArr.config_3[0].slope_y3 = srcDejaggy.reg_djg_clr_prct_cb_slope_y3;
	dstArr.config_3[0].slope_s0 = srcDejaggy.reg_djg_clr_prct_cb_slope_s0;
	dstArr.config_3[0].slope_s2 = srcDejaggy.reg_djg_clr_prct_cb_slope_s2;

	// [1] Cr
	dstArr.config_3[1].slope_x0 = srcDejaggy.reg_djg_clr_prct_cr_slope_x0;
	dstArr.config_3[1].slope_x1 = srcDejaggy.reg_djg_clr_prct_cr_slope_x1;
	dstArr.config_3[1].slope_x2 = srcDejaggy.reg_djg_clr_prct_cr_slope_x2;
	dstArr.config_3[1].slope_x3 = srcDejaggy.reg_djg_clr_prct_cr_slope_x3;
	dstArr.config_3[1].slope_y0 = srcDejaggy.reg_djg_clr_prct_cr_slope_y0;
	dstArr.config_3[1].slope_y1 = srcDejaggy.reg_djg_clr_prct_cr_slope_y1;
	dstArr.config_3[1].slope_y3 = srcDejaggy.reg_djg_clr_prct_cr_slope_y3;
	dstArr.config_3[1].slope_s0 = srcDejaggy.reg_djg_clr_prct_cr_slope_s0;
	dstArr.config_3[1].slope_s2 = srcDejaggy.reg_djg_clr_prct_cr_slope_s2;
}

void CDejaggyDlg::SetValue()
{
	int idx = m_cmbTableIdx.GetCurSel();
	//memcpy(&m_strDejaggy, &(m_strXmlData.dejaggy_arr[idx]), sizeof(DEJAGGY));
	ConvertArrToDejaggy( m_strXmlData.dejaggy_arr[idx], m_strDejaggy);
	BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_DEJAGGY, BSL_CMD_WRITE_TUNING_MODULE, &m_strDejaggy, sizeof(DEJAGGY));
	if (!bRet)
	{
		AfxMessageBox("Write Dejaggy parameter Failed!");
	}
	else
	{
		AfxMessageBox("Write Dejaggy parameter Successed!");
	}
}
void CDejaggyDlg::UpdateUI(int tableIdx )
{
	m_cmbTableIdx.ResetContent();
	for (int i = 0;i < m_strXmlData.data_num;i++) {
		CString str;
		str.Format(_T("%d"), i);
		m_cmbTableIdx.AddString(str);
	}
	m_cmbTableIdx.SetCurSel(tableIdx);
	m_cmbSource.ResetContent();
	for (int i = 0;i < m_strXmlData.map_num;i++) {
		CString str;
		str.Format(_T("%s:%d"), m_strXmlData.map_item[i].name, m_strXmlData.map_item[i].value);
		m_cmbSource.AddString(str);
	}
	m_cmbSource.SetCurSel(0);
	SetDlgItemInt(IDC_EDIT_DJY_INDEX_0, m_strXmlData.map_item[m_cmbSource.GetCurSel()].value);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FINAL_GAIN))->SetScrollPos(m_strXmlData.dejaggy_arr[m_cmbSource.GetCurSel()].reg_djg_final_gain);
	SetDlgItemInt(IDC_EDIT_FINAL_GAIN, m_strXmlData.dejaggy_arr[m_cmbSource.GetCurSel()].reg_djg_final_gain);
	((CButton*)GetDlgItem(IDC_CHECK_ENABLE))->SetCheck(m_strXmlData.dejaggy_arr[m_cmbSource.GetCurSel()].reg_djg_enable);
	m_dlgDjySub2.UpdateUI(tableIdx,m_dlgDjySub2.m_nCurIdx);
    m_dlgDjySub1.SetUIValue(tableIdx, m_dlgDjySub1.m_nCurIdx);
}
void CDejaggyDlg::GetValue()
{
	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_DEJAGGY, BSL_CMD_READ_TUNING_MODULE, &m_strDejaggy, sizeof(DEJAGGY));

	if (nRet != sizeof(DEJAGGY))
	{
		AfxMessageBox("Read Dejaggy parameter Failed!");
	}
	else
	{
		ConvertDejaggyToArr(m_strDejaggy, m_strXmlData.dejaggy_arr[m_nTableIdx]);
        //memcpy(&m_strXmlData.dejaggy_arr[m_nTableIdx], &m_strDejaggy, sizeof(DEJAGGY));
		AfxMessageBox("Read Dejaggy parameter Successed!");
	}
	UpdateUI(m_nTableIdx);
}

BOOL CDejaggyDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  在此添加额外的初始化
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FINAL_GAIN))->SetScrollRange(0, 255);
	m_cmbTableIdx.AddString("0");
	m_cmbTableIdx.SetCurSel(0);
	CreateSubDlg();
	ChangeTabSel(0);
	UpdateUI(0);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}


//void CDejaggyDlg::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
//{
	// TODO: 在此添加消息处理程序代码和/或调用默认值

//	CDialog::OnVScroll(nSBCode, nPos, pScrollBar);
//}


void CDejaggyDlg::OnBnClickedBtnNrImportvalue()
{
	// TODO: 在此添加控件通知处理程序代码
	bool bRet = false;
	if (!g_CFrmConnect->m_bTvConnect) {
		CFileDialog dlg(TRUE, _T("xml"), _T("Dejaggy.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("Dejaggy Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
		if (IDOK != dlg.DoModal())
		{
			AfxMessageBox(_T("Load Dejaggy Param Fail!"));
			return;
		}

		USES_CONVERSION;
		//m_docMemc.reset();

		bRet = ImportXml(100);
	}
	else {
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING, 100, "From File");
		SubMenu.AppendMenu(MF_STRING, 101, "From Current TV");

		POINT curPos;
		::GetCursorPos(&curPos);

		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD, curPos.x, curPos.y, this, NULL);
		CFileDialog dlgEx(TRUE, _T("xml"), _T("Dejaggy.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("Dejaggy Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
		switch (nSelection)
		{
		case 100:

			if (IDOK != dlgEx.DoModal())
			{
				AfxMessageBox(_T("Load Dejaggy Param Fail!"));
				return;
			}
			bRet = ImportXml(100);
			break;
		case 101:

			bRet = ImportXml(101);
			break;
		}

	}
	UpdateUI(0);
}


void CDejaggyDlg::OnBnClickedBtnNrExportvalue()
{
	// TODO: 在此添加控件通知处理程序代码
	ExportXml();
}


void CDejaggyDlg::OnBnClickedBtnSetValue()
{
	/*
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}*/
    SetValue();
}


void CDejaggyDlg::OnBnClickedBtnGetValue()
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
    GetValue();
}


void CDejaggyDlg::OnBnClickedBtbSetIndex()
{
	int idx = m_cmbSource.GetCurSel();
	m_strXmlData.map_item[idx].value = GetDlgItemInt(IDC_EDIT_DJY_INDEX_0);
	m_cmbSource.ResetContent();
	for (int i = 0;i < m_strXmlData.map_num;i++) {
		CString str;
		str.Format(_T("%s:%d"), m_strXmlData.map_item[i].name, m_strXmlData.map_item[i].value);
		m_cmbSource.AddString(str);
	}
	m_cmbSource.SetCurSel(idx);
}


void CDejaggyDlg::OnTcnSelchangeTabDjyCurveNew(NMHDR* pNMHDR, LRESULT* pResult)
{
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
    ChangeTabSel(m_tabDjy.GetCurSel());
}


void CDejaggyDlg::OnCbnSelchangeComboNrSrc()
{

	SetDlgItemInt(IDC_EDIT_DJY_INDEX_0, m_strXmlData.map_item[m_cmbSource.GetCurSel()].value);
}


void CDejaggyDlg::OnCbnSelchangeComboNrSrcIndex()
{
	// TODO: 在此添加控件通知处理程序代码
	m_nTableIdx = m_cmbTableIdx.GetCurSel();
    UpdateUI(m_nTableIdx);
}


void CDejaggyDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	int iPos = pScrollBar->GetScrollPos();
	int iID = pScrollBar->GetDlgCtrlID();

	switch (nSBCode)
	{
	case SB_LINERIGHT:
	case SB_PAGERIGHT:
		iPos += 1;
		break;
	case SB_LINELEFT:
	case SB_PAGELEFT:
		iPos -= 1;
		break;
	case SB_THUMBTRACK:
		iPos = nPos;
		break;
	case SB_ENDSCROLL:
		break;
	default:
		;
	}
	pScrollBar->SetScrollPos(iPos);
	char szText[32];
	sprintf(szText, "%d", pScrollBar->GetScrollPos());
	switch (pScrollBar->GetDlgCtrlID())
	{
	case IDC_SCROLLBAR_FINAL_GAIN:
		g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].reg_djg_final_gain = pScrollBar->GetScrollPos();
		//m_pkCur.nH1 = m_pkCustom.nH1 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH1 = pScrollBar->GetScrollPos();
		SetDlgItemText(IDC_EDIT_FINAL_GAIN, szText);
		break;
	}
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}
