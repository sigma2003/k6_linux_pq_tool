// PanelSetPanelDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "PanelSetPanelDlg.h"
#include "ProgressDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "PanelSetDlg.h"

extern CProgressDlg *g_pProgressDlg;
extern CPanelSetDlg *g_pPanelSet;
CPanelSetPanelDlg *m_pPanelSetPanel;
/////////////////////////////////////////////////////////////////////////////
// CPanelSetPanelDlg dialog

CPanelSetPanelDlg::CPanelSetPanelDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPanelSetPanelDlg::IDD, pParent)
{
        //{{AFX_DATA_INIT(CPanelSetPanelDlg)
                // NOTE: the ClassWizard will add member initialization here
        //}}AFX_DATA_INIT
        m_pPanelSetPanel = (CPanelSetPanelDlg*) this;

        m_ctrlListPwrSeq.m_bMaskSubItemEditableEnable = TRUE;
        m_ctrlListPwrSeq.m_ulMaskSubItemEditable = 2;
        m_ctrlListPwrSeq.m_bIsDouble = FALSE;
}

void CPanelSetPanelDlg::DoDataExchange(CDataExchange* pDX)
{
        CDialog::DoDataExchange(pDX);
        //{{AFX_DATA_MAP(CPanelSetPanelDlg)
        //DDX_Control(pDX, IDC_CHECK_SHOW_100HZ, m_chkShow100Hz);
        DDX_Control(pDX, IDC_LIST_PWR_SEQ, m_ctrlListPwrSeq);
        DDX_Control(pDX, IDC_PWR_SEQ, m_staticPwrSeq);
        DDX_Control(pDX, IDC_EDIT_H_S_S, m_ctrledit_H_S_S);
        DDX_Control(pDX, IDC_EDIT_V_S_S, m_ctrledit_V_S_S);
        DDX_Control(pDX, IDC_EDIT_H_D_E, m_ctrledit_H_D_E);
        DDX_Control(pDX, IDC_EDIT_V_D_E, m_ctrledit_V_D_E);
        //}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CPanelSetPanelDlg, CDialog)
        //{{AFX_MSG_MAP(CPanelSetPanelDlg)
        //ON_WM_PAINT()
        //ON_WM_DESTROY()
        ON_WM_HSCROLL()
        ON_BN_CLICKED(IDC_BTN_LOAD_PANEL_SETTING, OnLoadPanelSet)
        ON_BN_CLICKED(IDC_BTN_CALC_SYNC, OnCalcSync)
        ON_WM_CTLCOLOR()
        ON_WM_PAINT()
        ON_BN_CLICKED(IDC_BTN_GEN_PANEL_SETTING, OnGenPanelSet)
        ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_H_T, OnSpinHT)
        ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_V_T, OnSpinVT)
        ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_H_P_D_S, OnSpinHPDS)
        ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_V_P_D_S, OnSpinVPDS)
        ON_CBN_DROPDOWN(IDC_COMBO_LVDS_TYPE, OnDropdownComboLvdsType)
        ON_WM_DESTROY()
        ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_REFDIV, OnDeltaposSpinRefdiv)
        ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_NDIV, OnDeltaposSpinNdiv)
        ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_TXDIV, OnDeltaposSpinTxDiv)
        ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_FDDIV, OnDeltaposSpinFdDiv)
        ON_BN_CLICKED(IDC_BTN_SHOW_ALL_PLL, OnShowPll)
        ON_BN_CLICKED(IDC_BTN_MATCH_ALL_PLL, OnMatchPll)
        ON_BN_CLICKED(IDC_BTN_READ_REG, OnGetFineTune)
        //}}AFX_MSG_MAP
END_MESSAGE_MAP()
/////////////////////////////////////////////////////////////////////////////
// CPanelSetPanelDlg message handlers

