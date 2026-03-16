// ssvepconcorr.h : main header file for the SSVEPCONCORR application
//

#if !defined(AFX_SSVEPCONCORR_H__CA30A4ED_BF6E_4A8D_900E_6698E959BE5A__INCLUDED_)
#define AFX_SSVEPCONCORR_H__CA30A4ED_BF6E_4A8D_900E_6698E959BE5A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CSsvepconcorrApp:
// See ssvepconcorr.cpp for the implementation of this class
//

class CSsvepconcorrApp : public CWinApp
{
public:
	CSsvepconcorrApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSsvepconcorrApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CSsvepconcorrApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SSVEPCONCORR_H__CA30A4ED_BF6E_4A8D_900E_6698E959BE5A__INCLUDED_)
