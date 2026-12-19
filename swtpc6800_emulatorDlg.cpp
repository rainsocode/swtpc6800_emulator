// swtpc6800_emulatorDlg.cpp: 實作檔案
//

#pragma once
#include "pch.h"
#include "framework.h"
#include "swtpc6800_emulator.h"
#include "swtpc6800_emulatorDlg.h"
#include "afxdialogex.h"
#include "listDialog.h"
// #include "lpDialog.h"
#include "traceDialog.h"
#include "CDiskDialog.h"
#include "CROMDialog.h"
// #include "resetDialog.h"
#include "notifyDialog.h"
#include "confirmDialog.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// ROM、DiskのListBoxの選択肢をいくつまでsettings.txtに保存するのか
#define REC_HOWMANY 3


// Cswtpc6800emulatorDlg 對話方塊

Cswtpc6800emulatorDlg::Cswtpc6800emulatorDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_SWTPC6800_EMULATOR_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void Cswtpc6800emulatorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB1, m_tab);
	DDX_Control(pDX, IDC_EDIT1, m_term);
	DDX_Control(pDX, IDC_EDIT2, m_pout);
}

BEGIN_MESSAGE_MAP(Cswtpc6800emulatorDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_SIZE()
	ON_WM_TIMER()

	// ON_BN_CLICKED(IDPORT, &Cswtpc6800emulatorDlg::OnBnClickedPort)
	// ON_BN_CLICKED(IDROMSELECT, &Cswtpc6800emulatorDlg::OnBnClickedRomselect)
	// ON_BN_CLICKED(IDDISK0SELECT, &Cswtpc6800emulatorDlg::OnBnClickedDisk0select)
	// ON_BN_CLICKED(IDDISK1SELECT, &Cswtpc6800emulatorDlg::OnBnClickedDisk1select)
	// ON_BN_CLICKED(IDDISK2SELECT, &Cswtpc6800emulatorDlg::OnBnClickedDisk2select)

	ON_BN_CLICKED(IDCTRLC, &Cswtpc6800emulatorDlg::OnBnCtrlC)
	ON_BN_CLICKED(IDCOPY, &Cswtpc6800emulatorDlg::OnBnClickedCopy)
	ON_BN_CLICKED(IDPASTE, &Cswtpc6800emulatorDlg::OnBnClickedPaste)
	ON_BN_CLICKED(IDDELKEY, &Cswtpc6800emulatorDlg::OnBnClickedDelKey)
	ON_BN_CLICKED(IDDELETE, &Cswtpc6800emulatorDlg::OnBnClickedDelete)
	ON_BN_CLICKED(IDESCAPE, &Cswtpc6800emulatorDlg::OnBnClickedEscape)

	ON_BN_CLICKED(IDOK, &Cswtpc6800emulatorDlg::OnBnClickedOK)
	ON_BN_CLICKED(IDCANCEL, &Cswtpc6800emulatorDlg::OnBnClickedCancel)

	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB1, &Cswtpc6800emulatorDlg::OnSelchangeTab)
END_MESSAGE_MAP()


// Cswtpc6800emulatorDlg 訊息處理常式

