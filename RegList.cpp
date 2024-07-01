/*
*SPDX-FileContributor:  CReglistDlg implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "RegList.h"
#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CReglistDlg *g_pRegList;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// RegList dialog

CReglistDlg::CReglistDlg(CWnd* pParent /*=NULL*/)
: CDialog(CReglistDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CReglistDlg)

	//}}AFX_DATA_INIT

	g_pRegList = (CReglistDlg *)this;
	m_bSatGain = 1;
	m_bDCC = 1;
	m_bUVFunction = 1;
	m_bLocalDimming = 1;

}

CReglistDlg::~CReglistDlg()
{	

}

void CReglistDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPR)
	
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CReglistDlg, CDialog)
	//{{AFX_MSG_MAP(CPR)
	//ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BUTTON_EXPORT_REG, OnBtnSaveParam)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPR message handlers


BOOL CReglistDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CReglistDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch(nCtrlID)
	{
	  case BN_CLICKED:
		case IDC_CHECK_REG_SATURATION:
			m_bSatGain=((CButton*)GetDlgItem(IDC_CHECK_REG_SATURATION))->GetCheck();
			break;
		case IDC_CHECK_REG_UV:
			m_bUVFunction=((CButton*)GetDlgItem(IDC_CHECK_REG_UV))->GetCheck();
			break;
		case IDC_CHECK_REG_DCC:
			m_bDCC=((CButton*)GetDlgItem(IDC_CHECK_REG_DCC))->GetCheck();
			break;
		case IDC_CHECK_REG_COLORMATRIX:
			m_bColorMatrix=((CButton*)GetDlgItem(IDC_CHECK_REG_COLORMATRIX))->GetCheck();
			break;
		default:
			break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CReglistDlg::GetValue()
{
	if(g_CFrmConnect->m_bTvConnect)
	{
		if(m_bSatGain)
		{
			INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_CPR, BSL_CMD_READ_TUNING_MODULE, &m_SatReg, sizeof(SatgainData));
			if (nRet != sizeof(m_SatReg))
			{
				AfxMessageBox("Read SatGain Reg Failed!");
				return;
			}
		}

		if(m_bUVFunction)
		{
			INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_CPR, BSL_CMD_READ_TUNING_MODULE, &m_UvReg, sizeof(uv_table));
			if (nRet != sizeof(m_UvReg))
			{
				AfxMessageBox("Read UV Reg Failed!");
				return;
			}
		}

		if(m_bDCC)
		{
			INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_CPR, BSL_CMD_READ_TUNING_MODULE, &m_DccReg, sizeof(dcc_cfg));
			if (nRet != sizeof(m_DccReg))
			{
				AfxMessageBox("Read DCC Reg Failed!");
				return;
			}
		}

		if(m_bColorMatrix)
		{
			INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_CPR, BSL_CMD_READ_TUNING_MODULE, &m_CmReg, sizeof(cm_table));
			if (nRet != sizeof(m_CmReg))
			{
				AfxMessageBox("Read DCC Reg Failed!");
				return;
			}
		}
	}
	else
	{
		AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
		return;
	}
}