BOOL CPanelSetPanelDlg::OnInitDialog()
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
        ((CButton*)GetDlgItem(IDC_CHECK_REF_VSYNC))->SetCheck(g_pPanelSet->m_bPWMRefVSync);
        ((CButton*)GetDlgItem(IDC_RADIO_PWM_SRC_BASE))->SetCheck(PWM_SOURCE_24576K == g_pPanelSet->m_nPWMSource?TRUE:FALSE);
        ((CButton*)GetDlgItem(IDC_RADIO_PWM_SRC_PCLK))->SetCheck(PWM_SOURCE_PCLK == g_pPanelSet->m_nPWMSource?TRUE:FALSE);
        ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BL))->SetScrollRange(1, 100, TRUE);
        //GetDlgItem(IDC_CHECK_SHOW_100HZ)->ShowWindow(SW_HIDE);

        CreatePwrSeqTable();
        EnablePalSpecItem();
        LoadPwrSeqImg();
        SetPwrSeqItem();
        return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CPanelSetPanelDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
        WORD wNotify = (WORD)HIWORD(wParam);
        int nCtrlID = (int)LOWORD(wParam);
        char szText[32];
        int nTemp = 0;
        int nEdtSelStart, nEdtSelEnd;

        switch (wNotify)
        {
                case CBN_SELCHANGE:
                        if (nCtrlID == IDC_COMBO_S_D)
                        {
                                g_pPanelSet->m_nSingleDual = ((CComboBox*)GetDlgItem(IDC_COMBO_S_D))->GetCurSel()+1;
                                //g_pPanelSet->Calc();
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_COMBO_LVDS_TYPE)
                        {
                                g_pPanelSet->m_nLVDSType = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_TYPE))->GetCurSel();
                                //g_pPanelSet->Calc();
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_COMBO_PANEL_BIT)
                        {
                                g_pPanelSet->m_nPanelBit = (((CComboBox*)GetDlgItem(IDC_COMBO_PANEL_BIT))->GetCurSel()+3)*2;
                                //g_pPanelSet->Calc();
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_COMBO_FV)
                        {
                                g_pPanelSet->m_nFrmRateMode = ((CComboBox*)GetDlgItem(IDC_COMBO_FV))->GetCurSel();
                                g_pPanelSet->Calc();
                                g_pPanelSet->UpdateItemUI();

                                //	if (g_pPanelSet->m_nFrmRateMode ==3)
                                //		g_pPanelSet->Set120HzDlgItem(FALSE);
                                //	else
                                g_pPanelSet->Set120HzDlgItem(TRUE);
                        }
                        else if (nCtrlID == IDC_COMBO_PANEL_LINK_SWAP)
                        {
                                g_pPanelSet->m_nPanelLinkSwap = ((CComboBox*)GetDlgItem(IDC_COMBO_PANEL_LINK_SWAP))->GetCurSel();
// 							if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }			
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_COMBO_PANEL_INVERT)
                        {
                                g_pPanelSet->m_nPanelInvert = ((CComboBox*)GetDlgItem(IDC_COMBO_PANEL_INVERT))->GetCurSel();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_COMBO_PNL_INTERFACE)
                        {
                                g_pPanelSet->m_nInterFace = ((CComboBox*)GetDlgItem(IDC_COMBO_PNL_INTERFACE))->GetCurSel();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_COMBO_HVSYNC_EN)
                        {
                                g_pPanelSet->m_nHVSyncEnable = ((CComboBox*)GetDlgItem(IDC_COMBO_HVSYNC_EN))->GetCurSel();
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_COMBO_HSYNC_POLARITY)
                        {
                                g_pPanelSet->m_nHSyncPolarity = ((CComboBox*)GetDlgItem(IDC_COMBO_HSYNC_POLARITY))->GetCurSel();
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_COMBO_VSYNC_POLARITY)
                        {
                                g_pPanelSet->m_nVSyncPolarity = ((CComboBox*)GetDlgItem(IDC_COMBO_VSYNC_POLARITY))->GetCurSel();
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_COMBO_CALC_METHOD)
                        {
                                g_pPanelSet->m_nCalcMethod = ((CComboBox*)GetDlgItem(IDC_COMBO_CALC_METHOD))->GetCurSel();
                                EnablePalSpecItem();
                        }
                        else if (nCtrlID == IDC_COMBO_CHIP_SEL)
                        {
                                int nChipSetOld = g_pPanelSet->m_nChipSet;
                                g_pPanelSet->m_nChipSet = ((CComboBox*)GetDlgItem(IDC_COMBO_CHIP_SEL))->GetCurSel();
                                //g_pPanelSet->Calc();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_COMBO_BL_ORDER)
                        {
                                g_pPanelSet->m_nBLOrder = ((CComboBox*)GetDlgItem(IDC_COMBO_BL_ORDER))->GetCurSel();
                                g_pPanelSet->UpdateItemUI();
                        }
                        break;
                case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
                        if (nCtrlID == 1)
                                return TRUE;
                        else if (nCtrlID == IDC_RADIO_PWM_SRC_BASE)
                        {
                                g_pPanelSet->m_nPWMSource = PWM_SOURCE_24576K;
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_RADIO_PWM_SRC_PCLK)
                        {
                                g_pPanelSet->m_nPWMSource = PWM_SOURCE_PCLK;
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_CHECK_REF_VSYNC)
                        {
                                g_pPanelSet->m_bPWMRefVSync = ((CButton*)GetDlgItem(IDC_CHECK_REF_VSYNC))->GetCheck();
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_CHECK_V_TOTAL_LIMIT)
                        {
                                g_pPanelSet->m_bLimitVtotal[g_pPanelSet->m_nFrmRateMode] = ((CButton*)GetDlgItem(IDC_CHECK_V_TOTAL_LIMIT))->GetCheck()?TRUE:FALSE;
                                g_pPanelSet->Calc();
                                g_pPanelSet->UpdateItemUI();
                        }
                        /*	else if (nCtrlID == IDC_CHECK_SHOW_100HZ)
                        {
                                g_pPanelSet->Calc();
                                g_pPanelSet->UpdateItemUI();
                        }*/
                        else if (nCtrlID == IDC_CHECK_FIX_FRAME_LOCK)
                        {
                                g_pPanelSet->m_bFixFrameLock = ((CButton*)GetDlgItem(IDC_CHECK_FIX_FRAME_LOCK))->GetCheck();
                        }
                        else if (nCtrlID == IDC_CHECK_SUPPORT_60)
                        {
                                if((!((CButton*)GetDlgItem(IDC_CHECK_SUPPORT_60))->GetCheck()) && (!((CButton*)GetDlgItem(IDC_CHECK_SUPPORT_50))->GetCheck()))
                                {
                                    MessageBox("Must choose one Support Frame Rate from 60 or 50 !!","Warrning!!",MB_ICONWARNING);
                                    ((CButton*)GetDlgItem(IDC_CHECK_SUPPORT_60))->SetCheck(g_pPanelSet->m_bAddFrameLock60);
                                    break;
                                }
                                g_pPanelSet->m_bAddFrameLock60 = ((CButton*)GetDlgItem(IDC_CHECK_SUPPORT_60))->GetCheck();
                                g_pPanelSet->Calc();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_CHECK_SUPPORT_50)
                        {
                                if((!((CButton*)GetDlgItem(IDC_CHECK_SUPPORT_60))->GetCheck()) && (!((CButton*)GetDlgItem(IDC_CHECK_SUPPORT_50))->GetCheck()))
                                {
                                    MessageBox("Must choose one Support Frame Rate from 60 or 50 !!","Warrning!!",MB_ICONWARNING);
                                    ((CButton*)GetDlgItem(IDC_CHECK_SUPPORT_50))->SetCheck(g_pPanelSet->m_bAddFrameLock50);
                                    break;
                                }
                                if(g_pPanelSet->m_bAddFrameLock50)
                                {
                                        if(((CButton*)GetDlgItem(IDC_RADIO_SUPPORT_24_IN_48_OUT))->GetCheck())
                                            g_pPanelSet->m_bAddFrameLock48 = SUPPORT_24in_48out;
                                        else if(((CButton*)GetDlgItem(IDC_RADIO_SUPPORT_24_IN_50_OUT))->GetCheck())
                                            g_pPanelSet->m_bAddFrameLock48 = SUPPORT_24in_50out;
                                        else if(((CButton*)GetDlgItem(IDC_RADIO_SUPPORT_24_IN_60_OUT))->GetCheck())
                                            g_pPanelSet->m_bAddFrameLock48 = SUPPORT_24in_60out;
                                }
                                else
                                {
                                        g_pPanelSet->m_bAddFrameLock48 = SUPPORT_24in_50out;
                                }

                                g_pPanelSet->m_bAddFrameLock50 = ((CButton*)GetDlgItem(IDC_CHECK_SUPPORT_50))->GetCheck();
                                //GetDlgItem(IDC_CHECK_SHOW_100HZ)->EnableWindow(g_pPanelSet->m_bAddFrameLock50);
                                g_pPanelSet->Calc();
                                g_pPanelSet->UpdateItemUI();
                                EnablePalSpecItem();
                        }
                        else if (nCtrlID == IDC_RADIO_SUPPORT_24_IN_48_OUT)
                        {
                                g_pPanelSet->m_bAddFrameLock48 = SUPPORT_24in_48out;
                                g_pPanelSet->Calc();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_RADIO_SUPPORT_24_IN_50_OUT)
                        {
                                g_pPanelSet->m_bAddFrameLock48 = SUPPORT_24in_50out;
                                g_pPanelSet->Calc();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_RADIO_SUPPORT_24_IN_60_OUT)
                        {
                                g_pPanelSet->m_bAddFrameLock48 = SUPPORT_24in_60out;
                                g_pPanelSet->Calc();
                                g_pPanelSet->UpdateItemUI();
                        }
                       else if (nCtrlID == IDC_CHECK_FINE_TUNE_SETTING)
					   {
							g_pPanelSet->FT_bFineTunePanel = ((CButton*)GetDlgItem(IDC_CHECK_FINE_TUNE_SETTING))->GetCheck();

// 							if (!Connect)
//                             {
//                                 g_pPanelSet->FT_bFineTunePanel=FALSE;
//                                 ((CButton*)GetDlgItem(IDC_CHECK_FINE_TUNE_SETTING))->SetCheck(g_pPanelSet->FT_bFineTunePanel);
//                                 g_pPanelSet->UpdateItemUI();
//                                 AfxMessageBox("Warning!! Please connect TV first.");
//                              }
// 							else if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                             {
//                                 g_pPanelSet->UpdateFineTuneValue();
//                                 g_pPanelSet->SetFineTune();
//                                 g_pPanelSet->UpdateItemUI();
//                             }
//                             else
//                                 g_pPanelSet->UpdateItemUI();


			   }
                        break;
                case EN_CHANGE:
                        ((CEdit*)GetDlgItem(nCtrlID))->GetSel(nEdtSelStart, nEdtSelEnd);
                        if (nCtrlID == IDC_EDIT_REFDIV)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->m_nrefdiv[g_pPanelSet->m_nFrmRateMode] = atoi(szText);
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
//                                 else
//                                         g_pPanelSet->Calc();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_NDIV)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->m_nndiv[g_pPanelSet->m_nFrmRateMode] = atoi(szText);
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
//                                 else
//                                         g_pPanelSet->Calc();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_TXDIV)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->m_ntxdiv[g_pPanelSet->m_nFrmRateMode] = atoi(szText);
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
//                                 else
//                                 {
//                                         g_pPanelSet->m_nfddiv[g_pPanelSet->m_nFrmRateMode]=(((g_pPanelSet->m_ntxdiv[g_pPanelSet->m_nFrmRateMode]+1)*7)-1);
//                                         g_pPanelSet->Calc();
//                                 }
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_FDDIV)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->m_nfddiv[g_pPanelSet->m_nFrmRateMode] = atoi(szText);
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
//                                 else
//                                 {
//                                         g_pPanelSet->m_ntxdiv[g_pPanelSet->m_nFrmRateMode]=(((g_pPanelSet->m_nfddiv[g_pPanelSet->m_nFrmRateMode]+1)/7)-1);
//                                         if (g_pPanelSet->m_ntxdiv[g_pPanelSet->m_nFrmRateMode] < 0) g_pPanelSet->m_ntxdiv[g_pPanelSet->m_nFrmRateMode] = 0;
//                                         g_pPanelSet->Calc();
//                                 }
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_V_TOTAL_MAX_CLOCK)
                        {
                                if (g_pPanelSet->m_bLimitVtotal[g_pPanelSet->m_nFrmRateMode])
                                {
                                        g_pPanelSet->m_nVtotalMax[g_pPanelSet->m_nFrmRateMode] = GetDlgItemInt(IDC_EDIT_V_TOTAL_MAX_CLOCK);
                                        g_pPanelSet->Calc();
                                        g_pPanelSet->UpdateItemUI();
                                        }
                                else
                                        SetDlgItemInt(IDC_EDIT_V_TOTAL_MAX_CLOCK, g_pPanelSet->m_nVtotalMax[g_pPanelSet->m_nFrmRateMode]);
                        }
                        else if (nCtrlID == IDC_EDIT_BL_PWM_F)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                sscanf(szText, " %lf", &g_pPanelSet->m_dBLPWMFBase);
                                if (g_pPanelSet->m_dBLPWMFBase == 0) g_pPanelSet->m_dBLPWMFBase = 1;
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_BL_DARK)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->m_dPWMRatioMin = atoi(szText);
                                if (g_pPanelSet->m_dPWMRatioMin > 100) g_pPanelSet->m_dPWMRatioMin = 100;
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_BL_LIGHT)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->m_dPWMRatioMax = atoi(szText);
                                if (g_pPanelSet->m_dPWMRatioMax > 100) g_pPanelSet->m_dPWMRatioMax = 100;
                                g_pPanelSet->UpdateItemUI();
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
                                        g_pPanelSet->m_nHtotal[g_pPanelSet->m_nFrmRateMode] = atoi(szText);

