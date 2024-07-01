#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#include "afxcmn.h"
#include "afxwin.h"

class CCode : public CDialog
{
public:

	static CString Decode(CString szData, CString strKey);

	static CString Encode(CString szData, CString strKey);

	static CString FirstEncode(CString szData, CString strKey);

	CCode();

	virtual ~CCode();

};
