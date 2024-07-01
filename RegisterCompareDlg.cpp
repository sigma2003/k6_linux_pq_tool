/*
*SPDX-FileContributor:  CRegisterCompareDlg implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "RegisterCompareDlg.h"
#include "ProgressDlg.h"
#include "Connect.h"
#include "EncodeDecode.h"
#include<windows.h>
#include <fstream>
#include <AFXWIN.H>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CProgressDlg *g_pProgressDlg;
extern CFrmConnect *g_CFrmConnect;
static COLORREF m_crFill[END_COLOR] = { RGB(255, 255, 224), RGB(255, 224, 255), RGB(224, 255, 255),
										RGB(255, 224, 224), RGB(224, 225, 224), RGB(224, 224, 255)};
/////////////////////////////////////////////////////////////////////////////
// CRegisterCompareDlg dialog


CRegisterCompareDlg::CRegisterCompareDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CRegisterCompareDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CRegisterCompareDlg)
	m_nSizeSel = 0;
	m_nAddrLeftSel = 0;
	m_nAddrRightSel = 0;
	//}}AFX_DATA_INIT

	int i;
	m_lLastScollPosLeft = 0;
	m_lLastScollPosRight = 0;
	m_bFirstInitial = TRUE;
	m_bRejectEditAttempts = FALSE;
	m_bRejectEditChanges = FALSE;
	m_bMarkDiff = FALSE;
	m_bSyncAddr = TRUE;
	m_bSetAllAddr = FALSE;
	m_bDowrd = FALSE;
	m_dwAddrHeadLeft = 0;
	m_dwAddrHeadRight = 0;
	m_sizeMode = SIZE_BYTE;
	memset(&m_selStart, 0, sizeof(LOCATE));
	memset(&m_selEnd, 0, sizeof(LOCATE));

	m_dwDataLeft.SetSize(ADDR_NUM);
	m_dwDataRight.SetSize(ADDR_NUM);
	for (i = 0; i < ADDR_NUM; i++)
	{
		m_dwDataLeft[i].SetSize(DATA_NUM);
		m_dwDataRight[i].SetSize(DATA_NUM);
	}

	m_byColor.SetSize(ADDR_NUM);

	SetGridUI(&m_GridLeft, 256);
 	SetGridUI(&m_GridRight, 256);
}

CRegisterCompareDlg::~CRegisterCompareDlg()
{
	ReleaseData();
}


void CRegisterCompareDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CRegisterCompareDlg)
	DDX_Control(pDX, IDC_LIST_REG_LIST, m_ctrlListReg);
	DDX_Control(pDX, IDC_COMBO_ADDR_RIGHT, m_cmbAddrRight);
	DDX_Control(pDX, IDC_COMBO_ADDR_LEFT, m_cmbAddrLeft);
	DDX_Control(pDX, IDC_GRID_LEFT, m_GridLeft);
	DDX_Control(pDX, IDC_GRID_RIGHT, m_GridRight);
	DDX_Radio(pDX, IDC_RADIO_SIZE_BYTE, m_nSizeSel);
	DDX_CBIndex(pDX, IDC_COMBO_ADDR_LEFT, m_nAddrLeftSel);
	DDX_CBIndex(pDX, IDC_COMBO_ADDR_RIGHT, m_nAddrRightSel);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CRegisterCompareDlg, CDialog)
	//{{AFX_MSG_MAP(CRegisterCompareDlg)
	ON_NOTIFY(NM_DBLCLK, IDC_GRID_LEFT, OnGridLeftDblClick)
	ON_NOTIFY(NM_CLICK, IDC_GRID_LEFT, OnGridLeftClick)
	ON_NOTIFY(NM_RCLICK, IDC_GRID_LEFT, OnGridLeftRClick)
	ON_NOTIFY(GVN_BEGINLABELEDIT, IDC_GRID_LEFT, OnGridLeftStartEdit)
	ON_NOTIFY(GVN_ENDLABELEDIT, IDC_GRID_LEFT, OnGridLeftEndEdit)
	ON_NOTIFY(GVN_SELCHANGING, IDC_GRID_LEFT, OnGridLeftStartSelChange)
	ON_NOTIFY(GVN_SELCHANGED, IDC_GRID_LEFT, OnGridLeftEndSelChange)
	ON_NOTIFY(GVN_BEGINDRAG, IDC_GRID_LEFT, OnGridLeftBeginDrag)
	ON_NOTIFY(NM_DBLCLK, IDC_GRID_RIGHT, OnGridRightDblClick)
	ON_NOTIFY(NM_CLICK, IDC_GRID_RIGHT, OnGridRightClick)
	ON_NOTIFY(NM_RCLICK, IDC_GRID_RIGHT, OnGridRightRClick)
	ON_NOTIFY(GVN_BEGINLABELEDIT, IDC_GRID_RIGHT, OnGridRightStartEdit)
	ON_NOTIFY(GVN_ENDLABELEDIT, IDC_GRID_RIGHT, OnGridRightEndEdit)
	ON_NOTIFY(GVN_SELCHANGING, IDC_GRID_RIGHT, OnGridRightStartSelChange)
	ON_NOTIFY(GVN_SELCHANGED, IDC_GRID_RIGHT, OnGridRightEndSelChange)
	ON_NOTIFY(GVN_BEGINDRAG, IDC_GRID_RIGHT, OnGridRightBeginDrag)
	ON_BN_CLICKED(IDC_BTN_GET_VALUE_LEFT, OnGetValueLeft)
	ON_BN_CLICKED(IDC_BTN_GET_VALUE_RIGHT, OnGetValueRight)
	ON_BN_CLICKED(IDC_BTN_LOAD_REG, OnLoadReg)
	ON_WM_DESTROY()
	ON_MESSAGE(UWM_VSCROLL, OnGridVScroll)
	ON_BN_CLICKED(IDC_BTN_SET_VALUE_LEFT, OnSetValueLeft)
	ON_BN_CLICKED(IDC_BTN_SET_VALUE_RIGHT, OnSetValueRight)
	ON_BN_CLICKED(IDC_BTN_LEFT_SAVE, OnLeftSave)
	ON_BN_CLICKED(IDC_BTN_RIGHT_SAVE, OnRightSave)
	ON_BN_CLICKED(IDC_BTN_LEFT_LOAD, OnLeftLoad)
	ON_BN_CLICKED(IDC_BTN_RIGHT_LOAD, OnRightLoad)
	//}}AFX_MSG_MAP

END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CRegisterCompareDlg message handlers
BOOL CRegisterCompareDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	/////////////////////////////////////////////////////////////////////////
	// initialise grid properties
	/////////////////////////////////////////////////////////////////////////

	char szText[16];
	m_cmbAddrLeft.GetWindowText(szText, 16);
	m_dwAddrHeadLeft = _tcstoul(szText, 0,16);
	m_cmbAddrRight.GetWindowText(szText, 16);
	m_dwAddrHeadRight = _tcstoul(szText, 0,16);

	if (m_bFirstInitial)
	{
		CFont *pFont;
		pFont = GetFont();
		m_GridLeft.SetFont(pFont);
		m_GridLeft.AutoSize();
		m_GridRight.SetFont(pFont);
		m_GridRight.AutoSize();
		m_bFirstInitial = FALSE;
	}
	else
	{
		m_GridLeft.SetRedraw(TRUE, TRUE);
		m_GridLeft.SetScrollMessage(SB_VERT, m_lLastScollPosLeft);
		m_GridRight.SetRedraw(TRUE, TRUE);
		m_GridRight.SetScrollMessage(SB_VERT, m_lLastScollPosRight);
	}

	((CButton*)GetDlgItem(IDC_CHECK_MARK_DIFF))->SetCheck(m_bMarkDiff);
	((CButton*)GetDlgItem(IDC_CHECK_SYNC_ADDR))->SetCheck(m_bSyncAddr);
	((CButton*)GetDlgItem(IDC_CHECK_SETALLADDR))->SetCheck(m_bSetAllAddr);

	CreateRegListTable();

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CRegisterCompareDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	char szText[32];

	switch (wNotify)
	{
		case CBN_SELCHANGE:
			if (nCtrlID == IDC_COMBO_ADDR_LEFT)
			{
				m_cmbAddrLeft.GetWindowText(szText, 32);
				m_dwAddrHeadLeft = _tcstoul(szText, 0, 16);
				if (m_bSyncAddr)
				{
					m_cmbAddrRight.SetCurSel(m_cmbAddrLeft.GetCurSel());
					m_cmbAddrRight.GetWindowText(szText, 32);
					m_dwAddrHeadRight = _tcstoul(szText, 0, 16);
				}
				Invalidate(FALSE);
			}
			else if (nCtrlID == IDC_COMBO_ADDR_RIGHT)
			{
				m_cmbAddrRight.GetWindowText(szText, 32);
				m_dwAddrHeadRight = _tcstoul(szText, 0, 16);
				if (m_bSyncAddr)
				{
					m_cmbAddrLeft.SetCurSel(m_cmbAddrRight.GetCurSel());
					m_cmbAddrLeft.GetWindowText(szText, 32);
					m_dwAddrHeadLeft = _tcstoul(szText, 0, 16);
				}
				Invalidate(FALSE);
			}
			break;
		case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
			if (nCtrlID == 1)
				return TRUE;
			else if (nCtrlID == IDC_CHECK_MARK_DIFF)
			{
				m_bMarkDiff = ((CButton*)GetDlgItem(IDC_CHECK_MARK_DIFF))->GetCheck()?TRUE:FALSE;
				Invalidate(FALSE);
			}
			else if (nCtrlID == IDC_CHECK_SYNC_ADDR)
			{
				m_bSyncAddr = ((CButton*)GetDlgItem(IDC_CHECK_SYNC_ADDR))->GetCheck()?TRUE:FALSE;
				if (m_bSyncAddr)
				{
					m_cmbAddrRight.SetCurSel(m_cmbAddrLeft.GetCurSel());
					m_cmbAddrRight.GetWindowText(szText, 32);
					m_dwAddrHeadRight = _tcstoul(szText, 0, 16);
					Invalidate(FALSE);
				}
			}
			else if (nCtrlID == IDC_CHECK_SETALLADDR)
			{
				m_bSetAllAddr = ((CButton*)GetDlgItem(IDC_CHECK_SETALLADDR))->GetCheck()?TRUE:FALSE;
			}
			else if (nCtrlID == IDC_RADIO_SIZE_BYTE)
			{
				m_bDowrd = FALSE;
				SetSizeMode(SIZE_BYTE);
			}
			else if (nCtrlID == IDC_RADIO_SIZE_WORD)
			{
				m_bDowrd = FALSE;
				SetSizeMode(SIZE_WORD);
			}
			else if (nCtrlID == IDC_RADIO_SIZE_DWORD)
			{
				m_bDowrd = TRUE;
				SetSizeMode(SIZE_DWORD);
			}
			break;
	}

	return CDialog::OnCommand(wParam, lParam);
}

void CRegisterCompareDlg::SetSizeMode(const SIZE_MODE nSizeMode)
{
	if (nSizeMode == m_sizeMode) return;
	m_sizeMode = nSizeMode;
	SetGridUI(&m_GridLeft, 256);
	m_GridLeft.AutoSize();
	SetGridUI(&m_GridRight, 256);
	m_GridRight.AutoSize();
	SetColorDataAll();
	Invalidate(FALSE);
}

BOOL CRegisterCompareDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;
	else
	return CDialog::PreTranslateMessage(pMsg);
}
/*
BOOL CALLBACK EnumProc(HWND hwnd, LPARAM lParam)
{
	CWnd* pWnd = CWnd::FromHandle(hwnd);
	CSize* pTranslate = (CSize*) lParam;

	CRegisterCompareDlg* pDlg = (CRegisterCompareDlg*) pWnd->GetParent();
	if (!pDlg) return FALSE;

	CRect rect;
	pWnd->GetWindowRect(rect);
	//if (hwnd == pDlg->m_Grid.GetSafeHwnd())
	//	TRACE(_T("Wnd rect: %d,%d - %d,%d\n"),rect.left,rect.top, rect.right, rect.bottom);

	pDlg->ScreenToClient(rect);
	//if (hwnd == pDlg->m_Grid.GetSafeHwnd())
	//	TRACE(_T("Scr rect: %d,%d - %d,%d\n"),rect.left,rect.top, rect.right, rect.bottom);

	if (hwnd == pDlg->m_GridLeft.GetSafeHwnd() || hwnd == pDlg->m_GridRight.GetSafeHwnd())
	{
		if (  ((rect.top >= 7 && pTranslate->cy > 0) || rect.Height() > 20) &&
			  ((rect.left >= 7 && pTranslate->cx > 0) || rect.Width() > 20)   )
			pWnd->MoveWindow(rect.left, rect.top,
							 rect.Width()+pTranslate->cx,
							 rect.Height()+pTranslate->cy, FALSE);
		else
			pWnd->MoveWindow(rect.left+pTranslate->cx, rect.top+pTranslate->cy,
							 rect.Width(), rect.Height(), FALSE);
	}

// 	else if (hwnd == pDlg->m_TRACEWnd.GetSafeHwnd())
// 	{
// 		if (  ((rect.top >= 7 && pTranslate->cy > 0) || rect.Height() > 20) &&
// 			  ((rect.left >= 7 && pTranslate->cx > 0) || rect.Width() > 20)   )
// 			pWnd->MoveWindow(rect.left, rect.top+pTranslate->cy,
// 							 rect.Width()+pTranslate->cx,
// 							 rect.Height(), FALSE);
// 		else
// 			pWnd->MoveWindow(rect.left+pTranslate->cx, rect.top+pTranslate->cy,
// 							 rect.Width(), rect.Height(), FALSE);
// 	}

	else
	{
//		if (pWnd->GetDlgCtrlID() == IDC_SIZEBOX)
//	  		pWnd->MoveWindow(rect.left+pTranslate->cx, rect.top+pTranslate->cy,
//		   					 rect.Width(), rect.Height(), FALSE);
//		else
   			pWnd->MoveWindow(rect.left+pTranslate->cx, rect.top, rect.Width(), rect.Height(), FALSE);
	}
	pDlg->Invalidate();

	return TRUE;
}
*/
// NM_RCLICK
void CRegisterCompareDlg::OnGridLeftRClick(NMHDR *pNotifyStruct, LRESULT* /*pResult*/)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
// 	TRACE(_T("Right button click on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
}