//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
//                                 else
//                                 {
//                                         g_pPanelSet->CalcAutoSyncPosition(g_pPanelSet->m_nFrmRateMode, AUTO_CALC_SYNC_H);
//                                         g_pPanelSet->Calc();
//                                 }
                                g_pPanelSet->UpdateItemUI();

                        }
                        else if (nCtrlID == IDC_EDIT_H_ACTIVE)
                        {
                                nTemp = GetDlgItemInt(nCtrlID);
                                if (1>nTemp) break;
                                g_pPanelSet->m_nHactive = nTemp;
                                g_pPanelSet->Calc();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_H_S_S)
                        {
                                nTemp = GetDlgItemInt(nCtrlID);
                                if (nTemp<1) break;
                                g_pPanelSet->m_nPHSstart[g_pPanelSet->m_nFrmRateMode] = nTemp;
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
//                                 else
//                                         g_pPanelSet->Calc();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_H_S_E)
                        {
                                nTemp = GetDlgItemInt(nCtrlID);
                                if (1>nTemp) break;
                                g_pPanelSet->m_nPHSend[g_pPanelSet->m_nFrmRateMode] = nTemp;
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
//                                 else
//                                         g_pPanelSet->Calc();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_H_D_S)
                        {
                                nTemp = GetDlgItemInt(nCtrlID);
                                if (1>nTemp) break;
                                g_pPanelSet->m_nPHDstart[g_pPanelSet->m_nFrmRateMode] = nTemp;
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
//                                 else
//                                         g_pPanelSet->Calc();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_V_TOTAL)
                        {
                                nTemp = GetDlgItemInt(nCtrlID);
                                if (1>nTemp) break;
                                g_pPanelSet->m_nVtotal[g_pPanelSet->m_nFrmRateMode] = nTemp;
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
//                                 else
//                                 {
//                                         g_pPanelSet->CalcAutoSyncPosition(g_pPanelSet->m_nFrmRateMode, AUTO_CALC_SYNC_V);
//                                         g_pPanelSet->Calc();
//                                 }
                                g_pPanelSet->UpdateItemUI();

                        }
                        else if (nCtrlID == IDC_EDIT_V_ACTIVE)
                        {
                                nTemp = GetDlgItemInt(nCtrlID);
                                if (1>nTemp) break;
                                g_pPanelSet->m_nVactive = nTemp;
                                g_pPanelSet->Calc();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_V_S_S)
                        {
							    nTemp = GetDlgItemInt(nCtrlID);
                                if (nTemp<1) break;
                                g_pPanelSet->m_nPVSstart[g_pPanelSet->m_nFrmRateMode] = GetDlgItemInt(nCtrlID);
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
//                                 else
//                                     g_pPanelSet->Calc();
                                g_pPanelSet->UpdateItemUI();

                        }
                        else if (nCtrlID == IDC_EDIT_V_S_E)
                        {
                                nTemp = GetDlgItemInt(nCtrlID);
                                if (1>nTemp) break;
                                g_pPanelSet->m_nPVSend[g_pPanelSet->m_nFrmRateMode] = nTemp;
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
//                                 else
//                                     g_pPanelSet->Calc();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_V_D_S)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         if (strcmp(szText, "") == 0) break;
//                                         g_pPanelSet->m_nPVDstart[g_pPanelSet->m_nFrmRateMode]= atoi(szText);
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
//                                 else
//                                 {
//                                         if (strcmp(szText, "") == 0 || (atoi(szText) -g_pPanelSet->m_nPVSstart[g_pPanelSet->m_nFrmRateMode]) <9) break;
//                                         g_pPanelSet->m_nPVDstart[g_pPanelSet->m_nFrmRateMode] = atoi(szText) ;
//                                         if(g_pPanelSet->m_nPVDstart[g_pPanelSet->m_nFrmRateMode] -g_pPanelSet->m_nPVSstart[g_pPanelSet->m_nFrmRateMode] < 9)
//                                             g_pPanelSet->m_nPVDstart[g_pPanelSet->m_nFrmRateMode] = g_pPanelSet->m_nPVSstart[g_pPanelSet->m_nFrmRateMode] + 9;
//                                         g_pPanelSet->Calc();
//                                 }
                                g_pPanelSet->UpdateItemUI();

                        }
                        else if (nCtrlID == IDC_EDIT_V_D_E)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->m_nPVDend[g_pPanelSet->m_nFrmRateMode] = atoi(szText);
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->UpdateItemUI();
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_H_D_E)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->m_nPHDend[g_pPanelSet->m_nFrmRateMode] = atoi(szText);
                                //g_pPanelSet->Calc();
                                //g_pPanelSet->UpdateItemUI();
//                                 if (Connect && g_pPanelSet->FT_bFineTunePanel)
//                                 {
//                                         g_pPanelSet->UpdateFineTuneValue();
//                                         g_pPanelSet->SetFineTune();
//                                 }
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_PCLK_MAX)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->m_dPClkMax = atof(szText);
                                g_pPanelSet->CalcVerifyAndChecker();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_PCLK_MID)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->m_dPClkMid = atof(szText);
                                g_pPanelSet->CalcVerifyAndChecker();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_PCLK_MID_PAL)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->m_dPClkMidPal = atof(szText);
                                g_pPanelSet->CalcVerifyAndChecker();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_PCLK_MIN)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->m_dPClkMin = atof(szText);
                                g_pPanelSet->CalcVerifyAndChecker();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_H_TOTAL_MIN)
                        {
                                nTemp = GetDlgItemInt(nCtrlID);
                                if (1>nTemp) break;
                                g_pPanelSet->m_nHPeriodMin = nTemp;
                                g_pPanelSet->CalcVerifyAndChecker();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_H_TOTAL_MID)
                        {
                                g_pPanelSet->m_nHPeriodMid = GetDlgItemInt(IDC_EDIT_H_TOTAL_MID);
                        }
                        else if (nCtrlID == IDC_EDIT_H_TOTAL_MID_PAL)
                        {
                                g_pPanelSet->m_nHPeriodMidPal = GetDlgItemInt(IDC_EDIT_H_TOTAL_MID_PAL);
                        }
                        else if (nCtrlID == IDC_EDIT_H_TOTAL_MAX)
                        {
                                nTemp = GetDlgItemInt(nCtrlID);
                                if (1>nTemp) break;
                                g_pPanelSet->m_nHPeriodMax = nTemp;
                                g_pPanelSet->CalcVerifyAndChecker();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_V_TOTAL_MIN)
                        {
                                nTemp = GetDlgItemInt(nCtrlID);
                                if (1>nTemp) break;
                                g_pPanelSet->m_nVPeriodMin = nTemp;
                                g_pPanelSet->CalcVerifyAndChecker();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_V_TOTAL_MID)
                        {
                                g_pPanelSet->m_nVPeriodMid = GetDlgItemInt(IDC_EDIT_V_TOTAL_MID);
                        }
                        else if (nCtrlID == IDC_EDIT_V_TOTAL_MID_PAL)
                        {
                                g_pPanelSet->m_nVPeriodMidPal = GetDlgItemInt(IDC_EDIT_V_TOTAL_MID_PAL);
                        }
                        else if (nCtrlID == IDC_EDIT_V_TOTAL_MAX)
                        {
                                nTemp = GetDlgItemInt(nCtrlID);
                                if (1>nTemp) break;
                                g_pPanelSet->m_nVPeriodMax = nTemp;
                                g_pPanelSet->CalcVerifyAndChecker();
                                g_pPanelSet->UpdateItemUI();
                        }
                        else if (nCtrlID == IDC_EDIT_PANEL_SET_LABEL)
                        {
                                GetDlgItemText(IDC_EDIT_PANEL_SET_LABEL, g_pPanelSet->m_szLabel, 20);
                                g_pPanelSet->SetPanelSetValue();
                        }
                        else if (nCtrlID == IDC_EDIT_LVDS_TX_CLK_SWING)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->m_nTXClockSwing= atoi(szText);
                                g_pPanelSet->UpdateFineTuneValue();
