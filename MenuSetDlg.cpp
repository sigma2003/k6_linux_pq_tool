#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "MenuSetDlg.h"

#include "NewCellTypes/GridURLCell.h"
#include "NewCellTypes/GridCellCombo.h"
#include "NewCellTypes/GridCellCheck.h"
#include "NewCellTypes/GridCellNumeric.h"
#include "NewCellTypes/GridCellDateTime.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static TCHAR m_szUnitName[110][SZ_SIZE] = { "",
                                "Picture Mode",
								"Vivid",
								"Brightness", "Contrast", "Sharpness", "Color", "Tint", "Static Gamma", "BLE", "WLE",
								"Standard",
								"Brightness", "Contrast", "Sharpness", "Color", "Tint", "Static Gamma", "BLE", "WLE",
								"Movie",
								"Brightness", "Contrast", "Sharpness", "Color", "Tint", "Static Gamma", "BLE", "WLE",
								"User",
								"Brightness", "Contrast", "Sharpness", "Color", "Tint", "Static Gamma", "BLE", "WLE",
								"",
								"Color Temp Mode",
								"Warm",
								"R-gain", "G-gain", "B-gain", "R-offset", "G-offset", "B-offset", "Gamma Table", "backlight",
								"Standard",
								"R-gain", "G-gain", "B-gain", "R-offset", "G-offset", "B-offset", "Gamma Table", "backlight",
								"Cool",
								"R-gain", "G-gain", "B-gain", "R-offset", "G-offset", "B-offset", "Gamma Table", "backlight",
								"User",
								"R-gain", "G-gain", "B-gain", "R-offset", "G-offset", "B-offset", "Gamma Table", "backlight",
								"",
								"Overscan",
								"Hoverscan", "Voverscan", "Hposition", "Vposition",
								"",
								"Dynamic Contrast",
								"OFF/L/M/H",
								"",
								"Noise Reduction",
								"OFF/L/M/H",
								"",
								"Default Picture Mode",
								"V/S/M/U",
								"",
								"Picture/color temp",
								"Vivid", "Standard", "Movie", "User",
								"",
								"Clear White",
								"OFF/ON",
								"",
								"Adaptive Dimming",
								"OFF/ON",
								"",
								"HDMI RGB Range",
								"Auto/F/L",
								"",
								"ME/MC",
								"OFF/L/D/H",
								"", };

static TCHAR m_szUnitValue[110][SZ_SIZE] = { "      ",
                                "",
								"",
								"50", "50", "50", "50", "0", "0", "0", "0",
								"",
								"50", "50", "50", "50", "0", "0", "0", "0",
								"",
								"50", "50", "50", "50", "0", "0", "0", "0",
								"",
								"50", "50", "50", "50", "0", "0", "0", "0",
								"",
								"",
								"",
								"64", "64", "64", "0", "0", "0", "3", "10",
								"",
								"64", "64", "64", "0", "0", "0", "2", "12",
								"",
								"64", "64", "64", "0", "0", "0", "1", "14",
								"",
								"64", "64", "64", "0", "0", "0", "2", "12",
								"",
								"",
								"4", "4", "0", "0",
								"",
								"",
								"1",
								"",
								"",
								"1",
								"",
								"",
								"1",
								"",
								"",
								"1", "2", "3", "2",
								"",
								"",
								"0",
								"",
								"",
								"0",
								"",
								"",
								"0",
								"",
								"",
								"0",
								"", };

static TCHAR m_szSrcTitle[][SZ_SIZE] = { "ATV", "DTV", "AV", "S-Video", "Component", "HDMI", "PC", "DVI" };

static TCHAR m_szResUnitNamePic[11][SZ_SIZE] = { "",
												  "Picture Mode (Standard)",
												  "Brightness", "Contrast", "Sharpness", "Color", "Tint", "Static Gamma", "BLE", "WLE",
												  "", };
static TCHAR m_szResUnitValuePic[11][SZ_SIZE] = { "",
												  "",
												  "50", "50", "50", "50", "0", "0", "0", "0",
												  "", };
static TCHAR m_szResUnitNameCT[9][SZ_SIZE] = { "",
												  "Color Temp Mode (Standard)",
												  "R-gain", "G-gain", "B-gain", "R-offset", "G-offset", "B-offset",
												  "", };
