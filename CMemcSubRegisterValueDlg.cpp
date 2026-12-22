// CMemcSubRegisterValueDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "afxdialogex.h"
#include "CMemcSubRegisterValueDlg.h"
#include "CMemcDlg.h"
#include <bitset>
#include <string>
// CMemcSubRegisterValueDlg 对话框
extern CFrmConnect* g_CFrmConnect;
IMPLEMENT_DYNAMIC(CMemcSubRegisterValueDlg, CDialog)
#include <stdint.h>

/**
 * 从 32 位整数中提取指定位段
 * @param value  原始值
 * @param start  起始位（从 0 开始，低位）
 * @param end    结束位（从 0 开始，高位）
 * @return       提取结果（int）
 */
	int extract_bits(int value, int start, int end) {
	int count = (end - start) + 1;          // 位宽
	unsigned int mask;
	if (count >= 32)
		mask = 0xFFFFFFFF;                // 全1，避免移位溢出
	else
		mask = (1U << count) - 1;         // count 位全1
	return (value >> start) & mask;
}
CMemcSubRegisterValueDlg::CMemcSubRegisterValueDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_MEMC_REGISTER_SET, pParent)
{
	searchResult = 0;
	showCurrentResult = 0;
	m_listMode.RemoveAll();
	m_nodeCurSelMode = NULL;
	m_nodeCurSelParam = NULL;
	m_intCurSelModeIndex = 0;
	m_intCurSelParamIndex = 0;
	for (int i = 0;i < 32;i++) {
		m_ValueCtrlIds[i] = IDC_STATIC_BIT_VALUE0 + i;
		m_BitCtrlIds[i] = IDC_STATIC_BIT0 + i;
	}
	unDownList.Add("CRTC1111111");
	/*unDownList.Add("CRTC1");
	unDownList.Add("IPPRE");
	unDownList.Add("KMC_DM_TOP");
	unDownList.Add("KMC_TOP");
	unDownList.Add("KME_DM_TOP0");
	unDownList.Add("KME_DM_TOP2");
	unDownList.Add("KME_TOP");
	unDownList.Add("Kphase");
	unDownList.Add("KPOST_TOP");*/
}

CMemcSubRegisterValueDlg::~CMemcSubRegisterValueDlg()
{
	
}

void CMemcSubRegisterValueDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_MEMC_REGISTER_MODE, mListCtrlMode);
	DDX_Control(pDX, IDC_LIST_MEMC_REGISTER_PARAMETERS, mListCtrlParameters);
	DDX_Control(pDX, IDC_EDIT_MEMC_REGISTER_DEC_VALUE, mEtDecValue);
	DDX_Control(pDX, IDC_EDIT_REGISTER_MEMC_VALUE, mEtValue);
	DDX_Control(pDX, IDC_EDIT_MEMC_REGISTER_BIT_START, mEtBitStart);
	DDX_Control(pDX, IDC_EDIT_MEMC_REGISTER_BIT_END, mEtBitEnd);
	DDX_Control(pDX, IDC_EDIT_MEMC_REGISTER_ADDR, mEtAddr);
	DDX_Control(pDX, IDC_EDIT_SEARCH, mCtrlEtSearch);
	DDX_Control(pDX, IDC_STATIC_ADDR, m_staAddr);
	DDX_Control(pDX, IDC_STATIC_BIT_END, m_staBitEnd);
	DDX_Control(pDX, IDC_STATIC_BIT_START, m_staBitStart);
	//  DDX_Control(pDX, IDC_LIST1, m_listCtrlBinValue);
}


