/*
*SPDX-FileContributor:  CPanelSetFineTuneDlg implementation
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "PanelSetFineTuneDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "PanelSetDlg.h"
extern CPanelSetDlg *g_pPanelSet;
CPanelSetFineTuneDlg *m_pPanelSetFineTune;
/////////////////////////////////////////////////////////////////////////////
// CPanelSetFineTuneDlg dialog

CPanelSetFineTuneDlg::CPanelSetFineTuneDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPanelSetFineTuneDlg::IDD, pParent)
{
        //{{AFX_DATA_INIT(CPanelSetFineTuneDlg)
        // NOTE: the ClassWizard will add member initialization here
        //}}AFX_DATA_INIT
        m_pPanelSetFineTune = (CPanelSetFineTuneDlg*) this;
}

void CPanelSetFineTuneDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPanelSetFineTuneDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CPanelSetFineTuneDlg, CDialog)
        //{{AFX_MSG_MAP(CPanelSetFineTuneDlg)
        ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_REFDIV, OnDeltaposSpinRefdiv)
        ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_NDIV, OnDeltaposSpinNdiv)
        ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_TXDIV, OnDeltaposSpinTxDiv)
        ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_FDDIV, OnDeltaposSpinFdDiv)
        ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_H_T, OnSpinHT)
        ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_V_T, OnSpinVT)
        ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_H_P_D_S, OnSpinHPDS)
        ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_V_P_D_S, OnSpinVPDS)
        ON_BN_CLICKED(IDC_BTN_READ_REG, OnGetFineTune)
        ON_WM_HSCROLL()
        //ON_WM_PAINT()
        //ON_WM_DESTROY()
        //}}AFX_MSG_MAP
END_MESSAGE_MAP()
/////////////////////////////////////////////////////////////////////////////
// CPanelSetFineTuneDlg message handlers

BOOL CPanelSetFineTuneDlg::OnInitDialog()
{
        CDialog::OnInitDialog();

        ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_REFDIV))->SetRange(0, 31);
        ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_NDIV))->SetRange(0, 511);
        ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_TXDIV))->SetRange(0, 15);
        ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_FDDIV))->SetRange(0, 105);
        ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_REFDIV))->SetBuddy(GetDlgItem(IDC_EDIT_REFDIV));
        ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_NDIV))->SetBuddy(GetDlgItem(IDC_EDIT_NDIV));
        ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_TXDIV))->SetBuddy(GetDlgItem(IDC_EDIT_TXDIV));
        ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_FDDIV))->SetBuddy(GetDlgItem(IDC_EDIT_FDDIV));

        ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_H_T))->SetRange(2, 3000);
        ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_V_T))->SetRange(1, 2000);
        ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_H_P_D_S))->SetRange(1, 3000);
        ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_V_P_D_S))->SetRange(1, 2000);
        ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_H_T))->SetBuddy(GetDlgItem(IDC_EDIT_H_TOTAL));
        ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_V_T))->SetBuddy(GetDlgItem(IDC_EDIT_V_TOTAL));
        ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_H_P_D_S))->SetBuddy(GetDlgItem(IDC_EDIT_H_D_S));
        ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_V_P_D_S))->SetBuddy(GetDlgItem(IDC_EDIT_V_D_S));

        ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BL))->SetScrollRange(1, 100, TRUE);

        return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CPanelSetFineTuneDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
        WORD wNotify = (WORD)HIWORD(wParam);
        int nCtrlID = (int)LOWORD(wParam);
        char szText[32];
        int nTemp = 0;
        int nEdtSelStart, nEdtSelEnd;

        switch (wNotify)
        {
                case CBN_SELCHANGE:
                        if (nCtrlID == IDC_COMBO_LVDS_LINK_SWAP)
                        {
                                g_pPanelSet->FT_nPanelLinkSwap = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_LINK_SWAP))->GetCurSel();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_COMBO_S_D)
                        {
                                g_pPanelSet->FT_nSingleDual = ((CComboBox*)GetDlgItem(IDC_COMBO_S_D))->GetCurSel()+1;
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_COMBO_LVDS_TYPE)
                        {
                                g_pPanelSet->FT_nLVDSType = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_TYPE))->GetCurSel();
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_COMBO_PANEL_BIT)
                        {
                                g_pPanelSet->FT_nPanelBit = (((CComboBox*)GetDlgItem(IDC_COMBO_PANEL_BIT))->GetCurSel()+3)*2;
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }

                        else if (nCtrlID == IDC_COMBO_HVSYNC_EN)
                        {
                                g_pPanelSet->FT_nHVSyncEnable = ((CComboBox*)GetDlgItem(IDC_COMBO_HVSYNC_EN))->GetCurSel();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_COMBO_HSYNC_POLARITY)
                        {
                                g_pPanelSet->FT_nHSyncPolarity = ((CComboBox*)GetDlgItem(IDC_COMBO_HSYNC_POLARITY))->GetCurSel();
                               // g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_COMBO_VSYNC_POLARITY)
                        {
                                g_pPanelSet->FT_nVSyncPolarity = ((CComboBox*)GetDlgItem(IDC_COMBO_VSYNC_POLARITY))->GetCurSel();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        /*else if (nCtrlID == IDC_COMBO_F_DIV)
                        {
                                g_pPanelSet->m_nf_div[g_pPanelSet->m_nFrmRateMode] = ((CComboBox*)GetDlgItem(IDC_COMBO_F_DIV))->GetCurSel();
                                g_pPanelSet->CalcSSCFineTuneSetting();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_COMBO_SSC_TYPE)
                        {
                                g_pPanelSet->m_nSSCType[g_pPanelSet->m_nFrmRateMode] = ((CComboBox*)GetDlgItem(IDC_COMBO_SSC_TYPE))->GetCurSel();
                                //g_pPanelSet->Calc();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }*/
                        break;
                case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
                        if (nCtrlID == 1)
                                return TRUE;
                        /*else if (nCtrlID == IDC_CHECK_TUNE_PANEL)
                        {
                                g_pPanelSet->m_bFineTunePanel = ((CButton*)GetDlgItem(IDC_CHECK_TUNE_PANEL))->GetCheck();

                                if (!Connect && g_pPanelSet->m_bFineTunePanel) AfxMessageBox("Warning!! Please connect TV first.");
                                else if (Connect) g_pPanelSet->SetFineTune();
                        }*/
                        else if (nCtrlID == IDC_RADIO_PWM_SRC_BASE)
                        {
                                g_pPanelSet->FT_nPWMSource = PWM_SOURCE_24576K;
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_RADIO_PWM_SRC_PCLK)
                        {
                                g_pPanelSet->FT_nPWMSource = PWM_SOURCE_PCLK;
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (gConnect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_CHECK_REF_VSYNC)
                        {
                                g_pPanelSet->FT_bPWMRefVSync = ((CButton*)GetDlgItem(IDC_CHECK_REF_VSYNC))->GetCheck();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        /*else if (nCtrlID == IDC_CHECK_SSC)
                        {
                                g_pPanelSet->m_nSSCEnable[g_pPanelSet->m_nFrmRateMode] = ((CButton*)GetDlgItem(IDC_CHECK_SSC))->GetCheck();
                                //g_pPanelSet->Calc();
                                g_pPanelSet->UpdateFineTuneSetting();
                                if (Connect) g_pPanelSet->SetFineTune();
                        }*/
                        break;
                case EN_CHANGE:
                        ((CEdit*)GetDlgItem(nCtrlID))->GetSel(nEdtSelStart, nEdtSelEnd);
                        if (nCtrlID == IDC_EDIT_REFDIV)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->FT_nrefdiv = atoi(szText);
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_EDIT_NDIV)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->FT_nndiv= atoi(szText);
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_EDIT_TXDIV)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->FT_ntxdiv = atoi(szText);
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_EDIT_FDDIV)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->FT_nfddiv = atoi(szText);
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_EDIT_BL_PWM_F)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                sscanf(szText, " %lf", &g_pPanelSet->FT_dBLPWMFBase);
                                if (g_pPanelSet->FT_dBLPWMFBase == 0) g_pPanelSet->FT_dBLPWMFBase = 1;
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_EDIT_H_TOTAL)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                 if (atof(szText) < 10)
                                 {
                                    _itoa(10, szText, 10);
                                    break;
                                  }
                                 else
                                    g_pPanelSet->FT_nHtotal = atoi(szText);
                                //g_pPanelSet->CalcAutoSyncPosition(g_pPanelSet->m_nFrmRateMode, AUTO_CALC_SYNC_H);
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->m_nPHend[g_pPanelSet->m_nFrmRateMode] = g_pPanelSet->FT_nHtotal[g_pPanelSet->m_nFrmRateMode]- 1;
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_EDIT_V_TOTAL)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->FT_nVtotal = atoi(szText);
                                //g_pPanelSet->CalcAutoSyncPosition(g_pPanelSet->m_nFrmRateMode, AUTO_CALC_SYNC_V);
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->m_nPVend[g_pPanelSet->m_nFrmRateMode] = g_pPanelSet->FT_nVtotal[g_pPanelSet->m_nFrmRateMode]- 1;
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_EDIT_FRAME_LOCK_RATE)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->FT_nFrameLockRate = atoi(szText);
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_EDIT_LVDS_TX_CLK_SWING)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->FT_nTXClockSwing= atoi(szText);
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (onnect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_EDIT_LVDS_TX_SWING)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->FT_nTXSwing = atoi(szText);
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_EDIT_H_S_S)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->FT_nPHSstart = atoi(szText);
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_EDIT_H_S_E)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->FT_nPHSend = atoi(szText);
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_EDIT_V_S_S)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->FT_nPVSstart= atoi(szText);
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_EDIT_V_S_E)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->FT_nPVSend = atoi(szText);
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_EDIT_H_D_S)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->FT_nPHDstart = atoi(szText);
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_EDIT_H_D_E)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->FT_nPHDend = atoi(szText);
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_EDIT_V_D_S)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->FT_nPVDstart= atoi(szText);
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_EDIT_V_D_E)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->FT_nPVDend = atoi(szText);
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateFineTuneSetting();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        ((CEdit*)GetDlgItem(nCtrlID))->SetSel(nEdtSelStart, nEdtSelEnd);
                        break;
        }
        return CDialog::OnCommand(wParam, lParam);
}