BOOL Cswtpc6800emulatorDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	ReadSettings();

	// IDM_ABOUTBOX 必須在系統命令範圍之中。
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			// pSysMenu->DeleteMenu(4, MF_BYPOSITION);
			// pSysMenu->DeleteMenu(3, MF_BYPOSITION);
			// pSysMenu->DeleteMenu(0, MF_BYPOSITION);

			pSysMenu->AppendMenu(MF_SEPARATOR);

			WCHAR localeName[LOCALE_NAME_MAX_LENGTH] = { 0 };
			int ret = GetUserDefaultLocaleName(localeName, LOCALE_NAME_MAX_LENGTH);
			CString tester(localeName);
			if (tester == _T("zh-TW") || tester == _T("zh-HK"))
			{
				pSysMenu->AppendMenu(MF_STRING | MF_ENABLED, IDM_COPY, _T("複製      \t\t\t\tCtrl+C"));
				pSysMenu->AppendMenu(MF_STRING | MF_ENABLED, IDM_PASTE, _T("貼上      \t\t\t\tCtrl+V"));
				pSysMenu->AppendMenu(MF_STRING | MF_ENABLED, IDM_DELETE, _T("削除      \t\t\t\tDel"));
			}
			else if (tester == _T("ja-JP"))
			{
				pSysMenu->AppendMenu(MF_STRING | MF_ENABLED, IDM_COPY, _T("コピー    \t\t\t\tCtrl+C"));
				pSysMenu->AppendMenu(MF_STRING | MF_ENABLED, IDM_PASTE, _T("貼り付け  \t\t\t\tCtrl+V"));
				pSysMenu->AppendMenu(MF_STRING | MF_ENABLED, IDM_DELETE, _T("削除      \t\t\t\tDel"));
			}
			else
			{
				pSysMenu->AppendMenu(MF_STRING | MF_ENABLED, IDM_COPY, _T("Copy       \t\t\t\tCtrl+C"));
				pSysMenu->AppendMenu(MF_STRING | MF_ENABLED, IDM_PASTE, _T("Paste      \t\t\t\tCtrl+V"));
				pSysMenu->AppendMenu(MF_STRING | MF_ENABLED, IDM_DELETE, _T("Delete     \t\t\t\tDel"));
			}

			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_RESET, _T("Reset"));
			pSysMenu->AppendMenu(MF_STRING, IDM_ROM, _T("ROM"));
			pSysMenu->AppendMenu(MF_STRING, IDM_DISK, _T("Disk"));
			// pSysMenu->AppendMenu(MF_STRING, IDM_DISK0, _T("Disk0"));
			// pSysMenu->AppendMenu(MF_STRING, IDM_DISK1, _T("Disk1"));
			// pSysMenu->AppendMenu(MF_STRING, IDM_DISK2, _T("Disk2"));
			if (m_enablePort)  pSysMenu->AppendMenu(MF_STRING, IDM_PORT, _T("Port"));
			if (m_enableLPPort)  pSysMenu->AppendMenu(MF_STRING, IDM_LPPORT, _T("Printer"));
			if (m_enableTrace)  pSysMenu->AppendMenu(MF_STRING, IDM_TRACE, _T("Trace"));
			pSysMenu->AppendMenu(MF_SEPARATOR);

			if (tester == _T("zh-TW") || tester == _T("zh-HK"))
			{
				pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, _T("關於 SWTPC6800 Emulator"));

			}
			else if (tester == _T("ja-JP"))
			{
				pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, _T("SWTPC6800 Emulator について"));
			}
			else
			{
				pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
			}

		}
	}

	// 設定此對話方塊的圖示。當應用程式的主視窗不是對話方塊時，
	// 框架會自動從事此作業
	SetIcon(m_hIcon, TRUE);			// 設定大圖示
	SetIcon(m_hIcon, FALSE);		// 設定小圖示

	// TODO: 在此加入額外的初始設定
    StartswtpcThread();    // swtpc6800実行スレッドを開始します。
	Sleep(100);    // スレッドの起動を待ちます。100 is adhoc value

	p_swtpc6800->SetPortSelection(m_portSelection);
	p_swtpc6800->SetLPPort(m_LPPort);
	p_swtpc6800->SetEco(m_eco);

	PrepareROM();

	PrepareDisks();

	PrepareTerms();

	SizingTerms();
	InsetTerms();

	m_hAccel = ::LoadAccelerators(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_ACCELERATOR1));
    // http://dodonpa.la.coocan.jp/shortcutkey_vc1.htm

	SetTimer(1, 1000, NULL);
	// 1000ミリ秒毎にタイマー割込み -> OnTimer()で処理
	// Edgeでcdialog ポーリングで検索したらCopilotが教えてくれた

	return TRUE;  // 傳回 TRUE，除非您對控制項設定焦點
}

void Cswtpc6800emulatorDlg::PrepareROM()
{
	if (m_hexFiles.IsEmpty())
	{
		m_hexFiles.Add(_T("-"));
		m_hexFile_Select = 0;
	}
	else if (m_hexFiles.ElementAt(0) == _T(""))
	{
		m_hexFiles.SetAt(0, _T("-"));
		m_hexFile_Select = 0;
	}
	p_swtpc6800->SetHexFile(m_hexFiles.ElementAt(m_hexFile_Select));

	// p_swtpc6800->SetRomSize(m_romSize);
}

void Cswtpc6800emulatorDlg::PrepareDisks()
{
	// p_swtpc6800->SetInitialSector(m_initialSector);  // FDOS:0 FLEX:1
	p_swtpc6800->SetDosType(m_dosType);  // FDOS:0 FLEX:1

	if (m_disk0Files.IsEmpty())
	{
		m_disk0Files.Add(_T("-"));
		m_disk0File_Select = 0;
	}
	else if (m_disk0Files.ElementAt(0) == _T(""))
	{
		m_disk0Files.SetAt(0, _T("-"));
		m_disk0File_Select = 0;
	}
	p_swtpc6800->SetDisk0File(m_disk0Files.ElementAt(m_disk0File_Select));

	if (m_disk1Files.IsEmpty())
	{
		m_disk1Files.Add(_T("-"));
		m_disk1File_Select = 0;
	}
	else if (m_disk1Files.ElementAt(0) == _T(""))
	{
		m_disk1Files.SetAt(0, _T("-"));
		m_disk1File_Select = 0;
	}
	p_swtpc6800->SetDisk1File(m_disk1Files.ElementAt(m_disk1File_Select));

	if (m_disk2Files.IsEmpty())
	{
		m_disk2Files.Add(_T("-"));
		m_disk2File_Select = 0;
	}
	else if (m_disk2Files.ElementAt(0) == _T(""))
	{
		m_disk2Files.SetAt(0, _T("-"));
		m_disk2File_Select = 0;
	}
	p_swtpc6800->SetDisk2File(m_disk2Files.ElementAt(m_disk2File_Select));
}

