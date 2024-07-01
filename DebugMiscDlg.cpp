#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "DebugMiscDlg.h"
#include "VirtualPanelDlg.h"
#include "Connect.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CVirtualPanelDlg* g_pVirtualPanelDlg;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CDebugMiscDlg dialog


CDebugMiscDlg::CDebugMiscDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDebugMiscDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDebugMiscDlg)
	m_strBMax = _T("");
	m_strBMax2 = _T("");
	m_strBMin = _T("");
	m_strBMin2 = _T("");
	m_strGMax = _T("");
	m_strGMax2 = _T("");
	m_strGMin = _T("");
	m_strGMin2 = _T("");
	m_strRMax = _T("");
	m_strRMax2 = _T("");
	m_strRMin = _T("");
	m_strRMin2 = _T("");
	//}}AFX_DATA_INIT
}

void CDebugMiscDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDebugMiscDlg)
	DDX_Text(pDX, IDC_EDIT_B_MAX, m_strBMax);
	DDX_Text(pDX, IDC_EDIT_B_MAX2, m_strBMax2);
	DDX_Text(pDX, IDC_EDIT_B_MIN, m_strBMin);
	DDX_Text(pDX, IDC_EDIT_B_MIN2, m_strBMin2);
	DDX_Text(pDX, IDC_EDIT_G_MAX, m_strGMax);
	DDX_Text(pDX, IDC_EDIT_G_MAX2, m_strGMax2);
	DDX_Text(pDX, IDC_EDIT_G_MIN, m_strGMin);
	DDX_Text(pDX, IDC_EDIT_G_MIN2, m_strGMin2);
	DDX_Text(pDX, IDC_EDIT_R_MAX, m_strRMax);
	DDX_Text(pDX, IDC_EDIT_R_MAX2, m_strRMax2);
	DDX_Text(pDX, IDC_EDIT_R_MIN, m_strRMin);
	DDX_Text(pDX, IDC_EDIT_R_MIN2, m_strRMin2);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDebugMiscDlg, CDialog)
	//{{AFX_MSG_MAP(CDebugMiscDlg)
	ON_BN_CLICKED(IDC_BTN_VIRTUAL_PANEL, OnVirtualPanel)
	ON_BN_CLICKED(IDC_BTN_SCH_WND, OnSchWnd)
	ON_BN_CLICKED(IDC_BTN_SCH_ALL, OnSchAll)
	ON_BN_CLICKED(IDC_BTN_FILE_LOAD, OnFileLoad)
	ON_BN_CLICKED(IDC_BTN_CUT, OnCut)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDebugMiscDlg message handlers

