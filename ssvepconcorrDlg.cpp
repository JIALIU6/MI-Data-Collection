// ssvepconcorrDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ssvepconcorr.h"
#include "ssvepconcorrDlg.h"
#include "Blocksock.h"
#include <afxmt.h>

#include "iostream.h"
#include "math.h"
#include <iostream>
#include <complex>
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PRECISION1 32768
#define PRECISION2 16384

const experimentNum = 25;

const int nRouteNum = 65;

CString g_strServerName= "127.0.0.1";

struct CarState //Luzheng revised on July 21, 2020; 代表一次接收40 ms;65代表通道数，最后一个通道是TRIGGER值
{
	float Ch1[nRouteNum];

};  //时延的数据结构
/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSsvepconcorrDlg dialog

CSsvepconcorrDlg::CSsvepconcorrDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSsvepconcorrDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSsvepconcorrDlg)
	m_strDeviceID = _T("");
	m_fLeftlen = 0.0f;
	m_fRightlen = 0.0f;
	m_iSession = 0;
	m_fBlankLen = 0.0f;
	m_fExplen = 0.0f;
	m_fFeetlen = 0.0f;
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

	
}

void CSsvepconcorrDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSsvepconcorrDlg)
	DDX_Control(pDX, IDC_FEETLEN, m_ctrlFeetlen);
	DDX_Control(pDX, IDC_Explen, m_ctrlExplen);
	DDX_Control(pDX, IDC_RESET, m_ctrlReset);
	DDX_Control(pDX, IDC_SESSION, m_ctrlSession);
	DDX_Control(pDX, IDC_RIGHTLEN, m_ctrlRightlen);
	DDX_Control(pDX, IDC_LEFTLEN, m_ctrlLeftlen);
	DDX_Control(pDX, IDC_BLANKLEN, m_ctrlBlank);
	DDX_Control(pDX, IDC_SAVE, m_ctrlSave);
	DDX_Control(pDX, IDWATCH, m_ctrlWatch);
	DDX_Text(pDX, IDC_DEVICEID, m_strDeviceID);
	DDX_Text(pDX, IDC_LEFTLEN, m_fLeftlen);
	DDX_Text(pDX, IDC_RIGHTLEN, m_fRightlen);
	DDX_Text(pDX, IDC_SESSION, m_iSession);
	DDX_Text(pDX, IDC_BLANKLEN, m_fBlankLen);
	DDX_Text(pDX, IDC_Explen, m_fExplen);
	DDX_Text(pDX, IDC_FEET, m_fFeetlen);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CSsvepconcorrDlg, CDialog)
	//{{AFX_MSG_MAP(CSsvepconcorrDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDWATCH, OnWatch)
	ON_BN_CLICKED(IDC_SAVE, OnSave)
	ON_BN_CLICKED(IDC_RESET, OnReset)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSsvepconcorrDlg message handlers
#define pi 3.1416
HANDLE g_hDevice;
STRU_DEVICE_INFO g_struDeviceInfo;

int g_nTimes = 0;
int g_nFlag = 0;		// Indicate the first data window.
int g_nIndex = 0;
long g_lData = 0;		// The index of buffer for saving the EEG data acquired.
DWORD g_dwNullTimes;	// Count the number  of times of failing reading data from device.

int leftLen = 0;
int rightLen = 0;
int feetLen = 0;
int blankLen = 0;
int session = 0;

const int samplingFrequency = 1000;

int experimentTime;

// 开辟了g_pBuffer这么大的内存，实际上用不了这么多

float g_pBufferTmp[5][nRouteNum];//40 表示每次接收40 ms；Luzheng Bi revised on July 21,2020;
float g_pBuffer[nRouteNum*1000*1000];

const int usedChannel = 3;
BOOL g_bControlFlag = TRUE;

const int COLLECTIONGPERIOD=1;

BOOL g_bWatch;
CWinThread* g_pThread;
UINT Thread_IO_InData(LPVOID pParam);
UINT MainServerThread(LPVOID pParam);
void Delay(float delayTime);
void setFont(int height, CFont *font, char *name);

CCriticalSection g_cs;

HANDLE g_hEventStartCollect;
HANDLE g_hEventEndCollect;
HANDLE g_hEventMIStart;

CFont * myFont = new CFont();

