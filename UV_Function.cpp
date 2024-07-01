/*
*SPDX-FileContributor:  UV_Function implementation, modify the read/write register address and function.
*/

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "UV_Function.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

UV_CORING *g_UVCoring;
UV_Offset *g_UVOffset;
UV_Function *g_UV_Function;
extern CFrmConnect *g_CFrmConnect; 

/////////////////////////////////////////////////////////////////////////////
// UV_Function dialog


UV_Function::UV_Function(CWnd* pParent /*=NULL*/)
	: CDialog(UV_Function::IDD, pParent)
{
	//{{AFX_DATA_INIT(UV_Function)
	m_UV_Function_Sync = FALSE;
	//}}AFX_DATA_INIT

	g_UV_Function = (UV_Function *)this;

	InitialMapSrcIndex(m_UvData.input_mapping);
	InitUvValue();
	m_nUV_Function_SrcSel = MAP_SRC_DTV_SD;
	m_nUV_Function_SrcIdxSel = m_UvData.input_mapping[m_nUV_Function_SrcSel];
}


void UV_Function::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(UV_Function)
	DDX_Control(pDX, IDC_TAB_UV_FUNCTION, m_UV_Function_tabctrl);
	DDX_Check(pDX, IDC_CHK_UVFUNCTION_SYNC, m_UV_Function_Sync);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(UV_Function, CDialog)
	//{{AFX_MSG_MAP(UV_Function)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_UV_FUNCTION, OnSelchangeTabUvFunction)
	ON_BN_CLICKED(IDC_BUTTON_UV_FUNCTIONSetIndex, OnBUTTONUVFUNCTIONSetIndex)
	ON_BN_CLICKED(IDC_BTN_UVFUNCTION_GetValue, OnBTNUVFUNCTIONGetValue)
	ON_BN_CLICKED(IDC_BTN_UVFUNCTION_WriteToTV, OnBTNUVFUNCTIONWriteToTV)
	ON_BN_CLICKED(IDC_BTN_UVFUNCTION_ImportValue, OnBTNUVFUNCTIONImportValue)
	ON_BN_CLICKED(IDC_BTN_UVFUNCTION_ExportValue, OnBTNUVFUNCTIONExportValue)
	ON_BN_CLICKED(IDC_BUTTON_WRITE_XML, OnBTNUVFUNCTIONWriteXml)
	ON_BN_CLICKED(IDC_BUTTON_READ_XML, OnBTNUVFUNCTIONReadXml)

	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// UV_Function message handlers

void UV_Function::OnSelchangeTabUvFunction(NMHDR* pNMHDR, LRESULT* pResult) 
{
	ChangeTabSel(m_UV_Function_tabctrl.GetCurSel());
	//TODO::::::!!!!!!!!!!!!!!!!!!SetDlgItem();
	
	*pResult = 0;
}