BOOL CPanelSetFineTuneDlg::PreTranslateMessage(MSG* pMsg)
{
        if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_RETURN)
        {
//                 if (Connect)
//                 {
//                         if ((pMsg->hwnd == GetDlgItem(IDC_EDIT_BL_PWM_F)->Detach()) ||
//                         (pMsg->hwnd == GetDlgItem(IDC_EDIT_REFDIV)->Detach()) ||
//                         (pMsg->hwnd == GetDlgItem(IDC_EDIT_NDIV)->Detach()) ||
//                         (pMsg->hwnd == GetDlgItem(IDC_EDIT_TXDIV)->Detach()) ||
//                         (pMsg->hwnd == GetDlgItem(IDC_EDIT_FDDIV)->Detach()) ||
//                         (pMsg->hwnd == GetDlgItem(IDC_EDIT_H_TOTAL)->Detach()) ||
//                         (pMsg->hwnd == GetDlgItem(IDC_EDIT_V_TOTAL)->Detach()) ||
//                         (pMsg->hwnd == GetDlgItem(IDC_EDIT_H_S_S)->Detach()) ||
//                         (pMsg->hwnd == GetDlgItem(IDC_EDIT_V_S_S)->Detach()) ||
//                         (pMsg->hwnd == GetDlgItem(IDC_EDIT_H_S_E)->Detach()) ||
//                         (pMsg->hwnd == GetDlgItem(IDC_EDIT_V_S_E)->Detach()) ||
//                         (pMsg->hwnd == GetDlgItem(IDC_EDIT_H_D_S)->Detach()) ||
//                         (pMsg->hwnd == GetDlgItem(IDC_EDIT_V_D_S)->Detach()) ||
//                         (pMsg->hwnd == GetDlgItem(IDC_EDIT_H_D_E)->Detach()) ||
//                         (pMsg->hwnd == GetDlgItem(IDC_EDIT_V_D_E)->Detach()) ||
//                         (pMsg->hwnd == GetDlgItem(IDC_EDIT_FRAME_LOCK_RATE)->Detach()) ||
//                         (pMsg->hwnd == GetDlgItem(IDC_EDIT_LVDS_TX_SWING)->Detach()) ||
//                         (pMsg->hwnd == GetDlgItem(IDC_EDIT_LVDS_TX_CLK_SWING)->Detach()) )
//                         {
//                                 g_pPanelSet->SetFineTune();
//                         }
//                 }
        }
        if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE)
                return TRUE;
        else
                return CDialog::PreTranslateMessage(pMsg);
}

