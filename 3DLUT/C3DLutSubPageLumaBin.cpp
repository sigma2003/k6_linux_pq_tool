// 3dlut/C3DLutSubPageLumaBin.cpp: 实现文件
//

#include "stdafx.h"
#include "../ColorAdjustTool.h"
#include "afxdialogex.h"
#include "C3DLutSubPageLumaBin.h"
#include "GlobalDataOf3DLut.h"

// C3DLutSubPageLumaBin 对话框

IMPLEMENT_DYNAMIC(C3DLutSubPageLumaBin, CDialogEx)

C3DLutSubPageLumaBin::C3DLutSubPageLumaBin(int lumaBinIdx, CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3DLUT_SUBPAGE_LUMABIN, pParent)
	,m_nLumaBinIdx(lumaBinIdx)
	,m_panelLuma(lumaBinIdx)
	,m_satbinScroll(lumaBinIdx)
{
}

C3DLutSubPageLumaBin::~C3DLutSubPageLumaBin()
{
}

void C3DLutSubPageLumaBin::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB_3DLUT_SUBPAGE_LUMABIN_LUMA, m_tabLuma);
	DDX_Control(pDX, IDC_STATIC_3DLUT_SUBPAGE_LUMABIN_SATBIN, m_pictureControlSatbin);
}


BEGIN_MESSAGE_MAP(C3DLutSubPageLumaBin, CDialogEx)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_SUBPAGE_LUMABIN_EXPANDALL, &C3DLutSubPageLumaBin::OnClickedButton3dlutSubpageLumabinExpandall)
	ON_BN_CLICKED(IDC_BUTTON_3DLUT_SUBPAGE_LUMABIN_COLLAPSEALL, &C3DLutSubPageLumaBin::OnClickedButton3dlutSubpageLumabinCollapseall)
END_MESSAGE_MAP()


// C3DLutSubPageLumaBin 消息处理程序


BOOL C3DLutSubPageLumaBin::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 左侧上方

	// 左侧Luma，单个tab
	m_tabLuma.InsertItem(0, _T("Luma"));

	CRect tabClientRect;
	m_tabLuma.GetClientRect(&tabClientRect);
	m_tabLuma.AdjustRect(FALSE, &tabClientRect);

	if (m_panelLuma.Create(IDD_DIALOG_3DLUT_PANEL_LUMA, &m_tabLuma))
	{
		m_panelLuma.MoveWindow(&tabClientRect);
		m_panelLuma.ShowWindow(SW_SHOW);
	}

	// 右侧Satbin，带有滚动条
	CRect rect;
	m_pictureControlSatbin.GetClientRect(&rect);
	if (m_satbinScroll.Create(IDD_DIALOG_3DLUT_PANEL_SATBIN_SCROLL, &m_pictureControlSatbin))
	{
		m_satbinScroll.MoveWindow(rect);
		m_satbinScroll.ShowWindow(SW_SHOW);
	}

	// 注意: Luma Bin页签有4个，复用该类，会注册4个回调
	GlobalDataOf3DLut::GetInstance().RegisterGraphXIndicatorChangeCallBack([this](int index)
		{
			SetLumaBinSliderIndicator(index);
		});

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void C3DLutSubPageLumaBin::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 在此处添加消息处理程序代码	
	m_tabLuma.DeleteAllItems();

	m_panelLuma.DestroyWindow();
	m_satbinScroll.DestroyWindow();

	GlobalDataOf3DLut::GetInstance().ClearGraphXIndicatorCallBack();
}

void C3DLutSubPageLumaBin::SetLumaBinSliderIndicator(int i)
{
	CSliderCtrl* pSlider = (CSliderCtrl*)GetDlgItem(IDC_SLIDER_3DLUT_SUBPAGE_LUMA_BIN_HUE);
	pSlider->SetRange(0, 31);
	pSlider->SetPos(i);

	CString posText;
	posText.Format("%d", i);
	SetDlgItemText(IDC_STATIC_3DLUT_SUBPAGE_LUMABIN_SLIDER_INDICATOR, posText);
}

void C3DLutSubPageLumaBin::OnClickedButton3dlutSubpageLumabinExpandall()
{
	// TODO: 在此添加控件通知处理程序代码
	m_satbinScroll.TogglePanelAll(true);
}

void C3DLutSubPageLumaBin::OnClickedButton3dlutSubpageLumabinCollapseall()
{
	// TODO: 在此添加控件通知处理程序代码
	m_satbinScroll.TogglePanelAll(false);
}

void C3DLutSubPageLumaBin::SetDataLuma(Lut3DHsvItemData* dataLuma, int size)
{
	m_panelLuma.SetData(dataLuma, size);
}

void C3DLutSubPageLumaBin::SetDataSatbin(Lut3DHsvItemData* dataSatbin, int sizeFirst, int sizeSecond)
{
	m_satbinScroll.SetData(dataSatbin, sizeFirst, sizeSecond);
}

void C3DLutSubPageLumaBin::UpdateUi()
{
	m_panelLuma.UpdateUi();
	m_satbinScroll.UpdateUi();
}

void C3DLutSubPageLumaBin::GetDataLuma(Lut3DHsvItemData* dataLuma, int size)
{
	m_panelLuma.GetData(dataLuma, size);
}

void C3DLutSubPageLumaBin::GetDataSatbin(Lut3DHsvItemData* dataSatbin, int sizeFirst, int sizeSecond)
{
	m_satbinScroll.GetData(dataSatbin, sizeFirst, sizeSecond);
}