BOOL CSsvepconcorrDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	setFont(24, myFont, "Consolas");
	// TODO: Add extra initialization here


	UpdateData(TRUE);
	
	m_fLeftlen = 8;
	m_fRightlen = 8;
	m_fFeetlen = 8;
	m_fBlankLen = 3;
	m_iSession = 1;

	leftLen = m_fLeftlen;
	rightLen = m_fRightlen;
	feetLen = m_fFeetlen;
	blankLen = m_fBlankLen+2;
	session = m_iSession;

	g_struDeviceInfo= ReadDeviceInfo(g_hDevice);
	m_strDeviceID.Format("%d", g_struDeviceInfo.nDeviceID);

	UpdateData(FALSE);
	g_bWatch = FALSE;

	m_ctrlReset.EnableWindow(FALSE);
	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CSsvepconcorrDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CSsvepconcorrDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CSsvepconcorrDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CSsvepconcorrDlg::OnWatch() 
{
	// TODO: Add your control notification handler code here
	WSADATA wsd;
	VERIFY(WSAStartup(0x0202, &wsd) == 0);

	if (!g_bWatch)
	{	
		m_ctrlWatch.SetWindowText(_T("Stop Watching"));
		m_ctrlWatch.EnableWindow(FALSE);
		m_ctrlSave.EnableWindow(FALSE);
		m_ctrlReset.EnableWindow(FALSE);

		this->GetDlgItem(IDC_LeftHand)->ShowWindow(FALSE);
		this->GetDlgItem(IDC_RightHand)->ShowWindow(FALSE);
		this->GetDlgItem(IDC_TwoFeet)->ShowWindow(FALSE);

		g_bWatch = TRUE;

		g_hEventStartCollect = CreateEvent(NULL, TRUE, FALSE, NULL);
		g_hEventEndCollect = CreateEvent(NULL, TRUE, FALSE, NULL);
		g_hEventMIStart = CreateEvent(NULL, TRUE, FALSE, NULL);

		g_pThread = AfxBeginThread(&MainServerThread, NULL);

	}
	else
	{
		g_bWatch = FALSE;
		m_ctrlWatch.SetWindowText(_T("Start Watching"));
		m_ctrlWatch.EnableWindow(TRUE);
	}

	UpdateData(FALSE);

}

void CSsvepconcorrDlg::DataChange()
{
	return;
}

UINT Thread_IO_InData(LPVOID pParam)
{
	g_bWatch = TRUE;
	g_nTimes = 0;
	g_lData = 0;
	long lData = 0;			// The times of executing "ReadData()".
	g_dwNullTimes = 0;


	LARGE_INTEGER litmp;
	LONGLONG QPart1,QPart2;
	double dfMinus,dfFreq,dfTim;
	
	QueryPerformanceFrequency(&litmp);
	dfFreq=(double)litmp.QuadPart;



	CHttpBlockingSocket   sClient;
    CSockAddr saServer;
	CarState dCarState;
	
	try
	{
		sClient.Create();
		if(g_strServerName.GetAt(0)=='1'||g_strServerName.GetAt(0)=='2'||g_strServerName.GetAt(0)=='3'||g_strServerName.GetAt(0)=='4'||g_strServerName.GetAt(0)=='5'||g_strServerName.GetAt(0)=='6'||g_strServerName.GetAt(0)=='7'||g_strServerName.GetAt(0)=='8'||g_strServerName.GetAt(0)=='9')
			saServer=CSockAddr(g_strServerName, (USHORT)8712);
		else
			saServer=CBlockingSocket::GetHostByName(g_strServerName,8712);
		sClient.Connect(saServer);
	}
	catch(CBlockingSocketException *e)
	{
		char str[100]="";
		e->GetErrorMessage(str,100,NULL);
		AfxMessageBox(str);
		e->Delete();
		//exit(0);
	}
	
	int   n=0;

	while (WAIT_OBJECT_0 != WaitForSingleObject(g_hEventEndCollect, 0))
	{

		QueryPerformanceCounter(&litmp);
        QPart1=litmp.QuadPart;



		lData++;

		try
		{
			//  g_cs.Lock();
			n=sClient.Receive((char *) &dCarState,sizeof(dCarState),30);
			if (dCarState.Ch1[64]<0 ||dCarState.Ch1[64]>1) //Luzheng revised on July 22, 2020;
				continue;
		}
		
		catch(CBlockingSocketException *e)
		{
			char str[100]="";
			e->GetErrorMessage(str,100,NULL);
			AfxMessageBox("error1");
			e->Delete();
		}
		
		for (int crr=0;crr<nRouteNum;crr++)
		{
			g_pBufferTmp[0][crr]=		dCarState.Ch1[crr];
		}

		
		

		if (lData == 1)
			SetEvent(g_hEventStartCollect);

		WaitForSingleObject(g_hEventMIStart, INFINITE);

		for (int i = 0; i < 1; i++)//1 ms 也就是1个采样周期 LUZHENG BI REVISED ON JULY 21, 2020;
		{
			for (int j = 0; j < nRouteNum; j++)
			{
				g_cs.Lock();// critical section luzheng added on July 16,2020
				g_lData = nRouteNum * 1 * (lData - 1) + i * nRouteNum + j;//1 MS
				g_pBuffer[g_lData] = g_pBufferTmp[i][j];
				g_cs.Unlock();// critical section luzheng added on July 16,2020
			}
		}

		do
		{
			QueryPerformanceCounter(&litmp);
			QPart2=litmp.QuadPart;
			dfMinus=(double)(QPart2-QPart1);
			dfTim=dfMinus/dfFreq*1000;
		}	while(dfTim<(double)COLLECTIONGPERIOD);


	}
	
	FILE *fp;
	CString filePath;
	filePath.Format("%s%d%s", "d:\\MI_data_",experimentNum,".txt");
	
	fp = fopen(filePath, "w");
	
	long r;
	g_cs.Lock();// critical section luzheng added on July 16,2020
	r = (g_lData + 1) / nRouteNum;
	g_cs.Unlock();// critical section luzheng added on July 16,2020
	for (long li = 0; li < r; li++)
	{
		for (int j = 0; j < nRouteNum; j++)
			fprintf(fp, "%f\t", g_pBuffer[li * nRouteNum + j]);
		fprintf(fp, "\n");
	}
	fclose(fp);
	
	Beep(500,1000);
	
	sClient.Close();

	AfxEndThread(0);
	return 0;
}