void CPanelSetFineTuneDlg::OnDeltaposSpinRefdiv(NMHDR* pNMHDR, LRESULT* pResult)
{
        NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

        g_pPanelSet->FT_nrefdiv += pNMUpDown->iDelta;
        if (g_pPanelSet->FT_nrefdiv < 0) g_pPanelSet->FT_nrefdiv = 0;
        else if (g_pPanelSet->FT_nrefdiv > 31) g_pPanelSet->FT_nrefdiv = 31;

        //g_pPanelSet->Calc();
        //g_pPanelSet->UpdateItemUI();
        g_pPanelSet->UpdateFineTuneSetting();
        //if (Connect ) g_pPanelSet->SetFineTune();

        *pResult = 0;
}

void CPanelSetFineTuneDlg::OnDeltaposSpinNdiv(NMHDR* pNMHDR, LRESULT* pResult)
{
        NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
        int nDivLimit = 511;

        g_pPanelSet->FT_nndiv+= pNMUpDown->iDelta;
        if (g_pPanelSet->FT_nndiv < 0) g_pPanelSet->FT_nndiv = 0;
        else if (g_pPanelSet->FT_nndiv> nDivLimit) g_pPanelSet->FT_nndiv= nDivLimit;

        //g_pPanelSet->Calc();
        //g_pPanelSet->UpdateItemUI();
        g_pPanelSet->UpdateFineTuneSetting();
        //if (Connect ) g_pPanelSet->SetFineTune();

        *pResult = 0;
}