void Cswtpc6800emulatorDlg::PrepareTerms()
{
	// m_pout.isTerm = 0;

	m_tab.SetMinTabWidth(120);
	m_tab.SetPadding(CSize(7, 3));

	m_tab.InsertItem(0, _T("Console"));
	m_tab.InsertItem(1, _T("Printer"));

	m_tab.SetCurSel(0);
	m_term.ShowWindow(SW_SHOW);
	m_pout.ShowWindow(SW_HIDE);
	p_cur = &m_term;

	if (m_charSize < 80)  m_charSize = 80;
	if (200 < m_charSize)  m_charSize = 200;
	m_TermFont.CreatePointFont(m_charSize, _T("Consolas"));
	// m_TermFont.CreatePointFont(100, _T("Courier"));
	m_term.SetFont(&m_TermFont);
	m_term.SetLimitText(0);  // https://blog.systemjp.net/entry/2015/08/05/113203
	m_pout.SetFont(&m_TermFont);
	m_pout.SetLimitText(0);

}

void Cswtpc6800emulatorDlg::InsetTerms()
{
	RECT rc;
	// Get the current control rectangle
	m_term.GetClientRect(&rc);
	rc.left += 12; // increase the left margin 
	rc.top += 12; // increase the top margin
	rc.right -= 12; // decrease the right margin
	rc.bottom -= 12; // decrease the bottom margin (rectangle)
	// Set the rectangle
	m_term.SendMessage(EM_SETRECT, 0, (LPARAM)&rc);

	m_pout.GetClientRect(&rc);
	rc.left += 12; // increase the left margin 
	rc.top += 12; // increase the top margin
	rc.right -= 12; // decrease the right margin
	rc.bottom -= 12; // decrease the bottom margin (rectangle)
	// Set the rectangle
	m_pout.SendMessage(EM_SETRECT, 0, (LPARAM)&rc);
}

void Cswtpc6800emulatorDlg::SizingTerms()
{
	CRect crtab, crdlg;

	m_tab.GetWindowRect(crtab);         // タブのウインドウ矩形
	m_tab.AdjustRect(FALSE, crtab);     // タブのページいっぱいいっぱいの領域の矩形を導出
	ScreenToClient(crtab);              // これをダイアログのクライアント座標に変換して

	GetClientRect(crdlg);
	crdlg.top = crtab.top;

	m_term.MoveWindow(crdlg);           // エディットボックスを移動します
	m_term.ShowScrollBar(SB_VERT, TRUE);
	m_pout.MoveWindow(crdlg);
	m_pout.ShowScrollBar(SB_VERT, TRUE);
}

void Cswtpc6800emulatorDlg::OnSelchangeTab(NMHDR* pNMHDR, LRESULT* pResult)
{
	auto cur = m_tab.GetCurSel();
	switch (cur)
	{
	case 0:
		m_term.ShowWindow(SW_SHOW);
		m_term.SetFocus();
		p_cur = &m_term;
		m_pout.ShowWindow(SW_HIDE);
		m_term.SetSel(m_term.GetWindowTextLength(), m_term.GetWindowTextLength());
		break;
	case 1:
		m_pout.ShowWindow(SW_SHOW);
		m_pout.SetFocus();
		p_cur = &m_pout;
		m_term.ShowWindow(SW_HIDE);
		// m_pout.SetSel(m_pout.GetWindowTextLength(), m_pout.GetWindowTextLength());
		Invalidate(TRUE);
		UpdateWindow();
		break;
	}
}

void Cswtpc6800emulatorDlg::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 1)
	{
		// m_term.ProcessTransmitData();    // see also Cterm.cpp line 146
		// m_pout.ProcessTransmitData();    // see also Cterm.cpp line 146
		ProcessTrace();
	}
	CDialogEx::OnTimer(nIDEvent);
}

void Cswtpc6800emulatorDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_PORT)
	{
		OnBnClickedPort();
	}
	else if ((nID & 0xFFF0) == IDM_LPPORT)
	{
		OnBnClickedLPPort();
	}
	else if ((nID & 0xFFF0) == IDM_RESET)
	{
		OnBnClickedReset();
	}
	else if ((nID & 0xFFF0) == IDM_ROM)
	{
		OnBnClickedRomselect();
	}
	else if ((nID & 0xFFF0) == IDM_DISK)
	{
		OnBnClickedDiskSelect();
	}
	else if ((nID & 0xFFF0) == IDM_TRACE)
	{
		OnBnClickedTrace();
	}
	else if ((nID & 0xFFF0) == IDM_COPY)
	{
		OnBnClickedCopy();
	}
	else if ((nID & 0xFFF0) == IDM_PASTE)
	{
		OnBnClickedPaste();
	}
	else if ((nID & 0xFFF0) == IDM_DELETE)
	{
		OnBnClickedDelete();
	}
	else if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		OnBnClickedAboutBox();

		/*
		CFileFind find;
		if (find.FindFile(m_readme))
		{
			ShellExecute(
				m_hWnd,
				_T("open"),
				m_readme,
				NULL,
				NULL,
				SW_SHOW);
		}
		else
		{
			// CAboutDlg dlgAbout;
			// dlgAbout.DoModal();

			NotifyDialog dlg;
			dlg.m_WindowTitle = _T("About SWTPC6800 Emulator");
			dlg.m_Message = _T("SWTPC6800 Emulator   -   Nov. 2025");
			dlg.DoModal();
		}
		*/
	}

	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