void UV_Function::InitUvValue(void)
{
	for(int i = 0; i < MAP_SRCINDEX_MAX_NUM_NINE; i++)
	{
		//OFFSET
		m_UvData.uvtable[i].uvoffset.m_UVOffsetEn = FALSE;                                  //m_UVOffsetEn = FALSE;
		m_UvData.uvtable[i].uvoffset.m_UVOffsetMethodSel = UVOffset_Method_1;                      //m_UVOffsetMethodSel = UVOffset_Method_1;
		m_UvData.uvtable[i].uvoffset.uv_off_lumi_low = 300;                                           //uv_off_lumi_low = 300;   //x1
		m_UvData.uvtable[i].uvoffset.uv_off_lumi_high = 600;                                             //uv_off_lumi_high = 600; //x2
		m_UvData.uvtable[i].uvoffset.uv_off_cb[0] = 500;                                             //uv_off_cb[UVOffset_Method_1] = 500;
		m_UvData.uvtable[i].uvoffset.uv_off_cb[1]= 450;                                             //uv_off_cb[UVOffset_Method_2] = 450; //y

		m_UvData.uvtable[i].uvoffset.uv_slope_maxrgb_cb = 0;                                             //slope_maxrgb_cb = 0;

		m_UvData.uvtable[i].uvoffset.uv_off_cr[0] = 500;                                             //uv_off_cr[UVOffset_Method_1] = 500;
		m_UvData.uvtable[i].uvoffset.uv_off_cr[1] = 450;                                             //uv_off_cr[UVOffset_Method_2] = 450;

		m_UvData.uvtable[i].uvoffset.uv_slope_maxrgb_cr = 0;                                             //slope_maxrgb_cr = 0;

		m_UvData.uvtable[i].uvoffset.uv_off_sat_low_low2 = 100;                                             //uv_off_sat_low_low2 = 100; // x0
		m_UvData.uvtable[i].uvoffset.uv_off_sat_low_low = 300;                                             //uv_off_sat_low_low = 300; // x1
		m_UvData.uvtable[i].uvoffset.uv_off_sat_low = 500;                                             //uv_off_sat_low = 500; // x2
		m_UvData.uvtable[i].uvoffset.uv_off_sat_high = 700;                                            //uv_off_sat_high = 700; // x3
		m_UvData.uvtable[i].uvoffset.uv_sat_offset_cb = 0;                                             //uv_sat_offset_cb  = 0; //y0
		m_UvData.uvtable[i].uvoffset.uv_offset_cb = 450;                                            //uv_offset_cb = 450; //y1

		m_UvData.uvtable[i].uvoffset.uv_slope_sat_cb2 = 0;                                             //slope_sat_cb2 = 0;
		m_UvData.uvtable[i].uvoffset.uv_slope_sat_cb = 0;                                             //slope_sat_cb = 0;

		m_UvData.uvtable[i].uvoffset.uv_sat_offset_cr = 0;                                             //uv_sat_offset_cr = 0; // y3
		m_UvData.uvtable[i].uvoffset.uv_offset_cr = 450;                                             //uv_offset_cr = 450; //y2

		m_UvData.uvtable[i].uvoffset.uv_slope_sat_cr2 = 0;                                             //slope_sat_cr2 = 0;
		m_UvData.uvtable[i].uvoffset.uv_slope_sat_cr = 0;                                             //slope_sat_cr = 0;

		//CORING
		m_UvData.uvtable[i].uvcoring.uv_coring_en = 0;     //bUVCoring_en = 0
		m_UvData.uvtable[i].uvcoring.uv_coring_opt = FALSE; //bUVCoring_opt = FALSE
		m_UvData.uvtable[i].uvcoring.luma_th_lo[0] = 32;    //uv_coring_lu_th_lo0 = 32
		m_UvData.uvtable[i].uvcoring.luma_th_lo[1] = 32;    //uv_coring_lu_th_lo1 = 32
		m_UvData.uvtable[i].uvcoring.luma_th_hi[0] = 64;    //uv_coring_lu_th_hi0= 64
		m_UvData.uvtable[i].uvcoring.luma_th_hi[1] = 64;    //uv_coring_lu_th_hi1 = 64
		m_UvData.uvtable[i].uvcoring.luma_blend_slope[0] = 32768;    //uv_coring_blend_slope0 = 32768
		m_UvData.uvtable[i].uvcoring.luma_blend_slope[1] = 32768;    //uv_coring_blend_slope1 = 32768;
		for(int j=0; j<3; j++)
		{
			m_UvData.uvtable[i].uvcoring.uv_coring_sat[j][0] = 4;
			m_UvData.uvtable[i].uvcoring.uv_coring_sat[j][1] = 8;
			m_UvData.uvtable[i].uvcoring.uv_coring_sat[j][2] = 12;
			m_UvData.uvtable[i].uvcoring.uv_coring_sat[j][3] = 16;
			m_UvData.uvtable[i].uvcoring.uv_coring_sat[j][4] = 20;
			m_UvData.uvtable[i].uvcoring.uv_coring_sat[j][5] = 24;
			m_UvData.uvtable[i].uvcoring.uv_coring_sat[j][6] = 28;
		}
	}
}

void UV_Function::ChangeTabSel(int nIndex)
{
	BOOL bSub1 = FALSE, bSub2 = FALSE;

	if (TAB_SEL_AUTO == nIndex)
		nIndex = m_UV_Function_tabctrl.GetCurSel();
	else
		m_UV_Function_tabctrl.SetCurSel(nIndex);

	m_UV_Function_TabSel = nIndex;
	
	switch(nIndex)
	{
	case TAB_UV_CORING:
		bSub1 = TRUE;
		break;
	case TAB_UV_OFFSET:
		bSub2 = TRUE;
		break;
	default:
		break;
	}

	m_dlgUVCoring.EnableWindow(bSub1);
	m_dlgUVCoring.ShowWindow(bSub1 ? SW_SHOW : SW_HIDE);
	m_dlgUVOffset.EnableWindow(bSub2);
	m_dlgUVOffset.ShowWindow(bSub2 ? SW_SHOW : SW_HIDE);
}

