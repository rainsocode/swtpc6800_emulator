// DISK - Floppy Disk Controller FD1771

#pragma once;
#include "pch.h"
#include "swtpc6800.h"


#define DRQ     0x02  // DRQ BIT MASK
#define BUSY	0x01  // BUSY MASK
#define HEADMSK	0x20  // HEAD LOADED STATUS BIT
#define NOTRDY  0x80  // 1 = NOT READY(MOTOR OFF)
#define SIDEMSK	0x40  // 1 = TOP, 0 = BOTTOM
#define RDMSK	0x1C  // READ ERROR MASK
#define VERMSK	0x18  // VERIFY ERROR MASK
#define WTMSK	0x5C  // WRITE ERROR MASK

#define RDCMND	0x88  // READ COMMAND(E BIT OFF)
#define WTCMND	0xA9  // WRITE COMMAND(E BIT OFF)
#define RSCMND	0x0B  // RESTORE COMMAND
#define SKCMND	0x18  // SEEK COMMAND(LOAD HEAD)
#define HDUNLD	0x10  // SEEK TO UNLOAD HEAD
#define RSTCMD	0xD0  // FORCE INTERRUPT(RESET 1771)


CDiskDrive::CDiskDrive()
{
    diskette = new BYTE[DISKSIZE];
}


CDiskDrive::~CDiskDrive()
{
    delete[] diskette;
}


void CDiskDrive::ReadStatus(BYTE* status)
{
    if (driveNotReady != 0)
    {
        (*status) |= 0b10010000;
    }
    else
    {
        (*status) &= 0b01101111;
    }
}


BOOL CDiskDrive::ReadDataReg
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
)
{
     *p_datum = diskette[(*track * diskSectorsInTrack + (*sector - initialSectorNo)) * bytesPerSector + *positionInSector];
     (*positionInSector)++;
     if (*positionInSector == bytesPerSector)
     {
          *positionInSector = 0;

          if ((*command & (BYTE)0b00010000) != (BYTE)0b00010000)
          {   // not multiple
              (*sector)++;
              *status = 0x00;
              // command = 0x40;
          }
          else
          {   // multiple
               (*sector)++;
               if (*sector >= diskSectorsInTrack - initialSectorNo)
               {
                    *status = 0x00;
                    // command = 0x40;
               }
          }
          return TRUE;
     }
     else
     {
         return FALSE;
     }
}


void CDiskDrive::WriteDataReg1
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
    int initialSectorNo,      // initial sector No, 1 for FLEX, 0 for FDOS

    int* sectorLength,         // how many physical bytes in sector
    int* positionForSectorNo,  // position to write sector No
    int* positionFrom,         // position where logical sector bytes starts
    int* positionStartSector   // position where real data bytes starts
)
{
    if (*positionInTrack % *sectorLength == *positionForSectorNo)
    {
         if (*datum == 0)  *datum = initialSectorNo;
         *sector = *datum;
         *positionInSector = 0;
     }
     if (*positionInTrack % *sectorLength == *positionFrom)
     {
          *positionStartSector = *positionInTrack;
     }
     if ((*positionStartSector <= *positionInTrack) && (*positionInTrack < (*positionStartSector) + bytesPerSector))
     {
          diskette[(*track * diskSectorsInTrack + (*sector - initialSectorNo)) * bytesPerSector + *positionInSector] = *datum;
          ++(*positionInSector);
          if (*positionInSector == bytesPerSector)  *positionInSector = 0;
      }
      ++(*positionInTrack);
}


void CDiskDrive::WriteDataReg2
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
    int initialSectorNo,      // initial sector No, 1 for FLEX, 0 for FDOS

    int* sectorLength,         // how many physical bytes in sector
    int* positionForSectorNo,  // position to write sector No
    int* positionFrom,         // position where physical sector bytes starts
    int* positionStartSector   // position where real data bytes starts
)
{
    diskette[(*track * diskSectorsInTrack + (*sector - initialSectorNo)) * bytesPerSector + *positionInSector] = *datum;
    (*positionInSector)++;
    if (*positionInSector == bytesPerSector)
    {
        *positionInSector = 0;

        if ((*command & (BYTE)0b00010000) != (BYTE)0b00010000)
        {   // not multiple
            (*sector)++;
            *status = 0x00;  // no more data & command acceptable
            *command = 0x40;
        }
        else
        {   // multiple
            (*sector)++;
            if (*sector >= diskSectorsInTrack - initialSectorNo)
            {
                *status = 0x00;  // no more data & command acceptable
                *command = 0x40;
            }
        }
    }
}


void CDiskDrive::SaveDiskFile()
{
    CStdioFile outfile;

    if (diskFile != CString("-") && diskSize != 0)
    {
        if (outfile.Open(diskFile, CFile::modeWrite | CFile::typeBinary))
        {
            outfile.Write(diskette, diskSize);
            outfile.Close();
        }
    }
}


void CDiskDrive::LoadDiskFile(CString path)
{
    CStdioFile infile;

    if (infile.Open(path, CFile::modeRead))
    {
        diskSize = infile.GetLength();
        switch (diskSize)
        {
        case 0x13b00:
            diskSectorsInTrack = 0x12;
            bytesPerSector = 128;
            break;
        case 0x15e00:
        case 0x19000:
            diskSectorsInTrack = 0x0a;
            bytesPerSector = 256;
            break;
        case 0x32000:
            diskSectorsInTrack = 0x14;
            bytesPerSector = 256;
            break;
        case 0x27600:
            diskSectorsInTrack = 0x12;
            bytesPerSector = 128;
            break;
        case 0xb4000:
            diskSectorsInTrack = 0x24;
            bytesPerSector = 256;
            break;
        default:
            diskSize = 0;
        }
        infile.Read(diskette, diskSize);
        infile.Close();
        driveNotReady = 0x00;
        diskFile = path;
    }
    else
    {
        driveNotReady = 0x01;
        diskFile = _T("-");
    }
}
