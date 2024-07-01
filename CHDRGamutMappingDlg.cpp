// CHDRGamutMappingDlg.cpp: 实现文件
//

#include "Stdafx.h"
#include "ColorAdjustTool.h"
#include "afxdialogex.h"
#include "CHDRGamutMappingDlg.h"
#include <sstream>
#include <limits>
#include <string>
#include "CHDRCurveLine.h"
#include "CHDRDeCurveDlg.h"


#define WM_ON_MEASURE_CORRECTION_MSG WM_USER+1001
//#pragma comment(lib, "gamut_mapping_dll.lib")
// CHDRGamutMappingDlg 对话框
extern CFrmConnect* g_CFrmConnect;
IMPLEMENT_DYNAMIC(CHDRGamutMappingDlg, CDialog)

CHDRGamutMappingDlg::CHDRGamutMappingDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_GAMUT_MAPPING, pParent)
{
	m_pConfig = (CONFIG_DATA_T*)malloc(sizeof(CONFIG_DATA_T));
	m_pGamut_conv_para = (GAMUT_CONV_PARA*)malloc(sizeof(GAMUT_CONV_PARA));
	memset(m_pConfig, 0, sizeof(CONFIG_DATA_T));
	memset(m_pGamut_conv_para, 0, sizeof(GAMUT_CONV_PARA));
	char szPath[MAX_PATH] = { 0 };
#ifdef _DEBUG
	GetExeFilePath(szPath, "gamut_mapping_dll.dll", MAX_PATH);
#else
	GetExeFilePath(szPath, "gamut_mapping_dll.dll", MAX_PATH);
#endif
	pGammautLib = LoadLibrary(szPath);
	if (NULL == pGammautLib)
	{
		CString strErr;
		strErr.Format(_T("Cannot load gamut_mapping_dll DLL (%s),ErrorCode=0x%X."), szPath, GetLastError());
	}
	pGenGmautMatrix = (pGenerateGamutMatrix)GetProcAddress(pGammautLib, "gamut_matrix_generate");
	if (!pGenGmautMatrix)
	{
		CString strErr;

		strErr.Format(_T("Cannot load gamut_matrix_generate function (%s),ErrorCode=0x%X."), szPath, GetLastError());
	}
	pGenDeGamLut = (pGenerateDeGamLut)GetProcAddress(pGammautLib, "degamma_lut_generate");
	if (!pGenDeGamLut)
	{
		CString strErr;

		strErr.Format(_T("Cannot load degamma_lut_generate function (%s),ErrorCode=0x%X."), szPath, GetLastError());
	}
	pGenReGamLut = (pGenerateReGamLut)GetProcAddress(pGammautLib, "regamma_lut_generate");
	if (!pGenReGamLut)
	{
		CString strErr;

		strErr.Format(_T("Cannot load regamma_lut_generate function (%s),ErrorCode=0x%X."), szPath, GetLastError());
	}
}

CHDRGamutMappingDlg::~CHDRGamutMappingDlg()
{
	if (pGammautLib) {
		FreeLibrary(pGammautLib);
	}
	free(m_pConfig);
	free(m_pGamut_conv_para);
}

void CHDRGamutMappingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_REG_LUT_DATA, m_listRegammaLutData);
	DDX_Control(pDX, IDC_LIST_DEG_LUT_DATA, m_listDegammaLut);
}


BEGIN_MESSAGE_MAP(CHDRGamutMappingDlg, CDialog)
	//	ON_BN_CLICKED(IDC_BUTTON2, &CHDRGamutMappingDlg::OnBnClickedButton2)
	ON_BN_CLICKED(IDC_BUTTON_GMMAPING_EXPORT, &CHDRGamutMappingDlg::OnBnClickedButtonGmmapingExport)
	ON_BN_CLICKED(IDC_BUTTON_GMMAP_CM_TEST_PARTTERN, &CHDRGamutMappingDlg::OnBnClickedButtonGmmapCmTestParttern)
	ON_BN_CLICKED(IDC_CHECK_GMMAP_BT2020, &CHDRGamutMappingDlg::OnBnClickedCheckGmmapBt2020)
	ON_BN_CLICKED(IDC_CHECK_GMMAP_REC709, &CHDRGamutMappingDlg::OnBnClickedCheckGmmapRec709)
	ON_BN_CLICKED(IDC_BUTTON_GMMAP_GET_VALUE, &CHDRGamutMappingDlg::OnBnClickedButtonGmmapGetValue)
	ON_BN_CLICKED(IDC_BUTTON_GMMAP_SET_VALUE, &CHDRGamutMappingDlg::OnBnClickedButtonGmmapSetValue)
	ON_CBN_SELCHANGE(IDC_COMBO_GMMAP_RE_TYPE, &CHDRGamutMappingDlg::OnCbnSelchangeComboGmmapReType)
	ON_CBN_SELCHANGE(IDC_COMBO_GMMAP_DE_TYPE, &CHDRGamutMappingDlg::OnCbnSelchangeComboGmmapDeType)
	ON_BN_CLICKED(IDC_BUTTON_CURVE_LINE_DE, &CHDRGamutMappingDlg::OnBnClickedButtonCurveLineDe)
	ON_BN_CLICKED(IDC_BUTTON_CURVE_LINE_RE, &CHDRGamutMappingDlg::OnBnClickedButtonCurveLineRe)

	ON_BN_CLICKED(IDC_BUTTON_GAMMAP_CALC_MATRIX, &CHDRGamutMappingDlg::OnBnClickedButtonGammapCalcMatrix)
