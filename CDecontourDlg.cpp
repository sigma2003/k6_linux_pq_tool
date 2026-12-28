// CDecontourDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CDecontourDlg.h"


// CDecontourDlg 对话框
extern CFrmConnect* g_CFrmConnect;
IMPLEMENT_DYNAMIC(CDecontourDlg, CDialog)
int GetTh2(int gain1,int gain2,int th1,int slope)
{ 
    if (slope == 0) {
        return 0;
    }
    int th2 = th1 + ((gain1-gain2 )*64) / slope;
        return th2;
}
int GetSlope(int gain1,int gain2,int th1,int th2)
{ 
    if (th1 == th2) {
        return 0;
    }
    int slope = (64*(gain1 - gain2)) /(th2 - th1) ;
        return slope;
}
CDecontourDlg::CDecontourDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_DECONTOUR, pParent)
{
	m_pXmlData = NULL;
	memset(&m_strDctr, 0, sizeof(DCTR_DATA));
    memset(&m_strCuvreConfig, 0, sizeof(m_strCuvreConfig));
    m_nTableIdx = 0;
    m_nSourceIdx = 0;
    m_nLevelIdx = 0;
}

CDecontourDlg::~CDecontourDlg()
{
	m_pXmlData = NULL;
}

void CDecontourDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);

    DDX_Control(pDX, IDC_COMBO_CURVE_TYPE, m_cmbCurveType);
    DDX_Control(pDX, IDC_COMBO_NR_SRC, m_cmbSource);
    DDX_Control(pDX, IDC_COMBO_NR_SRC_INDEX, m_cmbTableIdx);
    DDX_Control(pDX, IDC_COMBO_DPY_DCTR_DBG, m_cmbDpyDctrDbg);
    DDX_Control(pDX, IDC_COMBO_WEIGHT, m_cmbWeightLevel);
}


BEGIN_MESSAGE_MAP(CDecontourDlg, CDialog)
	ON_BN_CLICKED(IDC_BTN_SET_VALUE, OnSetValue)
	ON_BN_CLICKED(IDC_BTN_GET_VALUE, OnGetValue)
	ON_BN_CLICKED(IDC_BUTTON_NR_READXML, OnReadXml)
	ON_BN_CLICKED(IDC_BUTTON_NR_WRITEXML, OnWriteXml)

	ON_BN_CLICKED(IDC_BTB_SET_INDEX, OnSetIndex)

	ON_BN_CLICKED(IDC_BTN_NR_ImportValue, OnBTNNRImportValue)
	ON_BN_CLICKED(IDC_BTN_NR_ExportValue, OnBTNNRExportValue)
	ON_WM_HSCROLL()
	ON_WM_PAINT()
    ON_CBN_SELCHANGE(IDC_COMBO_CURVE_TYPE, &CDecontourDlg::OnCbnSelchangeComboCurveType)
    ON_BN_CLICKED(IDC_CHECK_DCTR_ENABLE, &CDecontourDlg::OnBnClickedCheckDctrEnable)
    
    ON_CBN_SELCHANGE(IDC_COMBO_NR_SRC_INDEX, &CDecontourDlg::OnCbnSelchangeComboNrSrcIndex)
    ON_CBN_SELCHANGE(IDC_COMBO_NR_SRC, &CDecontourDlg::OnCbnSelchangeComboNrSrc)
    ON_CBN_SELCHANGE(IDC_COMBO_DPY_DCTR_DBG, &CDecontourDlg::OnCbnSelchangeComboDpyDctrDbg)
    ON_CBN_SELCHANGE(IDC_COMBO_WEIGHT, &CDecontourDlg::OnCbnSelchangeComboWeight)
END_MESSAGE_MAP()


void CDecontourDlg::OnSetValue()
{
    if (!g_CFrmConnect->m_bTvConnect)
    {
        AfxMessageBox("Please connect TV first.");
        return;
    }
    SetValue();
}

