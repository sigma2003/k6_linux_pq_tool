// CDeringDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
//#include "afxdialogex.h"
#include "CDeringDlg.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

// CDeringDlg 对话框
extern CFrmConnect* g_CFrmConnect;
IMPLEMENT_DYNAMIC(CDeringDlg, CDialog)
CDeringDlg* g_pDeringDlg;
CDeringDlg::CDeringDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_DERING, pParent)
{
	g_pDeringDlg = (CDeringDlg*)this;
	m_Dering_data.dering_en = true;
	m_Dering_data.penalty_config = 31;
	m_Dering_data.varr_med_rsh = 7;
	m_Dering_data.varr_snr_rsh = 7;
	m_Dering_data.conr_max = 250;
	m_Dering_data.luma_afa = 3;
	m_Dering_data.luma_slp = 50;
	m_Dering_data.luma_max =200;
	m_Dering_data.luma_cor = 20;
	m_Dering_data.edge_gain0 = 8;
	m_Dering_data.edge_gain1 = 2;
	m_Dering_data.edge_gain2 = 4;
	m_Dering_data.edge_rsh = 2;
	m_Dering_data.edge_max = 200;
	m_Dering_data.csat_cor = 16;
	m_Dering_data.csat_gain = 4;
	m_Dering_data.csat_max =100;
	m_Dering_data.alpha_gain = 12;
	m_Dering_data.alpha_dbg = 0;
	m_Dering_data.alpha_dbg_th =250;
	m_Dering_data.snr_sel = 0;
	m_Dering_data.snr_chk_middle_pxl = 1;
	m_Dering_data.snr_th1 = 10;
	m_Dering_data.snr_gain1 = 180;
	m_Dering_data.snr_gain2 = 60;
	m_Dering_data.snr_slope = 576;

}

CDeringDlg::~CDeringDlg()
{
}

void CDeringDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB_DE_CURVE_NEW, m_tabDering);
	DDX_Control(pDX, IDC_COMBO_NR_SRC_INDEX, m_cmbTableIndex);
	DDX_Control(pDX, IDC_COMBO_DR_SRC, m_cmbDrSrcIndex);
	
}


BEGIN_MESSAGE_MAP(CDeringDlg, CDialog)
	ON_BN_CLICKED(IDC_BTN_SET_VALUE, &CDeringDlg::OnBnClickedBtnSetValue)
	ON_BN_CLICKED(IDC_BTN_GET_VALUE, &CDeringDlg::OnBnClickedBtnGetValue)
	ON_BN_CLICKED(IDC_BUTTON_NR_WRITEXML, &CDeringDlg::OnBnClickedButtonNrWritexml)
	ON_BN_CLICKED(IDC_BUTTON_NR_READXML, &CDeringDlg::OnBnClickedButtonNrReadxml)
	ON_BN_CLICKED(IDC_RESUME_ADJUST, &CDeringDlg::OnBnClickedResumeAdjust)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO, &CDeringDlg::OnBnClickedBtnApplyTo)
	ON_BN_CLICKED(IDC_BTN_APPLY_CURRENT, &CDeringDlg::OnBnClickedBtnApplyCurrent)
	ON_CBN_SELCHANGE(IDC_COMBO_NR_SRC_INDEX, &CDeringDlg::OnCbnSelchangeComboNrSrcIndex)
	ON_BN_CLICKED(IDC_BTN_NR_ImportValue, &CDeringDlg::OnBnClickedBtnNrImportvalue)
	ON_BN_CLICKED(IDC_BTN_NR_ExportValue, &CDeringDlg::OnBnClickedBtnNrExportvalue)
	ON_BN_CLICKED(IDC_BTB_SET_INDEX, &CDeringDlg::OnBnClickedBtbSetIndex)
	ON_CBN_SELCHANGE(IDC_COMBO_DR_SRC, &CDeringDlg::OnCbnSelchangeComboDrSrc)
END_MESSAGE_MAP()


// CDeringDlg 消息处理程序


