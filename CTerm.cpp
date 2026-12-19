#include "pch.h"
#include "swtpc6800.h"
#include <thread>   // 50μs待つ用
#include <chrono>   // 50μs待つ用
#include <mutex>
#include <deque>


BEGIN_MESSAGE_MAP(CTerm, CEdit)
	ON_COMMAND(ID_EDIT_COPY, OnCopy)
	ON_COMMAND(ID_EDIT_PASTE, OnPaste)
	ON_COMMAND(ID_EDIT_CUT, OnDelete)
	ON_WM_CHAR()
	ON_WM_RBUTTONUP()
END_MESSAGE_MAP()

// グローバル(?) 共有キューとミューテックス。既存のクラスメンバを置換する場合はヘッダの変更が必要。
static std::mutex g_transmitMutex;
static std::deque<char> g_transmitQueue;

void CTerm::OnChar(UINT nChar,
    UINT nRepCnt,
    UINT nFlags)
{
	if (isTerm)
	{
		p_swtpc6800->p_sio->FromConsole(CString((char)nChar));
	}
	/*
	else if (nChar == 0x0D)
	{
		ReplaceSel(CString("\r\n"));
	}
	*/
	else
	{
		CEdit::OnChar(nChar, nRepCnt, nFlags);
	}
}


void CTerm::OnRButtonUp(UINT nFlags, CPoint point)
{
	CMenu menu;
	menu.CreatePopupMenu();

	WCHAR localeName[LOCALE_NAME_MAX_LENGTH] = { 0 };
	int ret = GetUserDefaultLocaleName(localeName, LOCALE_NAME_MAX_LENGTH);
	CString tester(localeName);
	if (tester == _T("zh-TW") || tester == _T("zh-HK"))
	{
		menu.AppendMenu(MF_STRING | MF_ENABLED, ID_EDIT_COPY, _T("複製      \t\t\t\tCtrl+C"));
		menu.AppendMenu(MF_STRING | MF_ENABLED, ID_EDIT_PASTE, _T("貼上      \t\t\t\tCtrl+V"));
		menu.AppendMenu(MF_STRING | MF_ENABLED, ID_EDIT_CUT, _T("削除      \t\t\t\tDel"));
    }
	else if (tester == _T("ja-JP"))
	{
		menu.AppendMenu(MF_STRING | MF_ENABLED, ID_EDIT_COPY, _T("コピー    \t\t\t\tCtrl+C"));
		menu.AppendMenu(MF_STRING | MF_ENABLED, ID_EDIT_PASTE, _T("貼り付け  \t\t\t\tCtrl+V"));
		menu.AppendMenu(MF_STRING | MF_ENABLED, ID_EDIT_CUT, _T("削除      \t\t\t\tDel"));
	}
	else
	{
		menu.AppendMenu(MF_STRING | MF_ENABLED, ID_EDIT_COPY, _T("Copy       \t\t\t\tCtrl+V"));
		menu.AppendMenu(MF_STRING | MF_ENABLED, ID_EDIT_PASTE, _T("Paste      \t\t\t\tCtrl+V"));
		menu.AppendMenu(MF_STRING | MF_ENABLED, ID_EDIT_CUT, _T("Delete     \t\t\t\tDel"));
	}

	ClientToScreen(&point);
	menu.TrackPopupMenu(
		TPM_LEFTALIGN |	
		TPM_RIGHTBUTTON,	
		point.x, point.y,	
		this		    	
	);
	menu.DestroyMenu();

	//	CView::OnRButtonDown(nFlags, point);
}


void CTerm::OnCopy()
{
	Copy();
}


void CTerm::OnPaste()
{
	Paste();
}


void CTerm::Paste()
{
	// http://home.h07.itscom.net/buruturi/VCTIPS_005.html
	if (IsClipboardFormatAvailable(CF_TEXT))
	{
		::OpenClipboard(NULL);

		//
		HANDLE hData;
		hData = ::GetClipboardData(CF_TEXT);

		//
		char* pszData = (char*)GlobalLock(hData);
		CString strData(pszData);
		GlobalUnlock(hData);

		if (isTerm)
		{
			p_swtpc6800->p_sio->FromConsole(strData);
		}
		else
		{
			ReplaceSel(strData);
		}

		::CloseClipboard();

	}
}


void CTerm::OnDelete()
{
	int nStartChar;
	int nEndChar;

	GetSel(nStartChar, nEndChar);
	if (nStartChar != nEndChar)
	{
		ReplaceSel(CString(""));
	}
}


