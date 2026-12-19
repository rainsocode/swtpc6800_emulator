// SWTPC6800 本体

#include <cstring>
#include <mutex>

class CSWTPC6800;

#include "CTerm.h"

typedef union
{
    BYTE byte;
    struct
    {
        BYTE c : 1;
        BYTE v : 1;
        BYTE z : 1;
        BYTE n : 1;
        BYTE i : 1;
        BYTE h : 1;
    } flag;
    struct
    {
        BYTE b0 : 1;
        BYTE b1 : 1;
        BYTE b2 : 1;
        BYTE b3 : 1;
        BYTE b4 : 1;
        BYTE b5 : 1;
        BYTE b6 : 1;
        BYTE b7 : 1;
    } bit;
} SREGISTER;


typedef union
{
    WORD wbyte;
    struct
    {
        BYTE l;
        BYTE h;
    } byte;
    struct
    {
        BYTE b0 : 1;
        BYTE b1 : 1;
        BYTE b2 : 1;
        BYTE b3 : 1;
        BYTE b4 : 1;
        BYTE b5 : 1;
        BYTE b6 : 1;
        BYTE b7 : 1;
        BYTE b8 : 1;
        BYTE b9 : 1;
        BYTE b10 : 1;
        BYTE b11 : 1;
        BYTE b12 : 1;
        BYTE b13 : 1;
        BYTE b14 : 1;
        BYTE b15 : 1;
    } bit;
} WREGISTER;

class CSIO
{
public:
    CSWTPC6800 *p_swtpc6800 = nullptr;
    HANDLE m_hSerial = nullptr;

    BOOL Initialize();
    BOOL Finalize();
    void FromConsole(CString data);
    void CheckPortSelection();
    BOOL Transmit(BYTE datum);
    BOOL TransmitToConsole(BYTE datum);
    BOOL TransmitToCOM(BYTE datum);
    BOOL Recieve();
    BOOL RecieveFromConsole();
    BOOL RecieveFromCOM();

    CString PortList[9] =
    {
        _T("\\\\.\\COM1"),
        _T("\\\\.\\COM2"),
        _T("\\\\.\\COM3"),
        _T("\\\\.\\COM4"),
        _T("\\\\.\\COM5"),
        _T("\\\\.\\COM6"),
        _T("\\\\.\\COM7"),
        _T("\\\\.\\COM8"),
        _T("\\\\.\\COM9")
    };
    int PortSelection = 0;
    BOOL PortSelectionChanged = FALSE;

    int delayCount = 0;
};


class CMPC
{
public:
    CSWTPC6800* p_swtpc6800;

    union ControlRegister
    {
        BYTE byte;
        struct Control
        {
            BYTE cx1control : 2;
            BYTE ddrxaccess : 1;
            BYTE cx2control : 3;
            BYTE irqx2 : 1;
            BYTE irqx1 : 1;
        } control;
    } cra, crb;

    BYTE ddra, ddrb, pra, prb;
    BYTE lastPra, lastPrb;

    int timeStep = 200;  // unit of time for transmit and recieve
    int transmitTimeCount = 1000;
    int recieveTimeCount = 1000;
    BYTE transmitDatum = 0x00;
    BYTE recievedDatum = 0x00;
    int timer = 0;

    void Reset();
    BOOL Recieve(BYTE datum);
    BOOL Read(WORD address, BYTE* p_datum);
    BOOL Write(WORD address, BYTE datum);
    void Proceed();

    int delayCount = 0;
};


class CMPS
{
public:
    CSWTPC6800 *p_swtpc6800;
    BYTE transmit = 0x00;
    BYTE recieve = 0x00;

    union ControlRegister
    {
        BYTE byte;
        struct Control
        {
            BYTE counterDevide : 2;
            BYTE wordSelect : 3;
            BYTE transmitControl : 2;
            BYTE recieveInterrupt : 1;
        } control;
    } control;

    union StatusRegister
    {
        BYTE byte;
        struct Status
        {
            BYTE recieveDataRegisterFull : 1;
            BYTE transmitDataRegisterEmpty : 1;
            BYTE dataCarrierDetect : 1;
            BYTE clearToSend : 1;
            BYTE framingError : 1;
            BYTE recieverOverrun : 1;
            BYTE parityError : 1;
            BYTE interruptRequest : 1;
        } status;
    } status;

    void Reset();
    BOOL Transmit();
    BOOL Recieve(BYTE datum);
    BOOL Read(WORD address, BYTE* p_datum);
    BOOL Write(WORD address, BYTE datum);

    int delayCount = 0;
};


class CPIO
{
public:
    CSWTPC6800* p_swtpc6800 = nullptr;
    HANDLE m_hSerial = nullptr;

