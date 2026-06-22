// 3dlut/C3DLutPanelSatbinScroll.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutPanelSatbinScroll.h"


// C3DLutPanelSatbinScroll 对话框

IMPLEMENT_DYNAMIC(C3DLutPanelSatbinScroll, CDialogEx)

C3DLutPanelSatbinScroll::C3DLutPanelSatbinScroll(int nLumaBinIdx, CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_PANEL_SATBIN_SCROLL, pParent)
	, m_nLumaBinIdx(nLumaBinIdx)
	, m_panelSatbin0(nLumaBinIdx, 0)
	, m_panelSatbin1(nLumaBinIdx, 1)
	, m_panelSatbin2(nLumaBinIdx, 2)
	, m_panelSatbin3(nLumaBinIdx, 3)
	, m_panelSatbin4(nLumaBinIdx, 4)
	, m_panelSatbin5(nLumaBinIdx, 5)
	, m_panelSatbin6(nLumaBinIdx, 6)
	, m_panelSatbin7(nLumaBinIdx, 7)
{
	m_satbinList.push_back({ &m_title0, &m_btnToggleTitle0, &m_panelSatbin0, true });
	m_satbinList.push_back({ &m_title1, &m_btnToggleTitle1, &m_panelSatbin1, true });
	m_satbinList.push_back({ &m_title2, &m_btnToggleTitle2, &m_panelSatbin2, true });
	m_satbinList.push_back({ &m_title3, &m_btnToggleTitle3, &m_panelSatbin3, true });
	m_satbinList.push_back({ &m_title4, &m_btnToggleTitle4, &m_panelSatbin4, true });
	m_satbinList.push_back({ &m_title5, &m_btnToggleTitle5, &m_panelSatbin5, true });
	m_satbinList.push_back({ &m_title6, &m_btnToggleTitle6, &m_panelSatbin6, true });
	m_satbinList.push_back({ &m_title7, &m_btnToggleTitle7, &m_panelSatbin7, true });
}

C3DLutPanelSatbinScroll::~C3DLutPanelSatbinScroll()
{
}

void C3DLutPanelSatbinScroll::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BUTTON_3DLUT_PANEL_SATBIN_SCROLL_TOGGLE0, m_btnToggleTitle0);
	DDX_Control(pDX, IDC_BUTTON_3DLUT_PANEL_SATBIN_SCROLL_TOGGLE1, m_btnToggleTitle1);
	DDX_Control(pDX, IDC_BUTTON_3DLUT_PANEL_SATBIN_SCROLL_TOGGLE2, m_btnToggleTitle2);
	DDX_Control(pDX, IDC_BUTTON_3DLUT_PANEL_SATBIN_SCROLL_TOGGLE3, m_btnToggleTitle3);
	DDX_Control(pDX, IDC_BUTTON_3DLUT_PANEL_SATBIN_SCROLL_TOGGLE4, m_btnToggleTitle4);
	DDX_Control(pDX, IDC_BUTTON_3DLUT_PANEL_SATBIN_SCROLL_TOGGLE5, m_btnToggleTitle5);
	DDX_Control(pDX, IDC_BUTTON_3DLUT_PANEL_SATBIN_SCROLL_TOGGLE6, m_btnToggleTitle6);
	DDX_Control(pDX, IDC_BUTTON_3DLUT_PANEL_SATBIN_SCROLL_TOGGLE7, m_btnToggleTitle7);
	DDX_Control(pDX, IDC_STATIC_3DLUT_PANEL_SATBIN_SCROLL_TITLE0, m_title0);
	DDX_Control(pDX, IDC_STATIC_3DLUT_PANEL_SATBIN_SCROLL_TITLE1, m_title1);
	DDX_Control(pDX, IDC_STATIC_3DLUT_PANEL_SATBIN_SCROLL_TITLE2, m_title2);
	DDX_Control(pDX, IDC_STATIC_3DLUT_PANEL_SATBIN_SCROLL_TITLE3, m_title3);
	DDX_Control(pDX, IDC_STATIC_3DLUT_PANEL_SATBIN_SCROLL_TITLE4, m_title4);
	DDX_Control(pDX, IDC_STATIC_3DLUT_PANEL_SATBIN_SCROLL_TITLE5, m_title5);
	DDX_Control(pDX, IDC_STATIC_3DLUT_PANEL_SATBIN_SCROLL_TITLE6, m_title6);
	DDX_Control(pDX, IDC_STATIC_3DLUT_PANEL_SATBIN_SCROLL_TITLE7, m_title7);
}


BEGIN_MESSAGE_MAP(C3DLutPanelSatbinScroll, CDialogEx)
	ON_WM_VSCROLL()
	ON_WM_DESTROY()
	ON_WM_MOUSEWHEEL()
END_MESSAGE_MAP()


// C3DLutPanelSatbinScroll 消息处理程序