BEGIN_MESSAGE_MAP(CMemcSubRegisterValueDlg, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_MEMC_REGISTER_SAVE, &CMemcSubRegisterValueDlg::OnBnClickedButtonMemcRegisterSave)
	ON_BN_CLICKED(IDC_BUTTON_MEMC_REGISTER_SET, &CMemcSubRegisterValueDlg::OnBnClickedButtonMemcRegisterSet)
	ON_LBN_SELCHANGE(IDC_LIST_MEMC_REGISTER_MODE, &CMemcSubRegisterValueDlg::OnLbnSelchangeListMemcRegisterMode)
	ON_LBN_SELCHANGE(IDC_LIST_MEMC_REGISTER_PARAMETERS, &CMemcSubRegisterValueDlg::OnLbnSelchangeListMemcRegisterParameters)
	ON_BN_CLICKED(IDC_BUTTON_SEARCH, &CMemcSubRegisterValueDlg::OnBnClickedButtonSearch)
	ON_EN_CHANGE(IDC_EDIT_MEMC_REGISTER_DEC_VALUE, &CMemcSubRegisterValueDlg::OnEnChangeEditMemcRegisterDecValue)
	ON_WM_HOTKEY()
	ON_EN_CHANGE(IDC_EDIT_REGISTER_MEMC_VALUE, &CMemcSubRegisterValueDlg::OnEnChangeEditRegisterMemcValue)
	ON_BN_CLICKED(IDC_BUTTON_MEMC_R_EXPORT, &CMemcSubRegisterValueDlg::OnBnClickedButtonMemcRExport)

	ON_BN_CLICKED(IDC_BUTTON_MEMC_SET_MODE_VALUE, &CMemcSubRegisterValueDlg::OnBnClickedButtonMemcSetModeValue)
	ON_BN_CLICKED(IDC_BUTTON_MEMC_SET_ALL_VALUE, &CMemcSubRegisterValueDlg::OnBnClickedButtonMemcSetAllValue)
	ON_BN_CLICKED(IDC_BUTTON_MEMC_REG_GET_VALUE, &CMemcSubRegisterValueDlg::OnBnClickedButtonMemcRegGetValue)
	ON_BN_CLICKED(IDC_BUTTON_MEMC_SEARCH_RESULT_NEXT, &CMemcSubRegisterValueDlg::OnBnClickedButtonMemcSearchResultNext)
	//ON_BN_CLICKED(IDC_BUTTON_GET_ALL_VALUE, &CMemcSubRegisterValueDlg::OnBnClickedButtonGetAllValue)
	ON_BN_CLICKED(IDC_BUTTON_MEMC_GET_ALL_VALUE, &CMemcSubRegisterValueDlg::OnBnClickedButtonMemcGetAllValue)
END_MESSAGE_MAP()


// CMemcSubRegisterValueDlg 消息处理程序


