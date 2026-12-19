
// swtpc6800_emulatorDlg.h: 標頭檔
//

#pragma once
#include "swtpc6800.h"

// Cswtpc6800emulatorDlg 對話方塊
class Cswtpc6800emulatorDlg : public CDialogEx
{
// 建構
public:
	Cswtpc6800emulatorDlg(CWnd* pParent = nullptr);	// 標準建構函式

// 對話方塊資料
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_swtpc6800_EMULATOR_DIALOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支援


// 程式碼實作
protected:
	HICON m_hIcon;

	// 產生的訊息對應函式
	virtual BOOL OnInitDialog();
	void PrepareROM();
	void PrepareDisks();
	void PrepareTerms();
	void InsetTerms();
	void SizingTerms();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg HCURSOR OnQueryDragIcon();
	LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

// 値変数
private:
	// CString m_sendData;
	// CString m_recvData;

// 内部関数
private:
	BOOL StartswtpcThread();
	static UINT CallExecuteSwtpc(LPVOID pParam);
	UINT ExecuteSwtpc();

// 内部変数

private:
	HANDLE m_hSerial;
	CWinThread* m_pswtpcThread;
	BOOL m_bIsRecvThreadTerminated;
    CSWTPC6800* p_swtpc6800;
	int didIt = 0;
	CFont m_TermFont;

public:
	afx_msg void OnBnClickedPort();
	afx_msg void OnBnClickedLPPort();
	afx_msg void OnBnClickedReset();
	afx_msg void OnBnClickedRomselect();
	afx_msg void OnBnClickedDiskSelect();
	afx_msg void OnBnClickedAboutBox();
	afx_msg void OnBnCtrlC();
	afx_msg void OnBnClickedCopy();
	afx_msg void OnBnClickedPaste();
	afx_msg void OnBnClickedDelKey();
	afx_msg void OnBnClickedDelete();
	afx_msg void OnBnClickedEscape();
	afx_msg void OnSelchangeTab(NMHDR* pNMHDR, LRESULT* pResult);

	afx_msg void OnBnClickedTrace();
	void ProcessTrace();

#define TRACE_STOP  0
#define TRACE_WAIT  1
#define TRACE_RUN   2
	int m_TraceStats = TRACE_STOP;

	int m_TraceTimeCount = 0;
	int m_TraceStartAfter = 0;
	int m_TraceDuration = 0;

	int m_enablePort;
	CString m_enablePort_comment;
	int m_portSelection;
	CString m_portSelection_comment;
	int m_enableLPPort;
	CString m_enableLPPort_comment;
	CString m_LPPort;
	CString m_LPPort_comment;

    CStringArray m_hexFiles;
	CStringArray m_hexFile_comments;
	int m_hexFile_Select;
	CString m_hexFile_Select_comment;

	CStringArray m_disk0Files;
	CStringArray m_disk0File_comments;
	CStringArray m_disk1Files;
	CStringArray m_disk1File_comments;
	CStringArray m_disk2Files;
	CStringArray m_disk2File_comments;
	int m_disk0File_Select;
	CString m_disk0File_Select_comment;
	int m_disk1File_Select;
	CString m_disk1File_Select_comment;
	int m_disk2File_Select;
	CString m_disk2File_Select_comment;

	int m_enableTrace = 0;
	CString m_enableTrace_comment;
	CString m_traceFile;
	CString m_traceFile_comment;
	int m_trace;
	int m_dosType = 0;
	CString m_dosType_comment;
	int m_romSize = 0x2000;
	int m_useMPS = 0;
	CString m_useMPS_comment;
	int m_eco = 0;
	CString m_eco_comment;

	CStringArray m_readmes;
	CStringArray m_readme_comments;
	int m_charSize = 105;
	CString m_charSize_comment;

	void ReadSettings();
	void GetItemValueComment
	     (
			 CString oneLine, 
			 CString* item, 
			 CString* strValue, 
			 int* intValue, 
			 CString* comment
		 );
	void WriteSettings();
	CString AssembleItemIntValueComment
	        (
		        CString itemP,
				int intValueP,
				CString commentP
			);
	CString AssembleItemStrValueComment
	        (
				CString itemP,
				CString strValueP,
				CString commentP
			);

	afx_msg void OnBnClickedOK();
	afx_msg void OnBnClickedCancel();
	CStatic m_tracelabel;
	CTabCtrl m_tab;
	CTerm m_term;
	CTerm m_pout;
	CTerm* p_cur;

protected:
	HACCEL m_hAccel;

public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	
};
