// Parallel I/O

#pragma once;
#include "pch.h"
#include "swtpc6800.h"


// プリンタ用ポートをオープンする。
BOOL CPIO::InitializeLPT()
{
    // ポートをオープンする。


    if (p_swtpc6800->enableLPPort == 0)
    {
        return FALSE;
    }

    // ポート名に"COM"が含まれていたらシリアルポートを初期化
    if (LPPort.Find(_T("COM"), 0) != -1)
    {
        return InitializeLPTAsSerial();
    }

    // 以下、パラレルポートとして初期化
    m_hSerial = CreateFile(
        LPPort,
        GENERIC_READ | GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        0);

    // ポートがオープンできない場合 ファイルかも
    if (m_hSerial == INVALID_HANDLE_VALUE)
    {
        m_hSerial = CreateFile(
            LPPort,
            GENERIC_READ | GENERIC_WRITE,
            0,
            NULL,
            CREATE_NEW,
            FILE_ATTRIBUTE_NORMAL,
            0);
    }

    if (m_hSerial == INVALID_HANDLE_VALUE)
    {
        return FALSE;
    }

    return TRUE;
}


BOOL CPIO::InitializeLPTAsSerial()
{
    // シリアルポートをオープンする。
    m_hSerial = CreateFile(
        LPPort,
        GENERIC_READ | GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        0);

    // シリアルポートがオープンできない場合
    if (m_hSerial == INVALID_HANDLE_VALUE)
    {
        return FALSE;
    }

    // シリアルポートの通信条件を取得します。
    DCB dcb;
    ZeroMemory(&dcb, sizeof(dcb));
    if (!GetCommState(m_hSerial, &dcb))
    {
        // シリアルポートの通信条件が取得できない場合、終了します。
        CloseHandle(m_hSerial);
        m_hSerial = NULL;
        return FALSE;
    }

    // シリアル通信の入出力バッファをクリアします。
    PurgeComm(m_hSerial, PURGE_TXABORT | PURGE_RXABORT | PURGE_TXCLEAR | PURGE_RXCLEAR);

    // シリアルポートの通信条件を設定します。
    dcb.fBinary = TRUE;
    dcb.BaudRate = 9600;
    dcb.fParity = FALSE;
    dcb.Parity = NOPARITY;
    dcb.ByteSize = 8;
    dcb.StopBits = ONESTOPBIT;
    dcb.fOutxCtsFlow = FALSE; // TRUE;
    dcb.fOutxDsrFlow = FALSE;
    dcb.fDsrSensitivity = FALSE;
    dcb.fTXContinueOnXoff = FALSE;
    dcb.fOutX = FALSE;
    dcb.fInX = FALSE;
    dcb.fDtrControl = DTR_CONTROL_DISABLE; // DTR_CONTROL_ENABLE;
    dcb.fRtsControl = RTS_CONTROL_DISABLE; // RTS_CONTROL_HANDSHAKE;
    dcb.fNull = TRUE;

    // シリアル通信の設定を行います。
    if (!SetCommState(m_hSerial, &dcb))
    {
        // シリアル通信の設定でエラーの場合、終了します。
        CloseHandle(m_hSerial);
        m_hSerial = NULL;
        return FALSE;
    }

    // シリアル通信のタイムアウトパラメータを取得します。
    COMMTIMEOUTS timeouts;
    ZeroMemory(&timeouts, sizeof(timeouts));
    if (!GetCommTimeouts(m_hSerial, &timeouts))
    {
        // シリアル通信のタイムアウトパラメータの取得でエラーの場合、終了します。
        CloseHandle(m_hSerial);
        m_hSerial = NULL;
        return FALSE;
    }

    // シリアル通信のタイムアウトパラメータを再設定します。
    timeouts.ReadIntervalTimeout = MAXDWORD;
    timeouts.ReadTotalTimeoutMultiplier = 0;
    timeouts.ReadTotalTimeoutConstant = 0;
    timeouts.WriteTotalTimeoutMultiplier = 5;  // 5:adhoc value
    timeouts.WriteTotalTimeoutConstant = 5;    // 5:adhoc value
    if (!SetCommTimeouts(m_hSerial, &timeouts))
    {
        // シリアル通信のタイムアウトパラメータの再設定でエラーの場合、終了します。
        CloseHandle(m_hSerial);
        m_hSerial = NULL;
        return FALSE;
    }

    // シリアル通信の拡張機能を設定します。
    EscapeCommFunction(m_hSerial, SETRTS);

    // int writtenBytes = 0;
    // WriteFile(m_hSerial, "test1", 5, (LPDWORD)&writtenBytes, NULL);

    return TRUE;
}