void CMemcSubRegisterValueDlg::OnBnClickedButtonMemcRegisterSave()
{
	// TODO: 在此添加控件通知处理程序代码


	BOOL bRet = FALSE;
	if (!g_CFrmConnect->m_bTvConnect) {
		CFileDialog dlg(TRUE, _T("xml"), _T("Memc.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("MEMC Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
		if (IDOK != dlg.DoModal())
		{
			AfxMessageBox(_T("Load Memc Param Fail!"));
			return;
		}

		USES_CONVERSION;
		//m_docMemc.reset();

		if (!m_docMemc.load_file(dlg.GetPathName().GetBuffer(0)))
		{ //加载xml文件
			AfxMessageBox(_T("Load Memc xml Fail"));
			return;
		}
		updateDocData();
		_tcscpy(m_strXmlPath, dlg.GetPathName().GetBuffer(0));
	}
	else {
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING, 100, "From File");
		SubMenu.AppendMenu(MF_STRING, 101, "From Current TV");

		POINT curPos;
		::GetCursorPos(&curPos);

		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD, curPos.x, curPos.y, this, NULL);
		CFileDialog dlgEx(TRUE, _T("xml"), _T("Memc.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("MEMC Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
		switch (nSelection)
		{
		case 100:

			if (IDOK != dlgEx.DoModal())
			{
				AfxMessageBox(_T("Load MEMC Param Fail!"));
				return;
			}
			if (!m_docMemc.load_file(dlgEx.GetPathName().GetBuffer(0)))
			{ //加载xml文件
				AfxMessageBox(_T("Load Memc xml Fail"));
				return;
			}
			updateDocData();
			_tcscpy(m_strXmlPath, dlgEx.GetPathName().GetBuffer(0));
			break;
		case 101:
			if (IDOK == AfxMessageBox("It will take several time, OK?", MB_OKCANCEL))
			{
				if (g_CFrmConnect->m_bTvConnect)
				{
					char g_szXmldic[MAX_PATH];
					GetExeFilePath(g_szXmldic, "", MAX_PATH);
					_tcscat(g_szXmldic, _T("\\template\\enhance\\memc.xml"));
					CString g_strXmldic(g_szXmldic);
					//system("adb pull /mnt/vendor/prodnv/enhance/MEMC.xml " + g_strXmldic);
					if (FILE* file = fopen(g_szXmldic, "r")) {
						fclose(file);
					}
					else {
						AfxMessageBox("From TV Get MEMC XML Failed!");
						return;
					}
					if (!m_docMemc.load_file(g_szXmldic))
					{ //加载xml文件
						AfxMessageBox(_T("Load Memc xml Fail"));
						return;
					}
					updateDocData();
					_tcscpy(m_strXmlPath, g_szXmldic);
				}
				else
				{
					AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
				}
			}
			break;
		}
	}


}


void CMemcSubRegisterValueDlg::OnBnClickedButtonMemcRegisterSet()
{
	CString decValue;
	mEtDecValue.GetWindowText(decValue);
	if (decValue.IsEmpty()) {
		AfxMessageBox("The decValue can't empty.");
		return;
	}
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return ;
	}
	CString   strTemp;
	xml_node* rootnode = &m_docMemc.first_child();
	mListCtrlMode.GetText(mListCtrlMode.GetCurSel(), strTemp);
	xml_node *curSelNode = &rootnode->find_child_by_attribute("mode", "Name", strTemp);
	CString curParam;
	mListCtrlParameters.GetText(mListCtrlParameters.GetCurSel(), curParam);
	xml_node* paramnode = &curSelNode->find_child_by_attribute("Name", curParam);
	DWORD dwAddr = paramnode->attribute("Addr").as_int();
	DWORD dwValue = _ttoi(decValue);
	DWORD retValue = getAddrValue(paramnode->attribute("Name").as_string(), dwAddr, dwValue);

	BOOL bRet = SetValueToDut(dwAddr, retValue);
	paramnode->attribute("DecValue").set_value(decValue);
	int i = _ttoi(decValue);
	CString value;
	value.Format("%X", i);
	paramnode->attribute("Value").set_value(value);

	if (!bRet)
	{
		AfxMessageBox("Write MEMC Parameter Failed!");
	}
	else
	{
		AfxMessageBox("Write MEMC Parameter Successed!");
	}
	//m_docMemc.save_file(m_strXmlPath);

}
DWORD CMemcSubRegisterValueDlg::getAddrValue(CString name,DWORD addr,DWORD value) {
	xml_node rootnode = m_docMemc.first_child();
	CString   strTemp;
	CList<xml_node> theSameAddrNodes;
	mListCtrlMode.GetText(mListCtrlMode.GetCurSel(), strTemp);
	xml_node curSelNode = rootnode.find_child_by_attribute("mode", "Name", strTemp);
	//获取当前地址相同地址的所有param node 信息
	if (curSelNode != NULL)
	{
		xml_node firstParmaNode = curSelNode.first_child();
		while (firstParmaNode != NULL)
		{
			if (strcmp(firstParmaNode.name(), "param") == 0 && firstParmaNode.attribute("Addr").as_int() ==addr)
			{
				theSameAddrNodes.AddTail(firstParmaNode);
			}
			firstParmaNode = firstParmaNode.next_sibling();
		}
	}
	DWORD retValue = 0;
	//将相同地址的参数组合为一个32 为的值
	if (theSameAddrNodes.GetCount() >= 1) {
		POSITION header = theSameAddrNodes.GetHeadPosition();
		while (header != NULL) {
			if (name.CompareNoCase(theSameAddrNodes.GetAt(header).attribute("Name").as_string()) == 0)
			{
				//将界面上的值写道指定的位域
				retValue += value << theSameAddrNodes.GetAt(header).attribute("BitStart").as_int();
			}
			else 
			{
				//xml 中相同地址的其他参数写到指定的位域
				int xml_value = theSameAddrNodes.GetAt(header).attribute("DecValue").as_int();
				int bit_start = theSameAddrNodes.GetAt(header).attribute("BitStart").as_int();
				retValue += (xml_value << bit_start);
			}
			theSameAddrNodes.GetNext(header);
		}
	}
	return retValue;
}

BOOL CMemcSubRegisterValueDlg::OnInitDialog()
{
	RegisterHotKey(GetSafeHwnd(), 1, MOD_CONTROL, 'G');
	CDialog::OnInitDialog();
	InitDocMemcXml();

	for (int i = 0;i < 32;i++) {
		//((CButton*)GetDlgItem(m_ValueCtrlIds[i]))->ShowWindow(SW_HIDE);
	}

	// TODO:  在此添加额外的初始化

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}
BOOL CMemcSubRegisterValueDlg::LoadXml()
{
	return TRUE;
}
BOOL CMemcSubRegisterValueDlg::GetValueFromTV(DWORD addr, int start, int end, INT32& value)
{
	INT32 dwWord = g_CFrmConnect->ReadRegByAddr(addr);
	value = 0;
	int count = 0;
	value = extract_bits(dwWord,start, end);

	return TRUE;
}
BOOL CMemcSubRegisterValueDlg::SetValueToDut(DWORD addr, DWORD value)
{
	g_CFrmConnect->WriteRegByAddr(addr, value);
	return TRUE;
}
void CMemcSubRegisterValueDlg::InitDocMemcXml()
{
	// Get INI file
	char g_szMemcXmlPath[MAX_PATH];
	GetExeFilePath(g_szMemcXmlPath, "", MAX_PATH);
	_tcscat(g_szMemcXmlPath, _T("\\template\\enhance\\Memc.xml"));

	if (!m_docMemc.load_file(g_szMemcXmlPath))
	{ //加载xml文件
		//AfxMessageBox(_T("Load Memc Xml Fail"));
		return;
	}
	updateDocData();
	_tcscpy(m_strXmlPath, g_szMemcXmlPath);
}



void CMemcSubRegisterValueDlg::OnLbnSelchangeListMemcRegisterMode()
{	

	xml_node rootnode = m_docMemc.first_child();
	CString   strTemp;
	mListCtrlMode.GetText(mListCtrlMode.GetCurSel(), strTemp);
	xml_node curSelNode = rootnode.find_child_by_attribute("mode", "Name", strTemp);
	bool isUndown = FALSE;
	for (int i = 0;i < unDownList.GetSize();i++) {
		if (!unDownList.GetAt(i).CompareNoCase(strTemp)) {
			isUndown = TRUE;
			break;
		}
	}
	if (isUndown)
	{
		
		((CButton*)GetDlgItem(IDC_BUTTON_MEMC_SET_MODE_VALUE))->EnableWindow(FALSE);
		((CButton*)GetDlgItem(IDC_BUTTON_MEMC_REGISTER_SET))->EnableWindow(FALSE);
	}
	else
	{
		((CButton*)GetDlgItem(IDC_BUTTON_MEMC_SET_MODE_VALUE))->EnableWindow(TRUE);
		((CButton*)GetDlgItem(IDC_BUTTON_MEMC_REGISTER_SET))->EnableWindow(TRUE);
	}
	if (curSelNode != NULL) 
	{
		mListCtrlParameters.ResetContent();
		xml_node firstParmaNode = curSelNode.first_child();
		while (firstParmaNode != NULL)
		{
			if (strcmp(firstParmaNode.name(), "param") == 0)
			{
				mListCtrlParameters.AddString(firstParmaNode.attribute("Name").value());
			}
			firstParmaNode = firstParmaNode.next_sibling();
		}
	}
	mListCtrlParameters.Invalidate();
}



void CMemcSubRegisterValueDlg::OnLbnSelchangeListMemcRegisterParameters()
{
	CString   strTemp;
	xml_node rootnode = m_docMemc.first_child();
	mListCtrlMode.GetText(mListCtrlMode.GetCurSel(), strTemp);
	xml_node curSelNode = rootnode.find_child_by_attribute("mode", "Name", strTemp);
	CString curParam;
	mListCtrlParameters.GetText(mListCtrlParameters.GetCurSel(), curParam);
	xml_node paramnode = curSelNode.find_child_by_attribute("Name", curParam);

	mEtDecValue.SetWindowText(paramnode.attribute("DecValue").as_string());
	mEtBitStart.SetWindowText(paramnode.attribute("BitStart").as_string());
	mEtBitEnd.SetWindowText(paramnode.attribute("BitEnd").as_string());
	int i = _ttoi(paramnode.attribute("DecValue").as_string());
	CString value;
	value.Format("%X", i);
	mEtValue.SetWindowText(value);
	mEtAddr.SetWindowText(paramnode.attribute("Addr").as_string());
	int bitStart = GetDlgItemInt(IDC_EDIT_MEMC_REGISTER_BIT_START);
	int bitEnd = GetDlgItemInt(IDC_EDIT_MEMC_REGISTER_BIT_END);
	int decValue1 = GetDlgItemInt(IDC_EDIT_MEMC_REGISTER_DEC_VALUE);
	SetPosBitValue(bitStart, bitEnd, decValue1);
}
void CMemcSubRegisterValueDlg::updateDocData()
{
	if (m_docMemc == NULL) {
		return;
	}
	mListCtrlMode.ResetContent();
	mListCtrlParameters.ResetContent();

	xml_node rootnode = m_docMemc.first_child();
	xml_node next = rootnode.first_child();
	m_strList.RemoveAll();
	while (next != NULL)
	{
		if (strcmp(next.name(), "mode") == 0)
		{
			m_strList.AddTail(next.attribute("Name").value());
			mListCtrlMode.AddString(next.attribute("Name").value());
		}
		next = next.next_sibling();
	}
	if (mListCtrlMode.GetCount() <= 0) {
		AfxMessageBox(_T("Load Memc xml Fail,Xml file is invalidate format."));
		return;
	}
	//读取当前默认选中的“Mode 节点信息，获取选中的mode对应的子节点“param”节点列表”
	mListCtrlMode.SetCurSel(0);
	CString   strTemp;
	mListCtrlMode.GetText(mListCtrlMode.GetCurSel(), strTemp);
	xml_node curSelNode = rootnode.find_child_by_attribute("mode", "Name", strTemp);
	if (curSelNode != NULL)
	{
		mListCtrlParameters.ResetContent();
		xml_node firstParmaNode = curSelNode.first_child();
		while (firstParmaNode != NULL)
		{
			if (strcmp(firstParmaNode.name(), "param") == 0)
			{
				mListCtrlParameters.AddString(firstParmaNode.attribute("Name").value());
			}
			firstParmaNode = firstParmaNode.next_sibling();
		}
	}
	mListCtrlParameters.SetCurSel(0);
	//读取当前默认选中的“param 节点信息，填充到编辑框”
    OnLbnSelchangeListMemcRegisterParameters();


	mListCtrlMode.Invalidate();
}

void CMemcSubRegisterValueDlg::OnBnClickedButtonSearch()
{
	CString key;
	mCtrlEtSearch.GetWindowText(key);
	xml_node rootnode = m_docMemc.first_child();
	searchResult = 0;
	showCurrentResult = 0;
	m_searchList.RemoveAll();
	for (int j = 0;j < mListCtrlMode.GetCount();j++) {
		CString modeTemp;
		mListCtrlMode.GetText(j, modeTemp);
		xml_node curSelNode = rootnode.find_child_by_attribute("mode", "Name", modeTemp);
		if (curSelNode != NULL)
		{
			xml_node firstParmaNode = curSelNode.first_child();
			CList<int,  int&> list;
			int pos = 0;
			while (firstParmaNode != NULL)
			{
				if (strcmp(firstParmaNode.name(), "param") == 0)
				{
					CString pStr = firstParmaNode.attribute("Name").value();
					if (pStr.Find(key) != -1) {
						SearchInfo si;
						si.index = searchResult;
						si.modeIndex = j;
						si.paramIndex = pos;
						si.modeName = modeTemp;
						si.params = pStr;
						m_searchList.AddTail(si);
						searchResult++;
					}
					pos++;
				}
				firstParmaNode = firstParmaNode.next_sibling();
			}
		}
	}
	CString resultStr;
	if (m_searchList.GetSize() > 0) {
		//SetDlgItemInt(IDC_STATIC_SEARCH_RESULT_MEMC, searchResult);
		SearchInfo info = m_searchList.GetAt(m_searchList.GetHeadPosition());
		int modeIndex =mListCtrlMode.FindString(0, info.modeName);
		showCurrentResult = 0;
		mListCtrlMode.SetCurSel(modeIndex);
		OnLbnSelchangeListMemcRegisterMode();
		int parmasIndex  = mListCtrlParameters.FindString(0, info.params);
		 mListCtrlParameters.SetCurSel(parmasIndex);
		OnLbnSelchangeListMemcRegisterParameters();
		resultStr.Format("%d/%d", showCurrentResult+1, searchResult);
		SetDlgItemText(IDC_STATIC_SEARCH_RESULT_MEMC, resultStr);
	}
	else {	
		resultStr.Format("%d/%d", showCurrentResult+1, searchResult);
		SetDlgItemText(IDC_STATIC_SEARCH_RESULT_MEMC, resultStr);
	}
}





void CMemcSubRegisterValueDlg::OnEnChangeEditMemcRegisterDecValue()
{
	// TODO:  如果该控件是 RICHEDIT 控件，它将不
	// 发送此通知，除非重写 CDialog::OnInitDialog()
	// 函数并调用 CRichEditCtrl().SetEventMask()，
	// 同时将 ENM_CHANGE 标志“或”运算到掩码中。
	if (GetFocus() != GetDlgItem(IDC_EDIT_MEMC_REGISTER_DEC_VALUE)) 
	{
		return;
	}
	CString decValue;
	mEtDecValue.GetWindowText(decValue);
	if (decValue.IsEmpty()) {
		mEtValue.SetWindowText("");
		return;
	}
	int i = _ttoi(decValue);
	CString value;
	value.Format("%X", i);
	mEtValue.SetWindowText(value);
	int bitStart = GetDlgItemInt(IDC_EDIT_MEMC_REGISTER_BIT_START);
	int bitEnd = GetDlgItemInt(IDC_EDIT_MEMC_REGISTER_BIT_END);
	int decValue1 = GetDlgItemInt(IDC_EDIT_MEMC_REGISTER_DEC_VALUE);
	SetPosBitValue(bitStart, bitEnd, decValue1);

}


void CMemcSubRegisterValueDlg::OnHotKey(UINT nHotKeyId, UINT nKey1, UINT nKey2)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (nHotKeyId == 1) {

		for (int i = 0;i < 32;i++) {
			((CButton*)GetDlgItem(m_ValueCtrlIds[i]))->ShowWindow(SW_HIDE);
			
		}
		mEtBitStart.ShowWindow(SW_SHOW);
		mEtBitEnd.ShowWindow(SW_SHOW);
		mEtAddr.ShowWindow(SW_SHOW);
		m_staAddr.ShowWindow(SW_SHOW);
		m_staBitEnd.ShowWindow(SW_SHOW);
		m_staBitStart.ShowWindow(SW_SHOW);

	}

	CDialog::OnHotKey(nHotKeyId, nKey1, nKey2);
}



