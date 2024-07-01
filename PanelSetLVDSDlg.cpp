// PanelSetLVDSDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "PanelSetLVDSDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "PanelSetDlg.h"
extern CPanelSetDlg *g_pPanelSet;
CPanelSetLVDSDlg *m_pPanelSetLVDS;
/////////////////////////////////////////////////////////////////////////////
// CPanelSetPanelDlg dialog

CPanelSetLVDSDlg::CPanelSetLVDSDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPanelSetLVDSDlg::IDD, pParent)
{
        //{{AFX_DATA_INIT(CPanelSetLVDSDlg)
                // NOTE: the ClassWizard will add member initialization here
        //}}AFX_DATA_INIT
        m_pPanelSetLVDS = (CPanelSetLVDSDlg*) this;
}

void CPanelSetLVDSDlg::DoDataExchange(CDataExchange* pDX)
{
        CDialog::DoDataExchange(pDX);
        //{{AFX_DATA_MAP(CPanelSetLVDSDlg)
        //}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CPanelSetLVDSDlg, CDialog)
        //{{AFX_MSG_MAP(CPanelSetLVDSDlg)
        ON_BN_CLICKED(IDC_BTN_LOAD_LVDS_SETTING, OnLoadPanelSet)
        ON_BN_CLICKED(IDC_BTN_GEN_LVDS_SETTING, OnGenPanelSet)
        //ON_WM_PAINT()
        //ON_WM_HSCROLL()
        //ON_WM_DESTROY()
        //}}AFX_MSG_MAP
END_MESSAGE_MAP()
/////////////////////////////////////////////////////////////////////////////
// CPanelSetLVDSDlg message handlers

BOOL CPanelSetLVDSDlg::OnInitDialog()
{
        CDialog::OnInitDialog();

        return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CPanelSetLVDSDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
        WORD wNotify = (WORD)HIWORD(wParam);
        int nCtrlID = (int)LOWORD(wParam);
        int nTemp = 0;
        char szText[32];
        int nPreMap, nPostMap;
        int nEdtSelStart, nEdtSelEnd;

        switch (wNotify)
        {
                case CBN_SELCHANGE:
                        if (nCtrlID == IDC_COMBO_LVDS_LINK_SWAP)
                        {
                                g_pPanelSet->m_nLVDSLinkSwap = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_LINK_SWAP))->GetCurSel();
                                g_pPanelSet->UpdateItemUI();
                                g_pPanelSet->UpdateLVDSMap();
                                //if (Connect) g_pPanelSet->SetFineTune();
                        }
                        else if (nCtrlID == IDC_COMBO_LVDS_EVEN_0)
                        {
                                if(g_pPanelSet->m_nLVDSLinkSwap)
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[1][0];
                                        g_pPanelSet->m_nLVDSMapPin[1][0] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_0))->GetCurSel();
                                }
                                else
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[0][0];
                                        g_pPanelSet->m_nLVDSMapPin[0][0] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_0))->GetCurSel();
                                }
                                nPostMap= ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_0))->GetCurSel();
                                FindLVDSMap(nPreMap,nPostMap,TRUE);
                                g_pPanelSet->SetPanelSetValue();
                        }
                        else if (nCtrlID == IDC_COMBO_LVDS_EVEN_1)
                        {
                                if(g_pPanelSet->m_nLVDSLinkSwap)
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[1][1];
                                        g_pPanelSet->m_nLVDSMapPin[1][1] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_1))->GetCurSel();
                                }
                                else
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[0][1];
                                        g_pPanelSet->m_nLVDSMapPin[0][1] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_1))->GetCurSel();
                                }
                                nPostMap= ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_1))->GetCurSel();
                                FindLVDSMap(nPreMap,nPostMap,TRUE);
                                g_pPanelSet->SetPanelSetValue();
                        }
                        else if (nCtrlID == IDC_COMBO_LVDS_EVEN_2)
                        {
                                if(g_pPanelSet->m_nLVDSLinkSwap)
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[1][2];
                                        g_pPanelSet->m_nLVDSMapPin[1][2] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_2))->GetCurSel();
                                }
                                else
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[0][2];
                                        g_pPanelSet->m_nLVDSMapPin[0][2] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_2))->GetCurSel();
                                }
                                nPostMap= ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_2))->GetCurSel();
                                FindLVDSMap(nPreMap,nPostMap,TRUE);
                                g_pPanelSet->SetPanelSetValue();
                        }
                        else if (nCtrlID == IDC_COMBO_LVDS_EVEN_3)
                        {
                                if(g_pPanelSet->m_nLVDSLinkSwap)
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[1][3];
                                        g_pPanelSet->m_nLVDSMapPin[1][3] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_3))->GetCurSel();
                                }
                                else
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[0][3];
                                        g_pPanelSet->m_nLVDSMapPin[0][3] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_3))->GetCurSel();
                                }
                                nPostMap= ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_3))->GetCurSel();
                                FindLVDSMap(nPreMap,nPostMap,TRUE);
                                g_pPanelSet->SetPanelSetValue();
                        }
                        else if (nCtrlID == IDC_COMBO_LVDS_EVEN_4)
                        {
                                if(g_pPanelSet->m_nLVDSLinkSwap)
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[1][4];
                                        g_pPanelSet->m_nLVDSMapPin[1][4] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_4))->GetCurSel();
                                }
                                else
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[0][4];
                                        g_pPanelSet->m_nLVDSMapPin[0][4] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_4))->GetCurSel();
                                }
                                nPostMap= ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_4))->GetCurSel();
                                FindLVDSMap(nPreMap,nPostMap,TRUE);
                                g_pPanelSet->SetPanelSetValue();
                        }
                        else if (nCtrlID == IDC_COMBO_LVDS_EVEN_5)
                        {
                                if(g_pPanelSet->m_nLVDSLinkSwap)
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[1][5];
                                        g_pPanelSet->m_nLVDSMapPin[1][5] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_5))->GetCurSel();
                                }
                                else
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[0][5];
                                        g_pPanelSet->m_nLVDSMapPin[0][5] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_5))->GetCurSel();
                                }
                                nPostMap= ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_5))->GetCurSel();
                                FindLVDSMap(nPreMap,nPostMap,TRUE);
                                g_pPanelSet->SetPanelSetValue();
                        }
                        else if (nCtrlID == IDC_COMBO_LVDS_EVEN_6)
                        {
                                if(g_pPanelSet->m_nLVDSLinkSwap)
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[1][6];
                                        g_pPanelSet->m_nLVDSMapPin[1][6] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_6))->GetCurSel();
                                }
                                else
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[0][6];
                                        g_pPanelSet->m_nLVDSMapPin[0][6] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_6))->GetCurSel();
                                }
                                nPostMap= ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_EVEN_6))->GetCurSel();
                                FindLVDSMap(nPreMap,nPostMap,TRUE);
                                g_pPanelSet->SetPanelSetValue();
                        }
                        else if (nCtrlID == IDC_COMBO_LVDS_ODD_0)
                        {
                                if(g_pPanelSet->m_nLVDSLinkSwap)
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[0][0];
                                        g_pPanelSet->m_nLVDSMapPin[0][0] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_0))->GetCurSel();
                                }
                                else
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[1][0];
                                        g_pPanelSet->m_nLVDSMapPin[1][0] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_0))->GetCurSel();
                                }
                                nPostMap= ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_0))->GetCurSel();
                                FindLVDSMap(nPreMap,nPostMap,FALSE);
                                g_pPanelSet->SetPanelSetValue();
                        }
                        else if (nCtrlID == IDC_COMBO_LVDS_ODD_1)
                        {
                                if(g_pPanelSet->m_nLVDSLinkSwap)
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[0][1];
                                        g_pPanelSet->m_nLVDSMapPin[0][1] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_1))->GetCurSel();
                                }
                                else
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[1][1];
                                        g_pPanelSet->m_nLVDSMapPin[1][1] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_1))->GetCurSel();
                                }
                                nPostMap= ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_1))->GetCurSel();
                                FindLVDSMap(nPreMap,nPostMap,FALSE);
                                g_pPanelSet->SetPanelSetValue();
                        }
                        else if (nCtrlID == IDC_COMBO_LVDS_ODD_2)
                        {
                                if(g_pPanelSet->m_nLVDSLinkSwap)
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[0][2];
                                        g_pPanelSet->m_nLVDSMapPin[0][2] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_2))->GetCurSel();
                                }
                                else
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[1][2];
                                        g_pPanelSet->m_nLVDSMapPin[1][2] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_2))->GetCurSel();
                                }
                                nPostMap= ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_2))->GetCurSel();
                                FindLVDSMap(nPreMap,nPostMap,FALSE);
                                g_pPanelSet->SetPanelSetValue();
                        }
                        else if (nCtrlID == IDC_COMBO_LVDS_ODD_3)
                        {
                                if(g_pPanelSet->m_nLVDSLinkSwap)
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[0][3];
                                        g_pPanelSet->m_nLVDSMapPin[0][3] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_3))->GetCurSel();
                                }
                                else
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[1][3];
                                        g_pPanelSet->m_nLVDSMapPin[1][3] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_3))->GetCurSel();
                                }
                                nPostMap= ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_3))->GetCurSel();
                                FindLVDSMap(nPreMap,nPostMap,FALSE);
                                g_pPanelSet->SetPanelSetValue();
                        }
                        else if (nCtrlID == IDC_COMBO_LVDS_ODD_4)
                        {
                                if(g_pPanelSet->m_nLVDSLinkSwap)
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[0][4];
                                        g_pPanelSet->m_nLVDSMapPin[0][4] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_4))->GetCurSel();
                                }
                                else
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[1][4];
                                        g_pPanelSet->m_nLVDSMapPin[1][4] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_4))->GetCurSel();
                                }
                                nPostMap= ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_4))->GetCurSel();
                                FindLVDSMap(nPreMap,nPostMap,FALSE);
                                g_pPanelSet->SetPanelSetValue();
                        }
                        else if (nCtrlID == IDC_COMBO_LVDS_ODD_5)
                        {
                                if(g_pPanelSet->m_nLVDSLinkSwap)
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[0][5];
                                        g_pPanelSet->m_nLVDSMapPin[0][5] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_5))->GetCurSel();
                                }
                                else
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[1][5];
                                        g_pPanelSet->m_nLVDSMapPin[1][5] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_5))->GetCurSel();
                                }
                                nPostMap= ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_5))->GetCurSel();
                                FindLVDSMap(nPreMap,nPostMap,FALSE);
                                g_pPanelSet->SetPanelSetValue();
                        }
                        else if (nCtrlID == IDC_COMBO_LVDS_ODD_6)
                        {
                                if(g_pPanelSet->m_nLVDSLinkSwap)
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[0][6];
                                        g_pPanelSet->m_nLVDSMapPin[0][6] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_6))->GetCurSel();
                                }
                                else
                                {
                                        nPreMap= g_pPanelSet->m_nLVDSMapPin[1][6];
                                        g_pPanelSet->m_nLVDSMapPin[1][6] = ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_6))->GetCurSel();
                                }
                                nPostMap= ((CComboBox*)GetDlgItem(IDC_COMBO_LVDS_ODD_6))->GetCurSel();
                                FindLVDSMap(nPreMap,nPostMap,FALSE);
                                g_pPanelSet->SetPanelSetValue();
                        }
                        break;
                case EN_CHANGE:
                        ((CEdit*)GetDlgItem(nCtrlID))->GetSel(nEdtSelStart, nEdtSelEnd);
                        if (nCtrlID == IDC_EDIT_LVDS_TX_CLK_SWING)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->m_nTXClockSwing= atoi(szText);
                                g_pPanelSet->SetPanelSetValue();
                        }
                        else if (nCtrlID == IDC_EDIT_LVDS_TX_SWING)
                        {
                                GetDlgItemText(nCtrlID, szText, 32);
                                if (strcmp(szText, "") == 0) break;
                                g_pPanelSet->m_nTXSwing = atoi(szText);
                                g_pPanelSet->SetPanelSetValue();
                        }
                        ((CEdit*)GetDlgItem(nCtrlID))->SetSel(nEdtSelStart, nEdtSelEnd);
                        break;
        }
        return CDialog::OnCommand(wParam, lParam);
}