// GVN_BEGINLABELEDIT
void CRegisterCompareDlg::OnGridLeftStartEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
	TRACE(_T("Start Edit on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
	*pResult = (m_bRejectEditAttempts)? -1 : 0;
}

// GVN_ENDLABELEDIT
void CRegisterCompareDlg::OnGridLeftEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
	TRACE(_T("End Edit on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
	*pResult = (m_bRejectEditChanges)? -1 : 0;
}

// GVN_SELCHANGING
void CRegisterCompareDlg::OnGridLeftStartSelChange(NMHDR *pNotifyStruct, LRESULT* /*pResult*/)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
// 	TRACE(_T("Start Selection Change on row %d, col %d (%d Selected)\n"),
// 		pItem->iRow, pItem->iColumn, m_GridLeft.GetSelectedCount());
	m_selStart.nRow = pItem->iRow;
	m_selStart.nCol = pItem->iColumn;
	ShowTransData((CComboBox*)GetDlgItem(IDC_COMBO_ADDR_LEFT), SEL_SINGLE);
}

// GVN_SELCHANGED
void CRegisterCompareDlg::OnGridLeftEndSelChange(NMHDR *pNotifyStruct, LRESULT* /*pResult*/)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
// 	TRACE(_T("End Selection Change on row %d, col %d (%d Selected)\n"),
// 		pItem->iRow, pItem->iColumn, m_GridLeft.GetSelectedCount());
// 	TRACE(_T("TopLeft Select on row %d, col %d\n"),
// 		m_GridLeft.GetSelectedCellRange().GetMinRow(), m_GridLeft.GetSelectedCellRange().GetMinCol());
	m_selEnd.nRow = pItem->iRow;
	m_selEnd.nCol = pItem->iColumn;
	ShowTransData((CComboBox*)GetDlgItem(IDC_COMBO_ADDR_LEFT), SEL_MULTI);
}

// GVN_BEGINDRAG
void CRegisterCompareDlg::OnGridLeftBeginDrag(NMHDR *pNotifyStruct, LRESULT* /*pResult*/)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
	TRACE(_T("Begin Drag row %d, col %d\n"), pItem->iRow, pItem->iColumn);
}

