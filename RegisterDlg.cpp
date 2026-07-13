/*
*SPDX-FileContributor:  CRegisterDlg implementation, modify the read/write register address and function.
*/

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "RegisterDlg.h"
#include "ProgressDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CRegisterDlg *g_pRegister = NULL;
extern CProgressDlg *g_pProgressDlg;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CRegisterDlg dialog


CRegisterDlg::CRegisterDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CRegisterDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CRegisterDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CRegisterDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CRegisterDlg)
	DDX_Control(pDX, IDC_EDIT_CMD_STATUS, m_edtCmd);
	DDX_Control(pDX, IDC_COMBO_CMD, m_ctrlComboCmd);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CRegisterDlg, CDialog)
	//{{AFX_MSG_MAP(CRegisterDlg)
	ON_BN_CLICKED(IDC_BTN_READ, OnReadReg)
	ON_BN_CLICKED(IDC_BTN_WRITE, OnWriteReg)
	ON_BN_CLICKED(IDC_BTN_SEND_SYS_CMD, OnSendSysCmd)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CRegisterDlg message handlers

BOOL CRegisterDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_CMD);
	((CComboBox*)GetDlgItem(IDC_COMBO_READ_SIZE))->SetCurSel(0);
	((CComboBox*)GetDlgItem(IDC_COMBO_WRITE_SIZE))->SetCurSel(0);
	CFont* pFont = g_pProgressDlg->GetFont();
	m_edtCmd.SetFont(pFont);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CRegisterDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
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

BOOL CRegisterDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_RETURN)
		{
			if ((pMsg->hwnd == GetDlgItem(IDC_EDIT_READ_ADDRESS)->Detach()))
			{
				OnReadReg();
			}
			else if ((pMsg->hwnd == GetDlgItem(IDC_EDIT_WRITE_ADDRESS)->Detach()) || 
				(pMsg->hwnd == GetDlgItem(IDC_EDIT_WRITE_VALUE)->Detach()))
			{
				OnWriteReg();
			}
			else if ((pMsg->hwnd == GetDlgItem(IDC_EDIT_SYS_CMD)->Detach()))
			{
				OnSendSysCmd();
			}
			else if (m_ctrlComboCmd.GetFocus())
			{
				if (g_CFrmConnect->m_bTvConnect) RegCmd();
				else AfxMessageBox("Please connect TV first!!");
			}
		}
		else if (pMsg->wParam == 0x56)
		{
			if  (m_ctrlComboCmd.GetFocus() && GetKeyState(VK_CONTROL)<0)
			{
				char szText[65535];
				CopyFromClipboard(szText);
				if (g_CFrmConnect->m_bTvConnect) SendPasteCmd(szText);
			}
		}
		else if (pMsg->wParam==VK_ESCAPE) return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CRegisterDlg::OnReadReg() 
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	char szBuf[32], szText[32];
	int nAddress, nValue;
	GetDlgItemText(IDC_EDIT_READ_ADDRESS, szBuf, 32);
	nAddress = _tcstoul(szBuf, 0,16);

	if (((CComboBox*)GetDlgItem(IDC_COMBO_READ_SIZE))->GetCurSel() == 0)
	{
		nValue = g_CFrmConnect->ReadRegByAddr(nAddress) & 0x000000FF;
		sprintf_s(szText, "%.2x", nValue);
		SetDlgItemText(IDC_EDIT_READ_VALUE, szText);
	}
	else if (((CComboBox*)GetDlgItem(IDC_COMBO_READ_SIZE))->GetCurSel() == 1)
	{
		nValue = g_CFrmConnect->ReadRegByAddr(nAddress);
		sprintf_s(szText, "%.8x", nValue);
		SetDlgItemText(IDC_EDIT_READ_VALUE, szText);
	}
}