void Cswtpc6800emulatorDlg::OnSize(UINT nType, int cx, int cy)
{
	// OnSizeは、OnInitDialog前に一度呼ばれる。
		// その時点では、リストビューのウィンドウハンドルはNULLである。
	if (IsWindow(m_term.GetSafeHwnd()) && IsWindow(m_pout.GetSafeHwnd()))
	{
		SizingTerms();
		InsetTerms();
	}
}



// 如果將最小化按鈕加入您的對話方塊，您需要下列的程式碼，
// 以便繪製圖示。對於使用文件/檢視模式的 MFC 應用程式，
// 框架會自動完成此作業。

void Cswtpc6800emulatorDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 繪製的裝置內容

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 將圖示置中於用戶端矩形
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 描繪圖示
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		// p_swtpc6800->IsRed = TRUE;   // to avoid thread contention
		CDialogEx::OnPaint();
		// p_swtpc6800->IsRed = FALSE;  // to avoid thread contention
		Sleep(1);
	}
}

// 當使用者拖曳最小化視窗時，
// 系統呼叫這個功能取得游標顯示。
HCURSOR Cswtpc6800emulatorDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


LRESULT Cswtpc6800emulatorDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	// クローズメッセージの場合
	if (message == WM_CLOSE)
	{
		p_swtpc6800->Continue = FALSE;
		Sleep(20);  // wait for swtpc6800 THread ends
		WriteSettings();
	}

	return CDialogEx::WindowProc(message, wParam, lParam);
}


// swtpc6800実行スレッドを開始します。
BOOL Cswtpc6800emulatorDlg::StartswtpcThread()
{
    // スレッドを生成します。
    m_pswtpcThread = AfxBeginThread(CallExecuteSwtpc, (LPVOID)this, THREAD_PRIORITY_NORMAL, 0, CREATE_SUSPENDED, NULL);

    // スレッドが生成できない場合
    if (!m_pswtpcThread)
    {
        // エラーで終了します。
        return FALSE;
    }

    // スレッドを開始します。
    m_pswtpcThread->m_pMainWnd = this;
    m_pswtpcThread->m_bAutoDelete = TRUE;
    m_pswtpcThread->ResumeThread();
    return TRUE;
}


UINT Cswtpc6800emulatorDlg::CallExecuteSwtpc(LPVOID pParam)
{
	Cswtpc6800emulatorDlg* pSwtpc6800emulatorDlg = dynamic_cast<Cswtpc6800emulatorDlg*>(reinterpret_cast<CWnd*>(pParam));
	if (pSwtpc6800emulatorDlg)
	{
		pSwtpc6800emulatorDlg->ExecuteSwtpc();
	}
	return 0;
}


// swtpc6800スレッド本体
UINT Cswtpc6800emulatorDlg::ExecuteSwtpc()
{
	p_swtpc6800 = new CSWTPC6800();
	m_term.p_swtpc6800 = p_swtpc6800;
	p_swtpc6800->p_term = &m_term;
	m_pout.p_swtpc6800 = p_swtpc6800;
	p_swtpc6800->p_pout = &m_pout;
	p_swtpc6800->enablePort = m_enablePort;
	p_swtpc6800->useMPS = m_useMPS;
	p_swtpc6800->enableLPPort = m_enableLPPort;
	p_swtpc6800->TraceFile = m_traceFile;
    p_swtpc6800->Execute();
	delete p_swtpc6800;
    return 0;
}

void Cswtpc6800emulatorDlg::OnBnClickedPort()
{
	CListDialog dlg;
	dlg.SetTarget(TARGETPORT);
	dlg.m_selection = m_portSelection;
	dlg.DoModal();
	if (dlg.m_set)
	{
		m_portSelection = dlg.m_selection;
		p_swtpc6800->SetPortSelection(m_portSelection);
		WriteSettings();
	}

	m_term.SetSel(m_term.GetWindowTextLength(), m_term.GetWindowTextLength());
	m_pout.SetSel(m_pout.GetWindowTextLength(), m_pout.GetWindowTextLength());
}

void Cswtpc6800emulatorDlg::OnBnClickedLPPort()
{
	ConfirmDialog dlg;
	dlg.m_WindowTitle = _T("Printer");
	dlg.m_Message = _T("Restart the print job to send all data?");

	if (dlg.DoModal() == IDOK)
	{
		p_swtpc6800->p_pio->TransmitToLPT((BYTE)0x0C);
		Sleep(10);  // 10 adhoc value, wait for print que operation
		p_swtpc6800->p_pio->FinalizeLPT();
		Sleep(100);  // 100 adhoc value, wait for print que operation
		p_swtpc6800->p_pio->InitializeLPT();
		WriteSettings();
	}
}