BOOL UV_Function::OnInitDialog() 
{
	CDialog::OnInitDialog();

	m_UV_Function_TabSel = TAB_UV_CORING;
	
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_UVFUNCTION_SrcSel);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_UVFUNCTION_SRC_INDEX);

	((CButton*)GetDlgItem(IDC_CHK_UVFUNCTION_SYNC))->SetCheck(m_UV_Function_Sync);
	
	InitialComboMapSrcIndex(pComboSrcIndex, m_UvData.input_mapping, FALSE);
	pComboSrcIndex->SetCurSel(m_nUV_Function_SrcIdxSel);
	InitialComboMapSrc(pCombo, m_UvData.input_mapping, TRUE);
	pCombo->SetCurSel(m_nUV_Function_SrcSel);
	SetDlgItemInt(IDC_EDIT_UVFUNCTION_BIND_SOURCE_INDEX, m_UvData.input_mapping[m_nUV_Function_SrcSel]);

	CreateSubDlg();
	ChangeTabSel(m_UV_Function_TabSel);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void UV_Function::CreateSubDlg()
{
	TCHAR szSubName[TAB_UV_FUNCTION_NUM][10] = {"UV Coring", "UV Offset"};
	CRect rect;
	int i = 0, num;
	num = TAB_UV_FUNCTION_NUM;

	for (i=0; i<num; i++)
	{
		m_UV_Function_tabctrl.InsertItem(i, szSubName[i]);
	}
	m_UV_Function_tabctrl.GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_UV_Function_tabctrl.AdjustRect(FALSE, &rect);


	m_dlgUVCoring.Create(IDD_DIALOG_UV_CORING, this);
	m_dlgUVCoring.MoveWindow(&rect, FALSE);
	
	m_dlgUVOffset.Create(IDD_DIALOG_UV_OFFSET, this);
	m_dlgUVOffset.MoveWindow(&rect, FALSE);

}

BOOL UV_Function::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_UVFUNCTION_SRC_INDEX);
	
	switch (wNotify)
	{
	case CBN_SELCHANGE:
		if (nCtrlID==IDC_COMBO_UVFUNCTION_SRC_INDEX)
		{
			int nSel = pComboSrcIndex->GetCurSel();
			if (m_nUV_Function_SrcIdxSel == nSel) break;
			m_nUV_Function_SrcIdxSel = nSel;
			m_UvData.input_mapping[m_nUV_Function_SrcSel] = m_nUV_Function_SrcIdxSel;
			
			SetDlgItem();
		}
		else if(nCtrlID==IDC_COMBO_UVFUNCTION_SrcSel)
		{
			m_nUV_Function_SrcSel =((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			SetDlgItemInt(IDC_EDIT_UVFUNCTION_BIND_SOURCE_INDEX, m_UvData.input_mapping[m_nUV_Function_SrcSel]);
		}
		break;
	case CBN_DROPDOWN:
		if (nCtrlID == IDC_COMBO_UVFUNCTION_SRC_INDEX)
		{
			InitialComboMapSrcIndex(pComboSrcIndex, m_UvData.input_mapping, TRUE);
			pComboSrcIndex->SetCurSel(m_nUV_Function_SrcIdxSel);
			AutoSetComboWidth(pComboSrcIndex, this);
		}
		break;
	case CBN_CLOSEUP:
		if (nCtrlID == IDC_COMBO_UVFUNCTION_SRC_INDEX)
		{
			int nIndex = pComboSrcIndex->GetCurSel();
			InitialComboMapSrcIndex(pComboSrcIndex, m_UvData.input_mapping, FALSE);
			pComboSrcIndex->SetCurSel(nIndex);
		}
		break;
	case BN_CLICKED:
		if (nCtrlID == 1)
			return TRUE;
		else if (nCtrlID == IDC_CHK_UVFUNCTION_SYNC)
		{
			m_UV_Function_Sync = ((CButton*)GetDlgItem(IDC_CHK_UVFUNCTION_SYNC))->GetCheck() ? TRUE : FALSE;
			if (g_CFrmConnect->m_bTvConnect && m_UV_Function_Sync) SetValue();
		}
		break;	
	}
	
	return CDialog::OnCommand(wParam, lParam);
}

void UV_Function::SetDlgItem()
{
	if (m_UV_Function_TabSel == TAB_UV_CORING)
	{
		m_dlgUVCoring.ComputeUVCoring();
		m_dlgUVCoring.UpdateUI();
	}
	else if (m_UV_Function_TabSel == TAB_UV_OFFSET)
	{
		m_dlgUVOffset.UpdateUI();
	}
}
void UV_Function::OnBUTTONUVFUNCTIONSetIndex() 
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_UVFUNCTION_SrcSel);
	int nIndex = GetDlgItemInt(IDC_EDIT_UVFUNCTION_BIND_SOURCE_INDEX);

	if (nIndex >= MAP_SRCINDEX_MAX_NUM_NINE)
	{
		AfxMessageBox("we only have 0~8 tables!! retry again.");
		return;
	}
	m_UvData.input_mapping[m_nUV_Function_SrcSel] = nIndex;
	InitialComboMapSrc(pCombo, m_UvData.input_mapping, TRUE);
	pCombo->SetCurSel(m_nUV_Function_SrcSel);
	
}