void CRegisterDlg::OnWriteReg() 
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	char szBuf[32];
	int nAddress, nValue;
	GetDlgItemText(IDC_EDIT_WRITE_ADDRESS, szBuf, 32);
	nAddress = _tcstoul(szBuf, 0,16);
	GetDlgItemText(IDC_EDIT_WRITE_VALUE, szBuf, 32);
	nValue = _tcstoul(szBuf, 0,16);
	//if (nAddress < 0xbe000000 || nAddress > 0xbeffffff)
	//{
	//	AfxMessageBox("Out of Range!");
	//	return;
	//}

	if (((CComboBox*)GetDlgItem(IDC_COMBO_WRITE_SIZE))->GetCurSel() == 0)
	{
		g_CFrmConnect->WriteRegByAddr( nAddress, ( (g_CFrmConnect->ReadRegByAddr(nAddress) & 0xFFFFFF00) | (nValue & 0x000000FF) ) );
	}
	else if (((CComboBox*)GetDlgItem(IDC_COMBO_WRITE_SIZE))->GetCurSel() == 1)
	{
		g_CFrmConnect->WriteRegByAddr(nAddress, nValue);
	}
}

void CRegisterDlg::RegCmd()
{
	char szText[MAX_PATH] = "", szCmd[MAX_PATH] = "", szAddr[MAX_PATH] = "", szValue[MAX_PATH] = "";
	BOOL bIsHexAddr = FALSE, bIsHexValue = FALSE, bIsWrite = FALSE;
	UINT nAddr = 0, nValue = 0;
	CString str;
	GetDlgItemText(IDC_EDIT_CMD_STATUS, str);

	GetDlgItemText(IDC_COMBO_CMD, szText, MAX_PATH);

	if (strcmp(szText, "") == 0)
	{
		str = str+"\r\n";
		CString strTmp;
		m_edtCmd.GetWindowText(strTmp);
		m_edtCmd.SetSel(0,strTmp.GetLength(),TRUE);
		m_edtCmd.ReplaceSel(str);
		return;
	}

	sscanf(szText, "%s %s %s", szCmd, szAddr, szValue);
	if (strcmp(szValue, "") != 0) bIsWrite = TRUE;
	if (szAddr[1] == 'x') bIsHexAddr = TRUE;
	if (szValue[1] == 'x') bIsHexValue = TRUE;
	nAddr = _tcstoul(szAddr, 0,bIsHexAddr?16:10);
	nValue = _tcstoul(szValue, 0,bIsHexValue?16:10);
	if (nAddr >= 0xbf000000 || strlen(szAddr) != 10)
	{
		AfxMessageBox("Address error!!");
		return;
	}

	if (strcmpi(szCmd, "byte") == 0 || strcmpi(szCmd, "v2") == 0)
	{
		//m_ctrlComboCmd.AddString(szText);
		if (strcmpi(szCmd, "v2") == 0)
		{
			nAddr = 0x0x28b10000+_tcstoul(szAddr, 0, 16);
			nValue = _tcstoul(szValue, 0, 16);
		}
		m_ctrlComboCmd.InsertString(0, szText);
		if (bIsWrite)
		{
			g_CFrmConnect->WriteRegByAddr(nAddr, (g_CFrmConnect->ReadRegByAddr(nAddr)&0xffffff00)+(nValue&0xff));
			sprintf_s(szText, "(W)0x%x: 0x%02x\r\n", nAddr, g_CFrmConnect->ReadRegByAddr(nAddr)&0xff);
			str = str+szText;
			CString strTmp;
			m_edtCmd.GetWindowText(strTmp);
			m_edtCmd.SetSel(0,strTmp.GetLength(),TRUE);
			m_edtCmd.ReplaceSel(str);
			//SetDlgItemText(IDC_EDIT_CMD_STATUS, str);
		}
		else
		{
			sprintf_s(szText, "(R)0x%x: 0x%02x\r\n", g_CFrmConnect->ReadRegByAddr(nAddr)&0xff);
			str = str+szText;
			CString strTmp;
			m_edtCmd.GetWindowText(strTmp);
			m_edtCmd.SetSel(0,strTmp.GetLength(),TRUE);
			m_edtCmd.ReplaceSel(str);
			//SetDlgItemText(IDC_EDIT_CMD_STATUS, str);
		}
	}
	else if (strcmpi(szCmd, "word") == 0)
	{
		//m_ctrlComboCmd.AddString(szText);
		m_ctrlComboCmd.InsertString(0, szText);
		if (bIsWrite)
		{
			g_CFrmConnect->WriteRegByAddr(nAddr, nValue);
			sprintf_s(szText, "(W)0x%x: 0x%08x\r\n", nAddr, g_CFrmConnect->ReadRegByAddr(nAddr));
			str = str+szText;
			CString strTmp;
			m_edtCmd.GetWindowText(strTmp);
			m_edtCmd.SetSel(0,strTmp.GetLength(),TRUE);
			m_edtCmd.ReplaceSel(str);
			//SetDlgItemText(IDC_EDIT_CMD_STATUS, str);
		}
		else
		{
			sprintf_s(szText, "(R)0x%x: 0x%08x\r\n", nAddr, g_CFrmConnect->ReadRegByAddr(nAddr));
			str = str+szText;
			CString strTmp;
			m_edtCmd.GetWindowText(strTmp);
			m_edtCmd.SetSel(0,strTmp.GetLength(),TRUE);
			m_edtCmd.ReplaceSel(str);
			//SetDlgItemText(IDC_EDIT_CMD_STATUS, str);
		}
	}
	else if (strcmpi(szCmd, "v2") == 0)
	{
		nAddr = 0x0x28b10000+_tcstoul(szAddr, 0, 16);
		nValue = _tcstoul(szValue, 0, 16);
		m_ctrlComboCmd.InsertString(0, szText);
		if (bIsWrite)
		{
			g_CFrmConnect->WriteRegByAddr(nAddr, (g_CFrmConnect->ReadRegByAddr(nAddr)&0xffffff00)+(nValue&0xff));
			sprintf_s(szText, "(W)0x%x: 0x%02x\r\n", nAddr, g_CFrmConnect->ReadRegByAddr(nAddr)&0xff);
			str = str+szText;
			CString strTmp;
			m_edtCmd.GetWindowText(strTmp);
			m_edtCmd.SetSel(0,strTmp.GetLength(),TRUE);
			m_edtCmd.ReplaceSel(str);
			//SetDlgItemText(IDC_EDIT_CMD_STATUS, str);
		}
		else
		{
			sprintf_s(szText, "(R)0x%x: 0x%02x\r\n", nAddr, g_CFrmConnect->ReadRegByAddr(nAddr)&0xff);
			str = str+szText;
			CString strTmp;
			m_edtCmd.GetWindowText(strTmp);
			m_edtCmd.SetSel(0,strTmp.GetLength(),TRUE);
			m_edtCmd.ReplaceSel(str);
			//SetDlgItemText(IDC_EDIT_CMD_STATUS, str);
		}
	}
	else
	{
		//		AfxMessageBox("Error!");
	}
	SetDlgItemText(IDC_COMBO_CMD, "");
}

