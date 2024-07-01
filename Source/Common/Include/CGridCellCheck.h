#ifndef _CGRIDCELLCHECK_H_
#define _CGRIDCELLCHECK_H_


/////////////////////////////////////////////////////////////////////////////


// CGridCellCheck.h : header file
//
// MFC Grid Control - Grid combo cell class header file
//
// Written by Chris Maunder <chris@codeproject.com>
// Copyright (c) 1998-2005. All Rights Reserved.
//
// This code may be used in compiled form in any way you desire. This
// file may be redistributed unmodified by any means PROVIDING it is 
// not sold for profit without the authors written consent, and 
// providing that this notice and the authors name and all copyright 
// notices remains intact. 
//
// An email letting me know how you are using it would be nice as well. 
//
// This file is provided "as is" with no expressed or implied warranty.
// The author accepts no liability for any damage/loss of business that
// this product may cause.
//
// For use with CGridCtrl v2.22+


/////////////////////////////////////////////////////////////////////////////


#include "CGridCell.h"


/////////////////////////////////////////////////////////////////////////////


/// 网格检查单元格类：非线程安全
class FRAMEWORK_GUI_API CGridCellCheck : public CGridCell
{
    friend class CGridCtrl;
    DECLARE_DYNCREATE(CGridCellCheck)

public:
    CGridCellCheck();

public:
	BOOL SetCheck(BOOL bChecked = TRUE);
	BOOL GetCheck();

    VOID SetShowEdit(BOOL bShowEdit)    {   m_bShowEdit = bShowEdit;    }
    BOOL GetShowEdit()  {   return m_bShowEdit; }

// Operations
	virtual CSize GetCellExtent(CDC* pDC);
    virtual void OnClick( CPoint PointCellRelative);
    virtual BOOL GetTextRect( LPRECT pRect);
    virtual BOOL Edit(int nRow, int nCol, CRect rect, CPoint point, UINT nID, UINT nChar);

protected:
	CRect GetCheckPlacement();

    virtual BOOL Draw(CDC* pDC, int nRow, int nCol, CRect rect, BOOL bEraseBkgnd = TRUE);

protected:
    BOOL  m_bChecked;
    CRect m_Rect;
    BOOL m_bShowEdit;
};


/////////////////////////////////////////////////////////////////////////////


#endif