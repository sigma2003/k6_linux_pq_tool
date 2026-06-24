#include "stdafx.h"
#include "../resource.h"
#include "C3DLutControlEditTable.h"

namespace
{
	constexpr UINT_PTR CellValueChangedTimerId = 1;
	constexpr UINT CellValueChangedTimerInterval = 30;
	constexpr int CellNumericDecimalPlaces = 2;

	CString FormatCellNumericText(double value)
	{
		CString format;
		format.Format(_T("%%.%df"), CellNumericDecimalPlaces);
		CString text;
		text.Format(format, value);
		return text;
	}

	// 手动编辑提交：解析为 double 再固定小数位（仅可编辑列）
	CString NormalizeEditableCellText(const CString& rawText)
	{
		CString trimmed = rawText;
		trimmed.Trim();
		if (trimmed.IsEmpty())
		{
			return FormatCellNumericText(0.0);
		}
		return FormatCellNumericText(_ttof(trimmed));
	}
}

IMPLEMENT_DYNAMIC(C3DLutControlEditTable, CListCtrl)

C3DLutControlEditTable::C3DLutControlEditTable()
	: m_editRow(-1)
	, m_editColumn(-1)
	, m_isCommittingEdit(false)
	, m_hasPendingCellValueChanged(false)
	, m_pendingRow(-1)
	, m_pendingColumn(-1)
{
}

C3DLutControlEditTable::~C3DLutControlEditTable()
{
}

BEGIN_MESSAGE_MAP(C3DLutControlEditTable, CListCtrl)
	ON_WM_LBUTTONDBLCLK()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_EN_KILLFOCUS(IDC_EDIT_3DLUT_CONTROL_TABLE_CELL_EDIT, &C3DLutControlEditTable::OnEnKillfocusEditCell)
	ON_NOTIFY(UDN_DELTAPOS, IDC_EDIT_3DLUT_CONTROL_TABLE_CELL_SPIN, &C3DLutControlEditTable::OnDeltaposSpinCell)
	ON_NOTIFY(NM_KILLFOCUS, IDC_EDIT_3DLUT_CONTROL_TABLE_CELL_SPIN, &C3DLutControlEditTable::OnNMKillfocusSpinCell)
END_MESSAGE_MAP()

void C3DLutControlEditTable::PreSubclassWindow()
{
	CListCtrl::PreSubclassWindow();
	SetExtendedStyle(GetExtendedStyle() | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_DOUBLEBUFFER);
	EnsureEditControls();
}

void C3DLutControlEditTable::SetTableData(const std::vector<CString>& headers, const std::vector<std::vector<CString>>& data)
{
	CommitEditCell();
	m_headers = headers;
	m_data = data;
	RebuildTable();
}

void C3DLutControlEditTable::GetTableData(std::vector<CString>& headers, std::vector<std::vector<CString>>& data)
{
	headers = m_headers;
	data = GetData();
}

std::vector<std::vector<CString>> C3DLutControlEditTable::GetData()
{
	CommitEditCell();
	return m_data;
}

bool C3DLutControlEditTable::IsValidCellIndex(int row, int column) const
{
	return row >= 0 && column >= 0 && column < static_cast<int>(m_headers.size());
}

void C3DLutControlEditTable::EnsureDataSize(int row)
{
	if (m_headers.empty() || row < 0)
	{
		return;
	}

	const int columnCount = static_cast<int>(m_headers.size());
	if (static_cast<int>(m_data.size()) <= row)
	{
		m_data.resize(row + 1);
	}

	if (static_cast<int>(m_data[row].size()) < columnCount)
	{
		m_data[row].resize(columnCount);
	}
}

CString C3DLutControlEditTable::QueryCellText(int row, int column) const
{
	if (!IsValidCellIndex(row, column))
	{
		return CString();
	}

	if (row < static_cast<int>(m_data.size()) && column < static_cast<int>(m_data[row].size()))
	{
		return m_data[row][column];
	}

	if (::IsWindow(GetSafeHwnd()) && row < GetItemCount())
	{
		return GetItemText(row, column);
	}

	return CString();
}

