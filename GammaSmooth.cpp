#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "FineTuneDlg.h"
#include "GammaSmooth.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CFineTuneDlg *m_pFineTune;
char szFlag[3][16] = {"", "First", "Last"};
/////////////////////////////////////////////////////////////////////////////
// CGammaSmooth dialog


CGammaSmooth::CGammaSmooth(CWnd* pParent /*=NULL*/)
	: CDialog(CGammaSmooth::IDD, pParent)
{
	//{{AFX_DATA_INIT(CGammaSmooth)
	m_nSmoothIntervalCmbIndex = -1;
	m_nSmoothStartCmbIndex = -1;
	m_nSmoothEndCmbIndex = -1;
	m_bSmoothG = FALSE;
	m_bSmoothB = FALSE;
	m_bSmoothR = FALSE;
	//}}AFX_DATA_INIT
	m_bFirstPTEnable = FALSE;
	m_bLastPTEnable = FALSE;
	m_nSmoothInterval = 32;
	m_nSmoothStartIndex = 0;
	m_nSmoothEndIndex = GAMMA_LEVEL_TOTAL-1;
}


void CGammaSmooth::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CGammaSmooth)
	DDX_Control(pDX, IDC_LIST_SMOOTH_POINT, m_ctrlListSmoothPoint);
	DDX_CBIndex(pDX, IDC_COMBO_SMOOTH_INTERVAL, m_nSmoothIntervalCmbIndex);
	DDX_CBIndex(pDX, IDC_COMBO_SMOOTH_START_INDEX, m_nSmoothStartCmbIndex);
	DDX_CBIndex(pDX, IDC_COMBO_SMOOTH_END_INDEX, m_nSmoothEndCmbIndex);
	DDX_Check(pDX, IDC_CHECK_SMOOTH_G, m_bSmoothG);
	DDX_Check(pDX, IDC_CHECK_SMOOTH_B, m_bSmoothB);
	DDX_Check(pDX, IDC_CHECK_SMOOTH_R, m_bSmoothR);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CGammaSmooth, CDialog)
	//{{AFX_MSG_MAP(CGammaSmooth)
	ON_BN_CLICKED(IDC_BTN_SMOOTH_GAMMA, OnSmoothGamma)
	ON_WM_PAINT()
	ON_NOTIFY(NM_RCLICK, IDC_LIST_SMOOTH_POINT, OnRclickListSmoothPoint)
	ON_BN_CLICKED(IDC_BTN_CUSTOM_SMOOTH, OnCustomSmooth)
	ON_NOTIFY(NM_CLICK, IDC_LIST_SMOOTH_POINT, OnClickListSmoothPoint)
	ON_BN_CLICKED(IDC_BTN_LOAD_FILE, OnLoadFile)
	ON_BN_CLICKED(IDC_BTN_SAVE_FILE, OnSaveFile)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CGammaSmooth message handlers

BOOL CGammaSmooth::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	InitSmoothInterval((CComboBox*)GetDlgItem(IDC_COMBO_SMOOTH_INTERVAL));
	InitSmoothStartIndex((CComboBox*)GetDlgItem(IDC_COMBO_SMOOTH_START_INDEX));
	InitSmoothEndIndex((CComboBox*)GetDlgItem(IDC_COMBO_SMOOTH_END_INDEX));

	CreateSmoothPointTable();
	m_ctrlListSmoothPoint.m_bMaskSubItemEditableEnable = TRUE;
	m_ctrlListSmoothPoint.m_ulMaskSubItemEditable = 32;
	m_ctrlListSmoothPoint.m_bIsDouble = FALSE;
	m_ctrlListSmoothPoint.m_bEnableDelKey = TRUE;

	RestoreList(m_ctrlListSmoothPoint, m_tabSmooth);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CGammaSmooth::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	char szText[32];
	int nIndex = 0;
	
	switch (wNotify)
	{
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_SMOOTH_INTERVAL)
		{
			nIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_SMOOTH_INTERVAL))->GetCurSel();
			
			((CComboBox*)GetDlgItem(IDC_COMBO_SMOOTH_INTERVAL))->GetLBText(nIndex, szText);
			m_nSmoothInterval = atoi(szText);
			
			InitSmoothStartIndex((CComboBox*)GetDlgItem(IDC_COMBO_SMOOTH_START_INDEX));
			InitSmoothEndIndex((CComboBox*)GetDlgItem(IDC_COMBO_SMOOTH_END_INDEX));
		}
		else if (nCtrlID == IDC_COMBO_SMOOTH_START_INDEX)
		{
			nIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_SMOOTH_START_INDEX))->GetCurSel();
			
			((CComboBox*)GetDlgItem(IDC_COMBO_SMOOTH_START_INDEX))->GetLBText(nIndex, szText);
			m_nSmoothStartIndex = atoi(szText);
		}
		else if (nCtrlID == IDC_COMBO_SMOOTH_END_INDEX)
		{
			nIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_SMOOTH_END_INDEX))->GetCurSel();
			
			((CComboBox*)GetDlgItem(IDC_COMBO_SMOOTH_END_INDEX))->GetLBText(nIndex, szText);
			m_nSmoothEndIndex = atoi(szText);
		}
		break;
	case EN_CHANGE:		
		break;
	case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
		if (nCtrlID == 1)
			return TRUE;
		
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CGammaSmooth::InitSmoothInterval(CComboBox* pCombo) 
{
	pCombo->AddString("4");
	pCombo->AddString("8");
	pCombo->AddString("16");
	pCombo->AddString("32");
	pCombo->AddString("64");
	pCombo->AddString("128");
	pCombo->AddString("256");
}

