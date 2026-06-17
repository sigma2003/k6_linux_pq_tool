#pragma once
#include "afxdialogex.h"
#include "DataStruct.h"

// C3DLutSubPageColorProtect 对话框

class C3DLutSubPageColorProtect : public CDialogEx
{
	DECLARE_DYNAMIC(C3DLutSubPageColorProtect)

public:
	C3DLutSubPageColorProtect(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~C3DLutSubPageColorProtect();

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_3DLUT_SUBPAGE_COLOR_PROTECT };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
private:
	Lut3DColorProtect m_lut3DColorProtect = {};

	void SetItemText(UINT nID, float value);

public:
	void SetData(Lut3DColorProtect data);
	void UpdateUi();
};