//                                 if (Connect)
//                                 {
//                                     g_pPanelSet->SetFineTune();
//                                     g_pPanelSet->UpdateItemUI();
//                                 }
                        }
                        else if (nCtrlID == IDC_EDIT_LVDS_TX_SWING)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->m_nTXSwing = atoi(szText);
                                g_pPanelSet->UpdateFineTuneValue();
//                                 if (Connect)
//                                 {
//                                     g_pPanelSet->SetFineTune();
//                                     g_pPanelSet->UpdateItemUI();
//                                 }
                        }
						else if (nCtrlID==IDC_EDIT_DYN_BL_MIN)
						{
							GetDlgItemText(nCtrlID, szText, 32);
							g_pPanelSet->m_nDynBacklight_Min = atoi(szText);
							if (g_pPanelSet->m_nDynBacklight_Min > 100)
							{
								g_pPanelSet->m_nDynBacklight_Min = 100;   
								g_pPanelSet->UpdateItemUI();
							}
							else
								g_pPanelSet->SetPanelSetValue();
						}
						else if (nCtrlID==IDC_EDIT_DYN_BL_MAX)
						{
							GetDlgItemText(nCtrlID, szText, 32);
							g_pPanelSet->m_nDynBacklight_Max = atoi(szText);
							if (g_pPanelSet->m_nDynBacklight_Max > 100)
							{
								g_pPanelSet->m_nDynBacklight_Max = 100;
								g_pPanelSet->UpdateItemUI();
							}
							else
								g_pPanelSet->SetPanelSetValue();
						}
						else if (nCtrlID==IDC_EDIT_DYN_BL_NORMAL)
						{
							GetDlgItemText(nCtrlID, szText, 32);
							g_pPanelSet->m_nDynBacklight_Normal = atoi(szText);
							if (g_pPanelSet->m_nDynBacklight_Normal > 100)
							{
								g_pPanelSet->m_nDynBacklight_Normal = 100;   
								g_pPanelSet->UpdateItemUI();
							}
							else
								g_pPanelSet->SetPanelSetValue();
						}
                        ((CEdit*)GetDlgItem(nCtrlID))->SetSel(nEdtSelStart, nEdtSelEnd);
                        break;
        }
        return CDialog::OnCommand(wParam, lParam);
}