static TCHAR m_szResUnitValueCT[9][SZ_SIZE] = { "",
												  "",
												  "64", "64", "64", "0", "0", "0",
												  "", };
static TCHAR m_szResSrcTitle[][SZ_SIZE] = { "HDMI", "Component" };
static TCHAR m_szResTitle[][SZ_SIZE] = { "480i", "480p", "576i", "576p", "720p", "1035i", "1080i", "1080p30", "1080p" };
static TCHAR m_szSVDUnitName[13][SZ_SIZE] = { "", "Brightness", "Contrast", "Saturation", "Hue", "Primary CTI", "Secondary CTI", "LTI", "LDLY", "Filter", "3D option", "H position", "V position" };
static TCHAR m_szSVDUnitValue[13][SZ_SIZE] = { "", "6", "63", "67", "0", "0", "1", "0", "-1", "0", "0", "0", "0" };
static TCHAR m_szSVDSrcTitle[][SZ_SIZE] = { "ATV", "AV", "S-Video" };
static TCHAR m_szSVDSpecName[END_SVD_SPEC][SZ_SIZE] = { "Ntsc", "Ntsc_443", "Pal_IBGDH", "Pal_M", "Pal_CN", "Pal_60", "Secam" };

/////////////////////////////////////////////////////////////////////////////
// CMenuSetDlg dialog


CMenuSetDlg::CMenuSetDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMenuSetDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMenuSetDlg)
	m_bRejectEditAttempts = FALSE;
	m_bRejectEditChanges = FALSE;
	m_nGridSel = 0;
	//}}AFX_DATA_INIT
}


void CMenuSetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMenuSetDlg)
	DDX_Control(pDX, IDC_GRID_VIP_NORMAL, m_GridVIPNormal);
	DDX_Control(pDX, IDC_GRID_VIP_RES, m_GridVIPRes);
	DDX_Control(pDX, IDC_GRID_ADC, m_GridADC);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMenuSetDlg, CDialog)
	//{{AFX_MSG_MAP(CMenuSetDlg)
	ON_NOTIFY(NM_DBLCLK, IDC_GRID_VIP_NORMAL, OnGridDblClick)
	ON_NOTIFY(NM_CLICK, IDC_GRID_VIP_NORMAL, OnGridClick)
	ON_NOTIFY(NM_RCLICK, IDC_GRID_VIP_NORMAL, OnGridRClick)
	ON_NOTIFY(GVN_BEGINLABELEDIT, IDC_GRID_VIP_NORMAL, OnGridStartEdit)
	ON_NOTIFY(GVN_ENDLABELEDIT, IDC_GRID_VIP_NORMAL, OnGridEndEdit)
	ON_NOTIFY(GVN_SELCHANGING, IDC_GRID_VIP_NORMAL, OnGridStartSelChange)
	ON_NOTIFY(GVN_SELCHANGED, IDC_GRID_VIP_NORMAL, OnGridEndSelChange)
	ON_NOTIFY(GVN_BEGINDRAG, IDC_GRID_VIP_NORMAL, OnGridBeginDrag)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMenuSetDlg message handlers

BOOL CMenuSetDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SetGridShow();
	((CButton*)GetDlgItem(IDC_RADIO_PIC))->SetCheck(1);

	m_GridVIPNormal.EnableDragAndDrop(FALSE);
	m_GridVIPNormal.GetDefaultCell(FALSE, FALSE)->SetBackClr(RGB(0xFF, 0xFF, 0xE0));
	InitialGirdVIPNormal(&m_GridVIPNormal);	// Sets the grid mode, fills the grid

	m_GridVIPRes.EnableDragAndDrop(FALSE);
	m_GridVIPRes.GetDefaultCell(FALSE, FALSE)->SetBackClr(RGB(0xFF, 0xFF, 0xE0));
	InitialGirdVIPRes(&m_GridVIPRes);	// Sets the grid mode, fills the grid

	m_GridADC.EnableDragAndDrop(FALSE);
	m_GridADC.GetDefaultCell(FALSE, FALSE)->SetBackClr(RGB(0xFF, 0xFF, 0xE0));
	InitialGirdADC(&m_GridADC);	// Sets the grid mode, fills the grid

	//m_GridVIPNormal.AutoSize();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CMenuSetDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
		case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
			if (nCtrlID == 1)
				return TRUE;
			else if (nCtrlID == IDC_RADIO_PIC)
			{
				m_nGridSel = 0;
				SetGridShow();
			}
			else if (nCtrlID == IDC_RADIO_PIC_RES)
			{
				m_nGridSel = 1;
				SetGridShow();
			}
			else if (nCtrlID == IDC_RADIO_ADC)
			{
				m_nGridSel = 2;
				SetGridShow();
			}
			break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

