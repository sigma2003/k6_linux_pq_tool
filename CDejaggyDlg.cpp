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

	//xml	
	xml_document doc;
	//declaration
	xml_node declaration_node = doc.append_child(pugi::node_declaration);
	declaration_node.append_attribute("version") = "1.0";
	declaration_node.append_attribute("encoding") = "UTF-8";
	declaration_node.append_attribute("standalone") = "no";
	//root
	pugi::xml_node root = doc.append_child("root");

	xml_node enhance0 = root.append_child("enhance");
	enhance0.append_attribute("major_version") = 0;// m_nrdata.nMajorVersion;

	xml_node enhance1 = root.append_child("enhance");
	enhance1.append_attribute("version") = GetCurrentTimeByMinite();

	//input_mapping_table
	xml_node input_mapping_table_node = root.append_child("mode");
	input_mapping_table_node.append_attribute("Name") = "input_mapping_table";
	xml_node source_node, param_node;
	/*
	for (int srcidx = 0; srcidx < m_strDeringXmlData.map_num; srcidx++)
	{
		source_node = input_mapping_table_node.append_child("param");
		source_node.append_attribute("Name") = m_strDeringXmlData.map_item[srcidx].name;
		source_node.append_attribute("DecValue") = m_strDeringXmlData.map_item[srcidx].value;
	}
	for (int srcidx = 0; srcidx < m_strDeringXmlData.dering_num; srcidx++)
	{
		CString tableIdx = "";
		tableIdx.Format(_T("tab_idx_%d"), srcidx);
		xml_node table = root.append_child("table");
		table.append_attribute("Name") = tableIdx;
		xml_node p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_dering_en";
		p.append_attribute("DecValue") = (int)m_strDeringXmlData.dejaggy_arr[srcidx].dering_en;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_penalty_config";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].penalty_config;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_varr_penalty_med_rsh";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].varr_med_rsh;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_varr_penalty_snr_rsh";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].varr_snr_rsh;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_conr_penalty_max";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].conr_max;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_luma_penalty_afa";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].luma_afa;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_luma_penalty_slp";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].luma_slp;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_luma_penalty_max";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].luma_max;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_luma_penalty_cor";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].luma_cor;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_edge_penalty_gain0";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].edge_gain0;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_edge_penalty_gain1";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].edge_gain1;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_edge_penalty_gain2";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].edge_gain2;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_edge_penalty_rsh";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].edge_rsh;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_edge_penalty_max";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].edge_max;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_csat_penalty_cor";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].csat_cor;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_csat_penalty_gain";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].csat_gain;

		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_csat_penalty_max";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].csat_max;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_alpha_gain";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].alpha_gain;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_alpha_dbg";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].alpha_dbg;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_alpha_dbg_th";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].alpha_dbg_th;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_snr_sel";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].snr_sel;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_snr_chk_middle_pxl";
		p.append_attribute("DecValue") = (int)m_strDeringXmlData.dejaggy_arr[srcidx].snr_chk_middle_pxl;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_snr_th1";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].snr_th1;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_snr_gain1";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].snr_gain1;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_snr_gain2";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].snr_gain2;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_snr_slope";
		p.append_attribute("DecValue") = m_strDeringXmlData.dejaggy_arr[srcidx].snr_slope;

	}

	*/

	doc.save_file(dlg.GetPathName());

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
			system("adb pull /mnt/vendor/enhance " + g_strXmldic);

			//检测文件是否存在
			strcpy(xmlPath, g_szXmldic);
			_tcscat(xmlPath, _T("\\enhance\\dejaggy.xml"));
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
BOOL CDejaggyDlg::WriteXml(CString path, LPXMLDATA pData)
{
	char g_szXmldic[MAX_PATH];
	GetExeFilePath(g_szXmldic, "", MAX_PATH);
	_tcscat(g_szXmldic, _T("\\write"));
	return false;
}
void CDejaggyDlg::SetValue()
{
	int idx = m_cmbTableIdx.GetCurSel();
	memcpy(&m_strDejaggy, &(m_strXmlData.dejaggy_arr[idx]), sizeof(DEJAGGY));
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
	
	for (int i = 0;i < m_strXmlData.data_num;i++) {
		CString str;
		str.Format(_T("%d"), i);
		m_cmbTableIdx.AddString(str);
	}
	m_cmbTableIdx.SetCurSel(tableIdx);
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
        memcpy(&m_strXmlData.dejaggy_arr[m_nTableIdx], &m_strDejaggy, sizeof(DEJAGGY));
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
	ImportXml(100);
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
	// TODO: 在此添加控件通知处理程序代码
	m_strXmlData.map_item[m_cmbSource.GetCurSel()].value = GetDlgItemInt(IDC_EDIT_DJY_INDEX_0);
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