void UV_Function::GetValue()
{	
	if (g_CFrmConnect->m_bTvConnect) 
	{
		INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_UV_Function, BSL_CMD_READ_TUNING_MODULE, &m_UvReg, sizeof(uv_reg));
		if (nRet != sizeof(uv_reg))
		{
			AfxMessageBox("Read UV_Function parameter Failed!");
		}
		else
		{
			memcpy(&(m_UvData.uvtable[g_UV_Function->m_nUV_Function_SrcIdxSel].uvoffset),&(m_UvReg.uvoffset_reg),sizeof(uv_offset_param));
			m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.uv_coring_en = m_UvReg.uvcoring_reg.uv_coring_en;
			m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.uv_coring_opt = m_UvReg.uvcoring_reg.uv_coring_opt;
			m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.luma_th_lo[0] = m_UvReg.uvcoring_reg.luma_th_lo[0];
			m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.luma_th_lo[1] = m_UvReg.uvcoring_reg.luma_th_lo[1];
			m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.luma_th_hi[0] = m_UvReg.uvcoring_reg.luma_th_hi[0];
			m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.luma_th_hi[1] = m_UvReg.uvcoring_reg.luma_th_hi[1];
			m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.luma_blend_slope[0] = m_UvReg.uvcoring_reg.luma_blend_slope[0];
			m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.luma_blend_slope[1] = m_UvReg.uvcoring_reg.luma_blend_slope[1];
			for(int i=0;i<3;i++){
				m_UvData.uvtable[g_UV_Function->m_nUV_Function_SrcIdxSel].uvcoring.uv_coring_sat[i][0] = m_UvReg.uvcoring_reg.uv_coring_sat[i] & 0x7;//a--[02:00]			3bits
				m_UvData.uvtable[g_UV_Function->m_nUV_Function_SrcIdxSel].uvcoring.uv_coring_sat[i][1] = (m_UvReg.uvcoring_reg.uv_coring_sat[i] >> 3) & 0xf;//b--[06:03]		4bits
				m_UvData.uvtable[g_UV_Function->m_nUV_Function_SrcIdxSel].uvcoring.uv_coring_sat[i][2] = (m_UvReg.uvcoring_reg.uv_coring_sat[i] >> 7) & 0x1f;//c--[11:07]	5bits
				m_UvData.uvtable[g_UV_Function->m_nUV_Function_SrcIdxSel].uvcoring.uv_coring_sat[i][3] = (m_UvReg.uvcoring_reg.uv_coring_sat[i] >> 12) & 0x1f;//d---[16:12]	5bits
				m_UvData.uvtable[g_UV_Function->m_nUV_Function_SrcIdxSel].uvcoring.uv_coring_sat[i][4] = (m_UvReg.uvcoring_reg.uv_coring_sat[i] >> 17) & 0x1f;//e----[21:17]	5bits
				m_UvData.uvtable[g_UV_Function->m_nUV_Function_SrcIdxSel].uvcoring.uv_coring_sat[i][5] = (m_UvReg.uvcoring_reg.uv_coring_sat[i] >> 22) & 0x1f;//f----[26:22]	5bits
				m_UvData.uvtable[g_UV_Function->m_nUV_Function_SrcIdxSel].uvcoring.uv_coring_sat[i][6] = (m_UvReg.uvcoring_reg.uv_coring_sat[i] >> 27) & 0x1f;//g----[31:27]	5bits

			}
			m_dlgUVCoring.UpdateUI();
			m_dlgUVOffset.UpdateUI();
			AfxMessageBox("Read UV_Function parameter Successed!");
		}
	}
	else
	{
		AfxMessageBox("Please Connect TV!", MB_ICONERROR);
	}

	//m_dlgUVCoring.GetValue();
	//m_dlgUVOffset.GetValue();
}