UINT MainServerThread(LPVOID pParam)
{
	CSsvepconcorrDlg * pDlg = (CSsvepconcorrDlg *) AfxGetApp()->GetMainWnd();
	pDlg->GetDlgItem(IDC_STATIC_PROMPT)->SetFont(myFont);
	pDlg->SetDlgItemText(IDC_STATIC_PROMPT, _T("实验开始"));
	pDlg->GetDlgItem(IDC_LeftHand)->ShowWindow(FALSE);
	pDlg->GetDlgItem(IDC_RightHand)->ShowWindow(FALSE);
	pDlg->GetDlgItem(IDC_TwoFeet)->ShowWindow(FALSE);

	Sleep(3000);
	pDlg->SetDlgItemText(IDC_STATIC_PROMPT, _T("准备左手运动想象"));
	pDlg->GetDlgItem(IDC_LeftHand)->ShowWindow(TRUE);
	Sleep(3000);

	AfxBeginThread(&Thread_IO_InData, NULL, THREAD_BASE_PRIORITY_LOWRT);
	SetEvent(g_hEventMIStart);

	WaitForSingleObject(g_hEventStartCollect, INFINITE);

	while (WAIT_OBJECT_0 != WaitForSingleObject(g_hEventEndCollect, 0))
	{
		// do nothing
		// Operation to do, 显示左右运动想象的提示，控制组数以及时间

		for (int i = 0; i < session; i++)
		{
			pDlg->SetDlgItemText(IDC_STATIC_PROMPT, _T("左手运动想象"));
			pDlg->GetDlgItem(IDC_LeftHand)->ShowWindow(FALSE);
			pDlg->GetDlgItem(IDC_RightHand)->ShowWindow(FALSE);
			pDlg->GetDlgItem(IDC_TwoFeet)->ShowWindow(FALSE);
			// Start left hand motor imagery
			Delay(leftLen);
			// End left hand motor imagery

			pDlg->SetDlgItemText(IDC_STATIC_PROMPT, _T("休息"));
			// Start blank time
			Delay(blankLen-2);
			pDlg->SetDlgItemText(IDC_STATIC_PROMPT, _T("准备右手运动想象"));
			// Start blank time
			pDlg->GetDlgItem(IDC_RightHand)->ShowWindow(TRUE);
			Delay(3);

			// End blank time
			pDlg->SetDlgItemText(IDC_STATIC_PROMPT, _T("右手运动想象"));
			pDlg->GetDlgItem(IDC_LeftHand)->ShowWindow(FALSE);
			pDlg->GetDlgItem(IDC_RightHand)->ShowWindow(FALSE);
			pDlg->GetDlgItem(IDC_TwoFeet)->ShowWindow(FALSE);
			// Start right hand motor imagery
			Delay(rightLen);
			
			// End right hand motor imagery
			pDlg->SetDlgItemText(IDC_STATIC_PROMPT, _T("休息"));
			// Start blank time
			Delay(blankLen-2);
			pDlg->SetDlgItemText(IDC_STATIC_PROMPT, _T("准备双脚运动想象"));
			// Start blank time
			pDlg->GetDlgItem(IDC_TwoFeet)->ShowWindow(TRUE);
			Delay(3);

			pDlg->SetDlgItemText(IDC_STATIC_PROMPT, _T("双脚运动想象"));
			pDlg->GetDlgItem(IDC_LeftHand)->ShowWindow(FALSE);
			pDlg->GetDlgItem(IDC_RightHand)->ShowWindow(FALSE);
			pDlg->GetDlgItem(IDC_TwoFeet)->ShowWindow(FALSE);
			// Start left hand motor imagery
			Delay(feetLen);
			// End left hand motor imagery
			
			pDlg->SetDlgItemText(IDC_STATIC_PROMPT, _T("实验结束"));
			// Start blank time
			Delay(2);
			// End blank time

		}

		SetEvent(g_hEventEndCollect);
	}

	AfxEndThread(0);
	return 0;
}