BOOL CDeringDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  在此添加额外的初始化
	CreateSubDlg();
	ChangeTabSel(0);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void CDeringDlg::ChangeTabSel(int nIndex)
{
	m_tabDering.SetCurSel(nIndex);
	m_dlgDreingSub.EnableWindow(TRUE);
	m_dlgDreingSub.ShowWindow( SW_SHOW);
}
void CDeringDlg::CreateSubDlg()
{
	TCHAR szSubName[1][10] = { "DRING"};
	CRect rect;
	for (int i = 0; i < 1; i++)
	{
		m_tabDering.InsertItem(i, szSubName[i]);
	}
	m_tabDering.GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_tabDering.AdjustRect(FALSE, &rect);

	m_dlgDreingSub.Create(IDD_DIALOG_DERING_CURVE, this);
	m_dlgDreingSub.MoveWindow(&rect, FALSE);

}

void CDeringDlg::OnBnClickedBtnSetValue()
{

	
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	m_dlgDreingSub.GetDlgItemValue();
	SetValue();
}
void CDeringDlg::SetValue()
{
	BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_DERING_INFO, BSL_CMD_WRITE_TUNING_MODULE, &m_Dering_data, sizeof(DERING));
	if (!bRet)
	{
		AfxMessageBox("Write Dering parameter Failed!");
	}
	else
	{
		AfxMessageBox("Write Dering parameter Successed!");
	}
}

void CDeringDlg::OnBnClickedBtnGetValue()
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	GetValue();
	m_dlgDreingSub.UpdateValue();
}
void CDeringDlg::GetValue()
{
	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_DERING_INFO, BSL_CMD_READ_TUNING_MODULE, &m_Dering_data, sizeof(DERING));

	if (nRet != sizeof(DERING))
	{
		AfxMessageBox("Read Dering parameter Failed!");
	}
	else
	{
		AfxMessageBox("Read Dering parameter Successed!");
	}
}

void CDeringDlg::OnBnClickedButtonNrWritexml()
{
	// TODO: 在此添加控件通知处理程序代码
}


void CDeringDlg::OnBnClickedButtonNrReadxml()
{
	// TODO: 在此添加控件通知处理程序代码
}


void CDeringDlg::OnBnClickedResumeAdjust()
{
	// TODO: 在此添加控件通知处理程序代码
}


void CDeringDlg::OnBnClickedBtnApplyTo()
{
	// TODO: 在此添加控件通知处理程序代码
}


void CDeringDlg::OnBnClickedBtnApplyCurrent()
{
	// TODO: 在此添加控件通知处理程序代码
}


void CDeringDlg::OnCbnSelchangeComboNrSrcIndex()
{
	memcpy(&m_Dering_data , &(m_strDeringXmlData.dering_list[m_cmbTableIndex.GetCurSel()]),sizeof(DERING));
	m_dlgDreingSub.UpdateValue();
}

BOOL CDeringDlg::ExportXml()
{

	CFileDialog dlg(FALSE, _T("xml"), _T("DERING.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("DERING Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);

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
		p.append_attribute("DecValue") =(int) m_strDeringXmlData.dering_list[srcidx].dering_en;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_penalty_config";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].penalty_config;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_varr_penalty_med_rsh";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].varr_med_rsh;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_varr_penalty_snr_rsh";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].varr_snr_rsh;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_conr_penalty_max";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].conr_max;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_luma_penalty_afa";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].luma_afa;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_luma_penalty_slp";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].luma_slp;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_luma_penalty_max";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].luma_max;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_luma_penalty_cor";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].luma_cor;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_edge_penalty_gain0";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].edge_gain0;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_edge_penalty_gain1";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].edge_gain1;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_edge_penalty_gain2";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].edge_gain2;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_edge_penalty_rsh";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].edge_rsh;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_edge_penalty_max";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].edge_max;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_csat_penalty_cor";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].csat_cor;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_csat_penalty_gain";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].csat_gain;

		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_csat_penalty_max";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].csat_max;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_alpha_gain";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].alpha_gain;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_alpha_dbg";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].alpha_dbg;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_alpha_dbg_th";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].alpha_dbg_th;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_snr_sel";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].snr_sel;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_snr_chk_middle_pxl";
		p.append_attribute("DecValue") = (int)m_strDeringXmlData.dering_list[srcidx].snr_chk_middle_pxl;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_snr_th1";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].snr_th1;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_snr_gain1";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].snr_gain1;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_snr_gain2";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].snr_gain2;
		p = table.append_child("param");
		p.append_attribute("name") = "reg_vdi_dering_snr_slope";
		p.append_attribute("DecValue") = m_strDeringXmlData.dering_list[srcidx].snr_slope;

	}
	


	doc.save_file(dlg.GetPathName());

	return TRUE;
}




