
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "PanelSetDlg.h"
#include "ProgressDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CProgressDlg *g_pProgressDlg;
extern CPanelSetLogoDlg *m_pPanelSetLogo;
extern CPanelSetPanelDlg *m_pPanelSetPanel;
extern CPanelSetLVDSDlg *m_pPanelSetLVDS;
extern CPanelSetFineTuneDlg *m_pPanelSetFineTune;
extern CPanelSetAllPLLDlg *m_pPanelSetAllPLL;
CPanelSetDlg *g_pPanelSet;

BOOL PanelSetBin2INI(char* pInFile, char *pOutFile);

/////////////////////////////////////////////////////////////////////////////
// CPanelSetDlg dialog

CPanelSetDlg::CPanelSetDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPanelSetDlg::IDD, pParent)
{
        //{{AFX_DATA_INIT(CPanelSetDlg)
        // NOTE: the ClassWizard will add member initialization here
        //}}AFX_DATA_INIT

        g_pPanelSet = (CPanelSetDlg*) this;

        memset(m_szLabel, 0, sizeof(m_szLabel));

        bCreate=TRUE;

        m_nFrmRateMode = FR_60HZ;
        m_nChipSet = CHIP_SEL_531;
        m_LogoSize = 0;

        m_bUseCustomBaseClk = FALSE;
        m_nCalcMethod = 0;

        m_bLogoBinLoad = FALSE;
        m_bKeepRatio = FALSE;
        m_bAddFrameLock60=TRUE;
        m_bAddFrameLock50 = TRUE;
        m_bAddFrameLock48 = SUPPORT_24in_50out;
        m_bFixFrameLock = FALSE;
        FT_bFineTunePanel = FALSE;

        m_bLimitVtotal[FR_48HZ] = FALSE;
        m_bLimitVtotal[FR_50HZ] = FALSE;
        m_bLimitVtotal[FR_60HZ] = FALSE;
        //m_bLimitVtotal[FR_120HZ] = FALSE;

        //m_dHSRMEMC = 0.10;
        //m_dHDRMEMC = 0.875;
        //m_dVSRMEMC = 0.10;
        //m_dVDRMEMC = 0.80;

        m_dHSR = (double)44/280;
        m_dHDR = (double)148/280;
        m_dVSR = (double)5/45;
        m_dVDR = (double)10/45;
        //========Panel Spec============
        m_dPClkMin = 56.00;
        m_dPClkMid = 74.58;
        m_dPClkMax = 85.00;
        m_dPClkMidPal = 63.00;
		m_dChipPClk = 150;
        
		m_nHactive = 1920;
        m_nVactive = 1080;

        m_nHPeriodMin = 1050; m_nHPeriodMid = 1100; m_nHPeriodMidPal = 1237, m_nHPeriodMax = 1647;
        m_nVPeriodMin = 1085; m_nVPeriodMid = 1130; m_nVPeriodMidPal = 1200; m_nVPeriodMax = 1341;

        m_nPanelInvert=0;
        m_nSingleDual = LVDS_LINK_DUAL;
        m_nLVDSLinkSwap = 0;
        m_nPanelLinkSwap=0;
        m_nLVDSType = LVDS_TYPE_VESA_MSB;
        m_nPanelBit = 8;
        m_nInterFace =PNL_INTERFACE_LVDS;
        m_nHVSyncEnable =PNL_HVSYNC_ENABLE;
        m_nHSyncPolarity =PNL_HIGH_ACTIVE;
        m_nVSyncPolarity =PNL_HIGH_ACTIVE;
        //========Panel Setting============
        m_nPHend[FR_48HZ] = m_nPHend[FR_50HZ] = 1099; m_nPHend[FR_60HZ] = 1099;
        m_nPVend[FR_48HZ] = m_nPVend[FR_50HZ] = 1325; m_nPVend[FR_60HZ] = 1125;

        m_nVtotalMax[FR_48HZ] = m_nVtotalMax[FR_50HZ] = 1352; m_nVtotalMax[FR_60HZ] = 1157; //m_nVtotalMax[FR_120HZ] = 1029;

        m_nPHSstart[FR_48HZ] = m_nPHSstart[FR_50HZ] = m_nPHSstart[FR_60HZ] =1;//= m_nPHSstart[FR_120HZ] = 1;
        m_nPHSend[FR_48HZ] = m_nPHSend[FR_50HZ] = 10;  m_nPHSend[FR_60HZ] = 22; //m_nPHSend[FR_120HZ] = 10;
        m_nPVSstart[FR_48HZ] = m_nPVSstart[FR_50HZ] = m_nPVSstart[FR_60HZ] = 1;//m_nPVSstart[FR_120HZ] = 1;
        m_nPVSend[FR_48HZ] = m_nPVSend[FR_50HZ] = 7; m_nPVSend[FR_60HZ] = 5; //m_nPVSend[FR_120HZ] = 7;

        m_nPHDstart[FR_48HZ] = m_nPHDstart[FR_50HZ] = 74; m_nPHDstart[FR_60HZ] = 74; //m_nPHDstart[FR_120HZ] = 25;
        m_nPVDstart[FR_48HZ] = m_nPVDstart[FR_50HZ] = 16; m_nPVDstart[FR_60HZ] = 16; //m_nPVDstart[FR_120HZ] = 13;

        for (int i = FR_48HZ; i <= FR_60HZ; i++)
        {
        m_nHtotal[i]=(((m_nPHend[i]+1)*2)/m_nSingleDual);
        m_nVtotal[i]=m_nPVend[i];
        m_nPHDstart[i] = (m_nPHDstart[i]*2)/m_nSingleDual;
        m_nPHSend[i] = (m_nPHSend[i]*2)/m_nSingleDual;
        m_nPHDend[i] = (m_nPHDstart[i]+(m_nHactive/m_nSingleDual));
        m_nPVDend[i] = m_nPVDstart[i]+m_nVactive;
        }

        m_nrefdiv[FR_48HZ] = 0;
        m_nndiv[FR_48HZ] = 42;
        m_ntxdiv[FR_48HZ] = 1;
        m_nfddiv[FR_48HZ] = 13;

        m_nrefdiv[FR_50HZ] = 0;
        m_nndiv[FR_50HZ] = 41;
        m_ntxdiv[FR_50HZ] = 1;
        m_nfddiv[FR_50HZ] = 13;

        m_nrefdiv[FR_60HZ] = 0;
        m_nndiv[FR_60HZ] = 41;
        m_ntxdiv[FR_60HZ] = 1;
        m_nfddiv[FR_60HZ] = 13;

        //m_nrefdiv[FR_120HZ] = 3;
        //m_nndiv[FR_120HZ] = 27;
        //m_ntxdiv[FR_120HZ] = 0;
        //=============Power sequence===============
        m_nPPOnDelay = 25;
        m_nPBLOnDelay = 500;
        m_nPBLOffDelay = 250;
        m_nPPOffDelay = 30;
        //===========PWM Setting=========================
        m_dBLPWMFBase = 160;
        m_nBLOrder = 0;
        m_bPWMRefVSync = FALSE;
        m_nPWMSource = PWM_SOURCE_24576K;
        m_dPWMRatioMin = 10;
        m_dPWMRatioMax = 100;

        m_nBL = 100;
        //=========Background color of Logo===========================
        m_colorLogoBG = 0x00ffffff;
        //=========LVDS MAP===========================
        int nNewLVDSMapPin[2][7]= {{2, 3, 4, 1, 5, 6, 0}, {2, 3, 4, 1, 5, 6, 0}};
        memcpy(m_nLVDSMapPin, nNewLVDSMapPin, sizeof(nNewLVDSMapPin));
        m_nTXSwing=8;
        m_nTXClockSwing=8;
        //====================================
        m_dFv[FR_48HZ] = 48;
        m_dFv[FR_50HZ] = 50;
        m_dFv[FR_60HZ] = 60;
        //m_dFv[FR_120HZ] = 120;

        //m_nSSCEnable[FR_48HZ] = m_nSSCEnable[FR_50HZ] = m_nSSCEnable[FR_60HZ] = 0;//m_nSSCEnable[FR_120HZ] = 0;
        //m_nSSCType[FR_48HZ] = m_nSSCType[FR_50HZ] = m_nSSCType[FR_60HZ] = 1;//m_nSSCType[FR_120HZ] = 1;
        //m_nf_div[FR_48HZ] = m_nf_div[FR_50HZ] = m_nf_div[FR_60HZ] = 0;//m_nf_div[FR_120HZ] = 0;

        m_nLogoH = 248;
        // Fix logo size
        m_nLogoV = 143;
        m_nLogoSlrH = 248;
        m_nLogoSlrV = 143;
        m_nLogoDpyH = 362;
        m_nLogoDpyV = 336;
        m_bLogoCenter = TRUE;
        m_nLogoSlrConfig = 1;
        m_nLogoSlrHFactor = 0x800;
        m_nLogoSlrVFactor = 0x800;

		m_nDynBacklight_Max = 100;
		m_nDynBacklight_Min = 20;
		m_nDynBacklight_Normal = 86;

        //m_bSSCCheck[FR_48HZ] = m_bSSCCheck[FR_50HZ] = m_bSSCCheck[FR_60HZ] = FALSE;//m_bSSCCheck[FR_120HZ] = FALSE;

        m_dCalcParm = 0.5;

        m_cLogo = NULL;
        m_bDisplayLogo = TRUE;

        //m_dCustomPClk = 0;
        m_bNeedConnectReset = FALSE;

        m_nTabListSel = 0;

        InitPanelSetItem();
}

void CPanelSetDlg::DoDataExchange(CDataExchange* pDX)
{
        CDialog::DoDataExchange(pDX);
        //{{AFX_DATA_MAP(CPanelSetDlg)
        DDX_Control(pDX, IDC_TAB_PANEL_SET_TABLE, m_ctrlTabTable);
        //}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CPanelSetDlg, CDialog)
        //{{AFX_MSG_MAP(CPanelSetDlg)
        //ON_WM_PAINT()
        ON_WM_DESTROY()
        ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_PANEL_SET_TABLE, OnSelchangeTabPanelSetTable)
        ON_WM_SHOWWINDOW()
        //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPanelSetDlg message handlers
BOOL CPanelSetDlg::OnInitDialog()
{
        CDialog::OnInitDialog();
        char szText[32];

        sprintf(szText, "Panel Setting (Power Sequence)");
        m_ctrlTabTable.InsertItem(TABLE_PANEL_SETTING, szText, 0);
        m_pDlgPanel.Create(IDD_DIALOG_PANEL_SET_PANEL, this);

        sprintf(szText, "Logo");
        m_ctrlTabTable.InsertItem(TABLE_LOGO, szText, 1);
        m_pDlgLogo.Create(IDD_DIALOG_PANEL_SET_LOGO, this);

        sprintf(szText, "LVDS Setting");
        m_ctrlTabTable.InsertItem(TABLE_BOARD_LVDS, szText, 2);
        m_pDlgLVDS.Create(IDD_DIALOG_PANEL_SET_LVDS, this);

        sprintf(szText, "Fine Tune Setting");
        //m_ctrlTabTable.InsertItem(TABLE_FINE_TUNE, szText, 3);
        m_pDlgFineTune.Create(IDD_DIALOG_PANEL_SET_FINE_TUNE, this);
        //m_pDlgFineTune.EnableWindow(FALSE);
        //m_pDlgFineTune.ShowWindow(SW_HIDE);

        AdjustSubTable();
        ActiveTabList(m_nTabListSel);

        m_nChipSet = CHIP_SEL_531;

        // Init dlg value
        ((CSpinButtonCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_SPIN_H_T))->SetRange(2, 3000);
        ((CSpinButtonCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_SPIN_V_T))->SetRange(1, 2000);
        ((CSpinButtonCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_SPIN_H_P_D_S))->SetRange(1, 3000);
        ((CSpinButtonCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_SPIN_V_P_D_S))->SetRange(1, 2000);
        ((CSpinButtonCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_SPIN_H_T))->SetBuddy(m_pPanelSetPanel->GetDlgItem(IDC_EDIT_H_TOTAL));
        ((CSpinButtonCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_SPIN_V_T))->SetBuddy(m_pPanelSetPanel->GetDlgItem(IDC_EDIT_V_TOTAL));
        ((CSpinButtonCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_SPIN_H_P_D_S))->SetBuddy(m_pPanelSetPanel->GetDlgItem(IDC_EDIT_H_D_S));
        ((CSpinButtonCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_SPIN_V_P_D_S))->SetBuddy(m_pPanelSetPanel->GetDlgItem(IDC_EDIT_V_D_S));
        ((CEdit*)m_pPanelSetPanel->GetDlgItem(IDC_EDIT_PANEL_SET_LABEL))->SetLimitText(19);
         ((CButton*)m_pPanelSetPanel->GetDlgItem(IDC_CHECK_FINE_TUNE_SETTING))->SetCheck(FT_bFineTunePanel);

        Calc();
        UpdateItemUI();

        return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPanelSetDlg::AdjustSubTable()
{
	CRect rect;

        m_ctrlTabTable.GetWindowRect(&rect);
        this->ScreenToClient(&rect);
        m_ctrlTabTable.AdjustRect(FALSE, &rect);

        m_pDlgPanel.MoveWindow(&rect, FALSE);
        m_pDlgLogo.MoveWindow(&rect, FALSE);
        m_pDlgLVDS.MoveWindow(&rect, FALSE);
        //m_pDlgFineTune.MoveWindow(&rect, FALSE);
}

void CPanelSetDlg::UpdateSpecItem()
{
        char szText[32];

        m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_H_TOTAL_MIN, m_nHPeriodMin);
        m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_H_TOTAL_MID, m_nHPeriodMid);
        m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_H_TOTAL_MID_PAL, m_nHPeriodMidPal);
        m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_H_TOTAL_MAX, m_nHPeriodMax);
        m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_V_TOTAL_MIN, m_nVPeriodMin);
        m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_V_TOTAL_MID, m_nVPeriodMid);
        m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_V_TOTAL_MID_PAL, m_nVPeriodMidPal);
        m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_V_TOTAL_MAX, m_nVPeriodMax);
        m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_H_ACTIVE, m_nHactive);
        m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_V_ACTIVE, m_nVactive);

        sprintf(szText, "%.2f", m_dPClkMin);
        m_pPanelSetPanel->SetDlgItemText(IDC_EDIT_PCLK_MIN, szText);
        sprintf(szText, "%.2f", m_dPClkMid);
        m_pPanelSetPanel->SetDlgItemText(IDC_EDIT_PCLK_MID, szText);
        sprintf(szText, "%.2f", m_dPClkMidPal);
        m_pPanelSetPanel->SetDlgItemText(IDC_EDIT_PCLK_MID_PAL, szText);
        sprintf(szText, "%.2f", m_dPClkMax);
        m_pPanelSetPanel->SetDlgItemText(IDC_EDIT_PCLK_MAX, szText);

      m_pPanelSetPanel->GetDlgItem(IDC_EDIT_H_TOTAL_MIN)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_EDIT_H_TOTAL_MID)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_EDIT_H_TOTAL_MAX)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_EDIT_V_TOTAL_MIN)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_EDIT_V_TOTAL_MID)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_EDIT_V_TOTAL_MAX)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_EDIT_H_ACTIVE)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_EDIT_V_ACTIVE)->EnableWindow(!FT_bFineTunePanel);

        m_pPanelSetPanel->GetDlgItem(IDC_EDIT_PCLK_MIN)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_EDIT_PCLK_MID)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_EDIT_PCLK_MAX)->EnableWindow(!FT_bFineTunePanel);
        if(g_pPanelSet->m_nCalcMethod == 2)
        {
            m_pPanelSetPanel->GetDlgItem(IDC_EDIT_H_TOTAL_MID_PAL)->EnableWindow(!FT_bFineTunePanel);
            m_pPanelSetPanel->GetDlgItem(IDC_EDIT_V_TOTAL_MID_PAL)->EnableWindow(!FT_bFineTunePanel);
            m_pPanelSetPanel->GetDlgItem(IDC_EDIT_PCLK_MID_PAL)->EnableWindow(!FT_bFineTunePanel);
        }

}

void CPanelSetDlg::UpdateHVSyncItem()
{
        BOOL b24in60out=FALSE;
        if(((m_bAddFrameLock48 == SUPPORT_24in_48out) && m_nFrmRateMode == FR_48HZ) || ((m_bAddFrameLock48 == SUPPORT_24in_60out) && m_nFrmRateMode == FR_48HZ) || (m_bAddFrameLock50 && m_nFrmRateMode == FR_50HZ) || (m_bAddFrameLock60 && m_nFrmRateMode == FR_60HZ))
        {
                if((m_bAddFrameLock48 == SUPPORT_24in_60out) && m_nFrmRateMode == FR_48HZ)
                {
                    m_nFrmRateMode = FR_60HZ;
                    b24in60out=TRUE;
                }
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_H_TOTAL, m_nHtotal[m_nFrmRateMode]);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_V_TOTAL, m_nVtotal[m_nFrmRateMode]);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_H_BLANK, m_nHblank[m_nFrmRateMode]);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_V_BLANK, m_nVblank[m_nFrmRateMode]);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_H_S_S, m_nPHSstart[m_nFrmRateMode]);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_V_S_S, m_nPVSstart[m_nFrmRateMode]);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_H_S_E, m_nPHSend[m_nFrmRateMode]);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_V_S_E, m_nPVSend[m_nFrmRateMode]);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_H_D_S, m_nPHDstart[m_nFrmRateMode]);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_V_D_S, m_nPVDstart[m_nFrmRateMode]);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_H_D_E, m_nPHDend[m_nFrmRateMode]);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_V_D_E, m_nPVDend[m_nFrmRateMode]);
                m_pPanelSetPanel->SetDlgItemInt(IDC_RICHEDIT_H_VERIFY, m_nHVerify[m_nFrmRateMode]);
                m_pPanelSetPanel->SetDlgItemInt(IDC_RICHEDIT_V_VERIFY, m_nVVerify[m_nFrmRateMode]);

                BOOL bHDisplayEndVerify = FALSE;
               // ((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_EDIT_H_D_E))->SetBackgroundColor(FALSE, bHDisplayEndVerify?RGB(255, 0, 0):GetSysColor(COLOR_3DFACE));
                //((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_EDIT_V_D_E))->SetBackgroundColor(FALSE, GetSysColor(COLOR_3DFACE));
                ((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_H_VERIFY))->SetBackgroundColor(FALSE, (m_nHVerify[m_nFrmRateMode] == 0)?RGB(0, 255, 0):RGB(255, 0, 0));
                ((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_V_VERIFY))->SetBackgroundColor(FALSE, (m_nVVerify[m_nFrmRateMode] == 0)?RGB(0, 255, 0):RGB(255, 0, 0));
                if(b24in60out)
                {
                    m_nFrmRateMode = FR_48HZ;
                }
        }
        else
        {
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_H_TOTAL, 0);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_V_TOTAL, 0);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_H_BLANK, 0);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_V_BLANK, 0);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_H_S_S, 0);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_V_S_S, 0);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_H_S_E, 0);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_V_S_E, 0);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_H_D_S, 0);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_V_D_S, 0);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_H_D_E, 0);
                m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_V_D_E, 0);
                m_pPanelSetPanel->SetDlgItemInt(IDC_RICHEDIT_H_VERIFY, 0);
                m_pPanelSetPanel->SetDlgItemInt(IDC_RICHEDIT_V_VERIFY, 0);
                //((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_EDIT_H_D_E))->SetBackgroundColor(FALSE,RGB(255, 255, 255));
                //((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_EDIT_V_D_E))->SetBackgroundColor(FALSE,RGB(255, 255, 255));
                ((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_H_VERIFY))->SetBackgroundColor(FALSE,RGB(255, 255, 255));
                ((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_V_VERIFY))->SetBackgroundColor(FALSE,RGB(255, 255, 255));
        }
        m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_H_VERIFY)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_V_VERIFY)->EnableWindow(!FT_bFineTunePanel);

        m_pPanelSetPanel->m_ctrledit_H_S_S.SetReadOnly(!FT_bFineTunePanel);
        m_pPanelSetPanel->m_ctrledit_V_S_S.SetReadOnly(!FT_bFineTunePanel);
        m_pPanelSetPanel->m_ctrledit_H_D_E.SetReadOnly(!FT_bFineTunePanel);
        m_pPanelSetPanel->m_ctrledit_V_D_E.SetReadOnly(!FT_bFineTunePanel);


}

void CPanelSetDlg::UpdateMainPageOtherItem()
{

        //((CComboBox*)m_pPanelSetPanel->GetDlgItem(IDC_COMBO_CHIP_SEL))->SetCurSel(m_nChipSet);

        // LVDS Setting
        ((CComboBox*)m_pPanelSetPanel->GetDlgItem(IDC_COMBO_S_D))->SetCurSel(m_nSingleDual-1);
        ((CComboBox*)m_pPanelSetPanel->GetDlgItem(IDC_COMBO_LVDS_TYPE))->SetCurSel(m_nLVDSType);
        ((CComboBox*)m_pPanelSetPanel->GetDlgItem(IDC_COMBO_PANEL_BIT))->SetCurSel(m_nPanelBit/2-3);
        ((CComboBox*)m_pPanelSetPanel->GetDlgItem(IDC_COMBO_PANEL_LINK_SWAP))->SetCurSel(m_nPanelLinkSwap);

        // Panel Setting
        ((CComboBox*)m_pPanelSetPanel->GetDlgItem(IDC_COMBO_PANEL_INVERT))->SetCurSel(m_nPanelInvert);
        ((CComboBox*)m_pPanelSetPanel->GetDlgItem(IDC_COMBO_PNL_INTERFACE))->SetCurSel(m_nInterFace);
        ((CComboBox*)m_pPanelSetPanel->GetDlgItem(IDC_COMBO_HVSYNC_EN))->SetCurSel(m_nHVSyncEnable);
        ((CComboBox*)m_pPanelSetPanel->GetDlgItem(IDC_COMBO_HSYNC_POLARITY))->SetCurSel(m_nHSyncPolarity );
        ((CComboBox*)m_pPanelSetPanel->GetDlgItem(IDC_COMBO_VSYNC_POLARITY))->SetCurSel(m_nVSyncPolarity);

        // Frame Rate
        ((CComboBox*)m_pPanelSetPanel->GetDlgItem(IDC_COMBO_FV))->SetCurSel(m_nFrmRateMode);
        ((CButton*)m_pPanelSetPanel->GetDlgItem(IDC_CHECK_SUPPORT_60))->SetCheck(m_bAddFrameLock60);
        ((CButton*)m_pPanelSetPanel->GetDlgItem(IDC_CHECK_SUPPORT_50))->SetCheck(m_bAddFrameLock50);
        ((CButton*)m_pPanelSetPanel->GetDlgItem(IDC_RADIO_SUPPORT_24_IN_48_OUT))->SetCheck(m_bAddFrameLock48 == SUPPORT_24in_48out?TRUE:FALSE);
        ((CButton*)m_pPanelSetPanel->GetDlgItem(IDC_RADIO_SUPPORT_24_IN_50_OUT))->SetCheck(m_bAddFrameLock48 == SUPPORT_24in_50out?TRUE:FALSE);
        ((CButton*)m_pPanelSetPanel->GetDlgItem(IDC_RADIO_SUPPORT_24_IN_60_OUT))->SetCheck(m_bAddFrameLock48 == SUPPORT_24in_60out?TRUE:FALSE);
        ((CButton*)m_pPanelSetPanel->GetDlgItem(IDC_CHECK_FIX_FRAME_LOCK))->SetCheck(m_bFixFrameLock);
        m_pPanelSetPanel->GetDlgItem(IDC_CHECK_FIX_FRAME_LOCK)->EnableWindow(m_bAddFrameLock50);
        m_pPanelSetPanel->GetDlgItem(IDC_RADIO_SUPPORT_24_IN_48_OUT)->EnableWindow(m_bAddFrameLock50);
        m_pPanelSetPanel->GetDlgItem(IDC_RADIO_SUPPORT_24_IN_50_OUT)->EnableWindow(m_bAddFrameLock50);
        m_pPanelSetPanel->GetDlgItem(IDC_RADIO_SUPPORT_24_IN_60_OUT)->EnableWindow(m_bAddFrameLock50);

        // Calc Method
        ((CComboBox*)m_pPanelSetPanel->GetDlgItem(IDC_COMBO_CALC_METHOD))->SetCurSel(m_nCalcMethod);

        // Panel Set Label
        m_pPanelSetPanel->SetDlgItemText(IDC_EDIT_PANEL_SET_LABEL, m_szLabel);

        m_pPanelSetPanel->GetDlgItem(IDC_COMBO_PANEL_INVERT)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_COMBO_PNL_INTERFACE)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_COMBO_FV)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_COMBO_CALC_METHOD)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_EDIT_PANEL_SET_LABEL)->EnableWindow(!FT_bFineTunePanel);
        //m_pPanelSetPanel->GetDlgItem(IDC_COMBO_CHIP_SEL)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_CHECK_SUPPORT_60)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_CHECK_SUPPORT_50)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_RADIO_SUPPORT_24_IN_48_OUT)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_RADIO_SUPPORT_24_IN_50_OUT)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_RADIO_SUPPORT_24_IN_60_OUT)->EnableWindow(!FT_bFineTunePanel);

}