END_MESSAGE_MAP()


// CHDRGamutMappingDlg 消息处理程序


//void CHDRGamutMappingDlg::OnBnClickedButton2()
//{
	// TODO: 在此添加控件通知处理程序代码
//}


void CHDRGamutMappingDlg::OnBnClickedButtonGmmapingExport()
{
	CFileDialog dlg(FALSE, _T("txt"), _T("config.txt"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("Config Data(*.txt)|*.txt|All Files (*.*)|*.*||"), this);
	if (IDOK != dlg.DoModal())
	{
		AfxMessageBox(_T("Load Config Param Fail!"));
		return;
	}
	GetUIData();
	saveConfig(dlg.GetPathName());
}

double CHDRGamutMappingDlg::GetItemDoubleFromID(int id) {
	CString tempStr;
	GetDlgItemText(id, tempStr);
	double value2;
	std::stringstream ss(tempStr.GetBuffer(tempStr.GetLength()));
	ss.precision(8);
	ss >> value2;
	return value2;


}
void CHDRGamutMappingDlg::OnBnClickedButtonGmmapCmTestParttern()
{
	//this->PostMessageA(WM_ON_MEASURE_CORRECTION_MSG);
	HWND hWnd = ::FindWindow("CGammaSetupDlg", NULL);
	::SendMessage(hWnd, WM_ON_MEASURE_CORRECTION_MSG, 0, 0);
}


BOOL CHDRGamutMappingDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	((CButton*)GetDlgItem(IDC_CHECK_GMMAP_GAMMAUT_MAPPING))->SetCheck(TRUE);
	((CButton*)GetDlgItem(IDC_CHECK_GMMAP_DEGAMMA))->SetCheck(TRUE);
	((CButton*)GetDlgItem(IDC_CHECK_GMMAP_REGAMMA))->SetCheck(TRUE);
	//degamma_type（0：PQ  1：HLG  2:709   3:2020   4:sRGB  5:gamma2.2)
	//Regamma_type (0：PQ  1：HLG  2:709   3:2020   4:sRGB    5:gamma 2.2)
	((CComboBox*)GetDlgItem(IDC_COMBO_GMMAP_DE_TYPE))->AddString(_T("PQ"));
	((CComboBox*)GetDlgItem(IDC_COMBO_GMMAP_DE_TYPE))->AddString(_T("HLG"));
	((CComboBox*)GetDlgItem(IDC_COMBO_GMMAP_DE_TYPE))->AddString(_T("709"));
	((CComboBox*)GetDlgItem(IDC_COMBO_GMMAP_DE_TYPE))->AddString(_T("2020"));
	((CComboBox*)GetDlgItem(IDC_COMBO_GMMAP_DE_TYPE))->AddString(_T("sRGB"));
	((CComboBox*)GetDlgItem(IDC_COMBO_GMMAP_DE_TYPE))->AddString(_T("Gamma2.2"));
	((CComboBox*)GetDlgItem(IDC_COMBO_GMMAP_DE_TYPE))->SetCurSel(5);

	((CComboBox*)GetDlgItem(IDC_COMBO_GMMAP_RE_TYPE))->AddString(_T("PQ"));
	((CComboBox*)GetDlgItem(IDC_COMBO_GMMAP_RE_TYPE))->AddString(_T("HLG"));
	((CComboBox*)GetDlgItem(IDC_COMBO_GMMAP_RE_TYPE))->AddString(_T("709"));
	((CComboBox*)GetDlgItem(IDC_COMBO_GMMAP_RE_TYPE))->AddString(_T("2020"));
	((CComboBox*)GetDlgItem(IDC_COMBO_GMMAP_RE_TYPE))->AddString(_T("sRGB"));
	((CComboBox*)GetDlgItem(IDC_COMBO_GMMAP_RE_TYPE))->AddString(_T("Gamma2.2"));
	((CComboBox*)GetDlgItem(IDC_COMBO_GMMAP_RE_TYPE))->SetCurSel(5);
	char g_szConfigPath[MAX_PATH];
	GetExeFilePath(g_szConfigPath, "", MAX_PATH);
	_tcscat(g_szConfigPath, _T("\\template\\config.txt"));
	if (loadConfig(g_szConfigPath))
	{
		//GetUIData();
		pGenDeGamLut(m_pConfig, m_pGamut_conv_para);
		pGenReGamLut(m_pConfig, m_pGamut_conv_para);
		pGenGmautMatrix(m_pConfig, m_pGamut_conv_para);
		UpdateUI();
	}
	else
	{
		MessageBox("Load config file failed");
	}
	return TRUE;  // return TRUE unless you set the focus to a control

}
void CHDRGamutMappingDlg::UpdateUI()
{
	((CButton*)GetDlgItem(IDC_CHECK_GMMAP_GAMMAUT_MAPPING))->SetCheck(m_pConfig->gamut_mapping_en);
	((CButton*)GetDlgItem(IDC_CHECK_GMMAP_DEGAMMA))->SetCheck(m_pConfig->degamma_en);
	((CButton*)GetDlgItem(IDC_CHECK_GMMAP_REGAMMA))->SetCheck(m_pConfig->regamma_en);
	((CComboBox*)GetDlgItem(IDC_COMBO_GMMAP_RE_TYPE))->SetCurSel(m_pConfig->regamma_type);
	((CComboBox*)GetDlgItem(IDC_COMBO_GMMAP_DE_TYPE))->SetCurSel(m_pConfig->degamma_type);
	SetDlgItemInt(IDC_EDIT_GMMAP_STEP1, m_pConfig->regamma_step1);
	SetDlgItemInt(IDC_EDIT_GMMAP_STEP2, m_pConfig->regamma_step2);
	SetDlgItemInt(IDC_EDIT_GMMAP_STEP3, m_pConfig->regamma_step3);
	SetDlgItemInt(IDC_EDIT_GMMAP_STEP4, m_pConfig->regamma_step4);//用于计算曲线
	SetDlgItemInt(IDC_EDIT_GMMAP_L_STEP1, m_pConfig->regamma_l_step1);
	SetDlgItemInt(IDC_EDIT_GMMAP_L_STEP2, m_pConfig->regamma_l_step2);
	SetDlgItemInt(IDC_EDIT_GMMAP_L_STEP3, m_pConfig->regamma_l_step3);
	SetDlgItemInt(IDC_EDIT_GMMAP_L_STEP4, m_pConfig->regamma_l_step4);
	SetDlgItemText(IDC_EDIT_GMMAP_RED_X, Double2String(m_pConfig->gamut_coef_s[0][0]));
	SetDlgItemText(IDC_EDIT_GMMAP_RED_Y, Double2String(m_pConfig->gamut_coef_s[0][1]));
	SetDlgItemText(IDC_EDIT_GMMAP_GREEN_X, Double2String(m_pConfig->gamut_coef_s[1][0]));
	SetDlgItemText(IDC_EDIT_GMMAP_GREEN_Y, Double2String(m_pConfig->gamut_coef_s[1][1]));
	SetDlgItemText(IDC_EDIT_GMMAP_BLUE_X, Double2String(m_pConfig->gamut_coef_s[2][0]));
	SetDlgItemText(IDC_EDIT_GMMAP_BLUE_Y, Double2String(m_pConfig->gamut_coef_s[2][1]));
	SetDlgItemText(IDC_EDIT_GMMAP_WHITE_X, Double2String(m_pConfig->gamut_coef_s[3][0]));
	SetDlgItemText(IDC_EDIT_GMMAP_WHITE_Y, Double2String(m_pConfig->gamut_coef_s[3][1]));

	if (false && g_pcmMaxR != NULL && g_pcmMaxG != NULL && g_pcmMaxB != NULL && g_pcmMaxW != NULL)
	{
		SetDlgItemText(IDC_EDIT_GMMAP_PC_RED_X, Double2String(g_pcmMaxR->dx));
		SetDlgItemText(IDC_EDIT_GMMAP_PC_RED_Y, Double2String(g_pcmMaxR->dy));
		SetDlgItemText(IDC_EDIT_GMMAP_PC_GREEN_X, Double2String(g_pcmMaxG->dx));
		SetDlgItemText(IDC_EDIT_GMMAP_PC_GREEN_Y, Double2String(g_pcmMaxG->dy));
		SetDlgItemText(IDC_EDIT_GMMAP_PC_BLUE_Y, Double2String(g_pcmMaxB->dy));
		SetDlgItemText(IDC_EDIT_GMMAP_PC_BLUE_X, Double2String(g_pcmMaxB->dx));
		SetDlgItemText(IDC_EDIT_GMMAP_PC_WHITE_X, Double2String(g_pcmMaxW->dx));
		SetDlgItemText(IDC_EDIT_GMMAP_PC_WHITE_Y, Double2String(g_pcmMaxW->dy));
	}
	else
	{
		SetDlgItemText(IDC_EDIT_GMMAP_PC_RED_X, Double2String(m_pConfig->gamut_coef[0][0]));
		SetDlgItemText(IDC_EDIT_GMMAP_PC_RED_Y, Double2String(m_pConfig->gamut_coef[0][1]));
		SetDlgItemText(IDC_EDIT_GMMAP_PC_GREEN_X, Double2String(m_pConfig->gamut_coef[1][0]));
		SetDlgItemText(IDC_EDIT_GMMAP_PC_GREEN_Y, Double2String(m_pConfig->gamut_coef[1][1]));
		SetDlgItemText(IDC_EDIT_GMMAP_PC_BLUE_X, Double2String(m_pConfig->gamut_coef[2][0]));
		SetDlgItemText(IDC_EDIT_GMMAP_PC_BLUE_Y, Double2String(m_pConfig->gamut_coef[2][1]));
		SetDlgItemText(IDC_EDIT_GMMAP_PC_WHITE_X, Double2String(m_pConfig->gamut_coef[3][0]));
		SetDlgItemText(IDC_EDIT_GMMAP_PC_WHITE_Y, Double2String(m_pConfig->gamut_coef[3][1]));
	}
	CString strMatrix;
	strMatrix.Format("Matrix  =  [\n%d, %d, %d\n%d, %d, %d\n%d, %d, %d\n]", m_pGamut_conv_para->gamut_coeffs_t[0][0], m_pGamut_conv_para->gamut_coeffs_t[0][1], m_pGamut_conv_para->gamut_coeffs_t[0][2],
		m_pGamut_conv_para->gamut_coeffs_t[1][0], m_pGamut_conv_para->gamut_coeffs_t[1][1], m_pGamut_conv_para->gamut_coeffs_t[1][2],
		m_pGamut_conv_para->gamut_coeffs_t[2][0], m_pGamut_conv_para->gamut_coeffs_t[2][1], m_pGamut_conv_para->gamut_coeffs_t[2][2]);

	SetDlgItemText(IDC_STATIC_GMMAP_UT_MATRIX_VALUE, strMatrix);
	m_listDegammaLut.ResetContent();
	for (int i = 0;i < 1024;i++) {

		CString str;
		str.Format("%d", m_pGamut_conv_para->degamma_lut_t[i]);
		m_listDegammaLut.AddString(str);
	}

	m_listRegammaLutData.ResetContent();
	for (int i = 0;i < 1025;i++) {

		CString str;
		str.Format("%d", m_pGamut_conv_para->regamma_lut_t[i]);

		m_listRegammaLutData.AddString(str);
	}
}

