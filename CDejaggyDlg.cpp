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
}

CDejaggyDlg::~CDejaggyDlg()
{
}

void CDejaggyDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB_DJY_CURVE_NEW, m_tabDjy);
}


BEGIN_MESSAGE_MAP(CDejaggyDlg, CDialog)
	ON_WM_VSCROLL()
END_MESSAGE_MAP()
void CDejaggyDlg::ChangeTabSel(int nIndex)
{
	m_tabDjy.SetCurSel(nIndex);
	m_dlgDjySub1.EnableWindow(TRUE);
	m_dlgDjySub1.ShowWindow(SW_SHOW);
}

void CDejaggyDlg::CreateSubDlg()
{
	TCHAR szSubName[2][15] = { "2 STAGE CURVE", "3 STAGE CURVE" };
	CRect rect;
	for (int i = 0; i < 1; i++)
	{
		m_tabDjy.InsertItem(i, szSubName[i]);
	}
	m_tabDjy.GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_tabDjy.AdjustRect(FALSE, &rect);

	m_dlgDjySub1.Create(IDD_DIALOG_DJG_SUB1, this);
	m_dlgDjySub1.MoveWindow(&rect, FALSE);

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
		p.append_attribute("DecValue") = (int)m_strDeringXmlData.dering_list[srcidx].dering_en;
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
			_tcscat(xmlPath, _T("\\enhance\\Dering.xml"));
			if (FILE* file = fopen(xmlPath, "r")) {
				fclose(file);
			}
			else {
				AfxMessageBox("Get TV NR XML Failed!");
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
	//return ReadXml(xmlPath, &m_strDeringXmlData);

}
void CDejaggyDlg::SetValue()
{
	BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_DEJAGGY, BSL_CMD_WRITE_TUNING_MODULE, &m_strDejaggy, sizeof(DEJAGGY));
	if (!bRet)
	{
		AfxMessageBox("Write Dering parameter Failed!");
	}
	else
	{
		AfxMessageBox("Write Dering parameter Successed!");
	}
}
void CDejaggyDlg::UpdateUI()
{
	/*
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

	m_dlgDreingSub.UpdateValue();*/
}
void CDejaggyDlg::GetValue()
{
	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_DEJAGGY, BSL_CMD_READ_TUNING_MODULE, &m_strDejaggy, sizeof(DEJAGGY));

	if (nRet != sizeof(DEJAGGY))
	{
		AfxMessageBox("Read Dering parameter Failed!");
	}
	else
	{
		AfxMessageBox("Read Dering parameter Successed!");
	}
}

BOOL CDejaggyDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  在此添加额外的初始化
	CreateSubDlg();
	ChangeTabSel(0);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}


void CDejaggyDlg::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值

	CDialog::OnVScroll(nSBCode, nPos, pScrollBar);
}
