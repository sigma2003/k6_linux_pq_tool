// NoiseMeterDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "NoiseMeterDlg.h"


// NoiseMeterDlg 对话框

IMPLEMENT_DYNAMIC(NoiseMeterDlg, CDialog)

NoiseMeterDlg::NoiseMeterDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(NoiseMeterDlg::IDD, pParent)
{
	
}

NoiseMeterDlg::~NoiseMeterDlg()
{
}

void NoiseMeterDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(NoiseMeterDlg, CDialog)
	ON_BN_CLICKED(IDC_CHECK_NM_EN, &NoiseMeterDlg::OnBnClickedCheck1)
END_MESSAGE_MAP()


// NoiseMeterDlg 消息处理程序


void NoiseMeterDlg::OnBnClickedCheck1()
{
	// TODO: 在此添加控件通知处理程序代码
}