void CPanelSetDlg::UpdateClockPageItem()
{
	char szText[32];
       BOOL b24in60out=FALSE;
	COLORREF crDulMark[2] = {RGB(255, 0, 0), RGB(0, 255, 0)}; // NG, OK
	COLORREF crDulMarkVT[2] = {RGB(224, 160, 0), RGB(0, 255, 0)}; // NG, OK
	COLORREF crTriMark[3] = {RGB(255, 0, 0), RGB(224, 160, 0), RGB(0, 255, 0)}; // LV_WORSE, LV_MARGIN, LV_GOOD
       if(((m_bAddFrameLock48 == SUPPORT_24in_48out) && m_nFrmRateMode == FR_48HZ) || ((m_bAddFrameLock48 == SUPPORT_24in_60out) && m_nFrmRateMode == FR_48HZ) || (m_bAddFrameLock50 && m_nFrmRateMode == FR_50HZ) || (m_bAddFrameLock60 && m_nFrmRateMode == FR_60HZ))
       {
                if((m_bAddFrameLock48 == SUPPORT_24in_60out) && m_nFrmRateMode == FR_48HZ)
                {
                    m_nFrmRateMode = FR_60HZ;
                    b24in60out=TRUE;
                }
        	// PLL Setting
        	m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_REFDIV, m_nrefdiv[m_nFrmRateMode]);
        	m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_NDIV, m_nndiv[m_nFrmRateMode]);
        	m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_TXDIV, m_ntxdiv[m_nFrmRateMode]);
               m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_FDDIV, m_nfddiv[m_nFrmRateMode]);

        	// Fvco, PClk, VTotal, Fv show
        	((CButton*)m_pPanelSetPanel->GetDlgItem(IDC_CHECK_V_TOTAL_LIMIT))->SetCheck(m_bLimitVtotal[m_nFrmRateMode]);
        	m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_V_TOTAL_MAX_CLOCK, m_nVtotalMax[m_nFrmRateMode]);
        	m_pPanelSetPanel->SetDlgItemInt(IDC_RICHEDIT_V_TOTAL_MIN, m_nVtotal[m_nFrmRateMode]);
        	sprintf(szText, "%.4f", m_dCurPClk[m_nFrmRateMode]);
        	m_pPanelSetPanel->SetDlgItemText(IDC_RICHEDIT_PCLK_PLL, szText);
        	sprintf(szText, "%.4f", m_dCurFv[m_nFrmRateMode]);
        	m_pPanelSetPanel->SetDlgItemText(IDC_RICHEDIT_FV, szText);
        	sprintf(szText, "%.4f", m_dCurFvMin[m_nFrmRateMode]);
        	m_pPanelSetPanel->SetDlgItemText(IDC_RICHEDIT_FV_MIN, szText);
        	sprintf(szText, "%.4f", m_dfvco[m_nFrmRateMode]);
        	m_pPanelSetPanel->SetDlgItemText(IDC_RICHEDIT_FVCO, szText);
        	//sprintf(szText, "%.4f", m_dCurFv2xMax[m_nFrmRateMode]);
        	//m_pPanelSetPanel->SetDlgItemText(IDC_RICHEDIT_2X_LOCK_MAX, szText);
        	//sprintf(szText, "%.4f", m_dCurFv2xMin[m_nFrmRateMode]);
        	//m_pPanelSetPanel->SetDlgItemText(IDC_RICHEDIT_2X_LOCK_MIN, szText);
        	//sprintf(szText, "%.4f", m_dCurFv24Max[m_nFrmRateMode]);
        	//m_pPanelSetPanel->SetDlgItemText(IDC_RICHEDIT_24_LOCK_MAX, szText);
        	//sprintf(szText, "%.4f", m_dCurFv24Min[m_nFrmRateMode]);
        	//m_pPanelSetPanel->SetDlgItemText(IDC_RICHEDIT_24_LOCK_MIN, szText);
        	//m_pPanelSetPanel->SetDlgItemText(IDC_RICHEDIT_SSC_VERIFY, m_bSSCCheck[m_nFrmRateMode]?"OK":"NG");
			
        	((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_FVCO))->SetBackgroundColor(FALSE, crDulMark[(m_dfvco[m_nFrmRateMode] >= Panel_GetMinSafeFVCO() && m_dfvco[m_nFrmRateMode] <= Panel_GetMaxSafeFVCO())]);
        	((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_PCLK_PLL))->SetBackgroundColor(FALSE, crDulMark[m_bPClkCheck[m_nFrmRateMode]]);
        	((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_FV))->SetBackgroundColor(FALSE, crTriMark[m_nFvCheck[m_nFrmRateMode]]);
        	((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_FV_MIN))->SetBackgroundColor(FALSE, crTriMark[m_nFvMinCheck[m_nFrmRateMode]]);
        	((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_V_TOTAL_MIN))->SetBackgroundColor(FALSE, crDulMarkVT[!(m_nVtotal[m_nFrmRateMode] < m_nVPeriodMin || m_nVtotal[m_nFrmRateMode] > m_nVPeriodMax)]);
			((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_EDIT_V_TOTAL_MAX_CLOCK))->SetBackgroundColor(FALSE, crDulMarkVT[!(g_pPanelSet->m_nVtotalMax[g_pPanelSet->m_nFrmRateMode] < g_pPanelSet->m_nVPeriodMin || g_pPanelSet->m_nVtotalMax[g_pPanelSet->m_nFrmRateMode] > g_pPanelSet->m_nVPeriodMax)]);

              if((m_bAddFrameLock48 == SUPPORT_24in_50out) && m_nFrmRateMode == FR_50HZ && m_bAddFrameLock50)
              {
                    m_pPanelSetPanel->SetDlgItemInt(IDC_RICHEDIT_23IN_V_TOTAL_MAX, (((m_nVtotal[m_nFrmRateMode]*50)+23)/(23*2)));
                    ((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_23IN_V_TOTAL_MAX))->SetBackgroundColor(FALSE, crDulMarkVT[!((((m_nVtotal[m_nFrmRateMode]*50)+23)/(23*2)) < m_nVPeriodMin || (((m_nVtotal[m_nFrmRateMode]*50)+23)/(23*2))> m_nVPeriodMax)]);
                    ((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_23IN_V_TOTAL_MAX))->ShowWindow(SW_SHOW);
                     m_pPanelSetPanel->GetDlgItem(IDC_STATIC_23IN_V_TOTAL_MAX)->ShowWindow(SW_SHOW);
                     m_pPanelSetPanel->GetDlgItem(IDC_STATIC_23IN_V_TOTAL_MAX)->EnableWindow(!FT_bFineTunePanel);
              }
              else
              {
                    ((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_23IN_V_TOTAL_MAX))->ShowWindow(SW_HIDE);
                     m_pPanelSetPanel->GetDlgItem(IDC_STATIC_23IN_V_TOTAL_MAX)->ShowWindow(SW_HIDE);
              }

        	//((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_2X_LOCK_MAX))->SetBackgroundColor(FALSE, crTriMark[m_nFv2xMaxCheck[m_nFrmRateMode]]);
        	//((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_2X_LOCK_MIN))->SetBackgroundColor(FALSE, crTriMark[m_nFv2xMinCheck[m_nFrmRateMode]]);
        	//((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_24_LOCK_MAX))->SetBackgroundColor(FALSE, crTriMark[m_nFv24MaxCheck[m_nFrmRateMode]]);
        	//((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_24_LOCK_MIN))->SetBackgroundColor(FALSE, crTriMark[m_nFv24MinCheck[m_nFrmRateMode]]);
        	//((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_SSC_VERIFY))->SetBackgroundColor(FALSE, crDulMark[m_bSSCCheck[m_nFrmRateMode]]);

        	// SSC
        	//((CComboBox*)m_pPanelSetPanel->GetDlgItem(IDC_COMBO_F_DIV))->SetCurSel(m_nf_div[m_nFrmRateMode]/500);
        	//((CComboBox*)m_pPanelSetPanel->GetDlgItem(IDC_COMBO_SSC_TYPE))->SetCurSel(m_nSSCType[m_nFrmRateMode]);
        	//((CButton*)m_pPanelSetPanel->GetDlgItem(IDC_CHECK_SSC))->SetCheck(m_nSSCEnable[m_nFrmRateMode]);

        	// MEMC
        	//m_pPanelSetPanel->GetDlgItem(IDC_CHECK_SHOW_100HZ)->EnableWindow(m_bAddFrameLock50);
                if(b24in60out)
                {
                    m_nFrmRateMode = FR_48HZ;
                }
       }
       else
       {
        	// PLL Setting
        	m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_REFDIV, 0);
        	m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_NDIV, 0);
        	m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_TXDIV, 0);
              m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_FDDIV, 0);

        	// Fvco, PClk, VTotal, Fv show
        	((CButton*)m_pPanelSetPanel->GetDlgItem(IDC_CHECK_V_TOTAL_LIMIT))->SetCheck(0);
        	m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_V_TOTAL_MAX_CLOCK, 0);
        	m_pPanelSetPanel->SetDlgItemInt(IDC_RICHEDIT_V_TOTAL_MIN, 0);
        	m_pPanelSetPanel->SetDlgItemInt(IDC_RICHEDIT_PCLK_PLL, 0);
        	m_pPanelSetPanel->SetDlgItemInt(IDC_RICHEDIT_FV, 0);
        	m_pPanelSetPanel->SetDlgItemInt(IDC_RICHEDIT_FV_MIN, 0);
        	m_pPanelSetPanel->SetDlgItemInt(IDC_RICHEDIT_FVCO, 0);

              ((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_FVCO))->SetBackgroundColor(FALSE,RGB(255, 255, 255));
        	((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_PCLK_PLL))->SetBackgroundColor(FALSE,RGB(255, 255, 255));
        	((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_FV))->SetBackgroundColor(FALSE,RGB(255, 255, 255));
        	((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_FV_MIN))->SetBackgroundColor(FALSE,RGB(255, 255, 255));
        	((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_V_TOTAL_MIN))->SetBackgroundColor(FALSE,RGB(255, 255, 255));
              ((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_23IN_V_TOTAL_MAX))->ShowWindow(SW_HIDE);
              m_pPanelSetPanel->GetDlgItem(IDC_STATIC_23IN_V_TOTAL_MAX)->ShowWindow(SW_HIDE);

       }
       m_pPanelSetPanel->GetDlgItem(IDC_EDIT_V_TOTAL_MAX_CLOCK)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_V_TOTAL_MIN)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_PCLK_PLL)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_FV)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_FV_MIN)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_FVCO)->EnableWindow(!FT_bFineTunePanel);
        m_pPanelSetPanel->GetDlgItem(IDC_CHECK_V_TOTAL_LIMIT)->EnableWindow(!FT_bFineTunePanel);
		
		
		((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_BTN_SHOW_ALL_PLL))->ShowWindow(SW_HIDE);
		((CRichEditCtrl*)m_pPanelSetPanel->GetDlgItem(IDC_BTN_MATCH_ALL_PLL))->ShowWindow(SW_HIDE);
       //Set2xLockDlgItem(FALSE);
}

void CPanelSetDlg::UpdatePWMPageItem()
{
        char szText[32];

        sprintf(szText, "%.4f", m_dBLPWMFBase);
        m_pPanelSetPanel->SetDlgItemText(IDC_EDIT_BL_PWM_F, szText);
        m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_BL_DARK, ROUND(g_pPanelSet->m_dPWMRatioMin));
        m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_BL_LIGHT, ROUND(g_pPanelSet->m_dPWMRatioMax));

        ((CComboBox*)m_pPanelSetPanel->GetDlgItem(IDC_COMBO_BL_ORDER))->SetCurSel(m_nBLOrder);
        ((CButton*)m_pPanelSetPanel->GetDlgItem(IDC_RADIO_PWM_SRC_BASE))->SetCheck(PWM_SOURCE_24576K == m_nPWMSource?TRUE:FALSE);
        ((CButton*)m_pPanelSetPanel->GetDlgItem(IDC_RADIO_PWM_SRC_PCLK))->SetCheck(PWM_SOURCE_PCLK == m_nPWMSource?TRUE:FALSE);
        ((CButton*)m_pPanelSetPanel->GetDlgItem(IDC_CHECK_REF_VSYNC))->SetCheck(m_bPWMRefVSync);
		

		m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_DYN_BL_MAX, g_pPanelSet->m_nDynBacklight_Max);
		m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_DYN_BL_MIN, g_pPanelSet->m_nDynBacklight_Min);
		m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_DYN_BL_NORMAL, g_pPanelSet->m_nDynBacklight_Normal);

		

        m_pPanelSetPanel->GetDlgItem(IDC_COMBO_BL_ORDER)->EnableWindow(!FT_bFineTunePanel);
        if(FT_bFineTunePanel)
        {
            m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_LVDS_TX_CLK_SWING, m_nTXClockSwing);
            m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_LVDS_TX_SWING, m_nTXSwing);
            m_pPanelSetPanel->SetDlgItemInt(IDC_EDIT_BL, FT_nBL);
            ((CScrollBar*)m_pPanelSetPanel->GetDlgItem(IDC_SCROLLBAR_BL))->SetScrollPos(FT_nBL);

            m_pPanelSetPanel->GetDlgItem(IDC_EDIT_BL_DARK)->ShowWindow(SW_HIDE);
            m_pPanelSetPanel->GetDlgItem(IDC_STATIC_MIN_BRIGHT)->ShowWindow(SW_HIDE);
            m_pPanelSetPanel->GetDlgItem(IDC_STATIC_MIN_DUTY)->ShowWindow(SW_HIDE);
            m_pPanelSetPanel->GetDlgItem(IDC_EDIT_BL_LIGHT)->ShowWindow(SW_HIDE);
            m_pPanelSetPanel->GetDlgItem(IDC_STATIC_MAX_BRIGHT)->ShowWindow(SW_HIDE);
            m_pPanelSetPanel->GetDlgItem(IDC_STATIC_MAX_DUTY)->ShowWindow(SW_HIDE);

            m_pPanelSetPanel->GetDlgItem(IDC_SCROLLBAR_BL)->ShowWindow(SW_SHOW);
            m_pPanelSetPanel->GetDlgItem(IDC_EDIT_BL)->ShowWindow(SW_SHOW);
            m_pPanelSetPanel->GetDlgItem(IDC_STATIC_BRIGHTNESS)->ShowWindow(SW_SHOW);
            m_pPanelSetPanel->GetDlgItem(IDC_STATIC_BRIGHTNESS_DUTY)->ShowWindow(SW_SHOW);

            m_pPanelSetPanel->GetDlgItem(IDC_EDIT_LVDS_TX_CLK_SWING)->ShowWindow(SW_SHOW);
            m_pPanelSetPanel->GetDlgItem(IDC_STATIC_LVDS_TX_CLK_SWING)->ShowWindow(SW_SHOW);
            m_pPanelSetPanel->GetDlgItem(IDC_EDIT_LVDS_TX_SWING)->ShowWindow(SW_SHOW);
            m_pPanelSetPanel->GetDlgItem(IDC_STATIC_LVDS_TX_SWING)->ShowWindow(SW_SHOW);
            m_pPanelSetPanel->GetDlgItem(IDC_STATIC_FINE_TUNE_LVDS)->ShowWindow(SW_SHOW);
        }
        else
        {
            m_pPanelSetPanel->GetDlgItem(IDC_EDIT_BL_DARK)->ShowWindow(SW_SHOW);
            m_pPanelSetPanel->GetDlgItem(IDC_STATIC_MIN_BRIGHT)->ShowWindow(SW_SHOW);
            m_pPanelSetPanel->GetDlgItem(IDC_STATIC_MIN_DUTY)->ShowWindow(SW_SHOW);
            m_pPanelSetPanel->GetDlgItem(IDC_EDIT_BL_LIGHT)->ShowWindow(SW_SHOW);
            m_pPanelSetPanel->GetDlgItem(IDC_STATIC_MAX_BRIGHT)->ShowWindow(SW_SHOW);
            m_pPanelSetPanel->GetDlgItem(IDC_STATIC_MAX_DUTY)->ShowWindow(SW_SHOW);

            m_pPanelSetPanel->GetDlgItem(IDC_SCROLLBAR_BL)->ShowWindow(SW_HIDE);
            m_pPanelSetPanel->GetDlgItem(IDC_EDIT_BL)->ShowWindow(SW_HIDE);
            m_pPanelSetPanel->GetDlgItem(IDC_STATIC_BRIGHTNESS)->ShowWindow(SW_HIDE);
            m_pPanelSetPanel->GetDlgItem(IDC_STATIC_BRIGHTNESS_DUTY)->ShowWindow(SW_HIDE);

            m_pPanelSetPanel->GetDlgItem(IDC_EDIT_LVDS_TX_CLK_SWING)->ShowWindow(SW_HIDE);
            m_pPanelSetPanel->GetDlgItem(IDC_STATIC_LVDS_TX_CLK_SWING)->ShowWindow(SW_HIDE);
            m_pPanelSetPanel->GetDlgItem(IDC_EDIT_LVDS_TX_SWING)->ShowWindow(SW_HIDE);
            m_pPanelSetPanel->GetDlgItem(IDC_STATIC_LVDS_TX_SWING)->ShowWindow(SW_HIDE);
            m_pPanelSetPanel->GetDlgItem(IDC_STATIC_FINE_TUNE_LVDS)->ShowWindow(SW_HIDE);
        }
}

BOOL CPanelSetDlg::OnCommand(WPARAM wParam, LPARAM lParam)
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

BOOL CPanelSetDlg::PreTranslateMessage(MSG* pMsg)
{
        if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;
        else
        return CDialog::PreTranslateMessage(pMsg);
}

bool CPanelSetDlg::CheckVTotal()
{
        BOOL b50OK = TRUE;
        BOOL b48OK = TRUE;
        if (m_nVtotal[FR_50HZ] < m_nVtotal[FR_60HZ] && m_bAddFrameLock50)
        {
                b50OK = FALSE;
        }

        if (m_nVtotal[FR_48HZ] < m_nVtotal[FR_60HZ] && m_bAddFrameLock50 && (m_bAddFrameLock48 == SUPPORT_24in_48out))
        {
                b48OK = FALSE;
        }

        if (!b48OK || !b50OK)
        {
                char szText[256];
                sprintf(szText, "%s", "Error!! The V Total of 50/48Hz can't less than 60Hz.\nDo you want continue anyway?");
                if (IDOK != MessageBox(szText, "V Total Check", MB_OKCANCEL|MB_ICONERROR))
                        return FALSE;
                else return TRUE;
        }
        return TRUE;
}

BOOL CPanelSetDlg::Check330PLL()
{
        BOOL b50OK = TRUE;
        BOOL b48OK = TRUE;

        if (((m_nrefdiv[FR_50HZ] != m_nrefdiv[FR_60HZ]) || (m_ntxdiv[FR_50HZ] != m_ntxdiv[FR_60HZ])) && m_bAddFrameLock50) b50OK = FALSE;
        if (((m_nrefdiv[FR_48HZ] != m_nrefdiv[FR_48HZ]) || (m_ntxdiv[FR_48HZ] != m_ntxdiv[FR_60HZ])) && (m_bAddFrameLock48 == SUPPORT_24in_48out)) b48OK = FALSE;

        if (!b48OK || !b50OK)
        {
                MessageBox("Error!! 50Hz/48Hz's refdiv and div must equel 60Hz.\nPlease check you setting!!", "PLL setting", MB_OK|MB_ICONERROR);
                return FALSE;
        }
        return TRUE;
}

BOOL CPanelSetDlg::CheckHFrontPorch()
{
        int nHFrontPorch,i;
        char szText[256];
        BOOL b60OK = TRUE;
        BOOL b50OK = TRUE;
        BOOL b48OK = TRUE;

        for (i = FR_48HZ; i <= FR_60HZ; i++)
        {
            nHFrontPorch = m_nHtotal[i]-m_nPHDend[i];
            if (nHFrontPorch < 10)
            {
                    if ((i == FR_48HZ) && (m_bAddFrameLock48 == SUPPORT_24in_48out))
                        b48OK = FALSE;
                    else if (i == FR_50HZ)
                        b50OK = FALSE;
                    else if (i == FR_60HZ)
                        b60OK = FALSE;
            }
        }

        if (!b48OK || !b50OK || !b60OK)
        {
                 sprintf(szText, "!!Warning!!\r\n%s %s %s H-front-porch (Total - Display End) must be large than 10!!\r\nDo you still want to continue anyway?", b48OK?"":"48Hz", b50OK?"":"50Hz", b60OK?"":"60Hz");
                 if (IDYES !=AfxMessageBox(szText, MB_YESNO|MB_ICONWARNING))
                        return FALSE;
        }
        return TRUE;
}

void CPanelSetDlg::SavePanelSet(LPCTSTR szFile)
{
        CString strText;
        int i;
        FILE *fpPanelSet;
        BOOL bFindMMIOSection = FALSE;
        fpPanelSet = fopen(szFile, "w");

        if (fpPanelSet != NULL)
        {
                if(m_szFileName == PANEL_SETTING_FILE)
                {
                        for (i = 0; i < PANEL_MAX_END; i++)
                        {
                                fprintf(fpPanelSet, "%s\t", (LPCTSTR)"#define");
                                fprintf(fpPanelSet, "%s\t", (LPCTSTR)m_PanelSet[i].szItem);
                                fprintf(fpPanelSet, "%s\n", (LPCTSTR)m_PanelSet[i].szValue);

                                if(i == PANEL_TYPE)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"/*******************************************************************************");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"* Power Sequence");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"********************************************************************************/");
                                }
                                else if(i == PANEL_LVDS_POWER_DOWN_TO_PANEL_POWER_OFF_T5)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"/*******************************************************************************");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"* Panel Spec(DEC)");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"********************************************************************************/");
                                }
                                else if(i == PANEL_PCLK_MIN)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                }
                                else if(i == PANEL_HEIGHT)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                }
                                else if(i == PANEL_MIN_HTOTAL)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                }
                                else if(i == PANEL_MIN_VTOTAL)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"//0: NoInvert, 1: Invert");
                                }
                                else if(i == PANEL_INVERT)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"//0: NoSwap, 1: Swap");
                                }
                                else if(i == PANEL_LVDS_SWAP)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"//1: Single, 2: Dual ");
                                }
                                else if(i == PANEL_CHANNEL_NUM)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"//6: 6 bit, 8: 8 bit, 10: 10 bit, 12: 12 bit ");
                                }
                                else if(i == PANEL_COLOR_DEPTH)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"//0: JEDIA, 1: VESA(LSB), 2: VESA(MSB)");
                                }
                                else if(i == PANEL_LVDS_TYPE)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"//0: LVDS, 1: DP");
                                }
                                else if(i == PANEL_INTERFACE)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"//0: H/VSyncEn(default), 1:H/VSyncDis");
                                }
                                else if(i == PANEL_HVSYNC_EN)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"//0: High Active, 1: Low Active");
                                }
                                else if(i == PANEL_HSYNC_POLARITY)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"//0: High Active, 1: Low Active");
                                }
                                else if(i == PANEL_VSYNC_POLARITY)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"/*******************************************************************************");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"* Panel Setting");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"********************************************************************************/");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"//60Hz");
                                }
                                else if(i == PANEL_PLL_FDDIV_60HZ)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                }
                                else if(i == PANEL_HVALID_END_60HZ)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                }
                                else if(i == PANEL_VVALID_END_60HZ)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                }
                                else if(i == PANEL_MAX_VTOTAL_60HZ)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"//50Hz");
                                }
                                else if(i == PANEL_PLL_FDDIV_50HZ)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                }
                                else if(i == PANEL_HVALID_END_50HZ)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                }
                                else if(i == PANEL_VVALID_END_50HZ)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                }
                                else if(i == PANEL_MAX_VTOTAL_50HZ)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"//48Hz");
                                }
                                else if(i == PANEL_PLL_FDDIV_48HZ)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                }
                                else if(i == PANEL_HVALID_END_48HZ)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                }
                                else if(i == PANEL_VVALID_END_48HZ)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                }
                                else if(i == PANEL_MAX_VTOTAL_48HZ)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"/*******************************************************************************");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"* Panel Backlight Mapping");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"********************************************************************************/");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"//Hz");
                                }
                                else if(i == PANEL_PWM_FREQ)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"//0 : NoInvert, 1 : Invert");
                                }
                                else if(i == PANEL_BL_INVERT)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"//0 : NoRef VSync, 1 : RefVSync");
                                }
                                else if(i == PANEL_PWM_REF_VSYNC)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"//0 : PixelClock, 1 : 24576KHz(default)");
                                }
                                else if(i == PANEL_PWM_SRC || i == PANEL_PWM_DUTY_MAX)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                }

                        }
                }
                else if(m_szFileName == LOGO_SETTING_FILE)
                {
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"/*******************************************************************************");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"* Background Color of LOGO");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"********************************************************************************/");
                        for (i = 0; i < LOGO_MAX_END; i++)
                        {
                                fprintf(fpPanelSet, "%s\t", (LPCTSTR)"#define");
                                fprintf(fpPanelSet, "%s\t", (LPCTSTR)m_LogoSet[i].szItem);
                                fprintf(fpPanelSet, "%s\n", (LPCTSTR)m_LogoSet[i].szValue);
                        }
                }
                else if(m_szFileName == LVDS_SETTING_FILE)
                {
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"#ifndef _PANEL_H_");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"#define _PANEL_H_");
#ifdef LVDS_BACKLIGHT_READ
                        fprintf(fpPanelSet, "%s\t", (LPCTSTR)"#include");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)m_LvdsSet[LVDS_INCLUDE_PATH].szValue);
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"/* BACKLIGHT */");
                        for (i = 0; i < bBacklightNum; i++)
                        {
                                fprintf(fpPanelSet, "%s\n", (LPCTSTR)m_szBackLightMMIO[i]);
                                if(i == (bBacklightNum-1))
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"/* LVDS MAPPING*/");
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"//0: Noswap, 1: Swap");
                                }
                        }
#else
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"#include \"./././././project.h\"");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"/* BACKLIGHT */");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"#ifdef CONFIG_PANEL_BACKLIGHT_DIM_REF");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"#define PANEL_BACKLIGHT_MMIO    be0f011c");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"#define PANEL_BACKLIGHT_VALUE   80000000");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"#define PANEL_BACKLIGHT_MASK    80000000");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"#define PANEL_BACKLIGHT_DELAY   00000000");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"#else");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"#define PANEL_BACKLIGHT_MMIO    22222222");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"#define PANEL_BACKLIGHT_VALUE   00000000");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"#define PANEL_BACKLIGHT_MASK    40000000");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"#define PANEL_BACKLIGHT_DELAY   00000000");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"#endif");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"/* LVDS MAPPING*/");
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"//0: Noswap, 1: Swap");
#endif


                        for (i = BOARD_LVDS_SWAP; i < LVDS_INCLUDE_PATH; i++)
                        {
                                fprintf(fpPanelSet, "%s\t", (LPCTSTR)"#define");
                                fprintf(fpPanelSet, "%s\t", (LPCTSTR)m_LvdsSet[i].szItem);
                                fprintf(fpPanelSet, "%s\n", (LPCTSTR)m_LvdsSet[i].szValue);
                                if(i == BOARD_LVDS_SWAP)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"// 1: lvds_clk,  2: lvds_ch0,  3: lvds_ch1,  4: lvds_ch2,  5:  lvds_ch3,  6:  lvds_ch4");
                                }
                                else if(i == LVDS_EVEN_6)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                }
                                else if(i == LVDS_ODD_6)
                                {
                                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"");
                                }
                        }
                        fprintf(fpPanelSet, "%s\n", (LPCTSTR)"#endif");
                }
           /*     else
                {
                        MessageBox("File name is invalid!!!","Saving Files..", MB_OK|MB_ICONERROR);
                }*/
                fclose(fpPanelSet);
        }
}

void CPanelSetDlg::SyncNtscPalH()
{
        for (int i = FR_48HZ; i < FR_120HZ; i++)
        {
                m_nHtotal[i] = m_nHtotal[m_nFrmRateMode];
                m_nHblank[i] = m_nHblank[m_nFrmRateMode];
                m_nPHSstart[i] = m_nPHSstart[m_nFrmRateMode];
                m_nPHSend[i] = m_nPHSend[m_nFrmRateMode];
                m_nPHDstart[i] = m_nPHDstart[m_nFrmRateMode];
                m_nPHDend[i] = m_nPHDend[m_nFrmRateMode];
        }
}

void CPanelSetDlg::SyncNtscPalV()
{
        for (int i = FR_48HZ; i < FR_120HZ; i++)
        {
                m_nVtotal[i] = m_nVtotal[m_nFrmRateMode];
                m_nVblank[i] = m_nVblank[m_nFrmRateMode];
                m_nPVSstart[i] = m_nPVSstart[m_nFrmRateMode];
                m_nPVSend[i] = m_nPVSend[m_nFrmRateMode];
                m_nPVDstart[i] = m_nPVDstart[m_nFrmRateMode];
                m_nPVDend[i] = m_nPVDend[m_nFrmRateMode];
        }
}