BOOL CPanelSetPanelDlg::PreTranslateMessage(MSG* pMsg)
{
        if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE)
                return TRUE;
        else
                return CDialog::PreTranslateMessage(pMsg);
}

void CPanelSetPanelDlg::OnShowPll()
{
        g_pPanelSet->ShowAllPLL();
        //g_pPanelSet->Calc();
        //g_pPanelSet->UpdateItemUI();
}

void CPanelSetPanelDlg::OnMatchPll()
{
        g_pPanelSet->MatchAllPLL();
}

HBRUSH CPanelSetPanelDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
        HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
        BOOL b24in60out=FALSE;

        switch(nCtlColor)
        {
                case CTLCOLOR_EDIT:
                if( pWnd->m_hWnd == GetDlgItem(IDC_EDIT_V_TOTAL_MAX_CLOCK)->m_hWnd )
                {
                        COLORREF cr = RGB(0, 255, 0);
                        if((g_pPanelSet->m_bAddFrameLock48 == SUPPORT_24in_48out && g_pPanelSet->m_nFrmRateMode == FR_48HZ) || (g_pPanelSet->m_bAddFrameLock48 == SUPPORT_24in_60out && g_pPanelSet->m_nFrmRateMode == FR_48HZ) || (g_pPanelSet->m_bAddFrameLock50 && g_pPanelSet->m_nFrmRateMode == FR_50HZ) || (g_pPanelSet->m_bAddFrameLock60 && g_pPanelSet->m_nFrmRateMode == FR_60HZ))
                        {
                                if(g_pPanelSet->m_bAddFrameLock48 == SUPPORT_24in_60out && g_pPanelSet->m_nFrmRateMode == FR_48HZ)
                                {
                                    g_pPanelSet->m_nFrmRateMode=FR_60HZ;
                                    b24in60out=TRUE;
                                }
                                if (g_pPanelSet->m_nVtotalMax[g_pPanelSet->m_nFrmRateMode] < g_pPanelSet->m_nVPeriodMin || g_pPanelSet->m_nVtotalMax[g_pPanelSet->m_nFrmRateMode] > g_pPanelSet->m_nVPeriodMax) 
									cr = RGB(224, 160, 0);
                                else if (g_pPanelSet->m_bLimitVtotal[g_pPanelSet->m_nFrmRateMode]) 
									cr = RGB(0, 255, 255);
                                if(b24in60out)
                                    g_pPanelSet->m_nFrmRateMode=FR_48HZ;
                        }
                        else
                        {
                                cr = RGB(255, 255, 255);
                        }
                        pDC->SetBkColor(cr);
                }
                break;
        }
        return hbr;
}

void CPanelSetPanelDlg::OnDeltaposSpinRefdiv(NMHDR* pNMHDR, LRESULT* pResult)
{
        NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

        g_pPanelSet->m_nrefdiv[g_pPanelSet->m_nFrmRateMode] += pNMUpDown->iDelta;
        if (g_pPanelSet->m_nrefdiv[g_pPanelSet->m_nFrmRateMode] < 0) g_pPanelSet->m_nrefdiv[g_pPanelSet->m_nFrmRateMode] = 0;
        else if (g_pPanelSet->m_nrefdiv[g_pPanelSet->m_nFrmRateMode] > 31) g_pPanelSet->m_nrefdiv[g_pPanelSet->m_nFrmRateMode] = 31;

//         if (Connect && g_pPanelSet->FT_bFineTunePanel)
//         {
//                 g_pPanelSet->UpdateFineTuneValue();
//                 g_pPanelSet->SetFineTune();
//                 g_pPanelSet->UpdateItemUI();
//         }
//         else
//         {
//                 g_pPanelSet->Calc();
//                 g_pPanelSet->UpdateItemUI();
//         }

        *pResult = 0;
}

void CPanelSetPanelDlg::OnDeltaposSpinNdiv(NMHDR* pNMHDR, LRESULT* pResult)
{
        NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
        int nDivLimit = 511;

        g_pPanelSet->m_nndiv[g_pPanelSet->m_nFrmRateMode] += pNMUpDown->iDelta;
        if (g_pPanelSet->m_nndiv[g_pPanelSet->m_nFrmRateMode] < 0) g_pPanelSet->m_nndiv[g_pPanelSet->m_nFrmRateMode] = 0;
        else if (g_pPanelSet->m_nndiv[g_pPanelSet->m_nFrmRateMode] > nDivLimit) g_pPanelSet->m_nndiv[g_pPanelSet->m_nFrmRateMode] = nDivLimit;

//         if (Connect && g_pPanelSet->FT_bFineTunePanel)
//         {
//                 g_pPanelSet->UpdateFineTuneValue();
//                 g_pPanelSet->SetFineTune();
//                 g_pPanelSet->UpdateItemUI();
//         }
//         else
//         {
//                 g_pPanelSet->Calc();
//                 g_pPanelSet->UpdateItemUI();
//         }

        *pResult = 0;
}

