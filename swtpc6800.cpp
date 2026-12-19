// SWTPC6800 本体

#pragma once
#include "pch.h"
#include "swtpc6800.h"
#include <thread>   // 50μs待つ用
#include <chrono>   // 50μs待つ用
#include <mutex>


CSWTPC6800::CSWTPC6800()
{
    p_rom = new CROM();
    p_ram0 = new CRAM();
    p_ramA = new CRAM();
    p_sio = new CSIO();
    p_sio->p_swtpc6800 = this;
    p_mpc = new CMPC();
    p_mpc->p_swtpc6800 = this;
    p_mps = new CMPS();
    p_mps->p_swtpc6800 = this;
    p_pio = new CPIO();
    p_pio->p_swtpc6800 = this;
    p_mpl = new CMPL();
    p_mpl->p_swtpc6800 = this;
    p_mpt = new CMPT();
    p_mpt->p_swtpc6800 = this;
    p_mpu = new CMPU();
    p_mpu->p_swtpc6800 = this;
    p_disk = new CDiskUnit();
}


CSWTPC6800::~CSWTPC6800()
{
    delete p_rom;
    delete p_ram0;
    delete p_ramA;
    delete p_sio;
    delete p_mpc;
    delete p_mps;
    delete p_pio;
    delete p_mpl;
    delete p_mpt;
    delete p_mpu;
    delete p_disk;
}


void CSWTPC6800::Reset()
{
    std::this_thread::sleep_for(std::chrono::microseconds(1000));  // UIとの調整 - 1000μs待つ
    p_mpt->Reset();
    p_mpc->Reset();
    p_mps->Reset();
    p_mpu->Reset();
    std::this_thread::sleep_for(std::chrono::microseconds(1000));  // UIとの調整 - 1000μs待つ
}


void CSWTPC6800::Execute()
{
    int Counter = 0;

    Continue = TRUE;
    // while (!p_sio->PortSelectionChanged) {}  // COMポートが指定されるのを待つ
    // p_sio->Initialize();
    Reset();

    while(Continue)
    {
        // Sleep(1);
        if (eco == 1)
        {
            std::this_thread::sleep_for(std::chrono::microseconds(5));  // 5μs待つ
        }

        for (int i = 0; i < 20000; i++)
        {
            CheckPortSelection();
            CheckLPPort();
            CheckEco();

            CheckHexFile();
            CheckDisk0File();
            CheckDisk1File();
            CheckDisk2File();

            p_mpu->Proceed();
            p_mpt->Proceed();
            if (useMPS == 0)
            {
                p_mpc->Proceed();
            }
            if (useMPS == 1)
            {
                p_mps->Transmit();
            }
            p_sio->Recieve();

            p_mpl->Transmit();
            p_pio->Recieve();
        }
    }
    p_disk->drives[0].SaveDiskFile();
    p_disk->drives[1].SaveDiskFile();
    p_disk->drives[2].SaveDiskFile();
    p_sio->Finalize();
}


void CSWTPC6800::TraceOn()
{
    std::lock_guard<std::recursive_mutex> lock(traceMutex);

    // 既に不整合状態であれば安全に復元する
    if (outfile.m_hFile != CFile::hFileNull) {
        try {
            outfile.Close();
        }
        catch (...) {
            // Close が失敗しても内部状態をクリアして次へ進める
            outfile.m_hFile = CFile::hFileNull;
            outfile.m_pStream = nullptr;
        }
    }

    if (!outfile.Open(TraceFile, CFile::modeCreate | CFile::modeWrite)) {
        trace = 0;
        return;
    }
    trace = 1;
}

void CSWTPC6800::TraceOff()
{
    std::lock_guard<std::recursive_mutex> lock(traceMutex);
    trace = 0;
    if (outfile.m_hFile != CFile::hFileNull) {
        try {
            outfile.Close();
        }
        catch (...) {
            outfile.m_hFile = CFile::hFileNull;
            outfile.m_pStream = nullptr;
        }
    }
}

void CSWTPC6800::TraceWrite(CString message)
{
    std::lock_guard<std::recursive_mutex> lock(traceMutex);
    if (trace && outfile.m_hFile != CFile::hFileNull)
    {
        outfile.WriteString(message);
    }
}