void CPanelSetDlg::CalcLogoSize()
{
        if (m_nLogoH > MAX_LOGO_SIZE_H) m_nLogoH = MAX_LOGO_SIZE_H;
        else if (m_nLogoH < 1) m_nLogoH = 1;

        if (m_nLogoV > MAX_LOGO_SIZE_V) m_nLogoV = MAX_LOGO_SIZE_V;
        else if (m_nLogoV < 1) m_nLogoV = 1;

        if (m_nLogoSlrH > m_nHactive) m_nLogoSlrH = m_nHactive;
        else if (m_nLogoSlrH < 1) m_nLogoSlrH = 1;

        if (m_bKeepRatio) m_nLogoSlrV = ROUND((double)m_nLogoSlrH*m_nLogoV/m_nLogoH);

        if (m_nLogoSlrV > m_nVactive) m_nLogoSlrV = m_nVactive;
        else if (m_nLogoSlrV < 1) m_nLogoSlrV = 1;
}

void CPanelSetDlg::CalcAndUpdateLogoItem()
{
        //CalcLogoSize();

        if (m_nLogoSlrH > 1)
        {
                //int nLogoSlrH = (m_nLogoSlrH>>1)<<1;
                m_nLogoSlrHFactor = (m_nLogoH-1)*2048/(m_nLogoSlrH-1);
        }
        else m_nLogoSlrHFactor = 0xffff;

        if (m_nLogoSlrV > 1) m_nLogoSlrVFactor = (m_nLogoV-1)*2048/(m_nLogoSlrV-1);
        else m_nLogoSlrVFactor = 0xffff;

        ((CScrollBar*)m_pPanelSetLogo->GetDlgItem(IDC_SCROLLBAR_LOGO_DPY_H))->SetScrollRange(m_nPHDstart[FR_60HZ], m_nPHDend[FR_60HZ]-ROUND((double)(m_nLogoSlrConfig?m_nLogoSlrH:m_nLogoH)/2), TRUE);
        ((CScrollBar*)m_pPanelSetLogo->GetDlgItem(IDC_SCROLLBAR_LOGO_DPY_V))->SetScrollRange(m_nPVDstart[FR_60HZ], m_nPVDend[FR_60HZ]-(m_nLogoSlrConfig?m_nLogoSlrV:m_nLogoV), TRUE); // Fix logo
        ((CScrollBar*)m_pPanelSetLogo->GetDlgItem(IDC_SCROLLBAR_LOGO_DPY_H))->SetScrollPos(m_nLogoDpyH);
        ((CScrollBar*)m_pPanelSetLogo->GetDlgItem(IDC_SCROLLBAR_LOGO_DPY_V))->SetScrollPos(m_nLogoDpyV);

        SetLogoCenter(m_bLogoCenter);
        m_pPanelSetLogo->DrawLogo();
}

void CPanelSetDlg::CalcAutoSyncPosition(int nFrmRateMode, int nSyncType/*=AUTO_CALC_SYNC_ALL*/)
{
		m_nVblank[nFrmRateMode] = m_nVtotal[nFrmRateMode]-m_nVactive;

		m_nPVSend[nFrmRateMode] = (m_nVblank[nFrmRateMode]>0)?(m_nVblank[nFrmRateMode]*2)/5 : 2;

		m_nPVDstart[nFrmRateMode] = (m_nVblank[nFrmRateMode]*4)/5;
		m_nPVDend[nFrmRateMode] = m_nPVDstart[nFrmRateMode]+m_nVactive;

		m_nHblank[nFrmRateMode] = m_nSingleDual*m_nHtotal[nFrmRateMode]-m_nHactive;
		m_nPHSend[nFrmRateMode] = (m_nHblank[nFrmRateMode]>0)?((m_nHblank[nFrmRateMode]*2)/5/m_nSingleDual):2;
		m_nPHDstart[nFrmRateMode] = (m_nHblank[nFrmRateMode]*4)/5/m_nSingleDual;
		m_nPHDend[nFrmRateMode] = m_nPHDstart[nFrmRateMode]+m_nHactive;
}

int CPanelSetDlg::Panel_GetMinSafeFVCO()
{
	//if(Panel_UseChipRule()>=CHIP_ID_8503)
		return MIN_SAFE_FVCO_K8;

}

int CPanelSetDlg::Panel_GetMaxSafeFVCO()
{
	//if(Panel_UseChipRule()>=CHIP_ID_8503)
		return MIN_SAFE_FVCO_K8;
}


UINT CPanelSetDlg::Panel_UseChipRule()
{
// 	if(Connect)
// 		return g_nChipID;
// 	else
		return FALSE;
}

void CPanelSetDlg::CalcClockValue(int PanelSetHzIdx)
{
	int reg_c022 = 0xf;
	{
		m_dfvco[PanelSetHzIdx] = REFCLK*(double)(m_nndiv[PanelSetHzIdx]+1)/(m_nrefdiv[PanelSetHzIdx]+1)/1000;
		m_dCurPClk[PanelSetHzIdx] = m_dfvco[PanelSetHzIdx]/(m_nfddiv[PanelSetHzIdx]+1);
		m_dCurFv[PanelSetHzIdx] = m_dCurPClk[PanelSetHzIdx]*1000000/(m_nHtotal[PanelSetHzIdx]*m_nVtotal[PanelSetHzIdx]*2/m_nSingleDual);
		m_dCurFvMin[PanelSetHzIdx] = m_dCurPClk[PanelSetHzIdx]*1000000/(m_nHtotal[PanelSetHzIdx]*(m_nVtotal[PanelSetHzIdx]*2/m_nSingleDual+(reg_c022*2)));
	}
}

void CPanelSetDlg::Calc()
{
        int i;
		int VtotalMax;
        //BOOL bShow100Hz = m_pPanelSetPanel->m_chkShow100Hz.GetCheck()&&m_pPanelSetPanel->m_chkShow100Hz.IsWindowEnabled()&&m_pPanelSetPanel->m_chkShow100Hz.IsWindowVisible();

        for (i = FR_48HZ; i < FR_120HZ; i++)
        {
                m_nPHend[i] =  m_nHtotal[i];
                m_nHblank[i] = m_nSingleDual*m_nHtotal[i]-m_nHactive;
                m_nPHDend[i] =(m_nPHDstart[i]+(m_nHactive/m_nSingleDual));


                m_nPVend[i] = m_nVtotal[i];
                m_nPVendMax[i] = m_nVtotalMax[i]-1;
                m_nVblank[i] = m_nVtotal[i]-m_nVactive;
                m_nPVDend[i] = m_nPVDstart[i]+m_nVactive;

				CalcClockValue(i);
                //m_dCurPClk[i] = m_dfvco[i]/((m_ntxdiv[i]+1)*7);

                if (!m_bLimitVtotal[i])
                {
					VtotalMax=m_nVtotal[i]+100;
					if(m_nVPeriodMax>VtotalMax)
						m_nVtotalMax[i] = VtotalMax;//(m_nVtotalMax[i]-m_nVtotal[i])/2*2;
					else
						m_nVtotalMax[i] = m_nVPeriodMax;
                }
				
                // Check 2x frame lock
                unsigned long ulInFrameRate = (unsigned long)(m_dFv[i]/2);
               // double m_nVtotalMaxReal = m_nVtotal[i]+ulInFrameRate;//(m_nVtotalMax[i]-m_nVtotal[i])/2*2;
                //m_dCurFvMin[i] = m_dCurPClk[i]*1000000/(m_nHtotal[i]*m_nVtotalMaxReal);
                //unsigned long lvdsclk = (REFCLK*(m_nndiv[i]+1))/((m_nrefdiv[i]+1)*((m_ntxdiv[i]+1)*7));
                unsigned long lvdsclk = (REFCLK*(m_nndiv[i]+1))/((m_nrefdiv[i]+1)*(m_nfddiv[i]+1));
                unsigned long ulOutputFrameRate=(10*(lvdsclk*1000))/(m_nHtotal[i]*m_nVtotal[i]);
                unsigned long ucFrameLockRate=(BYTE) ((((ulOutputFrameRate*100/ulInFrameRate-2000)*m_nVtotal[i]*3)+4000)/(2*4000));

                m_dCurFv2xMax[i] = m_dCurPClk[i]*1000000/(m_nHtotal[i]*(ucFrameLockRate+m_nVtotal[i])*2);
                m_dCurFv2xMin[i] = m_dCurPClk[i]*1000000/(m_nHtotal[i]*(2*ucFrameLockRate+m_nVtotal[i])*2);

                ulInFrameRate = 24;
                switch(i)
                {
                        case 0:
                                m_dCurFv24Max[i] = m_dCurFv2xMax[i];
                                m_dCurFv24Min[i] = m_dCurFv2xMin[i];
                                break;
                        case 1:
                                ucFrameLockRate=(BYTE) (((ulOutputFrameRate*100/ulInFrameRate-2000)*m_nVtotal[i]/4000)+((ulOutputFrameRate*100/ulInFrameRate-2000)*m_nVtotal[i]/2000))/2;
                                m_dCurFv24Max[i] = m_dCurPClk[i]*1000000/(m_nHtotal[i]*(ucFrameLockRate+m_nVtotal[i])*2);
                                m_dCurFv24Min[i] = m_dCurPClk[i]*1000000/(m_nHtotal[i]*(2*ucFrameLockRate+m_nVtotal[i])*2);
                                break;
                        case 2:
                                ucFrameLockRate=(BYTE) ((((ulOutputFrameRate*100/ulInFrameRate-2500)*m_nVtotal[i]*9)+20000)/(2*20000));
                                m_dCurFv24Max[i] = m_dCurPClk[i]*1000000/(m_nHtotal[i]*(8*ucFrameLockRate+5*m_nVtotal[i]))*2;
                                m_dCurFv24Min[i] = m_dCurPClk[i]*1000000/(m_nHtotal[i]*(2*ucFrameLockRate+m_nVtotal[i])*5)*2;
                                break;
                }
                //m_dFsr[i] = REFCLK;
                //m_nFmain[i] = m_nndiv[i]+1;

                //m_nSDMMAX[i] = ROUND(32768*((double)m_nf_div[i]/2000000)*m_nFmain[i]);
                //m_nSDMINC[i] = ROUND(4*m_nSDMMAX[i]*FTRI/m_dFsr[i]);
        }

        // MEMC
/*        {
                m_nPHend[FR_120HZ] = m_nHtotal[FR_120HZ]/2-1;
                m_nHVerify[FR_120HZ] = m_nHtotal[FR_120HZ]-(m_nPHDend[FR_120HZ]+m_nHblank[FR_120HZ]*fabs(1-(double)abs(m_nPHSend[FR_120HZ]-m_nPHSstart[FR_120HZ])*2/m_nHblank[FR_120HZ]-(double)abs(m_nPHDstart[FR_120HZ]-m_nPHSend[FR_120HZ])*2/m_nHblank[FR_120HZ])/2-m_nPHSstart[FR_120HZ])*2+((m_nPHDend[FR_120HZ]>m_nPHend[FR_120HZ])?10000:0);

                m_nPVend[FR_120HZ] = m_nVtotal[FR_120HZ]-1;
                m_nPVendMax[FR_120HZ] = m_nVtotalMax[FR_120HZ]-1;
                m_nVVerify[FR_120HZ] = m_nVtotal[FR_120HZ]-(m_nPVDend[FR_120HZ]+m_nVblank[FR_120HZ]*fabs(1-(double)abs(m_nPVSend[FR_120HZ]-m_nPVSstart[FR_120HZ])/m_nVblank[FR_120HZ]-(double)abs(m_nPVDstart[FR_120HZ]-m_nPVSend[FR_120HZ])/m_nVblank[FR_120HZ])-m_nPVSstart[FR_120HZ])+((m_nPVDend[FR_120HZ]>m_nPVend[FR_120HZ])?10000:0);

                m_dfvco[FR_120HZ] = (m_bUseCustomBaseClk?m_dCustomPClk:(bShow100Hz?m_dCurPClk[FR_50HZ]:m_dCurPClk[FR_60HZ]))*(double)(m_nndiv[FR_120HZ]+1)/(m_nrefdiv[FR_120HZ]+1);
                m_dCurPClk[FR_120HZ] = m_dfvco[FR_120HZ]/((m_ntxdiv[FR_120HZ]+1)*7);
                m_dCurFv[FR_120HZ] = m_dCurPClk[FR_120HZ]*1000000*m_nSingleDual*2/(m_nHtotal[FR_120HZ]*m_nVtotal[FR_120HZ]);
                m_dCurFvMin[FR_120HZ] = 1/(1/(m_bAddFrameLock50?m_dCurFvMin[FR_50HZ]:m_dCurFvMin[FR_60HZ])-1/(m_bAddFrameLock50?m_dCurFv[FR_50HZ]:m_dCurFv[FR_60HZ])/2)*0.993;
                if (!m_bLimitVtotal[FR_120HZ])
                {
                        m_nVtotalMax[FR_120HZ] = (int)(m_dCurPClk[FR_120HZ]*1000000*m_nSingleDual*2/m_dCurFvMin[FR_120HZ]/m_nHtotal[FR_120HZ]);
                        m_nVtotalMax[FR_120HZ] = m_nVtotal[FR_120HZ]+(m_nVtotalMax[FR_120HZ]-m_nVtotal[FR_120HZ])/2*2;
                }
                double m_nVtotalMaxReal = m_nVtotal[FR_120HZ]+(m_nVtotalMax[FR_120HZ]-m_nVtotal[FR_120HZ])/2*2;
                m_dCurFvMin[FR_120HZ] = m_dCurPClk[FR_120HZ]*1000000*m_nSingleDual*2/(m_nHtotal[FR_120HZ]*m_nVtotalMaxReal);

                // Check 2x frame lock
                m_dCurFv2xMax[FR_120HZ] = m_dCurFv2xMax[FR_60HZ];
                m_dCurFv2xMin[FR_120HZ] = m_dCurFv2xMin[FR_60HZ];
                m_dCurFv24Max[FR_120HZ] = m_dCurFv24Max[FR_60HZ];
                m_dCurFv24Min[FR_120HZ] = m_dCurFv24Min[FR_60HZ];
                m_bPClkCheck[FR_120HZ] = m_bPClkCheck[FR_60HZ];
                m_nFv2xMaxCheck[FR_120HZ] = m_nFv2xMaxCheck[FR_60HZ];
                m_nFv2xMinCheck[FR_120HZ] = m_nFv2xMinCheck[FR_60HZ];
                m_nFv24MaxCheck[FR_120HZ] = m_nFv24MaxCheck[FR_60HZ];
                m_nFv24MinCheck[FR_120HZ] = m_nFv24MinCheck[FR_60HZ];

                m_dFsr[FR_120HZ] = (m_bUseCustomBaseClk?m_dCustomPClk:m_dCurPClk[FR_60HZ])/(double)(m_nrefdiv[FR_120HZ]+1);
                m_nFmain[FR_120HZ] = 2*m_nndiv[FR_120HZ]+1;
                m_nSDMMAX[FR_120HZ] = ROUND(32768*((double)m_nf_div[FR_120HZ]/2000000)*m_nFmain[FR_120HZ]);
                m_nSDMINC[FR_120HZ] = ROUND(4*m_nSDMMAX[FR_120HZ]*FTRI/m_dFsr[FR_120HZ]);
        }*/

        CalcVerifyAndChecker();
}

void CPanelSetDlg::CalcVerifyAndChecker()
{
        int i;
        for (i = FR_48HZ; i < FR_120HZ; i++)
        {
				m_nHVerify[i] = (m_nHtotal[i]>m_nPHDend[i])?0:(m_nHtotal[i]-m_nPHDend[i]);//m_nSingleDual*m_nHtotal[i]-((m_nPHDend[i]*m_nSingleDual/2)+m_nHblank[i]*fabs(1-(double)abs((m_nPHSend[i]*m_nSingleDual/2)-m_nPHSstart[i])*2/m_nHblank[i]-(double)abs((m_nPHDstart[i]*m_nSingleDual/2)-(m_nPHSend[i]*m_nSingleDual/2))*2/m_nHblank[i])/2-m_nPHSstart[i])*2+(((m_nPHDend[i]*m_nSingleDual/2)>m_nPHend[i])?10000:0);
                m_nVVerify[i] = (m_nVtotal[i]>m_nPVDend[i])?0:(m_nVtotal[i]-m_nPVDend[i]);//m_nVtotal[i]-(m_nPVDend[i]+m_nVblank[i]*fabs(1-(double)abs(m_nPVSend[i]-m_nPVSstart[i])/m_nVblank[i]-(double)abs(m_nPVDstart[i]-m_nPVSend[i])/m_nVblank[i])-m_nPVSstart[i])+((m_nPVDend[i]>m_nPVend[i])?10000:0);

                m_bPClkCheck[i] = (m_dCurPClk[i]>=m_dChipPClk)?0:1;//m_dCurPClk[i] >= m_dPClkMin && m_dCurPClk[i] <= m_dPClkMax;

                if (m_dCurFv[i] >= (m_dFv[i]+0.2) && m_dCurFv[i] <= m_dFv[i]+3) m_nFvCheck[i] = LV_GOOD;
                //else if (m_dCurFv[i] >= (m_dFv[i]+0.1)) m_nFvCheck[i] = LV_MARGIN;
                else m_nFvCheck[i] = LV_DANGEROUS;

                if (m_dCurFvMin[i] <= (m_dFv[i]-0.2) && m_dCurFvMin[i] >= m_dFv[i]-3) m_nFvMinCheck[i] = LV_GOOD;
                //else if (m_dCurFvMin[i] <= (m_dFv[i]-0.1)) m_nFvMinCheck[i] = LV_MARGIN;
                else m_nFvMinCheck[i] = LV_DANGEROUS;

                if (m_dCurFv2xMax[i] >= (m_dFv[i]+0.1)/2) m_nFv2xMaxCheck[i] = LV_GOOD;
                else if (m_dCurFv2xMax[i] >= (m_dFv[i]+0.07)/2) m_nFv2xMaxCheck[i] = LV_MARGIN;
                else m_nFv2xMaxCheck[i] = LV_DANGEROUS;

                if (m_dCurFv2xMin[i] <= (m_dFv[i]-0.1)/2) m_nFv2xMinCheck[i] = LV_GOOD;
                else if (m_dCurFv2xMin[i] <= (m_dFv[i]-0.07)/2) m_nFv2xMinCheck[i] = LV_MARGIN;
                else m_nFv2xMinCheck[i] = LV_DANGEROUS;

                if (m_dCurFv24Max[i] >= 24.015) m_nFv24MaxCheck[i] = LV_GOOD;
                else if (m_dCurFv24Max[i] >= 24.002) m_nFv24MaxCheck[i] = LV_MARGIN;
                else m_nFv24MaxCheck[i] = LV_DANGEROUS;

                if (m_dCurFv24Min[i] <= 23.990) m_nFv24MinCheck[i] = LV_GOOD;
                else if (m_dCurFv24Min[i] <= 23.998) m_nFv24MinCheck[i] = LV_MARGIN;
                else m_nFv24MinCheck[i] = LV_DANGEROUS;

                m_bVTotalMaxCheck[i] = !(m_nVtotalMax[i] < m_nVPeriodMin || m_nVtotalMax[i] > m_nVPeriodMax);

                //	if (m_nSDMMAX[i] >= 0 && m_nSDMMAX[i] < 131072 && m_nSDMINC[i] < 2048 && m_nSDMINC[i] >= 0)
                //		m_bSSCCheck[i] = TRUE;
                //	else
                //		m_bSSCCheck[i] = FALSE;
        }

        // MEMC
/*        {
                if (m_dCurFv[FR_120HZ] >= 1/(1/m_dCurFv[FR_60HZ]-1/m_dCurFvMin[FR_60HZ]/2)*1.02) m_nFvCheck[FR_120HZ] = LV_GOOD;
                else if (m_dCurFv[FR_120HZ] >= 1/(1/m_dCurFv[FR_60HZ]-1/59.7/2)*1.02) m_nFvCheck[FR_120HZ] = LV_MARGIN;
                else m_nFvCheck[FR_120HZ] = LV_DANGEROUS;
                double dFvMin = 1/(1/(m_bAddFrameLock50?m_dCurFvMin[FR_50HZ]:m_dCurFvMin[FR_60HZ])-1/(m_bAddFrameLock50?m_dCurFv[FR_50HZ]:m_dCurFv[FR_60HZ])/2);
                if (m_dCurFvMin[FR_120HZ] <= dFvMin*0.995) m_nFvMinCheck[FR_120HZ] = LV_GOOD;
                else if (m_dCurFvMin[FR_120HZ] <= dFvMin) m_nFvMinCheck[FR_120HZ] = LV_MARGIN;
                else m_nFvMinCheck[FR_120HZ] = LV_DANGEROUS;

                m_bVTotalMaxCheck[FR_120HZ] = !(m_nVtotalMax[FR_120HZ] < m_nVPeriodMin || m_nVtotalMax[FR_120HZ] > m_nVPeriodMax);

                if (m_nSDMMAX[FR_120HZ] >= 0 && m_nSDMMAX[FR_120HZ] < 131072 && m_nSDMINC[FR_120HZ] < 2048 && m_nSDMINC[FR_120HZ] >= 0)
                        m_bSSCCheck[FR_120HZ] = TRUE;
                else
                        m_bSSCCheck[FR_120HZ] = FALSE;
        }*/
}

void CPanelSetDlg::FixFrameLock()
{
        double dTargetFv, dfvco, dPClk, dCurFv;
        int nrefdiv, nndiv, ndiv;
        double dCheck = 0;
        double dFvcoMin = MIN_SAFE_FVCO, dFvcoMax = MAX_SAFE_FVCO;

        for (int i = FR_48HZ; i < FR_120HZ; i++)
        {
                dCheck = 0;
                if (i == m_nFrmRateMode) continue;

                dTargetFv = m_dFv[i]+1;

                //for (nrefdiv = 0; nrefdiv < 32; nrefdiv++)
                //{
                nrefdiv = m_nrefdiv[m_nFrmRateMode];
                for (nndiv = 0; nndiv < 512; nndiv++)
                {
                        for (ndiv = 0; ndiv < 16; ndiv++)
                        {
                                //if (ndiv < 1 || ndiv > 2) continue;
                                if (ndiv < 1) continue;
                                dFvcoMin = Panel_GetMinSafeFVCO();
                                dFvcoMax = Panel_GetMaxSafeFVCO();

                                dfvco = REFCLK*(double)(nndiv+1)/(nrefdiv+1)/1000;
                                if (dfvco >= dFvcoMin && dfvco <= dFvcoMax)
                                {
                                        dPClk = dfvco/((ndiv+1)*7);
                                        dCurFv = dPClk*1000000/(m_nHtotal[i]*m_nVtotal[i]);
                                        if (dCurFv >= m_dFv[i]*0.99 && dCurFv <= m_dFv[i]*1.03)
                                        {
                                                double dValue = ((dCurFv-m_dFv[i])*100+(dfvco-dFvcoMin))/pow((double)(nrefdiv+3), 0.5);
                                                if (dCheck < dValue && dCurFv <= dTargetFv && nrefdiv < 4)
                                                {
                                                        dCheck = dValue;
                                                        m_nrefdiv[i] = nrefdiv;
                                                        m_nndiv[i] = nndiv;
                                                        m_ntxdiv[i] = ndiv;
                                                        m_nfddiv[i] = (((m_ntxdiv[i] +1)*7)-1);
                                                }
                                        }
                                }
                        }
                }
                //}
        }
}

void CPanelSetDlg::UpdateItemUI()
{
        UpdateSpecItem();
        UpdateHVSyncItem();
        UpdateMainPageOtherItem();
        UpdateClockPageItem();
        UpdatePWMPageItem();
        CalcAndUpdateLogoItem();
        SetPanelSetValue();
}