void CDecontourDlg::OnGetValue()
{
    if (!g_CFrmConnect->m_bTvConnect)
    {
        AfxMessageBox("Please connect TV first.");
        return;
    }
    GetValue();
    UpdateCurveConfig();
    UpdateUI();
}
 void CDecontourDlg::UpdateUI()
{

     ComputeData();
     SetDlgItem();
     DrawCurve();
}
 void CDecontourDlg::OnReadXml()
{

}
 void CDecontourDlg::OnWriteXml()
{

}
 void CDecontourDlg::OnApplyAll()
{

}
 void CDecontourDlg::OnApplyTo()
{

}
 void CDecontourDlg::OnApplyCurrent() 
{

}

 void CDecontourDlg::FillXmlCombo()
 {
     if (m_pXmlData == NULL)
         return;

     CString str;
     int i;

     m_cmbTableIdx.ResetContent();
     for (i = 0; i < m_pXmlData->decontour_num; i++)
     {
         str.Format(_T("%d"), i);
         m_cmbTableIdx.AddString(str);
     }
     m_cmbTableIdx.SetCurSel(m_nTableIdx);

     m_cmbSource.ResetContent();
     for (i = 0; i < m_pXmlData->map_num; i++)
     {
         str.Format(_T("%s:%d"), m_pXmlData->map_item[i].name, m_pXmlData->map_item[i].value);
         m_cmbSource.AddString(str);
     }
     m_cmbSource.SetCurSel(0);
     SetDlgItemInt(IDC_EDIT_SRC_INDEX, m_pXmlData->map_item[0].value);

     m_cmbWeightLevel.ResetContent();
     m_cmbWeightLevel.AddString("weak");
     m_cmbWeightLevel.AddString("medium");
     m_cmbWeightLevel.AddString("strong");
     m_cmbWeightLevel.SetCurSel(m_nLevelIdx);
 }

 void CDecontourDlg::LoadTable()
 {
     if (m_pXmlData == NULL)
         return;

     MODE_DECONTOUR_DT* pTable = &m_pXmlData->structDec[m_nLevelIdx][m_nTableIdx];
     ModeToDctr(&m_strDctr, &pTable->structDctr);
     m_strDctr.en = pTable->structGeneral.reg_dpy_dctr_en;
     m_strDctr.dbg = pTable->structGeneral.reg_dpy_dctr_dbg;
     UpdateCurveConfig();
     UpdateUI();
 }

 void CDecontourDlg::SaveTable()
 {
     if (m_pXmlData == NULL)
         return;

     DctrToMode(&m_pXmlData->structDec[m_nLevelIdx][m_nTableIdx].structDctr, &m_strDctr);
     for (int lv = 0; lv < 3; lv++)
     {
         m_pXmlData->structDec[lv][m_nTableIdx].structGeneral.reg_dpy_dctr_en = m_strDctr.en;
         m_pXmlData->structDec[lv][m_nTableIdx].structGeneral.reg_dpy_dctr_dbg = m_strDctr.dbg;
     }
 }

 void CDecontourDlg::OnSetIndex()
 {
     int idx = m_cmbSource.GetCurSel();
     int value = GetDlgItemInt(IDC_EDIT_SRC_INDEX);

     if (m_pXmlData == NULL || idx == CB_ERR)
         return;
     if (value >= m_pXmlData->decontour_num)
     {
         AfxMessageBox("Index out of range.");
         return;
     }
     m_pXmlData->map_item[idx].value = value;

     CString str;
     str.Format(_T("%s:%d"), m_pXmlData->map_item[idx].name, value);
     m_cmbSource.DeleteString(idx);
     m_cmbSource.InsertString(idx, str);
     m_cmbSource.SetCurSel(idx);
 }

 void CDecontourDlg::OnResumeNradjust()
{

}

 void CDecontourDlg::OnBTNNRExportValue()
 {
     if (m_pXmlData == NULL)
     {
         AfxMessageBox("Please import Decontour XML first.");
         return;
     }
     SaveTable();
     ExportXml();
 }

 void CDecontourDlg::OnBTNNRImportValue()
 {
     int nSelection = 100;

     if (g_CFrmConnect->m_bTvConnect)
     {
         CMenu SubMenu;
         SubMenu.CreatePopupMenu();
         SubMenu.AppendMenu(MF_STRING, 100, "From File");
         SubMenu.AppendMenu(MF_STRING, 101, "From Current TV");

         POINT curPos;
         ::GetCursorPos(&curPos);
         nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD, curPos.x, curPos.y, this, NULL);
         if (nSelection == 0)
             return;
     }

     if (!ImportXml(nSelection))
         return;

     m_nTableIdx = 0;
     m_nLevelIdx = 0;
     FillXmlCombo();
     LoadTable();
 }

 void CDecontourDlg::InitialValue()
 {

 }
 void CDecontourDlg::GetValue()
 {

	 INT nRet = g_CFrmConnect->ReadTuningModule(E_DECONTOUR, BSL_CMD_READ_TUNING_MODULE, &m_strDctr, sizeof(DCTR_DATA));

	 if (nRet != sizeof(DCTR_DATA))
	 {
		 AfxMessageBox("Read Decontour parameter Failed!");
	 }
	 else
	 {

		 AfxMessageBox("Read Decontour parameter Successed!");
	 }
 }
 void CDecontourDlg::SetValue()
 {
	 BOOL bRet = g_CFrmConnect->WriteTuningModule(E_DECONTOUR, BSL_CMD_WRITE_TUNING_MODULE, &m_strDctr, sizeof(DCTR_DATA));
	 if (!bRet)
	 {
		 AfxMessageBox("Write Decontour parameter Failed!");
	 }
	 else
	 {
		 AfxMessageBox("Write Decontour parameter Successed!");
	 }
 }

 void CDecontourDlg::ApplyToIndex(int srcIdx, int typeIdx)
 {

 }
 CString CDecontourDlg::GetXmlPath()
 {
	 CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST, _T("decontour Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
	 if (IDOK != dlg.DoModal())
	 {
		 return "";
	 }
	 return dlg.GetPathName();
 }
 BOOL CDecontourDlg::ImportXml(int nSelection)
 {
     char xmlPath[MAX_PATH] = "";

     if (nSelection == 101)
     {
         if (IDOK != AfxMessageBox("It will take several time, OK?", MB_OKCANCEL))
             return FALSE;

         GetExeFilePath(xmlPath, "", MAX_PATH);
         _tcscat(xmlPath, _T("\\template"));
         CreateDirectory(xmlPath, NULL);
         _tcscat(xmlPath, _T("\\Decontour.xml"));

         if (!K6LinuxUartGetFile("/vendor/etc/enhance/Decontour.xml", xmlPath))
         {
             CString msg;
             msg.Format(_T("Get TV Decontour XML Failed!\r\n%s"), (LPCTSTR)K6LinuxUartGetLastErrorText());
             AfxMessageBox(msg);
             return FALSE;
         }
     }
     else
     {
         strcpy(xmlPath, GetXmlPath());
         if (xmlPath[0] == '\0')
             return FALSE;
     }

     if (mXmlHandler.ReadFromFile(xmlPath) < 0)
     {
         AfxMessageBox(mXmlHandler.GetLastError());
         return FALSE;
     }
     m_pXmlData = mXmlHandler.GetData();
     return TRUE;
 }
 BOOL CDecontourDlg::ExportXml()
    
 {
     CFileDialog dlg(FALSE, _T("xml"), _T("decontour.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("decontour Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);

     if (IDOK != dlg.DoModal())
     {
         return FALSE;
     }
     mXmlHandler.SetData(m_pXmlData);
     mXmlHandler.WriteToFile(dlg.GetPathName());
     AfxMessageBox("Export Decontour XML Successed!");
	 return true;
 }
// CDecontourDlg 消息处理程序


BOOL CDecontourDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEC_TH1))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEC_TH2))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEC_GAIN1))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEC_GAIN2))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEC_SLOPE))->SetScrollRange(-4096, 4095);
    ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_INTP_DIFF_GAIN))->SetScrollRange(0, 15);
    ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_INTP_COR_TH))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRID_DIFF_GAIN))->SetScrollRange(0, 15);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PIXL_DIFF_GAIN))->SetScrollRange(0, 15);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CTR_DIFF_GAIN))->SetScrollRange(0, 15);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DTA_DIFF_GAIN))->SetScrollRange(0, 15);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CTR_PXL_THR))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CORING_GAIN_LUMA))->SetScrollRange(0, 15);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_INTP_COR_TH))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MMDIFF_COR_TH))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MED_MIX_TH1))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MED_MIX_TH2))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SCN_STB_TH))->SetScrollRange(0, 65535);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SCN_CNT_MODE))->SetScrollRange(0, 3);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_EDGE_CNT_TH1))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_EDGE_CNT_TH2))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CNT_FLAG_TH))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BI_DIFF_MAP_GAIN1))->SetScrollRange(0, 15);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BI_DIFF_MAP_GAIN2))->SetScrollRange(0, 15);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CTR_VAR_THR))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MED_ITER))->SetScrollRange(0, 15);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_IDIFF_ACC_GAIN))->SetScrollRange(0, 15);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GFLAT_CNT_GAIN))->SetScrollRange(0, 15);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GLOW_CNT_TH))->SetScrollRange(0, 8191);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MED_FLAT_TH))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MED_GLOW_TH))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MED_GHIGH_TH))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CORING_GAIN_MMDIFF))->SetScrollRange(0, 15);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SOBEL_TH1))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SOBEL_TH2))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LEVEL_IDX))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_AVG_BI_DIFF_TH))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CORING_SLOPE))->SetScrollRange(0, 255);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BI_DIFF_UBND))->SetScrollRange(0, 255);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CORING_VAR_PEN))->SetScrollRange(0, 1023);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MAP_FLAT_TH))->SetScrollRange(0, 255);

    m_cmbCurveType.AddString("mix_curve");
    m_cmbCurveType.AddString("luma_curve");
    m_cmbCurveType.AddString("global_curve");
    m_cmbCurveType.AddString("iter_curve");
    m_cmbCurveType.AddString("coring_curve");
    m_cmbCurveType.AddString("grid_coring_curve");
    m_cmbCurveType.AddString("grid_curve");
    m_cmbCurveType.AddString("diff_adap_curve");
    m_cmbCurveType.AddString("diff_mot_curve");
    m_cmbCurveType.SetCurSel(0);
    m_cmbDpyDctrDbg.AddString(_T("dbg disable"));
    m_cmbDpyDctrDbg.AddString(_T("mix alpha"));           // Index 0 (or 1) -> Value 1
    m_cmbDpyDctrDbg.AddString(_T("interpolation result")); // Index 1 (or 2) -> Value 2
    m_cmbDpyDctrDbg.AddString(_T("down scaler result"));   // Index 2 (or 3) -> Value 3
    m_cmbDpyDctrDbg.AddString(_T("coring input"));         // Index 3 (or 4) -> Value 4
    m_cmbDpyDctrDbg.AddString(_T("coring output"));        // Index 4 (or 5) -> Value 5
    m_cmbDpyDctrDbg.AddString(_T("intp_diff_gain"));       // Index 5 (or 6) -> Value 6
    m_cmbDpyDctrDbg.AddString(_T("grid_diff_gain"));       // Index 6 (or 7) -> Value 7
    m_cmbDpyDctrDbg.AddString(_T("judg_diff_gain"));       // Index 7 (or 8) -> Value 8
    m_cmbDpyDctrDbg.AddString(_T("blk_intp_penalty"));     // Index 8 (or 9) -> Value 9
    m_cmbDpyDctrDbg.AddString(_T("flat region"));          // Index 9 (or 10) -> Value 10
    m_cmbDpyDctrDbg.AddString(_T("internal motion detection")); // Index 10 (or 11) -> Value 11
    m_cmbDpyDctrDbg.SetCurSel(0);

    if (m_pXmlData == NULL)
    {
        char xmlPath[MAX_PATH] = "";
        GetExeFilePath(xmlPath, "", MAX_PATH);
        _tcscat(xmlPath, _T("\\template\\Decontour.xml"));
        if (GetFileAttributes(xmlPath) != INVALID_FILE_ATTRIBUTES && mXmlHandler.ReadFromFile(xmlPath) == 0)
        {
            m_pXmlData = mXmlHandler.GetData();
            FillXmlCombo();
            LoadTable();
        }
    }
    else
        FillXmlCombo();

    SetDlgItem();



	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}
