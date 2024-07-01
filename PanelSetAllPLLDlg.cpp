#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "PanelSetAllPLLDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "PanelSetDlg.h"
extern CPanelSetDlg *g_pPanelSet;
CPanelSetAllPLLDlg *m_pPanelSetAllPLL;
/////////////////////////////////////////////////////////////////////////////
// CPanelSetAllPLLDlg dialog

CPanelSetAllPLLDlg::CPanelSetAllPLLDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPanelSetAllPLLDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CPanelSetAllPLLDlg)
	//}}AFX_DATA_INIT
        m_pPanelSetAllPLL = (CPanelSetAllPLLDlg*) this;
        m_nDivMatchCount=0;
}

void CPanelSetAllPLLDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPanelSetAllPLLDlg)
       DDX_Control(pDX, IDC_LIST_ALL_PLL, m_ctrlListDiv);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CPanelSetAllPLLDlg, CDialog)
	//{{AFX_MSG_MAP(CPanelSetAllPLLDlg)
	ON_WM_PAINT()
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_ALL_PLL, OnDblclkListDiv)
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPanelSetAllPLLDlg message handlers

BOOL CPanelSetAllPLLDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

        CreateDivTable();
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CPanelSetAllPLLDlg::OnClose()
{
        bCreate=TRUE;
        m_pPanelSetAllPLL->ShowWindow(SW_HIDE);
}

void CPanelSetAllPLLDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
       m_ctrlListDiv.RedrawWindow();
	// Do not call CDialog::OnPaint() for painting messages
}

BOOL CPanelSetAllPLLDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
        WORD wNotify = (WORD)HIWORD(wParam);
        int nCtrlID = (int)LOWORD(wParam);

        switch (wNotify)
        {
            case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
                    if (nCtrlID == 1)
                            return TRUE;
                            break;
        }
        return CDialog::OnCommand(wParam, lParam);
}

BOOL CPanelSetAllPLLDlg::PreTranslateMessage(MSG* pMsg)
{
        if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE)
                return TRUE;
        else
                return CDialog::PreTranslateMessage(pMsg);
}

void CPanelSetAllPLLDlg::ActivePLLList()
{
	m_ctrlListDiv.EnableWindow(TRUE);
	m_ctrlListDiv.ShowWindow(SW_SHOW);
}

void CPanelSetAllPLLDlg::CreateDivTable()
{
	LVITEM lvi;
	int nIndex = 0, nSize;
	CRect rectDivList;

	m_ctrlListDiv.SetExtendedStyle(LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);

	GetDlgItem(IDC_LIST_ALL_PLL)->GetClientRect(&rectDivList);
	nSize = (rectDivList.Width());

	m_ctrlListDiv.InsertColumn(0, "refdiv", LVCFMT_LEFT, nSize*25/200);
	m_ctrlListDiv.InsertColumn(1, "ndiv", LVCFMT_LEFT, nSize*25/200);
	m_ctrlListDiv.InsertColumn(2, "txdiv", LVCFMT_LEFT, nSize*25/200);
       m_ctrlListDiv.InsertColumn(3, "fddiv", LVCFMT_LEFT, nSize*25/200);
	m_ctrlListDiv.InsertColumn(4, "Fv(Hz)", LVCFMT_LEFT, nSize*30/200);
	m_ctrlListDiv.InsertColumn(5, "fvco", LVCFMT_LEFT, nSize*30/200);
	m_ctrlListDiv.InsertColumn(6, "PClk(MHz)", LVCFMT_LEFT, nSize*30/200);
	//m_ctrlListDiv.InsertColumn(7, "SSC", LVCFMT_LEFT, nSize*20/200);

	m_ctrlListDiv.DeleteAllItems();
	while (nIndex < m_nDivMatchCount)
	{
		lvi.mask =  LVIF_IMAGE;
		lvi.iItem = nIndex;

		lvi.iSubItem = 0;
		m_ctrlListDiv.InsertItem(&lvi); // Set Bin column

		lvi.iSubItem = 1;
		m_ctrlListDiv.SetItem(&lvi); // Set Output column

		lvi.iSubItem = 2;
		m_ctrlListDiv.SetItem(&lvi); // Set Slope column

		lvi.iSubItem = 3;
		m_ctrlListDiv.SetItem(&lvi); // Set Bin column

		lvi.iSubItem = 4;
		m_ctrlListDiv.SetItem(&lvi); // Set Bin column

		lvi.iSubItem = 5;
		m_ctrlListDiv.SetItem(&lvi); // Set Bin column

		nIndex++;
	}
}