void CGammaSmooth::InitSmoothStartIndex(CComboBox* pCombo) 
{
	int i, nIndex, nGetIndex = 0;
	char szText[32];
	
	for (i = pCombo->GetCount()-1; i >= 0; i--)
	{
		pCombo->DeleteString(i);
	}
	
	for (i = 0; i <= m_nSmoothInterval; i++)
	{
		if (i != m_nSmoothInterval)
			nIndex = GAMMA_LEVEL_TOTAL*i/m_nSmoothInterval;
		else
			nIndex = GAMMA_LEVEL_TOTAL-1;
		if (nIndex == m_nSmoothStartIndex) nGetIndex = i;
		sprintf(szText, "%d", nIndex);
		pCombo->AddString(szText);
	}
	
	pCombo->SetCurSel(nGetIndex);
	pCombo->GetLBText(nGetIndex, szText);
	m_nSmoothStartIndex = atoi(szText);
}

void CGammaSmooth::InitSmoothEndIndex(CComboBox* pCombo) 
{
	int i, nIndex, nGetIndex = m_nSmoothInterval;
	char szText[32];
	
	for (i = pCombo->GetCount()-1; i >= 0; i--)
	{
		pCombo->DeleteString(i);
	}
	
	for (i = 0; i <= m_nSmoothInterval; i++)
	{
		if (i != m_nSmoothInterval)
			nIndex = GAMMA_LEVEL_TOTAL*i/m_nSmoothInterval;
		else
			nIndex = GAMMA_LEVEL_TOTAL-1;
		if (nIndex == m_nSmoothEndIndex) nGetIndex = i;
		sprintf(szText, "%d", nIndex);
		pCombo->AddString(szText);
	}
	
	pCombo->SetCurSel(nGetIndex);
	pCombo->GetLBText(nGetIndex, szText);
	m_nSmoothEndIndex = atoi(szText);
}