void C3DLutControlEditTable::WriteCellToView(int row, int column, const CString& text)
{
	if (!::IsWindow(GetSafeHwnd()) || row < 0 || row >= GetItemCount())
	{
		return;
	}

	SetItemText(row, column, text);
}

void C3DLutControlEditTable::SetCellValue(int row, int column, LPCTSTR value, bool notify)
{
	CommitEditCell();

	if (!IsValidCellIndex(row, column))
	{
		return;
	}

	if (::IsWindow(GetSafeHwnd()) && row >= GetItemCount())
	{
		return;
	}

	CString newText = value != nullptr ? value : _T("");
	const CString oldText = QueryCellText(row, column);
	if (IsEditableColumn(column))
	{
		CString normalizedText;
		if (!TryNormalizeEditableCellText(row, column, oldText, newText, normalizedText))
		{
			return;
		}
		newText = normalizedText;
	}

	EnsureDataSize(row);
	m_data[row][column] = newText;
	WriteCellToView(row, column, newText);

	if (IsEditing() && m_editRow == row && m_editColumn == column
		&& ::IsWindow(m_cellEdit.GetSafeHwnd()))
	{
		m_cellEdit.SetWindowText(newText);
	}

	if (notify && oldText != newText && m_cellValueChangedCallback)
	{
		QueueCellValueChanged(row, column, oldText, newText);
	}
}

CString C3DLutControlEditTable::GetCellValue(int row, int column)
{
	CommitEditCell();

	if (!IsValidCellIndex(row, column))
	{
		return CString();
	}

	return QueryCellText(row, column);
}

void C3DLutControlEditTable::SetEditableColumn(int column)
{
	CommitEditCell();
	m_editableColumns.clear();
	if (column >= 0)
	{
		m_editableColumns.push_back(column);
	}
}

void C3DLutControlEditTable::SetEditableColumns(const std::vector<int>& columns)
{
	CommitEditCell();
	m_editableColumns.clear();

	for (size_t index = 0; index < columns.size(); ++index)
	{
		const int column = columns[index];
		if (column < 0 || IsEditableColumn(column))
		{
			continue;
		}

		m_editableColumns.push_back(column);
	}
}

int C3DLutControlEditTable::GetEditableColumn() const
{
	return m_editableColumns.empty() ? -1 : m_editableColumns[0];
}

void C3DLutControlEditTable::SetCellValueChangingCallback(CellValueChangingCallback callback)
{
	m_cellValueChangingCallback = callback;
}

void C3DLutControlEditTable::SetCellValueChangedCallback(CellValueChangedCallback callback)
{
	m_cellValueChangedCallback = callback;
}

void C3DLutControlEditTable::EnsureEditControls()
{
	if (!::IsWindow(GetSafeHwnd()) || ::IsWindow(m_cellEdit.GetSafeHwnd()))
	{
		return;
	}

	m_cellEdit.Create(WS_CHILD | ES_AUTOHSCROLL | WS_BORDER,
		CRect(0, 0, 0, 0), this, IDC_EDIT_3DLUT_CONTROL_TABLE_CELL_EDIT);
	m_cellSpin.Create(WS_CHILD | UDS_ARROWKEYS | UDS_SETBUDDYINT,
		CRect(0, 0, 0, 0), this, IDC_EDIT_3DLUT_CONTROL_TABLE_CELL_SPIN);
	m_cellSpin.SetRange32(0, 1000000);
	m_cellSpin.SetBuddy(&m_cellEdit);
	HideEditControls();
}

void C3DLutControlEditTable::RebuildTable()
{
	if (!::IsWindow(GetSafeHwnd()))
	{
		return;
	}

	DeleteAllItems();
	while (DeleteColumn(0))
	{
	}

	for (int column = 0; column < static_cast<int>(m_headers.size()); ++column)
	{
		InsertColumn(column, m_headers[column], LVCFMT_LEFT, 100);
	}

	for (int row = 0; row < static_cast<int>(m_data.size()); ++row)
	{
		const CString firstText = m_data[row].empty() ? _T("") : m_data[row][0];
		InsertItem(row, firstText);

		for (int column = 1; column < static_cast<int>(m_headers.size()); ++column)
		{
			CString text;
			if (column < static_cast<int>(m_data[row].size()))
			{
				text = m_data[row][column];
			}
			SetItemText(row, column, text);
		}
	}

	UpdateColumnWidths();
}