void CMemcSubRegisterValueDlg::OnEnChangeEditRegisterMemcValue()
{
	if (GetFocus() != GetDlgItem(IDC_EDIT_REGISTER_MEMC_VALUE))
	{
		return;
	}
	CString strValue;
	mEtValue.GetWindowText(strValue);
	if (strValue.IsEmpty()) {
		return;
	}
	string str(strValue.GetString());
	int i = stoi(str,0,16);
	CString value;
	value.Format("%d", i);
	mEtDecValue.SetWindowText(value);
	int bitStart = GetDlgItemInt(IDC_EDIT_MEMC_REGISTER_BIT_START);
	int bitEnd = GetDlgItemInt(IDC_EDIT_MEMC_REGISTER_BIT_END);
	int decValue = GetDlgItemInt(IDC_EDIT_MEMC_REGISTER_DEC_VALUE);
	SetPosBitValue(bitStart, bitEnd, decValue);
}


void CMemcSubRegisterValueDlg::OnBnClickedButtonMemcRExport()
{
	CFileDialog dlg(FALSE, _T("xml"), _T("Memc.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("MEMC Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);

	if (IDOK != dlg.DoModal())
	{
		AfxMessageBox(_T("Save Memc Param Fail!"));
		return;
	}
	CString decValue;
	mEtDecValue.GetWindowText(decValue);
	CString   strTemp;
	xml_node* rootnode = &m_docMemc.first_child();
	mListCtrlMode.GetText(mListCtrlMode.GetCurSel(), strTemp);
	xml_node* curSelNode = &rootnode->find_child_by_attribute("mode", "Name", strTemp);
	CString curParam;
	mListCtrlParameters.GetText(mListCtrlParameters.GetCurSel(), curParam);
	xml_node* paramnode = &curSelNode->find_child_by_attribute("Name", curParam);
	DWORD dwAddr = paramnode->attribute("Addr").as_int();
	DWORD dwValue = _ttoi(decValue);
	DWORD retValue = getAddrValue(paramnode->attribute("Name").as_string(), dwAddr, dwValue);

	paramnode->attribute("DecValue").set_value(decValue);
	int i = _ttoi(decValue);
	CString value;
	value.Format("%X", i);
	paramnode->attribute("Value").set_value(value);
	m_docMemc.save_file(dlg.GetPathName());
}


BOOL CMemcSubRegisterValueDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{

	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	for (int i = 0;i < 32;i++) {
		if (nCtrlID == m_ValueCtrlIds[i]) {
			int bit = GetDlgItemInt(nCtrlID);
			if (bit == 0) {
				SetDlgItemInt(nCtrlID, 1);
			}
			else {
				SetDlgItemInt(nCtrlID, 0);
			}
			int bitStart = GetDlgItemInt(IDC_EDIT_MEMC_REGISTER_BIT_START);
			int bitEnd = GetDlgItemInt(IDC_EDIT_MEMC_REGISTER_BIT_END);
			int decValue = GetDlgItemInt(IDC_EDIT_MEMC_REGISTER_DEC_VALUE);
			//SetPosBitValue(bitStart, bitEnd, decValue);
			int nValue = GetPosBitValue(bitStart, bitEnd);
			SetDlgItemInt(IDC_EDIT_MEMC_REGISTER_DEC_VALUE, nValue);
			decValue = GetDlgItemInt(IDC_EDIT_MEMC_REGISTER_DEC_VALUE);
			CString value;
			value.Format("%X", decValue);
			mEtValue.SetWindowText(value);
			break;
		}
	}

	return CDialog::OnCommand(wParam, lParam);
}
DWORD CMemcSubRegisterValueDlg::GetPosBitValue(int start, int end)
{
	DWORD dwRet = 0;
	int j = 0;
	for (int i = start;i <= end;i++) {
		int bit = GetDlgItemInt(m_ValueCtrlIds[i]);
		dwRet += bit << j++;
	}
	return dwRet;
}
void CMemcSubRegisterValueDlg::SetPosBitValue(int start, int end, INT32 value)
{
	value = value << start;
	std::bitset<32> bitnum(value);
	DWORD dwRet = 0;
	int j = 0;
	for (int i = 0;i < 32;i++) {
		SetDlgItemInt(m_ValueCtrlIds[i],bitnum[i]?1:0);
		if (i<start || i>end) {
			((CButton*)GetDlgItem(m_ValueCtrlIds[i]))->EnableWindow(FALSE);
		}
		else {
			((CButton*)GetDlgItem(m_ValueCtrlIds[i]))->EnableWindow(TRUE);
		}
	}
}


void CMemcSubRegisterValueDlg::OnBnClickedButtonMemcSetModeValue()
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	CString   strTemp;
	xml_node rootnode = m_docMemc.first_child();
	mListCtrlMode.GetText(mListCtrlMode.GetCurSel(), strTemp);

	xml_node curSelNode = rootnode.find_child_by_attribute("mode", "Name", strTemp);
	if (curSelNode != NULL)
	{
		xml_node firstParmaNode = curSelNode.first_child();
		while (firstParmaNode != NULL)
		{
			if (strcmp(firstParmaNode.name(), "param") == 0)
			{
				xml_node paramnode = curSelNode.find_child_by_attribute("Name", firstParmaNode.attribute("Name").value());
				int bitStart = paramnode.attribute("BitStart").as_int();
				int bitEnd = paramnode.attribute("BitEnd").as_int();
				int value = paramnode.attribute("DecValue").as_int();
				DWORD addr = paramnode.attribute("Addr").as_int();
				DWORD retValue = getAddrValue(paramnode.attribute("Name").as_string(), addr, value);
				int i = 0;
				SetValueToDut(addr, retValue);
			}
			firstParmaNode = firstParmaNode.next_sibling();
		}
	}
	AfxMessageBox("Set Mode value succes!");
}