    BOOL InitializeLPT();
    BOOL InitializeLPTAsSerial();
    BOOL FinalizeLPT();
    void CheckLPPort();
    BOOL Transmit(BYTE datum);
    BOOL TransmitToPout(BYTE datum);
    BOOL TransmitToLPT(BYTE datum);
    BOOL Recieve();
    BOOL RestartLPT();
    BOOL PageBreakAndRestartLPT();

    CString LPPort = CString(_T(""));
    BOOL LPPortChanged = FALSE;
    CString LPTBuffer = CString(_T(""));

    int BSCount = 0;  // counter for backspace
    char lastChar = 0;

    int delayCount = 0;
};


class CMPL
{
public:
    CSWTPC6800* p_swtpc6800;

    union ControlRegister
    {
        BYTE byte;
        struct Control
        {
            BYTE cx1control : 2;
            BYTE ddrxaccess : 1;
            BYTE cx2control : 3;
            BYTE irqx2 : 1;
            BYTE irqx1 : 1;
        } control;
    } cra, crb;

    BYTE ddra, ddrb, pra, prb;


    void Reset();
    BOOL Transmit();
    BOOL Recieve(BYTE datum);
    BOOL Read(WORD address, BYTE* p_datum);
    BOOL Write(WORD address, BYTE datum);

    int delayCount = 0;
};


class CMPT
{
public:
    CSWTPC6800* p_swtpc6800;

    union ControlRegister
    {
        BYTE byte;
        struct Control
        {
            BYTE cx1control : 2;
            BYTE ddrxaccess : 1;
            BYTE cx2control : 3;
            BYTE irqx2 : 1;
            BYTE irqx1 : 1;
        } control;
    } cra, crb;

    BYTE ddra, ddrb, pra, prb;

    double lastMicroSec = 0;
    double currentMicroSec = 0;

    int initCount = 0;
    int count = 0;

    void Reset();
    void Proceed();
    BOOL Read(WORD address, BYTE* p_datum);
    BOOL Write(WORD address, BYTE datum);

    int delayCount = 0;
};


#define ROMSIZE 0x2000  // 8kB

class CROM
{
public:
    BYTE * cell;
    
    CROM();
    ~CROM();
    int size = 0x2000;
    BOOL Read(WORD address, BYTE* p_datum);
    BOOL Program(WORD address, BYTE datum);
};


// #define RAMSIZE 0x2000  // 8kB
#define RAMSIZE 0x8000  // 32kB

class CRAM
{
public:
    BYTE * cell;
    
    CRAM();
    ~CRAM();
    BOOL Read(WORD address, BYTE* p_datum);
    BOOL Write(WORD address, BYTE datum);
};

#define DISKSIZE 0xb4000
#define FLEX 0
#define DOS68 1


class CDiskDrive
{
public:
    CDiskDrive();
    ~CDiskDrive();

    BYTE* diskette;
    BYTE driveNotReady = 0x80;
    BYTE diskSectorsInTrack = 0x0a;
    CString diskFile = CString("");
    ULONGLONG diskSize = 0;
    int bytesPerSector = 256;  // how many logical bytes in sector

    void ReadStatus(BYTE* status);
    BOOL ReadDataReg
    (
        WORD* address,
        BYTE* p_datum,

        BYTE* track,
        BYTE* sector,
        BYTE* command,
        BYTE* status,
        BYTE* datumReg,
        BYTE* statusCount,
        int* positionInTrack,

        int* positionInSector,    // logical byte count in sector
        int initialSectorNo,      // initial sector No, 1 for FLEX, 0 for FDOS

        int* sectorLength,         // how many physical bytes in sector
        int* positionForSectorNo,  // position to write sector No
        int* positionFrom,         // position where logical sector bytes starts
        int* positionStartSector   // position where real data bytes starts
    );
    void WriteDataReg1
    (
        WORD* address,
        BYTE* datum,

        BYTE* track,
        BYTE* sector,
        BYTE* command,
        BYTE* status,
        BYTE* datumReg,
        BYTE* statusCount,
        int* positionInTrack,

        int* positionInSector,    // logical byte count in sector
        // int* initialSectorNo,      // initial sector No, 1 for FLEX, 0 for FDOS
        int initialSectorNo,      // initial sector No, 1 for FLEX, 0 for FDOS

        int* sectorLength,         // how many physical bytes in sector
        int* positionForSectorNo,  // position to write sector No
        int* positionFrom,         // position where logical sector bytes starts
        int* positionStartSector   // position where real data bytes starts
    );
    void WriteDataReg2
    (
        WORD* address,
        BYTE* datum,

        BYTE* track,
        BYTE* sector,
        BYTE* command,
        BYTE* status,
        BYTE* datumReg,
        BYTE* statusCount,
        int* positionInTrack,

        int* positionInSector,    // logical byte count in sector
        // int* initialSectorNo,      // initial sector No, 1 for FLEX, 0 for FDOS
        int initialSectorNo,      // initial sector No, 1 for FLEX, 0 for FDOS

        int* sectorLength,         // how many physical bytes in sector
        int* positionForSectorNo,  // position to write sector No
        int* positionFrom,         // position where logical sector bytes starts
        int* positionStartSector   // position where real data bytes starts
    );
    VOID SaveDiskFile();
    VOID LoadDiskFile(CString path);
};