BOOL C3DLutPanelSatbinScroll::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	m_panelSatbin0.Create(IDD_DIALOG_3DLUT_PANEL_SATBIN_ITEM, this);
	m_panelSatbin1.Create(IDD_DIALOG_3DLUT_PANEL_SATBIN_ITEM, this);
	m_panelSatbin2.Create(IDD_DIALOG_3DLUT_PANEL_SATBIN_ITEM, this);
	m_panelSatbin3.Create(IDD_DIALOG_3DLUT_PANEL_SATBIN_ITEM, this);
	m_panelSatbin4.Create(IDD_DIALOG_3DLUT_PANEL_SATBIN_ITEM, this);
	m_panelSatbin5.Create(IDD_DIALOG_3DLUT_PANEL_SATBIN_ITEM, this);
	m_panelSatbin6.Create(IDD_DIALOG_3DLUT_PANEL_SATBIN_ITEM, this);
	m_panelSatbin7.Create(IDD_DIALOG_3DLUT_PANEL_SATBIN_ITEM, this);

	Relayout();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void C3DLutPanelSatbinScroll::Relayout()
{
	int y = 0;
	const int veticalMargin = 2;

	for (int i = 0; i < m_satbinList.size(); i++)
	{
		SatbinItem satbinItem = m_satbinList[i];

		// 按钮尺寸
		CRect btnRect;
		satbinItem.toggleBtn->GetClientRect(&btnRect);

		// 按钮位置
		satbinItem.toggleBtn->SetWindowPos(nullptr, 0, y, btnRect.Width(), btnRect.Height(), SWP_NOZORDER);

		// Title位置
		satbinItem.title->SetWindowPos(nullptr, btnRect.Width() * 1.1, y + btnRect.Height() * 0.2, btnRect.Width(), btnRect.Height(), SWP_NOZORDER);

		// Title名称
		CString titleFormat;
		titleFormat.Format("satbin_%d", i);
		satbinItem.title->SetWindowTextA(titleFormat);

		y += btnRect.Height();

		if (satbinItem.expanded)
		{
			// Content尺寸
			CRect contentRect;
			satbinItem.toggleContent->GetClientRect(&contentRect);

			// Content位置
			satbinItem.toggleContent->SetWindowPos(nullptr, 0, y, contentRect.Width(), contentRect.Height(), SWP_NOZORDER);
			satbinItem.toggleContent->ShowWindow(SW_SHOW);

			// 按钮的文字
			satbinItem.toggleBtn->SetWindowTextA(_T("Collapse"));

			y += contentRect.Height();
		}
		else
		{
			// 隐藏Panel
			satbinItem.toggleContent->ShowWindow(SW_HIDE);

			// 按钮的文字
			satbinItem.toggleBtn->SetWindowTextA(_T("Expand"));
		}
	}

	// 更新滚动条信息
	UpdateScrollInfo(y);
}

void C3DLutPanelSatbinScroll::UpdateScrollInfo(int verticalMax)
{
	CRect clientRect;
	GetClientRect(&clientRect);
	int viewHeight = clientRect.Height();

	// Relayout 会按绝对坐标重排子窗口，需保留当前滚动位置并在重排后重新应用
	const int savedPos = GetScrollPos(SB_VERT);

	SCROLLINFO si = { 0 };
	si.cbSize = sizeof(SCROLLINFO);
	si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
	si.nMin = 0;
	si.nMax = verticalMax - 1; //界面真实高度
	si.nPage = viewHeight;     // 可视区域高度
	// si.nPos = 0;            // 每次滚动条放置到顶部

	// 保持之前滚动条位置
	const int scrollMax = max(0, static_cast<int>(si.nMax) - static_cast<int>(si.nPage));
	si.nPos = min(savedPos, scrollMax);

	SetScrollInfo(SB_VERT, &si, TRUE);

	if (si.nPos > 0)
	{
		ScrollWindow(0, -si.nPos);
	}
}

void C3DLutPanelSatbinScroll::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	SCROLLINFO scrollinfo;
	GetScrollInfo(SB_VERT, &scrollinfo, SIF_ALL);

	int oldPos = scrollinfo.nPos;

	// 可滚动最大值, 需要减去可视区域高度
	const int scrollMax = scrollinfo.nMax - scrollinfo.nPage;

	const int scrollMin = scrollinfo.nMin;
	const int lineScrollUnit = 20;

	// 防止无符号数与有符号数计算翻转
	const int page = static_cast<int>(scrollinfo.nPage);

	switch (nSBCode)
	{
	case SB_LINEUP:
		scrollinfo.nPos = max(scrollMin, oldPos - lineScrollUnit);
		break;
	case SB_LINEDOWN:
		scrollinfo.nPos = min(scrollMax, oldPos + lineScrollUnit);
		break;
	case SB_PAGEUP:
		scrollinfo.nPos = max(scrollMin, oldPos - page);
		break;
	case SB_PAGEDOWN:
		scrollinfo.nPos = min(scrollMax, oldPos + page);
		break;
	case SB_THUMBTRACK:
		scrollinfo.nPos = nPos;
		break;
	case SB_ENDSCROLL:
	case SB_THUMBPOSITION:
		break;
	}

	ScrollWindow(0, oldPos - scrollinfo.nPos);
	SetScrollInfo(SB_VERT, &scrollinfo, SIF_ALL);
}