BOOL CGammaSmooth::SmoothGammaCount(int bUpdateR,int bUpdateG,int bUpdateB) 
{
	int i, j, nIndex, nInterval = (GAMMA_LEVEL_TOTAL/m_nSmoothInterval);
	POSITION pos;
	CFoldPointList pSList, pTList;
	CFoldPoint *pFold, *pFoldT;
	BOOL bModified = FALSE;

	COLORRGB prgbGamma[GAMMA_LEVEL_TOTAL];

	for (i = 0; i<GAMMA_LEVEL_TOTAL; i++)
	{
		prgbGamma[i].dR = g_prgbGamma[i].dR;
		prgbGamma[i].dG = g_prgbGamma[i].dG;
		prgbGamma[i].dB = g_prgbGamma[i].dB;
	}

	// Smooth R
	if (bUpdateR)
	{
		nIndex = 0;
		while (nIndex < GAMMA_LEVEL_TOTAL)
		{
			pFold = new CFoldPoint;
			pFold->X = nIndex;
			pFold->Y = prgbGamma[nIndex].dR;
			pSList.AddTail(pFold);

			nIndex = nIndex+nInterval;
		}
		pFold = new CFoldPoint;
		pFold->X = GAMMA_LEVEL_TOTAL-1;
		pFold->Y = prgbGamma[GAMMA_LEVEL_TOTAL-1].dR;
		pSList.AddTail(pFold);

		SPLine(&pSList,&pTList,(nInterval-1),1);
		pos=pTList.FindIndex(0);
		for (i = 0; i < nIndex-nInterval; i++)
		{
			pFoldT=pTList.GetNext(pos);
			prgbGamma[(int)pFoldT->X].dR = pFoldT->Y;
			if (prgbGamma[(int)pFoldT->X].dR < 0) prgbGamma[(int)pFoldT->X].dR = 0;
			else if (prgbGamma[(int)pFoldT->X].dR > GAMMA_LEVEL_TOTAL-1) prgbGamma[(int)pFoldT->X].dR = GAMMA_LEVEL_TOTAL-1;
		}
		pos=pTList.FindIndex(0);
		for (j = 0; j < pTList.GetCount(); j++)
		{
			pFoldT=pTList.GetNext(pos);
			free(pFoldT);
		}
		pTList.RemoveAll();
		SPLine(&pSList,&pTList,(GAMMA_LEVEL_TOTAL-1-nIndex+nInterval-1),1);
		pos=pTList.FindIndex(pTList.GetCount()-GAMMA_LEVEL_TOTAL+nIndex-nInterval);
		for (i = nIndex-nInterval; i < GAMMA_LEVEL_TOTAL; i++)
		{
			pFoldT=pTList.GetNext(pos);
			prgbGamma[(int)pFoldT->X].dR = pFoldT->Y;
			if (prgbGamma[(int)pFoldT->X].dR < 0) prgbGamma[(int)pFoldT->X].dR = 0;
			else if (prgbGamma[(int)pFoldT->X].dR > GAMMA_LEVEL_TOTAL-1) prgbGamma[(int)pFoldT->X].dR = GAMMA_LEVEL_TOTAL-1;
		}
		pos=pTList.FindIndex(0);
		for (j = 0; j < pTList.GetCount(); j++)
		{
			pFoldT=pTList.GetNext(pos);
			free(pFoldT);
		}
		pTList.RemoveAll();
		pos=pSList.FindIndex(0);
		for (j = 0; j < pSList.GetCount(); j++)
		{
			pFold=pSList.GetNext(pos);
			free(pFold);
		}
		pSList.RemoveAll();

		bModified = TRUE;
	}

	// Smooth G
	if (bUpdateG)
	{
		nIndex = 0;
		while (nIndex < GAMMA_LEVEL_TOTAL)
		{
			pFold = new CFoldPoint;
			pFold->X = nIndex;
			pFold->Y = prgbGamma[nIndex].dG;
			pSList.AddTail(pFold);

			nIndex = nIndex+nInterval;
		}
		pFold = new CFoldPoint;
		pFold->X = GAMMA_LEVEL_TOTAL-1;
		pFold->Y = prgbGamma[GAMMA_LEVEL_TOTAL-1].dG;
		pSList.AddTail(pFold);

		SPLine(&pSList,&pTList,(nInterval-1),1);
		pos=pTList.FindIndex(0);
		for (i = 0; i < nIndex-nInterval; i++)
		{
			pFoldT=pTList.GetNext(pos);
			prgbGamma[(int)pFoldT->X].dG = pFoldT->Y;

			if (prgbGamma[(int)pFoldT->X].dG < 0) prgbGamma[(int)pFoldT->X].dG = 0;
			else if (prgbGamma[(int)pFoldT->X].dG > GAMMA_LEVEL_TOTAL-1) prgbGamma[(int)pFoldT->X].dG = GAMMA_LEVEL_TOTAL-1;
		}
		pos=pTList.FindIndex(0);
		for (j = 0; j < pTList.GetCount(); j++)
		{
			pFoldT=pTList.GetNext(pos);
			free(pFoldT);
		}
		pTList.RemoveAll();
		SPLine(&pSList,&pTList,(GAMMA_LEVEL_TOTAL-1-nIndex+nInterval-1),1);
		pos=pTList.FindIndex(pTList.GetCount()-GAMMA_LEVEL_TOTAL+nIndex-nInterval);
		for (i = nIndex-nInterval; i < GAMMA_LEVEL_TOTAL; i++)
		{
			pFoldT=pTList.GetNext(pos);
			prgbGamma[(int)pFoldT->X].dG = pFoldT->Y;

			if (prgbGamma[(int)pFoldT->X].dG < 0) prgbGamma[(int)pFoldT->X].dG = 0;
			else if (prgbGamma[(int)pFoldT->X].dG > GAMMA_LEVEL_TOTAL-1) prgbGamma[(int)pFoldT->X].dG = GAMMA_LEVEL_TOTAL-1;
		}
		pos=pTList.FindIndex(0);
		for (j = 0; j < pTList.GetCount(); j++)
		{
			pFoldT=pTList.GetNext(pos);
			free(pFoldT);
		}
		pTList.RemoveAll();
		pos=pSList.FindIndex(0);
		for (j = 0; j < pSList.GetCount(); j++)
		{
			pFold=pSList.GetNext(pos);
			free(pFold);
		}
		pSList.RemoveAll();
		bModified = TRUE;
	}

	// Smooth B
	if (bUpdateB)
	{
		nIndex = 0;
		while (nIndex < GAMMA_LEVEL_TOTAL)
		{
			pFold = new CFoldPoint;
			pFold->X = nIndex;
			pFold->Y = prgbGamma[nIndex].dB;
			pSList.AddTail(pFold);

			nIndex = nIndex+nInterval;
		}
		pFold = new CFoldPoint;
		pFold->X = GAMMA_LEVEL_TOTAL-1;
		pFold->Y = prgbGamma[GAMMA_LEVEL_TOTAL-1].dB;
		pSList.AddTail(pFold);

		SPLine(&pSList,&pTList,(nInterval-1),1);
		pos=pTList.FindIndex(0);
		for (i = 0; i < nIndex-nInterval; i++)
		{
			pFoldT=pTList.GetNext(pos);
			prgbGamma[(int)pFoldT->X].dB = pFoldT->Y;

			if (prgbGamma[(int)pFoldT->X].dB < 0) prgbGamma[(int)pFoldT->X].dB = 0;
			else if (prgbGamma[(int)pFoldT->X].dB > GAMMA_LEVEL_TOTAL-1) prgbGamma[(int)pFoldT->X].dB = GAMMA_LEVEL_TOTAL-1;
		}
		pos=pTList.FindIndex(0);
		for (j = 0; j < pTList.GetCount(); j++)
		{
			pFoldT=pTList.GetNext(pos);
			free(pFoldT);
		}
		pTList.RemoveAll();
		SPLine(&pSList,&pTList,(GAMMA_LEVEL_TOTAL-1-nIndex+nInterval-1),1);
		pos=pTList.FindIndex(pTList.GetCount()-GAMMA_LEVEL_TOTAL+nIndex-nInterval);
		for (i = nIndex-nInterval; i < GAMMA_LEVEL_TOTAL; i++)
		{
			pFoldT=pTList.GetNext(pos);
			prgbGamma[(int)pFoldT->X].dB = pFoldT->Y;

			if (prgbGamma[(int)pFoldT->X].dB < 0) prgbGamma[(int)pFoldT->X].dB = 0;
			else if (prgbGamma[(int)pFoldT->X].dB > GAMMA_LEVEL_TOTAL-1) prgbGamma[(int)pFoldT->X].dB = GAMMA_LEVEL_TOTAL-1;
		}
		pos=pTList.FindIndex(0);
		for (j = 0; j < pTList.GetCount(); j++)
		{
			pFoldT=pTList.GetNext(pos);
			free(pFoldT);
		}
		pTList.RemoveAll();
		pos=pSList.FindIndex(0);
		for (j = 0; j < pSList.GetCount(); j++)
		{
			pFold=pSList.GetNext(pos);
			free(pFold);
		}
		pSList.RemoveAll();
		bModified = TRUE;
	}

	for (i = m_nSmoothStartIndex; i<=m_nSmoothEndIndex; i++)
	{
		g_prgbGamma[i].dR = prgbGamma[i].dR;
		g_prgbGamma[i].dG = prgbGamma[i].dG;
		g_prgbGamma[i].dB = prgbGamma[i].dB;
	}
	return bModified;
}

