#pragma once
#include <vector>
#include "afxdialogex.h"
#include "C3DLutPanelSatbin.h"


// C3DLutPanelSatbinScroll 对话框

class C3DLutPanelSatbinScroll : public CDialogEx
{
	DECLARE_DYNAMIC(C3DLutPanelSatbinScroll)

public:
	C3DLutPanelSatbinScroll(int nLumaBinIdx, CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~C3DLutPanelSatbinScroll();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_3DLUT_PANEL_SATBIN_SCROLL };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()

private:
	int m_nLumaBinIdx;

	struct SatbinItem {
		CStatic* title;
		CButton* toggleBtn;
		C3DLutPanelSatbin* toggleContent;		
		bool expanded;
	};

	CButton m_btnToggleTitle0;
	CButton m_btnToggleTitle1;
	CButton m_btnToggleTitle2;
	CButton m_btnToggleTitle3;
	CButton m_btnToggleTitle4;
	CButton m_btnToggleTitle5;
	CButton m_btnToggleTitle6;
	CButton m_btnToggleTitle7;

	CStatic m_title0;
	CStatic m_title1;
	CStatic m_title2;
	CStatic m_title3;
	CStatic m_title4;
	CStatic m_title5;
	CStatic m_title6;
	CStatic m_title7;

	C3DLutPanelSatbin m_panelSatbin0;
    C3DLutPanelSatbin m_panelSatbin1;
    C3DLutPanelSatbin m_panelSatbin2;
	C3DLutPanelSatbin m_panelSatbin3;
	C3DLutPanelSatbin m_panelSatbin4;
	C3DLutPanelSatbin m_panelSatbin5;
	C3DLutPanelSatbin m_panelSatbin6;
	C3DLutPanelSatbin m_panelSatbin7;

	std::vector<SatbinItem> m_satbinList;

	void Relayout();
	void UpdateScrollInfo(int verticalMax);
	void TogglePanel(int visiblePanelIdx);

public:
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnDestroy();
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	
	void TogglePanelAll(bool expandAll);
	void SetData(Lut3DHsvItemData* dataSatbin, int sizeFirst, int sizeSecond);
	void UpdateUi();

	void GetData(Lut3DHsvItemData* dataSatbin, int sizeFirst, int sizeSecond);
};