void CRegisterCompareDlg::OnGridLeftDblClick(NMHDR *pNotifyStruct, LRESULT* /*pResult*/)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
	TRACE(_T("Double Clicked on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
}

void CRegisterCompareDlg::OnGridLeftClick(NMHDR *pNotifyStruct, LRESULT* /*pResult*/)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
	TRACE(_T("Clicked on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
}

// NM_RCLICK
void CRegisterCompareDlg::OnGridRightRClick(NMHDR *pNotifyStruct, LRESULT* /*pResult*/)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
	TRACE(_T("Right button click on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
}

// GVN_BEGINLABELEDIT
void CRegisterCompareDlg::OnGridRightStartEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
	TRACE(_T("Start Edit on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
	*pResult = (m_bRejectEditAttempts)? -1 : 0;
}

// GVN_ENDLABELEDIT
void CRegisterCompareDlg::OnGridRightEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
	TRACE(_T("End Edit on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
	*pResult = (m_bRejectEditChanges)? -1 : 0;
}

// GVN_SELCHANGING
void CRegisterCompareDlg::OnGridRightStartSelChange(NMHDR *pNotifyStruct, LRESULT* /*pResult*/)
{
 	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
// 	TRACE(_T("Start Selection Change on row %d, col %d (%d Selected)\n"),
// 		pItem->iRow, pItem->iColumn, m_GridRight.GetSelectedCount());
	m_selStart.nRow = pItem->iRow;
	m_selStart.nCol = pItem->iColumn;
	ShowTransData((CComboBox*)GetDlgItem(IDC_COMBO_ADDR_RIGHT), SEL_SINGLE);
}

// GVN_SELCHANGED
void CRegisterCompareDlg::OnGridRightEndSelChange(NMHDR *pNotifyStruct, LRESULT* /*pResult*/)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
// 	TRACE(_T("End Selection Change on row %d, col %d (%d Selected)\n"),
// 		pItem->iRow, pItem->iColumn, m_GridRight.GetSelectedCount());
// 	TRACE(_T("TopLeft Select on row %d, col %d\n"),
// 		m_GridRight.GetSelectedCellRange().GetMinRow(), m_GridRight.GetSelectedCellRange().GetMinCol());
	m_selEnd.nRow = pItem->iRow;
	m_selEnd.nCol = pItem->iColumn;
	ShowTransData((CComboBox*)GetDlgItem(IDC_COMBO_ADDR_RIGHT), SEL_MULTI);
}

// GVN_BEGINDRAG
void CRegisterCompareDlg::OnGridRightBeginDrag(NMHDR *pNotifyStruct, LRESULT* /*pResult*/)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
	TRACE(_T("Begin Drag row %d, col %d\n"), pItem->iRow, pItem->iColumn);
}

void CRegisterCompareDlg::OnGridRightDblClick(NMHDR *pNotifyStruct, LRESULT* /*pResult*/)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
	TRACE(_T("Double Clicked on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
}

void CRegisterCompareDlg::OnGridRightClick(NMHDR *pNotifyStruct, LRESULT* /*pResult*/)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
	TRACE(_T("Clicked on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
}

void CRegisterCompareDlg::SetGridUI(CGridCtrl *pGrid, int nRows)
{
	pGrid->EnableDragAndDrop(FALSE);
	pGrid->SetSelContinueRange(TRUE);
	pGrid->GetDefaultCell(FALSE, FALSE)->SetBackClr(m_crFill[YELLOW_LIGHT]);
	pGrid->EnableTitleTips(FALSE);
	pGrid->SetAutoSizeStyle(GVS_HEADER);
	pGrid->SetVirtualMode(TRUE);

	TRY {
		pGrid->SetRowCount(nRows+1);
		pGrid->SetColumnCount(m_sizeMode+1);
		pGrid->SetFixedRowCount(1);
		pGrid->SetFixedColumnCount(1);
	}
	CATCH (CMemoryException, e)
	{
		e->ReportError();
		return;
	}
	END_CATCH
}

void CRegisterCompareDlg::SetGridItem(int nCtrlID, GV_DISPINFO *pDispInfo)
{
	GV_ITEM* pitem = &pDispInfo->item;
	CString *str = &pitem->strText;
	int row = pitem->row;
	int col = pitem->col;
	UINT nIndex = 0;

	int nLeftSel = m_cmbAddrLeft.GetCurSel();
	int nRightSel = m_cmbAddrRight.GetCurSel();

	switch(m_sizeMode)
	{
	case SIZE_BYTE:
		{
			if (row < 1)
			{
				if (col > 0) str->Format(_T("%02x"),col-1);
				else str->Format(_T("Addr"));
				return;
			}
			else if (col < 1)
			{
				if (row > 0) str->Format(_T("%04x"), ((row-1)*16+(nCtrlID == IDC_GRID_LEFT?m_dwAddrHeadLeft:m_dwAddrHeadRight))&0xffff);
				return;
			}
			else
			{
				nIndex = (row-1)*16+(col-1);
				if (nCtrlID == IDC_GRID_LEFT)
				{
					str->Format(_T("%02x"),(m_dwDataLeft[nLeftSel][nIndex/4]>>((nIndex%4)*8))&0xff);
				}
				else if (nCtrlID == IDC_GRID_RIGHT)
				{
					str->Format(_T("%02x"),(m_dwDataRight[nRightSel][nIndex/4]>>((nIndex%4)*8))&0xff);
				}

				if (m_bMarkDiff && m_dwAddrHeadLeft == m_dwAddrHeadRight)
				{
					BYTE byLeft = (m_dwDataLeft[nLeftSel][nIndex/4]>>((nIndex%4)*8))&0xff;
					BYTE byRight = (m_dwDataRight[nRightSel][nIndex/4]>>((nIndex%4)*8))&0xff;
					if (byLeft != byRight)
					{
						pitem->crBkClr = RGB(255, 0, 0);
						pitem->crFgClr = RGB(255, 255, 255);
						return;
					}
				}
			}
		}
		break;
	case SIZE_WORD:
		{
			if (row < 1)
			{
				if (col > 0) str->Format(_T("%04x"),(col-1)*2);
				else str->Format(_T("Addr"));
				return;
			}
			else if (col < 1)
			{
				if (row > 0) str->Format(_T("%04x"), ((row-1)*16+(nCtrlID == IDC_GRID_LEFT?m_dwAddrHeadLeft:m_dwAddrHeadRight))&0xffff);
				return;
			}
			else
			{
				nIndex = (row-1)*8+(col-1);
				if (nCtrlID == IDC_GRID_LEFT)
				{
					str->Format(_T("%04x"),(m_dwDataLeft[nLeftSel][nIndex/2]>>((nIndex%2)*16))&0xffff);
				}
				else if (nCtrlID == IDC_GRID_RIGHT)
				{
					str->Format(_T("%04x"),(m_dwDataRight[nRightSel][nIndex/2]>>((nIndex%2)*16))&0xffff);
				}

				if (m_bMarkDiff && m_dwAddrHeadLeft == m_dwAddrHeadRight)
				{
					WORD wLeft = (m_dwDataLeft[nLeftSel][nIndex/2]>>((nIndex%2)*16))&0xffff;
					WORD wRight = (m_dwDataRight[nRightSel][nIndex/2]>>((nIndex%2)*16))&0xffff;
					if (wLeft != wRight)
					{
						pitem->crBkClr = RGB(255, 0, 0);
						pitem->crFgClr = RGB(255, 255, 255);
						return;
					}
				}
			}
		}
		break;
	case SIZE_DWORD:
		{
			if (row < 1)
			{
				if (col > 0) str->Format(_T("%08x"),(col-1)*4);
				else str->Format(_T("Addr"));
				return;
			}
			else if (col < 1)
			{
				if (row > 0) str->Format(_T("%04x"), ((row-1)*16+(nCtrlID == IDC_GRID_LEFT?m_dwAddrHeadLeft:m_dwAddrHeadRight))&0xffff);
				return;
			}
			else
			{
				nIndex = (row-1)*4+(col-1);
				if (nCtrlID == IDC_GRID_LEFT)
				{
					str->Format(_T("%08x"),m_dwDataLeft[nLeftSel][nIndex]);
				}
				else if (nCtrlID == IDC_GRID_RIGHT)
				{
					str->Format(_T("%08x"),m_dwDataRight[nRightSel][nIndex]);
				}

				if (m_bMarkDiff && m_dwAddrHeadLeft == m_dwAddrHeadRight)
				{
					DWORD dwLeft = m_dwDataLeft[nLeftSel][nIndex];
					DWORD dwRight = m_dwDataRight[nRightSel][nIndex];
					if (dwLeft != dwRight)
					{
						pitem->crBkClr = RGB(255, 0, 0);
						pitem->crFgClr = RGB(255, 255, 255);
						return;
					}
				}
			}
		}
		break;
	}

	{
		if (nCtrlID == IDC_GRID_LEFT)
		{
			if (m_byColor[nLeftSel].GetSize())
			{
				pitem->crBkClr = m_crFill[(m_byColor[nLeftSel][nIndex])];
			}
			else
				pitem->crBkClr = m_crFill[YELLOW_LIGHT];
		}
		else if (nCtrlID == IDC_GRID_RIGHT)
		{
			if (m_byColor[nRightSel].GetSize())
				pitem->crBkClr = m_crFill[(m_byColor[nRightSel][nIndex])];
			else
				pitem->crBkClr = m_crFill[YELLOW_LIGHT];
		}
	}
}

BOOL CRegisterCompareDlg::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
   if (wParam == (WPARAM)m_GridLeft.GetDlgCtrlID() || wParam == (WPARAM)m_GridRight.GetDlgCtrlID())
	{
		*pResult = 1;
		GV_DISPINFO *pDispInfo = (GV_DISPINFO*)lParam;
		if (GVN_GETDISPINFO == pDispInfo->hdr.code)
		{
			SetGridItem((int)wParam, pDispInfo);
			return TRUE;
		}
		else if (GVN_ODCACHEHINT == pDispInfo->hdr.code)
		{
			GV_CACHEHINT *pCacheHint = (GV_CACHEHINT*)pDispInfo;
//			TRACE(_T("Cache hint received for cell range %d,%d - %d,%d\n"),
//				  pCacheHint->range.GetMinRow(), pCacheHint->range.GetMinCol(),
//				  pCacheHint->range.GetMaxRow(), pCacheHint->range.GetMaxCol());
		}
	}
	return CDialog::OnNotify(wParam, lParam, pResult);
}

BOOL CALLBACK CRegisterCompareDlg::GridCallback(GV_DISPINFO *pDispInfo, LPARAM /*lParam*/)
{
	pDispInfo->item.strText.Format(_T("Callback %d,%d"),pDispInfo->item.row, pDispInfo->item.col);
	return TRUE;
}

void CRegisterCompareDlg::OnGetValueLeft()
{
//	GetValue(m_dwDataLeft, (CComboBox*)GetDlgItem(IDC_COMBO_ADDR_LEFT), &m_GridLeft, 256);
//	Invalidate(FALSE);
	AfxBeginThread(GetValueLeftThread, this);
}

void CRegisterCompareDlg::OnGetValueRight()
{
// 	GetValue(m_dwDataRight, (CComboBox*)GetDlgItem(IDC_COMBO_ADDR_RIGHT), &m_GridRight, 256);
// 	Invalidate(FALSE);
	AfxBeginThread(GetValueRightThread, this);
}

UINT __cdecl CRegisterCompareDlg::GetValueLeftThread(LPVOID pParam)
{
	CRegisterCompareDlg* pThis = (CRegisterCompareDlg*)pParam;
	g_bThreadRunning = TRUE;

	pThis->GetValue(pThis->m_dwDataLeft, (CComboBox*)pThis->GetDlgItem(IDC_COMBO_ADDR_LEFT), &pThis->m_GridLeft, 256);
	pThis->Invalidate(FALSE);
	g_bThreadRunning = FALSE;
	return 0;
}

UINT __cdecl CRegisterCompareDlg::GetValueRightThread(LPVOID pParam)
{
	CRegisterCompareDlg* pThis = (CRegisterCompareDlg*)pParam;
	g_bThreadRunning = TRUE;

	pThis->GetValue(pThis->m_dwDataRight, (CComboBox*)pThis->GetDlgItem(IDC_COMBO_ADDR_RIGHT), &pThis->m_GridRight, 256);
	pThis->Invalidate(FALSE);
	g_bThreadRunning = FALSE;
	return 0;
}

void CRegisterCompareDlg::GetValue(DDWARRAY &dwData, CComboBox* pCombo, CGridCtrl *pGrid, int nRows)
{
	char szText[32];

	if (g_CFrmConnect->m_bTvConnect)
	{
		pCombo->GetWindowText(szText, 32);
		int nCurSel = pCombo->GetCurSel();
		UINT nAddrHead = _tcstoul(szText, 0,16);
		if (nAddrHead >= 0x58100000)
		{
			int nPos;
			char szPos[32];
			g_pProgressDlg->m_pProgress->SetPos(0);
			g_pProgressDlg->m_pStaticPercent->SetWindowText("0");
			g_pProgressDlg->ShowWindow(SW_SHOW);

			for (int i = 0 ; i < DATA_NUM; i++)
			{
				dwData[nCurSel][i] = g_CFrmConnect->ReadRegByAddr(nAddrHead+i*4);
				nPos = (i*100)/1023;
				g_pProgressDlg->m_pProgress->SetPos(nPos);
				sprintf_s(szPos, "%d", nPos);
				g_pProgressDlg->m_pStaticPercent->SetWindowText(szPos);
			}

			while(g_pProgressDlg->IsWindowVisible())
			{
				g_pProgressDlg->ShowWindow(SW_HIDE);
			}
		}
	}
	else
	{
		 AfxMessageBox("Please connect to TV!!");
	}
}

void CRegisterCompareDlg::CreateRegListTable()
{
	CRect rect;

	m_ctrlListReg.SetExtendedStyle(LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);
	m_ctrlListReg.GetClientRect(&rect);
	int nSize = (rect.Width());

	m_ctrlListReg.InsertColumn(0, "Address", LVCFMT_LEFT, nSize*15/100);
	m_ctrlListReg.InsertColumn(1, "Bit", LVCFMT_LEFT, nSize*10/100);
	m_ctrlListReg.InsertColumn(2, "Name", LVCFMT_LEFT, nSize*35/100);
	m_ctrlListReg.InsertColumn(3, "R/W", LVCFMT_LEFT, nSize*40/100);

	m_ctrlListReg.DeleteAllItems();
}

void CRegisterCompareDlg::AddRegItemToList(DWORD dwAddress, PCTSTR bit,PCTSTR szName, PCTSTR RorW)
{
	char szText[32] = "";
	int nItem = m_ctrlListReg.GetItemCount();

	sprintf_s(szText, "0x%08x", dwAddress);
	m_ctrlListReg.InsertItem(nItem, szText);
	
	CString output = "";
	CString strbit(bit);
	CString strName(szName);
	CString strRW(RorW);
	for (int i = 0; i < 3; i++) {
		int j = 0;
		bool res = true;
		while (res) {
			CString str;
			if (i == 0) {
				str = strbit;
			}
			else if(i == 1)
			{
				str = strName;
			}
			else
			{
				str = strRW;
			}
			res = AfxExtractSubString(output, str, j, ';');
			m_ctrlListReg.SetItemText(nItem+j, i+1, output);
			j++;
			int count = m_ctrlListReg.GetItemCount();
			if (count <= j) {
				m_ctrlListReg.InsertItem(nItem + j, "");
			}
		}
	}
}

void CRegisterCompareDlg::CreateIni(CString filekey, CString configdir, CString filename)
{
	CString currentfile = configdir + filename;
	filename = filename.Left(filename.GetLength() - 4);
	CString code_filename = CCode::Encode(filename, filekey);
	CString code_filepath = configdir + code_filename;
	//读取原配置文件
	char SectionNames[10240];
	int size = GetPrivateProfileSectionNames(SectionNames, 10240, currentfile);
	vector<string> vec_SectionNames;
	const char* current_string = SectionNames;
	while (*current_string)
	{
		vec_SectionNames.push_back(current_string);
		current_string += vec_SectionNames.back().length() + 1;
	}
	int vecsize = vec_SectionNames.size();
	for (int i = 0; i < vecsize; i++) {
		CString section(vec_SectionNames[i].c_str());
		CString sectionkey = section.Right(2);
		//生成新配置文件
		CString code_section = CCode::Encode(section, sectionkey);
		//bit
		CString code_bit = CCode::Encode("bit", sectionkey);
		char szbit[1024];
		GetPrivateProfileString((LPCSTR)section, "bit", NULL, szbit, 1024, currentfile);
		CString code_szbit = CCode::Encode(szbit, sectionkey);
		//name
		CString code_name = CCode::Encode("name", sectionkey);
		char szname[4096];
		GetPrivateProfileString((LPCSTR)section, "name", NULL, szname, 4096, currentfile);
		CString code_szname = CCode::Encode(szname, sectionkey);
		//R/W
		CString code_RW = CCode::Encode("r/w", sectionkey);
		char szRW[512];
		GetPrivateProfileString((LPCSTR)section, "r/w", NULL, szRW, 512, currentfile);
		CString code_szRW = CCode::Encode(szRW, sectionkey);

		WritePrivateProfileString(code_section, code_bit, code_szbit, code_filepath);
		WritePrivateProfileString(code_section, code_name, code_szname, code_filepath);
		WritePrivateProfileString(code_section, code_RW, code_szRW, code_filepath);
	}
}

bool CRegisterCompareDlg::ReadIni(CString filekey, CString addrHead, CString section, CString filePath, REG_DATA  &configInfo)
{
	//先判断文件名称是否正确
	int nPos = filePath.ReverseFind('\\');
	CString fileName = filePath.Right(filePath.GetLength() - nPos - 1);
	CString decode_addrHead = CCode::Decode(fileName, filekey);
	if (decode_addrHead != addrHead) {
		return FALSE;
	}

	//文件正确再遍历ini配置
	CString sectionkey = section.Right(2);
	sectionkey.MakeUpper();
	ifstream fFile;
	int inicount = 0;
	fFile.open(filePath, ios::out);  // write,清空再写入
	if (fFile.is_open())
	{
		string line;
		while (getline(fFile, line) && inicount < 4) {
			if (line.find("[") != -1) {
				string strsection = line.substr(1,line.length() - 2);
				CString csection = strsection.c_str();
				CString decode_section = CCode::Decode(csection, sectionkey);
				decode_section.MakeLower();
				if (decode_section == section)
				{
					inicount++;
				}
			}
			else if(inicount != 0){
				string iniInfo = line.substr(line.find("=")+1, -1);
				CString decode_iniInfo = CCode::Decode(iniInfo.c_str(), sectionkey);
				if (inicount == 1) {
					strcpy(configInfo.szbit, decode_iniInfo);
				}
				else if(inicount == 2)
				{
					strcpy(configInfo.szName, decode_iniInfo);
				}
				else {
					strcpy(configInfo.szRW, decode_iniInfo);
				}
				inicount++;
			}
		}
		if (inicount == 0) {
			return FALSE;
		}
	}
	else {
		return FALSE;
	}
	return TRUE;
}

bool CRegisterCompareDlg::GetIniInfo(DWORD dwAddress, REG_DATA &configInfo)
{
	CString filekey = "1229";
	char g_szConfigdir[MAX_PATH];
	GetExeFilePath(g_szConfigdir, "", MAX_PATH);
	CString strConfigdir(g_szConfigdir);
	strConfigdir = strConfigdir + "\\data\\";
	CString g_szConfigpath = strConfigdir + "*.*";
	intptr_t FileHandle;             //文件句柄
	struct _finddata_t FileInfo;     //文件信息
	//初始化
	strcpy(configInfo.szRW, "");
	strcpy(configInfo.szbit, "");
	strcpy(configInfo.szName, "");

	//编码，每次有新寄存器数据的时候需要运行一遍这个代码，相关ini文件需放到\Doc\Debug\data目录下
	/*
	g_szConfigpath = strConfigdir + "*.ini";
	if ((FileHandle = _findfirst(g_szConfigpath, &FileInfo)) == -1)
	{
		cout << "未找到文件! " << endl;
		return -1;
	}
	else
	{	
		CreateIni(filekey, strConfigdir, FileInfo.name);
		while (!_findnext(FileHandle, &FileInfo)) //循环查找其他符合的文件，知道找不到其他的为止
		{
			CreateIni(filekey, strConfigdir, FileInfo.name);
		}
	}
	_findclose(FileHandle);*/

	//解码，读取ini配置文件内容
	char szText[32];
	m_cmbAddrLeft.GetWindowText(szText, 32);
	CString addrHead(szText);
	addrHead = "0x" + addrHead;

	char szAddress[32] = "";
	sprintf_s(szAddress, "0x%08x", dwAddress);
	CString section(szAddress);
	vector<LPSTR> vec_configInfo;

	CFileFind finder;
	// 查找第一个文件
	BOOL bFind = finder.FindFile(g_szConfigpath);
	while (bFind)
	{
		bFind = finder.FindNextFile(); // 查找下一个文件
		if (!finder.IsDots() && !finder.IsDirectory())
		{
			CString filepath = strConfigdir + finder.GetFileName();
			if (ReadIni(filekey, addrHead, section, filepath, configInfo)) {
				break;
			}
		}
	}
	finder.Close();
	return TRUE;
}

void CRegisterCompareDlg::ClearAllRegItemFromList()
{
	m_ctrlListReg.DeleteAllItems();
}

void CRegisterCompareDlg::ShowTransData(CComboBox* pCombo, int nListMode)
{
	char szText[32];
	pCombo->GetWindowText(szText, 32);
	DWORD dwAddr = _tcstoul(szText, 0, 16);
	DWORD dwAddrStart = 0, dwAddrEnd = 0;

	if (nListMode == SEL_MULTI)
	{
		if (m_selStart.nRow > m_selEnd.nRow)
		{
			int nTemp = m_selStart.nRow;
			m_selStart.nRow = m_selEnd.nRow;
			m_selEnd.nRow = nTemp;

			nTemp = m_selStart.nCol;
			m_selStart.nCol = m_selEnd.nCol;
			m_selEnd.nCol = nTemp;
		}
		else if (m_selStart.nRow == m_selEnd.nRow && m_selStart.nCol > m_selEnd.nCol)
		{
			int nTemp = m_selStart.nCol;
			m_selStart.nCol = m_selEnd.nCol;
			m_selEnd.nCol = nTemp;
		}
	}
	else
	{
		memcpy(&m_selEnd, &m_selStart, sizeof(LOCATE));
	}

	ClearAllRegItemFromList();

	if (m_selStart.nRow && m_selStart.nCol)
	{
		dwAddrStart = dwAddr+((m_selStart.nRow-1)*16+(m_selStart.nCol-1)*(16/m_sizeMode));
		dwAddrEnd = dwAddr+((m_selEnd.nRow-1)*16+(m_selEnd.nCol-1)*(16/m_sizeMode));

		REG_DATA_ITEM_ARRAY regItems;
		/*
		if (GetRegItem(regItems, dwAddrStart, dwAddrEnd, nListMode))
		{
			int i;
			int nCount = regItems.GetSize();
			for (i = 0; i < nCount; i++)
			{
				AddRegItemToList(regItems[i].dwAddress, regItems[i].nRangeHigh, regItems[i].nRangeLow, regItems[i].szName, regItems[i].szDescription);
			}
		}*/
		TCHAR szName[1024] = { 0 };
		TCHAR bit[32] = { 0 };
		TCHAR RorW[32] = { 0 };
		REG_DATA configInfo;
		if (m_bDowrd && GetIniInfo(dwAddrStart, configInfo)) {
			AddRegItemToList(dwAddrStart, configInfo.szbit, configInfo.szName, configInfo.szRW);
		}
		else
			AddRegItemToList(dwAddrStart);
	}
}

int CRegisterCompareDlg::GetRegItem(REG_DATA_ITEM_ARRAY &regItems, DWORD dwAddressStart, DWORD dwAddressEnd, int nListMode)
{
	int nDiv = 8/m_sizeMode;
	if (dwAddressEnd == 0) dwAddressEnd = dwAddressStart;

	switch(dwAddressStart >> 16)
	{
	case 0x5840:
		{
			POSITION nPos;

			REG_DATA_ITEM *pregItem, regItem;
			int nIndex = (dwAddressStart>>12)&0xf;
			nPos = m_regData.regItemVIP[nIndex].GetHeadPosition();
			int nCount = m_regData.regItemVIP[nIndex].GetCount();
			for(int i = 0; i < nCount; i++)
			{
				pregItem = (REG_DATA_ITEM*)m_regData.regItemVIP[nIndex].GetNext(nPos);
				if (pregItem->dwAddress+pregItem->nRangeHigh/8 >= dwAddressStart && ((pregItem->dwAddress>>nDiv)<<nDiv) <= (nListMode == SEL_SINGLE?dwAddressStart:dwAddressEnd))
				{
					memcpy(&regItem, pregItem, sizeof(REG_DATA_ITEM));
					regItems.Add(regItem);
				}
			}
		}
		break;
	default:
		break;
	}

	return regItems.GetSize();
}

void CRegisterCompareDlg::OnLoadReg()
{

	CFileFind fFind;

	char szFile[MAX_PATH];
	sprintf_s(szFile, "%sRegTable.txt", g_szAppPath);
	if (fFind.FindFile(szFile))
	{
		//SetDlgItemText(IDC_EDIT_PRESET_FILE, szFile);
		LoadReg(szFile);
/*
		REG_DATA_ITEM* pregItem;

		for (int i = 0; i < 16; i++)
		{
			POSITION nPos;

			nPos = m_regData.regItemVIP[i].GetHeadPosition();
			int nCount = m_regData.regItemVIP[i].GetCount();
			for (int j = 0; j < nCount; j++)
			{
				pregItem = (REG_DATA_ITEM*)m_regData.regItemVIP[i].GetNext(nPos);
				TRACE("%x\t[%d:%d]\t%s\t%s\n", pregItem->dwAddress, pregItem->nRangeHigh, pregItem->nRangeLow, pregItem->szName, pregItem->strDescription);

			}
		}
*/
	}
}

void CRegisterCompareDlg::Swap(int nIndex, int a, int b)
{
	REG_DATA_ITEM *pregItemA, *pregItemB;
	POSITION posA, posB;

	posA = m_regData.regItemVIP[nIndex].FindIndex(a);
	posB = m_regData.regItemVIP[nIndex].FindIndex(b);
	pregItemA = (REG_DATA_ITEM*)m_regData.regItemVIP[nIndex].GetAt(posA);
	pregItemB = (REG_DATA_ITEM*)m_regData.regItemVIP[nIndex].GetAt(posB);
	m_regData.regItemVIP[nIndex].SetAt(posA, pregItemB);
	m_regData.regItemVIP[nIndex].SetAt(posB, pregItemA);
}

int CRegisterCompareDlg::Compare(int nIndex, int a, int b)
{
	REG_DATA_ITEM *pregItemA, *pregItemB;
	POSITION posA, posB;

	posA = m_regData.regItemVIP[nIndex].FindIndex(a);
	pregItemA = (REG_DATA_ITEM*)m_regData.regItemVIP[nIndex].GetAt(posA);
	posB = m_regData.regItemVIP[nIndex].FindIndex(b);
	pregItemB = (REG_DATA_ITEM*)m_regData.regItemVIP[nIndex].GetAt(posB);

	if (pregItemA->dwAddress < pregItemB->dwAddress)
		return 1;
	else if (pregItemA->dwAddress > pregItemB->dwAddress)
		return -1;
	else
	{
		if (pregItemA->nRangeLow < pregItemB->nRangeLow)
			return 1;
		else if (pregItemA->nRangeLow > pregItemB->nRangeLow)
			return -1;
		else if (pregItemA->nRangeHigh < pregItemB->nRangeHigh)
			return 1;
		else if (pregItemA->nRangeHigh > pregItemB->nRangeHigh)
			return -1;
		else
			return 0;
	}
}

int CRegisterCompareDlg::Partition(int nIndex, int left, int right)
{
	int i = left - 1;
	int j;
	for(j = left; j < right; j++)
	{
		if(Compare(nIndex, j, right) <= 0)
		{
			i++;
			Swap(nIndex, i, j);
		}
	}
	Swap(nIndex, i+1, right);

	return i+1;
}

void CRegisterCompareDlg::QuickSort(int nIndex, int left, int right)
{
	if(left < right)
	{
		int q = Partition(nIndex, left, right);
		QuickSort(nIndex, left, q-1);
		QuickSort(nIndex, q+1, right);
	}
}

void CRegisterCompareDlg::SortRegData()
{
	int i;

	for (i = 0; i < 16; i++)
	{
		if (m_regData.regItemVIP[i].IsEmpty()) continue;
		QuickSort(i, 0, m_regData.regItemVIP[i].GetCount()-1);
	}

}

void CRegisterCompareDlg::LoadReg(LPCTSTR szFile)
{
	FILE *fp;

	fp = fopen(szFile, "r");

	if (fp != NULL)
	{
		TCHAR szLine[512];
		DWORD dwAddress;
		UINT nRangeLow = 0, nRangeHigh = 0;
		TCHAR szName[32] = _T("");
		TCHAR szDescription[1024] = _T("");

		while(feof(fp) == 0)
		{
			memset(szLine, 0, sizeof(szLine));
			memset(szName, 0, sizeof(szName));
			memset(szDescription, 0, sizeof(szDescription));
			fgets(szLine, 511, fp);
			sscanf(szLine, "%X [%d:%d] %s\t%[^\n]", &dwAddress, &nRangeHigh, &nRangeLow, szName, szDescription);
			int nCount = strlen(szDescription);
			for (int i = 0; i < nCount-1; i++)
			{
				if (szDescription[i] == ';' && szDescription[i+1] == ';')
				{
					szDescription[i] = '\r';
					szDescription[i+1] = '\n';
				}
			}
			switch(dwAddress>>16)
			{
			case 0x5840:
				{
					REG_DATA_ITEM* pregItem= new REG_DATA_ITEM;
					pregItem->dwAddress = dwAddress;
					pregItem->nRangeHigh = nRangeHigh;
					pregItem->nRangeLow = nRangeLow;
					strcpy(pregItem->szName, szName);
					strcpy(pregItem->szDescription, szDescription);
					m_regData.regItemVIP[(dwAddress>>12)&0xf].AddTail(pregItem);
				}
				break;
			default:
				break;
			}
		}
		fclose(fp);
		//SortRegData();
		SetColorDataAll();
		Invalidate(FALSE);
	}

}

void CRegisterCompareDlg::SetColorDataAll()
{
	int i;
	DWORD dwAddress[ADDR_NUM] = {0x58100000,0x58101000,0x58102000,0x58103000,0x58104000, 0x58200000, 0x58204000, 0x58404000, 0x58406000, 0x58408000, 0x5840c000, 0x5840d000, 0x5840f000};
	for (i = 0; i < ADDR_NUM; i++)
	{
		SetColorData(i, dwAddress[i]);
	}
}

void CRegisterCompareDlg::SetColorData(IN int nIndexColor, IN DWORD dwAddr)
{
	REG_DATA_ITEM* pregItem;
	bool bColor = false;

	switch(dwAddr >> 16)
	{
	case 0x5840:
		{
			int i;
			int nIndex = (dwAddr>>12)&0xf;
			int nCount = m_regData.regItemVIP[nIndex].GetCount();
			POSITION nPos = m_regData.regItemVIP[nIndex].GetHeadPosition();

			DWORD dwAddrTemp = 0;

			m_byColor[nIndexColor].RemoveAll();
			if (nCount)
			{
				switch(m_sizeMode)
				{
				case SIZE_BYTE:
					m_byColor[nIndexColor].SetSize(DATA_NUM*4);
					break;
				case SIZE_WORD:
					m_byColor[nIndexColor].SetSize(DATA_NUM*2);
					break;
				case SIZE_DWORD:
					m_byColor[nIndexColor].SetSize(DATA_NUM);
					break;
				}
			}

			for (i = 0; i < nCount; i++)
			{
				int nStart = 0, nNum = 0;
				pregItem = (REG_DATA_ITEM*)m_regData.regItemVIP[nIndex].GetNext(nPos);
				if (dwAddrTemp == (pregItem->dwAddress>>(8/m_sizeMode))<<(8/m_sizeMode))
				{

				}
				else
				{
					TransRegItemToCell(dwAddr,  pregItem, nStart, nNum);
					int nIndexOld = -1;
					for (int j = 0; j < nNum; j++)
					{
						switch(m_sizeMode)
						{
						case SIZE_BYTE:
							m_byColor[nIndexColor][nStart+j] = (BYTE)(bColor*4+1);
							break;
						case SIZE_WORD:
							m_byColor[nIndexColor][(nStart+j)/2] = (BYTE)(bColor*4+1);
							break;
						case SIZE_DWORD:
							m_byColor[nIndexColor][(nStart+j)/4] = (BYTE)(bColor*4+1);
							break;
						}
					}
					bColor = !bColor;
				}
				dwAddrTemp = (pregItem->dwAddress>>(8/m_sizeMode))<<(8/m_sizeMode);
				//bColor = !bColor;
			}
		}
		break;
	default:
		break;
	}
}

void CRegisterCompareDlg::TransRegItemToCell(IN DWORD dwAddrBase, IN REG_DATA_ITEM* pregItem, OUT int &nStart, OUT int &nNum)
{
	nStart = pregItem->dwAddress-dwAddrBase;
	nNum = (pregItem->nRangeHigh-pregItem->nRangeLow)/8+1;
}

LRESULT CRegisterCompareDlg::OnGridVScroll(WPARAM wParam,LPARAM lParam)
{
	char szLeft[32], szRight[32];
	((CComboBox*)GetDlgItem(IDC_COMBO_ADDR_LEFT))->GetWindowText(szLeft, 32);
	((CComboBox*)GetDlgItem(IDC_COMBO_ADDR_RIGHT))->GetWindowText(szRight, 32);

	if (strcmp(szLeft, szRight) == 0)
	{
		if (lParam == IDC_GRID_LEFT)
		{
			m_GridRight.SetScrollMessage(SB_VERT, wParam);
			m_GridRight.Invalidate(FALSE);
			UpdateWindow();

		}
		else if (lParam == IDC_GRID_RIGHT)
		{
			m_GridLeft.SetScrollMessage(SB_VERT, wParam);
			m_GridLeft.Invalidate(FALSE);
			UpdateWindow();
		}
		m_lLastScollPosLeft = m_lLastScollPosRight = wParam;
	}
	else
	{
		if (lParam == IDC_GRID_LEFT)
		{
			m_lLastScollPosLeft = wParam;
		}
		else if (lParam == IDC_GRID_RIGHT)
		{
			m_lLastScollPosRight = wParam;
		}
	}
	return 0L;
}

void CRegisterCompareDlg::ReleaseData()
{
	REG_DATA_ITEM* pregItem;
	// release VIP
	for( int i = 0; i < 16; i++)
	{
		POSITION nPos;
		int nCount = m_regData.regItemVIP[i].GetCount();
		for( int j = nCount-1; j >= 0; j--)
		{
			nPos = m_regData.regItemVIP[i].FindIndex(j);
			pregItem = (REG_DATA_ITEM*)m_regData.regItemVIP[i].GetAt(nPos);
			free(pregItem);
			m_regData.regItemVIP[i].RemoveAt(nPos);
		}
	}
}

void CRegisterCompareDlg::OnDestroy()
{
	CDialog::OnDestroy();

	UpdateData(TRUE);
}

void CRegisterCompareDlg::OnSetValueLeft()
{

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first!!");
		return;
	}

	int i, j;
	char szText[32];
	int nCurSel = m_cmbAddrLeft.GetCurSel();
	int nCount = m_dwDataLeft[nCurSel].GetSize();
	m_cmbAddrLeft.GetWindowText(szText, 32);
	UINT nAddrHead = _tcstoul(szText, 0,16);
	int nStart = -1, nEnd = -1;
	int nPos;
	char szPos[32];

	if (nAddrHead < 0x58000000) return;

	if(m_bSetAllAddr)
	{	
		g_pProgressDlg->m_pProgress->SetPos(0);
		g_pProgressDlg->m_pStaticPercent->SetWindowText("0");
		g_pProgressDlg->ShowWindow(SW_SHOW);
		for(i=0;i<0x1000;i=i+4)
		{
			nPos = (i*100)/4096;
			g_pProgressDlg->m_pProgress->SetPos(nPos);
			sprintf_s(szPos, "%d%%", nPos);
			g_pProgressDlg->m_pStaticPercent->SetWindowText(szPos);	
			//TRACE("%X",*(DWORD*)(((char*)m_dwDataLeft[nCurSel].GetData())+i));
			g_CFrmConnect->WriteRegByAddr(nAddrHead+i, *(DWORD*)(((char*)m_dwDataLeft[nCurSel].GetData())+i));
		}
		while(g_pProgressDlg->IsWindowVisible())
		{
			g_pProgressDlg->ShowWindow(SW_HIDE);
		}
	}	
	else
	{
		switch(m_sizeMode)
		{
		case SIZE_BYTE:
			for (i = 1; i < nCount/4+1; i++)
			{
				for (j = 1; j < 17; j++)
				{
					if (m_GridLeft.GetCell(i, j)->IsSelected())
					{
						if (nStart==-1) nStart = 16*(i-1)+(j-1);
					}
					else if (nStart>=0)
					{
						nEnd = 16*(i-1)+(j-1)-1;
						// Write
						int nNum = nEnd-nStart+1;
						int nLoop = nNum/4;
						int nLast = nNum%4;
						int k;

						TRACE("%d %d %d %d %d",nNum,nLoop,nLast,nEnd,nStart);
						for (k = 0; k < nLoop; k++)
						{
							g_CFrmConnect->WriteRegByAddr(nAddrHead+nStart+k*4, *(DWORD*)(((char*)m_dwDataLeft[nCurSel].GetData())+k*4+nStart));
						}
						if (nLast)
							g_CFrmConnect->WriteRegByAddr(nAddrHead+nStart+nLoop*4, (g_CFrmConnect->ReadRegByAddr(nAddrHead+nStart+nLoop*4)&((0xffffffff>>(nLast*8))<<(nLast*8)))+((*(DWORD*)(((char*)(m_dwDataLeft[nCurSel].GetData()))+nStart+nLoop*4))&(0xffffffff>>((4-nLast)*8))));
						nEnd = nStart = -1;
					}
					else
						nStart=-1;
				}
			}
    		break;
		case SIZE_WORD:
			   for (i = 1; i < nCount/4+1; i++)
			{
				for (j = 1; j < 9; j++)
				{
					if (m_GridLeft.GetCell(i, j)->IsSelected())
					{
						if (nStart==-1) nStart = 8*(i-1)+(j-1);
					}
					else if (nStart>=0)
					{
						nEnd = 8*(i-1)+(j-1)-1;
						// Write
						int nNum = nEnd-nStart+1;
						int nLoop = nNum/2;
						int nLast = nNum%2;
						int k;
						for (k = 0; k < nLoop; k++)
						{
							g_CFrmConnect->WriteRegByAddr(nAddrHead+2*nStart+k*4, *(DWORD*)(((char*)m_dwDataLeft[nCurSel].GetData())+k*4+2*nStart));
						}
						if (nLast)
							g_CFrmConnect->WriteRegByAddr(nAddrHead+2*nStart+nLoop*4, (g_CFrmConnect->ReadRegByAddr(nAddrHead+2*nStart+nLoop*4)&((0xffffffff>>(nLast*16))<<(nLast*16)))+((*(DWORD*)(((char*)(m_dwDataLeft[nCurSel].GetData()))+2*nStart+nLoop*4))&(0xffffffff>>((2-nLast)*16))));
						nEnd = nStart = -1;
					}
					else
						nStart=-1;
				}
			}
		   break;
		case SIZE_DWORD:
			   for (i = 1; i < nCount/4+1; i++)
			{
				for (j = 1; j < 5; j++)
				{
					if (m_GridLeft.GetCell(i, j)->IsSelected())
					{
						if (nStart==-1) nStart = 4*(i-1)+(j-1);
					}
					else if (nStart>=0)
					{
						nEnd = 4*(i-1)+(j-1)-1;
						// Write
						int nNum = nEnd-nStart+1;
						int k;
						for (k = 0; k < nNum; k++)
						{
							g_CFrmConnect->WriteRegByAddr(nAddrHead+4*nStart+k*4, *(DWORD*)(((char*)m_dwDataLeft[nCurSel].GetData())+k*4+4*nStart));
						}
						nEnd = nStart = -1;
					}
					else
						nStart=-1;
				}
			}
		   break;
		}
	}
    AfxMessageBox("Done!");
}

void CRegisterCompareDlg::OnSetValueRight()
{

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first!!");
		return;
	}

	int i, j;
	char szText[32];
	int nCurSel = m_cmbAddrRight.GetCurSel();
	int nCount = m_dwDataRight[nCurSel].GetSize();
	m_cmbAddrRight.GetWindowText(szText, 32);
	UINT nAddrHead = _tcstoul(szText, 0,16);
	int nStart = -1, nEnd = -1;
	int nPos;
	char szPos[32];

	if (nAddrHead < 0x58000000) return;

	if(m_bSetAllAddr)
	{
		g_pProgressDlg->m_pProgress->SetPos(0);
		g_pProgressDlg->m_pStaticPercent->SetWindowText("0");
		g_pProgressDlg->ShowWindow(SW_SHOW);
		for(i=0;i<0x1000;i=i+4)
		{
			nPos = (i*100)/4096;
			g_pProgressDlg->m_pProgress->SetPos(nPos);
			sprintf_s(szPos, "%d%%", nPos);
			g_pProgressDlg->m_pStaticPercent->SetWindowText(szPos);
			g_CFrmConnect->WriteRegByAddr(nAddrHead+i, *(DWORD*)(((char*)m_dwDataRight[nCurSel].GetData())+i));
		}
		while(g_pProgressDlg->IsWindowVisible())
		{
			g_pProgressDlg->ShowWindow(SW_HIDE);
		}
	}
	else
	{
		switch(m_sizeMode)
		{
		case SIZE_BYTE:
			for (i = 1; i < nCount/4+1; i++)
			{
				for (j = 1; j < 17; j++)
				{
					if (m_GridRight.GetCell(i, j)->IsSelected())
					{
						if (nStart==-1) nStart = 16*(i-1)+(j-1);
					}
					else if (nStart>=0)
					{
						nEnd = 16*(i-1)+(j-1)-1;
						// Write
						int nNum = nEnd-nStart+1;
						int nLoop = nNum/4;
						int nLast = nNum%4;
						int k;
						for (k = 0; k < nLoop; k++)
						{
							g_CFrmConnect->WriteRegByAddr(nAddrHead+nStart+k*4, *(DWORD*)(((char*)m_dwDataRight[nCurSel].GetData())+k*4+nStart));
						}
						if (nLast)
							g_CFrmConnect->WriteRegByAddr(nAddrHead+nStart+nLoop*4, (g_CFrmConnect->ReadRegByAddr(nAddrHead+nStart+nLoop*4)&((0xffffffff>>(nLast*8))<<(nLast*8)))+((*(DWORD*)(((char*)(m_dwDataRight[nCurSel].GetData()))+nStart+nLoop*4))&(0xffffffff>>((4-nLast)*8))));
						nEnd = nStart = -1;
					}
					else
						nStart=-1;
				}
			}
    		break;
		case SIZE_WORD:
			   for (i = 1; i < nCount/4+1; i++)
			{
				for (j = 1; j < 9; j++)
				{
					if (m_GridRight.GetCell(i, j)->IsSelected())
					{
						if (nStart==-1) nStart = 8*(i-1)+(j-1);
					}
					else if (nStart>=0)
					{
						nEnd = 8*(i-1)+(j-1)-1;
						// Write
						int nNum = nEnd-nStart+1;
						int nLoop = nNum/2;
						int nLast = nNum%2;
						int k;
						for (k = 0; k < nLoop; k++)
						{
							g_CFrmConnect->WriteRegByAddr(nAddrHead+2*nStart+k*4, *(DWORD*)(((char*)m_dwDataRight[nCurSel].GetData())+k*4+2*nStart));
						}
						if (nLast)
							g_CFrmConnect->WriteRegByAddr(nAddrHead+2*nStart+nLoop*4, (g_CFrmConnect->ReadRegByAddr(nAddrHead+2*nStart+nLoop*4)&((0xffffffff>>(nLast*16))<<(nLast*16)))+((*(DWORD*)(((char*)(m_dwDataRight[nCurSel].GetData()))+2*nStart+nLoop*4))&(0xffffffff>>((2-nLast)*16))));
						nEnd = nStart = -1;
					}
					else
						nStart=-1;
				}
			}
		   break;
		case SIZE_DWORD:
				for (i = 1; i < nCount/4+1; i++)
			{
				for (j = 1; j < 5; j++)
				{
					if (m_GridRight.GetCell(i, j)->IsSelected())
					{
						if (nStart==-1) nStart = 4*(i-1)+(j-1);
					}
					else if (nStart>=0)
					{
						nEnd = 4*(i-1)+(j-1)-1;
						// Write
						int nNum = nEnd-nStart+1;
						int k;
						for (k = 0; k < nNum; k++)
						{
							g_CFrmConnect->WriteRegByAddr(nAddrHead+4*nStart+k*4, *(DWORD*)(((char*)m_dwDataRight[nCurSel].GetData())+k*4+4*nStart));
						}
						nEnd = nStart = -1;
					}
					else
						nStart=-1;
				}
			}
		   break;
		}
	}
    AfxMessageBox("Done!");
}

void CRegisterCompareDlg::OnLeftSave()
{
	CMenu SubMenu;
	SubMenu.CreatePopupMenu();

	SubMenu.AppendMenu(MF_STRING, 100, "All");
	SubMenu.AppendMenu(MF_STRING, 101, "Current Select");

	POINT curPos;
	::GetCursorPos(&curPos);

	int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);

	switch(nSelection)
	{
	case 100:
		SaveFile(m_dwDataLeft, -1);
		break;
	case 101:
		SaveFile(m_dwDataLeft, m_cmbAddrLeft.GetCurSel());
		break;
	}

}

void CRegisterCompareDlg::OnRightSave()
{
	CMenu SubMenu;
	SubMenu.CreatePopupMenu();

	SubMenu.AppendMenu(MF_STRING, 100, "All");
	SubMenu.AppendMenu(MF_STRING, 101, "Current Select");

	POINT curPos;
	::GetCursorPos(&curPos);

	int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);

	switch(nSelection)
	{
	case 100:
		SaveFile(m_dwDataRight, -1);
		break;
	case 101:
		SaveFile(m_dwDataRight, m_cmbAddrRight.GetCurSel());
		break;
	}
}