void C3DLutControlEditTable::UpdateColumnWidths()
{
	if (!::IsWindow(GetSafeHwnd()) || m_headers.empty())
	{
		return;
	}

	CRect rect;
	GetClientRect(&rect);
	const int columnWidth = max(50, rect.Width() / static_cast<int>(m_headers.size()));
	for (int column = 0; column < static_cast<int>(m_headers.size()); ++column)
	{
		SetColumnWidth(column, columnWidth);
	}
}

void C3DLutControlEditTable::BeginEditCell(int row, int column)
{
	if (!IsEditableColumn(column) || row < 0 || column < 0 || column >= static_cast<int>(m_headers.size()))
	{
		return;
	}

	CommitEditCell();
	EnsureEditControls();

	CRect cellRect;
	const UINT rectType = column == 0 ? LVIR_LABEL : LVIR_BOUNDS;
	if (!GetSubItemRect(row, column, rectType, cellRect))
	{
		return;
	}

	m_editRow = row;
	m_editColumn = column;
	m_cellEdit.SetWindowText(QueryCellText(row, column));
	PositionEditControls(cellRect);
	m_cellEdit.SetFocus();
	m_cellEdit.SetSel(0, -1);
}

void C3DLutControlEditTable::CommitEditCell()
{
	if (m_isCommittingEdit || !IsEditing() || !::IsWindow(m_cellEdit.GetSafeHwnd()))
	{
		return;
	}

	m_isCommittingEdit = true;

	const int row = m_editRow;
	const int column = m_editColumn;
	const CString oldText = QueryCellText(row, column);

	CString text;
	m_cellEdit.GetWindowText(text);
	if (IsEditableColumn(column))
	{
		CString normalizedText;
		if (!TryNormalizeEditableCellText(row, column, oldText, text, normalizedText))
		{
			m_cellEdit.SetWindowText(oldText);
			WriteCellToView(row, column, oldText);
			HideEditControls();
			m_isCommittingEdit = false;
			return;
		}
		text = normalizedText;
	}

	EnsureDataSize(row);
	m_data[row][column] = text;
	WriteCellToView(row, column, text);
	HideEditControls();

	m_isCommittingEdit = false;

	if (oldText != text && m_cellValueChangedCallback)
	{
		QueueCellValueChanged(row, column, oldText, text);
	}
}

void C3DLutControlEditTable::CancelEditCell()
{
	if (!IsEditing())
	{
		return;
	}

	HideEditControls();
}

void C3DLutControlEditTable::HideEditControls()
{
	m_editRow = -1;
	m_editColumn = -1;
	if (::IsWindow(m_cellEdit.GetSafeHwnd()))
	{
		m_cellEdit.ShowWindow(SW_HIDE);
	}
	if (::IsWindow(m_cellSpin.GetSafeHwnd()))
	{
		m_cellSpin.ShowWindow(SW_HIDE);
	}
}

void C3DLutControlEditTable::PositionEditControls(const CRect& cellRect)
{
	const int spinWidth = 18;
	CRect editRect(cellRect);
	editRect.DeflateRect(1, 1, 1, 1);

	CRect spinRect(editRect.right - spinWidth, editRect.top, editRect.right, editRect.bottom);
	editRect.right = spinRect.left;

	m_cellEdit.SetWindowPos(&wndTop, editRect.left, editRect.top, editRect.Width(), editRect.Height(),
		SWP_SHOWWINDOW);
	m_cellSpin.SetWindowPos(&wndTop, spinRect.left, spinRect.top, spinRect.Width(), spinRect.Height(),
		SWP_SHOWWINDOW);
}

