/*
*SPDX-FileContributor:  setup implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "MainFrm.h"
#include "SetupDlg.h"
#include "GammaSetupDlg.h"
#include "TargetDlg.h"
#include "PanelSetDlg.h"
#include "Dbt.h"
#include "Winsock2.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern void K6LinuxUartDisconnect();
static void K6LinuxRefreshPorts(CComboBox* pCombo, DWORD* pSelectedPort, BOOL preserveSelection)
{
    if (!pCombo || !pSelectedPort) return;
    DWORD previous = preserveSelection ? *pSelectedPort : 0;
    pCombo->ResetContent();

    char deviceName[24];
    char target[512];
    for (DWORD port = 1; port <= 256; ++port)
    {
        sprintf_s(deviceName, sizeof(deviceName), "COM%lu", (unsigned long)port);
        if (QueryDosDeviceA(deviceName, target, sizeof(target)) != 0)
            pCombo->AddString(deviceName);
    }

    int selected = CB_ERR;
    if (previous != 0)
    {
        sprintf_s(deviceName, sizeof(deviceName), "COM%lu", (unsigned long)previous);
        selected = pCombo->FindStringExact(-1, deviceName);
    }
    if (selected == CB_ERR && pCombo->GetCount() > 0)
        selected = 0;
    pCombo->SetCurSel(selected);

    if (selected == CB_ERR)
    {
        *pSelectedPort = 0;
    }
    else
    {
        CString label;
        pCombo->GetLBText(selected, label);
        *pSelectedPort = (DWORD)atoi((LPCSTR)label + 3);
    }
}

static void K6LinuxSelectBaud(CComboBox* pCombo, DWORD baud)
{
    if (!pCombo) return;
    char name[20];
    sprintf_s(name, sizeof(name), "%lu", (unsigned long)baud);
    int idx = pCombo->FindStringExact(-1, name);
    if (idx == CB_ERR) idx = pCombo->AddString(name);
    if (idx != CB_ERR) pCombo->SetCurSel(idx);
}
extern CMainFrame *g_pMainFrame;
extern CTargetDlg *g_pTarget;
/////////////////////////////////////////////////////////////////////////////
// CSetupDlg dialog

CSetupDlg::CSetupDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSetupDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSetupDlg)
	m_strPassword = _T("");
	m_bDlgShow = FALSE;

	m_nImportInterlace = FALSE;
	m_nImportDSSharpness = FALSE;
	m_nImportDC = FALSE;

	m_strMsg = _T("");
	m_strPercent = _T("0");
	//}}AFX_DATA_INIT

	m_nChipIDSel = CHIP_ID_UIS6780;
	m_nConnectionType = UART_TYPE;
	dwBaudRate = 921600;
	dwCABaudRate = 115200;
	dwDiagPort = 0;
	dwIpAddress = 0;
	dwIpPort = 36666;

	m_CaMode = 2;
}

void CSetupDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSetupDlg)
	DDX_Control(pDX, IDC_STATIC_PERCENT, m_ctrlStaticPercent);
	DDX_Control(pDX, IDC_PROGRESS, m_ctrlProgress);
	DDX_Control(pDX, IDC_STATIC_MESSAGE, m_ctrlStaticMsg);
	DDX_Text(pDX, IDC_STATIC_MESSAGE, m_strMsg);
	DDX_Text(pDX, IDC_STATIC_PERCENT, m_strPercent);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CSetupDlg, CDialog)
	//{{AFX_MSG_MAP(CSetupDlg)
	ON_WM_PAINT()
	ON_WM_DEVICECHANGE() 
	ON_BN_CLICKED(IDC_BTN_CONNECT_TV, OnConnectTV)
	ON_BN_CLICKED(IDC_BTN_SAVE_SETTING, OnSaveSetting)
	ON_BN_CLICKED(IDC_BTN_LOAD_SETTING, OnLoadSetting)
	ON_BN_CLICKED(IDC_BTN_CHANGE_DIR, OnChangeDir)
	ON_BN_CLICKED(IDC_BTN_DISCONNECT_TV, OnDisconnectTV)

	ON_BN_CLICKED(IDC_BTN_CONNECT_CA, OnConnectCA)
	ON_BN_CLICKED(IDC_BTN_DISCONNECT_CA, OnDisConnectCA)

	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSetupDlg message handlers

BOOL CSetupDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();


	//×¢²á²å°ÎÊÂ¼þ
	HDEVNOTIFY hDevNotify;
	DEV_BROADCAST_DEVICEINTERFACE NotifacationFiler;
	ZeroMemory(&NotifacationFiler,sizeof(DEV_BROADCAST_DEVICEINTERFACE));
	NotifacationFiler.dbcc_size = sizeof(DEV_BROADCAST_DEVICEINTERFACE);
	NotifacationFiler.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;

	for(int i=0;i<sizeof(GUID_DEVINTERFACE_LSIT)/sizeof(GUID);i++)
	{
		NotifacationFiler.dbcc_classguid = GUID_DEVINTERFACE_LSIT[i];//GetCurrentUSBGUID();//m_usb->GetDriverGUID();

		hDevNotify = RegisterDeviceNotification(m_hWnd,&NotifacationFiler,DEVICE_NOTIFY_WINDOW_HANDLE);
	} 
#ifdef CUSTOMER
	int i;
	int nDlg[] = {	
#ifndef CUSTOMER_SHOW_CHIP_SEL
					IDC_COMBO_CHIP_SET,
					IDC_STATIC_CHIP_SET,
#endif
				};

	for (i = 0; i < sizeof(nDlg)/sizeof(nDlg[0]); i++)
	{
		GetDlgItem(nDlg[i])->EnableWindow(FALSE);
		GetDlgItem(nDlg[i])->ShowWindow(SW_HIDE);
	}
#else
#endif

	GetWindowRect(&g_rectDlg);

	
	// Message
//	m_pqTable.m_pStaticMsg = m_pStaticMsg = &m_ctrlStaticMsg;
//	m_pqTable.m_pProgress = m_pProgress = &m_ctrlProgress;
//	m_pqTable.m_pStaticPercent = m_pStaticPercent = &m_ctrlStaticPercent;
//	m_pProgress->SetRange(0, 100);
//	m_ctrlProgress.SetPos(atoi(m_strPercent));
	g_bEnableCompress = TRUE;
	
	//Chip Set
	((CComboBox*)GetDlgItem(IDC_COMBO_CHIP_SET))->SetCurSel(CHIP_ID_UIS6780);

	if (g_FrmConnect.m_bTvConnect && m_nConnectionType == UART_TYPE)
		GetDlgItem(IDC_COMBO_CHIP_SET)->SetWindowTextA("K6Linux");
	
	//Connection Type
	{
		CComboBox* pType = (CComboBox*)GetDlgItem(IDC_COMBO_CONNECTION_TYPE);
		int idx;

		pType->ResetContent();
		idx = pType->AddString("UART");
		pType->SetItemData(idx, UART_TYPE);
		pType->SetCurSel(idx);
		m_nConnectionType = UART_TYPE;
	}

	((CStatic*)GetDlgItem(IDC_STATIC_BAUD_RATE))->ShowWindow(m_nConnectionType == UART_TYPE);
	((CComboBox*)GetDlgItem(IDC_COMBO_BAUD_RATE))->ShowWindow(m_nConnectionType == UART_TYPE);
	((CStatic*)GetDlgItem(IDC_STATIC_DIAG_PORT))->ShowWindow(m_nConnectionType == UART_TYPE);
	((CComboBox*)GetDlgItem(IDC_COMBO_DIAG_PORT))->ShowWindow(m_nConnectionType == UART_TYPE);

	((CStatic*)GetDlgItem(IDC_STATIC_IP_ADDRESS))->ShowWindow(m_nConnectionType == ETHERNET_TYPE);
	((CEdit*)GetDlgItem(IDC_EDIT_IP_ADDRESS))->ShowWindow(m_nConnectionType == ETHERNET_TYPE);
	((CStatic*)GetDlgItem(IDC_STATIC_SOCKET_PORT))->ShowWindow(m_nConnectionType == ETHERNET_TYPE);
	((CEdit*)GetDlgItem(IDC_EDIT_SOCKET_PORT))->ShowWindow(m_nConnectionType == ETHERNET_TYPE);

	//Uart
	InitBaudRate((CComboBox*)GetDlgItem(IDC_COMBO_BAUD_RATE));
	InitBaudRate((CComboBox*)GetDlgItem(IDC_COMBO_CA_BAUD_RATE));
	K6LinuxSelectBaud((CComboBox*)GetDlgItem(IDC_COMBO_BAUD_RATE), dwBaudRate);
	SetComboSelect((CComboBox*)GetDlgItem(IDC_COMBO_CA_BAUD_RATE), dwCABaudRate);

	K6LinuxRefreshPorts((CComboBox*)GetDlgItem(IDC_COMBO_DIAG_PORT), &dwDiagPort, TRUE);

	//Ethernet
	SetDlgItemText(IDC_EDIT_IP_ADDRESS,"127.0.0.1");
	SetDlgItemInt(IDC_EDIT_SOCKET_PORT, 10000);
	//(CEdit*)GetDlgItem(IDC_EDIT_IP_ADDRESS)->SetDlgItemText();
	//(CEdit*)GetDlgItem(IDC_EDIT_SOCKET_PORT)->SetDlgItemInt(10000);
	
	((CComboBox*)GetDlgItem(IDC_COMBO_CA_MODEL))->SetCurSel(m_CaMode);
	SetComboSelect((CComboBox*)GetDlgItem(IDC_COMBO_DELAY_TIME), g_nDelayTime);


	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_STATUS_TV))->SetEventMask(((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_STATUS_TV))->GetEventMask() | ENM_MOUSEEVENTS);
	// Dir
	((CButton*)GetDlgItem(IDC_CHECK_FIND_DIR_FIRST))->SetCheck(g_bUseWorkDirDefault);

	UpdateConnectionItem();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CSetupDlg::GetDiagPort() 
{
    CComboBox* combo = (CComboBox*)GetDlgItem(IDC_COMBO_DIAG_PORT);
    int index = combo->GetCurSel();
    if (index == CB_ERR) { dwDiagPort = 0; return; }
    CString name;
    combo->GetLBText(index, name);
    dwDiagPort = (DWORD)atoi((LPCSTR)name + 3); // "COM12" -> 12
}

void CSetupDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	SetDlgItemText(IDC_STATIC_DIR, g_szWorkDir);

	((CButton*)GetDlgItem(IDC_CHECK_COMPRESS_EN))->SetCheck(g_bEnableCompress);
	SetComboSelect((CComboBox*)GetDlgItem(IDC_COMBO_DELAY_TIME), g_nDelayTime);

	// Do not call CDialog::OnPaint() for painting messages
}

BOOL CSetupDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	char szText[32];
	int nIndex = 0;

	switch (wNotify)
	{
		case CBN_SELCHANGE:

			if (nCtrlID == IDC_COMBO_CHIP_SET)
			{
				m_nChipIDSel = ((CComboBox*)GetDlgItem(IDC_COMBO_CHIP_SET))->GetCurSel();
				GetDlgItem(IDC_COMBO_CHIP_SET)->GetWindowText(szText, 32);
				if (strcmp(szText, "UIS6780") == 0)
				{
					g_nChipID = CHIP_ID_UIS6780;
				}
				else if (strcmp(szText, "UIS6761"))
				{
					g_nChipID = CHIP_ID_UIS6761;
				}
//				SetChipSeperateFun();
			}
			else if(nCtrlID == IDC_COMBO_CONNECTION_TYPE)
			{
				CComboBox* pType = (CComboBox*)GetDlgItem(IDC_COMBO_CONNECTION_TYPE);
				int sel = pType->GetCurSel();

				m_nConnectionType = (sel == CB_ERR) ? UART_TYPE : (DWORD)pType->GetItemData(sel);

				((CStatic*)GetDlgItem(IDC_STATIC_BAUD_RATE))->ShowWindow(m_nConnectionType == UART_TYPE);
				((CComboBox*)GetDlgItem(IDC_COMBO_BAUD_RATE))->ShowWindow(m_nConnectionType == UART_TYPE);
				((CStatic*)GetDlgItem(IDC_STATIC_DIAG_PORT))->ShowWindow(m_nConnectionType == UART_TYPE);
				((CComboBox*)GetDlgItem(IDC_COMBO_DIAG_PORT))->ShowWindow(m_nConnectionType == UART_TYPE);
				
				((CStatic*)GetDlgItem(IDC_STATIC_IP_ADDRESS))->ShowWindow(m_nConnectionType == ETHERNET_TYPE);
				((CEdit*)GetDlgItem(IDC_EDIT_IP_ADDRESS))->ShowWindow(m_nConnectionType == ETHERNET_TYPE);
				((CStatic*)GetDlgItem(IDC_STATIC_SOCKET_PORT))->ShowWindow(m_nConnectionType == ETHERNET_TYPE);
				((CEdit*)GetDlgItem(IDC_EDIT_SOCKET_PORT))->ShowWindow(m_nConnectionType == ETHERNET_TYPE);
				if(m_nConnectionType == ETHERNET_TYPE){
					//(CEdit*)GetDlgItem(IDC_EDIT_IP_ADDRESS))->SetDlgItemText
				}

			}
			if (nCtrlID == IDC_COMBO_DIAG_PORT)
			{
				GetDiagPort();
			}
			else if (nCtrlID == IDC_COMBO_BAUD_RATE)
			{
				CString baudText;
				((CComboBox*)GetDlgItem(IDC_COMBO_BAUD_RATE))->GetWindowText(baudText);
				dwBaudRate = (DWORD)atoi((LPCSTR)baudText);
			}

			else if (nCtrlID == IDC_COMBO_DELAY_TIME)
			{
				nIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_DELAY_TIME))->GetCurSel();
				((CComboBox*)GetDlgItem(IDC_COMBO_DELAY_TIME))->GetLBText(nIndex, szText);

				g_nDelayTime = atoi(szText);
			}
			else if (nCtrlID == IDC_COMBO_CA_MODEL)
			{
				m_CaMode = ((CComboBox*)GetDlgItem(IDC_COMBO_CA_MODEL))->GetCurSel();
			}
			break;
		case CBN_DROPDOWN:
			if (nCtrlID == IDC_COMBO_DIAG_PORT)
			{
				K6LinuxRefreshPorts((CComboBox*)GetDlgItem(IDC_COMBO_DIAG_PORT), &dwDiagPort, TRUE);
				AutoSetComboWidth((CComboBox*)GetDlgItem(IDC_COMBO_DIAG_PORT), this);
			}
			break;
		case EN_CHANGE:
			if (nCtrlID == IDC_EDIT_IP_ADDRESS)
			{
				GetDlgItemText(nCtrlID, szText , 20);
				dwIpAddress = ntohl(inet_addr(szText));
			}
			else if(nCtrlID == IDC_EDIT_SOCKET_PORT){
				dwIpPort = GetDlgItemInt(nCtrlID);
			}
			break; 
		case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
			if (nCtrlID == 1)
				return TRUE;
			else if (nCtrlID == IDC_CHECK_FIND_DIR_FIRST)
			{
				g_bUseWorkDirDefault = ((CButton*)GetDlgItem(IDC_CHECK_FIND_DIR_FIRST))->GetCheck()?TRUE:FALSE;
			}
			else if (nCtrlID == IDC_CHECK_COMPRESS_EN)
			{
				g_bEnableCompress = ((CButton*)GetDlgItem(IDC_CHECK_COMPRESS_EN))->GetCheck();
			}
			break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CSetupDlg::UpdateConnectionItem()
{
	SetDlgItemText(IDC_BTN_CONNECT_TV, g_FrmConnect.m_bTvConnect?"ReCheck":"Connect");
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_STATUS_TV))->SetBackgroundColor(FALSE, g_FrmConnect.m_bTvConnect?RGB(0, 255, 0):GetSysColor(COLOR_3DFACE));
	SetDlgItemText(IDC_RICHEDIT_STATUS_TV, g_FrmConnect.m_bTvConnect?"Connected":"Disconnect");
	SetDlgItemText(IDC_BTN_CONNECT_CA, g_bCAConnect?"ReCheck":"Connect");
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_STATUS_CA))->SetBackgroundColor(FALSE, g_bCAConnect?RGB(0, 255, 0):GetSysColor(COLOR_3DFACE));
	SetDlgItemText(IDC_RICHEDIT_STATUS_CA, g_bCAConnect?"Connected":"Disconnect");

	SetDlgItemTV(!g_FrmConnect.m_bTvConnect);
	SetDlgItemCA(!g_bCAConnect);

	if (g_pMainFrame)
		g_pMainFrame->RefreshConnectColor();
}

void CSetupDlg::InitDelayTime(CComboBox* pCombo) 
{
	pCombo->AddString("50");
	pCombo->AddString("100");
	pCombo->AddString("150");
	pCombo->AddString("200");
	pCombo->AddString("300");
	pCombo->AddString("400");
	pCombo->AddString("600");
	pCombo->AddString("800");
	pCombo->AddString("1000");
	pCombo->AddString("2000");
	pCombo->AddString("3000");
	pCombo->AddString("5000");
	pCombo->AddString("10000");
}

void CSetupDlg::OnConnectCA() 
{
	//m_pStaticMsg->SetWindowText("Try to communicate with Color Analyzer ...");

	if(g_FrmConnect.m_pfConnectCa(m_CaMode)) 
	{
		g_bCAConnect = TRUE;
		//m_pStaticMsg->SetWindowText("Color Analyzer connect Successed.");
	}
	else
	{
		g_bCAConnect = FALSE;
		AfxMessageBox("Fail to connect CA. Please check if it is connected.");
		//m_pStaticMsg->SetWindowText("Color Analyzer connect fail.");
	}
	UpdateConnectionItem();
}

void CSetupDlg::OnDisConnectCA() 
{
	//g_FrmConnect.m_pfDisConnectCa();
	g_bCAConnect = FALSE;
	UpdateConnectionItem();
}
void CSetupDlg::ConnectAndGetInfo() 
{
	if (m_nConnectionType == UART_TYPE && dwDiagPort == 0)
	{
		AfxMessageBox("No COM port detected. Check USB UART connection.");
		return;
	}

	BOOL bRet = g_FrmConnect.ConnectTV(m_nConnectionType, dwDiagPort, dwBaudRate, dwIpAddress, dwIpPort);
	if (bRet)
	{
		if (m_nConnectionType == UART_TYPE)
		{
			g_FrmConnect.m_bTvConnect = TRUE;
			GetDlgItem(IDC_COMBO_CHIP_SET)->SetWindowTextA("K6Linux");
		return;
	}
		bRet = g_FrmConnect.GetDutInfo(&bufinfo);
		
		g_FrmConnect.m_bTvConnect = bRet;
		if(!bRet) 
		{
			AfxMessageBox("Fail to connect TV");
			return;
		}
		else 
		{
			GetDlgItem(IDC_COMBO_CHIP_SET)->SetWindowTextA(bufinfo.szChipName);
		}
	}
	else
	{
		if (m_nConnectionType == UART_TYPE)
		{
			CString msg;
			msg.Format(_T("K6Linux Connect failed on COM%u / %u baud."),
				(unsigned)dwDiagPort, (unsigned)dwBaudRate);
			AfxMessageBox(msg);
		}
		else
		AfxMessageBox("Fail to create TV handle");
		return;
	}
}
void CSetupDlg::OnConnectTV() 
{
	ConnectAndGetInfo();
	UpdateConnectionItem();
}
void CSetupDlg::DisconnectTV()
{
	if(g_FrmConnect.m_bTvConnect){
		if (m_nConnectionType == UART_TYPE)
			K6LinuxUartDisconnect();
		else
		g_FrmConnect.m_pfDisConnectDut();
		g_FrmConnect.m_bTvConnect = FALSE;
	}

}
void CSetupDlg::OnDisconnectTV() 
{
	DisconnectTV();
	UpdateConnectionItem();
}

void CSetupDlg::SetDlgItemTV(BOOL bEnable)
{
	UINT nID[] = { IDC_COMBO_CHIP_SET, IDC_COMBO_CONNECTION_TYPE, IDC_COMBO_DIAG_PORT, IDC_EDIT_IP_ADDRESS, IDC_COMBO_BAUD_RATE, IDC_EDIT_SOCKET_PORT };

	for (int i = 0; i < sizeof(nID)/sizeof(nID[0]); i++)
	{
		GetDlgItem(nID[i])->EnableWindow(bEnable);
	}
}

void CSetupDlg::SetDlgItemCA(BOOL bEnable)
{
	UINT nID[] = { IDC_COMBO_CA_MODEL, IDC_COMBO_DELAY_TIME, IDC_COMBO_CA_BAUD_RATE};

	for (int i = 0; i < sizeof(nID)/sizeof(nID[0]); i++)
	{
		GetDlgItem(nID[i])->EnableWindow(bEnable);
	}
}

void CSetupDlg::OnSaveSetting() 
{
	char szFile[256];
	CFileDialog dlg(FALSE, "ini", "ColorAdjustTool", OFN_OVERWRITEPROMPT, "Setting Files (*.ini)|*.ini|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		SaveToolSetting(szFile);
	}
}

void CSetupDlg::OnLoadSetting() 
{
	char szFile[256];
	CFileDialog dlg(TRUE, "ini", "ColorAdjustTool", OFN_FILEMUSTEXIST| OFN_HIDEREADONLY, "Setting Files (*.ini)|*.ini|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		LoadToolSetting(szFile);

		g_pMainFrame->m_wndStatusBar.SetPaneText(ID_NUM_TOOL_MODE, (2363 == g_nToolMode)?"Special":"Normal");
		g_pTarget->m_bNeedRefreshAfterLoadSetting = TRUE;

		Invalidate(FALSE);
	}
}


void CSetupDlg::OnChangeDir() 
{
	GetDlgItemText(IDC_STATIC_DIR, g_szWorkDir, sizeof(g_szWorkDir));

//	CFolderDialog folderDlg(_T("Select a directory..."), g_szWorkDir, this);
	if (GetFolderDialog(this, g_szWorkDir, _T("Select a directory..."), g_szWorkDir))
		SetDlgItemText(IDC_STATIC_DIR, g_szWorkDir);

// 	if(folderDlg.DoModal() == IDOK)
// 	{
// 		strcpy(g_szWorkDir, folderDlg.GetFolderPath());
// 		SetDlgItemText(IDC_STATIC_DIR, g_szWorkDir);
// 	}
}

BOOL CSetupDlg::PreTranslateMessage(MSG* pMsg) 
{
	int nCtrlID;
	char strIP[20] = "";
	if(pMsg->message==WM_KEYDOWN)
	{
		if(pMsg->wParam==VK_ESCAPE) return TRUE;
		//else if (pMsg->wParam == VK_RETURN)
		//{
		//	nCtrlID = ::GetDlgCtrlID(pMsg->hwnd);
		//	switch(nCtrlID)
		//	{
		//	case IDC_EDIT_IP_ADDRESS:
		//		GetDlgItemText(nCtrlID, strIP , 20);
		//		dwIpAddress = ntohl(inet_addr(strIP));
		//		break;
		//	}
		//}
	}	
	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CSetupDlg::OnDeviceChange(UINT nEventType, DWORD dwData)
{
    if (nEventType == DBT_DEVICEARRIVAL || nEventType == DBT_DEVICEREMOVECOMPLETE)
		{
        K6LinuxRefreshPorts((CComboBox*)GetDlgItem(IDC_COMBO_DIAG_PORT),
                            &dwDiagPort, TRUE);
			UpdateConnectionItem();
		}
	return TRUE;
}

void CSetupDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	UpdateData(TRUE);
}