void CRegisterDlg::SendPasteCmd(char* szCmd)
{
	int i, nPos = 0;
	char szText[MAX_PATH] = "", szSize[32] = "", szAddress[32] = "", szValue[32] = "", szComment[MAX_PATH] = "", szSegment[MAX_PATH] = "";
	CString str;
	GetDlgItemText(IDC_EDIT_CMD_STATUS, str);

	for (i = 0; i < strlen(szCmd); i++)
	{
		if (szCmd[i] == ';')
		{
			strset(szSize, 0);
			strset(szAddress, 0);
			strset(szValue, 0);
			strset(szComment, 0);

			sscanf(szSegment, "%s %s %s # %[^\n]\n", szSize, szAddress, szValue, szComment);
			if (strchr(szValue, '#') != NULL)
			{
				strset(szSize, 0);
				strset(szAddress, 0);
				strset(szValue, 0);
				strset(szComment, 0);

				strcpy(szValue, "");
				sscanf(szSegment, "%s %s # %[^\n]\n", szSize, szAddress, szComment);
			}
			if (strcmpi(szSize, "word") == 0 || strcmpi(szSize, "byte") == 0)
			{
				BOOL bIsHexAddr = FALSE, bIsHexValue = FALSE, bIsWrite = FALSE;
				UINT nAddr = 0, nValue = 0;
				if (strcmp(szValue, "") != 0) bIsWrite = TRUE;
				if (szAddress[1] == 'x') bIsHexAddr = TRUE;
				if (bIsWrite) if (szValue[1] == 'x') bIsHexValue = TRUE;
				nAddr = _tcstoul(szAddress, 0,bIsHexAddr?16:10);
				nValue = _tcstoul(szValue, 0,bIsHexValue?16:10);

				if (strcmpi(szSize, "byte") == 0)
				{
					//m_ctrlComboCmd.AddString(szSegment);
					m_ctrlComboCmd.InsertString(0, szSegment);
					if (bIsWrite)
					{
						g_CFrmConnect->WriteRegByAddr(nAddr, (g_CFrmConnect->ReadRegByAddr(nAddr)&0xffffff00)+(nValue&0xff));
						sprintf_s(szText, "(W)0x%x: 0x%02x\r\n", nAddr, g_CFrmConnect->ReadRegByAddr(nAddr)&0xff);
						str = str+szText;
						CString strTmp;
						m_edtCmd.GetWindowText(strTmp);
						m_edtCmd.SetSel(0,strTmp.GetLength(),TRUE);
						m_edtCmd.ReplaceSel(str);
						//SetDlgItemText(IDC_EDIT_CMD_STATUS, str);
					}
					else
					{
						sprintf_s(szText, "(R)0x%x: 0x%02x\r\n", nAddr, g_CFrmConnect->ReadRegByAddr(nAddr)&0xff);
						str = str+szText;
						CString strTmp;
						m_edtCmd.GetWindowText(strTmp);
						m_edtCmd.SetSel(0,strTmp.GetLength(),TRUE);
						m_edtCmd.ReplaceSel(str);
						//SetDlgItemText(IDC_EDIT_CMD_STATUS, str);
					}
				}
				else if (strcmpi(szSize, "word") == 0)
				{
					//m_ctrlComboCmd.AddString(szSegment);
					m_ctrlComboCmd.InsertString(0, szSegment);
					if (bIsWrite)
					{
						g_CFrmConnect->WriteRegByAddr(nAddr, nValue);
						sprintf_s(szText, "(W)0x%x: 0x%08x\r\n", nAddr, g_CFrmConnect->ReadRegByAddr(nAddr));
						str = str+szText;
						CString strTmp;
						m_edtCmd.GetWindowText(strTmp);
						m_edtCmd.SetSel(0,strTmp.GetLength(),TRUE);
						m_edtCmd.ReplaceSel(str);
						//SetDlgItemText(IDC_EDIT_CMD_STATUS, str);
					}
					else
					{
						sprintf_s(szText, "(R)0x%x: 0x%08x\r\n", nAddr, g_CFrmConnect->ReadRegByAddr(nAddr));
						str = str+szText;
						CString strTmp;
						m_edtCmd.GetWindowText(strTmp);
						m_edtCmd.SetSel(0,strTmp.GetLength(),TRUE);
						m_edtCmd.ReplaceSel(str);
						//SetDlgItemText(IDC_EDIT_CMD_STATUS, str);
					}
				}

				//AddCmdList(szSize, szAddress, szValue, szComment, pBatchData);
			}
			nPos = 0;
			memset(szSegment, 0, sizeof(char)*MAX_PATH);
		}
		else if (szCmd[i] == '\n')
		{
			strset(szSize, 0);
			strset(szAddress, 0);
			strset(szValue, 0);
			strset(szComment, 0);

			sscanf(szSegment, "%s %s %s # %[^\n]\n", szSize, szAddress, szValue, szComment);
			if (strchr(szValue, '#') != NULL)
			{
				strset(szSize, 0);
				strset(szAddress, 0);
				strset(szValue, 0);
				strset(szComment, 0);

				strcpy(szValue, "");
				sscanf(szSegment, "%s %s # %[^\n]\n", szSize, szAddress, szComment);
			}
			if (strcmpi(szSize, "word") == 0 || strcmpi(szSize, "byte") == 0)
			{
				BOOL bIsHexAddr = FALSE, bIsHexValue = FALSE, bIsWrite = FALSE;
				UINT nAddr = 0, nValue = 0;
				if (strcmp(szValue, "") != 0) bIsWrite = TRUE;
				if (szAddress[1] == 'x') bIsHexAddr = TRUE;
				if (bIsWrite) if (szValue[1] == 'x') bIsHexValue = TRUE;
				nAddr = _tcstoul(szAddress, 0,bIsHexAddr?16:10);
				nValue = _tcstoul(szValue, 0,bIsHexValue?16:10);

				if (strcmpi(szSize, "byte") == 0)
				{
					//m_ctrlComboCmd.AddString(szSegment);
					m_ctrlComboCmd.InsertString(0, szSegment);
					if (bIsWrite)
					{
						g_CFrmConnect->WriteRegByAddr(nAddr, (g_CFrmConnect->ReadRegByAddr(nAddr)&0xffffff00)+(nValue&0xff));
						sprintf_s(szText, "(W)0x%x: 0x%02x\r\n", nAddr, g_CFrmConnect->ReadRegByAddr(nAddr)&0xff);
						str = str+szText;
						CString strTmp;
						m_edtCmd.GetWindowText(strTmp);
						m_edtCmd.SetSel(0,strTmp.GetLength(),TRUE);
						m_edtCmd.ReplaceSel(str);
						//SetDlgItemText(IDC_EDIT_CMD_STATUS, str);
					}
					else
					{
						sprintf_s(szText, "(R)0x%x: 0x%02x\r\n", nAddr, g_CFrmConnect->ReadRegByAddr(nAddr)&0xff);
						str = str+szText;
						CString strTmp;
						m_edtCmd.GetWindowText(strTmp);
						m_edtCmd.SetSel(0,strTmp.GetLength(),TRUE);
						m_edtCmd.ReplaceSel(str);
						//SetDlgItemText(IDC_EDIT_CMD_STATUS, str);
					}
				}
				else if (strcmpi(szSize, "word") == 0)
				{
					//m_ctrlComboCmd.AddString(szSegment);
					m_ctrlComboCmd.InsertString(0, szSegment);
					if (bIsWrite)
					{
						g_CFrmConnect->WriteRegByAddr(nAddr, nValue);
						sprintf_s(szText, "(W)0x%x: 0x%08x\r\n", nAddr, g_CFrmConnect->ReadRegByAddr(nAddr));
						str = str+szText;
						CString strTmp;
						m_edtCmd.GetWindowText(strTmp);
						m_edtCmd.SetSel(0,strTmp.GetLength(),TRUE);
						m_edtCmd.ReplaceSel(str);
						//SetDlgItemText(IDC_EDIT_CMD_STATUS, str);
					}
					else
					{
						sprintf_s(szText, "(R)0x%x: 0x%08x\r\n", nAddr, g_CFrmConnect->ReadRegByAddr(nAddr));
						str = str+szText;
						CString strTmp;
						m_edtCmd.GetWindowText(strTmp);
						m_edtCmd.SetSel(0,strTmp.GetLength(),TRUE);
						m_edtCmd.ReplaceSel(str);
						//SetDlgItemText(IDC_EDIT_CMD_STATUS, str);
					}
				}

				//AddCmdList(szSize, szAddress, szValue, szComment, pBatchData);
			}
			nPos = 0;
			memset(szSegment, 0, sizeof(char)*MAX_PATH);
		}
		else if (i == strlen(szCmd)-1)
		{
			strset(szSize, 0);
			strset(szAddress, 0);
			strset(szValue, 0);
			strset(szComment, 0);

			szSegment[nPos] = szCmd[i];
			sscanf(szSegment, "%s %s %s # %[^\n]\n", szSize, szAddress, szValue, szComment);
			if (strchr(szValue, '#') != NULL)
			{
				strset(szSize, 0);
				strset(szAddress, 0);
				strset(szValue, 0);
				strset(szComment, 0);

				strcpy(szValue, "");
				sscanf(szSegment, "%s %s # %[^\n]\n", szSize, szAddress, szComment);
			}
			if (strcmpi(szSize, "word") == 0 || strcmpi(szSize, "byte") == 0)
			{
				BOOL bIsHexAddr = FALSE, bIsHexValue = FALSE, bIsWrite = FALSE;
				UINT nAddr = 0, nValue = 0;
				if (strcmp(szValue, "") != 0) bIsWrite = TRUE;
				if (szAddress[1] == 'x') bIsHexAddr = TRUE;
				if (bIsWrite) if (szValue[1] == 'x') bIsHexValue = TRUE;
				nAddr = _tcstoul(szAddress, 0,bIsHexAddr?16:10);
				nValue = _tcstoul(szValue, 0,bIsHexValue?16:10);

				if (strcmpi(szSize, "byte") == 0)
				{
					//m_ctrlComboCmd.AddString(szSegment);
					m_ctrlComboCmd.InsertString(0, szSegment);
					if (bIsWrite)
					{
						g_CFrmConnect->WriteRegByAddr(nAddr, (g_CFrmConnect->ReadRegByAddr(nAddr)&0xffffff00)+(nValue&0xff));
						sprintf_s(szText, "(W)0x%x: 0x%02x\r\n", nAddr, g_CFrmConnect->ReadRegByAddr(nAddr)&0xff);
						str = str+szText;
						CString strTmp;
						m_edtCmd.GetWindowText(strTmp);
						m_edtCmd.SetSel(0,strTmp.GetLength(),TRUE);
						m_edtCmd.ReplaceSel(str);
						//SetDlgItemText(IDC_EDIT_CMD_STATUS, str);
					}
					else
					{
						sprintf_s(szText, "(R)0x%x: 0x%02x\r\n", nAddr, g_CFrmConnect->ReadRegByAddr(nAddr)&0xff);
						str = str+szText;
						CString strTmp;
						m_edtCmd.GetWindowText(strTmp);
						m_edtCmd.SetSel(0,strTmp.GetLength(),TRUE);
						m_edtCmd.ReplaceSel(str);
						//SetDlgItemText(IDC_EDIT_CMD_STATUS, str);
					}
				}
				else if (strcmpi(szSize, "word") == 0)
				{
					//m_ctrlComboCmd.AddString(szSegment);
					m_ctrlComboCmd.InsertString(0, szSegment);
					if (bIsWrite)
					{
						g_CFrmConnect->WriteRegByAddr(nAddr, nValue);
						sprintf_s(szText, "(W)0x%x: 0x%08x\r\n", nAddr, g_CFrmConnect->ReadRegByAddr(nAddr));
						str = str+szText;
						CString strTmp;
						m_edtCmd.GetWindowText(strTmp);
						m_edtCmd.SetSel(0,strTmp.GetLength(),TRUE);
						m_edtCmd.ReplaceSel(str);
						//SetDlgItemText(IDC_EDIT_CMD_STATUS, str);
					}
					else
					{
						sprintf_s(szText, "(R)0x%x: 0x%08x\r\n", nAddr, g_CFrmConnect->ReadRegByAddr(nAddr));
						str = str+szText;
						CString strTmp;
						m_edtCmd.GetWindowText(strTmp);
						m_edtCmd.SetSel(0,strTmp.GetLength(),TRUE);
						m_edtCmd.ReplaceSel(str);
						//SetDlgItemText(IDC_EDIT_CMD_STATUS, str);
					}
				}

				//AddCmdList(szSize, szAddress, szValue, szComment, pBatchData);
			}
			nPos = 0;
			memset(szSegment, 0, sizeof(char)*MAX_PATH);
		}
		else
		{
			szSegment[nPos] = szCmd[i];
			nPos++;
		}
	}
	SetDlgItemText(IDC_COMBO_CMD, "");
}

void CRegisterDlg::AddCmdFromEdit(LPCTSTR pCmd)
{
	TRACE("%s\n", pCmd);
	m_ctrlComboCmd.SetWindowText(pCmd);
}

void CRegisterDlg::OnSendSysCmd() 
{
	CString str;
	GetDlgItemText(IDC_EDIT_SYS_CMD, str);

	//add OnSendSysCmd Code!!
}