BOOL CSWTPC6800::Read(WORD address, BYTE* p_datum)
{
    // if ((address & 0xE000) == 0x0000) {  // 8kB
    if ((address & 0x8000) == 0x0000) {  // 32kB
        p_ram0->Read(address, p_datum);
        return TRUE;
    }
    else if (((address & 0xE000) == 0xA000) || ((address & 0xE000) == 0xC000))
    {
        p_ramA->Read(address - 0xA000, p_datum);
        return TRUE;
    }
    else if ((address & 0xE000) == 0xE000)
    {
        p_rom->Read(address - 0xE000, p_datum);
        return TRUE;
    }
    else if ((address & 0xFFFC) == 0x8004)
    {
        if (useMPS == 0)  p_mpc->Read((address - 0x8004) & 0x0003, p_datum);
        else              p_mps->Read((address - 0x8004) & 0x0001, p_datum);
        return TRUE;
    }
    else if ((address & 0xFFFC) == 0x801C)
    {
        p_mpl->Read(address - 0x801C, p_datum);
        return TRUE;
    }
    else if ((address & 0xFFFC) == 0x8010)
    {
        p_mpt->Read(address - 0x8010, p_datum);
        return TRUE;
    }
    else if (((address & 0xFFFC) == 0x8014) || ((address & 0xFFFC) == 0x8018))
    {
        p_disk->Read(address - 0x8014, p_datum);
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}


void CSWTPC6800::FromConsole(CString data)
{
    p_sio->FromConsole(data);
}


void CSWTPC6800::SetPortSelection(int selection)
{
    p_sio->PortSelection = selection;
    p_sio->PortSelectionChanged = TRUE;
}


void CSWTPC6800::CheckPortSelection()
{
    p_sio->CheckPortSelection();
}

void CSWTPC6800::SetLPPort(CString portName)
{
    p_pio->LPPort = portName;
    p_pio->LPPortChanged = TRUE;
}

void CSWTPC6800::CheckLPPort()
{
    p_pio->CheckLPPort();
}

void CSWTPC6800::SetEco(int arg_eco)
{
    eco = arg_eco;
    EcoChanged = TRUE;
}

void CSWTPC6800::CheckEco()
{
    if (EcoChanged) {
        EcoChanged = FALSE;
    }
}

void CSWTPC6800::SetHexFile(CString fileName)
{
    HexFile = fileName;
    HexFileChanged = TRUE;
}


void CSWTPC6800::CheckHexFile()
{
    CStdioFile infile;
    CString oneline;
    CString whole;

    if (HexFileChanged)
    {
        if (infile.Open(HexFile, CFile::modeRead))
        {
            whole = _T("");
            while (infile.ReadString(oneline))
            {
                whole += oneline;
            }
            infile.Close();
            if (HexFile.Right(4) == CString(".hex"))  Install(whole);
            else if (HexFile.Right(4) == CString(".HEX"))  Install(whole);
            else if (HexFile.Right(4) == CString(".s19"))  InstallS(whole);
            else if (HexFile.Right(4) == CString(".S19"))  InstallS(whole);
            else if (HexFile.Right(2) == CString(".s"))  InstallS(whole);
            else if (HexFile.Right(2) == CString(".S"))  InstallS(whole);
            else UnInstall();
        }
        else UnInstall();

        HexFileChanged = FALSE;
        Reset();
    }
}


void CSWTPC6800::SetRomSize(int romSize)
{
    p_rom->size = romSize;
}

/*
void CSWTPC6800::SetInitialSector(int initialSector)
{
    p_disk->initialSectorNo = initialSector;
}
*/

void CSWTPC6800::SetDosType(int dosType)
{
    p_disk->dosType = dosType;
}

void CSWTPC6800::SetDisk0File(CString fileName)
{
    Disk0File = fileName;
    Disk0FileChanged = TRUE;
}


void CSWTPC6800::CheckDisk0File()
{
    CStdioFile infile;

    if (Disk0FileChanged) {
        p_disk->SaveDisk0File();
        p_disk->LoadDisk0File(Disk0File);
        Disk0FileChanged = FALSE;
    }
}


void CSWTPC6800::SetDisk1File(CString fileName)
{
    Disk1File = fileName;
    Disk1FileChanged = TRUE;
}


void CSWTPC6800::CheckDisk1File()
{
    CStdioFile infile;

    if (!Disk0FileChanged && Disk1FileChanged) {
        p_disk->SaveDisk1File();
        p_disk->LoadDisk1File(Disk1File);
        Disk1FileChanged = FALSE;
    }
}


void CSWTPC6800::SetDisk2File(CString fileName)
{
    Disk2File = fileName;
    Disk2FileChanged = TRUE;
}


void CSWTPC6800::CheckDisk2File()
{
    CStdioFile infile;

    if (!Disk0FileChanged && !Disk1FileChanged && Disk2FileChanged) {
        p_disk->SaveDisk2File();
        p_disk->LoadDisk2File(Disk2File);
        Disk2FileChanged = FALSE;
    }
}


// RAM または ACIA に書き込み
BOOL CSWTPC6800::Write(WORD address, BYTE datum)
{
    // if ((address & 0xE000) == 0x0000) {  // 8kB
    if ((address & 0x8000) == 0x0000) {  // 32kB
        p_ram0->Write(address, datum);
        return TRUE;
    }
    else if (((address & 0xE000) == 0xA000) || ((address & 0xE000) == 0xC000))
    {
        p_ramA->Write(address - 0xA000, datum);
        return TRUE;
    }
    else if ((address & 0xFFFC) == 0x8004)
    {
        if (useMPS == 0)  p_mpc->Write((address - 0x8004) & 0x0003, datum);
        else              p_mps->Write((address - 0x8004) & 0x0001, datum);
        return TRUE;
    }
    else if ((address & 0xFFFC) == 0x801C)
    {
        p_mpl->Write(address - 0x801C, datum);
        return TRUE;
    }
    else if ((address & 0xFFFC) == 0x8010)
    {
        p_mpt->Write(address - 0x8010, datum);
        return TRUE;
    }
    else if (((address & 0xFFFC) == 0x8014) || ((address & 0xFFFC) == 0x8018))
    {
        p_disk->Write(address - 0x8014, datum);
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}


// ROM に書き込み
BOOL CSWTPC6800::Program(WORD address, BYTE datum)
{
    if ((address & 0xE000) == 0xE000)
    {
        p_rom->Program(address - 0xE000, datum);
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}


int CSWTPC6800::HexStrToInt(CString str)
{
    int i;
    int r = 0;
    str.MakeUpper();
    for (i = 0; i < str.GetLength(); i++)
    {
        r = r << 4;
        r += CString(_T("0123456789ABCDEF")).Find(str.GetAt(i));
    }
    return r;
}


#define W_COLON 1  // wait for :(colon)
#define W_BYTCT 2  // wait for byte count
#define W_ADDRS 3
#define W_DTYPE 4
#define W_DATA  5
#define W_CKSUM 6
#define W_S1    7  // wait for S1

void CSWTPC6800::Install(CString str)    // set rom data from intel hex
{
    int i;
    int byteCount;
    int address;
    int amax = 0;
    int checkSum;
    int status = W_COLON;
    i = 0;
    while (i < str.GetLength())
    {
        if (status == W_COLON && str.Mid(i,1) == ":")
        {
            status = W_BYTCT;
            i++;
        }
        else if (status == W_BYTCT)
        {
            byteCount = HexStrToInt(str.Mid(i,2));  // 16進文字列→int変換
            status = W_ADDRS;
            i += 2;
        }
        else if (status == W_ADDRS)
        {
            address = HexStrToInt(str.Mid(i,4));
            if (address > amax)  amax = address;
            status = W_DTYPE;
            i += 4;
        }
        else if (status == W_DTYPE)
        {
            i += 2;
            status = W_DATA;
        }
        else if (status == W_DATA && byteCount > 0)
        {
            Program(address, HexStrToInt(str.Mid(i,2)));  // ROMに書き込む
            i += 2;
            address++;
            if (address > amax)  amax = address;
            byteCount--;
            if (byteCount == 0)  status = W_CKSUM;
        }
        else if (status == W_CKSUM)
        {
            checkSum = HexStrToInt(str.Mid(i,2));
            i += 2;
            status = W_COLON;
        }
        else
        {
            i++;
        }
    }

    switch (amax)
    {
    case 0xE100:
        p_rom->size = 0x100;
        break;
    case 0xE200:
        p_rom->size = 0x200;
        break;
    case 0xE400:
        p_rom->size = 0x400;
        break;
    case 0xE800:
        p_rom->size = 0x800;
        break;
    case 0x1000:
        p_rom->size = 0x1000;
        break;
    default:
        p_rom->size = 0x2000;
    }
}


void CSWTPC6800::InstallS(CString str)    // set rom data from motorola s
{
    int i;
    int byteCount;
    int address;
    int amax = 0;
    int checkSum;
    int status = W_S1;

    i = 0;
    while (i < str.GetLength())
    {
        if (status == W_S1 && str.Mid(i, 2) == "S1")
        {
            status = W_BYTCT;
            i += 2;
        }
        else if (status == W_BYTCT)
        {
            byteCount = HexStrToInt(str.Mid(i, 2)) -3;
            // S形式のデータ数にはaddressとchecksumが含まれるので -3 する
            status = W_ADDRS;
            i += 2;
        }
        else if (status == W_ADDRS)
        {
            address = HexStrToInt(str.Mid(i, 4));
            if (address > amax)  amax = address;
            status = W_DATA;
            i += 4;
        }
        else if (status == W_DATA && byteCount > 0)
        {
            Program(address, HexStrToInt(str.Mid(i, 2)));  // ROMに書き込む
            i += 2;
            address++;
            if (address > amax)  amax = address;
            byteCount--;
            if (byteCount == 0)  status = W_CKSUM;
        }
        else if (status == W_CKSUM)
        {
            checkSum = HexStrToInt(str.Mid(i, 2));
            i += 2;
            status = W_S1;
        }
        else
        {
            i++;
        }
    }

    switch (amax)
    {
    case 0xE100:
        p_rom->size = 0x100;
        break;
    case 0xE200:
        p_rom->size = 0x200;
        break;
    case 0xE400:
        p_rom->size = 0x400;
        break;
    case 0xE800:
        p_rom->size = 0x800;
        break;
    case 0x1000:
        p_rom->size = 0x1000;
        break;
    default:
        p_rom->size = 0x2000;
    }
}


void CSWTPC6800::UnInstall()    // 0 clear rom
{
    for (int addr = 0xE000; addr < 0x10000; addr++)
    {
        Program(addr, 0x00);
    }

}
