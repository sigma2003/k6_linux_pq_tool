#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "ChildView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "RegisterDlg.h"
#include "ProgressDlg.h"
#include "DebugLogDlg.h"
#include "VirtualPanelDlg.h"
#include "MainFrm.h"

extern CRegisterDlg *g_pRegister;
extern CProgressDlg *g_pProgressDlg;
extern CRegisterDlg *g_pRegister;
extern CVirtualPanelDlg *g_pVirtualPanelDlg;
extern CDebugLogDlg *g_pDebugLogDlg;
extern CMainFrame *g_pMainFrame;

/////////////////////////////////////////////////////////////////////////////
// CChildView

IMPLEMENT_DYNCREATE(CChildView , CScrollView)

CChildView::CChildView()
{
	// Create the scroll helper class and attach to this wnd.
	m_nRectAdjust = 2;
}

CChildView::~CChildView()
{

}


BEGIN_MESSAGE_MAP(CChildView,CScrollView )
	//{{AFX_MSG_MAP(CChildView)
	ON_WM_PAINT()
	ON_WM_CREATE()
	ON_WM_ERASEBKGND()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CChildView message handlers

BOOL CChildView::PreCreateWindow(CREATESTRUCT& cs) 
{
	if (!CScrollView::PreCreateWindow(cs))
		return FALSE;

	cs.dwExStyle |= WS_EX_CLIENTEDGE;
	cs.style &= ~WS_BORDER;
	cs.lpszClass = AfxRegisterWndClass(CS_HREDRAW|CS_VREDRAW|CS_DBLCLKS, 
		::LoadCursor(NULL, IDC_ARROW), HBRUSH(COLOR_WINDOW+1), NULL);

	return TRUE;
}

void CChildView::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	if (m_nRectAdjust > 0)
	{
		CRect rectMain;
		CRect rect;
		GetClientRect(&rect);
		
		g_pMainFrame->GetWindowRect(&rectMain);
		g_pMainFrame->MoveWindow(rectMain.left, rectMain.top, rectMain.Width()+g_rectDlg.Width()-rect.Width(), rectMain.Height()+g_rectDlg.Height()-rect.Height(), TRUE);
		m_nRectAdjust--;
	}

	// Do not call CScrollView::OnPaint() for painting messages
}


int CChildView::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CScrollView ::OnCreate(lpCreateStruct) == -1)
		return -1;

	g_pProgressDlg->Create(IDD_DIALOG_PROGRESSDLG);
	g_pRegister->Create(IDD_DIALOG_REGISTER);
	g_pVirtualPanelDlg->Create(IDD_DIALOG_VIRTUAL_PANEL);
	g_pDebugLogDlg->Create(IDD_DIALOG_DEBUG_LOG);
	

	return 0;
}

void CChildView::OnDraw(CDC* pDC) 
{
	// TODO: Add your specialized code here and/or call the base class
	
}

BOOL CChildView::OnEraseBkgnd(CDC* pDC) 
{
	CRect rectClient, rectPicture;
	CRgn rgn1, rgn2;
	
	GetClientRect(rectClient);
	if (rectClient.Height()>g_rectDlg.Height() || rectClient.Width()>g_rectDlg.Width())
	{
		rectPicture.SetRect(rectClient.left, rectClient.top, 
			min(rectClient.right, rectClient.left+g_rectDlg.Width()),
			min(rectClient.right, rectClient.top+g_rectDlg.Height()));
		rgn1.CreateRectRgnIndirect(rectClient);
		rgn2.CreateRectRgnIndirect(rectPicture);
		if(rgn1.CombineRgn(&rgn1,&rgn2,RGN_XOR) == ERROR)
		{
			ASSERT(FALSE);
			return FALSE;
		}
		CBrush brush;
		brush.CreateSolidBrush(GetSysColor(COLOR_3DFACE));
		pDC->FillRgn(&rgn1,&brush); brush.DeleteObject();
	}
	
	return TRUE;
	//return CScrollView ::OnEraseBkgnd(pDC);
}