void Cswtpc6800emulatorDlg::OnBnClickedReset()
{
	ConfirmDialog dlg;
	dlg.m_WindowTitle = _T("Reset");
	dlg.m_Message = _T("Reset SWTPC6800 ?");
	if (dlg.DoModal() == IDOK)
	{
		p_swtpc6800->Reset();
		WriteSettings();
	}
}

void Cswtpc6800emulatorDlg::OnBnClickedTrace()
{
	CTraceDialog dlg;

	if (dlg.DoModal() == IDOK)
	{
		m_TraceStats = TRACE_WAIT;
		m_TraceStartAfter = _ttoi(dlg.m_TraceStartAfter);
		if (100 < m_TraceStartAfter)  m_TraceStartAfter = 100;
		if (m_TraceStartAfter <  0)  m_TraceStartAfter = 0;
		m_TraceDuration = _ttoi(dlg.m_TraceDuration);
		if (100 < m_TraceDuration)  m_TraceDuration = 100;
		if (m_TraceDuration < 0)  m_TraceDuration = 0;
		m_TraceTimeCount = 0;
		// p_swtpc6800->TraceOn();
	}

	m_term.SetSel(m_term.GetWindowTextLength(), m_term.GetWindowTextLength());
	m_pout.SetSel(m_pout.GetWindowTextLength(), m_pout.GetWindowTextLength());
}

void Cswtpc6800emulatorDlg::ProcessTrace()
{
	m_TraceTimeCount++;
	if (m_TraceStats == TRACE_WAIT && m_TraceStartAfter <= m_TraceTimeCount)
	{
		MessageBeep(MB_OK);
		m_TraceStats = TRACE_RUN;
		p_swtpc6800->TraceOn();
	}
	if (m_TraceStats == TRACE_RUN && m_TraceDuration <= m_TraceTimeCount - m_TraceStartAfter)
	{
		MessageBeep(MB_OK);
		m_TraceStats = TRACE_STOP;
		p_swtpc6800->TraceOff();
	}
}

/*
// ID's for addtional control of CFileDialog
#define ID_CONTROL_TEXT1 1
#define ID_SELECT1       2
#define ID_MPC1          3
#define ID_MPS1          4
#define ID_CONTROL_TEXT2 5
#define ID_SELECT2       6
#define ID_FLEX1         7
#define ID_FDOS1         8
*/

void Cswtpc6800emulatorDlg::OnBnClickedRomselect()
{
	CROMDialog dlg;

	dlg.setUseMPS(m_useMPS);  // 0:MPC, 1:MPS
	dlg.setROMFiles(&m_hexFiles);
	dlg.setROMFileSelect(m_hexFile_Select);

	if (dlg.DoModal() == IDOK)
	{
		m_useMPS = dlg.getUseMPS();
		p_swtpc6800->useMPS = m_useMPS;

		m_hexFile_Select = dlg.getROMFileSelect();
		p_swtpc6800->SetHexFile(m_hexFiles.ElementAt(m_hexFile_Select));

		WriteSettings();
	}
}

void Cswtpc6800emulatorDlg::OnBnClickedDiskSelect()
{
	CDiskDialog dlg;

	dlg.setDOSType(m_dosType);  // 0:FDOS, 1:FLEX
	dlg.setDisk0Files(&m_disk0Files);
	dlg.setDisk1Files(&m_disk1Files);
	dlg.setDisk2Files(&m_disk2Files);
	dlg.setDisk0FileSelect(m_disk0File_Select);
	dlg.setDisk1FileSelect(m_disk1File_Select);
	dlg.setDisk2FileSelect(m_disk2File_Select);

	if (dlg.DoModal() == IDOK)
	{
		m_dosType = dlg.getDOSType();
		p_swtpc6800->SetDosType(m_dosType);

		p_swtpc6800->SetDisk0File(_T("-"));
		p_swtpc6800->SetDisk1File(_T("-"));
		p_swtpc6800->SetDisk2File(_T("-"));

		Sleep(100);  // Wait for SWTPC6800 Thread, 100 is adhoc

		m_disk0File_Select = dlg.getDisk0FileSelect();
		p_swtpc6800->SetDisk0File(m_disk0Files.ElementAt(m_disk0File_Select));

		m_disk1File_Select = dlg.getDisk1FileSelect();
		p_swtpc6800->SetDisk1File(m_disk1Files.ElementAt(m_disk1File_Select));

		m_disk2File_Select = dlg.getDisk2FileSelect();
		p_swtpc6800->SetDisk2File(m_disk2Files.ElementAt(m_disk2File_Select));

		WriteSettings();
	}
}