void CPanelSetPanelDlg::OnDeltaposSpinTxDiv(NMHDR* pNMHDR, LRESULT* pResult)
{
        NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
        int nDivLimit = 15;

        g_pPanelSet->m_ntxdiv[g_pPanelSet->m_nFrmRateMode] += pNMUpDown->iDelta;
        if (g_pPanelSet->m_ntxdiv[g_pPanelSet->m_nFrmRateMode] < 0) g_pPanelSet->m_ntxdiv[g_pPanelSet->m_nFrmRateMode] = 0;
        else if (g_pPanelSet->m_ntxdiv[g_pPanelSet->m_nFrmRateMode] > nDivLimit) g_pPanelSet->m_ntxdiv[g_pPanelSet->m_nFrmRateMode] = nDivLimit;

//         if (Connect && g_pPanelSet->FT_bFineTunePanel)
//         {
//                 g_pPanelSet->UpdateFineTuneValue();
//                 g_pPanelSet->SetFineTune();
//                 g_pPanelSet->UpdateItemUI();
//         }
//         else
//         {
//             g_pPanelSet->m_nfddiv[g_pPanelSet->m_nFrmRateMode]=(((g_pPanelSet->m_ntxdiv[g_pPanelSet->m_nFrmRateMode]+1)*7)-1);
//             g_pPanelSet->Calc();
//             g_pPanelSet->UpdateItemUI();
//         }

        *pResult = 0;
}

void CPanelSetPanelDlg::OnDeltaposSpinFdDiv(NMHDR* pNMHDR, LRESULT* pResult)
{
        NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
        int nDivLimit = 105;

        g_pPanelSet->m_nfddiv[g_pPanelSet->m_nFrmRateMode] += pNMUpDown->iDelta;
        if (g_pPanelSet->m_nfddiv[g_pPanelSet->m_nFrmRateMode] < 0) g_pPanelSet->m_nfddiv[g_pPanelSet->m_nFrmRateMode] = 0;
        else if (g_pPanelSet->m_nfddiv[g_pPanelSet->m_nFrmRateMode] > nDivLimit) g_pPanelSet->m_nfddiv[g_pPanelSet->m_nFrmRateMode] = nDivLimit;

//         if (Connect && g_pPanelSet->FT_bFineTunePanel)
//         {
//                 g_pPanelSet->UpdateFineTuneValue();
//                 g_pPanelSet->SetFineTune();
//                 g_pPanelSet->UpdateItemUI();
//         }
//         else
//         {
//                 g_pPanelSet->m_ntxdiv[g_pPanelSet->m_nFrmRateMode]=(((g_pPanelSet->m_nfddiv[g_pPanelSet->m_nFrmRateMode]+1)/7)-1);
//                 if (g_pPanelSet->m_ntxdiv[g_pPanelSet->m_nFrmRateMode] < 0) g_pPanelSet->m_ntxdiv[g_pPanelSet->m_nFrmRateMode] = 0;
//                 g_pPanelSet->Calc();
//                 g_pPanelSet->UpdateItemUI();
//         }

        *pResult = 0;
}

void CPanelSetPanelDlg::CreatePwrSeqTable()
{
        LVITEM lvi;
        int nIndex = 0, nSize;
        CRect rectPwrSeqList;

        CFont* pFont = g_pProgressDlg->GetFont();

        m_ctrlListPwrSeq.SetExtendedStyle(LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);
        m_ctrlListPwrSeq.SetFont(pFont);

        m_ctrlListPwrSeq.GetClientRect(&rectPwrSeqList);
        nSize = (rectPwrSeqList.Width());

        m_ctrlListPwrSeq.InsertColumn(0, "Delay Setting", LVCFMT_CENTER, nSize*80/100);
        m_ctrlListPwrSeq.InsertColumn(1, "(ms)", LVCFMT_CENTER, nSize*20/100);
        //m_ctrlListPwrSeq.InsertColumn(2, "Value", LVCFMT_LEFT, nSize*20/100);

        m_ctrlListPwrSeq.DeleteAllItems();
        while (nIndex < 4)
        {
                lvi.mask =  LVIF_IMAGE;
                lvi.iItem = nIndex;

                lvi.iSubItem = 0;
                m_ctrlListPwrSeq.InsertItem(&lvi);

                lvi.iSubItem = 1;
                m_ctrlListPwrSeq.SetItem(&lvi);

                //lvi.iSubItem = 2;
                //m_ctrlListPwrSeq.SetItem(&lvi);

                nIndex++;
        }
}

void CPanelSetPanelDlg::LoadPwrSeqImg()
{
        CRect rect;
        TCHAR szTempPath[MAX_PATH];
        GetTempPath(MAX_PATH, szTempPath);
        TCHAR szFile[MAX_PATH];
        srand((unsigned)time(NULL));
        sprintf(szFile, _T("%s%x.tmp"), szTempPath, rand()*1039+2363);

        // SiS Logo
        if (!ExtractResource(IDR_PWRSEQ, "IMAGE", szFile)) return;

        CDC* pDC=GetDlgItem(IDC_PWR_SEQ)->GetDC();
        GetDlgItem(IDC_PWR_SEQ)->GetClientRect(&rect);
        m_MemDCPwrSeq.DeleteDC();
        m_MemDCPwrSeq.CreateCompatibleDC(pDC);
        CBitmap MemBitmap, *pOldBit;
        MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
        pOldBit = m_MemDCPwrSeq.SelectObject(&MemBitmap);

        TCHAR strPath[MAX_PATH];
        memset(strPath,0,MAX_PATH);
        LPPICTURE lppi;
        BOOL bHadLoad;
        sprintf(strPath, szFile);
        bHadLoad=LoadPictureFile(strPath,&lppi);

        long hmWidth=0;
        long hmHeight=0;
        lppi->get_Height(&hmHeight);
        lppi->get_Width(&hmWidth);

        int nWidth,nHeight;
        nWidth=rect.Width();
        nHeight=rect.Height();

        lppi->Render(m_MemDCPwrSeq.m_hDC,nWidth,0,-nWidth,nHeight,hmWidth,hmHeight,-hmWidth,-hmHeight,&rect);

        lppi->Release();
        DeleteFile(szFile);

        MemBitmap.DeleteObject();

        GetDlgItem(IDC_PWR_SEQ)->ReleaseDC(pDC);
}