void CPanelSetFineTuneDlg::OnDeltaposSpinTxDiv(NMHDR* pNMHDR, LRESULT* pResult)
{
        NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
        int nDivLimit = 15;

        g_pPanelSet->FT_ntxdiv+= pNMUpDown->iDelta;
        if (g_pPanelSet->FT_ntxdiv < 0) g_pPanelSet->FT_ntxdiv= 0;
        else if (g_pPanelSet->FT_ntxdiv > nDivLimit) g_pPanelSet->FT_ntxdiv = nDivLimit;

        //g_pPanelSet->Calc();
        //g_pPanelSet->UpdateItemUI();
        g_pPanelSet->UpdateFineTuneSetting();
        //if (Connect ) g_pPanelSet->SetFineTune();

        *pResult = 0;
}

void CPanelSetFineTuneDlg::OnDeltaposSpinFdDiv(NMHDR* pNMHDR, LRESULT* pResult)
{
        NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
        int nDivLimit = 105;

        g_pPanelSet->FT_nfddiv += pNMUpDown->iDelta;
        if (g_pPanelSet->FT_nfddiv < 0) g_pPanelSet->FT_nfddiv = 0;
        else if (g_pPanelSet->FT_nfddiv> nDivLimit) g_pPanelSet->FT_nfddiv = nDivLimit;

        //g_pPanelSet->Calc();
        //g_pPanelSet->UpdateItemUI();
        g_pPanelSet->UpdateFineTuneSetting();
        //if (Connect) g_pPanelSet->SetFineTune();

        *pResult = 0;
}