void CMemcSubRegisterValueDlg::OnBnClickedButtonMemcSetAllValue()
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	xml_node rootnode = m_docMemc.first_child();
	xml_node next = rootnode.first_child();
	while (next != NULL)
	{
		if (strcmp(next.name(), "mode") == 0)
		{
			xml_node curSelNode = rootnode.find_child_by_attribute("mode", "Name", next.attribute("Name").value());
			bool isUndown = FALSE;
			for (int i = 0;i < unDownList.GetSize();i++) {
				if (!unDownList.GetAt(i).CompareNoCase(next.attribute("Name").value())) {
					isUndown = TRUE;
					break;
				}
			}
			if (isUndown) {
				CString te = next.attribute("Name").value();
				next = next.next_sibling();
				continue;
			}
			if (curSelNode != NULL)
			{
				xml_node firstParmaNode = curSelNode.first_child();
				while (firstParmaNode != NULL)
				{
					if (strcmp(firstParmaNode.name(), "param") == 0)
					{
						xml_node paramnode = curSelNode.find_child_by_attribute("Name", firstParmaNode.attribute("Name").value());
						int bitStart = paramnode.attribute("BitStart").as_int();
						int bitEnd = paramnode.attribute("BitEnd").as_int();
						int value = paramnode.attribute("DecValue").as_int();
						DWORD addr = paramnode.attribute("Addr").as_int();
						if (addr == 0x581001B0) {
							AfxMessageBox("Addrsssss!");
						}
						DWORD retValue = getAddrValue(paramnode.attribute("Name").as_string(), addr, value);
						SetValueToDut(addr, retValue);
					}
					firstParmaNode = firstParmaNode.next_sibling();
				}
			}
		}
		next = next.next_sibling();
	}
	AfxMessageBox("Set register value succes!");
}