void Cswtpc6800emulatorDlg::OnBnClickedAboutBox()
{
	int itr = 0;
	CFileFind find;
	itr = (REC_HOWMANY < m_readmes.GetSize()) ? REC_HOWMANY : m_readmes.GetSize();
	for (int i = 0; i < itr; i++)
	{
		if (find.FindFile(m_readmes[i]))
		{
			ShellExecute(
				m_hWnd,
				_T("open"),
				m_readmes[i],
				NULL,
				NULL,
				SW_SHOW);
		}
	}
	if (itr == 0)
	{
		NotifyDialog dlg;
		dlg.m_WindowTitle = _T("About SWTPC6800 Emulator");
		dlg.m_Message = _T("SWTPC6800 Emulator   -   Nov. 2025");
		dlg.DoModal();
	}
}

void Cswtpc6800emulatorDlg::ReadSettings()
{
	CStdioFile infile;
	BOOL result;
	CString oneline;

	m_enablePort = 0;
	m_portSelection = 0;
	m_enableTrace = 0;
	m_traceFile = _T("");

	result = infile.Open(_T("settings.txt"), CFile::modeRead);
	if (!result)
	{
		return;
	}

	while (infile.ReadString(oneline))
	{
		CString item = _T("");
		CString strValue = _T("");
		CString comment = _T("");
		int intValue = 0;

		GetItemValueComment
		(
			oneline,
			&item,
			&strValue,
			&intValue,
			&comment
		);

		if (item == CString("EnablePort"))
		{
			m_enablePort = intValue;
			m_enablePort_comment = comment;
		}
		if (item == CString("Port"))
		{
			m_portSelection = intValue -1;
			// 選択肢としては 0 だけどポートとしては COM"1" なので
			m_portSelection_comment = comment;			
		}
		if (item == CString("UseMPS"))
		{
			m_useMPS = intValue;
			m_useMPS_comment = comment;
		}
		if (item == CString("EnableLPPort"))
		{
			m_enableLPPort = intValue;
			// 
			m_enableLPPort_comment = comment;
		}
		if (item == CString("LPPort"))
		{
			m_LPPort = strValue;
			m_LPPort_comment = comment;
		}
		if (item == CString("ROMFiles"))
		{
			m_hexFiles.Add(strValue);
			m_hexFile_comments.Add(comment);
		}
		if (item == CString("ROMSelect"))
		{
			m_hexFile_Select = intValue;
			m_hexFile_Select_comment = comment;
		}

		if (item == CString("EnableTrace"))
		{
			m_enableTrace = intValue;
			m_enableTrace_comment = comment;
		}
		if (item == CString("TraceFile"))
		{
			m_traceFile = strValue;
			m_traceFile_comment = comment;
		}

		// Disk
		// FDOS:0 FLEX:1
		if (item == CString("DOSType"))
		{
			m_dosType = intValue;
			m_dosType_comment = comment;
		}
		
		// Disk0
		if (item == CString("Disk0Files"))
		{
			if (strValue != _T("") && strValue != _T("\t"))
			{
			    m_disk0Files.Add(strValue);
			    m_disk0File_comments.Add(comment);
			}
		}
		if (item == CString("Disk0Select"))
		{
			m_disk0File_Select = intValue;
			m_disk0File_Select_comment = comment;
		}

		// Disk1
		if (item == CString("Disk1Files"))
		{
			if (strValue != _T("") && strValue != _T("\t"))
			{
				m_disk1Files.Add(strValue);
				m_disk1File_comments.Add(comment);
			}
		}
		if (item == CString("Disk1Select"))
		{
			m_disk1File_Select = intValue;
			m_disk1File_Select_comment = comment;
		}


		// Disk2
		if (item == CString("Disk2Files"))
		{
			if (strValue != _T("") && strValue != _T("\t"))
			{
				m_disk2Files.Add(strValue);
				m_disk2File_comments.Add(comment);
			}
		}
		if (item == CString("Disk2Select"))
		{
			m_disk2File_Select = intValue;
			m_disk2File_Select_comment = comment;			
		}

		if (item == CString("CharSize"))
		{
			m_charSize = intValue;
			m_charSize_comment = comment;
		}
		if (item == CString("Eco"))
		{
			m_eco = intValue;
			m_eco_comment = comment;
		}

		// readme
		if (item == CString("ReadMe"))
		{
			m_readmes.Add(strValue);
			m_readme_comments.Add(comment);
		}
	}

	infile.Close();
}

void Cswtpc6800emulatorDlg::GetItemValueComment
(
	CString oneLineP, 
	CString* itemP, 
	CString* strValueP, 
	int* intValueP,
	CString* commentP
)
{
	int curPos = 0;
	*itemP = oneLineP.Tokenize(_T(" \t"), curPos);  // Delimiter is space & tab
	if (curPos < 0)
	{
		*itemP = _T("");
		*strValueP = _T("");
		*intValueP = 0;
		*commentP = _T("");
		return;
	}
	*strValueP = oneLineP.Tokenize(_T(" \t"), curPos);  // Delimiter is tab & space
	(*strValueP).Replace(_T("|"), _T(" "));  //  to avoid space problem in settings.txt
	*intValueP = _ttoi(*strValueP);
	*commentP = oneLineP.Mid(curPos);
}