void CGammaSmooth::OnSmoothGamma() 
{
	BOOL bModified = FALSE;
	bModified = SmoothGammaCount(((CButton*)GetDlgItem(IDC_CHECK_SMOOTH_R))->GetCheck(),((CButton*)GetDlgItem(IDC_CHECK_SMOOTH_G))->GetCheck(),((CButton*)GetDlgItem(IDC_CHECK_SMOOTH_B))->GetCheck());
	if (bModified) m_pFineTune->AddQueue();
	m_pFineTune->Invalidate(FALSE);	
}

void CGammaSmooth::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	SetComboSelect((CComboBox*)GetDlgItem(IDC_COMBO_SMOOTH_INTERVAL), m_nSmoothInterval);
	
	// Do not call CDialog::OnPaint() for painting messages
}

void CGammaSmooth::CreateSmoothPointTable()
{
	int nSize;
	CRect rectSmoothPointList;
	
	m_ctrlListSmoothPoint.SetExtendedStyle(LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);
	
	GetDlgItem(IDC_LIST_SMOOTH_POINT)->GetClientRect(&rectSmoothPointList);
	nSize = (rectSmoothPointList.Width() - 18) / 5;
	
	m_ctrlListSmoothPoint.InsertColumn(COL_INDEX, "Index", LVCFMT_LEFT, nSize);
	m_ctrlListSmoothPoint.InsertColumn(COL_RED, "Red", LVCFMT_LEFT, nSize);
	m_ctrlListSmoothPoint.InsertColumn(COL_GREEN, "Green", LVCFMT_LEFT, nSize);
	m_ctrlListSmoothPoint.InsertColumn(COL_BLUE, "Blue", LVCFMT_LEFT, nSize);
	m_ctrlListSmoothPoint.InsertColumn(COL_FLAG, "Flag", LVCFMT_LEFT, nSize);
	m_ctrlListSmoothPoint.InsertColumn(COL_COMMENT, "Comment", LVCFMT_LEFT, 3*nSize);
	
	m_ctrlListSmoothPoint.DeleteAllItems();
}

void CGammaSmooth::AddSmoothPointToList(int nQueGammaIndex, int nFlag, LPCTSTR szComment/*=NULL*/)
{
	int i;
	char szText[32];
	BOOL bReplace = FALSE;
	int nLastIndex = 0;

	for (i = 0; i < m_ctrlListSmoothPoint.GetItemCount(); i++)
	{
		m_ctrlListSmoothPoint.GetItemText(i, COL_INDEX, szText, 32);
		int nCurGammaIndex = atoi(szText);
		if (nCurGammaIndex == nQueGammaIndex)
		{
			m_ctrlListSmoothPoint.SetItemText(i, COL_FLAG, szFlag[nFlag]);
			if (szComment) m_ctrlListSmoothPoint.SetItemText(i, COL_COMMENT, szComment);
			bReplace = TRUE;
		}
		else if (nQueGammaIndex > nCurGammaIndex)
		{
			nLastIndex = i+1;
		}

		if (nFlag && nCurGammaIndex != nQueGammaIndex)
		{
			m_ctrlListSmoothPoint.GetItemText(i, COL_FLAG, szText, 32);
			if (!strcmp(szText, szFlag[nFlag]))
			{
				m_ctrlListSmoothPoint.SetItemText(i, COL_FLAG, szFlag[FLAG_NONE]);
			}
		}
	}

	if (!bReplace)
	{
		m_ctrlListSmoothPoint.InsertItem(nLastIndex, _itoa(nQueGammaIndex, szText, 10));
		m_ctrlListSmoothPoint.SetItemText(nLastIndex, COL_FLAG, szFlag[nFlag]);
		if (szComment) m_ctrlListSmoothPoint.SetItemText(nLastIndex, COL_COMMENT, szComment);
	}

	if (nFlag == FLAG_FIRST) m_bFirstPTEnable = TRUE;
	if (nFlag == FLAG_LAST) m_bLastPTEnable = TRUE;

	SetGammaTableText();
}