VOID CReglistDlg::OnBtnSaveParam()
{
	GetValue();
	CFileDialog dlg(FALSE, _T("xml"), _T("RegList.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("CPR Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
	if(IDOK != dlg.DoModal())
	{
		AfxMessageBox(_T("Save Param Fail!"));
		return;
	}
	xml_document doc;
	//declaration
	xml_node declaration_node = doc.append_child(pugi::node_declaration);
	declaration_node.append_attribute("version") = "1.0";
	declaration_node.append_attribute("encoding") = "UTF-8";
	declaration_node.append_attribute("standalone") = "no";
	//root
	pugi::xml_node root = doc.append_child("root");

	if(m_bSatGain)
	{
		xml_node saturation_gain = root.append_child("saturation_gain");

		xml_node sat_en = saturation_gain.append_child("param");
		sat_en.append_attribute("sat_en") = m_SatReg.bDpySatEn;

		xml_node sat_opt = saturation_gain.append_child("param");
		sat_opt.append_attribute("sat_opt") = m_SatReg.bDpySatOpt;

		xml_node sat_all = saturation_gain.append_child("param");
		sat_all.append_attribute("sat_all") = m_SatReg.nDpySatAll;

		xml_node dpy_hue = saturation_gain.append_child("param");
		dpy_hue.append_attribute("dpy_hue") = m_SatReg.nDpyHue;

		xml_node sat_gain_0 = saturation_gain.append_child("param");
		sat_gain_0.append_attribute("sat_gain_0") = m_SatReg.sat_gain_0;

		xml_node sat_gain_1 = saturation_gain.append_child("param");
		sat_gain_1.append_attribute("sat_gain_1") = m_SatReg.sat_gain_1;

		xml_node sat_gain_2 = saturation_gain.append_child("param");
		sat_gain_2.append_attribute("sat_gain_2") = m_SatReg.sat_gain_2;

		xml_node sat_gain_3 = saturation_gain.append_child("param");
		sat_gain_3.append_attribute("sat_gain_3") = m_SatReg.sat_gain_3;

		xml_node sat_gain_4 = saturation_gain.append_child("param");
		sat_gain_4.append_attribute("sat_gain_4") = m_SatReg.sat_gain_4;

		xml_node sat_gain_5 = saturation_gain.append_child("param");
		sat_gain_5.append_attribute("sat_gain_5") = m_SatReg.sat_gain_5;

		xml_node sat_gain_6 = saturation_gain.append_child("param");
		sat_gain_6.append_attribute("sat_gain_6") = m_SatReg.sat_gain_6;

		xml_node sat_gain_7 = saturation_gain.append_child("param");
		sat_gain_7.append_attribute("sat_gain_7") = m_SatReg.sat_gain_7;

		xml_node sat_gain_8 = saturation_gain.append_child("param");
		sat_gain_8.append_attribute("sat_gain_8") = m_SatReg.sat_gain_8;

		xml_node sat_gain_9 = saturation_gain.append_child("param");
		sat_gain_9.append_attribute("sat_gain_9") = m_SatReg.sat_gain_9;

		xml_node sat_gain_10 = saturation_gain.append_child("param");
		sat_gain_10.append_attribute("sat_gain_10") = m_SatReg.sat_gain_10;

		xml_node sat_gain_11 = saturation_gain.append_child("param");
		sat_gain_11.append_attribute("sat_gain_11") = m_SatReg.sat_gain_11;

		xml_node sat_gain_12 = saturation_gain.append_child("param");
		sat_gain_12.append_attribute("sat_gain_12") = m_SatReg.sat_gain_12;

		xml_node sat_gain_13 = saturation_gain.append_child("param");
		sat_gain_13.append_attribute("sat_gain_13") = m_SatReg.sat_gain_13;

		xml_node sat_gain_14 = saturation_gain.append_child("param");
		sat_gain_14.append_attribute("sat_gain_14") = m_SatReg.sat_gain_14;

		xml_node sat_gain_15 = saturation_gain.append_child("param");
		sat_gain_15.append_attribute("sat_gain_15") = m_SatReg.sat_gain_15;

		xml_node sat_gain_16 = saturation_gain.append_child("param");
		sat_gain_16.append_attribute("sat_gain_16") = m_SatReg.sat_gain_16;
	}

	if(m_bUVFunction)
	{
// 		xml_node uv_function = root.append_child("uv_function");
// 
// 		xml_node uv_coring = uv_function.append_child("uv_coring");
// 
// 		xml_node paramnode = uv_coring.append_child("param");
// 		paramnode.append_attribute("uv_coring_en") = m_UvReg.uvcoring.bUVCoring_en;
// 
// 		paramnode = uv_coring.append_child("param");
// 		paramnode.append_attribute("uv_coring_opt") = m_UvReg.uvcoring.bUVCoring_opt;
// 
// 		paramnode = uv_coring.append_child("param");
// 		paramnode.append_attribute("luma_th_lo_0") = m_UvReg.uvcoring.uv_coring_lu_th_lo0;
// 
// 		paramnode = uv_coring.append_child("param");
// 		paramnode.append_attribute("luma_th_lo_1") = m_UvReg.uvcoring.uv_coring_lu_th_lo1;
// 
// 		paramnode = uv_coring.append_child("param");
// 		paramnode.append_attribute("luma_th_hi_0") = m_UvReg.uvcoring.uv_coring_lu_th_hi0;
// 
// 		paramnode = uv_coring.append_child("param");
// 		paramnode.append_attribute("luma_th_hi_1") = m_UvReg.uvcoring.uv_coring_lu_th_hi1;
// 
// 		paramnode = uv_coring.append_child("param");
// 		paramnode.append_attribute("luma_blend_slope_0") = m_UvReg.uvcoring.uv_coring_blend_slope0;
// 
// 		paramnode = uv_coring.append_child("param");
// 		paramnode.append_attribute("luma_blend_slope_1") = m_UvReg.uvcoring.uv_coring_blend_slope1;
// 
// 		xml_node sat1 = uv_coring.append_child("sat1");
// 
// 		paramnode = sat1.append_child("param");
// 		paramnode.append_attribute("interval_a") = m_UvReg.uvcoring.uv_coring_sat[0][0];
// 
// 		paramnode = sat1.append_child("param");
// 		paramnode.append_attribute("interval_b") = m_UvReg.uvcoring.uv_coring_sat[0][1];
// 
// 		paramnode = sat1.append_child("param");
// 		paramnode.append_attribute("interval_c") = m_UvReg.uvcoring.uv_coring_sat[0][2];
// 
// 		paramnode = sat1.append_child("param");
// 		paramnode.append_attribute("interval_d") = m_UvReg.uvcoring.uv_coring_sat[0][3];
// 
// 		paramnode = sat1.append_child("param");
// 		paramnode.append_attribute("interval_e") = m_UvReg.uvcoring.uv_coring_sat[0][4];
// 
// 		paramnode = sat1.append_child("param");
// 		paramnode.append_attribute("interval_f") = m_UvReg.uvcoring.uv_coring_sat[0][5];
// 
// 		paramnode = sat1.append_child("param");
// 		paramnode.append_attribute("interval_g") = m_UvReg.uvcoring.uv_coring_sat[0][6];
// 
// 		xml_node sat2 = uv_coring.append_child("sat2");
// 
// 		paramnode = sat2.append_child("param");
// 		paramnode.append_attribute("interval_a") = m_UvReg.uvcoring.uv_coring_sat[1][0];
// 
// 		paramnode = sat2.append_child("param");
// 		paramnode.append_attribute("interval_b") = m_UvReg.uvcoring.uv_coring_sat[1][1];
// 
// 		paramnode = sat2.append_child("param");
// 		paramnode.append_attribute("interval_c") = m_UvReg.uvcoring.uv_coring_sat[1][2];
// 
// 		paramnode = sat2.append_child("param");
// 		paramnode.append_attribute("interval_d") = m_UvReg.uvcoring.uv_coring_sat[1][3];
// 
// 		paramnode = sat2.append_child("param");
// 		paramnode.append_attribute("interval_e") = m_UvReg.uvcoring.uv_coring_sat[1][4];
// 
// 		paramnode = sat2.append_child("param");
// 		paramnode.append_attribute("interval_f") = m_UvReg.uvcoring.uv_coring_sat[1][5];
// 
// 		paramnode = sat2.append_child("param");
// 		paramnode.append_attribute("interval_g") = m_UvReg.uvcoring.uv_coring_sat[1][6];
// 
// 		xml_node sat3 = uv_coring.append_child("sat3");
// 
// 		paramnode = sat3.append_child("param");
// 		paramnode.append_attribute("interval_a") = m_UvReg.uvcoring.uv_coring_sat[1][0];
// 
// 		paramnode = sat3.append_child("param");
// 		paramnode.append_attribute("interval_b") = m_UvReg.uvcoring.uv_coring_sat[1][1];
// 
// 		paramnode = sat3.append_child("param");
// 		paramnode.append_attribute("interval_c") = m_UvReg.uvcoring.uv_coring_sat[1][2];
// 
// 		paramnode = sat3.append_child("param");
// 		paramnode.append_attribute("interval_d") = m_UvReg.uvcoring.uv_coring_sat[1][3];
// 
// 		paramnode = sat3.append_child("param");
// 		paramnode.append_attribute("interval_e") = m_UvReg.uvcoring.uv_coring_sat[1][4];
// 
// 		paramnode = sat3.append_child("param");
// 		paramnode.append_attribute("interval_f") = m_UvReg.uvcoring.uv_coring_sat[1][5];
// 
// 		paramnode = sat3.append_child("param");
// 		paramnode.append_attribute("interval_g") = m_UvReg.uvcoring.uv_coring_sat[1][6];
// 
// 		//UV_Offset
// 		xml_node uv_offset = uv_function.append_child("uv_offset");
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("uv_offset_en") = m_UvReg.uvoffset.m_UVOffsetEn;
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("uv_offset_method_sel") = m_UvReg.uvoffset.m_UVOffsetMethodSel;
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("lumi_low") = m_UvReg.uvoffset.uv_off_lumi_low;
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("lumi_high") = m_UvReg.uvoffset.uv_off_lumi_high;
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("cb_method_1") = m_UvReg.uvoffset.uv_off_cb[0];
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("cb_method_2") = m_UvReg.uvoffset.uv_off_cb[1];
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("slope_maxrgb_cb") = m_UvReg.uvoffset.uv_slope_maxrgb_cb;
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("cr_method_1") = m_UvReg.uvoffset.uv_off_cr[0];
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("cr_method_2") = m_UvReg.uvoffset.uv_off_cr[1];
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("slope_maxrgb_cr") = m_UvReg.uvoffset.uv_slope_maxrgb_cr;
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("sat_low_low2") = m_UvReg.uvoffset.uv_off_sat_low_low2;
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("sat_low_low") = m_UvReg.uvoffset.uv_off_sat_low_low;
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("sat_low") = m_UvReg.uvoffset.uv_off_sat_low;
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("sat_high") = m_UvReg.uvoffset.uv_off_sat_high;
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("sat_offset_cb") = m_UvReg.uvoffset.uv_sat_offset_cb;
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("offset_cb") = m_UvReg.uvoffset.uv_offset_cb;
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("slope_sat_cb2") = m_UvReg.uvoffset.uv_slope_sat_cb2;
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("slope_sat_cb") = m_UvReg.uvoffset.uv_slope_sat_cb;
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("sat_offset_cr") = m_UvReg.uvoffset.uv_sat_offset_cr;
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("offset_cr") = m_UvReg.uvoffset.uv_offset_cr;
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("slope_sat_cr2") = m_UvReg.uvoffset.uv_slope_sat_cr2;
// 
// 		paramnode = uv_offset.append_child("param");
// 		paramnode.append_attribute("slope_sat_cr") = m_UvReg.uvoffset.uv_slope_sat_cr;
	}
	
	if(m_bDCC)
	{
		//DCC
		xml_node dcc_config_node= root.append_child("dcc_config");

		xml_node general_config_node= dcc_config_node.append_child("general_config");

		xml_node dcc_en= general_config_node.append_child("param");
		dcc_en.append_attribute("dcc_en") = m_DccReg.dcc_general_cfg.dcc_en;

		xml_node var_cond_en= general_config_node.append_child("param");
		var_cond_en.append_attribute("var_cond_en") = m_DccReg.dcc_general_cfg.var_cond_en;

		xml_node ratio_0= general_config_node.append_child("param");
		ratio_0.append_attribute("ratio_0") = m_DccReg.dcc_general_cfg.ratio_0;

		xml_node ratio_1= general_config_node.append_child("param");
		ratio_1.append_attribute("ratio_1") = m_DccReg.dcc_general_cfg.ratio_1;

		xml_node ratio_2= general_config_node.append_child("param");
		ratio_2.append_attribute("ratio_2") = m_DccReg.dcc_general_cfg.ratio_2;

		xml_node ratio_3= general_config_node.append_child("param");
		ratio_3.append_attribute("ratio_3") = m_DccReg.dcc_general_cfg.ratio_3;

		xml_node ratio_4= general_config_node.append_child("param");
		ratio_4.append_attribute("ratio_4") = m_DccReg.dcc_general_cfg.ratio_4;

		xml_node ratio_5= general_config_node.append_child("param");
		ratio_5.append_attribute("ratio_5") = m_DccReg.dcc_general_cfg.ratio_5;

		xml_node factor_0= general_config_node.append_child("param");
		factor_0.append_attribute("factor_0") = m_DccReg.dcc_general_cfg.factor_0;

		xml_node factor_1= general_config_node.append_child("param");
		factor_1.append_attribute("factor_1") = m_DccReg.dcc_general_cfg.factor_1;

		xml_node factor_2= general_config_node.append_child("param");
		factor_2.append_attribute("factor_2") = m_DccReg.dcc_general_cfg.factor_2;

		xml_node factor_3= general_config_node.append_child("param");
		factor_3.append_attribute("factor_3") = m_DccReg.dcc_general_cfg.factor_3;

		xml_node factor_4= general_config_node.append_child("param");
		factor_4.append_attribute("factor_4") = m_DccReg.dcc_general_cfg.factor_4;

		xml_node alpha= general_config_node.append_child("param");
		alpha.append_attribute("alpha") = m_DccReg.dcc_general_cfg.alpha;

		xml_node contrast_lv= general_config_node.append_child("param");
		contrast_lv.append_attribute("contrast_lv") = m_DccReg.dcc_general_cfg.contrast_lv;

		xml_node chroma_lv= general_config_node.append_child("param");
		chroma_lv.append_attribute("chroma_lv") = m_DccReg.dcc_general_cfg.chroma_lv;

		xml_node static_alpha_0= general_config_node.append_child("param");
		static_alpha_0.append_attribute("static_alpha_0") = m_DccReg.dcc_general_cfg.static_alpha_0;

		xml_node static_alpha_1= general_config_node.append_child("param");
		static_alpha_1.append_attribute("static_alpha_1") = m_DccReg.dcc_general_cfg.static_alpha_1;

		xml_node static_alpha_2= general_config_node.append_child("param");
		static_alpha_2.append_attribute("static_alpha_2") = m_DccReg.dcc_general_cfg.static_alpha_2;

		xml_node static_alpha_3= general_config_node.append_child("param");
		static_alpha_3.append_attribute("static_alpha_3") = m_DccReg.dcc_general_cfg.static_alpha_3;


		for (int sceneidx = 0; sceneidx < 36; sceneidx++)
		{
			xml_node scene_node= dcc_config_node.append_child("scene");
			scene_node.append_attribute("index") = sceneidx;

			for (int typeidx = 0; typeidx < 2; typeidx++)
			{
				xml_node channel_node= scene_node.append_child("channel");

				channel_node.append_attribute("type") = (typeidx == 0) ? "luma":"chroma";

				xml_node slope_0= channel_node.append_child("param");
				slope_0.append_attribute("slope_0") = (typeidx == 0) ? m_DccReg.dcc_slope[sceneidx][0][0] : m_DccReg.dcc_slope[sceneidx][1][0];

				xml_node slope_1= channel_node.append_child("param");
				slope_1.append_attribute("slope_1") = (typeidx == 0) ? m_DccReg.dcc_slope[sceneidx][0][1] : m_DccReg.dcc_slope[sceneidx][1][1];

				xml_node slope_2= channel_node.append_child("param");
				slope_2.append_attribute("slope_2") = (typeidx == 0) ? m_DccReg.dcc_slope[sceneidx][0][2] : m_DccReg.dcc_slope[sceneidx][1][2];

				xml_node slope_3= channel_node.append_child("param");
				slope_3.append_attribute("slope_3") = (typeidx == 0) ? m_DccReg.dcc_slope[sceneidx][0][3] : m_DccReg.dcc_slope[sceneidx][1][3];

				xml_node slope_4= channel_node.append_child("param");
				slope_4.append_attribute("slope_4") = (typeidx == 0) ? m_DccReg.dcc_slope[sceneidx][0][4] : m_DccReg.dcc_slope[sceneidx][1][4];

				xml_node slope_5= channel_node.append_child("param");
				slope_5.append_attribute("slope_5") = (typeidx == 0) ? m_DccReg.dcc_slope[sceneidx][0][5] : m_DccReg.dcc_slope[sceneidx][1][5];;

				xml_node slope_6= channel_node.append_child("param");
				slope_6.append_attribute("slope_6") = (typeidx == 0) ? m_DccReg.dcc_slope[sceneidx][0][6] : m_DccReg.dcc_slope[sceneidx][1][6];

				xml_node slope_7= channel_node.append_child("param");
				slope_7.append_attribute("slope_7") = (typeidx == 0) ? m_DccReg.dcc_slope[sceneidx][0][7] : m_DccReg.dcc_slope[sceneidx][1][7];

				xml_node slope_8= channel_node.append_child("param");
				slope_8.append_attribute("slope_8") = (typeidx == 0) ? m_DccReg.dcc_slope[sceneidx][0][8] : m_DccReg.dcc_slope[sceneidx][1][8];

				xml_node slope_9= channel_node.append_child("param");
				slope_9.append_attribute("slope_9") = (typeidx == 0) ? m_DccReg.dcc_slope[sceneidx][0][9] : m_DccReg.dcc_slope[sceneidx][1][9];

				xml_node slope_10= channel_node.append_child("param");
				slope_10.append_attribute("slope_10") = (typeidx == 0) ? m_DccReg.dcc_slope[sceneidx][0][10] : m_DccReg.dcc_slope[sceneidx][1][10];

				xml_node slope_11= channel_node.append_child("param");
				slope_11.append_attribute("slope_11") = (typeidx == 0) ? m_DccReg.dcc_slope[sceneidx][0][11] : m_DccReg.dcc_slope[sceneidx][1][11];

				xml_node slope_12= channel_node.append_child("param");
				slope_12.append_attribute("slope_12") = (typeidx == 0) ? m_DccReg.dcc_slope[sceneidx][0][12] : m_DccReg.dcc_slope[sceneidx][1][12];

				xml_node slope_13= channel_node.append_child("param");
				slope_13.append_attribute("slope_13") = (typeidx == 0) ? m_DccReg.dcc_slope[sceneidx][0][13] : m_DccReg.dcc_slope[sceneidx][1][13];

				xml_node slope_14= channel_node.append_child("param");
				slope_14.append_attribute("slope_14") = (typeidx == 0) ? m_DccReg.dcc_slope[sceneidx][0][14] : m_DccReg.dcc_slope[sceneidx][1][14];

				xml_node slope_15= channel_node.append_child("param");
				slope_15.append_attribute("slope_15") = (typeidx == 0) ? m_DccReg.dcc_slope[sceneidx][0][15] : m_DccReg.dcc_slope[sceneidx][1][15];
			}
		}
	}

	if(m_bLocalDimming)
	{
		//local_dimming_param
		xml_node local_dimming = root.child("local_dimming_param");
		
		xml_node paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("bl_zone_hor_num") = m_LocalDimmingReg.bl_zone_hor_num;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("bl_zone_ver_num") = m_LocalDimmingReg.bl_zone_ver_num;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("large_psf_hor_num") = m_LocalDimmingReg.large_psf_hor_num;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("large_psf_ver_num") = m_LocalDimmingReg.large_psf_ver_num;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("local_hist_hor_num") = m_LocalDimmingReg.local_hist_hor_num;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("local_hist_ver_num") = m_LocalDimmingReg.local_hist_ver_num;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("hist_zone_width") = m_LocalDimmingReg.hist_zone_width;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("hist_zone_height") = m_LocalDimmingReg.hist_zone_height;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("offset_x") = m_LocalDimmingReg.offset_x;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("offset_y") = m_LocalDimmingReg.offset_y;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("img_width") = m_LocalDimmingReg.img_width;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("img_height") = m_LocalDimmingReg.img_height;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("hist_bin") = m_LocalDimmingReg.hist_bin;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("cdf_threshold0") = m_LocalDimmingReg.cdf_threshold0;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("cdf_threshold1") = m_LocalDimmingReg.cdf_threshold1;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("cdf_threshold2") = m_LocalDimmingReg.cdf_threshold2;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("cdf_threshold3") = m_LocalDimmingReg.cdf_threshold3;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("integration_factor") = m_LocalDimmingReg.integration_factor;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("hist_filter_en") = m_LocalDimmingReg.hist_filter_en;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("hist_filter_number") = m_LocalDimmingReg.hist_filter_number;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("threshold_clip_rate") = m_LocalDimmingReg.threshold_clip_rate;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("light_level_bit") = m_LocalDimmingReg.light_level_bit;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("bl_dwnsc_mode") = m_LocalDimmingReg.bl_dwnsc_mode;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("slope_limit_en") = m_LocalDimmingReg.slope_limit_en;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("lvl_adj_en") = m_LocalDimmingReg.lvl_adj_en;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("day_night_threshold") = m_LocalDimmingReg.day_night_threshold;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("slope_speed") = m_LocalDimmingReg.slope_speed;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("slope_strength") = m_LocalDimmingReg.slope_strength;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("conv_stage2_number") = m_LocalDimmingReg.conv_stage2_number;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("level_adj_stage1_number") = m_LocalDimmingReg.level_adj_stage1_number;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("lvl_adj_min_light") = m_LocalDimmingReg.lvl_adj_min_light;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("lvl_adj_max_light_en") = m_LocalDimmingReg.lvl_adj_max_light_en;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("lvl_adj_max_light") = m_LocalDimmingReg.lvl_adj_max_light;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("gain_correct_en") = m_LocalDimmingReg.gain_correct_en;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("gain_correct") = m_LocalDimmingReg.gain_correct;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("gain_adj") = m_LocalDimmingReg.gain_adj;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("dithering_en") = m_LocalDimmingReg.dithering_en;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("CPR_en") = m_LocalDimmingReg.CPR_en;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("lpsf_compression_en") = m_LocalDimmingReg.lpsf_compression_en;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("spsf_compression_en") = m_LocalDimmingReg.spsf_compression_en;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("DDR_bypass_mode") = m_LocalDimmingReg.DDR_bypass_mode;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("g2l_en") = m_LocalDimmingReg.g2l_en;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("pxl_ver_step") = m_LocalDimmingReg.pxl_ver_step;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("pxl_hor_step") = m_LocalDimmingReg.pxl_hor_step;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("pixel_comp_en") = m_LocalDimmingReg.pixel_comp_en;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("large_convolution_option") = m_LocalDimmingReg.large_convolution_option;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("cdf_threshold_max") = m_LocalDimmingReg.cdf_threshold_max;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("convert_en") = m_LocalDimmingReg.convert_en;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("cpr_frame_buffer_format") = m_LocalDimmingReg.cpr_frame_buffer_format;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("csc_coef_00") = m_LocalDimmingReg.Csc_coef[0][0];
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("csc_coef_01") = m_LocalDimmingReg.Csc_coef[0][1];
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("csc_coef_02") = m_LocalDimmingReg.Csc_coef[0][2];
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("csc_coef_const0") = m_LocalDimmingReg.Csc_coef_const[0];
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("csc_coef_10") = m_LocalDimmingReg.Csc_coef[1][0];
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("csc_coef_11") = m_LocalDimmingReg.Csc_coef[1][1];
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("csc_coef_12") = m_LocalDimmingReg.Csc_coef[1][2];
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("csc_coef_const1") = m_LocalDimmingReg.Csc_coef_const[1];
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("csc_coef_20") = m_LocalDimmingReg.Csc_coef[2][0];
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("csc_coef_21") = m_LocalDimmingReg.Csc_coef[2][1];
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("csc_coef_22") = m_LocalDimmingReg.Csc_coef[2][2];
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("csc_coef_const2") = m_LocalDimmingReg.Csc_coef_const[2];
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("lvl_adj_lpf_mode") = m_LocalDimmingReg.lvl_adj_lpf_mode;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("lvl_adj_stg2_sel") = m_LocalDimmingReg.lvl_adj_stg2_sel;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("stage3_en") = m_LocalDimmingReg.stage3_en;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("ddr_delay_frame_select") = m_LocalDimmingReg.ddr_delay_frame_select;
		paramnode = local_dimming.append_child("param");
		paramnode.append_attribute("bl_default_val") = m_LocalDimmingReg.bl_default_val;
	}

	if(m_bColorMatrix)
	{
		xml_node colormatrix = root.child("colormatrix");
		xml_node paramnode = colormatrix.append_child("param");
		paramnode.append_attribute("a11") = m_CmReg.a11;

		paramnode = colormatrix.append_child("param");
		paramnode.append_attribute("a12") = m_CmReg.a12;

		paramnode = colormatrix.append_child("param");
		paramnode.append_attribute("a13") = m_CmReg.a13;

		paramnode = colormatrix.append_child("param");
		paramnode.append_attribute("a21") = m_CmReg.a21;

		paramnode = colormatrix.append_child("param");
		paramnode.append_attribute("a22") = m_CmReg.a22;

		paramnode = colormatrix.append_child("param");
		paramnode.append_attribute("a23") = m_CmReg.a23;

		paramnode = colormatrix.append_child("param");
		paramnode.append_attribute("a31") = m_CmReg.a31;

		paramnode = colormatrix.append_child("param");
		paramnode.append_attribute("a32") = m_CmReg.a32;

		paramnode = colormatrix.append_child("param");
		paramnode.append_attribute("a33") = m_CmReg.a33;

		paramnode = colormatrix.append_child("param");
		paramnode.append_attribute("c1") = m_CmReg.c1;

		paramnode = colormatrix.append_child("param");
		paramnode.append_attribute("c2") =  m_CmReg.c2;

		paramnode = colormatrix.append_child("param");
		paramnode.append_attribute("c3") =  m_CmReg.c3;
	}
}