BOOL CDebugMiscDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	g_pVirtualPanelDlg->AttachCallbackWnd(VP_DEBUG_SCH_COLOR, GetDataCall, this);
	
	SetDlgItemInt(IDC_EDIT_START_POS, 0);
	SetDlgItemInt(IDC_EDIT_END_POS, 10000);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CDebugMiscDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;
	else
	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CDebugMiscDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	
	switch (wNotify)
	{
	case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
		if (nCtrlID == 1)
			return TRUE;
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CDebugMiscDlg::OnVirtualPanel() 
{
	g_pVirtualPanelDlg->ShowWindow(!g_pVirtualPanelDlg->IsWindowVisible());
	g_pVirtualPanelDlg->EnableADIMark(g_pVirtualPanelDlg->IsWindowVisible(), g_pVirtualPanelDlg->IsWindowVisible());
}

void CDebugMiscDlg::GetSearch()
{
	if (g_CFrmConnect->m_bTvConnect)
	{
#define reg_adix_sch_csel	0x5840fca9
#define sta_xp_color_max    0x5840fcf8
#define sta_xp_color_min    0x5840fcfc
#define sta_xp_color_max_g	0x5840fe68
#define sta_xp_color_min_g	0x5840fe6c
#define sta_xp_color_max_b	0x5840fe70
#define sta_xp_color_min_b	0x5840fe74
#define sta_xp_color_max_r	0x5840fe78
#define sta_xp_color_min_r	0x5840fe7c
		
		UINT nTemp = g_CFrmConnect->ReadRegByAddr(0x5840fca8)&0xfffffcfd;
		UINT nValue = 0;
		char szText[32];
		g_CFrmConnect->WriteRegByAddr(0x5840fca8, nTemp);
		Sleep(100);
		g_CFrmConnect->WriteRegByAddr(0x5840fca8, nTemp+(1<<1));
		Sleep(100);
		nValue = g_CFrmConnect->ReadRegByAddr(sta_xp_color_max);
		SetDlgItemInt(IDC_EDIT_G_MAX, nValue);
		sprintf(szText, "%.2lf", (double)nValue/4);
		SetDlgItemText(IDC_EDIT_G_MAX2, szText);
		nValue = g_CFrmConnect->ReadRegByAddr(sta_xp_color_min);
		SetDlgItemInt(IDC_EDIT_G_MIN, nValue);
		sprintf(szText, "%.2lf", (double)nValue/4);
		SetDlgItemText(IDC_EDIT_G_MIN2, szText);
		g_CFrmConnect->WriteRegByAddr(0x5840fca8, nTemp+(1<<8));
		Sleep(100);
		g_CFrmConnect->WriteRegByAddr(0x5840fca8, nTemp+(1<<8)+(1<<1));
		Sleep(100);
		nValue = g_CFrmConnect->ReadRegByAddr(sta_xp_color_max);
		SetDlgItemInt(IDC_EDIT_B_MAX, nValue);
		sprintf(szText, "%.2lf", (double)nValue/4);
		SetDlgItemText(IDC_EDIT_B_MAX2, szText);
		nValue = g_CFrmConnect->ReadRegByAddr(sta_xp_color_min);
		SetDlgItemInt(IDC_EDIT_B_MIN, nValue);
		sprintf(szText, "%.2lf", (double)nValue/4);
		SetDlgItemText(IDC_EDIT_B_MIN2, szText);
		g_CFrmConnect->WriteRegByAddr(0x5840fca8, nTemp+(2<<8));
		Sleep(100);
		g_CFrmConnect->WriteRegByAddr(0x5840fca8, nTemp+(2<<8)+(1<<1));
		Sleep(100);
		nValue = g_CFrmConnect->ReadRegByAddr(sta_xp_color_max);
		SetDlgItemInt(IDC_EDIT_R_MAX, nValue);
		sprintf(szText, "%.2lf", (double)nValue/4);
		SetDlgItemText(IDC_EDIT_R_MAX2, szText);
		nValue = g_CFrmConnect->ReadRegByAddr(sta_xp_color_min);
		SetDlgItemInt(IDC_EDIT_R_MIN, nValue);
		sprintf(szText, "%.2lf", (double)nValue/4);
		SetDlgItemText(IDC_EDIT_R_MIN2, szText);
	}
	else
	{
		AfxMessageBox("Please connect TV first!");
	}
}

void CDebugMiscDlg::OnSchWnd() 
{
	GetSearch();
}

void CDebugMiscDlg::OnSchAll() 
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first!");
		return;
	}
	g_pVirtualPanelDlg->EnableADIMark(FALSE, FALSE);
	GetSearch();
}

