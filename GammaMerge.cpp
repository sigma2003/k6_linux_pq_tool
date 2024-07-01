/*
*SPDX-FileContributor:  GammaMerge implementation, add xml merge function.
*/

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "GammaMerge.h"
#include "GammaSelDlg.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CGammaMerge dialog


CGammaMerge::CGammaMerge(CWnd* pParent /*=NULL*/)
	: CDialog(CGammaMerge::IDD, pParent)
{
	//{{AFX_DATA_INIT(CGammaMerge)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CGammaMerge::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CGammaMerge)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CGammaMerge, CDialog)
	//{{AFX_MSG_MAP(CGammaMerge)
	ON_BN_CLICKED(IDC_BTN_LOAD_MERGE_GAMMA, OnBtnLoadMergeGamma)
	ON_BN_CLICKED(IDC_BTN_BUILD_GAMMA, OnBtnBuildGamma)
	ON_BN_CLICKED(IDC_BTN_REPLACE_GAMMA_TABLE, OnBtnReplaceGammaTable)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CGammaMerge message handlers
void CGammaMerge::OnBtnLoadMergeGamma() 
{
	char szFile[256];
	CFileDialog dlg(TRUE, "xml", "Gamma.xml", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, "Gamma Files (*.xml)|*.xml|All Files (*.*)|*.*||", this);
	if(dlg.DoModal() == IDOK)
	{
		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		if (strstr(szFile, ".xml") != NULL)
		{
			xml_document doc;
			if (!doc.load_file(szFile)) {
				AfxMessageBox(_T("Load Gamma xml Fail for get size!"));
				return;
			}
			xml_node root = doc.child("root");
			xml_node gammatable = root.last_child();
			if(strcmp(gammatable.attribute("Name").value(),"tab_idx_2")==0)
			{
				SetDlgItemText(IDC_EDIT_GAMMA_TABLE_1, (LPCTSTR)dlg.GetPathName());
				SetDlgItemText(IDC_STATIC_GAMMA_1, "1/3");
				SetDlgItemText(IDC_EDIT_GAMMA_TABLE_2, (LPCTSTR)dlg.GetPathName());
				SetDlgItemText(IDC_STATIC_GAMMA_2, "2/3");
				SetDlgItemText(IDC_EDIT_GAMMA_TABLE_3, (LPCTSTR)dlg.GetPathName());
				SetDlgItemText(IDC_STATIC_GAMMA_3, "3/3");
				SetDlgItemText(IDC_EDIT_GAMMA_TABLE_4, "");
				SetDlgItemText(IDC_STATIC_GAMMA_4, "");
				SetDlgItemText(IDC_EDIT_GAMMA_TABLE_5, "");
				SetDlgItemText(IDC_STATIC_GAMMA_5, "");
				SetDlgItemText(IDC_EDIT_GAMMA_TABLE_6, "");
				SetDlgItemText(IDC_STATIC_GAMMA_6, "");
				SetDlgItemText(IDC_EDIT_GAMMA_TABLE_7, "");
				SetDlgItemText(IDC_STATIC_GAMMA_7, "");
				SetDlgItemText(IDC_EDIT_GAMMA_TABLE_8, "");
				SetDlgItemText(IDC_STATIC_GAMMA_8, "");
			}
			else if (strcmp(gammatable.attribute("Name").value(), "tab_idx_7") == 0)
			{
				SetDlgItemText(IDC_EDIT_GAMMA_TABLE_1, (LPCTSTR)dlg.GetPathName());
				SetDlgItemText(IDC_STATIC_GAMMA_1, "1/8");
				SetDlgItemText(IDC_EDIT_GAMMA_TABLE_2, (LPCTSTR)dlg.GetPathName());
				SetDlgItemText(IDC_STATIC_GAMMA_2, "2/8");
				SetDlgItemText(IDC_EDIT_GAMMA_TABLE_3, (LPCTSTR)dlg.GetPathName());
				SetDlgItemText(IDC_STATIC_GAMMA_3, "3/8");
				SetDlgItemText(IDC_EDIT_GAMMA_TABLE_4, (LPCTSTR)dlg.GetPathName());
				SetDlgItemText(IDC_STATIC_GAMMA_4, "4/8");
				SetDlgItemText(IDC_EDIT_GAMMA_TABLE_5, (LPCTSTR)dlg.GetPathName());
				SetDlgItemText(IDC_STATIC_GAMMA_5, "5/8");
				SetDlgItemText(IDC_EDIT_GAMMA_TABLE_6, (LPCTSTR)dlg.GetPathName());
				SetDlgItemText(IDC_STATIC_GAMMA_6, "6/8");
				SetDlgItemText(IDC_EDIT_GAMMA_TABLE_7, (LPCTSTR)dlg.GetPathName());
				SetDlgItemText(IDC_STATIC_GAMMA_7, "7/8");
				SetDlgItemText(IDC_EDIT_GAMMA_TABLE_8, (LPCTSTR)dlg.GetPathName());
				SetDlgItemText(IDC_STATIC_GAMMA_8, "8/8");
			}
			else if (strcmp(gammatable.attribute("Name").value(),"GammaTable")==0)
			{
				AfxMessageBox("Not a Merged Gamma Table!!");
			}
			else
			{
				AfxMessageBox("Not a Gamma Table!!");
				return;
			}
		}
		else
		{
			AfxMessageBox("Not a xml file!!");
			return;
		}
	}
	UpdateData(TRUE);
}

BOOL CGammaMerge::CheckGammaSizeAndSel(IN LPCTSTR lpszFileName, OUT int &nCount, OUT int &nIndex)
{
	
	xml_document doc;
	if (!doc.load_file(lpszFileName)) 
	{
		AfxMessageBox(_T("Load Gamma Xml Fail for CheckGammaSizeAndSel"));
	}
	xml_node root = doc.child("root");
	xml_node gammatable = root.last_child();
	if(strcmp(gammatable.attribute("Name").value(),"GammaTable")==0)
	{
		nCount = 1;
		nIndex = 1;
		return TRUE;
	}
	else if (strcmp(gammatable.attribute("Name").value(),"tab_idx_2")==0)
	{
		CGammaSelDlg dlg;
		nCount = 3;
		nIndex = dlg.DoModal();
		if (nIndex <100){
			return FALSE;
		}
		else if (nIndex > 102)
		{
			AfxMessageBox(_T("Selection error! The maximum number of gamma table is 3!"));
			return FALSE;
		}
		return TRUE;
	}
	else if (strcmp(gammatable.attribute("Name").value(), "tab_idx_7") == 0)
	{
		CGammaSelDlg dlg;
		nCount = 8;
		nIndex = dlg.DoModal();
		if (nIndex < 100) {
			return FALSE;
		}
		return TRUE;
	}
	else
	{
		AfxMessageBox("File size error! Maybe not gamma table file!!");
		return FALSE;
	}
}

void CGammaMerge::OpenGammaTable(int nCtrlID)
{
	CFileDialog dlg(TRUE, "xml", "Gamma.xml", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, "Gamma Files (*.xml, *.txt, *.bin)|*.xml;*.txt;*.bin|All Files (*.*)|*.*||", this);
	int nIndex;
	
	if(dlg.DoModal() == IDOK)
	{
		int nEditID, nStaticID;
		switch(nCtrlID)
		{
			case IDC_BTN_OPEN_GAMMA_1:
				nEditID = IDC_EDIT_GAMMA_TABLE_1;
				nStaticID = IDC_STATIC_GAMMA_1;
				break;
			case IDC_BTN_OPEN_GAMMA_2:
				nEditID = IDC_EDIT_GAMMA_TABLE_2;
				nStaticID = IDC_STATIC_GAMMA_2;
				break;
			case IDC_BTN_OPEN_GAMMA_3:
				nEditID = IDC_EDIT_GAMMA_TABLE_3;
				nStaticID = IDC_STATIC_GAMMA_3;
				break;
			case IDC_BTN_OPEN_GAMMA_4:
				nEditID = IDC_EDIT_GAMMA_TABLE_4;
				nStaticID = IDC_STATIC_GAMMA_4;
				break;
			case IDC_BTN_OPEN_GAMMA_5:
				nEditID = IDC_EDIT_GAMMA_TABLE_5;
				nStaticID = IDC_STATIC_GAMMA_5;
				break;
			case IDC_BTN_OPEN_GAMMA_6:
				nEditID = IDC_EDIT_GAMMA_TABLE_6;
				nStaticID = IDC_STATIC_GAMMA_6;
				break;
			case IDC_BTN_OPEN_GAMMA_7:
				nEditID = IDC_EDIT_GAMMA_TABLE_7;
				nStaticID = IDC_STATIC_GAMMA_7;
				break;
			case IDC_BTN_OPEN_GAMMA_8:
				nEditID = IDC_EDIT_GAMMA_TABLE_8;
				nStaticID = IDC_STATIC_GAMMA_8;
				break;
		}
		int nCount = 0;
		if (CheckGammaSizeAndSel((LPCTSTR)dlg.GetPathName(), nCount, nIndex))
		{
			TCHAR szIndex[32] = _T("");
			SetDlgItemText(nEditID, (LPCTSTR)dlg.GetPathName());
			if (nCount == 3)
			{
				sprintf_s(szIndex, "%d/3", nIndex-99);
				SetDlgItemText(nStaticID, szIndex);
			}
			else if(nCount == 8) {
				sprintf_s(szIndex, "%d/8", nIndex - 99);
				SetDlgItemText(nStaticID, szIndex);
			}
			else
			{
				SetDlgItemText(nStaticID, "");//for case: 1.load 3 tables; 2. load single table
			}
		}
		UpdateData(TRUE);

	}
} 

BOOL CGammaMerge::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	// TODO: Add your specialized code here and/or call the base class
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	switch (wNotify)
	{
		case BN_CLICKED: 
		{
			if (nCtrlID == IDC_BTN_OPEN_GAMMA_1 || nCtrlID == IDC_BTN_OPEN_GAMMA_2 || nCtrlID == IDC_BTN_OPEN_GAMMA_3 || nCtrlID == IDC_BTN_OPEN_GAMMA_4|| nCtrlID == IDC_BTN_OPEN_GAMMA_5
				|| nCtrlID == IDC_BTN_OPEN_GAMMA_6|| nCtrlID == IDC_BTN_OPEN_GAMMA_7|| nCtrlID == IDC_BTN_OPEN_GAMMA_8)
			{
				OpenGammaTable(nCtrlID);
			}
			else if (nCtrlID == IDC_CHECK_ADD_GAMMA_INFO)
			{
				g_bAddGammaCRCName = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
			}
		}
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CGammaMerge::OnBtnBuildGamma() 
{
	char szFile[MAX_PATH], szFileDrv[MAX_PATH],szFileXml[256];
	COLORRGB prgbGammas[8][GAMMA_LEVEL_TOTAL];
	COLORRGB prgbGamma[GAMMA_LEVEL_TOTAL];
	CFileDialog dlgsave(FALSE, "xml", "Gamma.xml", OFN_OVERWRITEPROMPT, "Gamma Binary Files (*.xml)|*.xml|All Files (*.*)|*.*||", this);

	if(dlgsave.DoModal() == IDOK)
	{
		CString szName;
		int szCount = 3;
		GetDlgItemText(IDC_EDIT_GAMMA_TABLE_1, szFile, MAX_PATH);
		szName = szFile;
		char sztext[256];
		if (szName.Find(".xml") > 0) {
			LoadGammaTableXml(szFile, prgbGamma, GetDlgItemInt(IDC_STATIC_GAMMA_1) + 99);
			memcpy(prgbGammas[0], prgbGamma, sizeof(prgbGamma));
		}
		else { AfxMessageBox("Can not find 1 Gamma File"); return; }
		GetDlgItemText(IDC_EDIT_GAMMA_TABLE_2, szFile, MAX_PATH);
		szName = szFile;
		if (szName.Find(".xml") > 0) {
			LoadGammaTableXml(szFile, prgbGamma, GetDlgItemInt(IDC_STATIC_GAMMA_2) + 99);
			memcpy(prgbGammas[1], prgbGamma, sizeof(prgbGamma));
		}
		else { AfxMessageBox("Can not find 2 Gamma File"); return; }
		GetDlgItemText(IDC_EDIT_GAMMA_TABLE_3, szFile, MAX_PATH);
		szName = szFile;
		if (szName.Find(".xml") > 0) {
			LoadGammaTableXml(szFile, prgbGamma, GetDlgItemInt(IDC_STATIC_GAMMA_3) + 99);
			memcpy(prgbGammas[2], prgbGamma, sizeof(prgbGamma));
		}
		else { AfxMessageBox("Can not find 3 Gamma File"); return; }

		GetDlgItemText(IDC_EDIT_GAMMA_TABLE_4, szFile, MAX_PATH);
		szName = szFile;
		if (szName.Find(".xml") > 0) {
			LoadGammaTableXml(szFile, prgbGamma, GetDlgItemInt(IDC_STATIC_GAMMA_4) + 99);
			memcpy(prgbGammas[3], prgbGamma, sizeof(prgbGamma));
			szCount++;
		}
		else { szCount = 3; }

		GetDlgItemText(IDC_EDIT_GAMMA_TABLE_5, szFile, MAX_PATH);
		szName = szFile;
		if (szName.Find(".xml") > 0) {
			LoadGammaTableXml(szFile, prgbGamma, GetDlgItemInt(IDC_STATIC_GAMMA_5) + 99);
			memcpy(prgbGammas[4], prgbGamma, sizeof(prgbGamma));
			szCount++;
		}
		else{szCount = 3;}

		GetDlgItemText(IDC_EDIT_GAMMA_TABLE_6, szFile, MAX_PATH);
		szName = szFile;
		if (szName.Find(".xml") > 0) {
			LoadGammaTableXml(szFile, prgbGamma, GetDlgItemInt(IDC_STATIC_GAMMA_6) + 99);
			memcpy(prgbGammas[5], prgbGamma, sizeof(prgbGamma));
			szCount++;
		}
		else { szCount = 3; }

		GetDlgItemText(IDC_EDIT_GAMMA_TABLE_7, szFile, MAX_PATH);
		szName = szFile;
		if (szName.Find(".xml") > 0) {
			LoadGammaTableXml(szFile, prgbGamma, GetDlgItemInt(IDC_STATIC_GAMMA_7) + 99);
			memcpy(prgbGammas[6], prgbGamma, sizeof(prgbGamma));
			szCount++;
		}
		else { szCount = 3; }

		GetDlgItemText(IDC_EDIT_GAMMA_TABLE_8, szFile, MAX_PATH);
		if (szName.Find(".xml") > 0) {
			LoadGammaTableXml(szFile, prgbGamma, GetDlgItemInt(IDC_STATIC_GAMMA_8) + 99);
			memcpy(prgbGammas[7], prgbGamma, sizeof(prgbGamma));
			szCount++;
		}
		else { szCount = 3; }

		char szLabel[32];
		memset(szLabel, 0, sizeof(szLabel));
		GetDlgItemText(IDC_EDIT_GAMMA_LABEL, szLabel, 31);

		szName = dlgsave.GetPathName();
		sprintf_s(szFileXml, "%s.xml", (LPCTSTR)szName.Left(szName.Find(".xml")));
		SaveMergeGammaTable(szFileXml, prgbGammas, szLabel, szCount);
		AfxMessageBox("Action Complete!!");
	}
	
}

void GetGammaLabel(LPCTSTR lpszFileName, char *szLabel)
{
	FILE *fp;
	fp = fopen(lpszFileName, "rb");

	if (fp != NULL)
	{
		if (filelength(fileno(fp)) == (3*(4096+16)+32))
		{
			fseek(fp, 3*4112, SEEK_SET);
			fread(szLabel, sizeof(char), 32, fp);
		}
		fclose(fp);
	}
}

void CGammaMerge::OnBtnReplaceGammaTable() 
{
	COLORRGB prgbGamma3[3][GAMMA_LEVEL_TOTAL], prgbGamma8[8][GAMMA_LEVEL_TOTAL],prgbGammaSrc[GAMMA_LEVEL_TOTAL];

	AfxMessageBox("Please select source (new)gamma table.");
	CFileDialog dlg(TRUE, "xml", "Gamma.xml", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, "Gamma Files (*.xml, *.txt)|*.xml|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
				
	if(dlg.DoModal() == IDOK)
	{
		int nCount = 0, nIndex = 0;
		if (CheckGammaSizeAndSel((LPCTSTR)dlg.GetPathName(), nCount, nIndex))
		{
			CString szName = dlg.GetPathName();
			if (szName.Find(".xml") > 0) 
			{
				if (nCount == 3) LoadGammaTableXml((LPCTSTR)szName, prgbGammaSrc);
				else LoadGammaTableXml((LPCTSTR)szName, prgbGammaSrc, nIndex);
			}

			else {AfxMessageBox("Can not find Gamma File"); return;}

			AfxMessageBox("Please select meraged (old)gamma table and select which gamma you want replace.");
			CFileDialog dlgM(TRUE, "xml", "Gamma.xml", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, "Gamma Files (*.xml)|*.xml|All Files (*.*)|*.*||", this);
			if (g_bUseWorkDirDefault) dlgM.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
			if(dlgM.DoModal() == IDOK)
			{
				nCount = 0, nIndex = 0;

				if (CheckGammaSizeAndSel((LPCTSTR)dlgM.GetPathName(), nCount, nIndex))
				{
					szName = dlgM.GetPathName();
					if (nCount == 3)
					{
						for (int i = 0; i < 3; i++)
						{
							LoadGammaTableXml((LPCTSTR)szName, prgbGamma8[i], 100 + i);
						}
						memcpy(prgbGamma3[nIndex-100], prgbGammaSrc, sizeof(prgbGammaSrc));
						char szLabel[32] = "";
						GetGammaLabel((LPCTSTR)szName, szLabel);
						SaveMergeGammaTable((LPCTSTR)szName, prgbGamma3, szLabel, nCount);
						AfxMessageBox("Action Complete!!");
					}
					else if (nCount == 8)
					{
						for ( int i = 0; i < 8; i++)
						{
							LoadGammaTableXml((LPCTSTR)szName, prgbGamma8[i], 100+i);
						}
						memcpy(prgbGamma8[nIndex - 100], prgbGammaSrc, sizeof(prgbGammaSrc));
						char szLabel[32] = "";
						GetGammaLabel((LPCTSTR)szName, szLabel);
						SaveMergeGammaTable((LPCTSTR)szName, prgbGamma8, szLabel, nCount);
						AfxMessageBox("Action Complete!!");
					}
					else
						AfxMessageBox("File format is not correct!!");
				}
				else
					AfxMessageBox("Can't open file!!");
			}
		}
		else
			AfxMessageBox("Can't open file!!");
	}
}

BOOL CGammaMerge::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	((CButton*)GetDlgItem(IDC_CHECK_ADD_GAMMA_INFO))->SetCheck(g_bAddGammaCRCName);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