void CGammaSmooth::OnRclickListSmoothPoint(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	if (pNMListView->iItem > -1)
	{
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();
		
		SubMenu.AppendMenu(MF_STRING, 100, "Remove");
		SubMenu.AppendMenu(MF_STRING, 101, "Remove All");
		SubMenu.AppendMenu(MF_SEPARATOR);
		SubMenu.AppendMenu(MF_STRING, 200, "Set as First");
		SubMenu.AppendMenu(MF_STRING, 201, "Set as Last");
		POINT curPos;
		::GetCursorPos(&curPos);
		
		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);
		
		if (nSelection == 100)
		{
			m_ctrlListSmoothPoint.DeleteItem(pNMListView->iItem);
		}
		else if (nSelection == 101)
		{
			m_ctrlListSmoothPoint.DeleteAllItems();
		}
		else if (nSelection == 200)
		{
			int i;
			char szText[32];
			for (i = 0; i < m_ctrlListSmoothPoint.GetItemCount(); i++)
			{
				if (i != pNMListView->iItem)
				{
					m_ctrlListSmoothPoint.GetItemText(i, COL_FLAG, szText, 32);
					if (!strcmp(szText, szFlag[FLAG_FIRST]))
					{
						m_ctrlListSmoothPoint.SetItemText(i, COL_FLAG, szFlag[FLAG_NONE]);
					}
				}
				else
					m_ctrlListSmoothPoint.SetItemText(i, COL_FLAG, szFlag[FLAG_FIRST]);
			}
			m_bFirstPTEnable = TRUE;
		}
		else if (nSelection == 201)
		{
			int i;
			char szText[32];
			for (i = 0; i < m_ctrlListSmoothPoint.GetItemCount(); i++)
			{
				if (i != pNMListView->iItem)
				{
					m_ctrlListSmoothPoint.GetItemText(i, COL_FLAG, szText, 32);
					if (!strcmp(szText, szFlag[FLAG_LAST]))
					{
						m_ctrlListSmoothPoint.SetItemText(i, COL_FLAG, szFlag[FLAG_NONE]);
					}
				}
				else
					m_ctrlListSmoothPoint.SetItemText(i, COL_FLAG, szFlag[FLAG_LAST]);
			}
			m_bLastPTEnable = TRUE;
		}
	}
	*pResult = 0;
}

void CGammaSmooth::SetCustomSmoothData(COLORRGB* prgbGamma, int nColor, int &nStart, int &nEnd, CFoldPointList *pSList)
{
#define SMOOTH_INTERVAL		8
	char szText[32];
	int i, j, nGammaIndex, nCount = m_ctrlListSmoothPoint.GetItemCount();
	BOOL bStartAddData = FALSE, bTriggerEnd = FALSE;
	CFoldPoint *pFold;

	nStart = -1, nEnd = -1;

	for (i = 0; i < nCount; i++)
	{
		if (bTriggerEnd) break;
		m_ctrlListSmoothPoint.GetItemText(i, COL_FLAG, szText, 32);
		if (!strcmp(szText, szFlag[FLAG_FIRST]))
		{
			bStartAddData = TRUE;
			m_ctrlListSmoothPoint.GetItemText(i, COL_INDEX, szText, 32);
			nStart = atoi(szText);
			for (j = 0; j < nStart; j+=SMOOTH_INTERVAL)
			{
				pFold = new CFoldPoint;
				pFold->X = j;
				switch(nColor)
				{
				case COLOR_R:
					pFold->Y = prgbGamma[j].dR;
					break;
				case COLOR_G:
					pFold->Y = prgbGamma[j].dG;
					break;
				case COLOR_B:
					pFold->Y = prgbGamma[j].dB;
					break;
				}
				pSList->AddTail(pFold);
			}
		}
		else if (!strcmp(szText, szFlag[FLAG_LAST]))
		{
			bTriggerEnd = TRUE;
		}

		if (bStartAddData)
		{
			m_ctrlListSmoothPoint.GetItemText(i, COL_INDEX, szText, 32);
			nGammaIndex = atoi(szText);
			pFold = new CFoldPoint;
			pFold->X = nGammaIndex;
			switch(nColor)
			{
			case COLOR_R:
				pFold->Y = prgbGamma[nGammaIndex].dR;
				break;
			case COLOR_G:
				pFold->Y = prgbGamma[nGammaIndex].dG;
				break;
			case COLOR_B:
				pFold->Y = prgbGamma[nGammaIndex].dB;
				break;
			}
			pSList->AddTail(pFold);
		}

		if (bTriggerEnd || (i == nCount-1))
		{
			m_ctrlListSmoothPoint.GetItemText(i, COL_INDEX, szText, 32);
			nGammaIndex = atoi(szText);
			nEnd = nGammaIndex;
			for (j = (nGammaIndex+7)/SMOOTH_INTERVAL*SMOOTH_INTERVAL; j < GAMMA_LEVEL_TOTAL; j+=8)
			{
				pFold = new CFoldPoint;
				pFold->X = j;
				switch(nColor)
				{
				case COLOR_R:
					pFold->Y = prgbGamma[j].dR;
					break;
				case COLOR_G:
					pFold->Y = prgbGamma[j].dG;
					break;
				case COLOR_B:
					pFold->Y = prgbGamma[j].dB;
					break;
				}
				pSList->AddTail(pFold);
			}

			if (nEnd != GAMMA_LEVEL_TOTAL-1)
			{
				pFold = new CFoldPoint;
				pFold->X = GAMMA_LEVEL_TOTAL-1;
				pFold->Y = prgbGamma[GAMMA_LEVEL_TOTAL-1].dR;
				pSList->AddTail(pFold);
			}
		}
	}
}