void C3DLutPanelSatbinScroll::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 在此处添加消息处理程序代码
	for (SatbinItem satbinItem : m_satbinList) {
		satbinItem.toggleContent->DestroyWindow();
	}
	// m_satbinList.clear(); // 复用列表，不必清空
}

BOOL C3DLutPanelSatbinScroll::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (zDelta == 120)
	{
		// 向上滚动一格
		OnVScroll(SB_LINEUP, GetScrollPos(SB_VERT), GetScrollBarCtrl(SB_VERT));
	}
	else if (zDelta == -120) {
		// 向下滚动一格
		OnVScroll(SB_LINEDOWN, GetScrollPos(SB_VERT), GetScrollBarCtrl(SB_VERT));
	}

	return CDialogEx::OnMouseWheel(nFlags, zDelta, pt);
}

BOOL C3DLutPanelSatbinScroll::OnCommand(WPARAM wParam, LPARAM lParam)
{
	// TODO: 在此添加专用代码和/或调用基类
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
	case BN_CLICKED:
		if (nCtrlID == IDC_BUTTON_3DLUT_PANEL_SATBIN_SCROLL_TOGGLE0) {
			TogglePanel(0);
		}
		else if (nCtrlID == IDC_BUTTON_3DLUT_PANEL_SATBIN_SCROLL_TOGGLE1)
		{
			TogglePanel(1);
		}
		else if (nCtrlID == IDC_BUTTON_3DLUT_PANEL_SATBIN_SCROLL_TOGGLE2)
		{
			TogglePanel(2);
		}
		else if (nCtrlID == IDC_BUTTON_3DLUT_PANEL_SATBIN_SCROLL_TOGGLE3)
		{
			TogglePanel(3);
		}
		else if (nCtrlID == IDC_BUTTON_3DLUT_PANEL_SATBIN_SCROLL_TOGGLE4)
		{
			TogglePanel(4);
		}
		else if (nCtrlID == IDC_BUTTON_3DLUT_PANEL_SATBIN_SCROLL_TOGGLE5)
		{
			TogglePanel(5);
		}
		else if (nCtrlID == IDC_BUTTON_3DLUT_PANEL_SATBIN_SCROLL_TOGGLE6)
		{
			TogglePanel(6);
		}
		else if (nCtrlID == IDC_BUTTON_3DLUT_PANEL_SATBIN_SCROLL_TOGGLE7)
		{
			TogglePanel(7);
		}
		break;
	default:
		break;
	}

	return CDialogEx::OnCommand(wParam, lParam);
}

void C3DLutPanelSatbinScroll::TogglePanel(int visiblePanelIdx)
{
	if (visiblePanelIdx < 0 || visiblePanelIdx > 7) {
		return;
	}

	m_satbinList[visiblePanelIdx].expanded = !m_satbinList[visiblePanelIdx].expanded;

	Relayout();
}

void C3DLutPanelSatbinScroll::TogglePanelAll(bool expandAll)
{
	for (int i = 0; i < m_satbinList.size(); i++)
	{
		m_satbinList[i].expanded = expandAll;
	}

	Relayout();
}

void C3DLutPanelSatbinScroll::SetData(Lut3DHsvItemData* dataSatbin, int sizeFirst, int sizeSecond)
{
	if (sizeFirst != 8 || sizeSecond != 32)
	{
		return;
	}

	for (int i = 0; i < sizeFirst; i++)
	{
		Lut3DHsvItemData* pData = dataSatbin + i * sizeSecond;
		m_satbinList[i].toggleContent->SetData(pData, sizeSecond);
	}
}

void C3DLutPanelSatbinScroll::UpdateUi()
{
	for (int i = 0; i < m_satbinList.size(); i++)
	{
		m_satbinList[i].toggleContent->UpdateUi();
	}
}

void C3DLutPanelSatbinScroll::GetData(Lut3DHsvItemData* dataSatbin, int sizeFirst, int sizeSecond)
{
	if (sizeFirst != 8 || sizeSecond != 32)
	{
		return;
	}

	for (int i = 0; i < sizeFirst; i++)
	{
		Lut3DHsvItemData* pData = dataSatbin + i * sizeSecond;
		m_satbinList[i].toggleContent->GetData(pData, sizeSecond);
	}
}