void CPanelSetPanelDlg::DrawPwrSeq()
{
        CRect rect;
        CDC* pDC=GetDlgItem(IDC_PWR_SEQ)->GetDC();
        GetDlgItem(IDC_PWR_SEQ)->GetClientRect(&rect);

        pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCPwrSeq, 0, 0, SRCCOPY);

        GetDlgItem(IDC_PWR_SEQ)->ReleaseDC(pDC);
}

void CPanelSetPanelDlg::OnPaint()
{
        CPaintDC dc(this); // device context for painting

        if (m_ctrlListPwrSeq.m_bModified) PwrSeqListModify();

        m_ctrlListPwrSeq.RedrawWindow();

        DrawPwrSeq();

        // Do not call CDialog::OnPaint() for painting messages
}

void CPanelSetPanelDlg::PwrSeqListModify()
{
        char szText[32];

        if (m_ctrlListPwrSeq.m_nSubItem == 1 && m_ctrlListPwrSeq.m_nItem < 4)
        {
                m_ctrlListPwrSeq.GetItemText(m_ctrlListPwrSeq.m_nItem, m_ctrlListPwrSeq.m_nSubItem, szText, 32);

                switch(m_ctrlListPwrSeq.m_nItem)
                {
                        case 0:
                                g_pPanelSet->m_nPPOnDelay = atoi(szText);
                                if (g_pPanelSet->m_nPPOnDelay > 4096) g_pPanelSet->m_nPPOnDelay = 4096;
                                break;
                        case 1:
                                g_pPanelSet->m_nPBLOnDelay = atoi(szText);
                                if (g_pPanelSet->m_nPBLOnDelay > 4096) g_pPanelSet->m_nPBLOnDelay = 4096;
                                break;
                        case 2:
                                g_pPanelSet->m_nPBLOffDelay = atoi(szText);
                                if (g_pPanelSet->m_nPBLOffDelay > 4096) g_pPanelSet->m_nPBLOffDelay = 4096;
                                break;
                        case 3:
                                g_pPanelSet->m_nPPOffDelay = atoi(szText);
                                if (g_pPanelSet->m_nPPOffDelay > 4096) g_pPanelSet->m_nPPOffDelay = 4096;
                                break;
                }
        }

        m_ctrlListPwrSeq.m_bModified = FALSE;
        g_pPanelSet->UpdateItemUI();
        SetPwrSeqItem();

}

void CPanelSetPanelDlg::SetPwrSeqItem()
{
        char szText[256];

        m_ctrlListPwrSeq.SetItemText(0, 0, "Panel power enable to LVDS power on (T2)");
        sprintf(szText, "%d", g_pPanelSet->m_nPPOnDelay);
        m_ctrlListPwrSeq.SetItemText(0, 1, szText);

        m_ctrlListPwrSeq.SetItemText(1, 0, "LVDS data enable to BackLight enable (T3)");
        sprintf(szText, "%d", g_pPanelSet->m_nPBLOnDelay);
        m_ctrlListPwrSeq.SetItemText(1, 1, szText);

        m_ctrlListPwrSeq.SetItemText(2, 0, "Backlight off to LVDS power down (T4)");
        sprintf(szText, "%d", g_pPanelSet->m_nPBLOffDelay);
        m_ctrlListPwrSeq.SetItemText(2, 1, szText);

        m_ctrlListPwrSeq.SetItemText(3, 0, "LVDS power down to Panel power off (T5)");
        sprintf(szText, "%d", g_pPanelSet->m_nPPOffDelay);
        m_ctrlListPwrSeq.SetItemText(3, 1, szText);

}

void CPanelSetPanelDlg::EnablePalSpecItem()
{
        int i;
        int nItem[] = { IDC_EDIT_PCLK_MID_PAL, IDC_EDIT_H_TOTAL_MID_PAL, IDC_EDIT_V_TOTAL_MID_PAL };
        BOOL bEnable = (g_pPanelSet->m_nCalcMethod == 2) & (g_pPanelSet->m_bAddFrameLock50);

        for (i = 0; i < sizeof(nItem)/sizeof(int); i++)
        {
                GetDlgItem(nItem[i])->EnableWindow(bEnable);
        }
}

void CPanelSetPanelDlg::OnGenPanelSet()
{
        if (!g_pPanelSet->CheckClock()) return;

        if (!g_pPanelSet->CheckVTotal()) return;

        if(g_pPanelSet->m_nCalcMethod == 0)
        {
            if (!g_pPanelSet->Check330PLL()) return;
        }
        if (!g_pPanelSet->CheckHFrontPorch()) return;


        CFileDialog dlg(FALSE, "h", "panel_setting.h", OFN_OVERWRITEPROMPT, "Panel Set Files|*.h|All Files|(*.*)|*.*||", this);
        if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

        if(dlg.DoModal() == IDOK)
        {
                g_pPanelSet->m_szFileName=PANEL_SETTING_FILE;
                g_pPanelSet->SavePanelSet((LPCTSTR)dlg.GetPathName());
        }
}

void CPanelSetPanelDlg::OnLoadPanelSet()
{
        CFileDialog dlg(TRUE, "h", "panel_setting.h", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, "Panel Set Files|*.h|All Files (*.*)|*.*||", this);
        if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
        if(dlg.DoModal() == IDOK)
        {
                char szFile[MAX_PATH] = "", szFilePath[MAX_PATH] = "", szFileINI[MAX_PATH] = "";
                sprintf(szFile, "%s", (PCTSTR)dlg.GetPathName());
                if (strstr(szFile, ".bin") != NULL)
                {
                        int nPos = strrchr(szFile, '\\') - szFile + 1;
                        strncat(szFilePath, szFile, nPos);
                        sprintf(szFileINI, "%stmp.ini", szFilePath);
                        PanelSetBin2INI(szFile, szFileINI);
                        g_pPanelSet->LoadPanelSetFile(szFileINI);
                }
                else
                        g_pPanelSet->LoadPanelSetFile(szFile);

                if (strstr(szFile, ".bin") != NULL)
                        DeleteFile(szFileINI);

                SetPwrSeqItem();
        }
}