void CGammaSmooth::OnCustomSmooth() 
{
	if (!m_bFirstPTEnable || !m_bLastPTEnable)
	{
		AfxMessageBox("You must define First and Last point!");
		return;
	}
	int i, j, nInterval = (GAMMA_LEVEL_TOTAL/128);
	POSITION pos;
	CFoldPointList pSList, pTList;
	CFoldPoint *pFold, *pFoldT;
	int nStart, nEnd;
	BOOL bModified = FALSE;

	COLORRGB prgbGamma[GAMMA_LEVEL_TOTAL];

	for (i = 0; i<GAMMA_LEVEL_TOTAL; i++)
	{
		prgbGamma[i].dR = g_prgbGamma[i].dR;
		prgbGamma[i].dG = g_prgbGamma[i].dG;
		prgbGamma[i].dB = g_prgbGamma[i].dB;
	}

	// Smooth R
	if (((CButton*)GetDlgItem(IDC_CHECK_SMOOTH_R))->GetCheck())
	{
		SetCustomSmoothData(prgbGamma, COLOR_R, nStart, nEnd, &pSList);

		if (nStart >= 0 && nEnd > nStart)
		{
			SPLineContinueGamma(&pSList,&pTList);
			pos=pTList.FindIndex(0);
			int nTListCount = pTList.GetCount();
			for (i = 0; i < nTListCount; i++)
			{
				pFoldT=pTList.GetNext(pos);
				prgbGamma[(int)pFoldT->X].dR = pFoldT->Y;
				if (prgbGamma[(int)pFoldT->X].dR < 0) prgbGamma[(int)pFoldT->X].dR = 0;
				else if (prgbGamma[(int)pFoldT->X].dR > GAMMA_LEVEL_TOTAL-1) prgbGamma[(int)pFoldT->X].dR = GAMMA_LEVEL_TOTAL-1;
			}
			bModified = TRUE;
		}
		else if (nEnd <= nStart)
		{
				m_pFineTune->m_pStaticMsg->SetWindowText("Error!! Start point must less than Last point!");
		}
		pos=pTList.FindIndex(0);
		for (j = 0; j < pTList.GetCount(); j++)
		{
			pFoldT=pTList.GetNext(pos);
			free(pFoldT);
		}
		pTList.RemoveAll();
		pos=pSList.FindIndex(0);
		for (j = 0; j < pSList.GetCount(); j++)
		{
			pFold=pSList.GetNext(pos);
			free(pFold);
		}
		pSList.RemoveAll();
	}

	// Smooth G
	if (((CButton*)GetDlgItem(IDC_CHECK_SMOOTH_G))->GetCheck())
	{
		SetCustomSmoothData(prgbGamma, COLOR_G, nStart, nEnd, &pSList);
		
		if (nStart >= 0 && nEnd > nStart)
		{
			SPLineContinueGamma(&pSList,&pTList);
			pos=pTList.FindIndex(0);
			int nTListCount = pTList.GetCount();
			for (i = 0; i < nTListCount; i++)
			{
				pFoldT=pTList.GetNext(pos);
				prgbGamma[(int)pFoldT->X].dG = pFoldT->Y;
				if (prgbGamma[(int)pFoldT->X].dG < 0) prgbGamma[(int)pFoldT->X].dG = 0;
				else if (prgbGamma[(int)pFoldT->X].dG > GAMMA_LEVEL_TOTAL-1) prgbGamma[(int)pFoldT->X].dG = GAMMA_LEVEL_TOTAL-1;
			}
			bModified = TRUE;
		}
		else if (nEnd <= nStart)
		{
			m_pFineTune->m_pStaticMsg->SetWindowText("Error!! Start point must less than Last point!");
		}
		pos=pTList.FindIndex(0);
		for (j = 0; j < pTList.GetCount(); j++)
		{
			pFoldT=pTList.GetNext(pos);
			free(pFoldT);
		}
		pTList.RemoveAll();
		pos=pSList.FindIndex(0);
		for (j = 0; j < pSList.GetCount(); j++)
		{
			pFold=pSList.GetNext(pos);
			free(pFold);
		}
		pSList.RemoveAll();
	}

	// Smooth B
	if (((CButton*)GetDlgItem(IDC_CHECK_SMOOTH_B))->GetCheck())
	{
		SetCustomSmoothData(prgbGamma, COLOR_B, nStart, nEnd, &pSList);
		
		if (nStart >= 0 && nEnd > nStart)
		{
			SPLineContinueGamma(&pSList,&pTList);
			pos=pTList.FindIndex(0);
			int nTListCount = pTList.GetCount();
			for (i = 0; i < nTListCount; i++)
			{
				pFoldT=pTList.GetNext(pos);
				prgbGamma[(int)pFoldT->X].dB = pFoldT->Y;
				if (prgbGamma[(int)pFoldT->X].dB < 0) prgbGamma[(int)pFoldT->X].dB = 0;
				else if (prgbGamma[(int)pFoldT->X].dB > GAMMA_LEVEL_TOTAL-1) prgbGamma[(int)pFoldT->X].dB = GAMMA_LEVEL_TOTAL-1;
			}
			bModified = TRUE;
		}
		else if (nEnd <= nStart)
		{
			m_pFineTune->m_pStaticMsg->SetWindowText("Error!! Start point must less than Last point!");
		}
		pos=pTList.FindIndex(0);
		for (j = 0; j < pTList.GetCount(); j++)
		{
			pFoldT=pTList.GetNext(pos);
			free(pFoldT);
		}
		pTList.RemoveAll();
		pos=pSList.FindIndex(0);
		for (j = 0; j < pSList.GetCount(); j++)
		{
			pFold=pSList.GetNext(pos);
			free(pFold);
		}
		pSList.RemoveAll();
	}

	for (i = 0; i< GAMMA_LEVEL_TOTAL; i++)
	{
		g_prgbGamma[i].dR = prgbGamma[i].dR;
		g_prgbGamma[i].dG = prgbGamma[i].dG;
		g_prgbGamma[i].dB = prgbGamma[i].dB;
	}

	if (bModified) m_pFineTune->AddQueue();
	m_pFineTune->Invalidate(FALSE);	
}