void CDecontourDlg::GetUIData() {
    // 1. 获取基础开关与调试模式
    UpdateDctrFromCurveConfig();
    m_strDctr.en = ((CButton*)GetDlgItem(IDC_CHECK_DCTR_ENABLE))->GetCheck();
    m_strDctr.dbg = m_cmbDpyDctrDbg.GetCurSel();

    // 2. 获取通用寄存器参数 (从 ScrollBar 获取最新位置)
    // 使用 GetScrollPos 确保获取的是 UI 上最新的值，即使 OnHScroll 中的更新可能有延迟或遗漏
    
    // Level & Diff Gains
    m_strDctr.level_idx = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LEVEL_IDX))->GetScrollPos();
    m_strDctr.intp_diff_gain = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_INTP_DIFF_GAIN))->GetScrollPos();
    m_strDctr.grid_diff_gain = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GRID_DIFF_GAIN))->GetScrollPos();
    m_strDctr.pixl_diff_gain = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PIXL_DIFF_GAIN))->GetScrollPos();
    m_strDctr.ctr_diff_gain = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CTR_DIFF_GAIN))->GetScrollPos();
    m_strDctr.dta_diff_gain = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DTA_DIFF_GAIN))->GetScrollPos();

    // Thresholds & Mix
    m_strDctr.ctr_pxl_thr = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CTR_PXL_THR))->GetScrollPos();
    m_strDctr.ctr_var_thr = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CTR_VAR_THR))->GetScrollPos();
    m_strDctr.med_mix_th1 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MED_MIX_TH1))->GetScrollPos();
    m_strDctr.med_mix_th2 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MED_MIX_TH2))->GetScrollPos();

    // Iteration & Flat/Glow Detection
    m_strDctr.idiff_acc_gain = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_IDIFF_ACC_GAIN))->GetScrollPos();
    m_strDctr.gflat_cnt_gain = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GFLAT_CNT_GAIN))->GetScrollPos();
    m_strDctr.med_iter = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MED_ITER))->GetScrollPos();
    m_strDctr.med_flat_th = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MED_FLAT_TH))->GetScrollPos();
    m_strDctr.med_glow_th = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MED_GLOW_TH))->GetScrollPos();
    m_strDctr.med_ghigh_th = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MED_GHIGH_TH))->GetScrollPos();

    // Coring & Sobel
    m_strDctr.intp_cor_th = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_INTP_COR_TH))->GetScrollPos();
    m_strDctr.mmdiff_cor_th = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MMDIFF_COR_TH))->GetScrollPos();
    m_strDctr.coring_gain_mmdiff = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CORING_GAIN_MMDIFF))->GetScrollPos();
    m_strDctr.coring_gain_luma = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CORING_GAIN_LUMA))->GetScrollPos();
    m_strDctr.sobel_th1 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SOBEL_TH1))->GetScrollPos();
    m_strDctr.sobel_th2 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SOBEL_TH2))->GetScrollPos();

    // Scene & Edge Count
    m_strDctr.scn_stb_th = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SCN_STB_TH))->GetScrollPos();
    m_strDctr.scn_cnt_mode = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SCN_CNT_MODE))->GetScrollPos();
    m_strDctr.edge_cnt_th1 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_EDGE_CNT_TH1))->GetScrollPos();
    m_strDctr.edge_cnt_th2 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_EDGE_CNT_TH2))->GetScrollPos();
    m_strDctr.glow_cnt_th = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_GLOW_CNT_TH))->GetScrollPos();

    // Bi-Diff & Mapping
    m_strDctr.avg_bi_diff_th = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_AVG_BI_DIFF_TH))->GetScrollPos();
    m_strDctr.bi_diff_ubnd = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BI_DIFF_UBND))->GetScrollPos();
    m_strDctr.bi_diff_map_gain1 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BI_DIFF_MAP_GAIN1))->GetScrollPos();
    m_strDctr.bi_diff_map_gain2 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BI_DIFF_MAP_GAIN2))->GetScrollPos();

    // Other Params
    m_strDctr.coring_var_pen = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CORING_VAR_PEN))->GetScrollPos();
    m_strDctr.map_flat_th = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MAP_FLAT_TH))->GetScrollPos();
    m_strDctr.coring_slope = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CORING_SLOPE))->GetScrollPos();
    m_strDctr.cnt_flat_th = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CNT_FLAG_TH))->GetScrollPos(); // 注意：IDC_SCROLLBAR_CNT_FLAG_TH 对应 cnt_flat_th

    // 3. 获取当前选中曲线的配置参数 (Gain1, Gain2, Th1, Th2, Slope)
    int nCurveIdx = m_cmbCurveType.GetCurSel();
    if (nCurveIdx >= 0 && nCurveIdx < 9) {
        auto& cfg = m_strCuvreConfig[nCurveIdx];
        
        cfg.gain1 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEC_GAIN1))->GetScrollPos();
        cfg.gain2 = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEC_GAIN2))->GetScrollPos();
        cfg.th1   = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEC_TH1))->GetScrollPos();
        cfg.th2   = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEC_TH2))->GetScrollPos();
        cfg.slope = ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEC_SLOPE))->GetScrollPos();

        // 可选：根据获取到的值重新计算 slope 以确保一致性，或者直接使用 UI 上的 slope 值
        // cfg.slope = GetSlope(cfg.gain1, cfg.gain2, cfg.th1, cfg.th2);
    }
    if (m_pXmlData != NULL) {
        DctrToMode(&m_pXmlData->structDec[m_cmbWeightLevel.GetCurSel()][m_cmbTableIdx.GetCurSel()].structDctr, &m_strDctr);
        m_pXmlData->structDec[m_cmbWeightLevel.GetCurSel()][m_cmbTableIdx.GetCurSel()].structGeneral.reg_dpy_dctr_en = m_strDctr.en;
        m_pXmlData->structDec[m_cmbWeightLevel.GetCurSel()][m_cmbTableIdx.GetCurSel()].structGeneral.reg_dpy_dctr_dbg = m_strDctr.dbg;
    }

}
void CDecontourDlg::UpdateDctrFromCurveConfig()
{
    m_strDctr.en = ((CButton*)GetDlgItem(IDC_CHECK_DCTR_ENABLE))->GetCheck();
    m_strDctr.dbg = m_cmbDpyDctrDbg.GetCurSel();
    int nCurveType = m_cmbCurveType.GetCurSel();

    // 获取当前配置组的引用，方便书写
    // 假设 m_strCuvreConfig 是成员变量: CURVE_CONFIG m_strCuvreConfig[9];
    auto& cfg = m_strCuvreConfig[nCurveType];
    cfg.slope = GetSlope(cfg.gain1,cfg.gain2,cfg.th1,cfg.th2);
    switch (nCurveType)
    {
    case 0: // mix_curve
        m_strDctr.mix_gain1 = cfg.gain1;
        m_strDctr.mix_gain2 = cfg.gain2;
        m_strDctr.mix_slope = cfg.slope;
        m_strDctr.mix_th1 = cfg.th1;
        break;
    case 1: // luma_curve
        m_strDctr.luma_gain1 = cfg.gain1;
        m_strDctr.luma_gain2 = cfg.gain2;
        m_strDctr.luma_slope = cfg.slope;
        m_strDctr.luma_th1 = cfg.th1;
        break;
    case 2: // global_curve
        m_strDctr.global_gain1 = cfg.gain1;
        m_strDctr.global_gain2 = cfg.gain2;
        m_strDctr.global_slope = cfg.slope;
        m_strDctr.global_th1 = cfg.th1;
        break;
    case 3: // iter_curve
        m_strDctr.iter_gain1 = cfg.gain1;
        m_strDctr.iter_gain2 = cfg.gain2;
        m_strDctr.iter_slope = cfg.slope;
        m_strDctr.iter_th1 = cfg.th1;
        break;
    case 4: // coring_curve
        m_strDctr.coring_gain1 = cfg.gain1;
        m_strDctr.coring_gain2 = cfg.gain2;
        m_strDctr.coring_slope = cfg.slope;
        m_strDctr.coring_th1 = cfg.th1;
        break;
    case 5: // grid_coring_curve
        m_strDctr.grid_coring_gain1 = cfg.gain1;
        m_strDctr.grid_coring_gain2 = cfg.gain2;
        m_strDctr.grid_coring_slope = cfg.slope;
        m_strDctr.grid_coring_th1 = cfg.th1;
        break;
    case 6: // grid_curve
        m_strDctr.grid_gain1 = cfg.gain1;
        m_strDctr.grid_gain2 = cfg.gain2;
        m_strDctr.grid_slope = cfg.slope;
        m_strDctr.grid_th1 = cfg.th1;
        break;
    case 7: // diff_adap_curve
        m_strDctr.bi_diff_adap_gain1 = cfg.gain1;
        m_strDctr.bi_diff_adap_gain2 = cfg.gain2;
        m_strDctr.bi_diff_adap_slope = cfg.slope;
        m_strDctr.bi_diff_adap_th1 = cfg.th1;
        break;
    case 8: // diff_mot_curve
        m_strDctr.bi_diff_mot_gain1 = cfg.gain1;
        m_strDctr.bi_diff_mot_gain2 = cfg.gain2;
        m_strDctr.bi_diff_mot_slope = cfg.slope;
        m_strDctr.bi_diff_mot_th1 = cfg.th1;
        break;
    default:
        break;
    }
}