void C3DLutControlEditTable::QueueCellValueChanged(int row, int column, const CString &oldText, const CString &newText)
{
	m_hasPendingCellValueChanged = true;
	m_pendingRow = row;
	m_pendingColumn = column;
	m_pendingOldText = oldText;
	m_pendingNewText = newText;
	SetTimer(CellValueChangedTimerId, CellValueChangedTimerInterval, nullptr);
}

void C3DLutControlEditTable::FirePendingCellValueChanged()
{
	if (!m_hasPendingCellValueChanged || !m_cellValueChangedCallback)
	{
		return;
	}

	m_hasPendingCellValueChanged = false;
	m_cellValueChangedCallback(m_pendingRow, m_pendingColumn, m_pendingOldText, m_pendingNewText);
}

bool C3DLutControlEditTable::IsEditing() const
{
	return m_editRow >= 0 && m_editColumn >= 0;
}

bool C3DLutControlEditTable::IsEditableColumn(int column) const
{
	for (size_t index = 0; index < m_editableColumns.size(); ++index)
	{
		if (m_editableColumns[index] == column)
		{
			return true;
		}
	}

	return false;
}

bool C3DLutControlEditTable::TryNormalizeEditableCellText(int row, int column, const CString& oldText,
	const CString& inputText, CString& outputText) const
{
	outputText = inputText;
	if (m_cellValueChangingCallback)
	{
		return m_cellValueChangingCallback(row, column, oldText, outputText);
	}

	outputText = NormalizeEditableCellText(inputText);
	return true;
}

void C3DLutControlEditTable::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	LVHITTESTINFO hitInfo = {};
	hitInfo.pt = point;
	const int row = SubItemHitTest(&hitInfo);
	if (row >= 0)
	{
		BeginEditCell(row, hitInfo.iSubItem);
	}

	CListCtrl::OnLButtonDblClk(nFlags, point);
}

void C3DLutControlEditTable::OnSize(UINT nType, int cx, int cy)
{
	CListCtrl::OnSize(nType, cx, cy);
	UpdateColumnWidths();

	if (IsEditing())
	{
		CommitEditCell();
	}
}

void C3DLutControlEditTable::OnEnKillfocusEditCell()
{
	CWnd* pFocusWnd = GetFocus();
	if (pFocusWnd != nullptr && pFocusWnd->GetSafeHwnd() == m_cellSpin.GetSafeHwnd())
	{
		return;
	}

	CommitEditCell();
}

void C3DLutControlEditTable::OnDeltaposSpinCell(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

	CString text;
	m_cellEdit.GetWindowText(text);
	double value = _ttof(text);
	value += pNMUpDown->iDelta > 0 ? 1.0 : -1.0;
	//if (value < 0.0)
	//{
	//	value = 0.0;
	//}

	text.Format(_T("%.15f"), value);
	text.TrimRight(_T('0'));
	text.TrimRight(_T('.'));
	CString normalizedText;
	if (!TryNormalizeEditableCellText(m_editRow, m_editColumn, QueryCellText(m_editRow, m_editColumn), text, normalizedText))
	{
		*pResult = 1;
		return;
	}
	text = normalizedText;
	m_cellEdit.SetWindowText(text);
	m_cellEdit.SetSel(0, -1);
	m_cellEdit.SetFocus();

	*pResult = 1;
}

void C3DLutControlEditTable::OnNMKillfocusSpinCell(NMHDR* pNMHDR, LRESULT* pResult)
{
	UNREFERENCED_PARAMETER(pNMHDR);

	CWnd* pFocusWnd = GetFocus();
	if (pFocusWnd == nullptr || pFocusWnd->GetSafeHwnd() != m_cellEdit.GetSafeHwnd())
	{
		CommitEditCell();
	}

	*pResult = 0;
}

void C3DLutControlEditTable::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == CellValueChangedTimerId)
	{
		if ((GetKeyState(VK_LBUTTON) & 0x8000) != 0)
		{
			return;
		}

		KillTimer(CellValueChangedTimerId);
		FirePendingCellValueChanged();
		return;
	}

	CListCtrl::OnTimer(nIDEvent);
}