void CDebugMiscDlg::OnFileLoad() 
{

	CFileDialog dlg(TRUE, "ts", "Stream", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, "Transfer Stream Files (*.ts, *.tp, *.trp)|*.ts;*.tp;*.trp|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
//		FILE *fp;
		HANDLE hd=CreateFile(dlg.GetPathName(),GENERIC_READ,NULL,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
//		fp = fopen(dlg.GetPathName(), "rb");
/*
		if (fp != NULL)
		{
			long int lFileLength= filelength(fileno(fp));
			SetDlgItemInt(IDC_EDIT_FILE_SIZE, lFileLength, FALSE);
			SetDlgItemText(IDC_EDIT_FILE, (LPCTSTR)dlg.GetPathName());
		}
		fclose(fp);
*/
		if (hd!=INVALID_HANDLE_VALUE)
		{
			DWORD dwSizeLow, dwSizeHigh;
			__int64 n64SizeLow, n64SizeHigh;
			__int64 nSizeLow, nSizeHigh;
			unsigned long lSizeLow, lSizeHigh;
			dwSizeLow = GetFileSize(hd, &dwSizeHigh);
			n64SizeLow = dwSizeLow;
			n64SizeHigh = dwSizeHigh;
			m_nFileLength = (n64SizeHigh<<32) + n64SizeLow;
			nSizeLow = m_nFileLength%1000000000;
			nSizeHigh = m_nFileLength/1000000000;
			lSizeLow = nSizeLow;
			lSizeHigh = nSizeHigh;

			char szText[MAX_PATH];
			if (nSizeHigh == 0)
				sprintf(szText, "%ld", lSizeLow);
			else
				sprintf(szText, "%d%09ld", lSizeHigh, lSizeLow);

			SetDlgItemText(IDC_EDIT_FILE_SIZE, szText);
			SetDlgItemText(IDC_EDIT_FILE, (LPCTSTR)dlg.GetPathName());
			CloseHandle(hd);
		}
	}
}

void CDebugMiscDlg::OnCut() 
{
	char szFile[MAX_PATH];
	CString strFile;

	GetDlgItemText(IDC_EDIT_FILE, strFile);
	sprintf(szFile, "%s", (LPCTSTR)strFile);
	if (strcmp(szFile, "") == 0) return;
	//FILE *fpin;
	FILE *fpout;
	//fpin = fopen(szFile, "rb");
	HANDLE hd=CreateFile(strFile,GENERIC_READ,NULL,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);

//	if (fpin != NULL)
	{
		CFileDialog dlg(FALSE, "ts", "Stream_Cut", OFN_OVERWRITEPROMPT, "Transfer Stream Files (*.ts, *.tp, *.trp)|*.ts;*.tp;*.trp|All Files (*.*)|*.*||", this);
		if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

		if(dlg.DoModal() == IDOK)
		{

			fpout = fopen(dlg.GetPathName(), "wb");

			if (fpout != NULL)
			{
				//unsigned long n64Length = filelength(fileno(fpin));
				//unsigned long n64LengthSub = n64Length%1024;
				//n64Length = n64Length/1024;
				char szStart[MAX_PATH] = "", szEnd[MAX_PATH] = "";
				GetDlgItemText(IDC_EDIT_START_POS, szStart, MAX_PATH);
				GetDlgItemText(IDC_EDIT_END_POS, szEnd, MAX_PATH);
				__int64 n64Start, n64End;

				if (((CButton*)GetDlgItem(IDC_CHECK_USE_REALSIZE))->GetCheck())
				{
					n64Start = (__int64)GetDlgItemInt(IDC_EDIT_START_POS, NULL, FALSE);
					n64End = (__int64)GetDlgItemInt(IDC_EDIT_END_POS, NULL, FALSE);
				}
				else
				{
					n64Start = (__int64)GetDlgItemInt(IDC_EDIT_START_POS, NULL, FALSE)*m_nFileLength/10000;
					n64End = (__int64)GetDlgItemInt(IDC_EDIT_END_POS, NULL, FALSE)*m_nFileLength/10000;
				}

				__int64 n64Total = n64End-n64Start;
				__int64 n64Pos = 0;
				char fBuf[65535];
				DWORD dwReadByte;
				__int64 n64StartHigh = n64Start/0xffffffff;
				CProgressCtrl* pProgress = (CProgressCtrl*)GetDlgItem(IDC_PROGRESS);

				if (n64Start >= 0 && n64End > n64Start && n64End <= m_nFileLength)
				{
					SetFilePointer(hd, n64Start%0xffffffff, (LONG*)&n64StartHigh, FILE_BEGIN);
					n64Pos = n64Start;
					//fseek(fpin, n64Start, SEEK_SET);
					while (n64Pos < n64End)
					{
						//n64Pos = ftell(fpin);
						pProgress->SetPos((n64Pos-n64Start)*100/n64Total);
						if (n64Pos == n64End) break;
						if (n64End-n64Pos < 65535)
						{
							ReadFile(hd, fBuf, n64End-n64Pos, &dwReadByte, NULL);
							//n64Read = fread(fBuf, sizeof(char), n64End-n64Pos, fpin);
							n64Pos = n64End;
						}
						else
						{
							ReadFile(hd, fBuf, 65535, &dwReadByte, NULL);
							//n64Read = fread(fBuf, sizeof(char), 65535, fpin);
							n64Pos += 65535;
						}

						fwrite(fBuf, sizeof(char), dwReadByte, fpout);
					}
					pProgress->SetPos(100);
				}
			}
			fclose(fpout);
		}
	}
//	fclose(fpin);
}

void CALLBACK CDebugMiscDlg::GetDataCall(CWnd* pParentWnd)
{
	CDebugMiscDlg* pThis = (CDebugMiscDlg*)pParentWnd;
	pThis->GetSearch();
}

void CDebugMiscDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	if (::IsWindow(g_pVirtualPanelDlg->m_hWnd)) g_pVirtualPanelDlg->ShowWindow(SW_HIDE);
	
}