void CPanelSetDlg::InitPanelSetItem()
{
        //=======panel_setting.h=======
        m_PanelSet[PANEL_TYPE].szItem = "PANEL_TYPE";
        m_PanelSet[PANEL_POWERENABLE_TO_LVDS_POWERON_T2].szItem = "PANEL_POWERENABLE_TO_LVDS_POWERON_T2";
        m_PanelSet[PANEL_LVDS_DATAEN_TO_BLEN_T3].szItem = "PANEL_LVDS_DATAEN_TO_BLEN_T3";
        m_PanelSet[PANEL_BLOFF_TO_LVDS_POWER_DOWN_T4].szItem = "PANEL_BLOFF_TO_LVDS_POWER_DOWN_T4";
        m_PanelSet[PANEL_LVDS_POWER_DOWN_TO_PANEL_POWER_OFF_T5].szItem = "PANEL_LVDS_POWER_DOWN_TO_PANEL_POWER_OFF_T5";
        m_PanelSet[PANEL_PCLK].szItem = "PANEL_PCLK";
        m_PanelSet[PANEL_PCLK_PAL].szItem = "PANEL_PCLK_PAL";
        m_PanelSet[PANEL_PCLK_MAX].szItem = "PANEL_PCLK_MAX";
        m_PanelSet[PANEL_PCLK_MIN].szItem = "PANEL_PCLK_MIN";
        m_PanelSet[PANEL_WIDTH].szItem = "PANEL_WIDTH";
        m_PanelSet[PANEL_HEIGHT].szItem = "PANEL_HEIGHT";
        m_PanelSet[PANEL_MAX_HTOTAL].szItem = "PANEL_MAX_HTOTAL";
        m_PanelSet[PANEL_TYP_HTOTAL].szItem = "PANEL_TYP_HTOTAL";
        m_PanelSet[PANEL_TYP_HTOTAL_PAL].szItem = "PANEL_TYP_HTOTAL_PAL";
        m_PanelSet[PANEL_MIN_HTOTAL].szItem = "PANEL_MIN_HTOTAL";
        m_PanelSet[PANEL_MAX_VTOTAL].szItem = "PANEL_MAX_VTOTAL";
        m_PanelSet[PANEL_TYP_VTOTAL].szItem = "PANEL_TYP_VTOTAL";
        m_PanelSet[PANEL_TYP_VTOTAL_PAL].szItem = "PANEL_TYP_VTOTAL_PAL";
        m_PanelSet[PANEL_MIN_VTOTAL].szItem = "PANEL_MIN_VTOTAL";
        m_PanelSet[PANEL_INVERT].szItem = "PANEL_INVERT";
        m_PanelSet[PANEL_LVDS_SWAP].szItem = "PANEL_LVDS_SWAP";
        m_PanelSet[PANEL_CHANNEL_NUM].szItem = "PANEL_CHANNEL_NUM";
        m_PanelSet[PANEL_COLOR_DEPTH].szItem = "PANEL_COLOR_DEPTH";
        m_PanelSet[PANEL_LVDS_TYPE].szItem = "PANEL_LVDS_TYPE";
        m_PanelSet[PANEL_INTERFACE].szItem = "PANEL_INTERFACE";
        m_PanelSet[PANEL_HVSYNC_EN].szItem = "PANEL_HVSYNC_EN";
        m_PanelSet[PANEL_HSYNC_POLARITY].szItem = "PANEL_HSYNC_POLARITY";
        m_PanelSet[PANEL_VSYNC_POLARITY].szItem = "PANEL_VSYNC_POLARITY";
        m_PanelSet[PANEL_PLL_REFDIV_60HZ].szItem = "PANEL_PLL_REFDIV_60HZ";
        m_PanelSet[PANEL_PLL_NDIV_60HZ].szItem = "PANEL_PLL_NDIV_60HZ";
        m_PanelSet[PANEL_PLL_TXDIV_60HZ].szItem = "PANEL_PLL_TXDIV_60HZ";
        m_PanelSet[PANEL_PLL_FDDIV_60HZ].szItem = "PANEL_PLL_FDDIV_60HZ";
        m_PanelSet[PANEL_HSYNC_START_60HZ].szItem = "PANEL_HSYNC_START_60HZ";
        m_PanelSet[PANEL_HSYNC_END_60HZ].szItem = "PANEL_HSYNC_END_60HZ";
        m_PanelSet[PANEL_HVALID_START_60HZ].szItem = "PANEL_HVALID_START_60HZ";
        m_PanelSet[PANEL_HVALID_END_60HZ].szItem = "PANEL_HVALID_END_60HZ";
        m_PanelSet[PANEL_VSYNC_START_60HZ].szItem = "PANEL_VSYNC_START_60HZ";
        m_PanelSet[PANEL_VSYNC_END_60HZ].szItem = "PANEL_VSYNC_END_60HZ";
        m_PanelSet[PANEL_VVALID_START_60HZ].szItem = "PANEL_VVALID_START_60HZ";
        m_PanelSet[PANEL_VVALID_END_60HZ].szItem = "PANEL_VVALID_END_60HZ";
        m_PanelSet[PANEL_HTOTAL_60HZ].szItem = "PANEL_HTOTAL_60HZ";
        m_PanelSet[PANEL_VTOTAL_60HZ].szItem = "PANEL_VTOTAL_60HZ";
        m_PanelSet[PANEL_MAX_VTOTAL_60HZ].szItem = "PANEL_MAX_VTOTAL_60HZ";
        m_PanelSet[PANEL_PLL_REFDIV_50HZ].szItem = "PANEL_PLL_REFDIV_50HZ";
        m_PanelSet[PANEL_PLL_NDIV_50HZ].szItem = "PANEL_PLL_NDIV_50HZ";
        m_PanelSet[PANEL_PLL_TXDIV_50HZ].szItem = "PANEL_PLL_TXDIV_50HZ";
        m_PanelSet[PANEL_PLL_FDDIV_50HZ].szItem = "PANEL_PLL_FDDIV_50HZ";
        m_PanelSet[PANEL_HSYNC_START_50HZ].szItem = "PANEL_HSYNC_START_50HZ";
        m_PanelSet[PANEL_HSYNC_END_50HZ].szItem = "PANEL_HSYNC_END_50HZ";
        m_PanelSet[PANEL_HVALID_START_50HZ].szItem = "PANEL_HVALID_START_50HZ";
        m_PanelSet[PANEL_HVALID_END_50HZ].szItem = "PANEL_HVALID_END_50HZ";
        m_PanelSet[PANEL_VSYNC_START_50HZ].szItem = "PANEL_VSYNC_START_50HZ";
        m_PanelSet[PANEL_VSYNC_END_50HZ].szItem = "PANEL_VSYNC_END_50HZ";
        m_PanelSet[PANEL_VVALID_START_50HZ].szItem = "PANEL_VVALID_START_50HZ";
        m_PanelSet[PANEL_VVALID_END_50HZ].szItem = "PANEL_VVALID_END_50HZ";
        m_PanelSet[PANEL_HTOTAL_50HZ].szItem = "PANEL_HTOTAL_50HZ";
        m_PanelSet[PANEL_VTOTAL_50HZ].szItem = "PANEL_VTOTAL_50HZ";
        m_PanelSet[PANEL_MAX_VTOTAL_50HZ].szItem = "PANEL_MAX_VTOTAL_50HZ";
        m_PanelSet[PANEL_PLL_REFDIV_48HZ].szItem = "PANEL_PLL_REFDIV_48HZ";
        m_PanelSet[PANEL_PLL_NDIV_48HZ].szItem = "PANEL_PLL_NDIV_48HZ";
        m_PanelSet[PANEL_PLL_TXDIV_48HZ].szItem = "PANEL_PLL_TXDIV_48HZ";
        m_PanelSet[PANEL_PLL_FDDIV_48HZ].szItem = "PANEL_PLL_FDDIV_48HZ";
        m_PanelSet[PANEL_HSYNC_START_48HZ].szItem = "PANEL_HSYNC_START_48HZ";
        m_PanelSet[PANEL_HSYNC_END_48HZ].szItem = "PANEL_HSYNC_END_48HZ";
        m_PanelSet[PANEL_HVALID_START_48HZ].szItem = "PANEL_HVALID_START_48HZ";
        m_PanelSet[PANEL_HVALID_END_48HZ].szItem = "PANEL_HVALID_END_48HZ";
        m_PanelSet[PANEL_VSYNC_START_48HZ].szItem = "PANEL_VSYNC_START_48HZ";
        m_PanelSet[PANEL_VSYNC_END_48HZ].szItem = "PANEL_VSYNC_END_48HZ";
        m_PanelSet[PANEL_VVALID_START_48HZ].szItem = "PANEL_VVALID_START_48HZ";
        m_PanelSet[PANEL_VVALID_END_48HZ].szItem = "PANEL_VVALID_END_48HZ";
        m_PanelSet[PANEL_HTOTAL_48HZ].szItem = "PANEL_HTOTAL_48HZ";
        m_PanelSet[PANEL_VTOTAL_48HZ].szItem = "PANEL_VTOTAL_48HZ";
        m_PanelSet[PANEL_MAX_VTOTAL_48HZ].szItem = "PANEL_MAX_VTOTAL_48HZ";
        m_PanelSet[PANEL_PWM_FREQ].szItem = "PANEL_PWM_FREQ";
        m_PanelSet[PANEL_BL_INVERT].szItem = "PANEL_BL_INVERT";
        m_PanelSet[PANEL_PWM_REF_VSYNC].szItem = "PANEL_PWM_REF_VSYNC";
        m_PanelSet[PANEL_PWM_SRC].szItem = "PANEL_PWM_SRC";
        m_PanelSet[PANEL_PWM_DUTY_MIN].szItem = "PANEL_PWM_DUTY_MIN";
        m_PanelSet[PANEL_PWM_DUTY_MAX].szItem = "PANEL_PWM_DUTY_MAX";
		m_PanelSet[PANEL_DYN_BL_MIN].szItem = "DYNAMICBACKLIGHT_OSD_MIN";
		m_PanelSet[PANEL_DYN_BL_MAX].szItem = "DYNAMICBACKLIGHT_OSD_MAX";
		m_PanelSet[PANEL_DYN_BL_NORMAL].szItem = "DYNAMICBACKLIGHT_OSD_NORMAL";

        //=======logo_setting.h=======
        m_LogoSet[LOGO_COLOR_RED].szItem = "LOGO_COLOR_RED";
        m_LogoSet[LOGO_COLOR_GREEN].szItem = "LOGO_COLOR_GREEN";
        m_LogoSet[LOGO_COLOR_BLUE].szItem = "LOGO_COLOR_BLUE";

        //=======lvds_setting.h=======
        m_LvdsSet[BOARD_LVDS_SWAP].szItem = "BOARD_LVDS_SWAP";
        m_LvdsSet[LVDS_EVEN_0].szItem = "LVDS_EVEN_0";
        m_LvdsSet[LVDS_EVEN_1].szItem = "LVDS_EVEN_1";
        m_LvdsSet[LVDS_EVEN_2].szItem = "LVDS_EVEN_2";
        m_LvdsSet[LVDS_EVEN_3].szItem = "LVDS_EVEN_3";
        m_LvdsSet[LVDS_EVEN_4].szItem = "LVDS_EVEN_4";
        m_LvdsSet[LVDS_EVEN_5].szItem = "LVDS_EVEN_5";
        m_LvdsSet[LVDS_EVEN_6].szItem = "LVDS_EVEN_6";
        m_LvdsSet[LVDS_ODD_0].szItem = "LVDS_ODD_0";
        m_LvdsSet[LVDS_ODD_1].szItem = "LVDS_ODD_1";
        m_LvdsSet[LVDS_ODD_2].szItem = "LVDS_ODD_2";
        m_LvdsSet[LVDS_ODD_3].szItem = "LVDS_ODD_3";
        m_LvdsSet[LVDS_ODD_4].szItem = "LVDS_ODD_4";
        m_LvdsSet[LVDS_ODD_5].szItem = "LVDS_ODD_5";
        m_LvdsSet[LVDS_ODD_6].szItem = "LVDS_ODD_6";
        m_LvdsSet[LVDS_TX_CLK_SWING].szItem = "LVDS_TX_CLK_SWING";
        m_LvdsSet[LVDS_TX_SWING].szItem = "LVDS_TX_SWING";
}

