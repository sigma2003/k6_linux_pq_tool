/*
*SPDX-FileContributor:  setup implementation, modify the read/write register address and function.
*/
#if !defined(AFX_SETUPDLG_H__F0165FC7_7373_47CC_95E0_F52C81B8A5EF__INCLUDED_)
#define AFX_SETUPDLG_H__F0165FC7_7373_47CC_95E0_F52C81B8A5EF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SetupDlg.h : header file
//

static const GUID GUID_DEVINTERFACE_LSIT[] = 
{
	//GUID_DEVINTERFACE_USB_DEVICE
	{0xA5DCBF10,0x6530,0x11D2,{0x90,0x1F,0x00,0xC0,0x4F,0xB9,0x51,0xED}},
	//GUID_DEVINTERFACE_DISK
	{0X53F56307,0XB6BF,0X11D0,{0X94,0XF2,0X00,0XA0,0XC9,0X1E,0XFB,0X8B}},
	//GUID_DEVINTERFACE_HID
	{0X4D1E55B2,0XF16F,0X11CF,{0X88,0XCB,0X00,0X11,0X11,0X00,0X00,0X30}},
	//GUID_NDIS_LAN_CLASS
	{0XAD498944,0X762F,0X11D0,{0X8D,0XCB,0X00,0X00,0X4F,0XC3,0X35,0X8C}}
};

#include "RichButton.h"
/////////////////////////////////////////////////////////////////////////////
// CSetupDlg dialog

class CSetupDlg : public CDialog
{
// Construction
private:
	CString m_strPassword;
	BOOL m_bDlgShow;

public:
	CSetupDlg(CWnd* pParent = NULL);   // standard constructor
	void UpdateConnectionItem();

	enum { IDD = IDD_DIALOG_SETUP };
	CStatic	m_ctrlStaticPercent;
	CProgressCtrl	m_ctrlProgress;
	CStatic	m_ctrlStaticMsg;
	int		m_nImportInterlace;
	int		m_nImportDSSharpness;
	int		m_nImportDC;

	DWORD m_nConnectionType;
	DWORD dwBaudRate;
	DWORD dwCABaudRate;
	DWORD dwDiagPort;
	DWORD dwIpAddress;
	DWORD dwIpPort;

	INT m_CaMode;

	DUT_INFO bufinfo;
	CString	m_strMsg;
	CString	m_strPercent;
	void ConnectAndGetInfo();
	void DisconnectTV();

	virtual BOOL PreTranslateMessage(MSG* pMsg);

// Implementation
protected:
	CStatic* m_pStaticMsg;
	CProgressCtrl* m_pProgress;
	CStatic* m_pStaticPercent;
	int m_nChipIDSel;

	void SetDlgItemTV(BOOL bEnable);
	void SetDlgItemCA(BOOL bEnable);
	void InitDelayTime(CComboBox* pCombo);
	void SetImportCheck(int nVIPIndex, int nCtrlID);
	void GetDiagPort() ;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);

	// Generated message map functions
	//{{AFX_MSG(CSetupDlg)
	virtual BOOL OnInitDialog();
	afx_msg BOOL OnDeviceChange(UINT nEventType, DWORD dwData);
	afx_msg void OnPaint();
	afx_msg void OnConnectTV();
	afx_msg void OnDisconnectTV();
	afx_msg void OnConnectCA();
	afx_msg void OnDisConnectCA();
	afx_msg void OnSaveSetting();
	afx_msg void OnLoadSetting();
	afx_msg void OnChangeDir();
	afx_msg void OnDestroy();
	afx_msg void OnSelchangeComboFlashSize();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SETUPDLG_H__F0165FC7_7373_47CC_95E0_F52C81B8A5EF__INCLUDED_)