void CRegisterCompareDlg::DumpToFile(FILE *fp, DDWARRAY &dwData, int nIndex)
{
	DWORD dwHead[ADDR_NUM] = {0x58100000,0x58101000,0x58102000,0x58103000,0x58104000, 0x58200000, 0x58204000, 0x58404000, 0x58406000,0x58408000, 0x5840c000, 0x5840d000, 0x5840f000};
	int j, nTemp;

	for (j = 0; j < (DATA_NUM>>2); j++)
	{
		nTemp = j<<2;
		switch(m_sizeMode)
		{
		case SIZE_BYTE:
			fprintf(fp, "0x%08x: %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x\n",
				dwHead[nIndex]+(nTemp<<2),
				dwData[nIndex][nTemp]&0xff, (dwData[nIndex][nTemp]>>8)&0xff, (dwData[nIndex][nTemp]>>16)&0xff, (dwData[nIndex][nTemp]>>24)&0xff,
				dwData[nIndex][nTemp+1]&0xff, (dwData[nIndex][nTemp+1]>>8)&0xff, (dwData[nIndex][nTemp+1]>>16)&0xff, (dwData[nIndex][nTemp+1]>>24)&0xff,
				dwData[nIndex][nTemp+2]&0xff, (dwData[nIndex][nTemp+2]>>8)&0xff, (dwData[nIndex][nTemp+2]>>16)&0xff, (dwData[nIndex][nTemp+2]>>24)&0xff,
				dwData[nIndex][nTemp+3]&0xff, (dwData[nIndex][nTemp+3]>>8)&0xff, (dwData[nIndex][nTemp+3]>>16)&0xff, (dwData[nIndex][nTemp+3]>>24)&0xff
				);
			break;
		case SIZE_WORD:
			fprintf(fp, "0x%08x: %04x %04x %04x %04x %04x %04x %04x %04x\n",
				dwHead[nIndex]+(nTemp<<2),
				dwData[nIndex][nTemp]&0xffff, (dwData[nIndex][nTemp]>>16)&0xffff,
				dwData[nIndex][nTemp+1]&0xffff, (dwData[nIndex][nTemp+1]>>16)&0xffff,
				dwData[nIndex][nTemp+2]&0xffff, (dwData[nIndex][nTemp+2]>>16)&0xffff,
				dwData[nIndex][nTemp+3]&0xffff, (dwData[nIndex][nTemp+3]>>16)&0xffff
				);
			break;
		case SIZE_DWORD:
			fprintf(fp, "0x%08x: %08x %08x %08x %08x\n",
				dwHead[nIndex]+(nTemp<<2),
				dwData[nIndex][nTemp], dwData[nIndex][nTemp+1], dwData[nIndex][nTemp+2], dwData[nIndex][nTemp+3]
				);
			break;
		}
	}
}

