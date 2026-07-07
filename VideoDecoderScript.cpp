// VideoDecoderScript.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VideoDecoderDlg.h"
#include "VideoDecoderTimingDlg.h"
#include "VideoDecoderScriptAddDlg.h"
#include "VideoDecoderScript.h"
#include "Shlwapi.h"

#pragma comment(lib, "Shlwapi.lib")

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CVideoDecoderDlg *g_pVideoDecoder;
/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderScript dialog


CVideoDecoderScript::CVideoDecoderScript(CWnd* pParent /*=NULL*/)
	: CDialog(CVideoDecoderScript::IDD, pParent)
{
	//{{AFX_DATA_INIT(CVideoDecoderScript)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	m_bInitialed = FALSE;
	m_bEditMode = SVD_SCRIPT_EDIT_MODE_ADD;
}


void CVideoDecoderScript::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVideoDecoderScript)
	DDX_Control(pDX, IDC_LIST_SCRIPT, m_ctrlScript);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVideoDecoderScript, CDialog)
	//{{AFX_MSG_MAP(CVideoDecoderScript)
	ON_WM_SIZE()
	ON_COMMAND(ID_SVD_SCRIPT_OPEN_FILE, OnSvdScriptOpenFile)
	ON_COMMAND(ID_SVD_SCRIPT_SAVE_FILE, OnSvdScriptSaveFile)
	ON_COMMAND(ID_SVD_SCRIPT_SYNC, OnSvdScriptSync)
	ON_COMMAND(ID_SVD_ADD_NEW, OnSvdAddNew)
	ON_COMMAND(ID_SVD_SCRIPT_PASTE, OnSvdScriptPaste)
	ON_COMMAND(ID_SVD_EDIT, OnSvdEdit)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderScript message handlers

BOOL CVideoDecoderScript::OnInitDialog() 
{
	CDialog::OnInitDialog();

	m_nSrcIndex = g_pVideoDecoder->m_cmbSource.GetCurSel();

	if (!m_wndToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
		| CBRS_TOOLTIPS) ||
		!m_wndToolBar.LoadToolBar(IDR_SVD_SCRIPT))
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}
	
	m_wndToolBar.ShowWindow(SW_SHOW);
	RepositionBars(AFX_IDW_CONTROLBAR_FIRST, AFX_IDW_CONTROLBAR_LAST, 0);
	RefreshToolBar();
	
	CRect rect;
	GetClientRect(&rect);
	GetDlgItem(IDC_LIST_SCRIPT)->GetWindowRect(&m_rectScript);
	ScreenToClient(m_rectScript);
	m_cxBoderSizeLeftTop.cx = m_rectScript.left;
	m_cxBoderSizeLeftTop.cy = m_rectScript.top;
	m_cxBoderSizeRightBottom.cx = rect.right-m_rectScript.right;
	m_cxBoderSizeRightBottom.cy = rect.bottom-m_rectScript.bottom;

	CreateTable();
	RefreshList();
	RefreshToolBar();

	m_bInitialed = TRUE;
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CVideoDecoderScript::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CDialog::OnCommand(wParam, lParam);
}

BOOL CVideoDecoderScript::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CDialog::PreTranslateMessage(pMsg);
}

void CVideoDecoderScript::CreateTable()
{
	int nSize;
	CRect rectList;
	
	m_ctrlScript.SetExtendedStyle(LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);
	
	GetDlgItem(IDC_LIST_SCRIPT)->GetClientRect(&rectList);
	nSize = (rectList.Width()-18);
	
	m_ctrlScript.InsertColumn(0, "Address", LVCFMT_LEFT, nSize*90/200);
	m_ctrlScript.InsertColumn(1, "Range", LVCFMT_LEFT, nSize*55/200);
	m_ctrlScript.InsertColumn(2, "Value", LVCFMT_LEFT, nSize*55/200);
}

void CVideoDecoderScript::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	
	if (m_bInitialed)
	{
		CRect rect;
		GetClientRect(&rect);
		rect.SetRect(rect.left+m_cxBoderSizeLeftTop.cx, rect.top+m_cxBoderSizeLeftTop.cy, rect.right-m_cxBoderSizeRightBottom.cx, rect.bottom-m_cxBoderSizeRightBottom.cy);
		GetDlgItem(IDC_LIST_SCRIPT)->MoveWindow(&rect, FALSE);
		GetDlgItem(IDC_LIST_SCRIPT)->GetWindowRect(&m_rectScript);
		ScreenToClient(m_rectScript);
		Invalidate(TRUE);
	}
	
}

void CVideoDecoderScript::RefreshToolBar()
{
	m_wndToolBar.GetToolBarCtrl().CheckButton(ID_SVD_SCRIPT_SYNC, g_pVideoDecoder->m_bSyncScript[m_nSrcIndex]);
}