void CPanelSetDlg::SetPanelSetValue(/*BOOL bSkipDelete*/)
{
        char szText[32];

        //=======panel_setting.h=======
        m_PanelSet[PANEL_TYPE].szValue = m_szLabel;
        m_PanelSet[PANEL_POWERENABLE_TO_LVDS_POWERON_T2].szValue = _itoa(m_nPPOnDelay, szText, 10);
        m_PanelSet[PANEL_LVDS_DATAEN_TO_BLEN_T3].szValue =_itoa(m_nPBLOnDelay, szText, 10);
        m_PanelSet[PANEL_BLOFF_TO_LVDS_POWER_DOWN_T4].szValue = _itoa(m_nPBLOffDelay, szText, 10);
        m_PanelSet[PANEL_LVDS_POWER_DOWN_TO_PANEL_POWER_OFF_T5].szValue =_itoa(m_nPPOffDelay, szText, 10);
        sprintf(szText, "%.2f", m_dPClkMid);
        m_PanelSet[PANEL_PCLK].szValue = szText;
        sprintf(szText, "%.2f", m_dPClkMidPal);
        m_PanelSet[PANEL_PCLK_PAL].szValue =szText;
        sprintf(szText, "%.2f", m_dPClkMax);
        m_PanelSet[PANEL_PCLK_MAX].szValue = szText;
        sprintf(szText, "%.2f", m_dPClkMin);
        m_PanelSet[PANEL_PCLK_MIN].szValue =szText;
        m_PanelSet[PANEL_WIDTH].szValue = _itoa(m_nHactive, szText, 10);
        m_PanelSet[PANEL_HEIGHT].szValue = _itoa(m_nVactive, szText, 10);
        m_PanelSet[PANEL_MAX_HTOTAL].szValue = _itoa(m_nHPeriodMax, szText, 10);
        m_PanelSet[PANEL_TYP_HTOTAL].szValue = _itoa(m_nHPeriodMid, szText, 10);
        m_PanelSet[PANEL_TYP_HTOTAL_PAL].szValue = _itoa(m_nHPeriodMidPal, szText, 10);
        m_PanelSet[PANEL_MIN_HTOTAL].szValue = _itoa(m_nHPeriodMin, szText, 10);
        m_PanelSet[PANEL_MAX_VTOTAL].szValue = _itoa(m_nVPeriodMax, szText, 10);
        m_PanelSet[PANEL_TYP_VTOTAL].szValue = _itoa(m_nVPeriodMid, szText, 10);
        m_PanelSet[PANEL_TYP_VTOTAL_PAL].szValue = _itoa(m_nVPeriodMidPal, szText, 10);
        m_PanelSet[PANEL_MIN_VTOTAL].szValue = _itoa(m_nVPeriodMin, szText, 10);
        m_PanelSet[PANEL_INVERT].szValue = _itoa(m_nPanelInvert, szText, 10);
        m_PanelSet[PANEL_LVDS_SWAP].szValue = _itoa(m_nPanelLinkSwap, szText, 10);
        m_PanelSet[PANEL_CHANNEL_NUM].szValue = _itoa(m_nSingleDual, szText, 10);
        m_PanelSet[PANEL_COLOR_DEPTH].szValue = _itoa(m_nPanelBit, szText, 10);
        m_PanelSet[PANEL_LVDS_TYPE].szValue = _itoa(m_nLVDSType, szText, 10);
        m_PanelSet[PANEL_INTERFACE].szValue = _itoa(m_nInterFace, szText, 10);
        m_PanelSet[PANEL_HVSYNC_EN].szValue = _itoa(m_nHVSyncEnable, szText, 10);
        m_PanelSet[PANEL_HSYNC_POLARITY].szValue = _itoa(m_nHSyncPolarity, szText, 10);
        m_PanelSet[PANEL_VSYNC_POLARITY].szValue = _itoa(m_nVSyncPolarity, szText, 10);
		m_PanelSet[PANEL_DYN_BL_MIN].szValue = _itoa(m_nDynBacklight_Min, szText, 10);
		m_PanelSet[PANEL_DYN_BL_MAX].szValue = _itoa(m_nDynBacklight_Max, szText, 10);
		m_PanelSet[PANEL_DYN_BL_NORMAL].szValue = _itoa(m_nDynBacklight_Normal, szText, 10);
        if(m_bAddFrameLock60)
        {
                m_PanelSet[PANEL_PLL_REFDIV_60HZ].szValue = _itoa(m_nrefdiv[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_PLL_NDIV_60HZ].szValue = _itoa(m_nndiv[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_PLL_TXDIV_60HZ].szValue = _itoa(m_ntxdiv[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_PLL_FDDIV_60HZ].szValue =_itoa(m_nfddiv[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_HSYNC_START_60HZ].szValue = _itoa(m_nPHSstart[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_HSYNC_END_60HZ].szValue = _itoa((m_nPHSend[FR_60HZ]*m_nSingleDual/2), szText, 10);
                m_PanelSet[PANEL_HVALID_START_60HZ].szValue = _itoa((m_nPHDstart[FR_60HZ]*m_nSingleDual/2), szText, 10);
                m_PanelSet[PANEL_HVALID_END_60HZ].szValue =  _itoa((m_nPHDend[FR_60HZ]*m_nSingleDual/2), szText, 10);
                m_PanelSet[PANEL_VSYNC_START_60HZ].szValue = _itoa(m_nPVSstart[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_VSYNC_END_60HZ].szValue = _itoa(m_nPVSend[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_VVALID_START_60HZ].szValue = _itoa(m_nPVDstart[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_VVALID_END_60HZ].szValue =_itoa(m_nPVDend[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_HTOTAL_60HZ].szValue = _itoa(m_nPHend[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_VTOTAL_60HZ].szValue = _itoa(m_nPVend[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_MAX_VTOTAL_60HZ].szValue = _itoa(m_nVtotalMax[FR_60HZ], szText, 10);
        }
        else
        {
                m_PanelSet[PANEL_PLL_REFDIV_60HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_PLL_NDIV_60HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_PLL_TXDIV_60HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_PLL_FDDIV_60HZ].szValue =_itoa(0, szText, 10);
                m_PanelSet[PANEL_HSYNC_START_60HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_HSYNC_END_60HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_HVALID_START_60HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_HVALID_END_60HZ].szValue =  _itoa(0, szText, 10);
                m_PanelSet[PANEL_VSYNC_START_60HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_VSYNC_END_60HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_VVALID_START_60HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_VVALID_END_60HZ].szValue =_itoa(0, szText, 10);
                m_PanelSet[PANEL_HTOTAL_60HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_VTOTAL_60HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_MAX_VTOTAL_60HZ].szValue = _itoa(0, szText, 10);

        }
        if(m_bAddFrameLock50)
        {
                m_PanelSet[PANEL_PLL_REFDIV_50HZ].szValue =  _itoa(m_nrefdiv[FR_50HZ], szText, 10);
                m_PanelSet[PANEL_PLL_NDIV_50HZ].szValue = _itoa(m_nndiv[FR_50HZ], szText, 10);
                m_PanelSet[PANEL_PLL_TXDIV_50HZ].szValue = _itoa(m_ntxdiv[FR_50HZ], szText, 10);
                m_PanelSet[PANEL_PLL_FDDIV_50HZ].szValue = _itoa(m_nfddiv[FR_50HZ], szText, 10);
                m_PanelSet[PANEL_HSYNC_START_50HZ].szValue = _itoa(m_nPHSstart[FR_50HZ], szText, 10);
                m_PanelSet[PANEL_HSYNC_END_50HZ].szValue =_itoa((m_nPHSend[FR_50HZ]*m_nSingleDual/2), szText, 10);
                m_PanelSet[PANEL_HVALID_START_50HZ].szValue = _itoa((m_nPHDstart[FR_50HZ]*m_nSingleDual/2), szText, 10);
                m_PanelSet[PANEL_HVALID_END_50HZ].szValue = _itoa((m_nPHDend[FR_50HZ]*m_nSingleDual/2), szText, 10);
                m_PanelSet[PANEL_VSYNC_START_50HZ].szValue = _itoa(m_nPVSstart[FR_50HZ], szText, 10);
                m_PanelSet[PANEL_VSYNC_END_50HZ].szValue = _itoa(m_nPVSend[FR_50HZ], szText, 10);
                m_PanelSet[PANEL_VVALID_START_50HZ].szValue = _itoa(m_nPVDstart[FR_50HZ], szText, 10);
                m_PanelSet[PANEL_VVALID_END_50HZ].szValue = _itoa(m_nPVDend[FR_50HZ], szText, 10);
                m_PanelSet[PANEL_HTOTAL_50HZ].szValue =_itoa(m_nPHend[FR_50HZ], szText, 10);
                m_PanelSet[PANEL_VTOTAL_50HZ].szValue = _itoa(m_nPVend[FR_50HZ], szText, 10);
                m_PanelSet[PANEL_MAX_VTOTAL_50HZ].szValue =_itoa(m_nVtotalMax[FR_50HZ], szText, 10);
        }
        else
        {
                m_PanelSet[PANEL_PLL_REFDIV_50HZ].szValue =  _itoa(0, szText, 10);
                m_PanelSet[PANEL_PLL_NDIV_50HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_PLL_TXDIV_50HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_PLL_FDDIV_50HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_HSYNC_START_50HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_HSYNC_END_50HZ].szValue =_itoa(0, szText, 10);
                m_PanelSet[PANEL_HVALID_START_50HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_HVALID_END_50HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_VSYNC_START_50HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_VSYNC_END_50HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_VVALID_START_50HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_VVALID_END_50HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_HTOTAL_50HZ].szValue =_itoa(0, szText, 10);
                m_PanelSet[PANEL_VTOTAL_50HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_MAX_VTOTAL_50HZ].szValue =_itoa(0, szText, 10);
        }
        if(m_bAddFrameLock48 == SUPPORT_24in_48out)
        {
                m_PanelSet[PANEL_PLL_REFDIV_48HZ].szValue = _itoa(m_nrefdiv[FR_48HZ], szText, 10);
                m_PanelSet[PANEL_PLL_NDIV_48HZ].szValue = _itoa(m_nndiv[FR_48HZ], szText, 10);
                m_PanelSet[PANEL_PLL_TXDIV_48HZ].szValue = _itoa(m_ntxdiv[FR_48HZ], szText, 10);
                m_PanelSet[PANEL_PLL_FDDIV_48HZ].szValue = _itoa(m_nfddiv[FR_48HZ], szText, 10);
                m_PanelSet[PANEL_HSYNC_START_48HZ].szValue =  _itoa(m_nPHSstart[FR_48HZ], szText, 10);
                m_PanelSet[PANEL_HSYNC_END_48HZ].szValue =  _itoa((m_nPHSend[FR_48HZ]*m_nSingleDual/2), szText, 10);
                m_PanelSet[PANEL_HVALID_START_48HZ].szValue = _itoa((m_nPHDstart[FR_48HZ]*m_nSingleDual/2), szText, 10);
                m_PanelSet[PANEL_HVALID_END_48HZ].szValue = _itoa((m_nPHDend[FR_48HZ]*m_nSingleDual/2), szText, 10);
                m_PanelSet[PANEL_VSYNC_START_48HZ].szValue = _itoa(m_nPVSstart[FR_48HZ], szText, 10);
                m_PanelSet[PANEL_VSYNC_END_48HZ].szValue = _itoa(m_nPVSend[FR_48HZ], szText, 10);
                m_PanelSet[PANEL_VVALID_START_48HZ].szValue =_itoa(m_nPVDstart[FR_48HZ], szText, 10);
                m_PanelSet[PANEL_VVALID_END_48HZ].szValue = _itoa(m_nPVDend[FR_48HZ], szText, 10);
                m_PanelSet[PANEL_HTOTAL_48HZ].szValue = _itoa(m_nPHend[FR_48HZ], szText, 10);
                m_PanelSet[PANEL_VTOTAL_48HZ].szValue = _itoa(m_nPVend[FR_48HZ], szText, 10);
                m_PanelSet[PANEL_MAX_VTOTAL_48HZ].szValue = _itoa(m_nVtotalMax[FR_48HZ], szText, 10);
        }
        else if(m_bAddFrameLock48 == SUPPORT_24in_60out)
        {
                m_PanelSet[PANEL_PLL_REFDIV_48HZ].szValue = _itoa(m_nrefdiv[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_PLL_NDIV_48HZ].szValue = _itoa(m_nndiv[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_PLL_TXDIV_48HZ].szValue = _itoa(m_ntxdiv[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_PLL_FDDIV_48HZ].szValue = _itoa(m_nfddiv[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_HSYNC_START_48HZ].szValue =  _itoa(m_nPHSstart[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_HSYNC_END_48HZ].szValue =  _itoa((m_nPHSend[FR_60HZ]*m_nSingleDual/2), szText, 10);
                m_PanelSet[PANEL_HVALID_START_48HZ].szValue = _itoa((m_nPHDstart[FR_60HZ]*m_nSingleDual/2), szText, 10);
                m_PanelSet[PANEL_HVALID_END_48HZ].szValue = _itoa((m_nPHDend[FR_60HZ]*m_nSingleDual/2), szText, 10);
                m_PanelSet[PANEL_VSYNC_START_48HZ].szValue = _itoa(m_nPVSstart[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_VSYNC_END_48HZ].szValue = _itoa(m_nPVSend[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_VVALID_START_48HZ].szValue =_itoa(m_nPVDstart[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_VVALID_END_48HZ].szValue = _itoa(m_nPVDend[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_HTOTAL_48HZ].szValue = _itoa(m_nPHend[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_VTOTAL_48HZ].szValue = _itoa(m_nPVend[FR_60HZ], szText, 10);
                m_PanelSet[PANEL_MAX_VTOTAL_48HZ].szValue = _itoa(m_nVtotalMax[FR_60HZ], szText, 10);
        }
        else
        {
                m_PanelSet[PANEL_PLL_REFDIV_48HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_PLL_NDIV_48HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_PLL_TXDIV_48HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_PLL_FDDIV_48HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_HSYNC_START_48HZ].szValue =  _itoa(0, szText, 10);
                m_PanelSet[PANEL_HSYNC_END_48HZ].szValue =  _itoa(0, szText, 10);
                m_PanelSet[PANEL_HVALID_START_48HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_HVALID_END_48HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_VSYNC_START_48HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_VSYNC_END_48HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_VVALID_START_48HZ].szValue =_itoa(0, szText, 10);
                m_PanelSet[PANEL_VVALID_END_48HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_HTOTAL_48HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_VTOTAL_48HZ].szValue = _itoa(0, szText, 10);
                m_PanelSet[PANEL_MAX_VTOTAL_48HZ].szValue = _itoa(0, szText, 10);
        }
        m_PanelSet[PANEL_PWM_FREQ].szValue = _itoa(m_dBLPWMFBase, szText, 10);
        m_PanelSet[PANEL_BL_INVERT].szValue = _itoa(m_nBLOrder, szText, 10);
        m_PanelSet[PANEL_PWM_REF_VSYNC].szValue = _itoa(m_bPWMRefVSync, szText, 10);
        m_PanelSet[PANEL_PWM_SRC].szValue = _itoa(m_nPWMSource, szText, 10);
        m_PanelSet[PANEL_PWM_DUTY_MIN].szValue = _itoa(m_dPWMRatioMin, szText, 10);
        m_PanelSet[PANEL_PWM_DUTY_MAX].szValue =  _itoa(m_dPWMRatioMax, szText, 10);

        //=======logo_setting.h=======
        m_LogoSet[LOGO_COLOR_RED].szValue = _itoa(GetRValue(m_colorLogoBG), szText, 10);
        m_LogoSet[LOGO_COLOR_GREEN].szValue =  _itoa(GetGValue(m_colorLogoBG), szText, 10);
        m_LogoSet[LOGO_COLOR_BLUE].szValue = _itoa(GetBValue(m_colorLogoBG), szText, 10);

        //=======lvds_setting.h=======
        m_LvdsSet[BOARD_LVDS_SWAP].szValue = _itoa(m_nLVDSLinkSwap, szText, 10);
        if(m_nLVDSLinkSwap)
        {
                m_LvdsSet[LVDS_EVEN_0].szValue = _itoa(m_nLVDSMapPin[1][0], szText, 10);
                m_LvdsSet[LVDS_EVEN_1].szValue = _itoa(m_nLVDSMapPin[1][1], szText, 10);
                m_LvdsSet[LVDS_EVEN_2].szValue = _itoa(m_nLVDSMapPin[1][2], szText, 10);
                m_LvdsSet[LVDS_EVEN_3].szValue = _itoa(m_nLVDSMapPin[1][3], szText, 10);
                m_LvdsSet[LVDS_EVEN_4].szValue = _itoa(m_nLVDSMapPin[1][4], szText, 10);
                m_LvdsSet[LVDS_EVEN_5].szValue = _itoa(m_nLVDSMapPin[1][5], szText, 10);
                m_LvdsSet[LVDS_EVEN_6].szValue = _itoa(m_nLVDSMapPin[1][6], szText, 10);
                m_LvdsSet[LVDS_ODD_0].szValue = _itoa(m_nLVDSMapPin[0][0], szText, 10);
                m_LvdsSet[LVDS_ODD_1].szValue = _itoa(m_nLVDSMapPin[0][1], szText, 10);
                m_LvdsSet[LVDS_ODD_2].szValue = _itoa(m_nLVDSMapPin[0][2], szText, 10);
                m_LvdsSet[LVDS_ODD_3].szValue = _itoa(m_nLVDSMapPin[0][3], szText, 10);
                m_LvdsSet[LVDS_ODD_4].szValue = _itoa(m_nLVDSMapPin[0][4], szText, 10);
                m_LvdsSet[LVDS_ODD_5].szValue = _itoa(m_nLVDSMapPin[0][5], szText, 10);
                m_LvdsSet[LVDS_ODD_6].szValue = _itoa(m_nLVDSMapPin[0][6], szText, 10);
        }
        else
        {
                m_LvdsSet[LVDS_EVEN_0].szValue = _itoa(m_nLVDSMapPin[0][0], szText, 10);
                m_LvdsSet[LVDS_EVEN_1].szValue = _itoa(m_nLVDSMapPin[0][1], szText, 10);
                m_LvdsSet[LVDS_EVEN_2].szValue = _itoa(m_nLVDSMapPin[0][2], szText, 10);
                m_LvdsSet[LVDS_EVEN_3].szValue = _itoa(m_nLVDSMapPin[0][3], szText, 10);
                m_LvdsSet[LVDS_EVEN_4].szValue = _itoa(m_nLVDSMapPin[0][4], szText, 10);
                m_LvdsSet[LVDS_EVEN_5].szValue = _itoa(m_nLVDSMapPin[0][5], szText, 10);
                m_LvdsSet[LVDS_EVEN_6].szValue = _itoa(m_nLVDSMapPin[0][6], szText, 10);
                m_LvdsSet[LVDS_ODD_0].szValue = _itoa(m_nLVDSMapPin[1][0], szText, 10);
                m_LvdsSet[LVDS_ODD_1].szValue = _itoa(m_nLVDSMapPin[1][1], szText, 10);
                m_LvdsSet[LVDS_ODD_2].szValue = _itoa(m_nLVDSMapPin[1][2], szText, 10);
                m_LvdsSet[LVDS_ODD_3].szValue = _itoa(m_nLVDSMapPin[1][3], szText, 10);
                m_LvdsSet[LVDS_ODD_4].szValue = _itoa(m_nLVDSMapPin[1][4], szText, 10);
                m_LvdsSet[LVDS_ODD_5].szValue = _itoa(m_nLVDSMapPin[1][5], szText, 10);
                m_LvdsSet[LVDS_ODD_6].szValue = _itoa(m_nLVDSMapPin[1][6], szText, 10);
        }
        m_LvdsSet[LVDS_TX_CLK_SWING].szValue = _itoa(m_nTXClockSwing, szText, 10);
        m_LvdsSet[LVDS_TX_SWING].szValue = _itoa(m_nTXSwing, szText, 10);

    //    if (m_bAddFrameLock50)
    //    {
   //             if (m_bFixFrameLock) FixFrameLock();
   //     }
        UpdateLVDSMap();
}

void CPanelSetDlg::SetLogoCenter(BOOL bCenter/*=TRUE*/)
{
        m_pPanelSetLogo->GetDlgItem(IDC_SCROLLBAR_LOGO_DPY_H)->EnableWindow(!bCenter);
        m_pPanelSetLogo->GetDlgItem(IDC_SCROLLBAR_LOGO_DPY_V)->EnableWindow(!bCenter);

        if (!bCenter) return;

        m_nLogoDpyH = ROUND((m_nPHDstart[FR_60HZ]+m_nPHDend[FR_60HZ])/2-(double)(m_nLogoSlrConfig?m_nLogoSlrH:m_nLogoH)/4);
        m_nLogoDpyV = ROUND((m_nPVDstart[FR_60HZ]+m_nPVDend[FR_60HZ])/2-(double)(m_nLogoSlrConfig?m_nLogoSlrV:m_nLogoV)/2);
}

void CPanelSetDlg::ShowAllPLL()
{
        int nrefdiv, nndiv, ndiv,j;//, nFmain, nSDMMAX, nSDMINC;
        double dfvco, dPClk,/* dFsr,*/ dCurFv;
        //double dCheck = 0;
        DIVMATCH *pdivItem, *pdivItemFindPos;
        double dFvcoMin = MIN_SAFE_FVCO, dFvcoMax = MAX_SAFE_FVCO;
        double PClkMax=0,PClkMin=200;
        POSITION pos;
        BOOL bFindPos=FALSE;
        CString ItemName;

        if(bCreate)
        {
                m_pDlgAllPLL.Create(IDD_DIALOG_PANEL_ALL_PLL, this);
                bCreate=FALSE;
        }

        if(m_pDlgAllPLL.IsWindowVisible())
        {
            m_pDlgAllPLL.GetWindowText(ItemName);
            if (strcmp(ItemName, "All PLL Setting") == 0)
            {
                m_pPanelSetAllPLL->ShowWindow(SW_HIDE);
                return;
            }
        }

        m_pDlgAllPLL.SetWindowText("All PLL Setting");
        m_pPanelSetAllPLL->ReleaseDivMatchData();
        //	FILE *fp;

        //	fp = fopen("C:\\Debug.txt", "w");
        //	if (fp != NULL)
        for (nrefdiv = 0; nrefdiv < 8; nrefdiv++)
        {
                for (nndiv = 0; nndiv < 512; nndiv++)
                {
                        for (ndiv = 0; ndiv < 16; ndiv++)
                        {
                                dfvco = REFCLK*(double)(nndiv+1)/(nrefdiv+1)/1000;
                                //if (ndiv < 1 || ndiv > 2) continue;
                                if (ndiv < 1 || nrefdiv != 0) continue;
                                dFvcoMin = Panel_GetMinSafeFVCO();
                                dFvcoMax = Panel_GetMaxSafeFVCO();

                                if (dfvco >= dFvcoMin && dfvco <= dFvcoMax)
                                {
                                        dPClk = dfvco/((ndiv+1)*7);
                                        //if (dPClk >= m_dPClkMin && dPClk <= m_dPClkMax)
                                        {
                                                dCurFv = dPClk*1000000/(m_nHtotal[m_nFrmRateMode]*m_nVtotal[m_nFrmRateMode]);
                                               //if (dCurFv >= m_dFv[m_nFrmRateMode]*(m_nCalcMethod == 1?1:0.9) && dCurFv <= m_dFv[m_nFrmRateMode]*1.1)
                                                {
                                                        pdivItem = new DIVMATCH;
                                                        pdivItem->refdiv = nrefdiv;
                                                        pdivItem->ndiv = nndiv;
                                                        pdivItem->txdiv = ndiv;
                                                        pdivItem->fddiv = (((ndiv +1)*7)-1);
                                                        pdivItem->fvco = dfvco;
                                                        pdivItem->Fv = dCurFv;
                                                        pdivItem->PClk = dPClk;

                                                        if(dPClk >= PClkMax)
                                                        {
                                                                m_divItemList.AddHead(pdivItem);
                                                                PClkMax=dPClk;
                                                        }
                                                        else if(dPClk <= PClkMin)
                                                        {
                                                                m_divItemList.AddTail(pdivItem);
                                                                PClkMin=dPClk;
                                                        }
                                                        else
                                                        {
                                                                for (j = 0; j < m_divItemList.GetCount(); j++)
                                                                {
                                                                        if(!bFindPos)
                                                                        {
                                                                                pos=m_divItemList.FindIndex(j);
                                                                                pdivItemFindPos = (DIVMATCH*)m_divItemList.GetAt(pos);

                                                                                if(dPClk > pdivItemFindPos->PClk )
                                                                                {
                                                                                        m_divItemList.InsertBefore(pos,pdivItem);
                                                                                        bFindPos=TRUE;
                                                                                }
                                                                        }
                                                                }
                                                                bFindPos=FALSE;
                                                        }
                                                        //m_divItemList.AddTail(pdivItem);
                                                        //fprintf(fp, "refdiv = %d, ndiv = %d, div = %d, fvco = %.3lf, Fv = %.2lf, SDMMAX = %d, SDMINC = %d\n", nrefdiv, nndiv, ndiv, dfvco, dCurFv, nSDMMAX, nSDMINC);
                                                }
                                        }
                                }
                        }
                }
        }
        //	fclose(fp);
        m_pPanelSetAllPLL->RefreshDivMatchListTable();
        m_pPanelSetAllPLL->ActivePLLList();
        m_pPanelSetAllPLL->ShowWindow(SW_SHOW);
}

void CPanelSetDlg::MatchAllPLL()
{
        int nrefdiv, nndiv, ndiv,j;//, nFmain, nSDMMAX, nSDMINC;
        double dfvco, dPClk,/* dFsr,*/ dCurFv;
        //double dCheck = 0;
        DIVMATCH *pdivItem, *pdivItemFindPos;
        double dFvcoMin = MIN_SAFE_FVCO, dFvcoMax = MAX_SAFE_FVCO;
        double PClkMax=0,PClkMin=200;
        POSITION pos;
        BOOL bFindPos=FALSE;
        CString ItemName;

        if(bCreate)
        {
                m_pDlgAllPLL.Create(IDD_DIALOG_PANEL_ALL_PLL, this);
                bCreate=FALSE;
        }

        if(m_pPanelSetAllPLL->IsWindowVisible())
        {
            m_pDlgAllPLL.GetWindowText(ItemName);
            if (strcmp(ItemName, "Match PLL Setting") == 0)
            {
                m_pPanelSetAllPLL->ShowWindow(SW_HIDE);
                return;
            }
        }

        m_pDlgAllPLL.SetWindowText("Match PLL Setting");
        m_pPanelSetAllPLL->ReleaseDivMatchData();
        //	FILE *fp;

        //	fp = fopen("C:\\Debug.txt", "w");
        //	if (fp != NULL)
        for (nrefdiv = 0; nrefdiv < 8; nrefdiv++)
        {
                for (nndiv = 0; nndiv < 512; nndiv++)
                {
                        for (ndiv = 0; ndiv < 16; ndiv++)
                        {
                                dfvco = REFCLK*(double)(nndiv+1)/(nrefdiv+1)/1000;
                                //if (ndiv < 1 || ndiv > 2) continue;
                                if (ndiv < 1 || nrefdiv != 0) continue;
                                dFvcoMin = Panel_GetMinSafeFVCO();
                                dFvcoMax = Panel_GetMaxSafeFVCO();

                                if (dfvco >= dFvcoMin && dfvco <= dFvcoMax)
                                {
                                        dPClk = dfvco/((ndiv+1)*7);
                                        if (dPClk >= m_dPClkMin && dPClk <= m_dPClkMax)
                                        {
                                                dCurFv = dPClk*1000000/(m_nHtotal[m_nFrmRateMode]*m_nVtotal[m_nFrmRateMode]);
                                               if (dCurFv >= m_dFv[m_nFrmRateMode]*(m_nCalcMethod == 1?1:0.9) && dCurFv <= m_dFv[m_nFrmRateMode]*1.1)
                                                {

                                                        pdivItem = new DIVMATCH;
                                                        pdivItem->refdiv = nrefdiv;
                                                        pdivItem->ndiv = nndiv;
                                                        pdivItem->txdiv = ndiv;
                                                        pdivItem->fddiv = (((ndiv +1)*7)-1);
                                                        pdivItem->fvco = dfvco;
                                                        pdivItem->Fv = dCurFv;
                                                        pdivItem->PClk = dPClk;

                                                        if(dPClk >= PClkMax)
                                                        {
                                                                m_divItemList.AddHead(pdivItem);
                                                                PClkMax=dPClk;
                                                        }
                                                        else if(dPClk <= PClkMin)
                                                        {
                                                                m_divItemList.AddTail(pdivItem);
                                                                PClkMin=dPClk;
                                                        }
                                                        else
                                                        {
                                                                for (j = 0; j < m_divItemList.GetCount(); j++)
                                                                {
                                                                        if(!bFindPos)
                                                                        {
                                                                                pos=m_divItemList.FindIndex(j);
                                                                                pdivItemFindPos = (DIVMATCH*)m_divItemList.GetAt(pos);

                                                                                if(dPClk > pdivItemFindPos->PClk )
                                                                                {
                                                                                        m_divItemList.InsertBefore(pos,pdivItem);
                                                                                        bFindPos=TRUE;
                                                                                }
                                                                        }
                                                                }
                                                                bFindPos=FALSE;
                                                        }
                                                        //m_divItemList.AddTail(pdivItem);
                                                        //fprintf(fp, "refdiv = %d, ndiv = %d, div = %d, fvco = %.3lf, Fv = %.2lf, SDMMAX = %d, SDMINC = %d\n", nrefdiv, nndiv, ndiv, dfvco, dCurFv, nSDMMAX, nSDMINC);
                                                }
                                        }
                                }
                        }
                }
        }
        //	fclose(fp);
        m_pPanelSetAllPLL->RefreshDivMatchListTable();
        m_pPanelSetAllPLL->ActivePLLList();
        m_pPanelSetAllPLL->ShowWindow(SW_SHOW);
}

void CPanelSetDlg::MatchPLL()
{
        int nrefdiv, nndiv, ndiv;//, nFmain, nSDMMAX, nSDMINC;
        double dfvco, dPClk,/* dFsr,*/ dCurFv, dCurFvMin;
        double dCheck = 0;
        double dFvcoMin = MIN_SAFE_FVCO, dFvcoMax = MAX_SAFE_FVCO;

        //	FILE *fp;

        //	fp = fopen("C:\\Debug.txt", "w");
        //	if (fp != NULL)
        for (nrefdiv = 0; nrefdiv < 8; nrefdiv++)
        {
                for (nndiv = 0; nndiv < 512; nndiv++)
                {
                        for (ndiv = 0; ndiv < 16; ndiv++)
                        {
                                dfvco = REFCLK*(double)(nndiv+1)/(nrefdiv+1)/1000;
                                //if (ndiv < 1 || ndiv > 2) continue;
                                if (ndiv < 1 || nrefdiv != 0) continue;
                                dFvcoMin = Panel_GetMinSafeFVCO();
                                dFvcoMax = Panel_GetMaxSafeFVCO();

                                if (dfvco >= dFvcoMin && dfvco <= dFvcoMax)
                                {
                                        dPClk = dfvco/((ndiv+1)*7);
                                        if (dPClk >= m_dPClkMin && dPClk <= m_dPClkMax)
                                        {
                                                dCurFv = dPClk*1000000/(m_nHtotal[m_nFrmRateMode]*m_nVtotal[m_nFrmRateMode]);
                                                dCurFvMin = m_dFv[m_nFrmRateMode]-(dCurFv-m_dFv[m_nFrmRateMode]);
												TRACE("dCurFv=%f dCurFvMin=%f m_dFv=%f txdiv=%d ndiv=%d refdiv=%d",dCurFv,dCurFvMin,m_dFv[m_nFrmRateMode],ndiv,nndiv,nrefdiv);
                                                if(dCurFv >= (m_dFv[m_nFrmRateMode]+0.2) && dCurFv <= (m_dFv[m_nFrmRateMode]+1.2) && dCurFvMin <= (m_dFv[m_nFrmRateMode]-0.2) && dCurFvMin >= (m_dFv[m_nFrmRateMode]-1.2))
                                                {
                                                        
														double dValue = ((dCurFv-m_dFv[m_nFrmRateMode])*100+(dfvco-dFvcoMin))/pow((double)(nrefdiv+3), 0.5);
                                                        if (dCheck < dValue && (nrefdiv == 0 || m_nCalcMethod != 0))
                                                        {
                                                                dCheck = dValue;
                                                                m_nrefdiv[m_nFrmRateMode] = nrefdiv;
                                                                m_nndiv[m_nFrmRateMode] = nndiv;
                                                                m_ntxdiv[m_nFrmRateMode] = ndiv;
                                                                m_nfddiv[m_nFrmRateMode] = (((m_ntxdiv[m_nFrmRateMode] +1)*7)-1);
																return;
                                                        }
                                                }
												else if(dCurFv <= (m_dFv[m_nFrmRateMode]+1))
												{
                                                    m_nrefdiv[m_nFrmRateMode] = nrefdiv;
                                                    m_nndiv[m_nFrmRateMode] = nndiv;
                                                    m_ntxdiv[m_nFrmRateMode] = ndiv;
                                                    m_nfddiv[m_nFrmRateMode] = (((m_ntxdiv[m_nFrmRateMode] +1)*7)-1);
												}
                                        }
                                }
                        }
                }
        }
        //	fclose(fp);
}

void CPanelSetDlg::SetFineTune()
{
		//add SetFineTune code!!


		//Hsync Polarity   Vsync Polarity
	
		//Htotal Vtotal Hsync Vsync


		//Panel Window


		//display window


		//fetch window


		//OSD window

		Panel_SetPWMFineTune();
}

void CPanelSetDlg::Panel_GetPWMFineTune()
{
	//add get PWM2 code!!
}

void CPanelSetDlg::Panel_SetPWMFineTune()
{
	
	//add set PWM2 code!!
	
}

void CPanelSetDlg::Panel_SetHWLVDSValue()
{
	//add set Panel_SetHWLVDSValue code!!
}

void CPanelSetDlg::Panel_SetSWLVDSValue()
{
    FT_ntxdiv= m_ntxdiv[m_nFrmRateMode];
    FT_nfddiv= m_nfddiv[m_nFrmRateMode];
    FT_nrefdiv = m_nrefdiv[m_nFrmRateMode];
    FT_nndiv = m_nndiv[m_nFrmRateMode];
}



void CPanelSetDlg::GetFineTune()
{
      //add GetFineTune Code!!
}

void CPanelSetDlg::LoadPanelSetFile(LPCTSTR lpstrFilePath) //template
{
        int i;
        int nLogoBGR,nLogoBGG,nLogoBGB;
        BOOL bGetLogoColor=FALSE;
        int nLogoHBackup = m_nLogoH, nLogoVBackup = m_nLogoV;
        int nLogoSlrHBackup = m_nLogoSlrH, nLogoSlrVBackup = m_nLogoSlrV;
        //int nBLBase, nBLMax, nBLMin;
        //int nSlrFH, nSlrFV;
        int nMMIOBaseIndex = 69;
        //int nGPIOValue, nGPIOOutput;
        BOOL bFindPPGPIOOutput = FALSE;
        BOOL bFindPFGPIOOutput = FALSE;
        char szdefine[256] = "";
        char szTitle[256] = "";
        char szContent[256] = "";
        char szLine[256] = "";
     //   BOOL bFindFixFrameLock50 = FALSE;
     //   BOOL bFindFixFrameLock48 = FALSE;
        BOOL bFindLogoH = FALSE;
        BOOL bFindBLGPIOOutput = FALSE;
        BOOL bTrigerChipID = FALSE;
        BOOL bTrigerLVDSLanPwr = FALSE;
        BOOL bFindLabel = FALSE;
        BOOL bTrigerBLT = FALSE;
        BOOL bTrigerLVDSMap = FALSE;
        int nLogoDpyHEnd = 0, nLogoDpyVEnd = 0;
        BOOL bTrigerBLPushPull = FALSE;
        BOOL bTrigerICTRLHigh = FALSE;
        BOOL bTrigerPanelRotation = FALSE;
        BOOL bTrigerPWMSet = FALSE;
        BOOL bTrigerLVDSPhyPWDNormal = FALSE;
        BOOL bTriger330CLVDSSwing = FALSE;
        int nGPIOPreFindPanelPower = -1;
        int nGPIOPreFindBackLight = -1;
        int nLVDSMap330[2] = {0x435210, 0x043521};
        unsigned char freq_HZ = 0;
        FILE *pFileINI;
        BOOL bStartBackLight=FALSE;

        pFileINI = fopen(lpstrFilePath, "r");
		
        if (pFileINI != NULL)
        {
                m_nFrmRateMode = FR_60HZ;
                m_bLimitVtotal[FR_60HZ] = FALSE;
                bBacklightNum=0;
                m_bAddFrameLock60=TRUE;
                m_bAddFrameLock50=TRUE;
                m_bAddFrameLock48=SUPPORT_24in_48out;

                while (feof(pFileINI) == 0)
                {
                        //fscanf(pFileINI, "%[^\n]\n", &szLine);
                        fgets(szLine, 256, pFileINI);
                        sscanf(szLine, "%[^ \t]\t%[^ \t]\t%[^\t\n]",szdefine, szTitle, szContent);
                        sscanf(szLine, "\t%[^\t\n]", szLine);

                        //====BACKLIGHT MMIO======
                        if(bStartBackLight)
                        {
                                if(strcmp(szLine, "/* LVDS MAPPING*/") == 0)
                                {
                                        bStartBackLight=FALSE;
                                }
                                else
                                {
                                        if(strcmp(szLine, "\n") == 0)
                                        {
                                                m_szBackLightMMIO[bBacklightNum] = "";
                                        }
                                        else
                                        {
                                                m_szBackLightMMIO[bBacklightNum] = szLine;
                                        }
                                        bBacklightNum++;
                                }
                        }
                        else
                        {
                                if(strcmp(szLine, "/* BACKLIGHT */") == 0)
                                {
                                        bStartBackLight=TRUE;
                                }
                                if(strcmp(szdefine, "#define") == 0)
                                {
                                        if (strcmp(szTitle, "PANEL_TYPE") == 0) {strncpy(m_szLabel, szContent, 19); bFindLabel = TRUE;}
                                        //====Power Sequence======
                                        else if (strcmp(szTitle, "PANEL_POWERENABLE_TO_LVDS_POWERON_T2") == 0) {m_nPPOnDelay = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_LVDS_DATAEN_TO_BLEN_T3") == 0) {m_nPBLOnDelay = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_BLOFF_TO_LVDS_POWER_DOWN_T4") == 0) {m_nPBLOffDelay = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_LVDS_POWER_DOWN_TO_PANEL_POWER_OFF_T5") == 0) {m_nPPOffDelay = _tcstoul(szContent, 0,10);}
                                        //====Panel Spec======
                                        else if (strcmp(szTitle, "PANEL_PCLK") == 0) {m_dPClkMid = atof(szContent);}
                                        else if (strcmp(szTitle, "PANEL_PCLK_PAL") == 0) {m_dPClkMidPal = atof(szContent);}
                                        else if (strcmp(szTitle, "PANEL_PCLK_MAX") == 0) {m_dPClkMax = atof(szContent);}
                                        else if (strcmp(szTitle, "PANEL_PCLK_MIN") == 0) {m_dPClkMin = atof(szContent);}

                                        else if (strcmp(szTitle, "PANEL_WIDTH") == 0) {m_nHactive = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_HEIGHT") == 0) {m_nVactive = _tcstoul(szContent, 0,10);}

                                        else if (strcmp(szTitle, "PANEL_MAX_HTOTAL") == 0) {m_nHPeriodMax = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_TYP_HTOTAL") == 0) {m_nHPeriodMid = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_TYP_HTOTAL_PAL") == 0) {m_nHPeriodMidPal = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_MIN_HTOTAL") == 0) {m_nHPeriodMin = _tcstoul(szContent, 0,10);}

                                        else if (strcmp(szTitle, "PANEL_MAX_VTOTAL") == 0) {m_nVPeriodMax = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_TYP_VTOTAL") == 0) {m_nVPeriodMid = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_TYP_VTOTAL_PAL") == 0) {m_nVPeriodMidPal = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_MIN_VTOTAL") == 0) {m_nVPeriodMin = _tcstoul(szContent, 0,10);}

                                        else if (strcmp(szTitle, "PANEL_INVERT") == 0) {m_nPanelInvert = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_LVDS_SWAP") == 0) {m_nPanelLinkSwap = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_CHANNEL_NUM") == 0) {m_nSingleDual = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_COLOR_DEPTH") == 0) {m_nPanelBit = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_LVDS_TYPE") == 0) {m_nLVDSType = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_INTERFACE") == 0) {m_nInterFace = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_HVSYNC_EN") == 0) {m_nHVSyncEnable = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_HSYNC_POLARITY") == 0) {m_nHSyncPolarity = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_VSYNC_POLARITY") == 0) {m_nVSyncPolarity = _tcstoul(szContent, 0,10);}
                                        //====Panel Setting======
                                        //60HZ
                                        else if (strcmp(szTitle, "PANEL_PLL_REFDIV_60HZ") == 0) {m_nrefdiv[FR_60HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_PLL_NDIV_60HZ") == 0) {m_nndiv[FR_60HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_PLL_TXDIV_60HZ") == 0) {m_ntxdiv[FR_60HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_PLL_FDDIV_60HZ") == 0) {m_nfddiv[FR_60HZ] = _tcstoul(szContent, 0,10);}

                                        else if (strcmp(szTitle, "PANEL_HSYNC_START_60HZ") == 0) {m_nPHSstart[FR_60HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_HSYNC_END_60HZ") == 0) {m_nPHSend[FR_60HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_HVALID_START_60HZ") == 0) {m_nPHDstart[FR_60HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_HVALID_END_60HZ") == 0) {m_nPHDend[FR_60HZ] = _tcstoul(szContent, 0,10);}

                                        else if (strcmp(szTitle, "PANEL_VSYNC_START_60HZ") == 0) {m_nPVSstart[FR_60HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_VSYNC_END_60HZ") == 0) {m_nPVSend[FR_60HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_VVALID_START_60HZ") == 0) {m_nPVDstart[FR_60HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_VVALID_END_60HZ") == 0) {m_nPVDend[FR_60HZ] = _tcstoul(szContent, 0,10);}

                                        else if (strcmp(szTitle, "PANEL_HTOTAL_60HZ") == 0) {m_nPHend[FR_60HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_VTOTAL_60HZ") == 0) {m_nPVend[FR_60HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_MAX_VTOTAL_60HZ") == 0) {m_nVtotalMax[FR_60HZ] = _tcstoul(szContent, 0,10);}
                                        //50HZ
                                        else if (strcmp(szTitle, "PANEL_PLL_REFDIV_50HZ") == 0) {m_nrefdiv[FR_50HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_PLL_NDIV_50HZ") == 0) {m_nndiv[FR_50HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_PLL_TXDIV_50HZ") == 0) {m_ntxdiv[FR_50HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_PLL_FDDIV_50HZ") == 0) {m_nfddiv[FR_50HZ] = _tcstoul(szContent, 0,10);}

                                        else if (strcmp(szTitle, "PANEL_HSYNC_START_50HZ") == 0) {m_nPHSstart[FR_50HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_HSYNC_END_50HZ") == 0) {m_nPHSend[FR_50HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_HVALID_START_50HZ") == 0) {m_nPHDstart[FR_50HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_HVALID_END_50HZ") == 0) {m_nPHDend[FR_50HZ] = _tcstoul(szContent, 0,10);}

                                        else if (strcmp(szTitle, "PANEL_VSYNC_START_50HZ") == 0) {m_nPVSstart[FR_50HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_VSYNC_END_50HZ") == 0) {m_nPVSend[FR_50HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_VVALID_START_50HZ") == 0) {m_nPVDstart[FR_50HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_VVALID_END_50HZ") == 0) {m_nPVDend[FR_50HZ] = _tcstoul(szContent, 0,10);}

                                        else if (strcmp(szTitle, "PANEL_HTOTAL_50HZ") == 0) {m_nPHend[FR_50HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_VTOTAL_50HZ") == 0) {m_nPVend[FR_50HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_MAX_VTOTAL_50HZ") == 0) {m_nVtotalMax[FR_50HZ] = _tcstoul(szContent, 0,10);}
                                        //48HZ
                                        else if (strcmp(szTitle, "PANEL_PLL_REFDIV_48HZ") == 0) {m_nrefdiv[FR_48HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_PLL_NDIV_48HZ") == 0) {m_nndiv[FR_48HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_PLL_TXDIV_48HZ") == 0) {m_ntxdiv[FR_48HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_PLL_FDDIV_48HZ") == 0) {m_nfddiv[FR_48HZ] = _tcstoul(szContent, 0,10);}

                                        else if (strcmp(szTitle, "PANEL_HSYNC_START_48HZ") == 0) {m_nPHSstart[FR_48HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_HSYNC_END_48HZ") == 0) {m_nPHSend[FR_48HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_HVALID_START_48HZ") == 0) {m_nPHDstart[FR_48HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_HVALID_END_48HZ") == 0) {m_nPHDend[FR_48HZ] = _tcstoul(szContent, 0,10);}

                                        else if (strcmp(szTitle, "PANEL_VSYNC_START_48HZ") == 0) {m_nPVSstart[FR_48HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_VSYNC_END_48HZ") == 0) {m_nPVSend[FR_48HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_VVALID_START_48HZ") == 0) {m_nPVDstart[FR_48HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_VVALID_END_48HZ") == 0) {m_nPVDend[FR_48HZ] = _tcstoul(szContent, 0,10);}

                                        else if (strcmp(szTitle, "PANEL_HTOTAL_48HZ") == 0) {m_nPHend[FR_48HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_VTOTAL_48HZ") == 0) {m_nPVend[FR_48HZ] = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_MAX_VTOTAL_48HZ") == 0) {m_nVtotalMax[FR_48HZ] = _tcstoul(szContent, 0,10);}
                                        //====PWM Setting======
                                        else if (strcmp(szTitle, "PANEL_PWM_FREQ") == 0) {m_dBLPWMFBase = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_BL_INVERT") == 0) {m_nBLOrder = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_PWM_REF_VSYNC") == 0) {m_bPWMRefVSync = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_PWM_SRC") == 0) {m_nPWMSource = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_PWM_DUTY_MIN") == 0) {m_dPWMRatioMin = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "PANEL_PWM_DUTY_MAX") == 0) {m_dPWMRatioMax = _tcstoul(szContent, 0,10);}
                                        //====Background color of Logo======
                                        else if (strcmp(szTitle, "LOGO_COLOR_RED") == 0) {nLogoBGR = _tcstoul(szContent, 0,10); bGetLogoColor=TRUE;}
                                        else if (strcmp(szTitle, "LOGO_COLOR_GREEN") == 0) {nLogoBGG = _tcstoul(szContent, 0,10); bGetLogoColor=TRUE;}
                                        else if (strcmp(szTitle, "LOGO_COLOR_BLUE") == 0) {nLogoBGB = _tcstoul(szContent, 0,10); bGetLogoColor=TRUE;}

                                        //====LVDS MAPPING======
                                        else if (strcmp(szTitle, "BOARD_LVDS_SWAP") == 0) {m_nLVDSLinkSwap = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "LVDS_EVEN_0") == 0)
                                        {
                                                if(m_nLVDSLinkSwap)
                                                        m_nLVDSMapPin[1][0] = _tcstoul(szContent, 0,10);
                                                else
                                                        m_nLVDSMapPin[0][0] = _tcstoul(szContent, 0,10);
                                        }
                                        else if (strcmp(szTitle, "LVDS_EVEN_1") == 0)
                                        {
                                                if(m_nLVDSLinkSwap)
                                                        m_nLVDSMapPin[1][1] = _tcstoul(szContent, 0,10);
                                                else
                                                        m_nLVDSMapPin[0][1] = _tcstoul(szContent, 0,10);
                                        }
                                        else if (strcmp(szTitle, "LVDS_EVEN_2") == 0)
                                        {
                                                if(m_nLVDSLinkSwap)
                                                        m_nLVDSMapPin[1][2] = _tcstoul(szContent, 0,10);
                                                else
                                                        m_nLVDSMapPin[0][2] = _tcstoul(szContent, 0,10);
                                        }
                                        else if (strcmp(szTitle, "LVDS_EVEN_3") == 0)
                                        {
                                                if(m_nLVDSLinkSwap)
                                                        m_nLVDSMapPin[1][3] = _tcstoul(szContent, 0,10);
                                                else
                                                        m_nLVDSMapPin[0][3] = _tcstoul(szContent, 0,10);
                                        }
                                        else if (strcmp(szTitle, "LVDS_EVEN_4") == 0)
                                        {
                                                if(m_nLVDSLinkSwap)
                                                        m_nLVDSMapPin[1][4] = _tcstoul(szContent, 0,10);
                                                else
                                                        m_nLVDSMapPin[0][4] = _tcstoul(szContent, 0,10);
                                        }
                                        else if (strcmp(szTitle, "LVDS_EVEN_5") == 0)
                                        {
                                                if(m_nLVDSLinkSwap)
                                                        m_nLVDSMapPin[1][5] = _tcstoul(szContent, 0,10);
                                                else
                                                        m_nLVDSMapPin[0][5] = _tcstoul(szContent, 0,10);
                                        }
                                        else if (strcmp(szTitle, "LVDS_EVEN_6") == 0)
                                        {
                                                if(m_nLVDSLinkSwap)
                                                        m_nLVDSMapPin[1][6] = _tcstoul(szContent, 0,10);
                                                else
                                                        m_nLVDSMapPin[0][6] = _tcstoul(szContent, 0,10);
                                        }
                                        else if (strcmp(szTitle, "LVDS_ODD_0") == 0)
                                        {
                                                if(m_nLVDSLinkSwap)
                                                        m_nLVDSMapPin[0][0] = _tcstoul(szContent, 0,10);
                                                else
                                                        m_nLVDSMapPin[1][0] = _tcstoul(szContent, 0,10);
                                        }
                                        else if (strcmp(szTitle, "LVDS_ODD_1") == 0)
                                        {
                                                if(m_nLVDSLinkSwap)
                                                        m_nLVDSMapPin[0][1] = _tcstoul(szContent, 0,10);
                                                else
                                                        m_nLVDSMapPin[1][1] = _tcstoul(szContent, 0,10);
                                        }
                                        else if (strcmp(szTitle, "LVDS_ODD_2") == 0)
                                        {
                                                if(m_nLVDSLinkSwap)
                                                        m_nLVDSMapPin[0][2] = _tcstoul(szContent, 0,10);
                                                else
                                                        m_nLVDSMapPin[1][2] = _tcstoul(szContent, 0,10);
                                        }
                                        else if (strcmp(szTitle, "LVDS_ODD_3") == 0)
                                        {
                                                if(m_nLVDSLinkSwap)
                                                        m_nLVDSMapPin[0][3] = _tcstoul(szContent, 0,10);
                                                else
                                                        m_nLVDSMapPin[1][3] = _tcstoul(szContent, 0,10);
                                        }
                                        else if (strcmp(szTitle, "LVDS_ODD_4") == 0)
                                        {
                                                if(m_nLVDSLinkSwap)
                                                        m_nLVDSMapPin[0][4] = _tcstoul(szContent, 0,10);
                                                else
                                                        m_nLVDSMapPin[1][4] = _tcstoul(szContent, 0,10);
                                        }
                                        else if (strcmp(szTitle, "LVDS_ODD_5") == 0)
                                        {
                                                if(m_nLVDSLinkSwap)
                                                        m_nLVDSMapPin[0][5] = _tcstoul(szContent, 0,10);
                                                else
                                                        m_nLVDSMapPin[1][5] = _tcstoul(szContent, 0,10);
                                        }
                                        else if (strcmp(szTitle, "LVDS_ODD_6") == 0)
                                        {
                                                if(m_nLVDSLinkSwap)
                                                        m_nLVDSMapPin[0][6] = _tcstoul(szContent, 0,10);
                                                else
                                                        m_nLVDSMapPin[1][6] = _tcstoul(szContent, 0,10);
                                        }
                                        else if (strcmp(szTitle, "LVDS_TX_CLK_SWING") == 0) {m_nTXClockSwing = _tcstoul(szContent, 0,10);}
                                        else if (strcmp(szTitle, "LVDS_TX_SWING") == 0) {m_nTXSwing = _tcstoul(szContent, 0,10);}
										else if (strcmp(szTitle, "DYNAMICBACKLIGHT_OSD_MIN") == 0) {m_nDynBacklight_Min = _tcstoul(szContent, 0,10);}
										else if (strcmp(szTitle, "DYNAMICBACKLIGHT_OSD_MAX") == 0) {m_nDynBacklight_Max = _tcstoul(szContent, 0,10);}
										else if (strcmp(szTitle, "DYNAMICBACKLIGHT_OSD_NORMAL") == 0) {m_nDynBacklight_Normal = _tcstoul(szContent, 0,10);}
                                }
                                else if(strcmp(szdefine, "#include") == 0)
                                {
                                        m_LvdsSet[LVDS_INCLUDE_PATH].szValue = szTitle;
                                }
                        }
                }
                for (i = FR_48HZ; i < FR_120HZ; i++)
                {
                        if((m_nPHend[i] == 0 )&& (m_nPVend[i] == 0))
                        {
                                if(i == FR_60HZ)
                                        m_bAddFrameLock60=FALSE;
                                else if(i == FR_50HZ)
                                        m_bAddFrameLock50=FALSE;
                                else
                                        m_bAddFrameLock48=SUPPORT_24in_50out;
                        }
                        else
                        {
                                m_nHtotal[i]=(((m_nPHend[i])*2)/m_nSingleDual);
                                m_nVtotal[i]=m_nPVend[i];
                                m_nPHDstart[i] =(m_nPHDstart[i]*2)/m_nSingleDual;
                                m_nPHSend[i] =(m_nPHSend[i]*2)/m_nSingleDual;
                                m_nPHDend[i] =(m_nPHDstart[i]+(m_nHactive/m_nSingleDual));

                                m_nPVendMax[i]=m_nVtotalMax[i]-1;
                                m_bLimitVtotal[i] = TRUE;

                                // m_nFmain[i] = m_nndiv[i]+1;
                        }
                }
              //  if (!bFindFixFrameLock50)
             //   {
            //            bFindFixFrameLock50 = TRUE;
                       // m_bFixFrameLock = FALSE;
                        // m_nSSCEnable[FR_50HZ] = (int)((m_nPVend[FR_50HZ] & 0x10000000) >> 28);
                       // m_nSSCType[FR_50HZ] = (int)((m_nPVend[FR_50HZ] & 0x20000000) >> 29);
                       // m_nf_div[FR_50HZ] = ((int)((double)(((m_nPVend[FR_50HZ] & 0x00007fff) << 1) + ((m_nPVend[FR_50HZ] & 0x08000000) >> 27))*2000000/m_nFmain[FR_50HZ]/32768+100)/500);
           //     }
          //      else
         //       {
         //               bFindFixFrameLock48 = TRUE;
                         //m_nSSCEnable[FR_48HZ] = (int)((m_nPVend[FR_48HZ] & 0x10000000) >> 28);
                       // m_nSSCType[FR_48HZ] = (int)((m_nPVend[FR_48HZ] & 0x20000000) >> 29);
                       // m_nf_div[FR_48HZ] = ((int)((double)(((m_nPVend[FR_48HZ] & 0x00007fff) << 1) + ((m_nPVend[FR_48HZ] & 0x08000000) >> 27))*2000000/m_nFmain[FR_48HZ]/32768+100)/500);
       //         }
                // LVDS
                //m_bAddFrameLock50 = bFindFixFrameLock50;
               // m_bAddFrameLock48 = bFindFixFrameLock48;
                if (!m_bAddFrameLock50) m_bAddFrameLock48=SUPPORT_24in_50out;

                //m_nHactive = (m_nPHDend[FR_60HZ]-m_nPHDstart[FR_60HZ])*2;
                //m_nVactive = m_nPVDend[FR_60HZ]-m_nPVDstart[FR_60HZ];
                m_nHblank[m_nFrmRateMode] = m_nSingleDual*m_nHtotal[m_nFrmRateMode]-m_nHactive;
                m_nVblank[m_nFrmRateMode] = m_nVtotal[m_nFrmRateMode]-m_nVactive;

                // Set Logo
                if(bGetLogoColor)
                {
                        m_colorLogoBG = (nLogoBGB << 16)+(nLogoBGG << 8)+nLogoBGR;
                }
		
			TRACE("display end=%d",m_nPVDend[FR_60HZ]);
			CalcVerifyAndChecker();
			fclose(pFileINI);
			Calc();
			UpdateItemUI();
        }
		else
			AfxMessageBox("Open Panelset File Failed! Please don't use the chinese file name");
}

void CreateBitmapInfoStruct(HBITMAP hBmp, PBITMAPINFO &pbmi)
{
        BITMAP bmp;
        //PBITMAPINFO pbmi;
        WORD cClrBits;

        // Retrieve the bitmap color format, width, and height.
        GetObject(hBmp, sizeof(BITMAP), (LPSTR)&bmp);

        // Convert the color format to a count of bits.
        cClrBits = (WORD)(bmp.bmPlanes * bmp.bmBitsPixel);
        if (cClrBits == 1)
                cClrBits = 1;
        else if (cClrBits <= 4)
                cClrBits = 4;
        else if (cClrBits <= 8)
                cClrBits = 8;
        else if (cClrBits <= 16)
                cClrBits = 16;
        else if (cClrBits <= 24)
                cClrBits = 24;
        else cClrBits = 32;

        // Allocate memory for the BITMAPINFO structure. (This structure
        // contains a BITMAPINFOHEADER structure and an array of RGBQUAD
        // data structures.)

        if (cClrBits != 24)
                pbmi = (PBITMAPINFO) (new BYTE[sizeof(BITMAPINFOHEADER) + sizeof(RGBQUAD) * (1 << cClrBits)]);
        //  		pbmi = (PBITMAPINFO) LocalAlloc(LPTR,
        //  		sizeof(BITMAPINFOHEADER) +
        //  		sizeof(RGBQUAD) * (1 << cClrBits));
        // There is no RGBQUAD array for the 24-bit-per-pixel format.
        else
                pbmi = (PBITMAPINFO) (new BYTE[sizeof(BITMAPINFOHEADER)]);
        // 		pbmi = (PBITMAPINFO) LocalAlloc(LPTR,
        // 		sizeof(BITMAPINFOHEADER));
        // Initialize the fields in the BITMAPINFO structure.

        pbmi-> bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        pbmi-> bmiHeader.biWidth = bmp.bmWidth;
        pbmi-> bmiHeader.biHeight = bmp.bmHeight;
        pbmi-> bmiHeader.biPlanes = bmp.bmPlanes;
        pbmi-> bmiHeader.biBitCount = bmp.bmBitsPixel;
        if (cClrBits < 24)
                pbmi-> bmiHeader.biClrUsed = (1 <<cClrBits);

        // If the bitmap is not compressed, set the BI_RGB flag.
        pbmi-> bmiHeader.biCompression = BI_RGB;

        // Compute the number of bytes in the array of color
        // indices and store the result in biSizeImage.
        // For Windows NT, the width must be DWORD aligned unless
        // the bitmap is RLE compressed. This example shows this.
        // For Windows 95/98/Me, the width must be WORD aligned unless the
        // bitmap is RLE compressed.
        pbmi-> bmiHeader.biSizeImage = ((pbmi-> bmiHeader.biWidth * cClrBits +31) & ~31) /8
        * pbmi-> bmiHeader.biHeight;
        // Set biClrImportant to 0, indicating that all of the
        // device colors are important.
        pbmi-> bmiHeader.biClrImportant = 0;
        //return pbmi;
}

int CPanelSetDlg::Image2Bin(char *szFileIn, char *szFileOut, int* pnWidth)
{
        FILE *fout;
        fout=fopen(szFileOut,"wb");

        if (fout == NULL)
        {
                fclose(fout);
                AfxMessageBox("Open file fail!!");
                return FALSE;
        }

        BOOL bResult = FALSE;
        /////////////// string to wchar /////////////
        DWORD dwNum = MultiByteToWideChar(CP_ACP, 0, szFileIn, -1, NULL, 0);

        wchar_t *pwText;
        pwText = new wchar_t[dwNum];
        MultiByteToWideChar (CP_ACP, 0, szFileIn, -1, pwText, dwNum);
        /////////////////////////////////////////////

        HDC hDC = ::GetDC(m_hWnd);
        Bitmap bitmap(pwText);
        Color backColor(0, 0, 0, 0);
        HBITMAP HBitmap;

        if (!bitmap.GetHBITMAP(backColor, &HBitmap))
        {
                LPBITMAPINFOHEADER pbih;  // bitmap info-header
                LPBYTE lpBits;

                LPBITMAPINFO pbi;
                CreateBitmapInfoStruct(HBitmap, pbi);
                pbih = (LPBITMAPINFOHEADER) pbi;
                pbih->biBitCount = 24;
                lpBits = new BYTE[pbih->biSizeImage];
                if(lpBits)
                {
                        if (GetDIBits(hDC, HBitmap, 0, bitmap.GetHeight(), lpBits,  pbi, DIB_RGB_COLORS))
                        {
                                int i;
                                int width,height;
                                int outwidth,align_offset;

                                int line_length_pad;
                                int line_length_full;
                                unsigned char READLINE[12288],ZERO[256];

                                for(i=0;i<256;i++)
                                {
                                        ZERO[i]=0;
                                        if((i%3)==0) ZERO[i]=0xff;
                                }

                                width = pbih->biWidth;
                                height = pbih->biHeight;
                                if (pnWidth) *pnWidth = width;


                                //<======================== Read Data ================================>
                                //< (GBR)(GBR)(GBR)..........................>
                                //< (RBG)(RBG)............................>
                                //<===================================================================>

                                outwidth=(((width*3)+255)/256)*256;

                                if((width*3)%4)
                                        line_length_pad=(4-((width*3)%4));
                                else
                                        line_length_pad=0;

                                line_length_full = line_length_pad+(width*3);
                                align_offset=outwidth-width*3-line_length_pad;

                                for(i=height-1;i>=0;i--)
                                {
                                        memcpy(READLINE, lpBits+line_length_full*i, line_length_full);

                                        int j;
                                        unsigned char G,B,R;
                                        //======Transfer GBR to RBG============
                                        for(j=0;j<width;j++)
                                        {
                                                int p;
                                                B=READLINE[j*3];
                                                G=READLINE[j*3+1];
                                                R=READLINE[j*3+2];

                                                READLINE[j*3]=R;
                                                READLINE[j*3+1]=B;
                                                READLINE[j*3+2]=G;
                                                if(j==width-1)
                                                {
                                                        for(p=0;p<line_length_pad;p++)
                                                        {
                                                                READLINE[j*3+3+p]=0;
                                                        }
                                                }
                                        }
                                        fwrite(READLINE, sizeof( char ), line_length_full, fout);
                                        fwrite(ZERO, sizeof( char ), align_offset, fout);
                                }
                                bResult = TRUE;
                        }
                        else
                        {
                                TCHAR szText[256];
                                sprintf(szText, _T("File : %s can't open!!"), strrchr(szFileIn, '\\')+1);
                                AfxMessageBox(szText);
                        }
                }
                else
                {
                        AfxMessageBox("memory not enough");
                }
                delete [] lpBits;
                delete [] pbi;
        }
        // 	else
        // 	{
        // 		TCHAR szText[256];
        // 		sprintf(szText, _T("File : %s is not suppoted format!!"), strrchr(szFileIn, '\\')+1);
        // 		AfxMessageBox(szText);
        // 	}

        DeleteObject(HBitmap);
        delete [] pwText;
        ::ReleaseDC(m_hWnd, hDC);
        fclose(fout);
        return bResult;
}

int CPanelSetDlg::BMP2Bin(char *szFileIn, char *szFileOut)
{
        unsigned char BMPFILEHEADER[14],BMPINFOSIZE[4],WIDTH[4],HEIGHT[4];
        FILE *fin,*fout;
        int numread,i,dataoffset,fseekresult;
        int width,height,size;
        int outwidth,align_offset;
        int icolor;
        //int line_offset;
        int line_length_pad;
        unsigned char READLINE[12288],ZERO[12288];
        unsigned char MYWORD[2];
        int fin_index,fout_index;

        fout_index=0;
        for(i=0;i<12288;i++)
        {
                ZERO[i]=0;
                if((i%3)==0) ZERO[i]=0xff;
        }

        //line_offset=0;

        fin=fopen(szFileIn,"rb");
        fout=fopen(szFileOut,"wb");

        //foutARGB=fopen(argv[3],"w+");
        if (fin == NULL || fout == NULL)
        {
                fclose(fin);
                fclose(fout);
                AfxMessageBox("Open file fail!!");
        }
        fseekresult=fseek( fin, 0, SEEK_SET);
        numread = fread( BMPFILEHEADER, sizeof( char ), 14, fin );
        if(numread!=14)
        {
                AfxMessageBox("Error:read file header error!!\n");
                fclose(fout);
                fclose(fin);
                return 0;
        }
        if((BMPFILEHEADER[0]!=0x42)||(BMPFILEHEADER[1]!=0x4d))
        {
                AfxMessageBox("Error:Not BMP File!!");
                fclose(fout);
                fclose(fin);
                return 0;
        }

        //<=============================Process Header======================>
        //< Just capture what we need...									>
        //< DataOffSet:														>
        //< Width:															>
        //< Height:															>
        //<=================================================================>

        //for(i=0;i<14;i++)
        //	printf("0x%02x ",(char)BMPFILEHEADER[i]);
        //printf("\n");

        dataoffset=(((BMPFILEHEADER[13]<<8)+BMPFILEHEADER[12])<<16)+(BMPFILEHEADER[11]<<8)+BMPFILEHEADER[10];

        //printf("dataoffset=%d\n",dataoffset);
        fseekresult=fseek( fin, 14, SEEK_SET);
        numread =fread( BMPINFOSIZE, sizeof( char ), 4, fin );
        if(numread!=4)
        {
                AfxMessageBox("Error:read BMP Info Header error!!");
                fclose(fout);
                fclose(fin);
                return 0;
        }
        //fgets( BMPINFOSIZE,  4, fin );
        size=(((BMPINFOSIZE[3]<<8)+BMPINFOSIZE[2])<<16)+(BMPINFOSIZE[1]<<8)+BMPINFOSIZE[0];

        fseekresult=fseek( fin, 18, SEEK_SET);
        numread=fread( WIDTH, sizeof( char ), 4, fin );

        if(numread!=4)
        {
                AfxMessageBox("Error:read BMP Info Header error!!");
                fclose(fout);
                fclose(fin);
                return 0;
        }
        width=(((WIDTH[3]<<8)+WIDTH[2])<<16)+(WIDTH[1]<<8)+WIDTH[0];
        fseekresult=fseek( fin, 22, SEEK_SET);
        numread=fread( HEIGHT, sizeof( char ), 4, fin );
        if(numread!=4)
        {
                AfxMessageBox("Error:read BMP Info Header error!!");
                fclose(fout);
                fclose(fin);
                return 0;
        }
        height=(((HEIGHT[3]<<8)+HEIGHT[2])<<16)+(HEIGHT[1]<<8)+HEIGHT[0];
        printf("Input BMP width=%d,height=%d\n",width,height);
        fseekresult=fseek( fin, 28, SEEK_SET);
        fread( MYWORD, sizeof( char ), 2, fin );
        icolor=(MYWORD[1]<<8)+MYWORD[0];
        printf("icolor=%d\n",icolor);
        //<======================== Read Data ================================>
        //< (GBR)(GBR)(GBR)..........................>
        //< (RBG)(RBG)............................>
        //<===================================================================>

        outwidth=(((width*3)+255)/256)*256;
        //outwidth=line_offset*256;

        if((width*3)%4)
                line_length_pad=(4-((width*3)%4));
        else
                line_length_pad=0;

        printf("line_length_pad=%d\n",line_length_pad);
        fin_index=dataoffset+(height-1)*width*3+(height-1)*line_length_pad;
        align_offset=outwidth-width*3-line_length_pad;
        printf("align_offset=%d,outwidth=%d\n",align_offset,outwidth);
        //	for(i=height-1;i>0;i--)
        for(i=0;i<height;i++)
        {
                //printf("line %d\n",i);
                //printf("offset(fin_index):0x%x\n",fin_index);
                fseekresult=fseek( fin, fin_index, SEEK_SET);

                numread=fread( READLINE, sizeof( char ),(line_length_pad+(width*3)) , fin );
                if(numread!=line_length_pad+(width*3))
                {
                        //printf("fseekresult=%d numread should be %d,but is %d\n",fseekresult,line_length_pad+(width*3),numread);
                        fseekresult=fseek( fin, fin_index, SEEK_SET);
                        numread=fread( READLINE, sizeof( char ),( line_length_pad+(width*3)), fin );

                        if(numread!=line_length_pad+(width*3))
                        {
                                if ( ferror( fin ) )
                                        printf( "rs:file Read error\n" );
                                else
                                        printf("rs:not ferror\n");

                                if ( feof( fin ) )
                                        printf( "rs:file end\n" );
                                else
                                        printf("rs:not feof\n");

                                AfxMessageBox("Error:read RGB row data failed!");
                                printf("numread should be %d,but is %d\n",line_length_pad+(width*3),numread);
                                fclose(fout);
                                fclose(fin);
                                return 0;
                        }
                }

                int j;
                unsigned char G,B,R;
                //======Transfer GBR to RBG============
                for(j=0;j<width;j++)
                {
                        //printf("j=%d,SRC(%02x,%02x,%02x)",j,READLINE[j*3],READLINE[j*3+1],READLINE[j*3+2]);
                        int p;
                        B=READLINE[j*3];
                        G=READLINE[j*3+1];
                        R=READLINE[j*3+2];

                        READLINE[j*3]=R;
                        READLINE[j*3+1]=B;
                        READLINE[j*3+2]=G;
                        //printf("j=%d,DES(%02x,%02x,%02x)\n",j,READLINE[j*3],READLINE[j*3+1],READLINE[j*3+2]);
                        if(j==width-1)
                        {
                                for(p=0;p<line_length_pad;p++)
                                {
                                        READLINE[j*3+3+p]=0;
                                }
                        }
                }

                fseekresult=fseek( fout, fout_index, SEEK_SET);
                fwrite(READLINE, sizeof( char ), line_length_pad+width*3, fout);
                fout_index+=line_length_pad+width*3;
                fseekresult=fseek( fout, fout_index, SEEK_SET);
                fwrite(ZERO, sizeof( char ), align_offset, fout);
                //printf("write 0x%3x bytes",align_offset+width*3);
                fout_index+=align_offset;
                fin_index-=line_length_pad+width*3;
                //printf("fout_index: 0x%3x ,fin_index:%d=0x%08x\n",fout_index,fin_index,fin_index);
        }
        fclose(fout);
        fclose(fin);
        return 1;
}

void CPanelSetDlg::SyncChipSetAfterTVConnect()
{

        Calc();
        UpdateItemUI();

        m_bNeedConnectReset = FALSE;
}

bool CPanelSetDlg::CheckClock()
{
        char szText[1024];
        BOOL bTrgPClk = FALSE, bTrgVMax = FALSE, bTrgFv = FALSE, bTrgFvMin = FALSE;

        char szPClk[256] = "", szVMax[256] = "", szFv[256] = "", szFvMin[256] = "";
        if ((!m_bPClkCheck[FR_48HZ]&&m_bAddFrameLock48 == SUPPORT_24in_48out) || (!m_bPClkCheck[FR_50HZ]&&m_bAddFrameLock50) || !m_bPClkCheck[FR_60HZ])
        {
                bTrgPClk = TRUE;
                sprintf(szPClk, "Detect Pixel Clock is not safe:%s%s%s\n",
                        m_bAddFrameLock48 == SUPPORT_24in_48out?(m_bPClkCheck[FR_48HZ]?"\n48Hz : OK":"\n48Hz : NG"):"",
                        m_bAddFrameLock50?(m_bPClkCheck[FR_50HZ]?"\n50Hz : OK":"\n50Hz : NG"):"",
                        m_bPClkCheck[FR_60HZ]?"\n60Hz : OK":"\n60Hz : NG");
        }

        if ((!m_bVTotalMaxCheck[FR_48HZ]&&m_bAddFrameLock48 == SUPPORT_24in_48out) || (!m_bVTotalMaxCheck[FR_50HZ]&&m_bAddFrameLock50) || !m_bVTotalMaxCheck[FR_60HZ])
        {
                bTrgVMax = TRUE;
                sprintf(szVMax, "Detect VTotal Max is out of range:%s%s%s\n",
                        m_bAddFrameLock48 == SUPPORT_24in_48out?(m_bVTotalMaxCheck[FR_48HZ]?"\n48Hz : OK":"\n48Hz : NG"):"",
                        m_bAddFrameLock50?(m_bVTotalMaxCheck[FR_50HZ]?"\n50Hz : OK":"\n50Hz : NG"):"",
                        m_bVTotalMaxCheck[FR_60HZ]?"\n60Hz : OK":"\n60Hz : NG");
        }

        char szLevel[3][32] =  { "dangerous", "margin", "good" };

        if ( (m_bAddFrameLock48 == SUPPORT_24in_48out && m_nFvCheck[FR_48HZ] != LV_GOOD) || (m_bAddFrameLock50 && m_nFvCheck[FR_50HZ] != LV_GOOD) || (m_nFvCheck[FR_60HZ] != LV_GOOD))
        {
                bTrgFv = TRUE;
                sprintf(szFv, "Detect Max Fv is not safe:%s%s%s%s%s%s\n",
                        m_bAddFrameLock48 == SUPPORT_24in_48out?"\n48Hz : ":"",
                        m_bAddFrameLock48 == SUPPORT_24in_48out?szLevel[m_nFvCheck[FR_48HZ]]:"",
                        m_bAddFrameLock50?"\n50Hz : ":"",
                        m_bAddFrameLock50?szLevel[m_nFvCheck[FR_50HZ]]:"",
                        "\n60Hz : ",
                        szLevel[m_nFvCheck[FR_60HZ]]);
        }

        if ( (m_bAddFrameLock48 == SUPPORT_24in_48out && m_nFvMinCheck[FR_48HZ] != LV_GOOD) || (m_bAddFrameLock50 && m_nFvMinCheck[FR_50HZ] != LV_GOOD) || (m_nFvMinCheck[FR_60HZ] != LV_GOOD))
        {
                bTrgFvMin = TRUE;
                sprintf(szFvMin, "Detect Min Fv is not safe:%s%s%s%s%s%s\n",
                        m_bAddFrameLock48 == SUPPORT_24in_48out?"\n48Hz : ":"",
                        m_bAddFrameLock48 == SUPPORT_24in_48out?szLevel[m_nFvMinCheck[FR_48HZ]]:"",
                        m_bAddFrameLock50?"\n50Hz : ":"",
                        m_bAddFrameLock50?szLevel[m_nFvMinCheck[FR_50HZ]]:"",
                        "\n60Hz : ",
                        szLevel[m_nFvMinCheck[FR_60HZ]]);
        }

        if (bTrgPClk || bTrgVMax || bTrgFv || bTrgFvMin)
        {
                sprintf(szText, "%s%s%s%sDo you want save anyway?", bTrgPClk?szPClk:"", bTrgVMax?szVMax:"", bTrgFv?szFv:"", bTrgFvMin?szFvMin:"");
                if (IDOK != MessageBox(szText, "Warrning!!", MB_OKCANCEL|MB_ICONWARNING))
                        return FALSE;
                else return TRUE;
        }
        return TRUE;
}

void CPanelSetDlg::OnDestroy()
{
        CDialog::OnDestroy();

        if (m_cLogo != NULL) delete [] m_cLogo;

        if (::IsWindow(m_pPanelSetAllPLL->m_hWnd))     m_pPanelSetAllPLL->ShowWindow(SW_HIDE);
}
void CPanelSetDlg::OnSelchangeTabPanelSetTable(NMHDR* pNMHDR, LRESULT* pResult)
{
        AdjustSubTable();
        ActiveTabList(TABLE_BYCLICK);

        *pResult = 0;
}

void CPanelSetDlg::ActiveTabList(int nTable)
{
        int nCurSel = 0;
        BOOL bPanelSet = FALSE, bLogo = FALSE, bFineTune = FALSE, bLVDSMap = FALSE;

        if (nTable != TABLE_BYCLICK) m_ctrlTabTable.SetCurSel(nTable);
                nCurSel = m_ctrlTabTable.GetCurSel();

        switch (nCurSel)
        {
                case TABLE_PANEL_SETTING:
                        bPanelSet = TRUE;
                        m_nTabListSel = TABLE_PANEL_SETTING;
                        break;
                case TABLE_LOGO:
                        bLogo = TRUE;
                        m_nTabListSel = TABLE_LOGO;
                        break;
                case TABLE_BOARD_LVDS:
                        bLVDSMap = TRUE;
                        m_nTabListSel = TABLE_BOARD_LVDS;
                        break;
               case TABLE_FINE_TUNE:
//                         if (Connect)
//                         {
//                             GetFineTune();
//                             bFineTune = TRUE;
//                             m_nTabListSel = nCurSel;
//                         }
//                         else
                        {
                            AfxMessageBox("Please connect TV first.");
                            if(m_nTabListSel == TABLE_PANEL_SETTING)
                                bPanelSet = TRUE;
                            else if(m_nTabListSel == TABLE_LOGO)
                                bLogo = TRUE;
                            else if(m_nTabListSel == TABLE_BOARD_LVDS)
                                bLVDSMap = TRUE;
                            m_ctrlTabTable.SetCurSel(m_nTabListSel);
                            break;
                        }
                        //CalcSSCFineTuneSetting();
                        //UpdateFineTuneSetting();
                        break;
        }

        m_pDlgPanel.EnableWindow(bPanelSet);
        m_pDlgPanel.ShowWindow(bPanelSet?SW_SHOW:SW_HIDE);

        m_pDlgLogo.EnableWindow(bLogo);
        m_pDlgLogo.ShowWindow(bLogo?SW_SHOW:SW_HIDE);

        m_pDlgLVDS.EnableWindow(bLVDSMap);
        m_pDlgLVDS.ShowWindow(bLVDSMap?SW_SHOW:SW_HIDE);

        m_pDlgFineTune.EnableWindow(bFineTune);
        m_pDlgFineTune.ShowWindow(bFineTune?SW_SHOW:SW_HIDE);
}

void CPanelSetDlg::CalcMethodSpec()
{
        int nrefdiv, nndiv, ndiv;//, nFmain, nSDMMAX, nSDMINC;
        double dfvco, dPClk/*, dFsr*/, dCurFv;
        double dCheck = 0;
        int nFrmRate = FR_60HZ;
        double dFvcoMin = MIN_SAFE_FVCO, dFvcoMax = MAX_SAFE_FVCO;

        for (nFrmRate = FR_48HZ; nFrmRate < FR_120HZ; nFrmRate++)
        {
                dCheck = 0;
                for (nrefdiv = 0; nrefdiv < 32; nrefdiv++)
                {
                        for (nndiv = 0; nndiv < 512; nndiv++)
                        {
                                for (ndiv = 0; ndiv < 16; ndiv++)
                                {
                                        //if (ndiv < 1 || ndiv > 2) continue;
                                        if (ndiv < 1 || nrefdiv != 0) continue;
                                        dFvcoMin = Panel_GetMinSafeFVCO();
                                        dFvcoMax = Panel_GetMaxSafeFVCO();

                                        dfvco = REFCLK*(double)(nndiv+1)/(nrefdiv+1)/1000;
                                        if (dfvco >= dFvcoMin && dfvco <= dFvcoMax)
                                        {
                                                dPClk = dfvco/((ndiv+1)*7);
                                                if (dPClk >= m_dPClkMin && dPClk <= m_dPClkMax)
                                                {
                                                        if (nFrmRate == FR_60HZ)
                                                                dCurFv = dPClk*1000000/(m_nHPeriodMid*m_nVPeriodMid);
                                                        else
                                                                dCurFv = dPClk*1000000/(m_nHPeriodMidPal*m_nVPeriodMidPal);

                                                        if (dCurFv >= m_dFv[nFrmRate]*0.8 && dCurFv <= m_dFv[nFrmRate]*1.2)
                                                        {
                                                                double dValue;
                                                                if (nFrmRate == FR_60HZ)
                                                                        dValue = (abs(dCurFv-m_dFv[nFrmRate])*100+(dfvco-dFvcoMin))/pow(abs(dPClk-m_dPClkMid)*10, 0.5);
                                                                else
                                                                        dValue = (abs(dCurFv-m_dFv[nFrmRate])*100+(dfvco-dFvcoMin))/pow(abs(dPClk-m_dPClkMidPal)*10, 0.5);

                                                                if (dCheck < dValue && nrefdiv == 0)
                                                                {
                                                                        dCheck = dValue;
                                                                        m_nrefdiv[nFrmRate] = nrefdiv;
                                                                        m_nndiv[nFrmRate] = nndiv;
                                                                        m_ntxdiv[nFrmRate] = ndiv;
                                                                        m_nfddiv[nFrmRate] = (((m_ntxdiv[nFrmRate] +1)*7)-1);
                                                                }
                                                                /*		nFmain = nndiv+1;
                                                                dFsr = REFCLK;

                                                                nSDMMAX = ROUND(32768*((double)m_nf_div[nFrmRate]/2000000)*nFmain);
                                                                nSDMINC = ROUND(4*nSDMMAX*FTRI/dFsr);*/
                                                        }
                                                }
                                        }
                                }
                        }
                }
        }

        memset(m_bLimitVtotal, 0, sizeof(m_bLimitVtotal));
        int nVtotal[FR_NUM], nHtotal[FR_NUM];
        for (nFrmRate = FR_60HZ; nFrmRate >= FR_48HZ; nFrmRate--)
        {
                dfvco = REFCLK*(double)(m_nndiv[nFrmRate]+1)/(m_nrefdiv[nFrmRate]+1)/1000;
                //dPClk = dfvco/((m_ntxdiv[nFrmRate]+1)*7);
                dPClk = dfvco/(m_nfddiv[nFrmRate]+1);
                if (nFrmRate == FR_60HZ)
                        nHtotal[nFrmRate] = (int)(dPClk*1000000/m_dFv[nFrmRate]/m_nVPeriodMid);
                else
                        nHtotal[nFrmRate] = (int)(dPClk*1000000/m_dFv[nFrmRate]/m_nVPeriodMidPal);

                nHtotal[nFrmRate] = (nHtotal[nFrmRate]+1)/2*2;
                nVtotal[nFrmRate] = (int)(dPClk*1000000/(m_dFv[nFrmRate]+m_dCalcParm)/nHtotal[nFrmRate]);

                // Check V Total can't greater than 60Hz
                if (nFrmRate < FR_60HZ)
                {
                        if (nVtotal[nFrmRate] < nVtotal[FR_60HZ])
                        {
                                nVtotal[nFrmRate] = nVtotal[FR_60HZ];
                                nHtotal[nFrmRate] = (int)(dPClk*1000000/(m_dFv[nFrmRate]+m_dCalcParm)/nVtotal[nFrmRate]);
                        }
                }
        }

/*        // Calc MEMC
        dfvco = (m_bUseCustomBaseClk?m_dCustomPClk:m_dCurPClk[FR_60HZ])*(double)(m_nndiv[FR_120HZ]+1)/(m_nrefdiv[FR_120HZ]+1);
        dPClk = dfvco/((m_ntxdiv[FR_120HZ]+1)*7);
        nVtotal[FR_120HZ] = (nVtotal[FR_60HZ]+m_nVPeriodMin)/2;
        double dFvMaxTarget = 1/(1/(m_dFv[FR_60HZ]+m_dCalcParm)-1/(m_dFv[FR_60HZ]-m_dCalcParm)/2)*1.0225;
        nHtotal[FR_120HZ] = (int)(dPClk*1000000*m_nSingleDual*2/dFvMaxTarget/nVtotal[FR_120HZ]);
        nHtotal[FR_120HZ] = ((nHtotal[FR_120HZ]+1)/2)*2;
*/
        //for (int i = FR_120HZ; i >= FR_48HZ ; i--)
        for (int i = FR_60HZ; i >= FR_48HZ ; i--)
        {
                m_nHtotal[i] = nHtotal[i];
                m_nVtotal[i] = nVtotal[i];
                CalcAutoSyncPosition(i);
        }

        Calc();
        UpdateItemUI();
}

void CPanelSetDlg::CalcMethodPLL()
{
        int i;

        memset(m_bLimitVtotal, 0, sizeof(m_bLimitVtotal));
        //for (i = FR_48HZ; i <= FR_120HZ ; i++)
        for (i = FR_48HZ; i <= FR_60HZ ; i++)
        {
                m_nFrmRateMode = i;
                //	if (i < FR_120HZ)
                //	{
				
				if(m_dPClkMid-m_dPClkMin < 7)
				{
					m_nHtotal[i] = (m_nHPeriodMid+m_nHPeriodMax)/2;
					m_nVtotal[i] = (m_nVPeriodMid+m_nVPeriodMax)/2;
				}
				else
				{
					m_nHtotal[i] = m_nHPeriodMid;
					m_nVtotal[i] = m_nVPeriodMid;
				}
				
                MatchPLL();
                //	}
                //	else
                /*	{
                double dfvco = (m_bUseCustomBaseClk?m_dCustomPClk:m_dCurPClk[FR_60HZ])*(double)(m_nndiv[FR_120HZ]+1)/(m_nrefdiv[FR_120HZ]+1);
                double dPClk = dfvco/((m_ntxdiv[FR_120HZ]+1)*7);
                int nVtotal = (m_nVPeriodMid+m_nVPeriodMin)/2;
                double dFvMaxTarget = 1/(1/(m_dFv[FR_60HZ]+m_dCalcParm)-1/(m_dFv[FR_60HZ]-m_dCalcParm)/2)*1.0225;
                int nHtotal = (int)(dPClk*1000000*m_nSingleDual*2/dFvMaxTarget/nVtotal);
                nHtotal = ((nHtotal+1)/2)*2;
                m_nHtotal[FR_120HZ] = nHtotal;
                m_nVtotal[FR_120HZ] = nVtotal;
                }*/
                CalcAutoSyncPosition(i);
        }

        m_nFrmRateMode = ((CComboBox*)m_pPanelSetPanel->GetDlgItem(IDC_COMBO_FV))->GetCurSel();
        Calc();
        UpdateItemUI();
}

void CPanelSetDlg::CalcMethodSync()
{
        int nrefdiv, nndiv, ndiv;//, nFmain, nSDMMAX, nSDMINC;
        double dfvco, dPClk/*, dFsr*/, dCurFv;
        double dCheck = 0;
        int nFrmRate = FR_60HZ;
        double dFvcoMin = MIN_SAFE_FVCO, dFvcoMax = MAX_SAFE_FVCO;

        if (IDYES == AfxMessageBox("Do you want also re-calc PLL?", MB_YESNO|MB_ICONQUESTION))
        {

                for (nrefdiv = 0; nrefdiv < 32; nrefdiv++)
                {
                        for (nndiv = 0; nndiv < 512; nndiv++)
                        {
                                for (ndiv = 0; ndiv < 16; ndiv++)
                                {
                                        //if (ndiv < 1 || ndiv > 2) continue;
                                        if (ndiv < 1 || nrefdiv != 0) continue;
                                        dFvcoMin = Panel_GetMinSafeFVCO();
                                        dFvcoMax = Panel_GetMaxSafeFVCO();

                                        dfvco = REFCLK*(double)(nndiv+1)/(nrefdiv+1)/1000;

                                        if (dfvco >= dFvcoMin && dfvco <= dFvcoMax)
                                        {
                                                dPClk = dfvco/((ndiv+1)*7);
                                                if (dPClk >= m_dPClkMin && dPClk <= m_dPClkMax)
                                                {
                                                        dCurFv = dPClk*1000000/((m_nHPeriodMid+m_nHPeriodMin)/2*m_nVPeriodMid);
                                                        //dCurFv = dPClk*1000000*m_nSingleDual/((m_nHPeriodMid+m_nHPeriodMin)/2*m_nVPeriodMid);
                                                        //dCurFv = dPClk*1000000*m_nSingleDual/(m_nHPeriodMid*m_nVPeriodMid);
                                                        if (dCurFv >= m_dFv[nFrmRate]*0.8 && dCurFv <= m_dFv[nFrmRate]*1.2)
                                                        {
                                                                double dValue = (abs(dCurFv-m_dFv[nFrmRate])*100+(dfvco-dFvcoMin))/pow(abs(dPClk-m_dPClkMid)*10, 0.5);

                                                                if (dCheck < dValue && nrefdiv == 0)
                                                                {
                                                                        dCheck = dValue;
                                                                        m_nrefdiv[nFrmRate] = nrefdiv;
                                                                        m_nndiv[nFrmRate] = nndiv;
                                                                        m_ntxdiv[nFrmRate] = ndiv;
                                                                        m_nfddiv[nFrmRate] = (((m_ntxdiv[nFrmRate] +1)*7)-1);
                                                                }
                                                                /*	nFmain = nndiv+1;
                                                                dFsr = REFCLK;

                                                                nSDMMAX = ROUND(32768*((double)m_nf_div[nFrmRate]/2000000)*nFmain);
                                                                nSDMINC = ROUND(4*nSDMMAX*FTRI/dFsr);*/
                                                        }
                                                }
                                        }
                                }
                        }
                }

                m_nrefdiv[FR_48HZ] = m_nrefdiv[FR_50HZ] = m_nrefdiv[FR_60HZ] = m_nrefdiv[nFrmRate];
                m_nndiv[FR_48HZ] = m_nndiv[FR_50HZ] = m_nndiv[FR_60HZ] = m_nndiv[nFrmRate];
                m_ntxdiv[FR_48HZ] = m_ntxdiv[FR_50HZ] = m_ntxdiv[FR_60HZ] = m_ntxdiv[nFrmRate];
                m_nfddiv[FR_48HZ] = m_nfddiv[FR_50HZ] = m_nfddiv[FR_60HZ] = m_nfddiv[nFrmRate];

                if (dCheck == 0) AfxMessageBox("Can not find matched PLL! Keep the original setting!");
        }

        memset(m_bLimitVtotal, 0, sizeof(m_bLimitVtotal));
        int nVtotal[FR_NUM], nHtotal[FR_NUM], nVRange = 0, nHRange = 0, nVMargin = 0, nHMargin = 0;
        nVRange = (m_nVPeriodMax-m_nVPeriodMin)*(1-min(m_dCalcParm*1.225, 2)/10);
        nVMargin = (m_nVPeriodMax-m_nVPeriodMin)-nVRange;
        nVtotal[FR_60HZ] = m_nVPeriodMin+ nVMargin/2;
        nVtotal[FR_50HZ] = m_nVPeriodMax-nVMargin/2;
        nVtotal[FR_48HZ] = m_nVPeriodMax-nVMargin/2;
        dfvco = REFCLK*(double)(m_nndiv[nFrmRate]+1)/(m_nrefdiv[nFrmRate]+1)/1000;
        //dPClk = dfvco/((m_ntxdiv[nFrmRate]+1)*7);
        dPClk = dfvco/(m_nfddiv[nFrmRate]+1);
        nHtotal[FR_60HZ] = (int)(dPClk*1000000/(m_dFv[FR_60HZ]+1)/nVtotal[FR_60HZ]);
        if (m_bAddFrameLock48 == SUPPORT_24in_48out && m_bAddFrameLock50)
        {
                nHtotal[FR_48HZ] = (int)(dPClk*1000000/(m_dFv[FR_48HZ]-1)/nVtotal[FR_48HZ]);
                nHtotal[FR_50HZ] = (nHtotal[FR_48HZ]+nHtotal[FR_60HZ])/2/2*2;
        }
        else if (m_bAddFrameLock50)
        {
                nHtotal[FR_50HZ] = (int)(dPClk*1000000/(m_dFv[FR_50HZ]-1)/nVtotal[FR_50HZ]);
                nHtotal[FR_50HZ] = (nHtotal[FR_50HZ]+nHtotal[FR_60HZ])/2/2*2;
        }
        else
        {
                nHtotal[FR_50HZ] = m_nHPeriodMid;
        }
        if (nHtotal[FR_50HZ] > m_nHPeriodMax) nHtotal[FR_50HZ] = (m_nHPeriodMax-2)/2*2;
        else if (nHtotal[FR_50HZ] < (m_nHPeriodMin+m_nHPeriodMid)/2) nHtotal[FR_50HZ] = (m_nHPeriodMin+m_nHPeriodMid)/2;

        nHtotal[FR_50HZ] = ((nHtotal[FR_50HZ]+1)/2)*2;
        nHtotal[FR_48HZ] = nHtotal[FR_50HZ];//= nHtotal[FR_60HZ];
        nVtotal[FR_60HZ] = (int)(dPClk*1000000/(m_dFv[FR_60HZ]+m_dCalcParm)/nHtotal[FR_60HZ]);
        if (nVtotal[FR_60HZ] < m_nVPeriodMin+nVMargin/5)
        {
                nVtotal[FR_60HZ] = m_nVPeriodMin+nVMargin/5;
                nHtotal[FR_60HZ] = (int)(dPClk*1000000/(m_dFv[FR_60HZ]+m_dCalcParm)/nVtotal[FR_60HZ]);
                nHtotal[FR_60HZ] = ((nHtotal[FR_60HZ]+1)/2)*2;
                nHtotal[FR_48HZ] = nHtotal[FR_50HZ] = nHtotal[FR_60HZ];
        }
        nVtotal[FR_50HZ] = (int)(dPClk*1000000/(m_dFv[FR_50HZ]+m_dCalcParm)/nHtotal[FR_50HZ]);
        nVtotal[FR_48HZ] = (int)(dPClk*1000000/(m_dFv[FR_48HZ]+m_dCalcParm)/nHtotal[FR_48HZ]);

        // Calc MEMC
/*        dfvco = (m_bUseCustomBaseClk?m_dCustomPClk:m_dCurPClk[FR_60HZ])*(double)(m_nndiv[FR_120HZ]+1)/(m_nrefdiv[FR_120HZ]+1);
        dPClk = dfvco/((m_ntxdiv[FR_120HZ]+1)*7);
        nVtotal[FR_120HZ] = (nVtotal[FR_60HZ]+m_nVPeriodMin)/2;
        double dFvMaxTarget = 1/(1/(m_dFv[FR_60HZ]+m_dCalcParm)-1/(m_dFv[FR_60HZ]-m_dCalcParm)/2)*1.0225;
        nHtotal[FR_120HZ] = (int)(dPClk*1000000*m_nSingleDual*2/dFvMaxTarget/nVtotal[FR_120HZ]);
        nHtotal[FR_120HZ] = ((nHtotal[FR_120HZ]+1)/2)*2;
*/
        //for (int i = FR_120HZ; i >= FR_48HZ ; i--)
        for (int i = FR_60HZ; i >= FR_48HZ ; i--)
        {
                m_nHtotal[i] = nHtotal[i];
                m_nVtotal[i] = nVtotal[i];
                CalcAutoSyncPosition(i);
        }

        Calc();
        UpdateItemUI();
}


void CPanelSetDlg::CheckCalcHVtotalRange()
{
	int HTargetMin = m_nHPeriodMin+40;
	int VTargetMin = m_nVPeriodMin+15;
	int dPClk;

	for (int i = FR_60HZ; i >= FR_48HZ ; i--)
	{
		dPClk = m_nHtotal[i]*m_nVtotal[i];
		while(m_nHtotal[i] < HTargetMin)
		{
			m_nHtotal[i] = m_nHtotal[i]+5;
			m_nVtotal[i] = dPClk/m_nHtotal[i];
		}
		while(m_nVtotal[i] < VTargetMin)
		{
			m_nVtotal[i] = m_nVtotal[i]+5;
			m_nHtotal[i] = dPClk/m_nVtotal[i];
		}
	}
}


void CPanelSetDlg::CalcMethodByHVtotal(int CalCRule)
{
        int nrefdiv, nndiv, ndiv;//, nFmain, nSDMMAX, nSDMINC;
        double dfvco, dPClk/*, dFsr*/, dCurFv;
        double dCheck = 0;
        int nFrmRate = FR_60HZ;
		int bfind=FALSE;
        double dFvcoMin = MIN_SAFE_FVCO, dFvcoMax = MAX_SAFE_FVCO;

        if (IDYES == AfxMessageBox("Do you want also re-calc PLL?", MB_YESNO|MB_ICONQUESTION))
        {
				dFvcoMin = Panel_GetMinSafeFVCO();
                dFvcoMax = Panel_GetMaxSafeFVCO();

                for (nrefdiv = 0; nrefdiv < 32; nrefdiv++)
                {
						if(bfind)
							break;
                        for (nndiv = 0; nndiv < 512; nndiv++)
                        {
								if(bfind)
									break;
                                for (ndiv = 0; ndiv < 16; ndiv++)
                                {
                                        //if (ndiv < 1 || ndiv > 2) continue;
                                        if (ndiv < 1 || nrefdiv != 0) continue;
										
										dfvco = REFCLK*(double)(nndiv+1)/(nrefdiv+1)/1000;
										
                                        if (dfvco >= dFvcoMin && dfvco <= dFvcoMax)
                                        {
                                                dPClk = dfvco/((ndiv+1)*7);

                                                if (dPClk >= m_dPClkMid && dPClk <= m_dPClkMax)
                                                {
                                                        dCurFv = dPClk*1000000/((m_nHPeriodMid+m_nHPeriodMin)/2*m_nVPeriodMid);
                                                        //dCurFv = dPClk*1000000*m_nSingleDual/((m_nHPeriodMid+m_nHPeriodMin)/2*m_nVPeriodMid);
                                                        //dCurFv = dPClk*1000000*m_nSingleDual/(m_nHPeriodMid*m_nVPeriodMid);
                                                        if (dCurFv >= m_dFv[nFrmRate]*0.8 && dCurFv <= m_dFv[nFrmRate]*1.2)
                                                        {
                                                                double dValue = (abs(dCurFv-m_dFv[nFrmRate])*100+(dfvco-dFvcoMin))/pow(abs(dPClk-m_dPClkMid)*10, 0.5);

                                                                if (dCheck < dValue && nrefdiv == 0)
                                                                {
                                                                        dCheck = dValue;
                                                                        m_nrefdiv[nFrmRate] = nrefdiv;
                                                                        m_nndiv[nFrmRate] = nndiv;
                                                                        m_ntxdiv[nFrmRate] = ndiv;
                                                                        m_nfddiv[nFrmRate] = (((m_ntxdiv[nFrmRate] +1)*7)-1);
																		bfind=TRUE;
																		break;
                                                                }
                                                                /*	nFmain = nndiv+1;
                                                                dFsr = REFCLK;

                                                                nSDMMAX = ROUND(32768*((double)m_nf_div[nFrmRate]/2000000)*nFmain);
                                                                nSDMINC = ROUND(4*nSDMMAX*FTRI/dFsr);*/
                                                        }
                                                }
                                        }
                                }
                        }
                }

                m_nrefdiv[FR_48HZ] = m_nrefdiv[FR_50HZ] = m_nrefdiv[FR_60HZ] = m_nrefdiv[nFrmRate];
                m_nndiv[FR_48HZ] = m_nndiv[FR_50HZ] = m_nndiv[FR_60HZ] = m_nndiv[nFrmRate];
                m_ntxdiv[FR_48HZ] = m_ntxdiv[FR_50HZ] = m_ntxdiv[FR_60HZ] = m_ntxdiv[nFrmRate];
                m_nfddiv[FR_48HZ] = m_nfddiv[FR_50HZ] = m_nfddiv[FR_60HZ] = m_nfddiv[nFrmRate];

                if (dCheck == 0) AfxMessageBox("Can not find matched PLL! Keep the original setting!");
        }

        memset(m_bLimitVtotal, 0, sizeof(m_bLimitVtotal));
        
		int nVtotal[FR_NUM], nHtotal[FR_NUM];
		int HTargetMin = m_nHPeriodMin+10;
		int VTargetMin = m_nVPeriodMin+10;
		int TargetPClk;

        dfvco = REFCLK*(double)(m_nndiv[nFrmRate]+1)/(m_nrefdiv[nFrmRate]+1)/1000;
        dPClk = dfvco/(m_nfddiv[nFrmRate]+1);


		if(CalCRule==CalcByHTotal)
		{
			nVtotal[FR_60HZ] = m_nVPeriodMid;
			nHtotal[FR_60HZ] = (int)(dPClk*1000000/(m_dFv[FR_60HZ]+m_dCalcParm)/nVtotal[FR_60HZ]);
			
			nVtotal[FR_50HZ] = nVtotal[FR_60HZ];
			nVtotal[FR_48HZ] = nVtotal[FR_60HZ];
			nHtotal[FR_50HZ] = (int)(dPClk*1000000/(m_dFv[FR_50HZ]+m_dCalcParm)/nVtotal[FR_50HZ]);
			nHtotal[FR_48HZ] = (int)(dPClk*1000000/(m_dFv[FR_50HZ]+m_dCalcParm)/nVtotal[FR_48HZ]);

		}
		else
		{
			nHtotal[FR_60HZ] = m_nHPeriodMid;
			nVtotal[FR_60HZ] = (int)(dPClk*1000000/(m_dFv[FR_60HZ]+m_dCalcParm)/nHtotal[FR_60HZ]);
			TargetPClk = nHtotal[FR_60HZ]*nVtotal[FR_60HZ];
			while(nVtotal[FR_60HZ] < VTargetMin)
			{
				nVtotal[FR_60HZ] = nVtotal[FR_60HZ]+5;
				nHtotal[FR_60HZ] = TargetPClk/nVtotal[FR_60HZ];
			}	
			nHtotal[FR_50HZ] = nHtotal[FR_60HZ];
			nHtotal[FR_48HZ] = nHtotal[FR_60HZ];
			nVtotal[FR_50HZ] = (int)(dPClk*1000000/(m_dFv[FR_50HZ]+m_dCalcParm)/nHtotal[FR_50HZ]);
			nVtotal[FR_48HZ] = (int)(dPClk*1000000/(m_dFv[FR_48HZ]+m_dCalcParm)/nHtotal[FR_48HZ]);
		}

		nHtotal[FR_60HZ] = (nHtotal[FR_60HZ]*m_nSingleDual)/2;
		nHtotal[FR_50HZ] = (nHtotal[FR_50HZ]*m_nSingleDual)/2;
		nHtotal[FR_48HZ] = (nHtotal[FR_48HZ]*m_nSingleDual)/2;

        for (int i = FR_60HZ; i >= FR_48HZ ; i--)
        {
                m_nHtotal[i] = nHtotal[i];
                m_nVtotal[i] = nVtotal[i];

				CalcAutoSyncPosition(i);
				if(i!=FR_60HZ)
				{
					m_nPVSend[i] = m_nPVSend[FR_60HZ];
					m_nPVDstart[i] = m_nPVDstart[FR_60HZ];
					m_nPVDend[i] = m_nPVDend[FR_60HZ];

					m_nPHSend[i] = m_nPHSend[FR_60HZ];
					m_nPHDstart[i] = m_nPHDstart[FR_60HZ];
					m_nPHDend[i] = m_nPHDend[FR_60HZ];
				}
        }
		

        Calc();
        UpdateItemUI();
}

void CPanelSetDlg::CalcMethodByAuto()
{
	int m_V50HzTarget,m_H50HzTarget;
	m_V50HzTarget = ((m_nVPeriodMid*6)/5) +10;
	m_H50HzTarget = ((m_nHPeriodMid*6)/5) +10;

	if(m_nVPeriodMax > m_V50HzTarget)
		CalcMethodByHVtotal(CalcByVTotal);
	else if(m_nHPeriodMax > m_H50HzTarget)
		CalcMethodByHVtotal(CalcByHTotal);
	else
		CalcMethodPLL();
}

BOOL CPanelSetDlg::CheckSpecBasic()
{
        double dDiff = 0;
		int MinPCLK;
		CString Msg;

        dDiff = abs(m_dPClkMid-(double)(m_nHPeriodMid*m_nVPeriodMid*60)/1000000);
        if (dDiff > 1) {AfxMessageBox("Detect Spec Typ.(60) error, PClk Typ.(60) may be a (+/- 1%) variation of (H_Period*V_Period*60), please check it."); return FALSE;}
        //dDiff = abs(m_dPClkMidPal-(double)(m_nHPeriodMidPal*m_nVPeriodMidPal*50)/1000000);
        //if (dDiff > 1 && m_nCalcMethod > 1 && m_bAddFrameLock50) {AfxMessageBox("Detect Spec Typ.(50) error, PClk Typ.(50) may be a (+/- 1%) variation of (H_Period*V_Period*50), please check it."); return FALSE;}

        if (m_nHPeriodMid < m_nHPeriodMin) {AfxMessageBox("H Period Typ.(60) must bigger than Min."); return FALSE;}
        if (m_nHPeriodMid > m_nHPeriodMax) {AfxMessageBox("H Period Typ.(60) must smaller than Min."); return FALSE;}
        if (m_nVPeriodMid < m_nVPeriodMin) {AfxMessageBox("V Period Typ.(60) must bigger than Min."); return FALSE;}
        if (m_nVPeriodMid > m_nVPeriodMax) {AfxMessageBox("V Period Typ.(60) must smaller than Min."); return FALSE;}
        if (m_dPClkMid < m_dPClkMin) {AfxMessageBox("PClk Typ.(60) must bigger than Min."); return FALSE;}
        if (m_dPClkMid > m_dPClkMax) {AfxMessageBox("PClk Typ.(60) must smaller than Min."); return FALSE;}

		MinPCLK = (((m_nHactive+64)*(m_nVactive+20)*60)/m_nSingleDual)/1000000;

		if(MinPCLK>m_dPClkMid)
		{
			Msg.Format("The 60Hz %dx%d %s Panel Min PCLK is %dMhz. Please Check Spec.",m_nHactive,m_nVactive,(m_nSingleDual==1)?"Single":"Dual",MinPCLK);
			AfxMessageBox(Msg, MB_OK, 0 ); 
			return FALSE;
		}

        if (m_nCalcMethod > 1 && m_bAddFrameLock50)
        {
                if (m_nHPeriodMidPal < m_nHPeriodMin) {AfxMessageBox("H Period Typ.(50) must bigger than Min."); return FALSE;}
                if (m_nHPeriodMidPal > m_nHPeriodMax) {AfxMessageBox("H Period Typ.(50) must smaller than Min."); return FALSE;}
                if (m_nVPeriodMidPal < m_nVPeriodMin) {AfxMessageBox("V Period Typ.(50) must bigger than Min."); return FALSE;}
                if (m_nVPeriodMidPal > m_nVPeriodMax) {AfxMessageBox("V Period Typ.(50) must smaller than Min."); return FALSE;}
                if (m_dPClkMidPal < m_dPClkMin) {AfxMessageBox("PClk Typ.(50) must bigger than Min."); return FALSE;}
                if (m_dPClkMidPal > m_dPClkMax) {AfxMessageBox("PClk Typ.(50) must smaller than Min."); return FALSE;}
        }
        return TRUE;
}

void CPanelSetDlg::Set120HzDlgItem(bool bEnable)
{
        m_pPanelSetPanel->GetDlgItem(IDC_EDIT_PANEL_SET_LABEL)->EnableWindow(bEnable);
        m_pPanelSetFineTune->GetDlgItem(IDC_BTN_READ_REG)->EnableWindow(bEnable);
        //m_pPanelSetFineTune->GetDlgItem(IDC_CHECK_TUNE_PANEL)->EnableWindow(bEnable);
        m_pPanelSetPanel->GetDlgItem(IDC_COMBO_PANEL_LINK_SWAP)->EnableWindow(bEnable);

        //Set2xLockDlgItem(FALSE);

        //m_pPanelSetFineTune->GetDlgItem(IDC_CHECK_TUNE_PLL)->EnableWindow(bEnable);
        //m_pPanelSetPanel->GetDlgItem(IDC_CHECK_SSC)->EnableWindow(bEnable);
        //m_pPanelSetPanel->GetDlgItem(IDC_COMBO_SSC_TYPE)->EnableWindow(bEnable);
        //m_pPanelSetPanel->GetDlgItem(IDC_COMBO_F_DIV)->EnableWindow(bEnable);
        //m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_SSC_VERIFY)->EnableWindow(bEnable);
        //m_pPanelSetPanel->GetDlgItem(IDC_CHECK_SHOW_100HZ)->ShowWindow(bEnable?SW_HIDE:SW_SHOW);
}

/*void CPanelSetDlg::Set2xLockDlgItem(bool bEnable)
{
        m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_2X_LOCK_MIN)->EnableWindow(bEnable);
        m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_2X_LOCK_MAX)->EnableWindow(bEnable);
        m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_24_LOCK_MIN)->EnableWindow(bEnable);
        m_pPanelSetPanel->GetDlgItem(IDC_RICHEDIT_24_LOCK_MAX)->EnableWindow(bEnable);
}*/

void CPanelSetDlg::OnShowWindow(BOOL bShow, UINT nStatus)
{
        CDialog::OnShowWindow(bShow, nStatus);

        if (bShow)
        {
                if (m_bNeedConnectReset) SyncChipSetAfterTVConnect();
        }
}

BOOL PanelSetBin2INI(char* pInFile, char *pOutFile)
{
        BOOL bResult = TRUE;
        FILE *fin, *fout;
        DWORD dwValue = 0;
        char szVersionHead[] = "PanelSet_Ascii_Version";
        char szVersion[20] = "";
        char szItem[71][64] = {	"PanelHorizontalEnd", "PanelVerticalEnd",
        						"PanelHorizontalSyncStart", "PanelHorizontalSyncEnd",
        						"PanelVerticalSyncStart", "PanelVerticalSyncEnd", "PanelVerticalMaxEnd", "",
        						"PanelHorizontalDisplayStart", "PanelVerticalDisplayStart",
        						"PanelHorizontalDisplayEnd", "PanelVerticalDisplayEnd",
        						"PanelBlueOverScan", "PanelGreenOverScan", "PanelRedOverScan", "",
        						"DpyHorizontalDisplayStart", "DpyVerticalDisplayStart",
        						"DpyHorizontalDisplayEnd", "DpyVerticalDisplayEnd",
        						"DpyOffset", "DpySize", "", "DpyLine",
        						"Version", "DeviceID", "VendorID",
        						"Dpy00", "Dpy20",
        						"Before_MMIOAddress", "VIPAddress", "After_MMIOAddress",
        						"SlrReset", "SlrConfig", "SlrHorizontalFactor", "SlrVerticalFactor", "SlrVerticalDown",
        						"SlrLeft", "SlrRight", "SlrLeft0", "SlrRight0", "SlrHorizontalFactor0",
        						"SlrLine", "SlrInc",
        						"Gpio_15", "Gpio_16",
        						"PanelBackLight_GPIOPin", "PanelPower_GPIOPin",
        						"PanelBackLight_ActiveValue", "PanelPower_ActiveValue",
        						"LCDBackLightOrder", "LCDBackLight_OtherFrq",
        						"LCDBackLightMap_00", "LCDBackLightMap_01", "LCDBackLightMap_02",
        						"LCDBackLightMap_03", "LCDBackLightMap_04", "LCDBackLightMap_05",
        						"LCDBackLightMap_06", "LCDBackLightMap_07", "LCDBackLightMap_08",
        						"LCDBackLightMap_09", "LCDBackLightMap_10", "LCDBackLightMap_11",
        						"LCDBackLightMap_12", "LCDBackLightMap_13", "LCDBackLightMap_14",
        						"LogoType", "LogoSize",
        						"PanelBackLight_OffdelayTime", "PanelBackPower_OffdelayTime"
        					};

        unsigned int nSize[71] =	{	4, 4,
        								1, 1,
        								1, 1, 2, 2,
        								4, 4,
        								4, 4,
        								1, 1, 1, 1,
        								4, 4,
        								4, 4,
        								1, 1, 2, 4,
        								4, 2, 2,
        								4, 4,
        								4, 4, 4,
        								4, 4, 4, 4, 4,
        								4, 4, 4, 4, 4,
        								4, 4,
        								4, 4,
        								1, 1,
        								1, 1,
        								4, 4,
        								4, 4, 4,
        								4, 4, 4,
        								4, 4, 4,
        								4, 4, 4,
        								4, 4, 4,
        								4, 4,
        								4, 4
        							};

        BOOL bVersionTrigger = FALSE;

        fin = fopen(pInFile, "rb");
        if (fin != NULL)
        {
                fout = fopen(pOutFile, "w");
                if (fout != 0)
                {
                        int i, j;
                        for (i = 0; i < 71; i++)
                        {
                                if (i == 37)
                                {
                                        fread(szVersion, sizeof(char), sizeof(szVersion), fin);
                                        fseek(fin, 0-sizeof(szVersion), SEEK_CUR);
                                }

                                fread(&dwValue, sizeof(char), nSize[i], fin);
                                if (strcmp(szItem[i], "") != 0)
                                {
                                        fprintf(fout, "%s", szItem[i]);
                                        for (j = 0; j < 4-(strlen(szItem[i])/8); j++)
                                        {
                                                fprintf(fout, "\t");
                                        }

                                        if ((i == 37 && dwValue != 0x1) ||
                                        (i == 38 && dwValue != 0x3BF) ||
                                        (i == 39 && dwValue != 0x0) ||
                                        (i == 40 && dwValue != 0x3C0) ||
                                        (i == 41 && dwValue != 0x800))
                                        {
                                                bVersionTrigger = TRUE;
                                                switch(i)
                                                {
                                                        case 37:
                                                                dwValue = 0x1;
                                                                break;
                                                        case 38:
                                                                dwValue = 0x3BF;
                                                                break;
                                                        case 39:
                                                                dwValue = 0x0;
                                                                break;
                                                        case 40:
                                                                dwValue = 0x3C0;
                                                                break;
                                                        case 41:
                                                                dwValue = 0x800;
                                                                break;
                                                }
                                        }
                                        fprintf(fout, "%X\n", dwValue);
                                }
                                dwValue = 0;
                        }

                        fprintf(fout, "\n[MMIO0]\n");

                        DWORD dwData[4];
                        int nSegmentCount = 0;

                        while (nSegmentCount < 3 && feof(fin) == 0)
                        {
                        fread(&dwData, sizeof(char), 16, fin);
                        if (dwData[0] == 0xffffffff && dwData[1] == 0xffffffff && dwData[2] == 0xffffffff && dwData[3] == 0xffffffff) nSegmentCount++;
                        fprintf(fout, "%08x %08x %08x %08x\n", dwData[0], dwData[1], dwData[2], dwData[3]);
                        }

                        int nLength = filelength(fileno(fin));
                        if (nLength >= 0x7f0)
                        {
                        fprintf(fout, "\n");
                        fprintf(fout, "[Option]\n");
                        DWORD dwPanelRotationCheck;
                        fseek(fin, 0x7ec, SEEK_SET);
                        fread(&dwPanelRotationCheck, sizeof(DWORD), 1, fin);
                        if (dwPanelRotationCheck == 1)
                        fprintf(fout, "OffsetLast0x14=1\n");
                        else
                        fprintf(fout, "OffsetLast0x14=0\n");
                        fprintf(fout, "\n");
                        }
                }
                else bResult = FALSE;
                        fclose(fout);
        }
        else bResult = FALSE;
        fclose(fin);

        if (bResult && bVersionTrigger)
        {
                char szFileTemp[MAX_PATH];
                sprintf(szFileTemp, "%s.tmp", pOutFile);
                fout = fopen(szFileTemp, "w");
                fin = fopen(pOutFile, "r");
                int j;
                fprintf(fout, "%s", szVersionHead);
                for (j = 0; j < 4-(strlen(szVersionHead)/8); j++)
                {
                        fprintf(fout, "\t");
                }
                fprintf(fout, "%s\n", szVersion);

                int nLength = filelength(fileno(fin));
                char* buf = new char[nLength];
                fread(buf, sizeof(char), nLength, fin);
                fwrite(buf, sizeof(char), nLength, fout);
                fclose(fin);
                fclose(fout);
                delete [] buf;
                if (DeleteFile(pOutFile)) MoveFile(szFileTemp, pOutFile);
        }

        return bResult;
}

void CPanelSetDlg::UpdateLVDSMap()
{
        ((CComboBox*)m_pPanelSetLVDS->GetDlgItem(IDC_COMBO_LVDS_EVEN_0))->SetCurSel(atoi(m_LvdsSet[LVDS_EVEN_0].szValue));
        ((CComboBox*)m_pPanelSetLVDS->GetDlgItem(IDC_COMBO_LVDS_EVEN_1))->SetCurSel(atoi(m_LvdsSet[LVDS_EVEN_1].szValue));
        ((CComboBox*)m_pPanelSetLVDS->GetDlgItem(IDC_COMBO_LVDS_EVEN_2))->SetCurSel(atoi(m_LvdsSet[LVDS_EVEN_2].szValue));
        ((CComboBox*)m_pPanelSetLVDS->GetDlgItem(IDC_COMBO_LVDS_EVEN_3))->SetCurSel(atoi(m_LvdsSet[LVDS_EVEN_3].szValue));
        ((CComboBox*)m_pPanelSetLVDS->GetDlgItem(IDC_COMBO_LVDS_EVEN_4))->SetCurSel(atoi(m_LvdsSet[LVDS_EVEN_4].szValue));
        ((CComboBox*)m_pPanelSetLVDS->GetDlgItem(IDC_COMBO_LVDS_EVEN_5))->SetCurSel(atoi(m_LvdsSet[LVDS_EVEN_5].szValue));
        ((CComboBox*)m_pPanelSetLVDS->GetDlgItem(IDC_COMBO_LVDS_EVEN_6))->SetCurSel(atoi(m_LvdsSet[LVDS_EVEN_6].szValue));

        ((CComboBox*)m_pPanelSetLVDS->GetDlgItem(IDC_COMBO_LVDS_ODD_0))->SetCurSel(atoi(m_LvdsSet[LVDS_ODD_0].szValue));
        ((CComboBox*)m_pPanelSetLVDS->GetDlgItem(IDC_COMBO_LVDS_ODD_1))->SetCurSel(atoi(m_LvdsSet[LVDS_ODD_1].szValue));
        ((CComboBox*)m_pPanelSetLVDS->GetDlgItem(IDC_COMBO_LVDS_ODD_2))->SetCurSel(atoi(m_LvdsSet[LVDS_ODD_2].szValue));
        ((CComboBox*)m_pPanelSetLVDS->GetDlgItem(IDC_COMBO_LVDS_ODD_3))->SetCurSel(atoi(m_LvdsSet[LVDS_ODD_3].szValue));
        ((CComboBox*)m_pPanelSetLVDS->GetDlgItem(IDC_COMBO_LVDS_ODD_4))->SetCurSel(atoi(m_LvdsSet[LVDS_ODD_4].szValue));
        ((CComboBox*)m_pPanelSetLVDS->GetDlgItem(IDC_COMBO_LVDS_ODD_5))->SetCurSel(atoi(m_LvdsSet[LVDS_ODD_5].szValue));
        ((CComboBox*)m_pPanelSetLVDS->GetDlgItem(IDC_COMBO_LVDS_ODD_6))->SetCurSel(atoi(m_LvdsSet[LVDS_ODD_6].szValue));

        ((CComboBox*)m_pPanelSetLVDS->GetDlgItem(IDC_COMBO_LVDS_LINK_SWAP))->SetCurSel(m_nLVDSLinkSwap);

        m_pPanelSetLVDS->SetDlgItemInt(IDC_EDIT_LVDS_TX_CLK_SWING, m_nTXClockSwing);
        m_pPanelSetLVDS->SetDlgItemInt(IDC_EDIT_LVDS_TX_SWING, m_nTXSwing);
}

void CPanelSetDlg::UpdateFineTuneSetting()
{
        char szText[32];
        COLORREF crDulMark[2] = {RGB(255, 0, 0), RGB(0, 255, 0)}; // NG, OK

        ((CComboBox*)m_pPanelSetFineTune->GetDlgItem(IDC_COMBO_LVDS_LINK_SWAP))->SetCurSel(FT_nPanelLinkSwap);
        ((CComboBox*)m_pPanelSetFineTune->GetDlgItem(IDC_COMBO_S_D))->SetCurSel(FT_nSingleDual-1);
        ((CComboBox*)m_pPanelSetFineTune->GetDlgItem(IDC_COMBO_LVDS_TYPE))->SetCurSel(FT_nLVDSType);
        ((CComboBox*)m_pPanelSetFineTune->GetDlgItem(IDC_COMBO_PANEL_BIT))->SetCurSel(FT_nPanelBit/2-3);

        ((CComboBox*)m_pPanelSetFineTune->GetDlgItem(IDC_COMBO_HVSYNC_EN))->SetCurSel(FT_nHVSyncEnable);
        ((CComboBox*)m_pPanelSetFineTune->GetDlgItem(IDC_COMBO_HSYNC_POLARITY))->SetCurSel(FT_nHSyncPolarity );
        ((CComboBox*)m_pPanelSetFineTune->GetDlgItem(IDC_COMBO_VSYNC_POLARITY))->SetCurSel(FT_nVSyncPolarity);

        //((CComboBox*)m_pPanelSetFineTune->GetDlgItem(IDC_COMBO_FV))->SetCurSel(m_nFrmRateMode);

        m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_REFDIV, FT_nrefdiv);
        m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_NDIV, FT_nndiv);
        m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_TXDIV, FT_ntxdiv);
        m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_FDDIV, FT_nfddiv);

        m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_H_TOTAL, FT_nHtotal);
        m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_V_TOTAL, FT_nVtotal);
        m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_FRAME_LOCK_RATE, FT_nFrameLockRate);
        //m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_H_ACTIVE, m_nHactive);
        //m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_V_ACTIVE, m_nVactive);
        m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_H_S_S, FT_nPHSstart);
        m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_V_S_S, FT_nPVSstart);
        m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_H_S_E, FT_nPHSend);
        m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_V_S_E, FT_nPVSend);
        m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_H_D_S, FT_nPHDstart);
        m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_V_D_S, FT_nPVDstart);
        m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_H_D_E, FT_nPHDend);
        m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_V_D_E, FT_nPVDend);

        sprintf(szText, "%.4f", FT_dBLPWMFBase);
        m_pPanelSetFineTune->SetDlgItemText(IDC_EDIT_BL_PWM_F, szText);
        ((CButton*)m_pPanelSetFineTune->GetDlgItem(IDC_RADIO_PWM_SRC_BASE))->SetCheck(PWM_SOURCE_24576K == FT_nPWMSource?TRUE:FALSE);
        ((CButton*)m_pPanelSetFineTune->GetDlgItem(IDC_RADIO_PWM_SRC_PCLK))->SetCheck(PWM_SOURCE_PCLK == FT_nPWMSource?TRUE:FALSE);
        ((CButton*)m_pPanelSetFineTune->GetDlgItem(IDC_CHECK_REF_VSYNC))->SetCheck(FT_bPWMRefVSync);
        m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_BL, FT_nBL);
        ((CScrollBar*)m_pPanelSetFineTune->GetDlgItem(IDC_SCROLLBAR_BL))->SetScrollPos(FT_nBL);
        m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_LVDS_TX_CLK_SWING, FT_nTXClockSwing);
        m_pPanelSetFineTune->SetDlgItemInt(IDC_EDIT_LVDS_TX_SWING, FT_nTXSwing);

        // SSC
       //m_pPanelSetFineTune->SetDlgItemText(IDC_RICHEDIT_SSC_VERIFY, m_bSSCCheck[m_nFrmRateMode]?"OK":"NG");
       //((CRichEditCtrl*)m_pPanelSetFineTune->GetDlgItem(IDC_RICHEDIT_SSC_VERIFY))->SetBackgroundColor(FALSE, crDulMark[m_bSSCCheck[m_nFrmRateMode]]);
	//((CComboBox*)m_pPanelSetFineTune->GetDlgItem(IDC_COMBO_F_DIV))->SetCurSel(m_nf_div[m_nFrmRateMode]);
	//((CComboBox*)m_pPanelSetFineTune->GetDlgItem(IDC_COMBO_SSC_TYPE))->SetCurSel(m_nSSCType[m_nFrmRateMode]);
	//((CButton*)m_pPanelSetFineTune->GetDlgItem(IDC_CHECK_SSC))->SetCheck(m_nSSCEnable[m_nFrmRateMode]);
}

/*void CPanelSetDlg::CalcSSCFineTuneSetting()
{
        m_dFsr[m_nFrmRateMode] = REFCLK;
        m_nFmain[m_nFrmRateMode] = m_nndiv[m_nFrmRateMode]+1;
        m_nSDMMAX[m_nFrmRateMode] = ROUND(32768*((double)m_nf_div[m_nFrmRateMode]*500/2000000)*m_nFmain[m_nFrmRateMode]);
        m_nSDMINC[m_nFrmRateMode] = ROUND(4*m_nSDMMAX[m_nFrmRateMode]*FTRI/m_dFsr[m_nFrmRateMode]);

        if (m_nSDMMAX[m_nFrmRateMode] >= 0 && m_nSDMMAX[m_nFrmRateMode] < 131072 && m_nSDMINC[m_nFrmRateMode] < 2048 && m_nSDMINC[m_nFrmRateMode] >= 0)
                m_bSSCCheck[m_nFrmRateMode] = TRUE;
        else
                m_bSSCCheck[m_nFrmRateMode] = FALSE;
}*/
void CPanelSetDlg::UpdateFineTuneValue()
{
        Panel_SetSWLVDSValue();

        FT_nLVDSType = m_nLVDSType;
        FT_nPanelBit =m_nPanelBit;
        FT_nPanelLinkSwap = m_nPanelLinkSwap;
        FT_nSingleDual = m_nSingleDual;
        FT_nHVSyncEnable = m_nHVSyncEnable;
        FT_nHSyncPolarity = m_nHSyncPolarity;
        FT_nVSyncPolarity = m_nVSyncPolarity;

        FT_nHtotal = m_nHtotal[m_nFrmRateMode];
        FT_nVtotal = m_nVtotal[m_nFrmRateMode];
        FT_nPVSend = m_nPVSend[m_nFrmRateMode];
        FT_nPVSstart = m_nPVSstart[m_nFrmRateMode];
        FT_nPHSend = m_nPHSend[m_nFrmRateMode];
        FT_nPHSstart = m_nPHSstart[m_nFrmRateMode];
        FT_nPHDstart = m_nPHDstart[m_nFrmRateMode];
        FT_nPVDstart = m_nPVDstart[m_nFrmRateMode];
        FT_nPHDend = m_nPHDend[m_nFrmRateMode];
        FT_nPVDend =m_nPVDend[m_nFrmRateMode];

        FT_nPWMSource = m_nPWMSource;
        FT_bPWMRefVSync = m_bPWMRefVSync; // 0:ON, 1:OFF
        FT_dBLPWMFBase=m_dBLPWMFBase;
        if (PWM_SOURCE_PCLK == FT_nPWMSource)
        {
                FT_dCurPClk = (REFCLK*(double)(FT_nndiv+1)/(FT_nrefdiv+1)/1000)/(FT_nfddiv+1);
        }

        Panel_GetPWMFineTune();

        FT_nFrameLockRate = (m_nVtotalMax[m_nFrmRateMode]+1-m_nVtotal[m_nFrmRateMode])/2;
        if(FT_nFrameLockRate <= 0)
        {
            AfxMessageBox("Error!! The FrameLockRate is abnormal !!");
        }
        FT_nTXClockSwing =  m_nTXClockSwing;
        FT_nTXSwing = m_nTXSwing;

        //UpdateFineTuneSetting();
}
void CPanelSetDlg::ReadBackFineTuneValue()
{
	//add ReadBackFineTuneValue code!!
}