void CRegisterCompareDlg::SaveFile(DDWARRAY &dwData, int nIndex)
{
	char szFile[MAX_PATH];
	CFileDialog dlg(FALSE, "txt", "Rgister Dump", OFN_OVERWRITEPROMPT, "Rgister Dump Files (*.txt)|*.txt|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		strcpy(szFile, (LPCTSTR)dlg.GetPathName());
		int i;
		FILE *fp;
		fp = fopen(szFile, "w");
		if (fp != NULL)
		{
			if (nIndex <= ADDR_ALL)
			{
				for (i = 0; i < ADDR_NUM; i++)
				{
					DumpToFile(fp, dwData, i);
					fprintf(fp, "\n\n");
				}
			}
			else if(nIndex < ADDR_NUM)
			{
				DumpToFile(fp, dwData, nIndex);
			}
			fclose(fp);
		}
	}
}

void CRegisterCompareDlg::OnLeftLoad()
{
	LoadFile(m_dwDataLeft);
	Invalidate(FALSE);

}

void CRegisterCompareDlg::OnRightLoad()
{
	LoadFile(m_dwDataRight);
	Invalidate(FALSE);
}

void CRegisterCompareDlg::ReadFromDump(DDWARRAY &dwData, int nCase, int nIndexHigh, int nIndexLow, DWORD *dwValue)
{
	switch(nCase)
	{
	case SIZE_BYTE+1:
		dwData[nIndexHigh][nIndexLow] = (dwValue[3]<<24)+(dwValue[2]<<16)+(dwValue[1]<<8)+dwValue[0];
		dwData[nIndexHigh][nIndexLow+1] = (dwValue[7]<<24)+(dwValue[6]<<16)+(dwValue[5]<<8)+dwValue[4];
		dwData[nIndexHigh][nIndexLow+2] = (dwValue[11]<<24)+(dwValue[10]<<16)+(dwValue[9]<<8)+dwValue[8];
		dwData[nIndexHigh][nIndexLow+3] = (dwValue[15]<<24)+(dwValue[14]<<16)+(dwValue[13]<<8)+dwValue[12];
		break;
	case SIZE_WORD+1:
		dwData[nIndexHigh][nIndexLow] = (dwValue[1]<<16)+dwValue[0];
		dwData[nIndexHigh][nIndexLow+1] = (dwValue[3]<<16)+dwValue[2];
		dwData[nIndexHigh][nIndexLow+2] = (dwValue[5]<<16)+dwValue[4];
		dwData[nIndexHigh][nIndexLow+3] = (dwValue[7]<<16)+dwValue[6];
		break;
	case SIZE_DWORD+1:
		dwData[nIndexHigh][nIndexLow] = dwValue[0];
		dwData[nIndexHigh][nIndexLow+1] = dwValue[1];
		dwData[nIndexHigh][nIndexLow+2] = dwValue[2];
		dwData[nIndexHigh][nIndexLow+3] = dwValue[3];
		break;
	}
}

