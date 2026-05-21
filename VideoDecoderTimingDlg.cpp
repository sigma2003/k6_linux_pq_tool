// VideoDecoderTimingDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VideoDecoderTimingDlg.h"
#include "VideoDecoderScript.h"
#include "VideoDecoderDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CVideoDecoderDlg *g_pVideoDecoder;
/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderTimingDlg dialog


CVideoDecoderTimingDlg::CVideoDecoderTimingDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CVideoDecoderTimingDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CVideoDecoderTimingDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CVideoDecoderTimingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVideoDecoderTimingDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVideoDecoderTimingDlg, CDialog)
	//{{AFX_MSG_MAP(CVideoDecoderTimingDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderTimingDlg message handlers
