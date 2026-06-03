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
	m_pXmlData = NULL;
}

CDecontourDlg::~CDecontourDlg()
{
	m_pXmlData = NULL;
}

void CDecontourDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_COMBO_CURVE_TYPE, m_cmbCurveType);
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

	ON_BN_CLICKED(IDC_BTN_NR_ImportValue, OnBTNNRImportValue)
	ON_BN_CLICKED(IDC_BTN_NR_ExportValue, OnBTNNRExportValue)
	ON_WM_HSCROLL()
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
	 ImportXml(100);
}
 void CDecontourDlg::ChangeTabSel(int nIndex)
 {

 }
 void CDecontourDlg::CreateSubDlg() 
 {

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
			_tcscat(xmlPath, _T("\\enhance\\decontour.xml"));
			if (FILE* file = fopen(xmlPath, "r")) {
				fclose(file);
			}
			else {
				AfxMessageBox("Get TV decontour XML Failed!");
				return false;
			}
		}
		break;
	}

	if (mXmlHandler.ReadFromFile(xmlPath) < 0) {
		return false;
	}
	m_pXmlData = mXmlHandler.GetData();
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


void CDecontourDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}