void CDecontourDlg::UpdateCurveConfig() {
    int nCurveType = m_cmbCurveType.GetCurSel();
    for (int i = 0;i<9;i++) {
        switch (i)
        {
        case 0:
            m_strCuvreConfig[i].gain1 = m_strDctr.mix_gain1;
            m_strCuvreConfig[i].gain2 = m_strDctr.mix_gain2;
            m_strCuvreConfig[i].slope = m_strDctr.mix_slope;
            m_strCuvreConfig[i].th1 = m_strDctr.mix_th1;
            
            break;
        case 1:
            m_strCuvreConfig[i].gain1 = m_strDctr.luma_gain1;
            m_strCuvreConfig[i].gain2 = m_strDctr.luma_gain2;
            m_strCuvreConfig[i].slope = m_strDctr.luma_slope;
            m_strCuvreConfig[i].th1 = m_strDctr.luma_th1;
            break;
        case 2:
            m_strCuvreConfig[i].gain1 = m_strDctr.global_gain1;
            m_strCuvreConfig[i].gain2 = m_strDctr.global_gain2;
            m_strCuvreConfig[i].slope = m_strDctr.global_slope;
            m_strCuvreConfig[i].th1 = m_strDctr.global_th1;
            break;
        case 3:
            m_strCuvreConfig[i].gain1 = m_strDctr.iter_gain1;
            m_strCuvreConfig[i].gain2 = m_strDctr.iter_gain2;
            m_strCuvreConfig[i].slope = m_strDctr.iter_slope;
            m_strCuvreConfig[i].th1 = m_strDctr.iter_th1;
            break;
        case 4:
            m_strCuvreConfig[i].gain1 = m_strDctr.coring_gain1;
            m_strCuvreConfig[i].gain2 = m_strDctr.coring_gain2;
            m_strCuvreConfig[i].slope = m_strDctr.coring_slope;
            m_strCuvreConfig[i].th1 = m_strDctr.coring_th1;
            break;
        case 5:
            m_strCuvreConfig[i].gain1 = m_strDctr.grid_coring_gain1;
            m_strCuvreConfig[i].gain2 = m_strDctr.grid_coring_gain2;
            m_strCuvreConfig[i].slope = m_strDctr.grid_coring_slope;
            m_strCuvreConfig[i].th1 = m_strDctr.grid_coring_th1;
            break;
        case 6:
            m_strCuvreConfig[i].gain1 = m_strDctr.grid_gain1;
            m_strCuvreConfig[i].gain2 = m_strDctr.grid_gain2;
            m_strCuvreConfig[i].slope = m_strDctr.grid_slope;
            m_strCuvreConfig[i].th1 = m_strDctr.grid_th1;
            break;
        case 7:
            m_strCuvreConfig[i].gain1 = m_strDctr.bi_diff_adap_gain1;
            m_strCuvreConfig[i].gain2 = m_strDctr.bi_diff_adap_gain2;
            m_strCuvreConfig[i].slope = m_strDctr.bi_diff_adap_slope;
            m_strCuvreConfig[i].th1 = m_strDctr.bi_diff_adap_th1;
            break;
        case 8:
            m_strCuvreConfig[i].gain1 = m_strDctr.bi_diff_mot_gain1;
            m_strCuvreConfig[i].gain2 = m_strDctr.bi_diff_mot_gain2;
            m_strCuvreConfig[i].slope = m_strDctr.bi_diff_mot_slope;
            m_strCuvreConfig[i].th1 = m_strDctr.bi_diff_mot_th1;
            break;
        }
        m_strCuvreConfig[i].th2 = GetTh2(m_strCuvreConfig[i].gain1, m_strCuvreConfig[i].gain2, m_strCuvreConfig[i].th1, m_strCuvreConfig[i].slope);
    }

}

void CDecontourDlg::SetDlgItem()
{

    ((CButton*)GetDlgItem(IDC_CHECK_DCTR_ENABLE))->SetCheck(m_strDctr.en);
    m_cmbDpyDctrDbg.SetCurSel(m_strDctr.dbg);

    // 定义宏以简化代码：设置 Edit 控件文本并同步更新 ScrollBar 位置（可选）
#define SET_EDIT_AND_SCROLL(id_edit, id_scroll, member) \
        do { \
            SetDlgItemInt(id_edit, m_strDctr.member); \
            CScrollBar* pScroll = (CScrollBar*)GetDlgItem(id_scroll); \
            if (pScroll) pScroll->SetScrollPos(m_strDctr.member); \
        } while(0)

    // 1. 基础与差异增益参数
    SET_EDIT_AND_SCROLL(IDC_EDIT_LEVEL_IDX, IDC_SCROLLBAR_LEVEL_IDX, level_idx);
    SET_EDIT_AND_SCROLL(IDC_EDIT_INTP_DIFF_GAIN, IDC_SCROLLBAR_INTP_DIFF_GAIN, intp_diff_gain);
    SET_EDIT_AND_SCROLL(IDC_EDIT_GRID_DIFF_GAIN, IDC_SCROLLBAR_GRID_DIFF_GAIN, grid_diff_gain);
    SET_EDIT_AND_SCROLL(IDC_EDIT_PIXL_DIFF_GAIN, IDC_SCROLLBAR_PIXL_DIFF_GAIN, pixl_diff_gain);
    SET_EDIT_AND_SCROLL(IDC_EDIT_CTR_DIFF_GAIN, IDC_SCROLLBAR_CTR_DIFF_GAIN, ctr_diff_gain);
    SET_EDIT_AND_SCROLL(IDC_EDIT_DTA_DIFF_GAIN, IDC_SCROLLBAR_DTA_DIFF_GAIN, dta_diff_gain);

    // 2. 阈值与混合参数
    SET_EDIT_AND_SCROLL(IDC_EDIT_CTR_PXL_THR, IDC_SCROLLBAR_CTR_PXL_THR, ctr_pxl_thr);
    SET_EDIT_AND_SCROLL(IDC_EDIT_CTR_VAR_THR, IDC_SCROLLBAR_CTR_VAR_THR, ctr_var_thr);
    SET_EDIT_AND_SCROLL(IDC_EDIT_MED_MIX_TH1, IDC_SCROLLBAR_MED_MIX_TH1, med_mix_th1);
    SET_EDIT_AND_SCROLL(IDC_EDIT_MED_MIX_TH2, IDC_SCROLLBAR_MED_MIX_TH2, med_mix_th2);

    // 3. 迭代与平坦/发光检测
    SET_EDIT_AND_SCROLL(IDC_EDIT_IDIFF_ACC_GAIN, IDC_SCROLLBAR_IDIFF_ACC_GAIN, idiff_acc_gain);
    SET_EDIT_AND_SCROLL(IDC_EDIT_GFLAT_CNT_GAIN, IDC_SCROLLBAR_GFLAT_CNT_GAIN, gflat_cnt_gain);
    SET_EDIT_AND_SCROLL(IDC_EDIT_MED_ITER, IDC_SCROLLBAR_MED_ITER, med_iter);
    SET_EDIT_AND_SCROLL(IDC_EDIT_MED_FLAT_TH, IDC_SCROLLBAR_MED_FLAT_TH, med_flat_th);
    SET_EDIT_AND_SCROLL(IDC_EDIT_MED_GLOW_TH, IDC_SCROLLBAR_MED_GLOW_TH, med_glow_th);
    SET_EDIT_AND_SCROLL(IDC_EDIT_MED_GHIGH_TH, IDC_SCROLLBAR_MED_GHIGH_TH, med_ghigh_th);

    // 4. Coring 与 Sobel 参数
    SET_EDIT_AND_SCROLL(IDC_EDIT_INTP_COR_TH, IDC_SCROLLBAR_INTP_COR_TH, intp_cor_th);
    SET_EDIT_AND_SCROLL(IDC_EDIT_MMDIFF_COR_TH, IDC_SCROLLBAR_MMDIFF_COR_TH, mmdiff_cor_th);
    SET_EDIT_AND_SCROLL(IDC_EDIT_CORING_GAIN_MMDIFF, IDC_SCROLLBAR_CORING_GAIN_MMDIFF, coring_gain_mmdiff);
    SET_EDIT_AND_SCROLL(IDC_EDIT_CORING_GAIN_LUMA, IDC_SCROLLBAR_CORING_GAIN_LUMA, coring_gain_luma);
    SET_EDIT_AND_SCROLL(IDC_EDIT_SOBEL_TH1, IDC_SCROLLBAR_SOBEL_TH1, sobel_th1);
    SET_EDIT_AND_SCROLL(IDC_EDIT_SOBEL_TH2, IDC_SCROLLBAR_SOBEL_TH2, sobel_th2);

    // 5. 场景与边缘计数
    SET_EDIT_AND_SCROLL(IDC_EDIT_SCN_STB_TH, IDC_SCROLLBAR_SCN_STB_TH, scn_stb_th);
    SET_EDIT_AND_SCROLL(IDC_EDIT_SCN_CNT_MODE, IDC_SCROLLBAR_SCN_CNT_MODE, scn_cnt_mode);
    SET_EDIT_AND_SCROLL(IDC_EDIT_EDGE_CNT_TH1, IDC_SCROLLBAR_EDGE_CNT_TH1, edge_cnt_th1);
    SET_EDIT_AND_SCROLL(IDC_EDIT_EDGE_CNT_TH2, IDC_SCROLLBAR_EDGE_CNT_TH2, edge_cnt_th2);
    SET_EDIT_AND_SCROLL(IDC_EDIT_GLOW_CNT_TH, IDC_SCROLLBAR_GLOW_CNT_TH, glow_cnt_th);

    // 6. 双向差分与映射
    SET_EDIT_AND_SCROLL(IDC_EDIT_AVG_BI_DIFF_TH, IDC_SCROLLBAR_AVG_BI_DIFF_TH, avg_bi_diff_th);
    SET_EDIT_AND_SCROLL(IDC_EDIT_BI_DIFF_UBND, IDC_SCROLLBAR_BI_DIFF_UBND, bi_diff_ubnd);
    SET_EDIT_AND_SCROLL(IDC_EDIT_BI_DIFF_MAP_GAIN1, IDC_SCROLLBAR_BI_DIFF_MAP_GAIN1, bi_diff_map_gain1);
    SET_EDIT_AND_SCROLL(IDC_EDIT_BI_DIFF_MAP_GAIN2, IDC_SCROLLBAR_BI_DIFF_MAP_GAIN2, bi_diff_map_gain2);

    // 7. 其他参数
    SET_EDIT_AND_SCROLL(IDC_EDIT_CORING_VAR_PEN, IDC_SCROLLBAR_CORING_VAR_PEN, coring_var_pen);
    SET_EDIT_AND_SCROLL(IDC_EDIT_MAP_FLAT_TH, IDC_SCROLLBAR_MAP_FLAT_TH, map_flat_th);
    SET_EDIT_AND_SCROLL(IDC_EDIT_CORING_SLOPE, IDC_SCROLLBAR_CORING_SLOPE, coring_slope);
    SET_EDIT_AND_SCROLL(IDC_EDIT_CNT_FLAG_TH, IDC_SCROLLBAR_CNT_FLAG_TH, cnt_flat_th); // 注意：OnHScroll中映射的是 cnt_flat_th
    SET_EDIT_AND_SCROLL(IDC_EDIT_DEC_TH1, IDC_SCROLLBAR_DEC_TH1, coring_th1);

    SetDlgItemInt(IDC_EDIT_DEC_TH1, m_strCuvreConfig[m_cmbCurveType.GetCurSel()].th1);
    SetDlgItemInt(IDC_EDIT_DEC_TH2, m_strCuvreConfig[m_cmbCurveType.GetCurSel()].th2);
    SetDlgItemInt(IDC_EDIT_DEC_GAIN1, m_strCuvreConfig[m_cmbCurveType.GetCurSel()].gain1);
    SetDlgItemInt(IDC_EDIT_DEC_GAIN2, m_strCuvreConfig[m_cmbCurveType.GetCurSel()].gain2);
    SetDlgItemInt(IDC_EDIT_DEC_SLOPE, m_strCuvreConfig[m_cmbCurveType.GetCurSel()].slope);
    ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEC_GAIN1))->SetScrollPos(m_strCuvreConfig[m_cmbCurveType.GetCurSel()].gain1);
    ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEC_GAIN2))->SetScrollPos(m_strCuvreConfig[m_cmbCurveType.GetCurSel()].gain2);
    ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEC_TH1))->SetScrollPos(m_strCuvreConfig[m_cmbCurveType.GetCurSel()].th1);
    ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEC_TH2))->SetScrollPos(m_strCuvreConfig[m_cmbCurveType.GetCurSel()].th2);
    ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEC_SLOPE))->SetScrollPos(m_strCuvreConfig[m_cmbCurveType.GetCurSel()].slope);