void CPanelSetFineTuneDlg::OnSpinHT(NMHDR* pNMHDR, LRESULT* pResult)
{
        NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

        g_pPanelSet->FT_nHtotal += (2*pNMUpDown->iDelta);
        if (g_pPanelSet->FT_nHtotal < 10) g_pPanelSet->FT_nHtotal= 10;

        //g_pPanelSet->Calc();
        //g_pPanelSet->UpdateItemUI();
        g_pPanelSet->UpdateFineTuneSetting();
        //if (Connect) g_pPanelSet->SetFineTune();

        *pResult = 0;
}

void CPanelSetFineTuneDlg::OnSpinVT(NMHDR* pNMHDR, LRESULT* pResult)
{
        NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

        g_pPanelSet->FT_nVtotal += pNMUpDown->iDelta;
        if (g_pPanelSet->FT_nVtotal < 1) g_pPanelSet->FT_nVtotal = 1;

        //g_pPanelSet->Calc();
        //g_pPanelSet->UpdateItemUI();
        g_pPanelSet->UpdateFineTuneSetting();
        //if (Connect) g_pPanelSet->SetFineTune();

        *pResult = 0;
}

void CPanelSetFineTuneDlg::OnSpinHPDS(NMHDR* pNMHDR, LRESULT* pResult)
{
        NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

        g_pPanelSet->FT_nPHDstart+= pNMUpDown->iDelta;
        if (g_pPanelSet->FT_nPHDstart < 1) g_pPanelSet->FT_nPHDstart = 1;
		g_pPanelSet->FT_nPHDend = g_pPanelSet->FT_nPHDstart + g_pPanelSet->m_nHactive;
        //g_pPanelSet->Calc();
        //g_pPanelSet->UpdateItemUI();
        g_pPanelSet->UpdateFineTuneSetting();
        //if (Connect) g_pPanelSet->SetFineTune();

        *pResult = 0;
}

void CPanelSetFineTuneDlg::OnSpinVPDS(NMHDR* pNMHDR, LRESULT* pResult)
{
        NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

        g_pPanelSet->FT_nPVDstart+= pNMUpDown->iDelta;
        if (g_pPanelSet->FT_nPVDstart< 1) g_pPanelSet->FT_nPVDstart = 1;

		g_pPanelSet->FT_nPVDend = g_pPanelSet->FT_nPVDstart + g_pPanelSet->m_nVactive;
        //g_pPanelSet->Calc();
        //g_pPanelSet->UpdateItemUI();
        g_pPanelSet->UpdateFineTuneSetting();
        //if (Connect) g_pPanelSet->SetFineTune();

        *pResult = 0;
}

void CPanelSetFineTuneDlg::OnGetFineTune()
{
        //if (Connect)
        {
                if (IsCTRLpressed())
                {
                        SHADOW_MAP ShadowMap;
                        memset(&ShadowMap, 0, sizeof(ShadowMap));
                        

						//add OnGetFineTune code!!



                }
                else
                        g_pPanelSet->GetFineTune();
        }
        //else
        {
                AfxMessageBox("Please connect TV first.");
                return;
        }
}

void CPanelSetFineTuneDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
        int iPos = pScrollBar->GetScrollPos();

        switch(nSBCode)
        {
                case SB_LINERIGHT:
                case SB_PAGERIGHT:
                        iPos+=1;
                        break;
                case SB_LINELEFT:
                case SB_PAGELEFT:
                        iPos-=1;
                        break;
                case SB_THUMBTRACK:
                        iPos=nPos;
                        break;
                case SB_ENDSCROLL:
                        break;
                default:
                        ;
        ;
        }
        pScrollBar->SetScrollPos(iPos);

        switch(pScrollBar->GetDlgCtrlID())
        {
                case IDC_SCROLLBAR_BL:
                        g_pPanelSet->FT_nBL = pScrollBar->GetScrollPos();
                        SetDlgItemInt(IDC_EDIT_BL, g_pPanelSet->FT_nBL);
                        //if (Connect && nSBCode == SB_ENDSCROLL)     g_pPanelSet->SetFineTune();
                        break;
        }

        CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