void UV_Function::SetValue()
{
	if (g_CFrmConnect->m_bTvConnect) 
	{
		memcpy(&(m_UvReg.uvoffset_reg),&(m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvoffset),sizeof(uv_offset_param));
		m_UvReg.uvcoring_reg.uv_coring_en = m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.uv_coring_en;
		m_UvReg.uvcoring_reg.uv_coring_opt = m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.uv_coring_opt;
		m_UvReg.uvcoring_reg.luma_th_lo[0] = m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.luma_th_lo[0];
		m_UvReg.uvcoring_reg.luma_th_lo[1] = m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.luma_th_lo[1];
		m_UvReg.uvcoring_reg.luma_th_hi[0] = m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.luma_th_hi[0];
		m_UvReg.uvcoring_reg.luma_th_hi[1] = m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.luma_th_hi[1];
		m_UvReg.uvcoring_reg.luma_blend_slope[0] = m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.luma_blend_slope[0];
		m_UvReg.uvcoring_reg.luma_blend_slope[1] = m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.luma_blend_slope[1];
		for(int i=0;i<3;i++){
			m_UvReg.uvcoring_reg.uv_coring_sat[i] = (m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.uv_coring_sat[i][0]&0x7) | 
				((m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.uv_coring_sat[i][1]&0xf) << 3) | ((m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.uv_coring_sat[i][2]&0x1f) << 7) |
				((m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.uv_coring_sat[i][3]&0x1f) << 12) | ((m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.uv_coring_sat[i][4]&0x1f) << 17) | 
				((m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.uv_coring_sat[i][5]&0x1f) << 22) | ((m_UvData.uvtable[m_nUV_Function_SrcIdxSel].uvcoring.uv_coring_sat[i][6]&0x1f) << 27);
		}

		BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_UV_Function, BSL_CMD_WRITE_TUNING_MODULE, &m_UvReg, sizeof(uv_reg));
		if (!bRet)
		{
			AfxMessageBox("Write UV_Function parameter Failed!");
			return;
		}
		else 
		{
			AfxMessageBox("Write UV_Function parameter Successed!");
		}
	}
	else
	{
		AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
	}
	//m_dlgUVCoring.SetValue();
	//m_dlgUVOffset.SetValue();
}


void UV_Function::OnBTNUVFUNCTIONGetValue() 
{   
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	GetValue();
	SetDlgItem();
	
}

void UV_Function::OnBTNUVFUNCTIONWriteToTV() 
{
	SetValue();
}


void UV_Function::OnBTNUVFUNCTIONWriteXml() 
{   
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please check TV is connected.", MB_ICONERROR);
		return;
	}
	else
	{
		BOOL nRet = g_CFrmConnect->m_pfWriteTuningModule(E_UV_Function, BSL_CMD_WRITE_TUNING_MODULE_XML, &(m_UvData), sizeof(uv_common));
		if (!nRet)
		{
			AfxMessageBox("Write UVFunction XML Failed!");
		}
		else
		{
			AfxMessageBox("Write UVFunction XML Successed!");
		}
	}
}

void UV_Function::OnBTNUVFUNCTIONReadXml() 
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please check TV is connected.", MB_ICONERROR);
		return;
	}
	else
	{
		INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_UV_Function, BSL_CMD_READ_TUNING_MODULE_XML, &(m_UvData), sizeof(uv_common));
		if (nRet != sizeof(uv_common))
		{
			AfxMessageBox("Read UVFunction XML Failed!");
		}
		else
		{
			AfxMessageBox("Read UVFunction XML Successed!");
		}
		m_dlgUVCoring.UpdateUI();
		m_dlgUVOffset.UpdateUI();
	}
}