void CPanelSetAllPLLDlg::RebuildDivListTable(int nNewCount)
{
	LVITEM lvi;
	int nIndex = 0;

	m_ctrlListDiv.DeleteAllItems();
	while (nIndex < nNewCount)
	{
		lvi.mask =  LVIF_IMAGE;
		lvi.iItem = nIndex;

		lvi.iSubItem = 0;
		m_ctrlListDiv.InsertItem(&lvi); // Set index column

		lvi.iSubItem = 1;
		m_ctrlListDiv.SetItem(&lvi); // Set red column

		lvi.iSubItem = 2;
		m_ctrlListDiv.SetItem(&lvi); // Set Slope column

		lvi.iSubItem = 3;
		m_ctrlListDiv.SetItem(&lvi); // Set Bin column

		lvi.iSubItem = 4;
		m_ctrlListDiv.SetItem(&lvi); // Set Bin column

		lvi.iSubItem = 5;
		m_ctrlListDiv.SetItem(&lvi); // Set Bin column

		nIndex++;
	}
}

void CPanelSetAllPLLDlg::RefreshDivMatchListTable()
{
	if (g_pPanelSet->m_divItemList.IsEmpty()) return;

	int i;
	DIVMATCH *pdivItem;
	char szText[32];
       m_nDivMatchCount = g_pPanelSet->m_divItemList.GetCount();
	RebuildDivListTable(m_nDivMatchCount);

        POSITION pos = g_pPanelSet->m_divItemList.GetHeadPosition();
        for (i = 0; i < m_nDivMatchCount; i++)
        {
            pdivItem = (DIVMATCH*)g_pPanelSet->m_divItemList.GetNext(pos);
            sprintf(szText, "%d", pdivItem->refdiv);
            m_ctrlListDiv.SetItemText(i, 0, szText);
            sprintf(szText, "%d", pdivItem->ndiv);
            m_ctrlListDiv.SetItemText(i, 1, szText);
            sprintf(szText, "%d", pdivItem->txdiv);
            m_ctrlListDiv.SetItemText(i, 2, szText);
            sprintf(szText, "%d", pdivItem->fddiv);
            m_ctrlListDiv.SetItemText(i, 3, szText);
            sprintf(szText, "%.3lf", pdivItem->Fv);
            m_ctrlListDiv.SetItemText(i, 4, szText);
            sprintf(szText, "%.3lf", pdivItem->fvco);
            m_ctrlListDiv.SetItemText(i, 5, szText);
            sprintf(szText, "%.3lf", pdivItem->PClk);
            m_ctrlListDiv.SetItemText(i, 6, szText);
	}
}

void CPanelSetAllPLLDlg::ReleaseDivMatchData()
{
	if (g_pPanelSet->m_divItemList.IsEmpty()) return;

	int i;
	int nCount = g_pPanelSet->m_divItemList.GetCount();
	DIVMATCH *pdivItem;
	POSITION pos = g_pPanelSet->m_divItemList.GetHeadPosition();
	for (i = 0; i < nCount; i++)
	{
		pdivItem = (DIVMATCH*)g_pPanelSet->m_divItemList.GetNext(pos);
		free(pdivItem);
	}
	g_pPanelSet->m_divItemList.RemoveAll();
}

void CPanelSetAllPLLDlg::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialog::OnShowWindow(bShow, nStatus);
}

void CPanelSetAllPLLDlg::OnDestroy()
{
	CDialog::OnDestroy();
	UpdateData(TRUE);
}

void CPanelSetAllPLLDlg::OnDblclkListDiv(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	CString strText;

	strText = m_ctrlListDiv.GetItemText(pNMListView->iItem, 0);
	if (strText != "") g_pPanelSet->m_nrefdiv[g_pPanelSet->m_nFrmRateMode] = atoi(strText);
	strText = m_ctrlListDiv.GetItemText(pNMListView->iItem, 1);
	if (strText != "") g_pPanelSet->m_nndiv[g_pPanelSet->m_nFrmRateMode] = atoi(strText);
	strText = m_ctrlListDiv.GetItemText(pNMListView->iItem, 2);
	if (strText != "") g_pPanelSet->m_ntxdiv[g_pPanelSet->m_nFrmRateMode] = atoi(strText);
       strText = m_ctrlListDiv.GetItemText(pNMListView->iItem, 3);
	if (strText != "") g_pPanelSet->m_nfddiv[g_pPanelSet->m_nFrmRateMode] = atoi(strText);

	g_pPanelSet->Calc();
	g_pPanelSet->UpdateItemUI();

	*pResult = 0;
}