void Cswtpc6800emulatorDlg::WriteSettings()
{
	CStdioFile outfile;
	int result;
	CString oneline;
	int itr = 0;

	result = outfile.Open(_T("settings.txt"), CFile::modeCreate | CFile::modeWrite | CFile::typeText);

	if (!result)
	{
		return;
	}

	// (Serial) Port
	outfile.WriteString(AssembleItemIntValueComment(_T("EnablePort"), m_enablePort, m_enablePort_comment));
	outfile.WriteString(AssembleItemIntValueComment(_T("Port"), m_portSelection +1, m_portSelection_comment));
	// m_portSelection +1: 選択肢としては 0 だけどポートとしては COM"1" なので

	// Printer Port
	outfile.WriteString(AssembleItemIntValueComment(_T("UseMPS"), m_useMPS, m_useMPS_comment));
	outfile.WriteString(AssembleItemIntValueComment(_T("EnableLPPort"), m_enableLPPort, m_enableLPPort_comment));
	outfile.WriteString(AssembleItemStrValueComment(_T("LPPort"), m_LPPort, m_LPPort_comment));

	// Trace
	outfile.WriteString(AssembleItemIntValueComment(_T("EnableTrace"), m_enableTrace, m_enableTrace_comment));
	outfile.WriteString(AssembleItemStrValueComment(_T("TraceFile"), m_traceFile, m_traceFile_comment));
	outfile.WriteString(_T("\n"));

	// ROM
	itr = (REC_HOWMANY < m_hexFiles.GetSize()) ? REC_HOWMANY : m_hexFiles.GetSize();
	for (int i = 0; i < itr; i++) {
		if (i < m_hexFile_comments.GetSize()) {
			outfile.WriteString(AssembleItemStrValueComment(_T("ROMFiles"), m_hexFiles[i], m_hexFile_comments[i]));
		}
		else
		{
			outfile.WriteString(AssembleItemStrValueComment(_T("ROMFiles"), m_hexFiles[i], _T("")));
		}
	}
	outfile.WriteString(AssembleItemIntValueComment(_T("ROMSelect"), m_hexFile_Select, m_hexFile_Select_comment));
	outfile.WriteString(_T("\n"));
	// oneline.Format(_T("RomSize\t%1u\t"), m_romSize + _T("\t) + m_romSize_comment + _T("\n"));
    // outfile.WriteString(oneline);

	// DosType FDOS:0 FLEX:1
	outfile.WriteString(AssembleItemIntValueComment(_T("DOSType"), m_dosType, m_dosType_comment));
	outfile.WriteString(_T("\n"));

	// Disk0
	itr = (REC_HOWMANY < m_disk0Files.GetSize()) ? REC_HOWMANY : m_disk0Files.GetSize();
	for (int i = 0; i < itr; i++) {
		if (i < m_disk0File_comments.GetSize()) {
			outfile.WriteString(AssembleItemStrValueComment(_T("Disk0Files"), m_disk0Files[i], m_disk0File_comments[i]));
		}
		else
		{
			outfile.WriteString(AssembleItemStrValueComment(_T("Disk0Files"), m_disk0Files[i], _T("")));
		}
	}
	if (m_disk0File_Select < REC_HOWMANY)
	{
		outfile.WriteString(AssembleItemIntValueComment(_T("Disk0Select"), m_disk0File_Select, m_disk0File_Select_comment));
	}
	else
	{
		outfile.WriteString(AssembleItemIntValueComment(_T("Disk0Select"), 0, m_disk0File_Select_comment));
	}
	outfile.WriteString(_T("\n"));

	// Disk1
	itr = (REC_HOWMANY < m_disk1Files.GetSize()) ? REC_HOWMANY : m_disk1Files.GetSize();
	for (int i = 0; i < itr; i++) {
		if (i < m_disk1File_comments.GetSize()) {
			outfile.WriteString(AssembleItemStrValueComment(_T("Disk1Files"), m_disk1Files[i], m_disk1File_comments[i]));
		}
		else
		{
			outfile.WriteString(AssembleItemStrValueComment(_T("Disk1Files"), m_disk1Files[i], _T("")));
		}
	}
	if (m_disk1File_Select < REC_HOWMANY)
	{
		outfile.WriteString(AssembleItemIntValueComment(_T("Disk1Select"), m_disk1File_Select, m_disk1File_Select_comment));
	}
	else
	{
		outfile.WriteString(AssembleItemIntValueComment(_T("Disk1Select"), 0, m_disk1File_Select_comment));
	}
	outfile.WriteString(_T("\n"));

	// Disk2
	itr = (REC_HOWMANY < m_disk2Files.GetSize()) ? REC_HOWMANY : m_disk2Files.GetSize();
	for (int i = 0; i < itr; i++) {
		if (i < m_disk2File_comments.GetSize()) {
			outfile.WriteString(AssembleItemStrValueComment(_T("Disk2Files"), m_disk2Files[i], m_disk2File_comments[i]));
		}
		else
		{
			outfile.WriteString(AssembleItemStrValueComment(_T("Disk2Files"), m_disk2Files[i], _T("")));
		}
	}
	if (m_disk2File_Select < REC_HOWMANY)
	{
		outfile.WriteString(AssembleItemIntValueComment(_T("Disk2Select"), m_disk2File_Select, m_disk2File_Select_comment));
	}
	else
	{
		outfile.WriteString(AssembleItemIntValueComment(_T("Disk2Select"), 0, m_disk2File_Select_comment));
	}
	outfile.WriteString(_T("\n"));

	// Others
	outfile.WriteString(AssembleItemIntValueComment(_T("CharSize"), m_charSize, m_charSize_comment));
	outfile.WriteString(AssembleItemIntValueComment(_T("Eco"), m_eco, m_eco_comment));

	// readme
	itr = (REC_HOWMANY < m_readmes.GetSize()) ? REC_HOWMANY : m_readmes.GetSize();
	for (int i = 0; i < itr; i++) {
		if (i < m_readme_comments.GetSize()) {
			outfile.WriteString(AssembleItemStrValueComment(_T("ReadMe"), m_readmes[i], m_readme_comments[i]));
		}
		else
		{
			outfile.WriteString(AssembleItemStrValueComment(_T("ReadMe"), m_disk0Files[i], _T("")));
		}
	}
	outfile.Close();
}