void CPanelSetPanelDlg::OnCalcSync()
{
        if (!g_pPanelSet->CheckSpecBasic()) return;
        switch(g_pPanelSet->m_nCalcMethod)
        {
				case 0:
						g_pPanelSet->CalcMethodByAuto();
						break;
                case 1:
                        //g_pPanelSet->CalcMethodSync();
						g_pPanelSet->CalcMethodByHVtotal(CalcByVTotal);
                        break;
                case 2:
						g_pPanelSet->CalcMethodByHVtotal(CalcByHTotal);
                        //g_pPanelSet->CalcMethodPLL();
                        break;
                case 3:
                        g_pPanelSet->CalcMethodPLL();
                        break;
        }
}

void CPanelSetPanelDlg::OnSpinHT(NMHDR* pNMHDR, LRESULT* pResult)
{
        NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

        g_pPanelSet->m_nHtotal[g_pPanelSet->m_nFrmRateMode] += (2*pNMUpDown->iDelta);

//         if (Connect && g_pPanelSet->FT_bFineTunePanel)
//         {
//                 if (g_pPanelSet->m_nHtotal[g_pPanelSet->m_nFrmRateMode] < 10) g_pPanelSet->m_nHtotal[g_pPanelSet->m_nFrmRateMode] = 10;
// 
//                 g_pPanelSet->UpdateFineTuneValue();
//                 g_pPanelSet->SetFineTune();
//                 g_pPanelSet->UpdateItemUI();
//         }
//         else
//         {
//                 if (g_pPanelSet->m_nHtotal[g_pPanelSet->m_nFrmRateMode] < 1) g_pPanelSet->m_nHtotal[g_pPanelSet->m_nFrmRateMode] = 1;
//                 g_pPanelSet->Calc();
//                 g_pPanelSet->UpdateItemUI();
//         }

        *pResult = 0;
}

void CPanelSetPanelDlg::OnSpinVT(NMHDR* pNMHDR, LRESULT* pResult)
{
        NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

        g_pPanelSet->m_nVtotal[g_pPanelSet->m_nFrmRateMode] += pNMUpDown->iDelta;
        if (g_pPanelSet->m_nVtotal[g_pPanelSet->m_nFrmRateMode] < 1) g_pPanelSet->m_nVtotal[g_pPanelSet->m_nFrmRateMode] = 1;

//         if (Connect && g_pPanelSet->FT_bFineTunePanel)
//         {
//                 g_pPanelSet->UpdateFineTuneValue();
//                 g_pPanelSet->SetFineTune();
//                 g_pPanelSet->UpdateItemUI();
//         }
//         else
//         {
//                 g_pPanelSet->Calc();
//                 g_pPanelSet->UpdateItemUI();
//         }

        *pResult = 0;
}

void CPanelSetPanelDlg::OnSpinHPDS(NMHDR* pNMHDR, LRESULT* pResult)
{
        NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

        g_pPanelSet->m_nPHDstart[g_pPanelSet->m_nFrmRateMode] += pNMUpDown->iDelta;
        if (g_pPanelSet->m_nPHDstart[g_pPanelSet->m_nFrmRateMode] < 1) g_pPanelSet->m_nPHDstart[g_pPanelSet->m_nFrmRateMode] = 1;

		g_pPanelSet->m_nPHDend[g_pPanelSet->m_nFrmRateMode] = g_pPanelSet->m_nPHDstart[g_pPanelSet->m_nFrmRateMode] + g_pPanelSet->m_nHactive;

//         if (Connect && g_pPanelSet->FT_bFineTunePanel)
//         {
//                 g_pPanelSet->UpdateFineTuneValue();
//                 g_pPanelSet->SetFineTune();
//                  g_pPanelSet->UpdateItemUI();
//         }
//         else
//         {
//                 g_pPanelSet->Calc();
//                 g_pPanelSet->UpdateItemUI();
//         }

        *pResult = 0;
}

void CPanelSetPanelDlg::OnSpinVPDS(NMHDR* pNMHDR, LRESULT* pResult)
{
        NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;

        g_pPanelSet->m_nPVDstart[g_pPanelSet->m_nFrmRateMode] += pNMUpDown->iDelta;

		g_pPanelSet->m_nPVDend[g_pPanelSet->m_nFrmRateMode] = g_pPanelSet->m_nPVDstart[g_pPanelSet->m_nFrmRateMode] + g_pPanelSet->m_nVactive;

//         if (Connect && g_pPanelSet->FT_bFineTunePanel)
//         {
//                 if (g_pPanelSet->m_nPVDstart[g_pPanelSet->m_nFrmRateMode] < 1) g_pPanelSet->m_nPVDstart[g_pPanelSet->m_nFrmRateMode] = 1;
// 
//                 g_pPanelSet->UpdateFineTuneValue();
//                 g_pPanelSet->SetFineTune();
//                 g_pPanelSet->UpdateItemUI();
//         }
//         else
//         {
//                  if(g_pPanelSet->m_nPVDstart[g_pPanelSet->m_nFrmRateMode]  -g_pPanelSet->m_nPVSstart[g_pPanelSet->m_nFrmRateMode] <9)
//                     g_pPanelSet->m_nPVDstart[g_pPanelSet->m_nFrmRateMode]  = g_pPanelSet->m_nPVSstart[g_pPanelSet->m_nFrmRateMode] + 9;
//                 g_pPanelSet->Calc();
//                 g_pPanelSet->UpdateItemUI();
//         }

        *pResult = 0;
}

void CPanelSetPanelDlg::OnDropdownComboLvdsType()
{
        // Reset the dropped width
        CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_LVDS_TYPE);
        int nNumEntries = pCombo->GetCount();
        int nWidth = 0;
        CString str;

        CClientDC dc(this);
        int nSave = dc.SaveDC();
        dc.SelectObject(GetFont());

        int nScrollWidth = ::GetSystemMetrics(SM_CXVSCROLL);
        for (int i = 0; i < nNumEntries; i++)
        {
                pCombo->GetLBText(i, str);
                int nLength = dc.GetTextExtent(str).cx + nScrollWidth;
                nWidth = max(nWidth, nLength);
        }

        // Add margin space to the calculations
        nWidth += dc.GetTextExtent("0").cx;

        dc.RestoreDC(nSave);
        pCombo->SetDroppedWidth(nWidth);
}
void CPanelSetPanelDlg::OnGetFineTune()
{
//         if (Connect)
//         {
//                 if (IsCTRLpressed())
//                 {
//                         //add code !!
//                 }
//                 else
//                         g_pPanelSet->GetFineTune();
//         }
//         else
        {
                AfxMessageBox("Please connect TV first.");
                return;
        }
}
void CPanelSetPanelDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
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