void CPanelSetLVDSDlg::FindLVDSMap(int nPreLvdsMap, int nPostLvdsMap, BOOL bEvenOdd)
{
        int i,j=0;
        if(bEvenOdd)
        {
                for( i = LVDS_EVEN_0 ; i <= LVDS_EVEN_6 ; i++)
                {
                        if(nPostLvdsMap == atoi(g_pPanelSet->m_LvdsSet[i].szValue))
                        {
                                if(g_pPanelSet->m_nLVDSLinkSwap)
                                        g_pPanelSet->m_nLVDSMapPin[1][j]=nPreLvdsMap;
                                else
                                        g_pPanelSet->m_nLVDSMapPin[0][j]=nPreLvdsMap;
                        }
                        j++;
                }
        }
        else
        {
                for( i = LVDS_ODD_0 ; i <= LVDS_ODD_6 ; i++)
                {
                        if(nPostLvdsMap == atoi(g_pPanelSet->m_LvdsSet[i].szValue))
                        {
                                if(g_pPanelSet->m_nLVDSLinkSwap)
                                        g_pPanelSet->m_nLVDSMapPin[0][j]=nPreLvdsMap;
                                else
                                        g_pPanelSet->m_nLVDSMapPin[1][j]=nPreLvdsMap;
                        }
                        j++;
                }
        }
}

BOOL CPanelSetLVDSDlg::PreTranslateMessage(MSG* pMsg)
{
        if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE)
                return TRUE;
        else
                return CDialog::PreTranslateMessage(pMsg);
}

void CPanelSetLVDSDlg::OnLoadPanelSet()
{
        CFileDialog dlg(TRUE, "h", "lvds_setting.h", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, "Panel Set Files |*.h|All Files (*.*)|*.*||", this);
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
        }
}

void CPanelSetLVDSDlg::OnGenPanelSet()
{
        CFileDialog dlg(FALSE, "h", "lvds_setting.h", OFN_OVERWRITEPROMPT, "Panel Set Files |*.h|All Files (*.*)|*.*||", this);
        if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

        if(dlg.DoModal() == IDOK)
        {
                g_pPanelSet->m_szFileName=LVDS_SETTING_FILE;
                g_pPanelSet->SavePanelSet((LPCTSTR)dlg.GetPathName());

        }
}

