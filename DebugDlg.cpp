/*
*SPDX-FileContributor:  Debug implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "DebugDlg.h"
#include "Connect.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


extern HUE HueSetting[];
extern HUE HueSettingFull[];
extern char g_szTint[][8];
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CDebugDlg dialog


CDebugDlg::CDebugDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDebugDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDebugDlg)
	m_strEditInfo = _T("");
	//}}AFX_DATA_INIT

	m_bDoInit = FALSE;
	m_bInited = FALSE;
	m_nTabSel = DEBUG_TAB_DEBUG_INFO;
	m_nTabSelAll= DEBUG_TAB_DEBUG_PAGE1;
}

void CDebugDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDebugDlg)
	DDX_Control(pDX, IDC_TAB_DEBUG, m_ctrlTabDebug);
	DDX_Control(pDX, IDC_TAB_DEBUG_ALL, m_ctrlTabDebugAll);
	DDX_Control(pDX, IDC_EDIT_INFO, m_ctrlEditInfo);
	DDX_Check(pDX, IDC_CHECK_SYNC, m_bSync);
	DDX_Text(pDX, IDC_EDIT_INFO, m_strEditInfo);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDebugDlg, CDialog)
	//{{AFX_MSG_MAP(CDebugDlg)
	ON_BN_CLICKED(IDC_BTN_GET_INFO, OnGetInfo)
	ON_BN_CLICKED(IDC_BTN_GET_DEBUG, OnGetDebug)
	ON_BN_CLICKED(IDC_BTN_INIT_VALUE, OnInitValue)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_DEBUG, OnSelchangeTabDebug)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_DEBUG_ALL, OnSelchangeTabDebugAll)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDebugDlg message handlers

BOOL CDebugDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	m_ctrlTabDebug.InsertItem(DEBUG_TAB_DEBUG_INFO, "Debug Information");
	m_ctrlTabDebug.InsertItem(DEBUG_TAB_SLR_COEFF, "Scaling Coefficient");
	//m_ctrlTabDebug.InsertItem(DEBUG_TAB_TERM, "Simple Term");
	//m_ctrlTabDebug.InsertItem(DEBUG_TAB_MISC, "Misc");
	m_dlgSlrCoeff.Create(IDD_DIALOG_SLR_COEFF, this);
	//m_dlgTerm.Create(IDD_DIALOG_TERM, this);
	//m_dlgDebugMisc.Create(IDD_DIALOG_DEBUG_MISC, this);

	m_ctrlTabDebugAll.InsertItem(DEBUG_TAB_DEBUG_PAGE1, "Page 1");
	m_ctrlTabDebugAll.InsertItem(DEBUG_TAB_DEBUG_PAGE2, "Page 2");
	m_dlgDebugPage1.Create(IDD_DIALOG_DEBUG_PAGE1, &m_ctrlTabDebugAll);
	m_dlgDebugPage2.Create(IDD_DIALOG_DEBUG_PAGE2, &m_ctrlTabDebugAll);
	
	CRect rect,rect2;
	m_ctrlTabDebug.GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_ctrlTabDebug.AdjustRect(FALSE, &rect);

	//m_dlgTerm.MoveWindow(&rect, FALSE);
	m_dlgSlrCoeff.MoveWindow(&rect, FALSE);
	//m_dlgDebugMisc.MoveWindow(&rect, FALSE);

	m_ctrlTabDebugAll.GetClientRect(rect2);
	//this->ScreenToClient(&rect2);
	//m_ctrlTabDeinterlace.AdjustRect(FALSE, &rect2);
	rect2.top +=20;
	rect2.bottom -=0;
	rect2.left +=0;
	rect2.right -=0;
	m_dlgDebugPage1.MoveWindow(&rect2, FALSE);
	m_dlgDebugPage2.MoveWindow(&rect2, FALSE);
	
	TabSwitch(m_nTabSel);
	TabSwitchAll(m_nTabSelAll);
	
	//m_dlgTerm.SetEditWndSize();
	GetDlgItem(IDC_CHECK_SYNC)->EnableWindow(m_bInited);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CDebugDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	
	switch (wNotify)
	{
		case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
			if (nCtrlID == 1)
				return TRUE;
			else if (nCtrlID == IDC_CHECK_SYNC)
			{
				m_bSync = ((CButton*)GetDlgItem(IDC_CHECK_SYNC))->GetCheck()?TRUE:FALSE;
				m_dlgDebugPage1.SetSync(m_bSync);
				m_dlgDebugPage2.SetSync(m_bSync);
				if (g_CFrmConnect->m_bTvConnect && m_bSync) GetDebugFunc();
			}
			break;
	}

	return CDialog::OnCommand(wParam, lParam);
}

void CDebugDlg::OnGetInfo() 
{
	if (g_CFrmConnect->m_bTvConnect) GetInfoFunc();
	else
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
}


UINT GetMMCWidth()
{
	UINT type,HSize,WidthStart,WidthEnd;

	RegReadWord(reg_slr_config, &type);
	if(type==0x4762 || type==0xC7E0 || type==0xC724)
		RegReadWord(0x5840d088, &HSize);
	else if(type==0x0F2D || type==0xCF00 || type==0xCF3C)
		RegReadWord(0x5840d090, &HSize);
	else if(type==0x5F0F || type==0x1FEF)
		RegReadWord(0x5840d084, &HSize);
	else if(type==0x1F67 || type==0x5F7F)
		RegReadWord(0x5840d08c, &HSize);
	else
	{
		RegReadWord(0x5840c988, &WidthEnd);
		RegReadWord(0x5840c980, &WidthStart);
		HSize = 2*(WidthEnd - WidthStart);
	}
	return HSize;
}

UINT GetMMCHeigth()
{
	UINT type,VSize,HeigthStart,HeigthEnd;

	RegReadWord(reg_slr_config, &type);
	if(type==0x4762 || type==0x5F0F || type==0x1F67 || type==0x5F7F)
		RegReadWord(0x5840d034, &VSize);
	else if(type==0x0F2D || type==0xCF00 || type==0xC724 || type==0xCF3C)
		RegReadWord(0x5840d234, &VSize);
	else
	{
		RegReadWord(0x5840c98c, &HeigthEnd);
		RegReadWord(0x5840c984, &HeigthStart);
		VSize = 2*(HeigthEnd - HeigthStart);
	}
	return VSize;
}

void CDebugDlg::GetInfoFunc()
{
	int i = 0;
	int nPosV = m_ctrlEditInfo.GetScrollPos(SB_VERT);
	int nPosH = m_ctrlEditInfo.GetScrollPos(SB_HORZ);
	char* szColorSpaceName[4]= 
		{ "RGB", "YUV444", "YUV422", "Unknown"};
	char* szEncodeName[6]= 
		{"10-6-6-10-8-8bit", "8-8-8bit", "10-7-7bit", "Unknown", "10-10-10bit", "10-8-8"};
	char* szSourceName[8]= 
		{"EXTS", "CVD2", "MPEG", "", "", "HDMI", "", "PATTERN"};

	UINT nChipID, nChipSubID;
	UINT nWidthSRC = 0,nHeightSRC = 0,nWidthADI = 0,nHeightADI = 0,nWidthMMC = 0,nHeightMMC = 0;
	UINT nWidthDPY = 0,nHeightDPY = 0,nWidthPNL = 0,nHeightPNL = 0;
	UINT nEncodeMode,nColorSpaceADI,nColorSpaceMMC,nInputSource;
	UINT nAddr, nValue;
	bool bInterlace;
	char szHDMIColor[32] = "", szHDMIMode[16] = "";
	char* szHDMIRGBRange[5]=
		{"(Range:Default)", "(Range:Limited)", "(Range:Full)", "(Range:NoDefine)", ""};
	UINT nHDMIRGBRange = 4;
	char szDpyValidSize[64] = "";
	
	nEncodeMode= VIP_ENCODE_TYPE_10_10_10;
	nInputSource= 0;
	bInterlace= false;

	// Chip ID
	if( !RegReadWord(0xbe000000, &nChipID) )
	{
		AfxMessageBox("Reading Register value has error!");
		return;
	}

	if( !RegReadByte(0xbe000005, (BYTE*)&nChipSubID) )
	{
		AfxMessageBox("Reading Register value has error!");
		return;
	}
	nChipSubID &=0xff;

	// Get Frame Lock Flag
	BOOL bFmLck = g_CFrmConnect->ReadRegByAddr(0x5840c094)&0x1000000;
	nValue = g_CFrmConnect->ReadRegByAddr(0x5840c020);
	UINT nFmLckRate = (nValue>>16)&0xff;
	g_CFrmConnect->WriteRegByAddr(sta_fmlck_fail, (nValue&0x00ffffff)+0x90000000);
	

	// SRC
	if( RegReadWord(sta_xp_hvalid_cnt, &nWidthSRC) && RegReadWord(sta_xp_vvalid_cnt, &nHeightSRC) )
	{
		nWidthSRC&= 0xfff;
		nHeightSRC&= 0x7ff;
	}

	// ADI
	if( !RegReadByte(reg_adix_src_sel, (byte*)&nValue) )
	{
		AfxMessageBox("Reading Register value has error!");
		return;
	}
	
	nValue&= 0x7;
	nInputSource= nValue;
	if( nValue==VIP_SOURCE_EXTS )
	{
		RegReadWord(reg_adi_exts_vid_in, &nValue);
		if( (nValue&0x100)==0 )
		{
			nColorSpaceADI= VIP_COLOR_SPACE_RGB;
		}
		else
		{
			RegReadWord(reg_adi_exts_vid601, &nValue);
			nValue = nValue>>8;
			nColorSpaceADI= (nValue&0x2) ? VIP_COLOR_SPACE_YUV422 : VIP_COLOR_SPACE_YUV444;
		}
	}
	else if( nValue==VIP_SOURCE_MPEG )
	{
		nColorSpaceADI= VIP_COLOR_SPACE_YUV422;
	}
	else if( nValue==VIP_SOURCE_CVD2 )
	{
		RegReadWord(reg_adi_cvd2_vid601, &nValue);
		nColorSpaceADI= (nValue&0x4) ? VIP_COLOR_SPACE_YUV422 : VIP_COLOR_SPACE_YUV444;
	}
	else if( nValue==VIP_SOURCE_HDMI )
	{
		RegReadWord(reg_adi_hdmi_vid_in, &nValue);	
		nValue = nValue>>24;
		if( (nValue&0x1)==0 )
		{
			nColorSpaceADI= VIP_COLOR_SPACE_RGB;
		}
		else
		{
			RegReadWord(reg_adi_hdmi_vid601,  &nValue);
			nValue = nValue>>24;
			nColorSpaceADI= (nValue&0x2) ? VIP_COLOR_SPACE_YUV422 : VIP_COLOR_SPACE_YUV444;
		}

		if( RegReadWord(0xbe0e0048, &nValue) )
		{
			if ((nValue>>24)&0x1) strcpy(szHDMIMode, "(HDMI Mode)");
			else strcpy(szHDMIMode, "(DVI Mode)");
		}

		UINT nColor = 0;
		if( RegReadWord(0xbe0e013c, &nValue) )
		{
			nColor = (nValue>>8)&0xff;
		}
		if( RegReadWord(0xbe0e0138, &nValue) )
		{
			switch((nValue>>16) & 0xff)
			{
			case 0:
				nHDMIRGBRange = g_CFrmConnect->ReadRegByAddr(0xbe0e01ea)&0x3; //RGB Range
				sprintf_s(szHDMIColor, "(RGB)%s", szHDMIRGBRange[nHDMIRGBRange]);
				break;
			case 1:
				if (nColor==2)
					strcpy(szHDMIColor, "(YCC422:Rec709)");
				else if (nColor==1)
					strcpy(szHDMIColor, "(YCC422:Rec601)");
				else if (nColor==3)
					strcpy(szHDMIColor, "(xvYCC422)");
				else if (nColor==0)
					strcpy(szHDMIColor, "(YCC422)");
				break;
			case 2:
				if (nColor==2)
					strcpy(szHDMIColor, "(YCC444:Rec709)");
				else if (nColor==1)
					strcpy(szHDMIColor, "(YCC444:Rec601)");
				else if (nColor==3)
					strcpy(szHDMIColor, "(xvYCC444)");
				else if (nColor==0)
					strcpy(szHDMIColor, "(YCC444)");
				break;
			default:
				;
			}
		}
	}
	else if( nValue==VIP_SOURCE_PATN )
	{
		nColorSpaceADI= VIP_COLOR_SPACE_RGB;
	}	
	else
	{
		AfxMessageBox("Wrong vip source!");
		return;
	}
	
	if( RegReadWord(reg_adix_che, &nWidthADI) && RegReadWord(reg_adix_chs, &nValue) )
	{
		nWidthADI&= 0xfff;
		nWidthADI-= nValue&0xfff;
		if (nColorSpaceADI == 2) nWidthSRC+= nValue&0xfff;
	}
	if( RegReadWord(reg_adix_cve, &nHeightADI) && RegReadWord(reg_adix_cvs, &nValue) )
	{
		nHeightADI&= 0x7ff;
		nHeightADI-= nValue&0x7ff;
	}

	if( RegReadWord(reg_vdi_6000, &nValue) )
	{
		bInterlace= (nValue & 0x8)?TRUE:FALSE;
		nAddr= Reg_adi_sch_top;
		if( RegReadWord(nAddr, &nValue) )
		{
			if( bInterlace==false )
				nValue|= 0x100;
			else
				nValue&= ~0x100;
			RegWriteWord(nAddr, &nValue);
		}
	}

	// GFX
	TCHAR szRGB2YCCRange[4][20] = {"NO", "235(clipping)", "255(no clipping)", "Unknown"};
	BOOL bGFX422BlendEn = (g_CFrmConnect->ReadRegByAddr(reg_gfx_w422)&0x1)^(nColorSpaceADI == VIP_COLOR_SPACE_RGB);
	nValue = g_CFrmConnect->ReadRegByAddr(0x584040b8);
	UINT nGFXDither = nValue&0x1;
	UINT nGFXDitherTmp = (nValue>>8)&0x1;
	UINT nGFXRGB2YCCRange = (nValue>>16)&0x3;
	

//	fprintf(stderr, "Input Source= %s; Color Format=%s; Captured Window= %d x %d\n", szSourceName[nInputSource],
//		szColorSpaceName[nColorSpaceADI], nWidthADI, nHeightADI);

	// DPY Scaling Fetch Window on 365 above
	UINT nWidthDPYSlrFetch = 0, nHeightDPYSlrFetch =0;

	if( RegReadWord(0x5840c988, &nWidthDPYSlrFetch) && RegReadWord(0x5840c980, &nValue) )
	{
		nWidthDPYSlrFetch&= 0x7ff;
		nWidthDPYSlrFetch-= nValue&0x1ff;
		nWidthDPYSlrFetch<<= 1;
	}	
	
	if( RegReadWord(0x5840c98c, &nHeightDPYSlrFetch) && RegReadWord(0x5840c984, &nValue) )
	{
		nHeightDPYSlrFetch&= 0x7ff;
		nHeightDPYSlrFetch-= nValue&0x1ff;
	}

	sprintf_s(szDpyValidSize, "Slr Fetch Size= H %d x V %d\r\n\t", nWidthDPYSlrFetch, nHeightDPYSlrFetch);

	// DPY
	if( RegReadWord(reg_dpy_hde, &nWidthDPY) && RegReadWord(reg_dpy_hds, &nValue) )
	{
		nWidthDPY&= 0x7ff;
		nWidthDPY-= nValue&0x1ff;
		nWidthDPY<<= 1;
	}	
	
	if( RegReadWord(reg_dpy_vde, &nHeightDPY) && RegReadWord(reg_dpy_vds, &nValue) )
	{
		nHeightDPY&= 0x7ff;
		nHeightDPY-= nValue&0x1ff;
	}
	// PANEL
	if( RegReadWord(reg_pnl_hde, &nWidthPNL) && RegReadWord(reg_pnl_hds, &nValue) )
	{
		nWidthPNL&= 0xffff;
		nWidthPNL-= nValue&0xffff;
		//nWidthPNL<<= 1;
	}	
	
	if( RegReadWord(reg_pnl_vde, &nHeightPNL) && RegReadWord(reg_pnl_vds, &nValue) )
	{
		nHeightPNL&= 0xffff;
		nHeightPNL-= nValue&0xffff;
	}
	

	//fprintf(stderr, "Display window: %d x %d\n", nWidthDPY, nHeightDPY);

	//Get Input FrameRate
	double dInputFrameRate, dOutputFrameRate;
	UINT nLoops = 10;
	UINT nHlcnt = 0, nVlcnt = 0;

	for (i = 0; i < nLoops; i++)
	{
		switch(nInputSource)
		{
		case VIP_SOURCE_EXTS:
			nHlcnt += g_CFrmConnect->ReadRegByAddr(sta_exts_hs_lcnt);
			nVlcnt += g_CFrmConnect->ReadRegByAddr(sta_exts_vs_lcnt);
			break;
		case VIP_SOURCE_CVD2:
			nHlcnt += g_CFrmConnect->ReadRegByAddr(sta_cvd2_hs_lcnt);
			nVlcnt += g_CFrmConnect->ReadRegByAddr(sta_cvd2_vs_lcnt);
			break;
		case VIP_SOURCE_MPEG:
			nHlcnt += g_CFrmConnect->ReadRegByAddr(sta_mpga_hs_lcnt);
			nVlcnt += g_CFrmConnect->ReadRegByAddr(sta_mpga_vs_lcnt);
			break;
		case VIP_SOURCE_HDMI:
			nHlcnt += g_CFrmConnect->ReadRegByAddr(sta_hdmi_hs_lcnt);
			nVlcnt += g_CFrmConnect->ReadRegByAddr(sta_hdmi_vs_lcnt);
			break;
		}
	}

	if (nHlcnt != 0 && nVlcnt != 0)
		dInputFrameRate = REFCLK*1000/(double)nHlcnt/(double)nVlcnt*nLoops*nLoops;

	// Get Output FrameRateFrameRate
	UINT ndiv = (g_CFrmConnect->ReadRegByAddr(0xbe00011c) & 0x000000f0) >> 4;
	nValue = g_CFrmConnect->ReadRegByAddr(0xbe000120);
	UINT nrefdiv = (nValue & 0x001f0000) >> 16;
	UINT nndiv = nValue & 0x000001ff;
	UINT nSingleDual = ((g_CFrmConnect->ReadRegByAddr(0xbe000124) & 0x00000010) >> 4)+1;
	UINT nHtotal = 2*(g_CFrmConnect->ReadRegByAddr(0x5840c030)+1);
	UINT nVtotal = g_CFrmConnect->ReadRegByAddr(0x5840c034)+1;
	double dPClk = (REFCLK*(double)(nndiv+1)/(nrefdiv+1)/1000)/((ndiv+1)*7);
	dOutputFrameRate = dPClk*1000000*nSingleDual/(nHtotal*nVtotal);

	// Get Frame Lock Flag
	BOOL bFmLckStaOK = ((g_CFrmConnect->ReadRegByAddr(sta_fmlck_fail)&0xff)==0);
	g_CFrmConnect->WriteRegByAddr(sta_fmlck_fail, nValue&0x00ffff00);


	// MMC
	UINT nGfxVdiAddr= 0;
	if( !RegReadWord(reg_gfx_vdi_addr, &nGfxVdiAddr) )
	{
		AfxMessageBox("Reading Register value has error!");
		return;
	}

	if( RegReadWord(reg_gfx_444_10bit, &nValue) && (nValue&0x01) )
	{
		nColorSpaceMMC= VIP_COLOR_SPACE_YUV444;
		nEncodeMode= VIP_ENCODE_TYPE_10_10_10;
	}
	else if( RegReadWord(reg_gfx_444_c8bit, &nValue) && ((nValue>>8)&0x01) )
	{
		nColorSpaceMMC= VIP_COLOR_SPACE_YUV444;
		nEncodeMode= VIP_ENCODE_TYPE_10_8_8;
	}
	else if( RegReadWord(reg_gfx_422_10bit, &nValue) && ((nValue>>16)&0x01) )
	{
		nColorSpaceMMC= VIP_COLOR_SPACE_YUV422;
		nEncodeMode= VIP_ENCODE_TYPE_10_10_10;
	}
	else if( RegReadWord(reg_gfx_422_c8bit, &nValue) && ((nValue>>24)&0x01) )
	{
		nColorSpaceMMC= VIP_COLOR_SPACE_YUV422;
		nEncodeMode= VIP_ENCODE_TYPE_10_8_8;
	}
	

	nHeightMMC = GetMMCHeigth();
	nWidthMMC = GetMMCWidth();


	// SLR
//#define reg_slr_hfactor		0x5840d008
//#define reg_slr_hfactor_4w	0x5840d00c
//#define reg_slr_vfactor		0x5840d010
	UINT nSlrConfig;
	UINT nSlrH, nSlrV, nSlrH4W;
	double dSlrH, dSlrV, dSlrH4W;
	char szSlrH4W[32], szSlrV[32], szSlrH[32], szScaling[256] = "";
	nSlrConfig = g_CFrmConnect->ReadRegByAddr(reg_slr_config)&0xffff;
	nSlrH = g_CFrmConnect->ReadRegByAddr(reg_slr_hfactor)&0xffff;
	nSlrV = g_CFrmConnect->ReadRegByAddr(reg_slr_vfactor)&0xffff;
	nSlrH4W = g_CFrmConnect->ReadRegByAddr(reg_slr_hfactor_4w)&0xffff;
	dSlrH = (double)nSlrH/2048;
	dSlrV = (double)nSlrV/2048;
	dSlrH4W = (double)nSlrH4W/2048;
	if (nSlrH < 2048) sprintf_s(szSlrH, "Up");
	else if (nSlrH > 2048) sprintf_s(szSlrH, "Down");
	else sprintf_s(szSlrH, "No");
	if (nSlrV < 2048) sprintf_s(szSlrV, "Up");
	else if (nSlrV > 2048) sprintf_s(szSlrV, "Down");
	else sprintf_s(szSlrV, "No");
	if (nSlrH4W < 2048) sprintf_s(szSlrH4W, "Up");
	else if (nSlrH4W > 2048) sprintf_s(szSlrH4W, "Down");
	else sprintf_s(szSlrH4W, "No");

	switch(nSlrConfig)
	{
	case 0xdffc: // No scaling
		sprintf_s(szScaling, "No Scaling");
		break;
	case 0x4762: // pre H, post [4wayH + V]
		sprintf_s(szScaling, "pre-scaling : H= %.3lf(%s)\r\n\tpost-scaling : 4wayH= %.3lf(%s) + V= %.3lf(%s)", dSlrH, szSlrH, dSlrH4W, szSlrH4W, dSlrV, szSlrV);
		break;
	case 0x0f2d: // pre [4wayH + V], post H
		sprintf_s(szScaling, "pre-scaling : 4wayH= %.3lf(%s) + V= %.3lf(%s)\r\n\tpost-scaling : H= %.3lf(%s)", dSlrH4W, szSlrH4W, dSlrV, szSlrV, dSlrH, szSlrH);
		break;
	case 0xcf00: // pre H / [4wayH + V]
		sprintf_s(szScaling, "pre-scaling : H= %.3lf(%s) / [4wayH= %.3lf(%s) + V= %.3lf(%s)]", dSlrH, szSlrH, dSlrH4W, szSlrH4W, dSlrV, szSlrV);
		break;
	case 0xc724: // pre [4wayH + V] / H
		sprintf_s(szScaling, "pre-scaling : [4wayH= %.3lf(%s) + V= %.3lf(%s)] + H= %.3lf(%s)", dSlrH4W, szSlrH4W, dSlrV, szSlrV, dSlrH, szSlrH);
		break;
	case 0x5f0f: // post H / [4wayH + V]
		sprintf_s(szScaling, "post-scaling : H= %.3lf(%s) / [4wayH= %.3lf(%s) + V= %.3lf(%s)]", dSlrH, szSlrH, dSlrH4W, szSlrH4W, dSlrV, szSlrV);
		break;
	case 0x1f67: // post [4wayH + V] / H
		sprintf_s(szScaling, "post-scaling : [4wayH= %.3lf(%s) + V= %.3lf(%s)] + H= %.3lf(%s)", dSlrH4W, szSlrH4W, dSlrV, szSlrV, dSlrH, szSlrH);
		break;
	case 0xc7e0: // pre H
		sprintf_s(szScaling, "pre-scaling : H= %.3lf(%s)", dSlrH, szSlrH);
		break;
	case 0xcf3c: // pre [4wayH + V]
		sprintf_s(szScaling, "pre-scaling : 4wayH= %.3lf(%s) + V= %.3lf(%s)", dSlrH4W, szSlrH4W, dSlrV, szSlrV);
		break;
	case 0x1fef: // post H
		sprintf_s(szScaling, "post-scaling : H= %.3lf(%s)", dSlrH, szSlrH);
		break;
	case 0x5f7f: // post [4wayH + V]
		sprintf_s(szScaling, "post-scaling : 4wayH= %.3lf(%s) + V= %.3lf(%s)", dSlrH4W, szSlrH4W, dSlrV, szSlrV);
		break;
	}

	if ((nWidthADI-nWidthDPY*dSlrH4W*dSlrH+1) > 7 && (nWidthADI-nWidthDPY*dSlrH4W*dSlrH+1) < 9)
	{
		nWidthADI -= 8;
		if (nWidthADI == nWidthMMC-8) nWidthMMC -= 8;
	}

	BYTE bySlr422[4];
	bySlr422[0] = g_CFrmConnect->ReadRegByAddr(0x5840d530)&0xff0000; //d532: reg_slr_422_en, d533: reg_slr_444_422_int, d534: reg_slr_444_422_int
	bySlr422[1] = g_CFrmConnect->ReadRegByAddr(0x5840d530)&0xff000000;
	bySlr422[2] = g_CFrmConnect->ReadRegByAddr(0x5840d534)&0xff;

	// NR
	char szEnable[2][16] = { "Disable", "Enable" };
	BOOL bTNRL = FALSE, bTNRC = FALSE, bSNRH = FALSE, bSNRV = FALSE, bSigmaNR = FALSE;
	BOOL bDBK = FALSE, bMNR = FALSE;
	if( RegReadByte(0x58406001, (byte*)&nValue))
	{
		bTNRL = nValue&0x1;
		bDBK = (nValue>>1)&0x1;
		bSNRH = (nValue>>3)&0x1;
		bSNRV = (nValue>>4)&0x1;
		bSigmaNR = (nValue>>5)&0x1;
		bMNR = (nValue>>6)&0x1;
	}
	if( RegReadByte(0x58406002, (byte*)&nValue))
	{
		bTNRC = (nValue>>3)&0x1;
	}

	// Dynamic Contrast/Saturation
//#define reg_dpy_hist_en		0x5840c6ba
//#define reg_dpy_hist_dyn_bp	0x5840c6c0
//#define reg_dpy_hist_user_en	0x5840c6bc
//#define reg_dpy_hist_chroma_en	0x5840c2b8
	BOOL bDynL = FALSE, bDynC = FALSE, bUserCuv = FALSE, bHist = FALSE;
	UINT nUVCoring_th = 0, nUVCoring_trans = 0;
	if( RegReadByte(reg_dpy_hist_en, (byte*)&nValue))
	{
		bHist = nValue&0x1;
	}
	if( RegReadByte(reg_dpy_hist_dyn_bp, (byte*)&nValue))
	{
		bDynL = !(nValue&0x1);
	}
	if( RegReadByte(reg_dpy_hist_user_en, (byte*)&nValue))
	{
		bUserCuv = nValue&0x1;
	}

	nValue = g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_chroma_en)&0xff00;
	bDynC = nValue&0x1;
	nUVCoring_trans = (nValue>>8)&0x7;
	nUVCoring_th = (nValue>>16)&0xf;


	char szHistWnd[256] = "";
	sprintf_s(szHistWnd, "\r\n\tHistogram EQ source : %s", (g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_slr_en)&0x100)?"before slr(ADI)":"after slr(DPY)");

	int nHisthds = g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_hds);
	int nHisthde = g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_hde);
	int nHistvds = g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_vds);
	int nHistvde = g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_vde);
	sprintf_s(szHistWnd, "%s\r\n\tHistogram EQ Window Size : %d x %d", szHistWnd, (nHisthde-nHisthds)*2, (nHistvde-nHistvds));

	// Clear White
#define reg_dpy_w_y_min		0x5840c410
	BOOL bClearWhite = FALSE;
	if( RegReadWord(reg_dpy_w_y_min, &nValue) )
	{
		if ((nValue&0x3ff) != 0x3ff) bClearWhite = TRUE;
	}

	// Region Color
	BOOL nRgnEn[7], nRgnHue[7], nRgnY[7];

	nRgnEn[0] = g_CFrmConnect->ReadRegByAddr(0x5840c6a0)&0x1000000;
	nRgnEn[1] = g_CFrmConnect->ReadRegByAddr(0x5840c6a4)&0x1;
	nRgnEn[2] = g_CFrmConnect->ReadRegByAddr(0x5840c6a4)&0x100;
	nRgnEn[3] = g_CFrmConnect->ReadRegByAddr(0x5840c6a4)&0x10000;
	nRgnEn[4] = g_CFrmConnect->ReadRegByAddr(0x5840c6a4)&0x1000000;
	nRgnEn[5] = g_CFrmConnect->ReadRegByAddr(0x5840c6a8)&0x1;

	if( RegReadByte(0x5840c6ac, (byte*)&nValue))
	{
		nRgnEn[6] = nValue&0x1;
	}

	if( RegReadByte(reg_dpy_rg0_calc_bypass, (byte*)&nValue))
	{
		nRgnHue[0] = nValue&0x1;
	}
	if( RegReadByte(reg_dpy_rg1_calc_bypass, (byte*)&nValue))
	{
		nRgnHue[1] = nValue&0x1;
	}
	if( RegReadByte(reg_dpy_rg2_calc_bypass, (byte*)&nValue))
	{
		nRgnHue[2] = nValue&0x1;
	}
	if( RegReadByte(reg_dpy_rg3_calc_bypass, (byte*)&nValue))
	{
		nRgnHue[3] = nValue&0x1;
	}
	if( RegReadByte(reg_dpy_rg4_calc_bypass, (byte*)&nValue))
	{
		nRgnHue[4] = nValue&0x1;
	}
	if( RegReadByte(reg_dpy_rg5_calc_bypass, (byte*)&nValue))
	{
		nRgnHue[5] = nValue&0x1;
	}
	if( RegReadByte(reg_dpy_fl_calc_bypass, (byte*)&nValue))
	{
		nRgnHue[6] = nValue&0x1;
	}

	if( RegReadByte(0x5840c23d, (byte*)&nValue))
	{
		nRgnY[6] = nValue&0x1;
		nRgnY[0] = (nValue>>1)&0x1;
		nRgnY[1] = (nValue>>2)&0x1;
		nRgnY[2] = (nValue>>3)&0x1;
		nRgnY[3] = (nValue>>4)&0x1;
		nRgnY[4] = (nValue>>5)&0x1;
		nRgnY[5] = (nValue>>6)&0x1;
	}

	// Dynamic Saturation
	int nSatMax = g_CFrmConnect->ReadRegByAddr(reg_dpy_sat_max)&0xff;
	int nSatMin = g_CFrmConnect->ReadRegByAddr(reg_dpy_sat)&0xff;
	int nSatCur = g_CFrmConnect->ReadRegByAddr(sta_dpy_dyn_sat)&0xff0000;

	// YUV->RGB Matrix
	char szYes[2][16] = {"No", "Yes"};
	char szMatrix[32];
	UINT nMatrix[9] = {0,0,0,0,0,0,0,0,0};
	double dMatrix[9] = {0,0,0,0,0,0,0,0,0};
	UINT nRec601[9] = {0x4a8, 0x0, 0x662, 0x4a8, 0x3e70, 0x3cbf, 0x4a8, 0x812, 0x0};
	UINT nRec709[9] = {0x4a8, 0x0, 0x72c, 0x4a8, 0x3f26, 0x3ddd, 0x4a8, 0x876, 0x0};
	BOOL bRec601Flag = TRUE, bRec709Flag = TRUE, bMatrixBypass = FALSE, bYPP = FALSE;
	ST_PQ_CMDSET_CLR_MATRIX_EX clrMatrix;
	memset(&clrMatrix, 0, sizeof(ST_PQ_CMDSET_CLR_MATRIX_EX));
	clrMatrix.iOSDGainBit = 6;
	clrMatrix.iOSDBiasBit = 8;

	int nIndex = 0;
	//INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_ColorMatrix, BSL_CMD_READ_TUNING_MODULE, &clrMatrix, sizeof(ST_PQ_CMDSET_CLR_MATRIX_EX));
	//if (nRet != sizeof(ST_PQ_CMDSET_CLR_MATRIX_EX))
	//{
	//	AfxMessageBox("Read clrMatrix Parameter Failed!");
	//	return;
	//}
	//else
	//{
	//	for (i = 0; i < 9; i++)
	//	{
	//		nMatrix[i] = clrMatrix.curMatrix[i]&0x3fff;
	//		dMatrix[i] = (double)clrMatrix.curMatrix[i]/1024;

	//		if (bRec601Flag) if (nMatrix[i] !=  nRec601[i]) bRec601Flag = FALSE;
	//		if (bRec709Flag) if (nMatrix[i] !=  nRec709[i]) bRec709Flag = FALSE;
	//	}
	//}

	if (bRec601Flag)
		strcpy(szMatrix, "SDTV(Rec601)");
	else if (bRec709Flag)
		strcpy(szMatrix, "HDTV(Rec709)");
	else
		strcpy(szMatrix, "Unknown");

	if( RegReadByte(reg_dpy_matrix_bypass, (byte*)&nValue))
	{
		bMatrixBypass = nValue&0x1;
	}
	if( RegReadByte(reg_dpy_ypp, (byte*)&nValue))
	{
		bYPP = nValue&0x1;
	}

	// Range
	int nRangeDetect;
	BOOL bUseFullHue = TRUE;

	//vanda to do
	//if (g_SiSUart.GetHueRangeDefine(nRangeDetect))
	//{
	//	bUseFullHue = (nRangeDetect == 101)?TRUE:FALSE;
	//}

	int nBitOffset = 10-clrMatrix.iOSDGainBit;
	clrMatrix.iContrast >>= nBitOffset;
	clrMatrix.iSaturation >>= nBitOffset;
	clrMatrix.iCTRGBGain[0] >>= nBitOffset;
	clrMatrix.iCTRGBGain[1] >>= nBitOffset;
	clrMatrix.iCTRGBGain[2] >>= nBitOffset;

	// Gamma
	BOOL bGammaBypass = FALSE;
	UINT nGammaBit = 0;
	UINT nDitherBit = 0; // 12bit:0 10bit:1 9bit:2 8bit:3
	BOOL bDitherTemp = FALSE;
	if ( RegReadByte(0x5840c091, (byte*)&nValue))
	{
		bGammaBypass = nValue&0x1;
	}
	if ( RegReadWord(0x5840c000, &nValue))
	{
		bDitherTemp = (nValue>>4)&0x1;
		switch((nValue>>8)&0x3)
		{
			case 0:
				nDitherBit = 12;
				break;
			case 1:
				nDitherBit = 10;
				break;
			case 2:
				nDitherBit = 9;
				break;
			case 3:
				nDitherBit = 8;
				break;
			default:
				;
		}
		if ((nValue>>24)&0x1) nGammaBit = 12;
		else nGammaBit = 10;
	}

	char szTintTemp[32];
	char szDebug[65535];
	sprintf_s(szDebug, "Chip ID= %x, SubVer = %x\r\nVender ID= %x\r\n\r\n"
					 "ADI:\r\n\tInput Source= %s%s\r\n\tColor Format=%s%s\r\n\tInput Size= H %d x V %d\r\n\tCapture Size= H %d x V %d\r\n\tInterlace= %s\r\n\tInput Frame Rate= %.3lf\r\n\tOverscan= H %d, V %d\r\n"
                     "MMC:\r\n\tEncode= %s\r\n\tColor Format= %s\r\n\tWindow Size= H %d x V %d\r\n"
					 "GFX:\r\n\t422 Blending(121)= %s\r\n\tDither= %s, temporal = %s\r\n\tRGB2YCbCr= %s\r\n"
					 "SLR:\r\n\t%s\r\n\t422= %s, 444->422 internal= %s, 422->444 internal= %s\r\n"
					 "DPY:\r\n\t%sDisplay Size= H %d x V %d\r\n\tPanel Size= H %d x V %d\r\n\tOutput Frame Rate= %.3lf\r\n\tFrame Lock: %s(Lock %s)\r\n\tFrame Lock Rate: %d (%d lines)\r\n\tUV Coring: trans= %d, threshold= %d\r\n\tDynamic Saturation: Min=%d, Max=%d, Cur=%d\r\n\tClearWhite: %s\r\n"
					 "NR:\r\n\tTemporal NR: Luma= %s, Chroma= %s\r\n\tSpatial NR: Horizontal= %s, Vertical= %s\r\n\tSigmaNR: %s\r\n\tBlock NR: %s\r\n\tMosquito NR: %s\r\n"
					 "DCR:%s\r\n\tHistogram EQ: %s\r\n\tDynamic Contrast: %s\r\n\tHistogram EQ Chroma: %s\r\n\tUser Curve: %s\r\n"
					 "RGN:\r\n\tRegion0: Detect= %s, Hue= %s, Luma= %s"
					 "\r\n\tRegion1: Detect= %s, Hue= %s, Luma= %s"
					 "\r\n\tRegion2: Detect= %s, Hue= %s, Luma= %s"
					 "\r\n\tRegion3: Detect= %s, Hue= %s, Luma= %s"
					 "\r\n\tRegion4: Detect= %s, Hue= %s, Luma= %s"
					 "\r\n\tRegion5: Detect= %s, Hue= %s, Luma= %s"
					 "\r\n\tFleshTone: Detect= %s, Hue= %s, Luma= %s\r\n"
					 "Matrix:\r\n\tBypass= %s\r\n\tYPP Register= %s\r\n\tYUV->RGB Matrix= %s\r\n\t"
					 "\t|    0x%x\t0x%x\t0x%x\t|\t|    %.3lf\t%.3lf\t%.3lf\t|\r\n\t"
					 "Matrix= \t|    0x%x\t0x%x\t0x%x\t|      =\t|    %.3lf\t%.3lf\t%.3lf\t|\r\n\t"
					 "\t|    0x%x\t0x%x\t0x%x\t|\t|    %.3lf\t%.3lf\t%.3lf\t|\r\n"
					 "Range:\r\n\t(Gain Bit : %d, Bias Bit : %d)\r\n\tContrast= %d\r\n\tBrightness= %d\r\n\tColor= %d\r\n\tTint= %s\r\n\t"
					 "R-Gain= %d\r\n\tG-Gain= %d\r\n\tB-Gain= %d\r\n\t"
					 "R-Offset= %d\r\n\tG-Offset= %d\r\n\tB-Offset= %d\r\n"
					 "Gamma:\r\n\t%d Bit Gamma Table %sd\r\n\t12Bit->%dBit %s Dithering\r\n"
					 ,
					 nChipID>>16, nChipSubID, nChipID&0xffff,
					 szSourceName[nInputSource], szHDMIMode, szColorSpaceName[nColorSpaceADI], szHDMIColor, nWidthSRC, nHeightSRC, nWidthADI, nHeightADI, bInterlace?"YES":"NO", dInputFrameRate, ROUND((double)(nWidthSRC-nWidthADI)*100/nWidthSRC), ROUND((double)(nHeightSRC-nHeightADI)*100/nHeightSRC),
					 szEncodeName[nEncodeMode], szColorSpaceName[nColorSpaceMMC], nWidthMMC, nHeightMMC,
					 szEnable[bGFX422BlendEn], szEnable[nGFXDither], szEnable[nGFXDitherTmp], szRGB2YCCRange[nGFXRGB2YCCRange],
					 szScaling, szEnable[bySlr422[0]], szEnable[bySlr422[1]], szEnable[bySlr422[2]],
					 szDpyValidSize, nWidthDPY, nHeightDPY, nWidthPNL, nHeightPNL, dOutputFrameRate, szEnable[bFmLck], bFmLckStaOK?"OK":"NG", nFmLckRate, nFmLckRate*2, nUVCoring_trans, nUVCoring_th, nSatMin, nSatMax, nSatCur, szEnable[bClearWhite],
					 szEnable[bTNRL], szEnable[bTNRC], szEnable[bSNRH], szEnable[bSNRV], szEnable[bSigmaNR], szEnable[bDBK], szEnable[bMNR],
					 szHistWnd, szEnable[bHist], szEnable[bDynL], szEnable[bDynC], szEnable[bUserCuv],
					 szEnable[nRgnEn[0]], szEnable[!nRgnHue[0]], szEnable[nRgnY[0]],
					 szEnable[nRgnEn[1]], szEnable[!nRgnHue[1]], szEnable[nRgnY[1]],
					 szEnable[nRgnEn[2]], szEnable[!nRgnHue[2]], szEnable[nRgnY[2]],
					 szEnable[nRgnEn[3]], szEnable[!nRgnHue[3]], szEnable[nRgnY[3]],
					 szEnable[nRgnEn[4]], szEnable[!nRgnHue[4]], szEnable[nRgnY[4]],
					 szEnable[nRgnEn[5]], szEnable[!nRgnHue[5]], szEnable[nRgnY[5]],
					 szEnable[nRgnEn[6]], szEnable[!nRgnHue[6]], szEnable[nRgnY[6]],
					 szYes[bMatrixBypass], szEnable[bYPP], szMatrix,
					 nMatrix[0], nMatrix[1], nMatrix[2], dMatrix[0], dMatrix[1], dMatrix[2], 
					 nMatrix[3], nMatrix[4], nMatrix[5], dMatrix[3], dMatrix[4], dMatrix[5],
					 nMatrix[6], nMatrix[7], nMatrix[8], dMatrix[6], dMatrix[7], dMatrix[8],
					 clrMatrix.iOSDGainBit, clrMatrix.iOSDBiasBit,
					 clrMatrix.iContrast, clrMatrix.iBrightness, clrMatrix.iSaturation, clrMatrix.iHue>-1?(bUseFullHue?(itoa(clrMatrix.iHue, szTintTemp, 10)):g_szTint[clrMatrix.iHue]):"Unknown",
					 clrMatrix.iCTRGBGain[0], clrMatrix.iCTRGBGain[1], clrMatrix.iCTRGBGain[2], clrMatrix.iCTRGBBias[0], clrMatrix.iCTRGBBias[1], clrMatrix.iCTRGBBias[2],
					 nGammaBit, szEnable[!bGammaBypass], nDitherBit, bDitherTemp?"3D":"2D"
					 );
	//AfxMessageBox(szDebug);
	SetDlgItemText(IDC_EDIT_INFO, szDebug);
	m_ctrlEditInfo.SetScrollPos(SB_VERT, nPosV, FALSE);
	m_ctrlEditInfo.SetScrollPos(SB_HORZ, nPosH, FALSE);
	m_ctrlEditInfo.LineScroll(nPosV, nPosH);
}

void CDebugDlg::OnGetDebug() 
{
	if (g_CFrmConnect->m_bTvConnect) GetDebugFunc();
	else
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
}

void CDebugDlg::GetDebugFunc()
{
	m_dlgDebugPage1.GetDebugFunc();
	m_dlgDebugPage2.GetDebugFunc();
}

void CDebugDlg::OnInitValue() 
{
	if (g_CFrmConnect->m_bTvConnect)
	{
		m_bDoInit = TRUE;
		m_bInited = TRUE;
		m_dlgDebugPage1.SetInitValue(m_bDoInit,m_bInited);
		m_dlgDebugPage2.SetInitValue(m_bDoInit,m_bInited);
		GetDebugFunc();
		((CButton*)GetDlgItem(IDC_CHECK_SYNC))->EnableWindow(TRUE);
	}
	else
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
}

void CDebugDlg::TabSwitch(int nIndex)
{
	bool bInfo = false, bSlrCoeff = false/*, bTerm = false, bDebugMisc = false*/;
	
	m_ctrlTabDebug.SetCurSel(nIndex);
	m_nTabSel = nIndex;
	switch(nIndex)
	{
	case 0:
		bInfo = true;
		break;
	case 1:
		bSlrCoeff = true;
		break;
	//case 2:
	//	bTerm = true;
	//	break;
	//case 2:
	//	bDebugMisc = true;
	//	break;
	}
	
	GetDlgItem(IDC_EDIT_INFO)->EnableWindow(bInfo?TRUE:FALSE);
	GetDlgItem(IDC_EDIT_INFO)->ShowWindow(bInfo?SW_SHOW:SW_HIDE);
	GetDlgItem(IDC_BTN_GET_INFO)->EnableWindow(bInfo?TRUE:FALSE);
	GetDlgItem(IDC_BTN_GET_INFO)->ShowWindow(bInfo?SW_SHOW:SW_HIDE);
	m_dlgSlrCoeff.EnableWindow(bSlrCoeff?TRUE:FALSE);
	m_dlgSlrCoeff.ShowWindow(bSlrCoeff?SW_SHOW:SW_HIDE);
	//m_dlgTerm.EnableWindow(bTerm?TRUE:FALSE);
	//m_dlgTerm.ShowWindow(bTerm?SW_SHOW:SW_HIDE);
	//m_dlgDebugMisc.EnableWindow(bDebugMisc?TRUE:FALSE);
	//m_dlgDebugMisc.ShowWindow(bDebugMisc?SW_SHOW:SW_HIDE);
}

void CDebugDlg::OnSelchangeTabDebug(NMHDR* pNMHDR, LRESULT* pResult) 
{

	TabSwitch(m_ctrlTabDebug.GetCurSel());
	
	*pResult = 0;
}

void CDebugDlg::TabSwitchAll(int nIndex)
{
	bool bPage1 = false, bPage2 = false;
	
	m_ctrlTabDebugAll.SetCurSel(nIndex);
	m_nTabSelAll= nIndex;
	switch(nIndex)
	{
	case 0:
		bPage1= true;
		break;
	case 1:
		bPage2= true;
		break;
	}
	
	m_dlgDebugPage1.EnableWindow(bPage1?TRUE:FALSE);
	m_dlgDebugPage1.ShowWindow(bPage1?SW_SHOW:SW_HIDE);
	m_dlgDebugPage2.EnableWindow(bPage2?TRUE:FALSE);
	m_dlgDebugPage2.ShowWindow(bPage2?SW_SHOW:SW_HIDE);
}

void CDebugDlg::OnSelchangeTabDebugAll(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	TabSwitchAll(m_ctrlTabDebugAll.GetCurSel());
	
	*pResult = 0;
}


void CDebugDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
	UpdateData(TRUE);
}
