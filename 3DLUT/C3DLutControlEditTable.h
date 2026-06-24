#pragma once
#include <afxcmn.h>
#include <functional>
#include <vector>

class C3DLutControlEditTable :
	public CListCtrl
{

	DECLARE_DYNAMIC(C3DLutControlEditTable)

public:
	using CellValueChangedCallback = std::function<void(int row, int column, const CString& oldText, const CString& newText)>;
	using CellValueChangingCallback = std::function<bool(int row, int column, const CString& oldText, CString& newText)>;

	C3DLutControlEditTable();
	virtual ~C3DLutControlEditTable();

	void SetTableData(const std::vector<CString>& headers, const std::vector<std::vector<CString>>& data);
	void GetTableData(std::vector<CString>& headers, std::vector<std::vector<CString>>& data);
	std::vector<std::vector<CString>> GetData();
	void SetEditableColumn(int column);
	void SetEditableColumns(const std::vector<int>& columns);
	int GetEditableColumn() const;
	void SetCellValue(int row, int column, LPCTSTR value, bool notify = false);
	CString GetCellValue(int row, int column);
	void SetCellValueChangingCallback(CellValueChangingCallback callback);
	void SetCellValueChangedCallback(CellValueChangedCallback callback);

protected:
	virtual void PreSubclassWindow();

	DECLARE_MESSAGE_MAP()

	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnEnKillfocusEditCell();
	afx_msg void OnDeltaposSpinCell(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnNMKillfocusSpinCell(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnTimer(UINT_PTR nIDEvent);

private:
	void EnsureEditControls();
	void RebuildTable();
	void UpdateColumnWidths();
	void BeginEditCell(int row, int column);
	void CommitEditCell();
	void CancelEditCell();
	void HideEditControls();
	void PositionEditControls(const CRect& cellRect);
	void QueueCellValueChanged(int row, int column, const CString& oldText, const CString& newText);
	void FirePendingCellValueChanged();
	bool IsEditing() const;
	bool IsEditableColumn(int column) const;
	bool IsValidCellIndex(int row, int column) const;
	bool TryNormalizeEditableCellText(int row, int column, const CString& oldText, const CString& inputText,
		CString& outputText) const;
	void EnsureDataSize(int row);
	CString QueryCellText(int row, int column) const;
	void WriteCellToView(int row, int column, const CString& text);

	CEdit m_cellEdit;
	CSpinButtonCtrl m_cellSpin;
	std::vector<CString> m_headers;
	std::vector<std::vector<CString>> m_data;
	std::vector<int> m_editableColumns;
	int m_editRow;
	int m_editColumn;
	bool m_isCommittingEdit;

	bool m_hasPendingCellValueChanged;
	int m_pendingRow;
	int m_pendingColumn;
	CString m_pendingOldText;
	CString m_pendingNewText;
	CellValueChangingCallback m_cellValueChangingCallback;
	CellValueChangedCallback m_cellValueChangedCallback;
};