BOOL CMenuSetDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;
	else
	return CDialog::PreTranslateMessage(pMsg);
}

// NM_RCLICK
void CMenuSetDlg::OnGridRClick(NMHDR *pNotifyStruct, LRESULT* /*pResult*/)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
	TRACE(_T("Right button click on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
}

// GVN_BEGINLABELEDIT
void CMenuSetDlg::OnGridStartEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
	TRACE(_T("Start Edit on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
	*pResult = (m_bRejectEditAttempts)? -1 : 0;
}

// GVN_ENDLABELEDIT
void CMenuSetDlg::OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
	TRACE(_T("End Edit on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
	*pResult = (m_bRejectEditChanges)? -1 : 0;
}

// GVN_SELCHANGING
void CMenuSetDlg::OnGridStartSelChange(NMHDR *pNotifyStruct, LRESULT* /*pResult*/)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
	TRACE(_T("Start Selection Change on row %d, col %d (%d Selected)\n"), 
		pItem->iRow, pItem->iColumn, m_GridVIPNormal.GetSelectedCount());
}

// GVN_SELCHANGED
void CMenuSetDlg::OnGridEndSelChange(NMHDR *pNotifyStruct, LRESULT* /*pResult*/)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
	TRACE(_T("End Selection Change on row %d, col %d (%d Selected)\n"), 
		pItem->iRow, pItem->iColumn, m_GridVIPNormal.GetSelectedCount());
}

// GVN_BEGINDRAG
void CMenuSetDlg::OnGridBeginDrag(NMHDR *pNotifyStruct, LRESULT* /*pResult*/)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
	TRACE(_T("Begin Drag row %d, col %d\n"), pItem->iRow, pItem->iColumn);
}