void CVideoDecoderScript::RefreshList()
{
	int i;
	LPSVD_SCRIPT_UNIT pScript = NULL;
	char szText[32];

	int nMax = g_pVideoDecoder->m_svdScript[m_nSrcIndex].GetSize();

	m_ctrlScript.DeleteAllItems();
	for (i = 0 ; i < nMax; i++)
	{
		DWORD dwTemp = g_pVideoDecoder->m_svdScript[m_nSrcIndex][i];
		pScript = (LPSVD_SCRIPT_UNIT)&dwTemp;
		sprintf(szText, "0x28b1%04x", *((WORD*)pScript->byAddress));
		m_ctrlScript.InsertItem(i, szText);
		sprintf(szText, "[%d:%d]", pScript->byRange>>4, pScript->byRange&0xf);
		m_ctrlScript.SetItemText(i, 1, szText);
		sprintf(szText, "0x%02x", pScript->byValue);
		m_ctrlScript.SetItemText(i, 2, szText);
	}

}

void CVideoDecoderScript::OnSvdScriptOpenFile() 
{
	CFileDialog dlg(TRUE, "v2s", "SVD script", OFN_FILEMUSTEXIST| OFN_HIDEREADONLY, "SVD script Files (*.v2s,*.txt)|*.v2s;*.txt|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
	
	if(dlg.DoModal() == IDOK)
	{
		LoadSriptFile((LPCTSTR)dlg.GetPathName(), FALSE);
		RefreshList();
	}
}

void CVideoDecoderScript::LoadSriptFile(LPCTSTR lpFile, BOOL bAppend)
{
	FILE *fp;
	
	fp = fopen(lpFile, "r");
	if (fp != NULL)
	{
		int i;
		char szLine[MAX_PATH], szCmd[MAX_PATH], szAddress[MAX_PATH], szValue[MAX_PATH], szComment[MAX_PATH], szSegment[MAX_PATH];
	
		if (!bAppend) g_pVideoDecoder->m_svdScript[m_nSrcIndex].RemoveAll();
		while (feof(fp) == 0)
		{
			memset(szCmd, 0, MAX_PATH);
			memset(szAddress, 0, MAX_PATH);
			memset(szValue, 0, MAX_PATH);
			memset(szComment, 0, MAX_PATH);
			memset(szLine, 0, MAX_PATH);
			memset(szSegment, 0, MAX_PATH);

			fgets(szLine, MAX_PATH, fp);
			{
				int nPos = 0;
				memset(szSegment, 0, sizeof(char)*MAX_PATH);

				for (i = 0; i < strlen(szLine); i++)
				{
					if (szLine[i] == ';' || i == strlen(szLine)-1)
					{
						if (i == strlen(szLine)-1) szSegment[nPos] = szLine[i];
						int nReadCnt = sscanf(szSegment, "%s %s %s # %[^\n]\n", szCmd, szAddress, szValue, szComment);
						AddScriptList(szCmd, szAddress, szValue, szComment, g_pVideoDecoder->m_svdScript[m_nSrcIndex]);
						nPos = 0;
						memset(szSegment, 0, sizeof(char)*MAX_PATH);
					}
					else
					{
						szSegment[nPos] = szLine[i];
						nPos++;
					}
				}
			}
		}
		fclose(fp);
	}
	else
		AfxMessageBox("Can't load file.");
}

void CVideoDecoderScript::LoadSriptStr(CString &str, BOOL bAppend)
{
	int i;
	char tokensep[] = "\n";
	char szLine[MAX_PATH], szCmd[MAX_PATH], szAddress[MAX_PATH], szValue[MAX_PATH], szComment[MAX_PATH], szSegment[MAX_PATH];
	char *szBuffer = new char[str.GetLength()+1];
	char *token;
	strcpy(szBuffer, (LPCTSTR)str);
	
	if (!bAppend) g_pVideoDecoder->m_svdScript[m_nSrcIndex].RemoveAll();
	token = strtok(szBuffer, tokensep);
	while (token != NULL)
	{
		memset(szCmd, 0, MAX_PATH);
		memset(szAddress, 0, MAX_PATH);
		memset(szValue, 0, MAX_PATH);
		memset(szComment, 0, MAX_PATH);
		memset(szLine, 0, MAX_PATH);
		memset(szSegment, 0, MAX_PATH);
		
		strcpy(szLine, token);
		{
			int nPos = 0;
			memset(szSegment, 0, sizeof(char)*MAX_PATH);
			
			for (i = 0; i < strlen(szLine); i++)
			{
				if (szLine[i] == ';' || i == strlen(szLine)-1)
				{
					if (i == strlen(szLine)-1) szSegment[nPos] = szLine[i];
					int nReadCnt = sscanf(szSegment, "%s %s %s # %[^\n]\n", szCmd, szAddress, szValue, szComment);
					AddScriptList(szCmd, szAddress, szValue, szComment, g_pVideoDecoder->m_svdScript[m_nSrcIndex]);
					nPos = 0;
					memset(szSegment, 0, sizeof(char)*MAX_PATH);
				}
				else
				{
					szSegment[nPos] = szLine[i];
					nPos++;
				}
			}
		}
		token = strtok(NULL, tokensep);
	}

	delete [] szBuffer;
}

void CVideoDecoderScript::SaveSriptFile(LPCTSTR lpFile)
{
	FILE *fp;
	
	fp = fopen(lpFile, "w");
	if (fp != NULL)
	{
		int i;
		LPSVD_SCRIPT_UNIT psvdScript;
		char szAddress[32], szValue[32], szComment[MAX_PATH];
		int nCount = g_pVideoDecoder->m_svdScript[m_nSrcIndex].GetSize();
		for (i = 0; i < nCount; i++)
		{
			psvdScript = (LPSVD_SCRIPT_UNIT)&g_pVideoDecoder->m_svdScript[m_nSrcIndex][i];
			sprintf(szAddress, "0x28b1%04x", *((WORD*)psvdScript->byAddress));
			sprintf(szValue, "0x%02x", psvdScript->byValue);
			sprintf(szComment, "\t#[%d:%d]", psvdScript->byRange>>4, psvdScript->byRange&0xf);
			
			fprintf(fp, "byte %s %s %s\n", szAddress, szValue, szComment);
		}
		fclose(fp);
	}
}

void CVideoDecoderScript::SaveSriptStr(CString &str)
{
	int i;
	LPSVD_SCRIPT_UNIT psvdScript;
	char szAddress[32], szValue[32], szComment[MAX_PATH];
	int nCount = g_pVideoDecoder->m_svdScript[m_nSrcIndex].GetSize();
	for (i = 0; i < nCount; i++)
	{
		psvdScript = (LPSVD_SCRIPT_UNIT)&g_pVideoDecoder->m_svdScript[m_nSrcIndex][i];
		sprintf(szAddress, "0x28b1%04x", *((WORD*)psvdScript->byAddress));
		sprintf(szValue, "0x%02x", psvdScript->byValue);
		sprintf(szComment, "\t#[%d:%d]", psvdScript->byRange>>4, psvdScript->byRange&0xf);
		
		str = str+"byte "+szAddress+" "+szValue+""+szComment+"\r\n";
	}
}

void CVideoDecoderScript::OnSvdScriptSaveFile() 
{
	CFileDialog dlg(FALSE, "v2s", "SVD script Files", OFN_OVERWRITEPROMPT, "SVD script Files (*.v2s,*.txt)|*.v2s;*.txt|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
	
	if (m_ctrlScript.GetItemCount() > 0)
	{
		if(dlg.DoModal() == IDOK)
		{
			SaveSriptFile((LPCTSTR)dlg.GetPathName());
		}
	}
}

BYTE CVideoDecoderScript::GetRangeFromComment(TCHAR *szComment)
{
	int i, j;
	char szText[32];

	for (i = 0; i < 8; i++)
	{
		for (j = 0; j < 8; j++)
		{
			sprintf(szText, "[%d:%d]", i, j);
			if (strstr(szComment, szText))
			{
				return (BYTE)((max(i, j)<<4)+min(i, j));
			}
		}
	}
	return 0x70;
}

void CVideoDecoderScript::AddScriptList(TCHAR *szCmd, TCHAR *szAddress, TCHAR *szValue, TCHAR *szComment, CDWordArray &dwData)
{
	if (StrCmp(szCmd, "byte") == 0)
	{
		if (StrStrI(szAddress, "0x28b1"))
		{
			DWORD dwAddress = _tcstoul(szAddress, 0, (szAddress[1]=='x')?16:10);
			BYTE byValue = _tcstoul(szValue, 0, (szValue[1]=='x')?16:10);
			BYTE byRange = GetRangeFromComment(szComment);
			DWORD dwTemp = (byValue<<24)+((dwAddress<<16)>>8)+byRange;
			dwData.Add(dwTemp);
		}
	}
	else if (StrCmp(szCmd, "v2") == 0)
	{
		DWORD dwAddress = _tcstoul(szAddress, 0, 16);
		BYTE byValue = _tcstoul(szValue, 0, 16);
		BYTE byRange = GetRangeFromComment(szComment);
		DWORD dwTemp = (byValue<<24)+(dwAddress<<8)+byRange;
		dwData.Add(dwTemp);
	}
}

void CVideoDecoderScript::OnSvdScriptSync() 
{
	g_pVideoDecoder->m_bSyncScript[m_nSrcIndex] = !g_pVideoDecoder->m_bSyncScript[m_nSrcIndex];
	RefreshToolBar();
}

void CVideoDecoderScript::OnSvdAddNew() 
{
	CVideoDecoderScriptAddDlg dlg;
	
	m_bEditMode = SVD_SCRIPT_EDIT_MODE_ADD;
	if (dlg.DoModal() == IDOK) RefreshList();
}

void CVideoDecoderScript::OnSvdScriptPaste() 
{
	CString str;
	CopyFromClipboard(str);
	LoadSriptStr(str, TRUE);
	RefreshList();
}

void CVideoDecoderScript::OnSvdEdit() 
{
	CVideoDecoderScriptAddDlg dlg;
	
	m_bEditMode = SVD_SCRIPT_EDIT_MODE_EDIT;
	if (dlg.DoModal() == IDOK) RefreshList();
}