CString Cswtpc6800emulatorDlg::AssembleItemIntValueComment(CString itemP, int intValueP, CString commentP)
{
	CString AIIVC = CString("");
	CString temp = CString("");
	AIIVC.Append(itemP);
	AIIVC.Append(_T("\t"));
	temp.Format(_T("% 1u"), intValueP);
	AIIVC.Append(temp);
	AIIVC.Append(_T("\t"));
	AIIVC.Append(commentP);
	AIIVC.Append(_T("\n"));
	return AIIVC;
}

CString Cswtpc6800emulatorDlg::AssembleItemStrValueComment(CString itemP, CString strValueP, CString commentP)
{
	CString AIIVC = CString("");
	AIIVC.Append(itemP);
	AIIVC.Append(_T("\t"));
	strValueP.Replace(_T(" "), _T("|"));  // to avoid space problem in settings.txt
	AIIVC.Append(strValueP);
	AIIVC.Append(_T("\t"));
	AIIVC.Append(commentP);
	AIIVC.Append(_T("\n"));
	return AIIVC;
}


void Cswtpc6800emulatorDlg::OnBnClickedOK()
{

}

void Cswtpc6800emulatorDlg::OnBnClickedCancel()
{
	// TODO: 在此加入控制項告知處理常式程式碼
	p_swtpc6800->Continue = FALSE;
	Sleep(100);  // wait for swtpc6800 thread ends
	CDialogEx::OnCancel();
}

void Cswtpc6800emulatorDlg::OnBnCtrlC()
{

	auto cur = m_tab.GetCurSel();
	switch (cur)
	{
	case 0:
		int nStartChar;
		int nEndChar;
		m_term.GetSel(nStartChar, nEndChar);
		if (nStartChar == nEndChar)
		{
			p_swtpc6800->p_sio->FromConsole(CString((char)0x03));
		}
		else
		{
			m_term.Copy();
		}
		break;
	case 1:
		m_pout.Copy();
		break;
	}
}

void Cswtpc6800emulatorDlg::OnBnClickedCopy()
{
	int nStartChar;
	int nEndChar;

	p_cur->GetSel(nStartChar, nEndChar);
	if (nStartChar != nEndChar)
	{
		p_cur->Copy();
    }
}

void Cswtpc6800emulatorDlg::OnBnClickedPaste()
{
	p_cur->Paste();
}

BOOL Cswtpc6800emulatorDlg::PreTranslateMessage(MSG* pMsg)
{
	if (m_hAccel)
		if (::TranslateAccelerator(m_hWnd, m_hAccel, pMsg))
			return TRUE;

	return CDialog::PreTranslateMessage(pMsg);
}

void Cswtpc6800emulatorDlg::OnBnClickedDelKey()
{
	auto cur = m_tab.GetCurSel();
	switch (cur)
	{
	case 0:
		int nStartChar;
		int nEndChar;
		m_term.GetSel(nStartChar, nEndChar);
		if (nStartChar == nEndChar)
		{
			p_swtpc6800->p_sio->FromConsole(CString((char)0x7F));
		}
		else
		{
			m_term.ReplaceSel(CString(""));
		}
		break;
	case 1:
		m_pout.ReplaceSel(CString(""));
		break;
	}
}

void Cswtpc6800emulatorDlg::OnBnClickedDelete()
{
	int nStartChar;
	int nEndChar;

	p_cur->GetSel(nStartChar, nEndChar);
	if (nStartChar != nEndChar)
	{
		p_cur->ReplaceSel(CString(""));
	}
}

void Cswtpc6800emulatorDlg::OnBnClickedEscape()
{
	p_cur->Escape();
}
