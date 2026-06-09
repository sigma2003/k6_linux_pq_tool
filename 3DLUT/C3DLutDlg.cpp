// 3dlut\C3DLutDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutDlg.h"


// C3DLutDlg 对话框

IMPLEMENT_DYNAMIC(C3DLutDlg, CDialogEx)

C3DLutDlg::C3DLutDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_LAYOUT_MAIN, pParent)
{

}

C3DLutDlg::~C3DLutDlg()
{
}

void C3DLutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_3DLUT_LAYOUT_MAIN_PICTURECONTROL, m_pictureControlSwitch);
}


BEGIN_MESSAGE_MAP(C3DLutDlg, CDialogEx)
	ON_CBN_SELCHANGE(IDC_COMBO_3DLUT_LAYOUT_MAIN_TYPE, &C3DLutDlg::OnSelchangeCombo3dlutLayoutMainType)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// C3DLutDlg 消息处理程序

BOOL C3DLutDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	// TODO:  在此添加额外的初始化

	OnInitOperation();
	OnInitPageTemplate();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void C3DLutDlg::OnSelchangeCombo3dlutLayoutMainType()
{
	// TODO: 在此添加控件通知处理程序代码
	CComboBox* pComboTableIndex = (CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_LAYOUT_MAIN_TYPE);
	int idx = pComboTableIndex->GetCurSel();

	CString msg;
	msg.Format(_T("%d"), idx);
	AfxMessageBox(msg);
}

void C3DLutDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 在此处添加消息处理程序代码
}

void C3DLutDlg::OnInitOperation()
{
	// 初始化Table Index
	CComboBox* pComboTableIndex = (CComboBox*)GetDlgItem(IDC_COMBO_3DLUT_LAYOUT_MAIN_TYPE);
	CString tabFormat;
	for (int i = 0; i < OPERATION_TABLE_NUM; i++) {
		tabFormat.Format(_T("%d"), i);
		pComboTableIndex->AddString(tabFormat);
	}

	pComboTableIndex->SendMessage(CB_SETMINVISIBLE, OPERATION_TABLE_NUM, 0);

	m_nOperationTableIdx = 0;
	pComboTableIndex->SetCurSel(m_nOperationTableIdx);
}

void C3DLutDlg::OnInitPageTemplate()
{
	// Picture Control绑定界面
	m_page3DLutPageTemplate.Create(IDD_DIALOG_3DLUT_PAGE_TEMPLATE, &m_pictureControlSwitch);

	CRect rect;
	GetDlgItem(IDC_STATIC_3DLUT_LAYOUT_MAIN_PICTURECONTROL)->GetClientRect(&rect);

	m_page3DLutPageTemplate.MoveWindow(&rect);
	m_page3DLutPageTemplate.ShowWindow(SW_SHOW);
}