CString UV_Function::GetXmlPath() {
	CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST, _T("Uv Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
	if (IDOK != dlg.DoModal())
	{
		return "";
	}
	return dlg.GetPathName();
}

void UV_Function::OnBTNUVFUNCTIONImportValue() 
{   
	char xmlPath[MAX_PATH] = "";
	if (g_CFrmConnect->m_bTvConnect) {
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
				system("adb pull /mnt/vendor/enhance " + g_strXmldic);

				//检测文件是否存在
				strcpy(xmlPath, g_szXmldic);
				_tcscat(xmlPath, _T("\\enhance\\UV.xml"));
				if (FILE* file = fopen(xmlPath, "r")) {
					fclose(file);
				}
				else {
					AfxMessageBox("Get TV Uv XML Failed!");
					return;
				}
			}
			break;
		}
	}
	else {
		strcpy(xmlPath, GetXmlPath());
	}

	USES_CONVERSION;
	xml_document doc;
	if (!doc.load_file(xmlPath))
	{ //加载xml文件
		AfxMessageBox(_T("Import Uv Parameter Fail!"));
		return;
    }
	
	//root
	xml_node root = doc.child("root");

	xml_node enhance = root.first_child();
	m_UvData.nMajorVersion = atoi(enhance.attribute("major_version").value());
	enhance = enhance.next_sibling();
	char* ptr;
	m_UvData.version = strtoul(enhance.attribute("version").value(),&ptr, 10);

	//input_mapping_table
	xml_node input_mapping_table_node = root.child("mode");

	xml_node paramnode = input_mapping_table_node.first_child();
	m_UvData.input_mapping[0] = atoi(paramnode.attribute("DecValue").value());

	for (int tabidx = 1; tabidx < MAP_SRC_NUM; tabidx++)
	{
		paramnode = paramnode.next_sibling();
		m_UvData.input_mapping[tabidx] = atoi(paramnode.attribute("DecValue").value());
	}
	
	for(int tabidx = 0; tabidx< MAP_SRCINDEX_MAX_NUM_NINE; tabidx++)
	{
		xml_node tab_node = root.find_child_by_attribute("table", "Name", tablist[tabidx].c_str());
		ImportXml(tab_node, tabidx);          
	}
	
	if (m_UV_Function_TabSel == TAB_UV_CORING)
	{
		m_dlgUVCoring.ComputeUVCoring();
		m_dlgUVCoring.UpdateUI();
	}
	else if (m_UV_Function_TabSel == TAB_UV_OFFSET)
	{
		m_dlgUVOffset.UpdateUI();
	}
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_UVFUNCTION_SrcSel);
	InitialComboMapSrc(pCombo, m_UvData.input_mapping, TRUE);
	pCombo->SetCurSel(m_nUV_Function_SrcSel);

	CComboBox* pComboSrcIndex = (CComboBox*)GetDlgItem(IDC_COMBO_UVFUNCTION_SRC_INDEX);
	InitialComboMapSrcIndex(pComboSrcIndex, m_UvData.input_mapping, FALSE);
	pComboSrcIndex->SetCurSel(m_nUV_Function_SrcIdxSel);
	SetDlgItemInt(IDC_EDIT_UVFUNCTION_BIND_SOURCE_INDEX, m_UvData.input_mapping[m_nUV_Function_SrcSel]);

	AfxMessageBox(_T("Import Uv Parameter Successed!"));
}