void CHDRGamutMappingDlg::OnBnClickedCheckGmmapBt2020()
{
	if (((CButton*)GetDlgItem(IDC_CHECK_GMMAP_BT2020))->GetCheck())
	{
		((CButton*)GetDlgItem(IDC_CHECK_GMMAP_REC709))->SetCheck(FALSE);
		SetDlgItemText(IDC_EDIT_GMMAP_RED_X, Double2String(REC2020_PRI[0][0]));
		SetDlgItemText(IDC_EDIT_GMMAP_RED_Y, Double2String(REC2020_PRI[0][1]));
		SetDlgItemText(IDC_EDIT_GMMAP_GREEN_X, Double2String(REC2020_PRI[1][0]));
		SetDlgItemText(IDC_EDIT_GMMAP_GREEN_Y, Double2String(REC2020_PRI[1][1]));
		SetDlgItemText(IDC_EDIT_GMMAP_BLUE_X, Double2String(REC2020_PRI[2][0]));
		SetDlgItemText(IDC_EDIT_GMMAP_BLUE_Y, Double2String(REC2020_PRI[2][1]));
		SetDlgItemText(IDC_EDIT_GMMAP_WHITE_X, Double2String(REC2020_PRI[3][0]));
		SetDlgItemText(IDC_EDIT_GMMAP_WHITE_Y, Double2String(REC2020_PRI[3][1]));
	}
}