void CMenuSetDlg::OnGridDblClick(NMHDR *pNotifyStruct, LRESULT* /*pResult*/)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
	TRACE(_T("Double Clicked on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
}

void CMenuSetDlg::OnGridClick(NMHDR *pNotifyStruct, LRESULT* /*pResult*/)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
	TRACE(_T("Clicked on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
}

BOOL CALLBACK CMenuSetDlg::GridCallback(GV_DISPINFO *pDispInfo, LPARAM /*lParam*/) 
{
	pDispInfo->item.strText.Format(_T("Callback %d,%d"),pDispInfo->item.row, pDispInfo->item.col);
	return TRUE;
}

BOOL CMenuSetDlg::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult) 
{
   if (wParam == (WPARAM)m_GridVIPNormal.GetDlgCtrlID())
	{
		*pResult = 1;
		GV_DISPINFO *pDispInfo = (GV_DISPINFO*)lParam;
		if (GVN_GETDISPINFO == pDispInfo->hdr.code)
		{
			//TRACE2("Getting Display info for cell %d,%d\n", pDispInfo->item.row, pDispInfo->item.col);
			pDispInfo->item.strText.Format(_T("Message %d,%d"),pDispInfo->item.row, pDispInfo->item.col);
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

void CMenuSetDlg::InitialGirdVIPNormal(CGridCtrl* pGrid)
{
	//UpdateData();

	pGrid->SetAutoSizeStyle();

	int nRow = sizeof(MENU_SET_SRC)/SZ_SIZE/2;
	int nCol = MENU_SRC_NUM*2;

	TRY {
		pGrid->SetRowCount(nRow);
		pGrid->SetColumnCount(nCol);
		pGrid->SetFixedRowCount(0);
		pGrid->SetFixedColumnCount(0);
		CFont *pFont;
		pFont = GetFont();
		pGrid->SetFont(pFont);
	}
	CATCH (CMemoryException, e)
	{
		e->ReportError();
		return;
	}
	END_CATCH

	// Initial Title
	MENU_SET_SRC mset_src[MENU_SRC_NUM];
	memset(mset_src, 0, sizeof(mset_src));
	TCHAR szText[SZ_SIZE];

	{
		int i, j;

		for (i = 0; i < MENU_SRC_NUM; i++)
		{
			memcpy(&mset_src[i].unitName, m_szUnitName, sizeof(MENU_SET_SRC)/2);
			memcpy(&mset_src[i].unitValue, m_szUnitValue, sizeof(MENU_SET_SRC)/2);
			strcpy(mset_src[i].unitName.szSrcName, m_szSrcTitle[i]);

			for (j = 0; j < nRow; j++)
			{
				if ((strcmp((TCHAR*)(&mset_src[i].unitName)+j*SZ_SIZE, "") != 0 && strcmp((TCHAR*)(&mset_src[i].unitValue)+j*SZ_SIZE, "") == 0) || j ==0)
				{
					pGrid->MergeCells(j, i*2, j, i*2+1);
					GV_ITEM Item;

					Item.row = j;
					Item.col = i*2;
					Item.mask = GVIF_FORMAT;
					Item.nFormat = DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX | DT_END_ELLIPSIS;
					if (j == 0)
					{
						Item.crBkClr = RGB(255, 153, 204);
						Item.crFgClr = RGB(128, 0, 128);
						Item.mask    |= (GVIF_BKCLR|GVIF_FGCLR);
					}
					else if ((j > 1 && j < 30) || (j > 39 && j < 68))
					{
						Item.crBkClr = RGB(204, 255, 204);
						Item.crFgClr = RGB(0, 0, 128);
						Item.mask    |= (GVIF_BKCLR|GVIF_FGCLR);
					}
					else
					{
						Item.crBkClr = RGB(255, 204, 153);
						Item.crFgClr = RGB(0, 0, 128);
						Item.mask    |= (GVIF_BKCLR|GVIF_FGCLR);
					}
					pGrid->SetItem(&Item);
					SetGridCellReadonly(j, i*2+1, true, pGrid);
				}
				SetGridCellReadonly(j, i*2, true, pGrid);

				CFont* pFont = pGrid->GetFont();
				LOGFONT lf;
				pFont->GetLogFont(&lf);
				lf.lfWeight = 700;
				pGrid->SetItemFont(j,i*2, &lf);
			}
		}
	}

	// fill rows/cols with text
	for (int col = 0; col < pGrid->GetColumnCount(); col++)
	{
		for (int row = 0; row < pGrid->GetRowCount(); row++)
		{ 
			CString str;

			GV_ITEM Item;

			Item.mask = GVIF_TEXT;
			Item.row = row;
			Item.col = col;

			//TRACE("row = %d, col = %d\n", row, col);
			memcpy(szText, (TCHAR*)mset_src+(col*nRow+row)*SZ_SIZE, SZ_SIZE);
			str.Format(szText);
			Item.strText = str;


			pGrid->SetItem(&Item);
		}
	}
	pGrid->SetGridLineColor(RGB(0,0,0));

	pGrid->AutoSize();

	UpdateData(FALSE);
}

void CMenuSetDlg::InitialGirdVIPRes(CGridCtrl* pGrid)
{
	//UpdateData();

	pGrid->SetAutoSizeStyle();

	int nRow = sizeof(MENU_SET_SRC_RES_UNIT)/SZ_SIZE;
	int nCol = END_RES_PLUS;

	TRY {
		pGrid->SetRowCount(nRow);
		pGrid->SetColumnCount(nCol);
		pGrid->SetFixedRowCount(0);
		pGrid->SetFixedColumnCount(0);
		CFont *pFont;
		pFont = GetFont();
		pGrid->SetFont(pFont);
	}
	CATCH (CMemoryException, e)
	{
		e->ReportError();
		return;
	}
	END_CATCH

	// Initial Title
	MENU_SET_SRC_RES_UNIT mset_src_res[END_RES_PLUS];
	memset(mset_src_res, 0, sizeof(mset_src_res));
	TCHAR szText[SZ_SIZE];
	GV_ITEM Item;
	CFont* pFont = pGrid->GetFont();
	LOGFONT lf;
	pFont->GetLogFont(&lf);
	lf.lfWeight = 700;

	{
		int i, j;

		for (i = 0; i < END_RES_PLUS; i++)
		{
			if (i == 0)
			{	
				for (j = 0; j < (sizeof(MENU_SET_SRC_RES_PIC_UNIT)/SZ_SIZE)*RES_SRC_NUM; j += (sizeof(MENU_SET_SRC_RES_PIC_UNIT)/SZ_SIZE))
				{
					memcpy((TCHAR*)(&mset_src_res[i])+(j*SZ_SIZE), m_szResUnitNamePic, sizeof(MENU_SET_SRC_RES_PIC_UNIT));
					strcpy((TCHAR*)(&mset_src_res[i])+(j*SZ_SIZE), m_szResSrcTitle[j/(sizeof(MENU_SET_SRC_RES_PIC_UNIT)/SZ_SIZE)]);
					pGrid->MergeCells(j, i, j, END_RES_PLUS-1);

					Item.nFormat = DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX | DT_END_ELLIPSIS;
					Item.mask = GVIF_FORMAT|GVIF_BKCLR|GVIF_FGCLR;
					Item.row = j;
					Item.col = i;
					Item.crBkClr = RGB(255, 153, 204);
					Item.crFgClr = RGB(128, 0, 128);
					pGrid->SetItem(&Item);
					Item.row = j+1;
					Item.col = i;
					Item.crBkClr = RGB(255, 204, 153);
					Item.crFgClr = RGB(0, 0, 128);
					pGrid->SetItem(&Item);
				}
				for (j = (sizeof(MENU_SET_SRC_RES_PIC_UNIT)/SZ_SIZE)*RES_SRC_NUM; j < (sizeof(MENU_SET_SRC_RES_UNIT)/SZ_SIZE); j += (sizeof(MENU_SET_SRC_RES_CT_UNIT)/SZ_SIZE))
				{
					memcpy((TCHAR*)(&mset_src_res[i])+(j*SZ_SIZE), m_szResUnitNameCT, sizeof(MENU_SET_SRC_RES_CT_UNIT));
					strcpy((TCHAR*)(&mset_src_res[i])+(j*SZ_SIZE), m_szResSrcTitle[(j-(sizeof(MENU_SET_SRC_RES_PIC_UNIT)/SZ_SIZE)*RES_SRC_NUM)/(sizeof(MENU_SET_SRC_RES_CT_UNIT)/SZ_SIZE)]);
					pGrid->MergeCells(j, i, j, END_RES_PLUS-1);

					Item.nFormat = DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX | DT_END_ELLIPSIS;
					Item.mask = GVIF_FORMAT|GVIF_BKCLR|GVIF_FGCLR;
					Item.row = j;
					Item.col = i;
					Item.crBkClr = RGB(255, 153, 204);
					Item.crFgClr = RGB(128, 0, 128);
					pGrid->SetItem(&Item);
					Item.row = j+1;
					Item.col = i;
					Item.crBkClr = RGB(255, 204, 153);
					Item.crFgClr = RGB(0, 0, 128);
					pGrid->SetItem(&Item);
				}
				for (j = 0; j < (sizeof(MENU_SET_SRC_RES_UNIT)/SZ_SIZE); j++)
				{
					SetGridCellReadonly(j, i, true, pGrid);
					pGrid->SetItemFont(j, i, &lf);
				}
			}
			else
			{
				for (j = 0; j < (sizeof(MENU_SET_SRC_RES_PIC_UNIT)/SZ_SIZE)*RES_SRC_NUM; j += (sizeof(MENU_SET_SRC_RES_PIC_UNIT)/SZ_SIZE))
				{
					memcpy((TCHAR*)(&mset_src_res[i])+(j*SZ_SIZE), m_szResUnitValuePic, sizeof(MENU_SET_SRC_RES_PIC_UNIT));
					strcpy((TCHAR*)(&mset_src_res[i])+(j*SZ_SIZE)+SZ_SIZE, m_szResTitle[i-1]);

					Item.nFormat = DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX | DT_END_ELLIPSIS;
					Item.mask = GVIF_FORMAT|GVIF_BKCLR|GVIF_FGCLR;
					Item.row = j+1;
					Item.col = i;
					Item.crBkClr = RGB(204, 255, 204);
					Item.crFgClr = RGB(0, 0, 128);
					pGrid->SetItem(&Item);
					if (j != 0) SetGridCellReadonly(j-1, i, true, pGrid);
					SetGridCellReadonly(j+1, i, true, pGrid);
					SetGridCellReadonly(j+1, i, true, pGrid);
					pGrid->SetItemFont(j+1, i, &lf);
				}
				for (j = (sizeof(MENU_SET_SRC_RES_PIC_UNIT)/SZ_SIZE)*RES_SRC_NUM; j < (sizeof(MENU_SET_SRC_RES_PIC_UNIT)/SZ_SIZE)*RES_SRC_NUM+(sizeof(MENU_SET_SRC_RES_CT_UNIT)/SZ_SIZE)*RES_SRC_NUM; j += (sizeof(MENU_SET_SRC_RES_CT_UNIT)/SZ_SIZE))
				{
					memcpy((TCHAR*)(&mset_src_res[i])+(j*SZ_SIZE), m_szResUnitValueCT, sizeof(MENU_SET_SRC_RES_CT_UNIT));
					strcpy((TCHAR*)(&mset_src_res[i])+(j*SZ_SIZE)+SZ_SIZE, m_szResTitle[i-1]);

					Item.nFormat = DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX | DT_END_ELLIPSIS;
					Item.mask = GVIF_FORMAT|GVIF_BKCLR|GVIF_FGCLR;
					Item.row = j+1;
					Item.col = i;
					Item.crBkClr = RGB(204, 255, 204);
					Item.crFgClr = RGB(0, 0, 128);
					pGrid->SetItem(&Item);
					if (j != 0) SetGridCellReadonly(j-1, i, true, pGrid);
					SetGridCellReadonly(j+1, i, true, pGrid);
					SetGridCellReadonly(j+1, i, true, pGrid);
					pGrid->SetItemFont(j+1, i, &lf);
				}
			}
		}
	}

	// fill rows/cols with text
	for (int col = 0; col < pGrid->GetColumnCount(); col++)
	{
		for (int row = 0; row < pGrid->GetRowCount(); row++)
		{ 
			CString str;

			GV_ITEM Item;

			Item.mask = GVIF_TEXT;
			Item.row = row;
			Item.col = col;

			//TRACE("row = %d, col = %d\n", row, col);
			memcpy(szText, (TCHAR*)mset_src_res+(col*nRow+row)*SZ_SIZE, SZ_SIZE);
			str.Format(szText);
			Item.strText = str;


			pGrid->SetItem(&Item);
		}
	}
	pGrid->SetGridLineColor(RGB(0,0,0));

	pGrid->AutoSize();

	UpdateData(FALSE);
}

void CMenuSetDlg::InitialGirdADC(CGridCtrl* pGrid)
{
	//UpdateData();

	pGrid->SetAutoSizeStyle();

	int nRow = sizeof(MENU_SET_SVD_SRC_UNIT)/SZ_SIZE;
	int nCol = SVD_SRC_NUM*2;

	TRY {
		pGrid->SetRowCount(nRow);
		pGrid->SetColumnCount(nCol);
		pGrid->SetFixedRowCount(0);
		pGrid->SetFixedColumnCount(0);
		CFont *pFont;
		pFont = GetFont();
		pGrid->SetFont(pFont);
	}
	CATCH (CMemoryException, e)
	{
		e->ReportError();
		return;
	}
	END_CATCH

	// Initial Title
	MENU_SET_SVD_SRC mset_svd_src[SVD_SRC_NUM];
	memset(mset_svd_src, 0, sizeof(mset_svd_src));
	TCHAR szText[SZ_SIZE];

	{
		int i, j;

		for (i = 0; i < SVD_SRC_NUM; i++)
		{
			for (j = 0 ; j < END_SVD_SPEC; j++)
			{
				memcpy((TCHAR*)&mset_svd_src[i].unitName.mset_svd_spec_unit[j], m_szSVDUnitName, sizeof(MENU_SET_SVD_SPEC_UNIT));
				strcpy(mset_svd_src[i].unitName.mset_svd_spec_unit[j].szSpecName, m_szSVDSpecName[j]);
				memcpy((TCHAR*)&mset_svd_src[i].unitValue.mset_svd_spec_unit[j], m_szSVDUnitValue, sizeof(MENU_SET_SVD_SPEC_UNIT));
			}
			strcpy(mset_svd_src[i].unitName.szSrcTitle, m_szSVDSrcTitle[i]);
			strcpy(mset_svd_src[i].unitName.szSVDTitle, "SVD");

			for (j = 0; j < nRow; j++)
			{
				if ((strcmp((TCHAR*)(&mset_svd_src[i].unitName)+j*SZ_SIZE, "") != 0 && strcmp((TCHAR*)(&mset_svd_src[i].unitValue)+j*SZ_SIZE, "") == 0) || j ==0)
				{
					pGrid->MergeCells(j, i*2, j, i*2+1);
					GV_ITEM Item;

					Item.row = j;
					Item.col = i*2;
					Item.mask = GVIF_FORMAT;
					Item.nFormat = DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX | DT_END_ELLIPSIS;
					if (j == 0)
					{
						Item.crBkClr = RGB(255, 153, 204);
						Item.crFgClr = RGB(128, 0, 128);
						Item.mask    |= (GVIF_BKCLR|GVIF_FGCLR);
					}
					else if (j == 1)
					{
						Item.crBkClr = RGB(255, 204, 153);
						Item.crFgClr = RGB(0, 0, 128);
						Item.mask    |= (GVIF_BKCLR|GVIF_FGCLR);
					}
					else
					{
						Item.crBkClr = RGB(204, 255, 204);
						Item.crFgClr = RGB(0, 0, 128);
						Item.mask    |= (GVIF_BKCLR|GVIF_FGCLR);
					}

					pGrid->SetItem(&Item);
					SetGridCellReadonly(j, i*2+1, true, pGrid);
				}
				SetGridCellReadonly(j, i*2, true, pGrid);

				CFont* pFont = pGrid->GetFont();
				LOGFONT lf;
				pFont->GetLogFont(&lf);
				lf.lfWeight = 700;
				pGrid->SetItemFont(j,i*2, &lf);
			}
		}
	}

	// fill rows/cols with text
	for (int col = 0; col < pGrid->GetColumnCount(); col++)
	{
		for (int row = 0; row < pGrid->GetRowCount(); row++)
		{ 
			CString str;

			GV_ITEM Item;

			Item.mask = GVIF_TEXT;
			Item.row = row;
			Item.col = col;

			//TRACE("row = %d, col = %d\n", row, col);
			memcpy(szText, (TCHAR*)mset_svd_src+(col*nRow+row)*SZ_SIZE, SZ_SIZE);
			str.Format(szText);
			Item.strText = str;


			pGrid->SetItem(&Item);
		}
	}
	pGrid->SetGridLineColor(RGB(0,0,0));

	pGrid->AutoSize();

	UpdateData(FALSE);
}

void CMenuSetDlg::SetGridCellReadonly(int nRow, int nCol, bool bEnable, CGridCtrl* pGrid)
{
	if (bEnable)
		pGrid->SetItemState(nRow, nCol, pGrid->GetItemState(nRow, nCol) | GVIS_READONLY);
	else
		pGrid->SetItemState(nRow, nCol, pGrid->GetItemState(nRow, nCol) & ~GVIS_READONLY);
}

void CMenuSetDlg::SetGridShow()
{
	bool bVIPNormal = false, bVIPRes = false, bADC = false;
	switch(m_nGridSel)
	{
	case 0:
		bVIPNormal = true;
		break;
	case 1:
		bVIPRes = true;
		break;
	case 2:
		bADC = true;
		break;
	}
	GetDlgItem(IDC_GRID_VIP_NORMAL)->ShowWindow(bVIPNormal?SW_SHOW:SW_HIDE);
	GetDlgItem(IDC_GRID_VIP_NORMAL)->EnableWindow(bVIPNormal);
	GetDlgItem(IDC_GRID_VIP_RES)->ShowWindow(bVIPRes?SW_SHOW:SW_HIDE);
	GetDlgItem(IDC_GRID_VIP_RES)->EnableWindow(bVIPRes);
	GetDlgItem(IDC_GRID_ADC)->ShowWindow(bADC?SW_SHOW:SW_HIDE);
	GetDlgItem(IDC_GRID_ADC)->EnableWindow(bADC);
}