void CGammaSmooth::OnClickListSmoothPoint(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;

	if (pNMListView->iItem >= 0)
	{
		char szText[32];
		int nIndexResult;
		
		m_ctrlListSmoothPoint.GetItemText(pNMListView->iItem, COL_INDEX, szText, 32);
		nIndexResult = atoi(szText);
		if (nIndexResult >= 0 && nIndexResult <= 1023)
		{
			m_pFineTune->m_nFocusItem = nIndexResult;
			m_pFineTune->GetRegion(m_pFineTune->m_nFocusItem, m_pFineTune->m_nRegionSize, &m_pFineTune->m_nMinX, &m_pFineTune->m_nMaxX, &m_pFineTune->m_nMinY, &m_pFineTune->m_nMaxY);
			m_pFineTune->m_nIntervalStart = m_pFineTune->m_nMinX / m_pFineTune->m_nRegionSize + 1;
			m_pFineTune->m_nIntervalEnd = m_pFineTune->m_nMaxX / m_pFineTune->m_nRegionSize + 1;
			
			m_pFineTune->Invalidate(FALSE);
		}
	}

	*pResult = 0;
}

BOOL CGammaSmooth::LoadGammaSmoothTable(LPCTSTR szFile)
{
	FILE *fp;
	BOOL bResult = FALSE;

	fp = fopen(szFile, "r");
	if (fp != NULL)
	{
		char szLine[256];
		fgets(szLine, 256, fp);
		if (strstr(szLine, "Gamma Smoothing Points Table") != NULL)
		{
			m_ctrlListSmoothPoint.DeleteAllItems();
			int nIndex, nFlag;
			char szCommant[256];
			while(feof(fp) == 0)
			{
				memset(szCommant, 0, sizeof(szCommant));
				fgets(szLine, 256, fp);
				sscanf(szLine, "%d %d %[^\n]", &nIndex, &nFlag, szCommant);
				AddSmoothPointToList(nIndex, nFlag, szCommant);
			}
			bResult = TRUE;
		}
		fclose(fp);
	}
	return bResult;
}