void CHDRGamutMappingDlg::OnBnClickedCheckGmmapRec709()
{
	if (((CButton*)GetDlgItem(IDC_CHECK_GMMAP_REC709))->GetCheck())
	{
		((CButton*)GetDlgItem(IDC_CHECK_GMMAP_BT2020))->SetCheck(FALSE);
		SetDlgItemText(IDC_EDIT_GMMAP_RED_X, Double2String(REC709_PRI[0][0]));
		SetDlgItemText(IDC_EDIT_GMMAP_RED_Y, Double2String(REC709_PRI[0][1]));
		SetDlgItemText(IDC_EDIT_GMMAP_GREEN_X, Double2String(REC709_PRI[1][0]));
		SetDlgItemText(IDC_EDIT_GMMAP_GREEN_Y, Double2String(REC709_PRI[1][1]));
		SetDlgItemText(IDC_EDIT_GMMAP_BLUE_X, Double2String(REC709_PRI[2][0]));
		SetDlgItemText(IDC_EDIT_GMMAP_BLUE_Y, Double2String(REC709_PRI[2][1]));
		SetDlgItemText(IDC_EDIT_GMMAP_WHITE_X, Double2String(REC709_PRI[3][0]));
		SetDlgItemText(IDC_EDIT_GMMAP_WHITE_Y, Double2String(REC709_PRI[3][1]));
	}

}
CString CHDRGamutMappingDlg::Double2String(double value)
{
	CString retStr;
	retStr.Format("%f", value);
	return retStr;
}

