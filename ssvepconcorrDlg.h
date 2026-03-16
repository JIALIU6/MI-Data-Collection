// ssvepconcorrDlg.h : header file
//

#if !defined(AFX_SSVEPCONCORRDLG_H__F271F12A_BDD0_4925_9092_8FFA5CAAA934__INCLUDED_)
#define AFX_SSVEPCONCORRDLG_H__F271F12A_BDD0_4925_9092_8FFA5CAAA934__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "EEGAMP.h"
/////////////////////////////////////////////////////////////////////////////
// CSsvepconcorrDlg dialog

class CSsvepconcorrDlg : public CDialog
{
// Construction
public:
	CSsvepconcorrDlg(CWnd* pParent = NULL);	// standard constructor

	void DataChange();

//	int m_nInitialColor;	// Control the initial color of the grids.
// Dialog Data
	//{{AFX_DATA(CSsvepconcorrDlg)
	enum { IDD = IDD_SSVEPCONCORR_DIALOG };
	CEdit	m_ctrlFeetlen;
	CEdit	m_ctrlExplen;
	CButton	m_ctrlReset;
	CEdit	m_ctrlSession;
	CEdit	m_ctrlRightlen;
	CEdit	m_ctrlLeftlen;
	CEdit	m_ctrlBlank;
	CButton	m_ctrlSave;
	CButton	m_ctrlWatch;
	CString	m_strDeviceID;
	float	m_fLeftlen;
	float	m_fRightlen;
	int		m_iSession;
	float	m_fBlankLen;
	float	m_fExplen;
	float	m_fFeetlen;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSsvepconcorrDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CSsvepconcorrDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnWatch();
	virtual void OnCancel();
	afx_msg void OnSave();
	afx_msg void OnReset();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
double canoncorr(double x[][2], double y[][3]);
//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SSVEPCONCORRDLG_H__F271F12A_BDD0_4925_9092_8FFA5CAAA934__INCLUDED_)