#undef SET_EDIT_AND_SCROLL
}

void CDecontourDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    int iID = pScrollBar->GetDlgCtrlID();

    // 获取当前滚动范围和位置
    SCROLLINFO si = { 0 };
    si.cbSize = sizeof(SCROLLINFO);
    si.fMask = SIF_TRACKPOS | SIF_POS | SIF_RANGE;
    pScrollBar->GetScrollInfo(&si);

    int iPos = si.nPos;          // 当前位置
    int iMin = si.nMin;          // 最小值
    int iMax = si.nMax;          // 最大值
    int iStep = 1;               // 步进值（可以根据需要调整）
    int iPageStep = 10;          // 页步进值（可以根据需要调整）

    switch (nSBCode)
    {
    case SB_LINERIGHT:           // 点击右箭头，步进+1
        iPos += iStep;
        break;

    case SB_LINELEFT:            // 点击左箭头，步进-1
        iPos -= iStep;
        break;

    case SB_PAGERIGHT:           // 点击滑块右侧空白，页步进+
        iPos += iPageStep;
        break;

    case SB_PAGELEFT:            // 点击滑块左侧空白，页步进-
        iPos -= iPageStep;
        break;

    case SB_THUMBTRACK:          // 拖拽滑块，使用SCROLLINFO中的跟踪位置
        // 关键修复：使用si.nTrackPos而不是nPos，避免short溢出问题
        iPos = si.nTrackPos;
        break;

    case SB_THUMBPOSITION:       // 拖拽结束，使用最终位置
        iPos = si.nPos;
        break;

    case SB_ENDSCROLL:           // 滚动结束，不处理
        return;

    default:
        break;
    }

    // 边界检查，确保位置在有效范围内

    // 设置新的滚动位置
    pScrollBar->SetScrollPos(iPos);

    // 获取设置后的实际位置（可选，用于调试）
    int nValue = pScrollBar->GetScrollPos();

    // 更新对应的EDIT控件
    UINT nEditID = 0;
    switch (iID)
    {
    case IDC_SCROLLBAR_LEVEL_IDX:
        nEditID = IDC_EDIT_LEVEL_IDX;
        m_strDctr.level_idx = nValue;
        break;
    case IDC_SCROLLBAR_INTP_DIFF_GAIN:
        nEditID = IDC_EDIT_INTP_DIFF_GAIN;
        m_strDctr.intp_diff_gain = nValue;
        break;
    case IDC_SCROLLBAR_GRID_DIFF_GAIN:
        nEditID = IDC_EDIT_GRID_DIFF_GAIN;
        m_strDctr.grid_diff_gain = nValue;
        break;
    case IDC_SCROLLBAR_PIXL_DIFF_GAIN:
        nEditID = IDC_EDIT_PIXL_DIFF_GAIN;
        m_strDctr.pixl_diff_gain = nValue;
        break;
    case IDC_SCROLLBAR_CTR_DIFF_GAIN:
        nEditID = IDC_EDIT_CTR_DIFF_GAIN;
        m_strDctr.ctr_diff_gain = nValue;
        break;
    case IDC_SCROLLBAR_DTA_DIFF_GAIN:
        nEditID = IDC_EDIT_DTA_DIFF_GAIN;
        m_strDctr.dta_diff_gain = nValue;
        break;
    case IDC_SCROLLBAR_CTR_PXL_THR:
        nEditID = IDC_EDIT_CTR_PXL_THR;
        m_strDctr.ctr_pxl_thr = nValue;
        break;
    case IDC_SCROLLBAR_CTR_VAR_THR:
        nEditID = IDC_EDIT_CTR_VAR_THR;
        m_strDctr.ctr_var_thr = nValue;
        break;
    case IDC_SCROLLBAR_MED_MIX_TH1:
        nEditID = IDC_EDIT_MED_MIX_TH1;
        m_strDctr.med_mix_th1 = nValue;
        break;
    case IDC_SCROLLBAR_MED_MIX_TH2:
        nEditID = IDC_EDIT_MED_MIX_TH2;
        m_strDctr.med_mix_th2 = nValue;
        break;
    case IDC_SCROLLBAR_IDIFF_ACC_GAIN:
        nEditID = IDC_EDIT_IDIFF_ACC_GAIN;
        m_strDctr.idiff_acc_gain = nValue;
        break;
    case IDC_SCROLLBAR_GFLAT_CNT_GAIN:
        nEditID = IDC_EDIT_GFLAT_CNT_GAIN;
        m_strDctr.gflat_cnt_gain = nValue;
        break;
    case IDC_SCROLLBAR_MED_ITER:
        nEditID = IDC_EDIT_MED_ITER;
        m_strDctr.med_iter = nValue;
        break;
    case IDC_SCROLLBAR_MED_FLAT_TH:
        nEditID = IDC_EDIT_MED_FLAT_TH;
        m_strDctr.med_flat_th = nValue;
        break;
    case IDC_SCROLLBAR_MED_GLOW_TH:
        nEditID = IDC_EDIT_MED_GLOW_TH;
        m_strDctr.med_glow_th = nValue;
        break;
    case IDC_SCROLLBAR_MED_GHIGH_TH:
        nEditID = IDC_EDIT_MED_GHIGH_TH;
        m_strDctr.med_ghigh_th = nValue;
        break;
    case IDC_SCROLLBAR_INTP_COR_TH:
        nEditID = IDC_EDIT_INTP_COR_TH;
        m_strDctr.intp_cor_th = nValue;
        break;
    case IDC_SCROLLBAR_MMDIFF_COR_TH:
        nEditID = IDC_EDIT_MMDIFF_COR_TH;
        m_strDctr.mmdiff_cor_th = nValue;
        break;
    case IDC_SCROLLBAR_CORING_GAIN_MMDIFF:
        nEditID = IDC_EDIT_CORING_GAIN_MMDIFF;
        m_strDctr.coring_gain_mmdiff = nValue;
        break;
    case IDC_SCROLLBAR_CORING_GAIN_LUMA:
        nEditID = IDC_EDIT_CORING_GAIN_LUMA;
        m_strDctr.coring_gain_luma = nValue;
        break;
    case IDC_SCROLLBAR_SOBEL_TH1:
        nEditID = IDC_EDIT_SOBEL_TH1;
        m_strDctr.sobel_th1 = nValue;
        break;
    case IDC_SCROLLBAR_SOBEL_TH2:
        nEditID = IDC_EDIT_SOBEL_TH2;
        m_strDctr.sobel_th2 = nValue;
        break;
    case IDC_SCROLLBAR_SCN_STB_TH:
        nEditID = IDC_EDIT_SCN_STB_TH;
        m_strDctr.scn_stb_th = nValue;
        break;
    case IDC_SCROLLBAR_SCN_CNT_MODE:
        nEditID = IDC_EDIT_SCN_CNT_MODE;
        m_strDctr.scn_cnt_mode = nValue;
        break;
    case IDC_SCROLLBAR_EDGE_CNT_TH1:
        nEditID = IDC_EDIT_EDGE_CNT_TH1;
        m_strDctr.edge_cnt_th1 = nValue;
        break;
    case IDC_SCROLLBAR_EDGE_CNT_TH2:
        nEditID = IDC_EDIT_EDGE_CNT_TH2;
        m_strDctr.edge_cnt_th2 = nValue;
        break;
    case IDC_SCROLLBAR_GLOW_CNT_TH:
        nEditID = IDC_EDIT_GLOW_CNT_TH;
        m_strDctr.glow_cnt_th = nValue;
        break;
    case IDC_SCROLLBAR_AVG_BI_DIFF_TH:
        nEditID = IDC_EDIT_AVG_BI_DIFF_TH;
        m_strDctr.avg_bi_diff_th = nValue;
        break;
    case IDC_SCROLLBAR_BI_DIFF_UBND:
        nEditID = IDC_EDIT_BI_DIFF_UBND;
        m_strDctr.bi_diff_ubnd = nValue;
        break;
    case IDC_SCROLLBAR_BI_DIFF_MAP_GAIN1:
        nEditID = IDC_EDIT_BI_DIFF_MAP_GAIN1;
        m_strDctr.bi_diff_map_gain1 = nValue;
        break;
    case IDC_SCROLLBAR_BI_DIFF_MAP_GAIN2:
        nEditID = IDC_EDIT_BI_DIFF_MAP_GAIN2;
        m_strDctr.bi_diff_map_gain2 = nValue;
        break;
    case IDC_SCROLLBAR_CORING_VAR_PEN:
        nEditID = IDC_EDIT_CORING_VAR_PEN;
        m_strDctr.coring_var_pen = nValue;
        break;
    case IDC_SCROLLBAR_MAP_FLAT_TH:
        nEditID = IDC_EDIT_MAP_FLAT_TH;
        m_strDctr.map_flat_th = nValue;
        break;
    case IDC_SCROLLBAR_CORING_SLOPE:
        nEditID = IDC_EDIT_CORING_SLOPE;
        m_strDctr.coring_slope = nValue;
        break;
    case IDC_SCROLLBAR_CNT_FLAG_TH:
        nEditID = IDC_EDIT_CNT_FLAG_TH;
        m_strDctr.cnt_flat_th = nValue;
        break;
    case IDC_SCROLLBAR_DEC_TH1:
        nEditID = IDC_EDIT_DEC_TH1;

       
  
        m_strCuvreConfig[m_cmbCurveType.GetCurSel()].th1 = nValue;
        break;
    case IDC_SCROLLBAR_DEC_TH2:
        nEditID = IDC_EDIT_DEC_TH2;


       m_strCuvreConfig[m_cmbCurveType.GetCurSel()].th2 = nValue;
        break;
    case IDC_SCROLLBAR_DEC_GAIN1:
        nEditID = IDC_EDIT_DEC_GAIN1;


        m_strCuvreConfig[m_cmbCurveType.GetCurSel()].gain1 = nValue;
        break;
    case IDC_SCROLLBAR_DEC_GAIN2:
        nEditID = IDC_EDIT_DEC_GAIN2;

    
        m_strCuvreConfig[m_cmbCurveType.GetCurSel()].gain2 = nValue;
        break;

    default:
        return;
    }
	char szText[32];
	sprintf(szText, "%d", nValue);
    // 更新EDIT控件显示
    if (nEditID) {
        SetDlgItemText(nEditID, szText);
    }
    if (iID == IDC_SCROLLBAR_DEC_TH1 || iID == IDC_SCROLLBAR_DEC_TH2 ||
        iID == IDC_SCROLLBAR_DEC_GAIN1 || iID == IDC_SCROLLBAR_DEC_GAIN2)
        UpdateDctrFromCurveConfig();
    UpdateUI();
    SaveTable();
    CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CDecontourDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 在此处添加消息处理程序代码
	// 不为绘图消息调用 CDialog::OnPaint()
    ComputeData();
    DrawCurve();
}