void CMemcSubRegisterValueDlg::OnBnClickedButtonMemcRegGetValue()
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	CString   strTemp;
	xml_node* rootnode = &m_docMemc.first_child();
	mListCtrlMode.GetText(mListCtrlMode.GetCurSel(), strTemp);
	xml_node* curSelNode = &rootnode->find_child_by_attribute("mode", "Name", strTemp);
	CString curParam;
	mListCtrlParameters.GetText(mListCtrlParameters.GetCurSel(), curParam);
	xml_node* paramnode = &curSelNode->find_child_by_attribute("Name", curParam);
	DWORD dwAddr = paramnode->attribute("Addr").as_int();
	int bitStart = GetDlgItemInt(IDC_EDIT_MEMC_REGISTER_BIT_START);
	int bitEnd = GetDlgItemInt(IDC_EDIT_MEMC_REGISTER_BIT_END);
	int decValue = GetDlgItemInt(IDC_EDIT_MEMC_REGISTER_DEC_VALUE);
	int value = 0;
	GetValueFromTV(dwAddr, bitStart, bitEnd, value);
	char ch[16] = { 0 };
	sprintf(ch, "%X", value);
	SetDlgItemInt(IDC_EDIT_MEMC_GET_REG_VALUE, value);
	SetDlgItemText(IDC_EDIT_MEMC_GET_HEX_VALUE, ch);
	AfxMessageBox("Get  register value succes!");
}


BOOL CMemcSubRegisterValueDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 在此添加专用代码和/或调用基类
	if (WM_KEYDOWN == pMsg->message && VK_RETURN == pMsg->wParam) {
		CString searchText;
		GetDlgItemText(IDC_EDIT_SEARCH, searchText);
		if (!searchText.IsEmpty()&& m_docMemc != NULL) {
			OnBnClickedButtonSearch();
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}

SearchInfo* GetAt(CList<SearchInfo>& list, int index)
{
	if (index < 0)
		return nullptr; // 索引不能是负数

	int currentIndex = 0;
	SearchInfo *item = nullptr;
	for (POSITION pos = list.GetHeadPosition(); pos != nullptr;)
	{
		item = &(list.GetNext(pos));
		if (currentIndex == index)
			break;
		currentIndex++;
	}
	return item;
}
void CMemcSubRegisterValueDlg::OnBnClickedButtonMemcSearchResultNext()
{
	
	int position = 0;
	if (showCurrentResult < searchResult) {
		
		SearchInfo* info = GetAt(m_searchList, showCurrentResult++);
		if (info == nullptr) {
			return;
		}

		int modeIndex = mListCtrlMode.FindString(0, info->modeName);
		mListCtrlMode.SetCurSel(modeIndex);
		OnLbnSelchangeListMemcRegisterMode();
		int parmasIndex = mListCtrlParameters.FindString(0, info->params);
		mListCtrlParameters.SetCurSel(parmasIndex);
		OnLbnSelchangeListMemcRegisterParameters();
		CString resultStr;
		resultStr.Format("%d/%d", showCurrentResult , searchResult);
		SetDlgItemText(IDC_STATIC_SEARCH_RESULT_MEMC, resultStr);
	}
}



void CMemcSubRegisterValueDlg::OnBnClickedButtonMemcGetAllValue()
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	if (m_docMemc == NULL)
	{
		AfxMessageBox("Have no register address ,please import MEMC xml.");
		return;
	}
	xml_node rootnode = m_docMemc.first_child();
	xml_node next = rootnode.first_child();
	ExtractParamInfo(rootnode);
	/*
	while (next != NULL)
	{
		if (strcmp(next.name(), "mode") == 0)
		{
			xml_node curSelNode = rootnode.find_child_by_attribute("mode", "Name", next.attribute("Name").value());
			bool isUndown = FALSE;
			CString temps = next.attribute("Name").value();
			for (int i = 0;i < unDownList.GetSize();i++) {
				if (!unDownList.GetAt(i).CompareNoCase(next.attribute("Name").value())) {
					isUndown = TRUE;
					break;
				}
			}
			if (isUndown) {
				CString te = next.attribute("Name").value();
				next = next.next_sibling();
				continue;
			}
			if (curSelNode != NULL)
			{
				xml_node firstParmaNode = curSelNode.first_child();
				while (firstParmaNode != NULL)
				{
					if (strcmp(firstParmaNode.name(), "param") == 0)
					{
						xml_node paramnode = curSelNode.find_child_by_attribute("Name", firstParmaNode.attribute("Name").value());
						int bitStart = paramnode.attribute("BitStart").as_int();
						int bitEnd = paramnode.attribute("BitEnd").as_int();
						int value = paramnode.attribute("DecValue").as_int();
						DWORD addr = paramnode.attribute("Addr").as_int();
						//DWORD retValue = getAddrValue(paramnode.attribute("Name").as_string(), addr, value);
						INT32 getValueInt = 0;
						if (addr == 0x581001B0) {
							AfxMessageBox("Addrsssss!");
						}
						GetValueFromTV(addr, bitStart, bitEnd, getValueInt);

						paramnode.attribute("DecValue").set_value(getValueInt);
						char hexText[32];
						sprintf_s(hexText, "%X", getValueInt);
						paramnode.attribute("Value").set_value(hexText);
					}
					firstParmaNode = firstParmaNode.next_sibling();
				}
			}
		}
		next = next.next_sibling();
	}*/
	if (g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Get all register value succes!");
	}
	updateDocData();
}



void CMemcSubRegisterValueDlg::ExtractParamInfo(const pugi::xml_node& root) {
	// 遍历所有的 mode 节点
	for (pugi::xml_node mode : root.children("mode")) {
		std::string modeName = mode.attribute("Name").as_string();

		// 遍历 mode 下的所有 param 节点
		for (pugi::xml_node param : mode.children("param")) {
			ParamInfo info;
			info.name = param.attribute("Name").as_string();
			info.value = param.attribute("Value").as_string();
			info.decValue = param.attribute("DecValue").as_int();
			info.addr = param.attribute("Addr").as_uint();
			info.bitStart = param.attribute("BitStart").as_int();
			info.bitEnd = param.attribute("BitEnd").as_int();
			int getValueInt = 0;

			GetValueFromTV(info.addr, info.bitStart, info.bitEnd, getValueInt);
			param.attribute("DecValue").set_value(getValueInt);
			char hexText[32];
			sprintf_s(hexText, "%X", getValueInt);
			param.attribute("Value").set_value(hexText);
		}
	}
}