void UV_Function::OnBTNUVFUNCTIONExportValue() 
{
	int size = sizeof(m_UvData);
	CFileDialog dlg(FALSE, _T("xml"), _T("UV.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("UV Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
	if(IDOK != dlg.DoModal())
    {
        AfxMessageBox(_T("Export UV Parameter Fail!"));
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
	
	xml_node enhance0 = root.append_child("enhance");
	enhance0.append_attribute("major_version") = m_UvData.nMajorVersion;
	
    xml_node enhance1 = root.append_child("enhance");
	enhance1.append_attribute("version") = GetCurrentTimeByMinite();
	
	//input_mapping_table
	xml_node input_mapping_table_node = root.append_child("mode");
	input_mapping_table_node.append_attribute("Name") = "input_mapping_table";

	xml_node paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "DTV_SD";
	paramnode.append_attribute("DecValue") = m_UvData.input_mapping[0];

	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "DTV_HD";
	paramnode.append_attribute("DecValue") = m_UvData.input_mapping[1];
	
	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "DTV_UHD";
	paramnode.append_attribute("DecValue") = m_UvData.input_mapping[2];
	
	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "HDMI_SD";
	paramnode.append_attribute("DecValue") = m_UvData.input_mapping[3];

	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "HDMI_HD";
	paramnode.append_attribute("DecValue") = m_UvData.input_mapping[4];
	
	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "HDMI_UHD";
	paramnode.append_attribute("DecValue") = m_UvData.input_mapping[5];
	
	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "DVI";
	paramnode.append_attribute("DecValue") = m_UvData.input_mapping[6];
	
	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "JPEG";
	paramnode.append_attribute("DecValue") = m_UvData.input_mapping[7];
	
	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "NETWORK";
	paramnode.append_attribute("DecValue") = m_UvData.input_mapping[8];
	
	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "HDR10";
	paramnode.append_attribute("DecValue") = m_UvData.input_mapping[9];

	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "HDR10_PLUS";
	paramnode.append_attribute("DecValue") = m_UvData.input_mapping[10];

	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "HDR_HLG";
	paramnode.append_attribute("DecValue") = m_UvData.input_mapping[11];

	paramnode = input_mapping_table_node.append_child("param");
	paramnode.append_attribute("Name") = "HDR_DOLBY";
	paramnode.append_attribute("DecValue") = m_UvData.input_mapping[12];
	
	for(int tabidx = 0; tabidx< MAP_SRCINDEX_MAX_NUM_NINE; tabidx++)
	{
		xml_node tab_node = root.append_child("table");
		tab_node.append_attribute("Name") = tablist[tabidx].c_str();
		ExportXml(tab_node, tabidx);          	
	}
	
	//Save Xml file
	AfxMessageBox(_T("Export UV Parameter Successed!"));
    doc.save_file(dlg.GetPathName());
}

void UV_Function::ExportXml(xml_node tab_node, int tab_idx)
{
	int a = sizeof(m_UvData);
	//UV_CORING
	xml_node uv_coring = tab_node.append_child("mode");
	uv_coring.append_attribute("Name") = "uv_coring";

	xml_node paramnode = uv_coring.append_child("param");
	paramnode.append_attribute("Name") = "uv_coring_en";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_en;

	paramnode = uv_coring.append_child("param");
	paramnode.append_attribute("Name") = "uv_coring_opt";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_opt;

	paramnode = uv_coring.append_child("param");
	paramnode.append_attribute("Name") = "luma_th_lo_0";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.luma_th_lo[0];

	paramnode = uv_coring.append_child("param");
	paramnode.append_attribute("Name") = "luma_th_lo_1";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.luma_th_lo[1];

	paramnode = uv_coring.append_child("param");
	paramnode.append_attribute("Name") = "luma_th_hi_0";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.luma_th_hi[0];

	paramnode = uv_coring.append_child("param");
	paramnode.append_attribute("Name") = "luma_th_hi_1";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.luma_th_hi[1];

	paramnode = uv_coring.append_child("param");
	paramnode.append_attribute("Name") = "luma_blend_slope_0";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.luma_blend_slope[0];

	paramnode = uv_coring.append_child("param");
	paramnode.append_attribute("Name") = "luma_blend_slope_1";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.luma_blend_slope[1];

	xml_node sat1 = uv_coring.append_child("config");
	sat1.append_attribute("mode") = "sat1";

	paramnode = sat1.append_child("param");
	paramnode.append_attribute("Name") = "interval_a";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[0][0];

	paramnode = sat1.append_child("param");
	paramnode.append_attribute("Name") = "interval_b";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[0][1];

	paramnode = sat1.append_child("param");
	paramnode.append_attribute("Name") = "interval_c";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[0][2];
	
	paramnode = sat1.append_child("param");
	paramnode.append_attribute("Name") = "interval_d";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[0][3];

	paramnode = sat1.append_child("param");
	paramnode.append_attribute("Name") = "interval_e";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[0][4];

	paramnode = sat1.append_child("param");
	paramnode.append_attribute("Name") = "interval_f";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[0][5];

	paramnode = sat1.append_child("param");
	paramnode.append_attribute("Name") = "interval_g";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[0][6];

	xml_node sat2 = uv_coring.append_child("config");
	sat2.append_attribute("mode") = "sat2";
	
	paramnode = sat2.append_child("param");
	paramnode.append_attribute("Name") = "interval_a";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[1][0];

	paramnode = sat2.append_child("param");
	paramnode.append_attribute("Name") = "interval_b";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[1][1];

	paramnode = sat2.append_child("param");
	paramnode.append_attribute("Name") = "interval_c";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[1][2];

	paramnode = sat2.append_child("param");
	paramnode.append_attribute("Name") = "interval_d";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[1][3];

	paramnode = sat2.append_child("param");
	paramnode.append_attribute("Name") = "interval_e";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[1][4];

	paramnode = sat2.append_child("param");
	paramnode.append_attribute("Name") = "interval_f";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[1][5];

	paramnode = sat2.append_child("param");
	paramnode.append_attribute("Name") = "interval_g";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[1][6];

	xml_node sat3 = uv_coring.append_child("config");
	sat3.append_attribute("mode") = "sat3";
	
	paramnode = sat3.append_child("param");
	paramnode.append_attribute("Name") = "interval_a";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[2][0];

	paramnode = sat3.append_child("param");
	paramnode.append_attribute("Name") = "interval_b";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[2][1];

	paramnode = sat3.append_child("param");
	paramnode.append_attribute("Name") = "interval_c";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[2][2];

	paramnode = sat3.append_child("param");
	paramnode.append_attribute("Name") = "interval_d";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[2][3];

	paramnode = sat3.append_child("param");
	paramnode.append_attribute("Name") = "interval_e";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[2][4];

	paramnode = sat3.append_child("param");
	paramnode.append_attribute("Name") = "interval_f";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[2][5];

	paramnode = sat3.append_child("param");
	paramnode.append_attribute("Name") = "interval_g";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[2][6];

	//UV_Offset
	xml_node uv_offset = tab_node.append_child("mode");
	uv_offset.append_attribute("Name") = "uv_offset";

	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "uv_offset_en";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.m_UVOffsetEn;

	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "uv_offset_method_sel";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.m_UVOffsetMethodSel;

	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "lumi_low";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_off_lumi_low;

	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "lumi_high";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_off_lumi_high;

	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "cb_method_1";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_off_cb[0];

	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "cb_method_2";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_off_cb[1];

	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "slope_maxrgb_cb";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_slope_maxrgb_cb;

	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "cr_method_1";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_off_cr[0];
	
	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "cr_method_2";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_off_cr[1];
	
	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "slope_maxrgb_cr";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_slope_maxrgb_cr;
	
	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "sat_low_low2";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_off_sat_low_low2;

	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "sat_low_low";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_off_sat_low_low;

	
	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "sat_low";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_off_sat_low;
	
	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "sat_high";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_off_sat_high;

	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "sat_offset_cb";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_sat_offset_cb;
	
	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "offset_cb";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_offset_cb;

	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "slope_sat_cb2";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_slope_sat_cb2;
	
	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "slope_sat_cb";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_slope_sat_cb;

	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "sat_offset_cr";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_sat_offset_cr;

	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "offset_cr";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_offset_cr;

	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "slope_sat_cr2";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_slope_sat_cr2;

	paramnode = uv_offset.append_child("param");
	paramnode.append_attribute("Name") = "slope_sat_cr";
	paramnode.append_attribute("DecValue") = m_UvData.uvtable[tab_idx].uvoffset.uv_slope_sat_cr;
}


void UV_Function::ImportXml(xml_node tab_node, int tab_idx)
{
	//UV_CORING
	xml_node uv_Coring = tab_node.find_child_by_attribute("mode", "Name", "uv_coring");

	xml_node paramnode = uv_Coring.first_child();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_en = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_opt= atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.luma_th_lo[0] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.luma_th_lo[1] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.luma_th_hi[0] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.luma_th_hi[1] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.luma_blend_slope[0] = atoi(paramnode.attribute("DecValue").value());
		
	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.luma_blend_slope[1] = atoi(paramnode.attribute("DecValue").value());

	xml_node sat1 = uv_Coring.find_child_by_attribute("config", "mode", "sat1");

	paramnode = sat1.first_child();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[0][0] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[0][1] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[0][2] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[0][3] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[0][4] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[0][5] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[0][6] = atoi(paramnode.attribute("DecValue").value());

	xml_node sat2 = uv_Coring.find_child_by_attribute("config", "mode", "sat2");
	
	paramnode = sat2.first_child();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[1][0] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[1][1] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[1][2] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[1][3] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[1][4] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[1][5] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[1][6] = atoi(paramnode.attribute("DecValue").value());

	xml_node sat3 = uv_Coring.find_child_by_attribute("config", "mode", "sat3");
	
	paramnode = sat3.first_child();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[2][0] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[2][1] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[2][2] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[2][3] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[2][4] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[2][5] = atoi(paramnode.attribute("DecValue").value());
	
	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvcoring.uv_coring_sat[2][6] = atoi(paramnode.attribute("DecValue").value());
	
	//UV_Offset
	xml_node uv_offset = tab_node.find_child_by_attribute("mode", "Name", "uv_offset");

	paramnode = uv_offset.first_child();
	m_UvData.uvtable[tab_idx].uvoffset.m_UVOffsetEn = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.m_UVOffsetMethodSel = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_off_lumi_low = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_off_lumi_high = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_off_cb[0] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_off_cb[1] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_slope_maxrgb_cb = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_off_cr[0] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_off_cr[1] = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_slope_maxrgb_cr = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_off_sat_low_low2 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_off_sat_low_low = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_off_sat_low = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_off_sat_high = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_sat_offset_cb = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_offset_cb = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_slope_sat_cb2 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_slope_sat_cb = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_sat_offset_cr = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_offset_cr = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_slope_sat_cr2 = atoi(paramnode.attribute("DecValue").value());

	paramnode = paramnode.next_sibling();
	m_UvData.uvtable[tab_idx].uvoffset.uv_slope_sat_cr = atoi(paramnode.attribute("DecValue").value());
}
