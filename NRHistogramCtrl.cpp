#include "stdafx.h"
#include "coloradjusttool.h"
#include "NRHistogramCtrl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CNRHistogramCtrl dialog


CNRHistogramCtrl::CNRHistogramCtrl(CWnd* pParent /*=NULL*/)
	: CDialog(CNRHistogramCtrl::IDD, pParent)
{
	InitHistThreshold();
	//{{AFX_DATA_INIT(CNRHistogramCtrl)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CNRHistogramCtrl::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNRHistogramCtrl)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNRHistogramCtrl, CDialog)
	//{{AFX_MSG_MAP(CNRHistogramCtrl)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNRHistogramCtrl message handlers

BOOL CNRHistogramCtrl::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	// TODO: Add your specialized code here and/or call the base class
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	
	switch(wNotify)
	{
		case EN_CHANGE:
		{
			SetThresholdValue(nCtrlID);
			break;
		}
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CNRHistogramCtrl::InitHistThreshold()
{	
	int BinIdx;
	int ThrValue=0;
	for(BinIdx=0;BinIdx<16;BinIdx++)
	{
		m_HistThr[BinIdx]=ThrValue;
		ThrValue=ThrValue+17;
	}
}

void CNRHistogramCtrl::SetThresholdValue(int CtrlID)
{
	if(CtrlID==IDC_EDIT_HIS_THR_0)
		m_HistThr[0]=GetDlgItemInt(IDC_EDIT_HIS_THR_0);
	else if(CtrlID==IDC_EDIT_HIS_THR_1)
		m_HistThr[1]=GetDlgItemInt(IDC_EDIT_HIS_THR_1);
	else if(CtrlID==IDC_EDIT_HIS_THR_2)
		m_HistThr[2]=GetDlgItemInt(IDC_EDIT_HIS_THR_2);
	else if(CtrlID==IDC_EDIT_HIS_THR_3)
		m_HistThr[3]=GetDlgItemInt(IDC_EDIT_HIS_THR_3);
	else if(CtrlID==IDC_EDIT_HIS_THR_4)
		m_HistThr[4]=GetDlgItemInt(IDC_EDIT_HIS_THR_4);
	else if(CtrlID==IDC_EDIT_HIS_THR_5)
		m_HistThr[5]=GetDlgItemInt(IDC_EDIT_HIS_THR_5);
	else if(CtrlID==IDC_EDIT_HIS_THR_6)
		m_HistThr[6]=GetDlgItemInt(IDC_EDIT_HIS_THR_6);
	else if(CtrlID==IDC_EDIT_HIS_THR_7)
		m_HistThr[7]=GetDlgItemInt(IDC_EDIT_HIS_THR_7);
	else if(CtrlID==IDC_EDIT_HIS_THR_8)
		m_HistThr[8]=GetDlgItemInt(IDC_EDIT_HIS_THR_8);
	else if(CtrlID==IDC_EDIT_HIS_THR_9)
		m_HistThr[9]=GetDlgItemInt(IDC_EDIT_HIS_THR_9);
	else if(CtrlID==IDC_EDIT_HIS_THR_10)
		m_HistThr[10]=GetDlgItemInt(IDC_EDIT_HIS_THR_10);
	else if(CtrlID==IDC_EDIT_HIS_THR_11)
		m_HistThr[11]=GetDlgItemInt(IDC_EDIT_HIS_THR_11);
	else if(CtrlID==IDC_EDIT_HIS_THR_12)
		m_HistThr[12]=GetDlgItemInt(IDC_EDIT_HIS_THR_12);
	else if(CtrlID==IDC_EDIT_HIS_THR_13)
		m_HistThr[13]=GetDlgItemInt(IDC_EDIT_HIS_THR_13);	
	else if(CtrlID==IDC_EDIT_HIS_THR_14)
		m_HistThr[14]=GetDlgItemInt(IDC_EDIT_HIS_THR_14);
	else if(CtrlID==IDC_EDIT_HIS_THR_15)
		m_HistThr[15]=GetDlgItemInt(IDC_EDIT_HIS_THR_15);
}

void CNRHistogramCtrl::SetHistEditBoxValue()
{
	if(GetDlgItem(IDC_EDIT_HIS_THR_0))
	{
		SetDlgItemInt(IDC_EDIT_HIS_THR_0, m_HistThr[0]);
		SetDlgItemInt(IDC_EDIT_HIS_THR_1, m_HistThr[1]);
		SetDlgItemInt(IDC_EDIT_HIS_THR_2, m_HistThr[2]);
		SetDlgItemInt(IDC_EDIT_HIS_THR_3, m_HistThr[3]);
		SetDlgItemInt(IDC_EDIT_HIS_THR_4, m_HistThr[4]);
		SetDlgItemInt(IDC_EDIT_HIS_THR_5, m_HistThr[5]);
		SetDlgItemInt(IDC_EDIT_HIS_THR_6, m_HistThr[6]);
		SetDlgItemInt(IDC_EDIT_HIS_THR_7, m_HistThr[7]);
		SetDlgItemInt(IDC_EDIT_HIS_THR_8, m_HistThr[8]);
		SetDlgItemInt(IDC_EDIT_HIS_THR_9, m_HistThr[9]);
		SetDlgItemInt(IDC_EDIT_HIS_THR_10, m_HistThr[10]);
		SetDlgItemInt(IDC_EDIT_HIS_THR_11, m_HistThr[11]);
		SetDlgItemInt(IDC_EDIT_HIS_THR_12, m_HistThr[12]);
		SetDlgItemInt(IDC_EDIT_HIS_THR_13, m_HistThr[13]);	
		SetDlgItemInt(IDC_EDIT_HIS_THR_14, m_HistThr[14]);
		SetDlgItemInt(IDC_EDIT_HIS_THR_15, m_HistThr[15]);
	}
}

BOOL CNRHistogramCtrl::OnInitDialog() 
{
	CDialog::OnInitDialog();
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