void Delay(float delayTime)
{
	LARGE_INTEGER lTemp;
	LONGLONG QPart1, QPart2;
	double dfMinus, dfFreq, dfTim;

	QueryPerformanceFrequency(&lTemp);
	dfFreq = (double)lTemp.QuadPart;
	
	QueryPerformanceCounter(&lTemp);
	QPart1 = lTemp.QuadPart;
	
	do 
	{
		QueryPerformanceCounter(&lTemp);
		QPart2 = lTemp.QuadPart;
		dfMinus = (double)(QPart2 - QPart1);
		dfTim = dfMinus / dfFreq;
	} while (dfTim < delayTime);

}
void CSsvepconcorrDlg::OnCancel()
{
	// TODO: Add extra cleanup here
//	exit(0);
	CDialog::OnCancel();
}

void setFont(int height,CFont * font,char * name)
{
	LOGFONT lf;
	lf.lfHeight = 20;	lf.lfWidth = 0;
	lf.lfEscapement = 0;	lf.lfOrientation = 0;
	lf.lfWeight = 760;	lf.lfItalic= 0;
	lf.lfUnderline = 0;	lf.lfStrikeOut = 0;
	lf.lfCharSet = 134;	lf.lfOutPrecision = 3;
	lf.lfClipPrecision = 2;	lf.lfQuality = 1;
	lf.lfPitchAndFamily = 2;	lstrcpy(lf.lfFaceName, "Consolas");
	lf.lfOutPrecision = OUT_TT_ONLY_PRECIS;
	lf.lfHeight = height;
	lstrcpy(lf.lfFaceName, name);
	if (font != NULL)
	{
		font->DeleteObject();
		font->CreateFontIndirect(&lf);
	}
}

void CSsvepconcorrDlg::OnSave() 
{
	// TODO: Add your control notification handler code here

	UpdateData(TRUE);

	leftLen = m_fLeftlen;
	rightLen = m_fRightlen;
	feetLen = m_fFeetlen;
	blankLen = m_fBlankLen+2;
	session = m_iSession;

	experimentTime = int ((leftLen + rightLen + feetLen +3 * blankLen + 3) * session);
	m_fExplen = experimentTime;

	m_ctrlReset.EnableWindow(TRUE);
	m_ctrlSave.EnableWindow(FALSE);
	m_ctrlLeftlen.EnableWindow(FALSE);
	m_ctrlRightlen.EnableWindow(FALSE);
	m_ctrlFeetlen.EnableWindow(FALSE);
	m_ctrlSession.EnableWindow(FALSE);
	m_ctrlBlank.EnableWindow(FALSE);

	UpdateData(FALSE);
}


void CSsvepconcorrDlg::OnReset() 
{
	// TODO: Add your control notification handler code here
	m_ctrlSave.EnableWindow(TRUE);
	m_ctrlReset.EnableWindow(FALSE);
	m_ctrlLeftlen.EnableWindow(TRUE);
	m_ctrlRightlen.EnableWindow(TRUE);
	m_ctrlSession.EnableWindow(TRUE);
	m_ctrlBlank.EnableWindow(TRUE);
}