void CGammaSmooth::SaveGammaSmoothTable(LPCTSTR szFile)
{
	FILE *fp;
	BOOL bResult = FALSE;
	
	fp = fopen(szFile, "w");
	if (fp != NULL)
	{
		int i, nIndex, nFlag;
		char szText[256];
		int nCount = m_ctrlListSmoothPoint.GetItemCount();
		fprintf(fp, "Gamma Smoothing Points Table\n");
		for (i = 0; i < nCount; i++)
		{
			m_ctrlListSmoothPoint.GetItemText(i, COL_INDEX, szText, 256);
			nIndex = atoi(szText);
			m_ctrlListSmoothPoint.GetItemText(i, COL_FLAG, szText, 256);
			if (strstr(szText, szFlag[FLAG_FIRST]) != NULL)
				nFlag = FLAG_FIRST;
			else if (strstr(szText, szFlag[FLAG_LAST]) != NULL)
				nFlag = FLAG_LAST;
			else nFlag = FLAG_NONE;
			m_ctrlListSmoothPoint.GetItemText(i, COL_COMMENT, szText, 256);
			fprintf(fp, "%d\t%d\t%s\n", nIndex, nFlag, szText);
		}

		fclose(fp);
	}
}

void CGammaSmooth::OnLoadFile() 
{
	char szFile[256];

	CFileDialog dlg(TRUE, "ptd", "GammaSmooth", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, "Gamma Smoothing Point Data Files (*.ptd)|*.ptd|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
	
	if(dlg.DoModal() == IDOK)
	{
		sprintf(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		LoadGammaSmoothTable(szFile);
	}
}

void CGammaSmooth::OnSaveFile() 
{
	char szFile[256];
	
	CFileDialog dlg(FALSE, "ptd", "GammaSmooth", OFN_OVERWRITEPROMPT, "Gamma Smoothing Point Data Files (*.ptd)|*.ptd|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
	
	if(dlg.DoModal() == IDOK)
	{
		sprintf(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		SaveGammaSmoothTable(szFile);
	}
}

void CGammaSmooth::SetGammaTableText()
{
	char szText[32];
	int nCount = m_ctrlListSmoothPoint.GetItemCount();
	int i, nIndex;

	for (i = 0; i < nCount; i++)
	{
		m_ctrlListSmoothPoint.GetItemText(i, 0, szText, 32);
		nIndex = atoi(szText);

		if (g_nGammaBit == 12)
		{
			sprintf(szText, "%d", ROUND(g_prgbGamma[nIndex].dR*4));
			m_ctrlListSmoothPoint.SetItemText(i, COL_RED, szText);
			
			sprintf(szText, "%d", ROUND(g_prgbGamma[nIndex].dG*4));
			m_ctrlListSmoothPoint.SetItemText(i, COL_GREEN, szText);
			
			sprintf(szText, "%d", ROUND(g_prgbGamma[nIndex].dB*4));
			m_ctrlListSmoothPoint.SetItemText(i, COL_BLUE, szText);
		}
		else
		{
			sprintf(szText, "%d", ROUND(g_prgbGamma[nIndex].dR));
			m_ctrlListSmoothPoint.SetItemText(i, COL_RED, szText);
			
			sprintf(szText, "%d", ROUND(g_prgbGamma[nIndex].dG));
			m_ctrlListSmoothPoint.SetItemText(i, COL_GREEN, szText);
			
			sprintf(szText, "%d", ROUND(g_prgbGamma[nIndex].dB));
			m_ctrlListSmoothPoint.SetItemText(i, COL_BLUE, szText);
		}
	}
}

void CGammaSmooth::CCustomSmoothTab::BackupList(const CListCtrl& listCtrl)
{
	m_IndexArray.RemoveAll();
	m_CommentArray.RemoveAll();
	m_nFirstIndex = -1;
	m_nLastIndex = -1;

	int i;
	int nCount = listCtrl.GetItemCount();
	m_IndexArray.SetSize(nCount);
	m_CommentArray.SetSize(nCount);
	CString str;

	for (i = 0; i < nCount; i++)
	{
		listCtrl.GetItemText(i, COL_INDEX, str.GetBuffer(256), 256);
		m_IndexArray[i] = atoi(str);
		listCtrl.GetItemText(i, COL_FLAG, str.GetBuffer(256), 256);
		if (str == "First") m_nFirstIndex = m_IndexArray[i];
		else if (str == "Last") m_nLastIndex = m_IndexArray[i];
		listCtrl.GetItemText(i, COL_COMMENT, str.GetBuffer(256), 256);
		m_CommentArray[i] = str;
	}
}

void CGammaSmooth::RestoreList(CListCtrl& listCtrl, CCustomSmoothTab &tabSmooth)
{	
	int i;
	int nCount = tabSmooth.m_IndexArray.GetSize();
	CString str;
	int nFlag = FLAG_NONE;
	
	for (i = 0; i < nCount; i++)
	{
		if (tabSmooth.m_IndexArray[i] == tabSmooth.m_nFirstIndex)
			nFlag = FLAG_FIRST;
		else if (tabSmooth.m_IndexArray[i] == tabSmooth.m_nLastIndex)
			nFlag = FLAG_LAST;
		else nFlag = FLAG_NONE;
		AddSmoothPointToList(tabSmooth.m_IndexArray[i], nFlag, (LPCTSTR)tabSmooth.m_CommentArray[i]);
	}
}

void CGammaSmooth::OnDestroy() 
{
	CDialog::OnDestroy();
	
	UpdateData(TRUE);
	m_tabSmooth.BackupList(m_ctrlListSmoothPoint);
}