void CHDRGamutMappingDlg::OnBnClickedButtonGmmapGetValue()
{
	if (!g_CFrmConnect->m_bTvConnect) {
		AfxMessageBox("Connect TV Fail!");
		return;
	}

	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_HDR_REGAMMALUT, BSL_CMD_READ_TUNING_MODULE, &m_hdrRgReg, sizeof(HDR_REGAMMA_REG));
	if (nRet != sizeof(HDR_REGAMMA_REG))
	{
		AfxMessageBox("Read HDR ReGamma Parameter Failed!");
		return;
	}
	HDR_CONFIG_REG hdrCFGReg;
	nRet = g_CFrmConnect->m_pfReadTuningModule(E_HDR_CFG, BSL_CMD_READ_TUNING_MODULE, &hdrCFGReg, sizeof(hdrCFGReg));
	if (nRet != sizeof(hdrCFGReg))
	{
		AfxMessageBox("Read HDR Config data Failed!");
		return;
	}

	for (int i = 0;i < 1025;i++) {
		m_pGamut_conv_para->regamma_lut_t[i] = m_hdrRgReg.RegammaLut[i];
	}
	for (int i = 0;i < 3;i++) {
		for (int j = 0;j < 3;j++) {
			m_pGamut_conv_para->gamut_coeffs_t[i][j] = hdrCFGReg.Csc2[i][j];
		}
	}
	m_pConfig->regamma_step1 = m_hdrRgReg.RgParam.Lut_Step1;
	m_pConfig->regamma_step2 = m_hdrRgReg.RgParam.Lut_Step2;
	m_pConfig->regamma_step3 = m_hdrRgReg.RgParam.Lut_Step3;
	m_pConfig->regamma_step4 = m_hdrRgReg.RgParam.Lut_Step4;
	m_pConfig->regamma_l_step1 = m_hdrRgReg.RgParam.Step1;
	m_pConfig->regamma_l_step2 = m_hdrRgReg.RgParam.Step2;
	m_pConfig->regamma_l_step3 = m_hdrRgReg.RgParam.Step3;
	m_pConfig->regamma_l_step4 = m_hdrRgReg.RgParam.Step4;
	m_pConfig->gamut_mapping_en = hdrCFGReg.Gamut_map_en;

	UpdateUI();
	BOOL m_bDegamma_Bypass = ((g_CFrmConnect->ReadRegByAddr(reg_hdr_rd10)) & 0x00000020) >> 9;
	nRet = g_CFrmConnect->m_pfReadTuningModule(E_HDR_DEGAMMALUT, BSL_CMD_READ_TUNING_MODULE, m_pGamut_conv_para->degamma_lut_t, sizeof(m_pGamut_conv_para->degamma_lut_t));
	if (nRet != sizeof(m_pGamut_conv_para->degamma_lut_t))
	{
		AfxMessageBox("Read HDR DegammaLut Data Failed!");
		return;
	}

	UpdateUI();

}