void CDecontourDlg::OnCbnSelchangeComboCurveType()
{
    // TODO: 在此添加控件通知处理程序代码
    UpdateCurveConfig();
    ComputeData();
    SetDlgItem();
    DrawCurve();
}


void CDecontourDlg::OnBnClickedCheckDctrEnable()
{
    m_strDctr.en = ((CButton*)GetDlgItem(IDC_CHECK_DCTR_ENABLE))->GetCheck();
    SaveTable();
}


void CDecontourDlg::OnBnClickedCheckDbg()
{
    m_strDctr.dbg = ((CButton*)GetDlgItem(IDC_CHECK_DBG))->GetCheck();
}


void CDecontourDlg::OnCbnSelchangeComboNrSrcIndex()
{
    m_nTableIdx = m_cmbTableIdx.GetCurSel();
    LoadTable();
}


void CDecontourDlg::OnCbnSelchangeComboNrSrc()
{

    if (m_pXmlData != NULL) {
        SetDlgItemInt(IDC_EDIT_SRC_INDEX, m_pXmlData->map_item[m_cmbSource.GetCurSel()].value);
    }
   
}

// ========== 转换函数 ==========

/**
 * 将 32 位硬件寄存器结构体 转换 为 8/16 位紧凑结构体
 * @param dst 目标 DCTR_DATA 指针
 * @param src 源 MODE_DCTR 指针
 */
void CDecontourDlg::ModeToDctr(DCTR_DATA* dst, const MODE_DCTR* src) {
    // 前三个字段 level_idx, dbg, en 在 MODE_DCTR 中没有？假设从寄存器某处来，此处只映射同名或近似的
    // 如果你的硬件没有这些字段，dst 中需要单独赋值，这里只映射存在的参数

    dst->intp_diff_gain = (uint08_t)src->reg_dpy_dctr_intp_diff_gain;
    dst->grid_diff_gain = (uint08_t)src->reg_dpy_dctr_grid_diff_gain;
    dst->pixl_diff_gain = (uint08_t)src->reg_dpy_dctr_pixl_diff_gain;
    dst->ctr_diff_gain = (uint08_t)src->reg_dpy_dctr_ctr_diff_gain;
    dst->dta_diff_gain = (uint08_t)src->reg_dpy_dctr_dta_diff_gain;
    dst->ctr_pxl_thr = (uint08_t)src->reg_dpy_dctr_ctr_pxl_thr;
    dst->ctr_var_thr = (uint08_t)src->reg_dpy_dctr_ctr_var_thr;
    dst->mix_th1 = (uint08_t)src->reg_dpy_dctr_mix_th1;
    dst->mix_gain1 = (uint08_t)src->reg_dpy_dctr_mix_gain1;
    dst->mix_gain2 = (uint08_t)src->reg_dpy_dctr_mix_gain2;
    dst->luma_slope = (uint16_t)src->reg_dpy_dctr_luma_slope;
    dst->mix_slope = (uint16_t)src->reg_dpy_dctr_mix_slope;
    dst->luma_th1 = (uint08_t)src->reg_dpy_dctr_luma_th1;
    dst->luma_gain1 = (uint08_t)src->reg_dpy_dctr_luma_gain1;
    dst->luma_gain2 = (uint08_t)src->reg_dpy_dctr_luma_gain2;
    dst->global_th1 = (uint08_t)src->reg_dpy_dctr_global_th1;
    dst->global_gain1 = (uint08_t)src->reg_dpy_dctr_global_gain1;
    dst->global_gain2 = (uint08_t)src->reg_dpy_dctr_global_gain2;
    dst->global_slope = (uint16_t)src->reg_dpy_dctr_global_slope;
    dst->iter_slope = (uint16_t)src->reg_dpy_dctr_iter_slope;
    dst->iter_th1 = (uint08_t)src->reg_dpy_dctr_iter_th1;
    dst->iter_gain1 = (uint08_t)src->reg_dpy_dctr_iter_gain1;
    dst->iter_gain2 = (uint08_t)src->reg_dpy_dctr_iter_gain2;
    dst->med_mix_th1 = (uint08_t)src->reg_dpy_dctr_med_mix_th1;
    dst->med_mix_th2 = (uint08_t)src->reg_dpy_dctr_med_mix_th2;
    dst->idiff_acc_gain = (uint08_t)src->reg_dpy_dctr_idiff_acc_gain;
    dst->gflat_cnt_gain = (uint08_t)src->reg_dpy_dctr_gflat_cnt_gain;
    dst->med_iter = (uint08_t)src->reg_dpy_dctr_med_iter;
    dst->coring_th1 = (uint08_t)src->reg_dpy_dctr_coring_th1;
    dst->coring_gain1 = (uint08_t)src->reg_dpy_dctr_coring_gain1;
    dst->coring_gain2 = (uint08_t)src->reg_dpy_dctr_coring_gain2;
    dst->med_flat_th = (uint08_t)src->reg_dpy_dctr_med_flat_th;
    dst->med_glow_th = (uint08_t)src->reg_dpy_dctr_med_glow_th;
    dst->med_ghigh_th = (uint08_t)src->reg_dpy_dctr_med_ghigh_th;
    dst->intp_cor_th = (uint08_t)src->reg_dpy_dctr_intp_cor_th;
    dst->mmdiff_cor_th = (uint08_t)src->reg_dpy_dctr_mmdiff_cor_th;
    dst->coring_gain_mmdiff = (uint08_t)src->reg_dpy_dctr_coring_gain_mmdiff;
    dst->coring_gain_luma = (uint08_t)src->reg_dpy_dctr_coring_gain_luma;
    dst->coring_slope = (uint16_t)src->reg_dpy_dctr_coring_slope;
    dst->grid_slope = (uint16_t)src->reg_dpy_dctr_grid_slope;
    dst->grid_th1 = (uint08_t)src->reg_dpy_dctr_grid_th1;
    dst->grid_gain1 = (uint08_t)src->reg_dpy_dctr_grid_gain1;
    dst->grid_gain2 = (uint08_t)src->reg_dpy_dctr_grid_gain2;
    dst->sobel_th1 = (uint08_t)src->reg_dpy_dctr_sobel_th1;
    dst->sobel_th2 = (uint08_t)src->reg_dpy_dctr_sobel_th2;
    dst->scn_stb_th = (uint16_t)src->reg_dpy_dctr_scn_stb_th;
    dst->scn_cnt_mode = (uint08_t)src->reg_dpy_dctr_scn_cnt_mode;
    dst->edge_cnt_th1 = (uint08_t)src->reg_dpy_dctr_edge_cnt_th1;
    dst->edge_cnt_th2 = (uint08_t)src->reg_dpy_dctr_edge_cnt_th2;
    dst->glow_cnt_th = (uint16_t)src->reg_dpy_dctr_glow_cnt_th;
    dst->grid_coring_slope = (uint16_t)src->reg_dpy_dctr_grid_coring_slope;
    dst->grid_coring_th1 = (uint08_t)src->reg_dpy_dctr_grid_coring_th1;
    dst->grid_coring_gain1 = (uint08_t)src->reg_dpy_dctr_grid_coring_gain1;
    dst->grid_coring_gain2 = (uint08_t)src->reg_dpy_dctr_grid_coring_gain2;
    dst->cnt_flat_th = (uint08_t)src->reg_dpy_dctr_cnt_flat_th;
    dst->map_flat_th = (uint08_t)src->reg_dpy_dctr_map_flat_th;
    dst->avg_bi_diff_th = (uint08_t)src->reg_dpy_dctr_avg_bi_diff_th;
    dst->bi_diff_ubnd = (uint08_t)src->reg_dpy_dctr_bi_diff_ubnd;
    dst->bi_diff_adap_th1 = (uint08_t)src->reg_dpy_dctr_bi_diff_adap_th1;
    dst->bi_diff_adap_gain1 = (uint08_t)src->reg_dpy_dctr_bi_diff_adap_gain1;
    dst->bi_diff_adap_gain2 = (uint08_t)src->reg_dpy_dctr_bi_diff_adap_gain2;
    dst->bi_diff_adap_slope = (uint16_t)src->reg_dpy_dctr_bi_diff_adap_slope;
    dst->bi_diff_map_gain1 = (uint08_t)src->reg_dpy_dctr_bi_diff_map_gain1;
    dst->bi_diff_map_gain2 = (uint08_t)src->reg_dpy_dctr_bi_diff_map_gain2;
    dst->bi_diff_mot_th1 = (uint08_t)src->reg_dpy_dctr_bi_diff_mot_th1;
    dst->bi_diff_mot_gain1 = (uint08_t)src->reg_dpy_dctr_bi_diff_mot_gain1;
    dst->bi_diff_mot_gain2 = (uint08_t)src->reg_dpy_dctr_bi_diff_mot_gain2;
    dst->bi_diff_mot_slope = (uint16_t)src->reg_dpy_dctr_bi_diff_mot_slope;
    dst->coring_var_pen = (uint16_t)src->reg_dpy_dctr_coring_var_pen;
}

