#pragma once
#include <afxdlgs.h>
#include <mutex>
#include <deque>

#define WM_PROCESS_TRANSMIT (WM_USER + 101)

class CTerm :
    public CEdit
{
protected:
    DECLARE_MESSAGE_MAP();
    afx_msg void OnChar(
        UINT nChar,
        UINT nRepCnt,
        UINT nFlags);
    afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnCopy();
    afx_msg void OnPaste();
    afx_msg void OnDelete();
    afx_msg LRESULT OnProcessTransmit(WPARAM wParam, LPARAM lParam); // UI スレッドでの処理ハンドラ

public:
    afx_msg void Paste();
    afx_msg void Escape();
    CSWTPC6800* p_swtpc6800;
    BOOL isTerm = TRUE;

    BOOL TransmitToConsole(BYTE datum);  // MPU -> MPC/MPS -> Term(Display)
    BOOL ProcessTransmitData();
    BOOL RecieveFromConsole();  // Term(Key) -> MPC/MPS -> MPU
    void FromConsole(CString data);

    CString ConsoleData;
	int LineStartPos = 0;         // Position where last Line Start
	int PromptPos = 0;            // Position just after pompt
	BOOL DidPromptPos = FALSE;    // After CR, if PromptPosition is set or not
	int CurrentPos = 0;           // Cursor position

	char LastChar = 0;     // to handle CRLF
	int ConsoleCount = 0;  // timer for RecieveFromConsole

private:
    // インスタンスごとの送信キュー（グローバルから移動）
    std::mutex transmitMutex;
    std::deque<char> transmitQueue;
};