void CTerm::Escape()
{
	CString strData(_T("__Esc__"));  // esc

	p_swtpc6800->p_sio->FromConsole(strData);
}

BOOL CTerm::TransmitToConsole(BYTE datum)
{
	{
		std::lock_guard<std::mutex> lock(g_transmitMutex);
		g_transmitQueue.push_back((char)(datum & 0x7F));  // 7bit に制限
	}

	// 即時処理を試みる（既存コードの挙動を維持）
	ProcessTransmitData();
	return TRUE;
}


BOOL CTerm::ProcessTransmitData()  // MPU -> MPC/MPS -> Term(Display)
{
	int consoleTextLength;
	BYTE datum;
	wchar_t consoleText[2] = { 0 };
	
	// ローカルコピーに移す
	std::deque<char> local;
	{
		std::lock_guard<std::mutex> lock(g_transmitMutex);
		if (g_transmitQueue.empty()) return FALSE;
		local.swap(g_transmitQueue);
	}

	// ローカルデータを処理（UI 操作はここで行う）
	for (char c : local)
	{
		datum = (BYTE)c;

		if ((0x20 <= datum && datum <= 0x7E)  // alphanumeric
			|| (0x09 == datum))               // HT
		{
			consoleTextLength = GetWindowTextLength();
			SetSel(CurrentPos, ((CurrentPos+1 < consoleTextLength) ? CurrentPos+1 : consoleTextLength));
			consoleText[0] = (char)datum;
			ReplaceSel(consoleText);
			CurrentPos++;
		}

		if (0x07 == datum)  // Bell
		{
			MessageBeep(MB_ICONASTERISK);
		}

		if (0x0D == datum)                // CR
		{
			CurrentPos = LineStartPos;

			/*
			consoleTextLength = GetWindowTextLength();
			SetSel(consoleTextLength, consoleTextLength);
			consoleText[0] = 0x0D;
			ReplaceSel(consoleText);

			LineStartPos = GetWindowTextLength();
			PromptPos = LineStartPos;
			DidPromptPos = FALSE;
			CurrentPos = LineStartPos;
			*/
			
		}

		if (0x0A == datum)            // LF
		{
			
			consoleTextLength = GetWindowTextLength();
			SetSel(consoleTextLength, consoleTextLength);
			consoleText[0] = 0x0D;
			ReplaceSel(consoleText);
			
			consoleTextLength = GetWindowTextLength();
			SetSel(consoleTextLength, consoleTextLength);
			consoleText[0] = 0x0A;
			ReplaceSel(consoleText);

			LineStartPos = GetWindowTextLength();
			PromptPos = LineStartPos;
			DidPromptPos = FALSE;
			CurrentPos = LineStartPos;
		}

		
		if (0x08 == datum)  // BS
		{
			if (PromptPos < CurrentPos)
			{
				CurrentPos--;
				// SetSel(CurrentPos, CurrentPos + 1);
				SetSel(CurrentPos, GetWindowTextLength());
				Clear();
			}
		}
		
		
	}

	return TRUE;
}


void CTerm::FromConsole(CString data)
{
	ConsoleData.Append(data);
}


BOOL CTerm::RecieveFromConsole()  // Term(Key) -> MPC/MPS -> MPU
{
	if (ConsoleCount++ < 200)  return FALSE;  // 300:adhoc value, see sio.cpp line 240
	else  ConsoleCount = 0;

	if ((ConsoleData.Left(7) == _T("__Esc__"))) {
		ConsoleData.Delete(0, 7);

		if (!DidPromptPos)  // The position where key pressed just after CR is the prompt position
		{
			PromptPos = CurrentPos;
			DidPromptPos = TRUE;
		}

		if (p_swtpc6800->useMPS == 0)  p_swtpc6800->p_mpc->Recieve(0x1B);
		else                           p_swtpc6800->p_mps->Recieve(0x1B);

		return TRUE;
	}
		
	if ((ConsoleData.Left(1) == _T("\n"))) {
		ConsoleData.Delete(0, 1);
		return TRUE;
	}
	
	if (ConsoleData.GetLength() != 0)
	{
		char datum = ConsoleData.GetAt(0);
		ConsoleData.Delete(0, 1);

		if (!DidPromptPos)  // The position where key pressed just after CR is the prompt position
		{
			PromptPos = CurrentPos;
			DidPromptPos = TRUE;
		}

		if (p_swtpc6800->useMPS == 0)  p_swtpc6800->p_mpc->Recieve(datum);
		else                           p_swtpc6800->p_mps->Recieve(datum);

		return TRUE;
	}
	return FALSE;
}