class CDiskUnit
{
public:
    CDiskUnit();
    ~CDiskUnit();

    CDiskDrive* drives;
    BYTE drive = 0;
    BYTE track = 0x00;
    BYTE sector = 0x01;
    BYTE command = 0;
    BYTE status = 0;
	BYTE datumReg = 0;
    BYTE statusCount = 0;
	int positionInTrack = 0;   // used in write track command
    BOOL Read(WORD address, BYTE* p_datum);
    BOOL Write(WORD address, BYTE datum);

    int positionInSector = 0;  // logical byte count in sector
	int dosType = 1;           // 0:FDOS, 1:FLEX

    int sectorLength = 0x12C;  // how many physical bytes in sector used in write track command
    int positionForSectorNo = 0x0B;  // position to write sector No
    int positionFrom = 0x20;  // position where logical sector bytes starts
    int positionStartSector = 256;  // position where real data bytes starts

    VOID SaveDisk0File();
    VOID SaveDisk1File();
    VOID SaveDisk2File();
    VOID LoadDisk0File(CString path);
    VOID LoadDisk1File(CString path);
    VOID LoadDisk2File(CString path);

	int GetInitialSectorNo();
};


class CMPU
{
public:
    CSWTPC6800 *p_swtpc6800;

    SREGISTER a = {0};
    SREGISTER b = {0};
 
    WREGISTER x = {0};
    WREGISTER sp = {0};
    WREGISTER pc = {0};

    SREGISTER cc = {0};

    BOOL WAI = FALSE;

    void Reset();
    void Proceed();
    void Interrupt();
};


class CSWTPC6800
{
public:
    CSWTPC6800();
    ~CSWTPC6800();

    // CDISK* p_disk;
	CDiskUnit* p_disk;
    CROM* p_rom;
    CRAM* p_ram0;
    CRAM* p_ramA;
    CSIO* p_sio;
    CMPC* p_mpc;
    CMPS* p_mps;
    CPIO* p_pio;
    CMPL* p_mpl;
    CMPT* p_mpt;
    CMPU* p_mpu;

    int enablePort = 0;
    int enableLPPort = 0;

    int eco = 0;

    std::recursive_mutex traceMutex;
    int trace = 0;
    CStdioFile outfile;
    void TraceOn();
    void TraceOff();
    void TraceWrite(CString message);

    int useMPS = 0;

    CString LPPort = CString("");
    BOOL LPPortChanged;

    CString HexFile;
    BOOL HexFileChanged;

    CString Disk0File = CString("");
    BOOL Disk0FileChanged;
    CString Disk1File = CString("");;
    BOOL Disk1FileChanged;
    CString Disk2File = CString("");;
    BOOL Disk2FileChanged;

    BOOL EcoChanged = FALSE;

    BOOL Continue = TRUE;
    CString TraceFile = _T("");
  

    CTerm* p_term;
    CTerm* p_pout;
    // volatile BOOL IsRed = FALSE;  // to avoid thread contention
    // volatile BOOL IsRed2 = FALSE;

    void Reset();
    void Execute();

    void Install(CString str);
    int HexStrToInt(CString str);
    void InstallS(CString str);
    void UnInstall();

    void FromConsole(CString data);

    void SetPortSelection(int selection);
    void CheckPortSelection();
    void SetLPPort(CString lpPort);
    void CheckLPPort();

    void SetHexFile(CString hexFile);
    void CheckHexFile();

    void SetRomSize(int romSize);

	void SetDosType(int dosType);

    void SetDisk0File(CString disk0File);
    void CheckDisk0File();
    void SetDisk1File(CString disk1File);
    void CheckDisk1File();
    void SetDisk2File(CString disk2File);
    void CheckDisk2File();

    void SetEco(int eco);
    void CheckEco();

    BOOL Read(WORD address, BYTE* p_datum);
    BOOL Write(WORD address, BYTE datum);
    BOOL Program(WORD address, BYTE datum);
};