void CHDRGamutMappingDlg::GetUIData()
{
	m_pConfig->gamut_mapping_en = ((CButton*)GetDlgItem(IDC_CHECK_GMMAP_GAMMAUT_MAPPING))->GetCheck();
	m_pConfig->degamma_en = ((CButton*)GetDlgItem(IDC_CHECK_GMMAP_DEGAMMA))->GetCheck();
	m_pConfig->regamma_en = ((CButton*)GetDlgItem(IDC_CHECK_GMMAP_REGAMMA))->GetCheck();
	m_pConfig->degamma_type = ((CComboBox*)GetDlgItem(IDC_COMBO_GMMAP_DE_TYPE))->GetCurSel();
	m_pConfig->regamma_type = ((CComboBox*)GetDlgItem(IDC_COMBO_GMMAP_RE_TYPE))->GetCurSel();
	m_pConfig->regamma_step1 = GetDlgItemInt(IDC_EDIT_GMMAP_STEP1);
	m_pConfig->regamma_step2 = GetDlgItemInt(IDC_EDIT_GMMAP_STEP2);
	m_pConfig->regamma_step3 = GetDlgItemInt(IDC_EDIT_GMMAP_STEP3);
	m_pConfig->regamma_step4 = GetDlgItemInt(IDC_EDIT_GMMAP_STEP4);
	m_pConfig->regamma_l_step1 = GetDlgItemInt(IDC_EDIT_GMMAP_L_STEP1);
	m_pConfig->regamma_l_step2 = GetDlgItemInt(IDC_EDIT_GMMAP_L_STEP2);
	m_pConfig->regamma_l_step3 = GetDlgItemInt(IDC_EDIT_GMMAP_L_STEP3);
	m_pConfig->regamma_l_step4 = GetDlgItemInt(IDC_EDIT_GMMAP_L_STEP4);
	((CButton*)GetDlgItem(IDC_CHECK_GMMAP_BT2020))->GetCheck();
	((CButton*)GetDlgItem(IDC_CHECK_GMMAP_REC709))->GetCheck();


	m_pConfig->gamut_coef_s[0][0] = GetItemDoubleFromID(IDC_EDIT_GMMAP_RED_X);
	m_pConfig->gamut_coef_s[0][1] = GetItemDoubleFromID(IDC_EDIT_GMMAP_RED_Y);
	m_pConfig->gamut_coef_s[1][0] = GetItemDoubleFromID(IDC_EDIT_GMMAP_GREEN_X);
	m_pConfig->gamut_coef_s[1][1] = GetItemDoubleFromID(IDC_EDIT_GMMAP_GREEN_Y);
	m_pConfig->gamut_coef_s[2][0] = GetItemDoubleFromID(IDC_EDIT_GMMAP_BLUE_X);
	m_pConfig->gamut_coef_s[2][1] = GetItemDoubleFromID(IDC_EDIT_GMMAP_BLUE_Y);
	m_pConfig->gamut_coef_s[3][0] = GetItemDoubleFromID(IDC_EDIT_GMMAP_WHITE_X);
	m_pConfig->gamut_coef_s[3][1] = GetItemDoubleFromID(IDC_EDIT_GMMAP_WHITE_Y);
	m_pConfig->gamut_coef[0][0] = GetItemDoubleFromID(IDC_EDIT_GMMAP_PC_RED_X);
	m_pConfig->gamut_coef[0][1] = GetItemDoubleFromID(IDC_EDIT_GMMAP_PC_RED_Y);
	m_pConfig->gamut_coef[1][0] = GetItemDoubleFromID(IDC_EDIT_GMMAP_PC_GREEN_X);
	m_pConfig->gamut_coef[1][1] = GetItemDoubleFromID(IDC_EDIT_GMMAP_PC_GREEN_Y);
	m_pConfig->gamut_coef[2][0] = GetItemDoubleFromID(IDC_EDIT_GMMAP_PC_BLUE_X);
	m_pConfig->gamut_coef[2][1] = GetItemDoubleFromID(IDC_EDIT_GMMAP_PC_BLUE_Y);
	m_pConfig->gamut_coef[3][0] = GetItemDoubleFromID(IDC_EDIT_GMMAP_PC_WHITE_X);
	m_pConfig->gamut_coef[3][1] = GetItemDoubleFromID(IDC_EDIT_GMMAP_PC_WHITE_Y);
}
void CHDRGamutMappingDlg::OnBnClickedButtonGmmapSetValue()
{
	GetUIData();
	if (!g_CFrmConnect->m_bTvConnect) {
		AfxMessageBox("Connect TV Failed!");
		return;
	}
	HDR_CONFIG_REG hdrCFGReg;
	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_HDR_CFG, BSL_CMD_READ_TUNING_MODULE, &hdrCFGReg, sizeof(hdrCFGReg));
	if (nRet != sizeof(hdrCFGReg))
	{
		AfxMessageBox("Read HDR Config data Failed!");
		return;
	}

	//pGenDeGamLut(m_pConfig, m_pGamut_conv_para);
	//pGenReGamLut(m_pConfig, m_pGamut_conv_para);
	//pGenGmautMatrix(m_pConfig, m_pGamut_conv_para);
	m_hdrRgReg.RgParam.Lut_Step1 = m_pConfig->regamma_step1;
	m_hdrRgReg.RgParam.Lut_Step2 = m_pConfig->regamma_step2;
	m_hdrRgReg.RgParam.Lut_Step3 = m_pConfig->regamma_step3;
	m_hdrRgReg.RgParam.Lut_Step4 = m_pConfig->regamma_step4;
	m_hdrRgReg.RgParam.Step1 = m_pConfig->regamma_l_step1;
	m_hdrRgReg.RgParam.Step2 = m_pConfig->regamma_l_step2;
	m_hdrRgReg.RgParam.Step3 = m_pConfig->regamma_l_step3;
	m_hdrRgReg.RgParam.Step4 = m_pConfig->regamma_l_step4;
	m_hdrRgReg.RgParam.Hdr_Reg_Type = m_pConfig->hdr_type;
	for(int i=0;i<3;i++) {
		for (int j = 0;j < 3;j++) {
			hdrCFGReg.Csc2[i][j] = m_pGamut_conv_para->gamut_coeffs_t[i][j];
		}
	}
	hdrCFGReg.Gamut_map_en = m_pConfig->gamut_mapping_en;
	nRet = g_CFrmConnect->m_pfWriteTuningModule(E_HDR_CFG, BSL_CMD_WRITE_TUNING_MODULE, &hdrCFGReg, sizeof(hdrCFGReg));
	if (m_pConfig->regamma_en) {
		for (int i = 0;i < 1025;i++) {
			m_hdrRgReg.RegammaLut[i] = m_pGamut_conv_para->regamma_lut_t[i];
		}
		//memcpy(m_hdrRgReg.RegammaLut, m_pGamut_conv_para->regamma_lut_t, sizeof(UINT16) * HDR_REGAMMA_LEVEL);
		BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_HDR_REGAMMALUT, BSL_CMD_WRITE_TUNING_MODULE, &m_hdrRgReg, sizeof(HDR_REGAMMA_REG));
		if (!bRet)
		{
			AfxMessageBox("Write HDR ReGamma Parameter Failed!");
			return;
		}
		AfxMessageBox("Write HDR ReGamma Parameter Successed!");
	}
	if (m_pConfig->degamma_en) {
		//BOOL m_bDegamma_Bypass = 1;
		//g_CFrmConnect->WriteRegByAddr(reg_hdr_rd10, (g_CFrmConnect->ReadRegByAddr(reg_hdr_rd10) & 0xffffffdf) + (m_bDegamma_Bypass << 9));
		BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_HDR_DEGAMMALUT, BSL_CMD_WRITE_TUNING_MODULE, &m_pGamut_conv_para->degamma_lut_t, sizeof(m_pGamut_conv_para->degamma_lut_t));
		if (!bRet)
		{
			AfxMessageBox("Write HDR DegammaLut Data Failed!");
			return;
		}
		AfxMessageBox("Write HDR DEGamma Data Successed!");
	}
}
void CHDRGamutMappingDlg::saveConfig(CString strFilePath)
{
	FILE* fpt;

	fpt = fopen(strFilePath.GetBuffer(0), "w+");
	if (NULL == fpt) {
		printf("Cannot open %s\n", strFilePath);
		return;
	}
	fprintf(fpt, "%d \n", m_pConfig->hdr_type);
	fprintf(fpt, "%d \n", m_pConfig->degamma_type);
	fprintf(fpt, "%d \n", m_pConfig->regamma_type);
	fprintf(fpt, "%d \n", m_pConfig->gamut_mapping_en);
	fprintf(fpt, "%d \n", m_pConfig->regamma_en);
	fprintf(fpt, "%d \n", m_pConfig->degamma_en);
	fprintf(fpt, "%f \n", m_pConfig->gamut_coef[0][0]);
	fprintf(fpt, "%f \n", m_pConfig->gamut_coef[0][1]);
	fprintf(fpt, "%f \n", m_pConfig->gamut_coef[1][0]);
	fprintf(fpt, "%f \n", m_pConfig->gamut_coef[1][1]);
	fprintf(fpt, "%f \n", m_pConfig->gamut_coef[2][0]);
	fprintf(fpt, "%f \n", m_pConfig->gamut_coef[2][1]);
	fprintf(fpt, "%f \n", m_pConfig->gamut_coef[3][0]);
	fprintf(fpt, "%f \n", m_pConfig->gamut_coef[3][1]);
	fprintf(fpt, "%f \n", m_pConfig->gamut_coef_s[0][0]);
	fprintf(fpt, "%f \n", m_pConfig->gamut_coef_s[0][1]);
	fprintf(fpt, "%f \n", m_pConfig->gamut_coef_s[1][0]);
	fprintf(fpt, "%f \n", m_pConfig->gamut_coef_s[1][1]);
	fprintf(fpt, "%f \n", m_pConfig->gamut_coef_s[2][0]);
	fprintf(fpt, "%f \n", m_pConfig->gamut_coef_s[2][1]);
	fprintf(fpt, "%f \n", m_pConfig->gamut_coef_s[3][0]);
	fprintf(fpt, "%f \n", m_pConfig->gamut_coef_s[3][1]);
	fprintf(fpt, "%d \n", m_pConfig->regamma_step1);
	fprintf(fpt, "%d \n", m_pConfig->regamma_step2);
	fprintf(fpt, "%d \n", m_pConfig->regamma_step3);
	fprintf(fpt, "%d \n", m_pConfig->regamma_step4);
	fprintf(fpt, "Matrix: \n");
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			fprintf(fpt, "%d \n", m_pGamut_conv_para->gamut_coeffs_t[i][j]);
		}

	}
	fprintf(fpt, "regamma lut: \n");
	for (int i = 0; i < 1025; i++)
	{
		fprintf(fpt, "%x \n", m_pGamut_conv_para->regamma_lut_t[i]);
	}
	fprintf(fpt, "degamma lut: \n");
	for (int i = 0; i < 1024; i++)
	{
		fprintf(fpt, "%x \n", m_pGamut_conv_para->degamma_lut_t[i]);
	}
	fclose(fpt);
}
BOOL CHDRGamutMappingDlg::loadConfig(CString strFilePath)
{
	FILE* fpt;

	fpt = fopen(strFilePath.GetBuffer(0), "r");
	if (NULL == fpt) {
		printf("Cannot open %s\n", strFilePath);
		return FALSE;
	}

	fscanf(fpt, "%d", &m_pConfig->hdr_type);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%d", &m_pConfig->degamma_type);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%d", &m_pConfig->regamma_type);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%d", &m_pConfig->gamut_mapping_en);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%d", &m_pConfig->regamma_en);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%d", &m_pConfig->degamma_en);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%f", &m_pConfig->gamut_coef[0][0]);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%f", &m_pConfig->gamut_coef[0][1]);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%f", &m_pConfig->gamut_coef[1][0]);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%f", &m_pConfig->gamut_coef[1][1]);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%f", &m_pConfig->gamut_coef[2][0]);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%f", &m_pConfig->gamut_coef[2][1]);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%f", &m_pConfig->gamut_coef[3][0]);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%f", &m_pConfig->gamut_coef[3][1]);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%f", &m_pConfig->gamut_coef_s[0][0]);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%f", &m_pConfig->gamut_coef_s[0][1]);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%f", &m_pConfig->gamut_coef_s[1][0]);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%f", &m_pConfig->gamut_coef_s[1][1]);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%f", &m_pConfig->gamut_coef_s[2][0]);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%f", &m_pConfig->gamut_coef_s[2][1]);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%f", &m_pConfig->gamut_coef_s[3][0]);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%f", &m_pConfig->gamut_coef_s[3][1]);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%d", &m_pConfig->regamma_step1);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%d", &m_pConfig->regamma_step2);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%d", &m_pConfig->regamma_step3);
	fscanf(fpt, "%*[^\n]");
	fscanf(fpt, "%d", &m_pConfig->regamma_step4);
	fscanf(fpt, "%*[^\n]");
	fclose(fpt);
	return TRUE;
}