void CRegisterCompareDlg::LoadFile(DDWARRAY &dwData)
{
	char szFile[MAX_PATH];
	CFileDialog dlg(TRUE, "txt", "Rgister Dump", OFN_FILEMUSTEXIST| OFN_HIDEREADONLY, "Rgister Dump Files (*.txt)|*.txt|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		sprintf_s(szFile, (LPCTSTR)dlg.GetPathName());
		FILE *fp;
		fp = fopen(szFile, "r");
		if (fp != NULL)
		{
			char szLine[256];
			DWORD dwHead = 0, dwTemp;
			DWORD dwValue[16];
			int nRtn = 0;

			while (feof(fp) == 0)
			{
				memset(dwValue, 0, sizeof(dwValue));
				fgets(szLine, 256, fp);
				nRtn = sscanf(szLine, "0x%x: %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x\n",
					&dwHead,
					&dwValue[0], &dwValue[1], &dwValue[2], &dwValue[3],
					&dwValue[4], &dwValue[5], &dwValue[6], &dwValue[7],
					&dwValue[8], &dwValue[9], &dwValue[10], &dwValue[11],
					&dwValue[12], &dwValue[13], &dwValue[14], &dwValue[15]
					);
				if (nRtn)
				{
					dwTemp = dwHead&0xffff;
					if(dwHead>>16 == 0x5810)
					{
						if (dwTemp<0x1000)
						{
							ReadFromDump(dwData, nRtn, ADDR_1000, (dwTemp&0xfff)>>2, dwValue);
						}
						else if (dwTemp>=0x1000 && dwTemp<0x2000)
						{
							ReadFromDump(dwData, nRtn, ADDR_1010, (dwTemp&0xfff)>>2, dwValue);
						}
						else if (dwTemp>=0x2000 && dwTemp<0x3000)
						{
							ReadFromDump(dwData, nRtn, ADDR_1020, (dwTemp&0xfff)>>2, dwValue);
						}
						else if(dwTemp>=0x3000 && dwTemp<0x4000)
						{
							ReadFromDump(dwData, nRtn, ADDR_1030, (dwTemp&0xfff)>>2, dwValue);
						}
						else if(dwTemp>=0x4000 && dwTemp<0x5000)
						{
							ReadFromDump(dwData, nRtn, ADDR_1040, (dwTemp&0xfff)>>2, dwValue);
						}
					}
					else if (dwHead >> 16 == 0x5820) {
						if (dwTemp < 0x1000)
						{
							ReadFromDump(dwData, nRtn, ADDR_2000, (dwTemp & 0xfff) >> 2, dwValue);
						}
						else if (dwTemp >= 0x4000 && dwTemp < 0x5000)
						{
							ReadFromDump(dwData, nRtn, ADDR_2040, (dwTemp & 0xfff) >> 2, dwValue);
						}
					}
					else if (dwHead>>16 == 0x5840)
					{
						if (dwTemp>=0x4000 && dwTemp<0x5000)
						{
							ReadFromDump(dwData, nRtn, ADDR_4040, (dwTemp&0xfff)>>2, dwValue);
						}
						else if (dwTemp>=0x6000 && dwTemp<0x7000)
						{
							ReadFromDump(dwData, nRtn, ADDR_4060, (dwTemp&0xfff)>>2, dwValue);
						}
                        else if (dwTemp>=0x8000 && dwTemp<0x9000)
						{
							ReadFromDump(dwData, nRtn, ADDR_4080, (dwTemp&0xfff)>>2, dwValue);
						}
						else if (dwTemp>=0xc000 && dwTemp<0xd000)
						{
							ReadFromDump(dwData, nRtn, ADDR_40C0, (dwTemp&0xfff)>>2, dwValue);
						}
						else if (dwTemp>=0xd000 && dwTemp<0xe000)
						{
							ReadFromDump(dwData, nRtn, ADDR_40D0, (dwTemp&0xfff)>>2, dwValue);
						}
						else if (dwTemp>=0xf000)
						{
							ReadFromDump(dwData, nRtn, ADDR_40F0, (dwTemp&0xfff)>>2, dwValue);
						}
					}
				}
			}
			fclose(fp);
		}
	}
}