/**
 * 将 8/16 位紧凑结构体 转换 为 32 位硬件寄存器结构体
 * @param dst 目标 MODE_DCTR 指针
 * @param src 源 DCTR_DATA 指针
 */
void CDecontourDlg::DctrToMode(MODE_DCTR* dst, const DCTR_DATA* src) {

    dst->reg_dpy_dctr_intp_diff_gain = src->intp_diff_gain;
    dst->reg_dpy_dctr_grid_diff_gain = src->grid_diff_gain;
    dst->reg_dpy_dctr_pixl_diff_gain = src->pixl_diff_gain;
    dst->reg_dpy_dctr_ctr_diff_gain = src->ctr_diff_gain;
    dst->reg_dpy_dctr_dta_diff_gain = src->dta_diff_gain;
    dst->reg_dpy_dctr_ctr_pxl_thr = src->ctr_pxl_thr;
    dst->reg_dpy_dctr_ctr_var_thr = src->ctr_var_thr;
    dst->reg_dpy_dctr_med_iter = src->med_iter;
    dst->reg_dpy_dctr_mix_th1 = src->mix_th1;
    dst->reg_dpy_dctr_mix_gain1 = src->mix_gain1;
    dst->reg_dpy_dctr_mix_gain2 = src->mix_gain2;
    dst->reg_dpy_dctr_mix_slope = src->mix_slope;
    dst->reg_dpy_dctr_luma_th1 = src->luma_th1;
    dst->reg_dpy_dctr_luma_gain1 = src->luma_gain1;
    dst->reg_dpy_dctr_luma_gain2 = src->luma_gain2;
    dst->reg_dpy_dctr_luma_slope = src->luma_slope;
    dst->reg_dpy_dctr_global_th1 = src->global_th1;
    dst->reg_dpy_dctr_global_gain1 = src->global_gain1;
    dst->reg_dpy_dctr_global_gain2 = src->global_gain2;
    dst->reg_dpy_dctr_global_slope = src->global_slope;
    dst->reg_dpy_dctr_iter_th1 = src->iter_th1;
    dst->reg_dpy_dctr_iter_gain1 = src->iter_gain1;
    dst->reg_dpy_dctr_iter_gain2 = src->iter_gain2;
    dst->reg_dpy_dctr_iter_slope = src->iter_slope;
    dst->reg_dpy_dctr_idiff_acc_gain = src->idiff_acc_gain;
    dst->reg_dpy_dctr_gflat_cnt_gain = src->gflat_cnt_gain;
    dst->reg_dpy_dctr_glow_cnt_th = src->glow_cnt_th;
    dst->reg_dpy_dctr_med_flat_th = src->med_flat_th;
    dst->reg_dpy_dctr_med_glow_th = src->med_glow_th;
    dst->reg_dpy_dctr_med_ghigh_th = src->med_ghigh_th;
    dst->reg_dpy_dctr_coring_th1 = src->coring_th1;
    dst->reg_dpy_dctr_coring_gain1 = src->coring_gain1;
    dst->reg_dpy_dctr_coring_gain2 = src->coring_gain2;
    dst->reg_dpy_dctr_coring_slope = src->coring_slope;
    dst->reg_dpy_dctr_grid_coring_th1 = src->grid_coring_th1;
    dst->reg_dpy_dctr_grid_coring_gain1 = src->grid_coring_gain1;
    dst->reg_dpy_dctr_grid_coring_gain2 = src->grid_coring_gain2;
    dst->reg_dpy_dctr_grid_coring_slope = src->grid_coring_slope;
    dst->reg_dpy_dctr_coring_gain_mmdiff = src->coring_gain_mmdiff;
    dst->reg_dpy_dctr_coring_gain_luma = src->coring_gain_luma;
    dst->reg_dpy_dctr_intp_cor_th = src->intp_cor_th;
    dst->reg_dpy_dctr_mmdiff_cor_th = src->mmdiff_cor_th;
    dst->reg_dpy_dctr_grid_th1 = src->grid_th1;
    dst->reg_dpy_dctr_grid_gain1 = src->grid_gain1;
    dst->reg_dpy_dctr_grid_gain2 = src->grid_gain2;
    dst->reg_dpy_dctr_grid_slope = src->grid_slope;
    dst->reg_dpy_dctr_med_mix_th1 = src->med_mix_th1;
    dst->reg_dpy_dctr_med_mix_th2 = src->med_mix_th2;
    dst->reg_dpy_dctr_scn_stb_th = src->scn_stb_th;
    dst->reg_dpy_dctr_scn_cnt_mode = src->scn_cnt_mode;
    dst->reg_dpy_dctr_sobel_th1 = src->sobel_th1;
    dst->reg_dpy_dctr_sobel_th2 = src->sobel_th2;
    dst->reg_dpy_dctr_edge_cnt_th1 = src->edge_cnt_th1;
    dst->reg_dpy_dctr_edge_cnt_th2 = src->edge_cnt_th2;
    dst->reg_dpy_dctr_cnt_flat_th = src->cnt_flat_th;
    dst->reg_dpy_dctr_map_flat_th = src->map_flat_th;
    dst->reg_dpy_dctr_avg_bi_diff_th = src->avg_bi_diff_th;
    dst->reg_dpy_dctr_bi_diff_ubnd = src->bi_diff_ubnd;
    dst->reg_dpy_dctr_bi_diff_adap_th1 = src->bi_diff_adap_th1;
    dst->reg_dpy_dctr_bi_diff_adap_gain1 = src->bi_diff_adap_gain1;
    dst->reg_dpy_dctr_bi_diff_adap_gain2 = src->bi_diff_adap_gain2;
    dst->reg_dpy_dctr_bi_diff_adap_slope = src->bi_diff_adap_slope;
    dst->reg_dpy_dctr_bi_diff_mot_th1 = src->bi_diff_mot_th1;
    dst->reg_dpy_dctr_bi_diff_mot_gain1 = src->bi_diff_mot_gain1;
    dst->reg_dpy_dctr_bi_diff_mot_gain2 = src->bi_diff_mot_gain2;
    dst->reg_dpy_dctr_bi_diff_mot_slope = src->bi_diff_mot_slope;
    dst->reg_dpy_dctr_bi_diff_map_gain1 = src->bi_diff_map_gain1;
    dst->reg_dpy_dctr_bi_diff_map_gain2 = src->bi_diff_map_gain2;
    dst->reg_dpy_dctr_coring_var_pen = src->coring_var_pen;
}
double CDecontourDlg::TransferValue(BOOL bPointToValue, double value)
{
    if (bPointToValue)
    {
        if (value <= X_MAXVAL * 2 / 3)//reduce
        {
            value = value * 3 / 4;
        }
        else//enlarge
        {
            value = value - (X_MAXVAL * 2 / 3);
            value = (X_MAXVAL / 2) + (value * 3 / 2);
        }
    }
    else
    {
        if (value <= X_MAXVAL / 2)//enlarge
        {
            value = value * 4 / 3;
        }
        else//reduce
        {
            value = value - ((X_MAXVAL + 1) / 2);
            value = (X_MAXVAL * 2 / 3) + value * 2 / 3;
        }
    }

    return value;
}
void CDecontourDlg::DrawCurve()
{
    CRect rectPoint;
    CPoint pt;
    DPOINT dptValue;
    int i, j, penStyle, penThin, brushSize, tmpValue;
    double thrVal = 0, facVal = 0;
    COLORREF penColor;
    CMemDCEx MemDC(GetDlgItem(IDC_STATIC_CURVE_DECT), GetSysColor(COLOR_ACTIVEBORDER));
    MemDC.SetCoord(0, 0, X_MAXVAL, X_MAXVAL);
    double yValue[4];
    for (i = 0; i < 4; i++)
    {
        if (m_nSetPtSel == i)
        {
            if (m_bMovePt)
            {
                pt.x = abs(m_ptDropCur.x - m_rectCur.left);
                pt.y = abs(m_ptDropCur.y - m_rectCur.top);
                dptValue = MemDC.PointToValue(pt);
                dptValue.y = TransferValue(TRUE, dptValue.y);
                m_ptCurve[i].y = dptValue.y;
                if (i == 0) {

                }
                if (i > 0)
                    m_ptCurve[i].x = dptValue.x;

                if (i == 1 || i == 0)
                {
                    m_ptCurve[1].y = m_ptCurve[0].y = dptValue.y;
                }
                if (i == 2 || i == 3)
                {
                    m_ptCurve[6].y = m_ptCurve[5].y = dptValue.y;


                }

                //m_pDlgTNR[m_nTNRTabSel].CalcSlope(pTNRSet);
            }
            else
            {
                dptValue.x = (double)m_ptCurve[i].x;
                dptValue.y = (double)m_ptCurve[i].y;
                pt = MemDC.ValueToPoint(dptValue.x, TransferValue(FALSE, dptValue.y));
            }

            pt.Offset(-50, -20);
            if (pt.x < 0) pt.x = 0;
            else if (pt.x + 100 > MemDC.m_rect.right) pt.x = MemDC.m_rect.right - 100;
            if (pt.y < 0) pt.y = 0;
            else if (pt.y + 15 > MemDC.m_rect.bottom) pt.x = MemDC.m_rect.bottom - 15;

            TCHAR szText[30] = _T("");
            CMemDCEx magMemDC(GetDlgItem(IDC_STATIC_CURVE_DECT), CONST_COLOR_Y, CRect(pt, CSize(100, 15)));
            magMemDC.SetAutoBltBack(FALSE);
            magMemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
            if (i == 0)
                sprintf_s(szText, _T("X=%d,Y%d=%d"), 0, i, (DWORD)dptValue.y);
            else
                sprintf_s(szText, _T("X%d=%d,Y%d=%d"), i - 1, (DWORD)dptValue.x, i, (DWORD)dptValue.y);
            magMemDC.DrawColorText(szText, magMemDC.m_rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE, 0);

            BLENDFUNCTION blend;
            blend.BlendOp = AC_SRC_OVER;
            blend.BlendFlags = 0;
            blend.SourceConstantAlpha = 160;
            blend.AlphaFormat = 0;

            AlphaBlend(MemDC.m_hDC, magMemDC.m_rect.left, magMemDC.m_rect.top, magMemDC.m_rect.Width(), magMemDC.m_rect.Height(),
                magMemDC.m_hDC, magMemDC.m_rect.left, magMemDC.m_rect.top, magMemDC.m_rect.Width(), magMemDC.m_rect.Height(), blend);
        }
    }
    {
        penStyle = PS_SOLID;
        penThin = 2;
        brushSize = 3;

        penColor = RGB(145, 44, 238);
        for (j = 0; j < 4; j++)
        {
            yValue[j] = TransferValue(FALSE, m_ptCurve[j].y);

        }
        MemDC.DrawValueColorLine(m_ptCurve[0].x, yValue[0], m_ptCurve[1].x, yValue[1], penStyle, penThin, penColor);
        MemDC.DrawValueColorLine(m_ptCurve[1].x, yValue[1], m_ptCurve[2].x, yValue[2], penStyle, penThin, penColor);
        MemDC.DrawValueColorLine(m_ptCurve[2].x, yValue[2], m_ptCurve[3].x, yValue[3], penStyle, penThin, penColor);



        MemDC.DrawValueColorLine(m_ptCurve[1].x, 0, m_ptCurve[1].x, yValue[1], PS_DOT, 1, 0);

        MemDC.DrawValueColorLine(m_ptCurve[2].x, 0, m_ptCurve[2].x, yValue[2], PS_DOT, 1, 0);

        MemDC.DrawValueColorLine(0, yValue[2], m_ptCurve[2].x, yValue[2], PS_DOT, 1, 0);


        MemDC.DrawValueColorLine(m_ptCurve[3].x, 0, m_ptCurve[3].x, yValue[3], PS_DOT, 1, 0);

        MemDC.DrawValueColorLine(0, yValue[3], m_ptCurve[3].x, yValue[3], PS_DOT, 1, 0);


        //MemDC.DrawValueColorLine(pTNRSet->x[3], 0, pTNRSet->x[3], yValue[3], PS_DOT, 1, 0);

        //MemDC.DrawValueColorLine(pTNRSet->x[4], 0, pTNRSet->x[4], yValue[4], PS_DOT, 1, 0);
        //MemDC.DrawValueColorLine(0, yValue[4], pTNRSet->x[4], yValue[4], PS_DOT, 1, 0);
        for (j = 0; j < 4; j++)
        {
            pt = MemDC.ValueToPoint(m_ptCurve[j].x, yValue[j]);
            if (m_ptCurve[j].x == 0)
                rectPoint = CRect(pt.x, pt.y - brushSize, pt.x + brushSize, pt.y + brushSize);
            else if (yValue[j] == X_MAXVAL)
                rectPoint = CRect(pt.x - brushSize, pt.y, pt.x + brushSize, pt.y + brushSize);
            else
                rectPoint = CRect(pt.x - (brushSize - 1), pt.y - (brushSize - 1), pt.x + (brushSize - 1), pt.y + (brushSize - 1));

            MemDC.FillRectColor(rectPoint, penColor);

        }


    }
}
void  CDecontourDlg::ComputeData() {

    int x0 = m_strCuvreConfig[m_cmbCurveType.GetCurSel()].th1;
    int x1 = m_strCuvreConfig[m_cmbCurveType.GetCurSel()].th2;
    int y0 = m_strCuvreConfig[m_cmbCurveType.GetCurSel()].gain1;
    int y1 = m_strCuvreConfig[m_cmbCurveType.GetCurSel()].gain2;
    m_ptCurve[0].x = 0;
    m_ptCurve[0].y = y0;
    m_ptCurve[1].x = x0;
    m_ptCurve[1].y = y0;
    m_ptCurve[2].x = x1;
    m_ptCurve[2].y = y1;
    m_ptCurve[3].x = 255;
    m_ptCurve[3].y = y1;

}
int CDecontourDlg::ComputeSlope() {
    
    int x0 = m_ptCurve[2].x-m_ptCurve[1].x;
    int y0 = m_ptCurve[1].y-m_ptCurve[2].y;
    if (x0 == 0)
        return 0;
    int t = (y0 * 64) / x0;
    return   t;
}


void CDecontourDlg::OnCbnSelchangeComboDpyDctrDbg()
{
    m_strDctr.dbg = m_cmbDpyDctrDbg.GetCurSel();
    SaveTable();
}


void CDecontourDlg::OnCbnSelchangeComboWeight()
{
    m_nLevelIdx = m_cmbWeightLevel.GetCurSel();
    LoadTable();
}
