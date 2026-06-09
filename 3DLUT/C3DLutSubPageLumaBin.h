#pragma once
#include "afxdialogex.h"
#include "C3DLutPanelLuma.h"
#include "C3DLutPanelSatbin.h"
#include "C3DLutPanelSatbinScroll.h"
#include "I3DLutDeleage.h"

// C3DLutSubPageLumaBin 对话框

class C3DLutSubPageLumaBin : public CDialogEx, public I3DLutDeleage
{
	DECLARE_DYNAMIC(C3DLutSubPageLumaBin)

public:
	C3DLutSubPageLumaBin(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~C3DLutSubPageLumaBin();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_3DLUT_SUBPAGE_LUMABIN };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

private:
	CTabCtrl m_tabLuma;
	C3DLutPanelLuma m_panelLuma;

	CStatic m_pictureControlSatbin;
	C3DLutPanelSatbinScroll m_satbinScroll;

public:
	afx_msg void OnDestroy();
	afx_msg void OnClickedButton3dlutSubpageLumabinExpandall();

	void SetPointXIndexForAttention(int i);
	
	afx_msg void OnClickedButton3dlutSubpageLumabinCollapseall();
};