// 通信の終了処理
BOOL CPIO::FinalizeLPT()
{
    // ハンドルをクローズします。
    if (m_hSerial) {
        CloseHandle(m_hSerial);
        m_hSerial = NULL;
    }

    return TRUE;
}

void CPIO::CheckLPPort()
{
    if (LPPortChanged)
    {
        // int writtenBytes = 0;
        // WriteFile(m_hSerial, "test3", 5, (LPDWORD)&writtenBytes, NULL);

        LPPortChanged = FALSE;
        RestartLPT();
    }
}

BOOL CPIO::RestartLPT()
{
    FinalizeLPT();  // comment out if try experimental
    InitializeLPT();  // comment out if try experimental
    return TRUE;
}

BOOL CPIO::PageBreakAndRestartLPT()
{
    TransmitToLPT((BYTE)0x0C);
    RestartLPT();
    return TRUE;
}

BOOL CPIO::Transmit(BYTE datum)
{

    if (p_swtpc6800->enableLPPort == 0 || p_swtpc6800->enableLPPort == 2)  TransmitToPout(datum);
    if (p_swtpc6800->enableLPPort == 1 || p_swtpc6800->enableLPPort == 2)  TransmitToLPT(datum);
    // else LPTBuffering(datum);  // experimental
    return TRUE;

}


BYTE lastDatumPout;

BOOL CPIO::TransmitToPout(BYTE datum)
{
    /*
    if (lastDatumPout == _T('\r') && datum != _T('\n'))
    {    // P LIST TEST.TXT と PRINT TEST.TXT で改行の表示が異なることへのad-hocな対応
        p_swtpc6800->p_pout->TransmitToConsole(_T('\n'));
    }
    lastDatumPout = datum;
    */  // FLEXのPRINT.COM の出力 as is を尊重することにしてコメントアウト

    p_swtpc6800->p_pout->TransmitToConsole(datum);
	return TRUE;
}

BYTE lastDatumLPT;

BOOL CPIO::TransmitToLPT(BYTE datum)
{
    int writtenBytes = 0;
    char* buf = new char[2];

    /*
    if (lastDatumLPT == _T('\r') && datum != _T('\n'))
    {    // P LIST TEST.TXT と PRINT TEST.TXT で改行の表示が異なることへのad-hocな対応
        buf[0] = _T('\n');
        buf[1] = '\0';
        if (!WriteFile(m_hSerial, buf, 1, (LPDWORD)&writtenBytes, NULL))
        {
            return FALSE;
        }
    }
    lastDatumLPT = datum;
    */  // FLEXのPRINT.COM の出力 as is を尊重することにしてコメントアウト

    buf[0] = (char)datum;
    buf[1] = '\0';
    if (!WriteFile(m_hSerial, buf, 1, (LPDWORD)&writtenBytes, NULL))
    {
        return FALSE;
    }
    if (!FlushFileBuffers(m_hSerial))
    {
        return FALSE;
    }
    return TRUE;
}

/**
 * @brief 受信
 */
BOOL CPIO::Recieve()
{
    //  100回に1回、送受信チェックする <- 早すぎるとコンソール側の処理が落ちる
    if (delayCount++ < 100)
    {
        return TRUE;
    }
    else
    {
        delayCount = 0;
    }


    // 受信データを1バイト読み出します。
    BYTE datum;
    DWORD dwRead = 0;
    BOOL bRet = ReadFile(m_hSerial, (LPVOID)&datum, 1, &dwRead, NULL);

    // 受信データの読み出しでエラーの場合
    if (!bRet)
    {
        // エラーをクリアして、終了します。
        ULONG portError = 0;
        COMSTAT cs;
        ZeroMemory(&cs, sizeof(cs));
        ClearCommError(m_hSerial, &portError, &cs);
        return FALSE;
    }

    // 受信データがある場合
    if (dwRead > 0)
    {
        p_swtpc6800->p_mpl->Recieve(datum);
        // Transmit(datum);  // エコーバック
        return TRUE;
    }
    return FALSE;
}
