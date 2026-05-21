// CDecontourDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CDecontourDlg.h"


// CDecontourDlg 对话框

IMPLEMENT_DYNAMIC(CDecontourDlg, CDialog)

CDecontourDlg::CDecontourDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_DECONTOUR, pParent)
{

}

CDecontourDlg::~CDecontourDlg()
{
}

void CDecontourDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB_DE_CURVE_NEW, m_tabCurve);
}


BEGIN_MESSAGE_MAP(CDecontourDlg, CDialog)
	ON_BN_CLICKED(IDC_BTN_SET_VALUE, OnSetValue)
	ON_BN_CLICKED(IDC_BTN_GET_VALUE, OnGetValue)
	ON_BN_CLICKED(IDC_BUTTON_NR_READXML, OnReadXml)
	ON_BN_CLICKED(IDC_BUTTON_NR_WRITEXML, OnWriteXml)
	ON_BN_CLICKED(IDC_BTN_APPLY_ALL, OnApplyAll)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO, OnApplyTo)
	ON_BN_CLICKED(IDC_BTN_APPLY_CURRENT, OnApplyCurrent)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_NR_NEW, OnSelchangeTabNrNew)
	ON_BN_CLICKED(IDC_BTB_SET_INDEX, OnSetIndex)
	ON_BN_CLICKED(IDC_RESUME_NRADJUST, OnResumeNradjust)
	ON_BN_CLICKED(IDC_BTN_NR_ImportValue, OnBTNNRImportValue)
	ON_BN_CLICKED(IDC_BTN_NR_ExportValue, OnBTNNRExportValue)
END_MESSAGE_MAP()
 void CDecontourDlg::OnSetValue() 
{
}
 void CDecontourDlg::OnGetValue()
{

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
 void CDecontourDlg::OnSelchangeTabNrNew(NMHDR* pNMHDR, LRESULT* pResult)
{

}
 void CDecontourDlg::OnSetIndex()
{

}
 void CDecontourDlg::OnResumeNradjust()
{

}
 void CDecontourDlg::OnBTNNRExportValue()
{

}
 void CDecontourDlg::OnBTNNRImportValue()
{

}
 void CDecontourDlg::ChangeTabSel(int nIndex)
 {

 }
 void CDecontourDlg::CreateSubDlg() 
 {
	 TCHAR szSubName[9][10] = { "NR", "TNR", "TNR-SNR", "TNRC", "TNRZ", "TNRZC", "SNR1", "SNR2","NM" };
	 //根据szSubName 往m_tabCurve 中添加子窗口
     for (int i = 0; i < 9; i++)
     {
		 m_tabCurve.InsertItem(i, szSubName[i]);
     }
 }
 void CDecontourDlg::InitialValue()
 {

 }
 void CDecontourDlg::GetValue()
 {

 }
 void CDecontourDlg::SetValue()
 {

 }
 void CDecontourDlg::SetDlgItem()
 {

 }
 void CDecontourDlg::ApplyToIndex(int srcIdx, int typeIdx)
 {

 }
 CString CDecontourDlg::GetXmlPath()
 {
	 return "";
 }
 BOOL CDecontourDlg::ImportXml(int nSelection)
 {
	 return true;
 
 }
 BOOL CDecontourDlg::ExportXml()
 {
	 return true;
 }
// CDecontourDlg 消息处理程序


BOOL CDecontourDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  在此添加额外的初始化

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}
