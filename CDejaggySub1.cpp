// CDejaggySub1.cpp: 实现文件
//

#include "stdafx.h"
#include "ColorAdjustTool.h"

#include "CDejaggySub1.h"


// CDejaggySub1 对话框

IMPLEMENT_DYNAMIC(CDejaggySub1, CDialog)

CDejaggySub1::CDejaggySub1(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_DJG_SUB1, pParent)
{
	m_strCurveTitle[0] = _T("Projection");	
	m_strCurveTitle[1] = _T("Global Mag");
	m_strCurveTitle[2] = _T("Global Mag Map");
	m_strCurveTitle[3] = _T("Max Gradient");
}

CDejaggySub1::~CDejaggySub1()
{
}

void CDejaggySub1::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_CURVE_TYPE, m_cmbCurveType);
}


BEGIN_MESSAGE_MAP(CDejaggySub1, CDialog)
END_MESSAGE_MAP()


// CDejaggySub1 消息处理程序