BOOL CDeringDlg::ReadXml(CString path, LPDERING_XML_DATA pData)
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
        pData->map_item[count-1].value = value;
	}

	pugi::xpath_node_set items1 = doc.select_nodes("/root/table");
	pData->dering_num = items1.size();
	count = 0;
	for (pugi::xpath_node xnode : items1) {
		pugi::xml_node item = xnode.node();
		
		CString tableName = item.attribute("Name").as_string();
		int pos = tableName.ReverseFind('_');
		CString it = tableName.Mid(pos+1);
		int value = _ttoi(it);
		for (pugi::xml_node child : item.children()) {
			if (strcmp(child.attribute("name").as_string(),"reg_vdi_dering_dering_en") == 0) {
				pData->dering_list[value].dering_en = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_penalty_config") == 0) {
				pData->dering_list[value].penalty_config = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_varr_penalty_med_rsh") == 0) {
				pData->dering_list[value].varr_med_rsh = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_varr_penalty_snr_rsh") == 0) {
				pData->dering_list[value].varr_snr_rsh = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_conr_penalty_max") == 0) {
				pData->dering_list[value].conr_max = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_luma_penalty_afa") == 0) {
				pData->dering_list[value].luma_afa = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_luma_penalty_slp") == 0) {
				pData->dering_list[value].luma_slp = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_luma_penalty_max") == 0) {
				pData->dering_list[value].luma_max = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_luma_penalty_cor") == 0) {
				pData->dering_list[value].luma_cor = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_edge_penalty_gain0") == 0) {
				pData->dering_list[value].edge_gain0 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_edge_penalty_gain1") == 0) {
				pData->dering_list[value].edge_gain1 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_edge_penalty_gain2") == 0) {
				pData->dering_list[value].edge_gain2 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_edge_penalty_rsh") == 0) {
				pData->dering_list[value].edge_rsh = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_alpha_dbg_th") == 0) {
				pData->dering_list[value].alpha_dbg_th = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_alpha_dbg") == 0) {
				pData->dering_list[value].alpha_dbg = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_alpha_gain") == 0) {
				pData->dering_list[value].alpha_gain = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_csat_penalty_max") == 0) {
				pData->dering_list[value].csat_max = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_csat_penalty_gain") == 0) {
				pData->dering_list[value].csat_gain = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_csat_penalty_cor") == 0) {
				pData->dering_list[value].csat_cor = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_edge_penalty_max") == 0) {
				pData->dering_list[value].edge_max = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_snr_sel") == 0) {
				pData->dering_list[value].snr_sel = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_snr_chk_middle_pxl") == 0) {
				pData->dering_list[value].snr_chk_middle_pxl = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_snr_th1") == 0) {
				pData->dering_list[value].snr_th1 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_snr_gain1") == 0) {
				pData->dering_list[value].snr_gain1 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_snr_gain2") == 0) {
				pData->dering_list[value].snr_gain2 = child.attribute("DecValue").as_int();
			}
			if (strcmp(child.attribute("name").as_string(), "reg_vdi_dering_snr_slope") == 0) {
				pData->dering_list[value].snr_slope = child.attribute("DecValue").as_int();
			}
		}

	}
	return true;
}
BOOL CDeringDlg::WriteXml(CString path, LPDERING_XML_DATA pData)
{
	char g_szXmldic[MAX_PATH];
	GetExeFilePath(g_szXmldic, "", MAX_PATH);
	_tcscat(g_szXmldic, _T("\\write"));
	return false;
}
BOOL CDeringDlg::ImportXml(int nSelection)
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
			system("adb pull /mnt/vendor/prodnv/enhance/Dering.xml " + g_strXmldic);

			//检测文件是否存在
			strcpy(xmlPath, g_szXmldic);
			_tcscat(xmlPath, _T("\\enhance\\Dering.xml"));
			if (FILE* file = fopen(xmlPath, "r")) {
				fclose(file);
			}
			else {
				AfxMessageBox("Get TV Dering XML Failed!");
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
	return ReadXml(xmlPath, &m_strDeringXmlData);

}
CString CDeringDlg::GetXmlPath() {
	CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST, _T("Dering Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
	if (IDOK != dlg.DoModal())
	{
		return "";
	}
	return dlg.GetPathName();
}
void CDeringDlg::UpdateUI()
{
	for (int i = 0;i < m_strDeringXmlData.dering_num;i++) {
		CString str;
		str.Format(_T("%d"), i);
		m_cmbTableIndex.AddString(str);
	}
	m_cmbTableIndex.SetCurSel(0);
	for (int i = 0;i < m_strDeringXmlData.map_num;i++) {
		CString str;
		str.Format(_T("%s:%d"), m_strDeringXmlData.map_item[i].name, m_strDeringXmlData.map_item[i].value);
		m_cmbDrSrcIndex.AddString(str);
	}
	m_cmbDrSrcIndex.SetCurSel(0);
	SetDlgItemInt(IDC_EDIT_DR_SRC_INDEX, m_strDeringXmlData.map_item[0].value);

	m_dlgDreingSub.UpdateValue();
}
void CDeringDlg::OnBnClickedBtnNrImportvalue()
{

	bool bRet = false;
	if (!g_CFrmConnect->m_bTvConnect) {
		CFileDialog dlg(TRUE, _T("xml"), _T("Dering.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("Dering Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
		if (IDOK != dlg.DoModal())
		{
			AfxMessageBox(_T("Load Dering Param Fail!"));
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
		CFileDialog dlgEx(TRUE, _T("xml"), _T("Dering.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("Dering Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
		switch (nSelection)
		{
		case 100:

			if (IDOK != dlgEx.DoModal())
			{
				AfxMessageBox(_T("Load Dering Param Fail!"));
				return;
			}
			bRet = ImportXml(100);
			break;
		case 101:

			bRet = ImportXml(101);
			break;
		}

	}
	UpdateUI();
}


BOOL CDeringDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 在此添加专用代码和/或调用基类

	return CDialog::PreTranslateMessage(pMsg);
}


BOOL CDeringDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
	// TODO: 在此添加专用代码和/或调用基类

	return CDialog::OnCommand(wParam, lParam);
}


void CDeringDlg::OnBnClickedBtnNrExportvalue()
{
	m_dlgDreingSub.GetDlgItemValue();
	if (ExportXml()) {
		AfxMessageBox("Export Dering XML Success!");
	}
	else {
        AfxMessageBox("Export Dering XML Failed!");
	}
	
}


void CDeringDlg::OnBnClickedBtbSetIndex()
{
	// TODO: 在此添加控件通知处理程序代码
	int idx = m_cmbDrSrcIndex.GetCurSel();
	m_strDeringXmlData.map_item[idx].value = GetDlgItemInt(IDC_EDIT_DR_SRC_INDEX);
	
}


void CDeringDlg::OnCbnSelchangeComboDrSrc()
{
	// TODO: 在此添加控件通知处理程序代码
	int idx = m_cmbDrSrcIndex.GetCurSel();

	SetDlgItemInt(IDC_EDIT_DR_SRC_INDEX, m_strDeringXmlData.map_item[idx].value);
}