void CHDRGamutMappingDlg::OnCbnSelchangeComboGmmapReType()
{
	GetUIData();
	pGenReGamLut(m_pConfig, m_pGamut_conv_para);
	UpdateUI();
	//if(m_pGamut_conv_para->regamma_lut)
}


void CHDRGamutMappingDlg::OnCbnSelchangeComboGmmapDeType()
{
	// TODO: 在此添加控件通知处理程序代码
	GetUIData();
	pGenDeGamLut(m_pConfig, m_pGamut_conv_para);
	UpdateUI();
}


void CHDRGamutMappingDlg::OnBnClickedButtonCurveLineDe()
{
	CHDRDeCurveDlg deCurveLineDlg;
	deCurveLineDlg.SetConfig(m_pGamut_conv_para, m_pConfig);
	deCurveLineDlg.DoModal();
}


void CHDRGamutMappingDlg::OnBnClickedButtonCurveLineRe()
{
	CHDRCurveLine curveLineDlg;
	curveLineDlg.SetConfig(m_pGamut_conv_para, m_pConfig);
	curveLineDlg.DoModal();
}


void CHDRGamutMappingDlg::OnBnClickedButtonGammapCalcMatrix()
{
	GetUIData();
	pGenGmautMatrix(m_pConfig, m_pGamut_conv_para);
	UpdateUI();
}
