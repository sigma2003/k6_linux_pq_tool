// ListCtrlScript.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "ListCtrlScript.h"
#include "VideoDecoderScript.h"
#include "VideoDecoderDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CVideoDecoderDlg *g_pVideoDecoder;
/////////////////////////////////////////////////////////////////////////////
// CListCtrlScript

CListCtrlScript::CListCtrlScript()
{
}

CListCtrlScript::~CListCtrlScript()
{
}


BEGIN_MESSAGE_MAP(CListCtrlScript, CListCtrl)
	//{{AFX_MSG_MAP(CListCtrlScript)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CListCtrlScript message handlers

BOOL CListCtrlScript::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN)
	{
		switch (pMsg->wParam)
		{ 
		case VK_DELETE:
			{
				DeleteSelItem();
			}	
			break; 
		}
	}
	else if(pMsg->message==WM_CHAR)
	{
		switch (pMsg->wParam)
		{
		case '+':
			ItemMove(0);
			break;
		case '-':
			ItemMove(1);
			break;
		}
	}
	return CListCtrl::PreTranslateMessage(pMsg);
}

void CListCtrlScript::ItemMove(UINT nDirect)
{
	if (GetSelectedCount() != 1) return;
	int nIndex = GetNextItem(-1, LVNI_ALL | LVNI_SELECTED);
	CVideoDecoderScript* pdlgScript = (CVideoDecoderScript*)GetParent();

	int nSrcIndex = g_pVideoDecoder->m_cmbSource.GetCurSel();
	if (nDirect)
	{
		if (nIndex > 0)
		{
			DWORD dwTemp;
			dwTemp = g_pVideoDecoder->m_svdScript[nSrcIndex][nIndex-1];
			g_pVideoDecoder->m_svdScript[nSrcIndex][nIndex-1] = g_pVideoDecoder->m_svdScript[nSrcIndex][nIndex];
			g_pVideoDecoder->m_svdScript[nSrcIndex][nIndex] = dwTemp;
			
			pdlgScript->RefreshList();
			SetItemState(nIndex-1, LVIS_SELECTED, LVIS_SELECTED);
		}
	}
	else
	{
		int nCount = GetItemCount();
		if (nIndex < nCount-1)
		{
			DWORD dwTemp;
			dwTemp = g_pVideoDecoder->m_svdScript[nSrcIndex][nIndex+1];
			g_pVideoDecoder->m_svdScript[nSrcIndex][nIndex+1] = g_pVideoDecoder->m_svdScript[nSrcIndex][nIndex];
			g_pVideoDecoder->m_svdScript[nSrcIndex][nIndex] = dwTemp;

			pdlgScript->RefreshList();
			SetItemState(nIndex+1, LVIS_SELECTED, LVIS_SELECTED);
		}
	}
}

void CListCtrlScript::DeleteSelItem()
{
	int i;
	int nIndex = -1;
	int nCount = GetItemCount();
	CVideoDecoderScript* pdlgScript = (CVideoDecoderScript*)GetParent();
	int nSrcIndex = g_pVideoDecoder->m_cmbSource.GetCurSel();
	BOOL *pbIndexQue = new BOOL[nCount];
	memset(pbIndexQue, 0, sizeof(BOOL)*nCount);
	for (i = -1; i < nCount-1; i++)
	{
		nIndex = GetNextItem(i, LVNI_ALL | LVNI_SELECTED);
		if (nIndex != -1)
		{
			i = nIndex-1;
			pbIndexQue[nIndex] = TRUE;
			TRACE("Item %d selected!!\n", nIndex);
		}
	}
	for (i = nCount -1; i >= 0; i--)
	{
		if (pbIndexQue[i])
		{
			g_pVideoDecoder->m_svdScript[nSrcIndex].RemoveAt(i);
		}
	}
	pdlgScript->RefreshList();
	delete [] pbIndexQue;
}