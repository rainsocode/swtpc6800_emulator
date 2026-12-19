// DiskUnit - Floppy Disk Unit with Controller FD1771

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


CDiskUnit::CDiskUnit()
{
	drives = new CDiskDrive[3];
}


CDiskUnit::~CDiskUnit()
{
	delete[] drives;
}


BOOL CDiskUnit::Read(WORD address, BYTE* p_datum)
{
    // int initialSectorNo = GetInitialSectorNo();

    if (address == 4)  // if continuously read COMREG 4 times, reset command
    {
        statusCount++;
        if (statusCount == 10)
        {
            // command = 0x40;
            status = 0;
            statusCount = 0;
        }
    }
    else
    {
        statusCount = 0;
    }

    switch (address) {
        case 0:  // DRVREG
            *p_datum = drive;
            return TRUE;
        case 4:  // COMREG (STATUS)
            drives[drive].ReadStatus(&status);
            *p_datum = status;
            if ((command & 0xf0) == 0)  status = (BYTE)0x02;  // patch for FDOS
            return TRUE;
        case 5:  // TRKREG
            *p_datum = track;
            return TRUE;
        case 6:  // SECREG
            *p_datum = sector;
            return TRUE;
        case 7:  // DATREG
            if (((command & (BYTE)0b11100000) == (BYTE)0b10000000) && status == (BYTE)0x03)  // command is read and status is datum enable and busy
            {   // read from disk
                drives[drive].ReadDataReg
                (
                    &address,
                    p_datum,

                    &track,
                    &sector,
                    &command,
                    &status,
                    &datumReg,
                    &statusCount,
                    &positionInTrack,

                    &positionInSector,    // logical byte count in sector
                    GetInitialSectorNo(),      // initial sector No, 1 for FLEX, 0 for FDOS

                    &sectorLength,         // how many figical bytes in sector
                    &positionForSectorNo,  // position to write sector No
                    &positionFrom,  // position where logical sector bytes starts
                    &positionStartSector   // position where real data bytes starts
                );
            }
            else
            {
            }
            return TRUE;
        default:
            return TRUE;
    }
}

BOOL CDiskUnit::Write(WORD address, BYTE datum)
{
    statusCount = 0;
	// int initialSectorNo = GetInitialSectorNo();

    switch (address) {
    case 0:  // DRVREG
        drive = datum & (BYTE)0x0F;
        return TRUE;
    case 4:  // COMREG
        switch (datum & (BYTE)0xF0) {
        case 0x00:  // restore
            // drive = 0;
            track = 0;
            sector = 0;
            positionInSector = 0;
            if ((command & (BYTE)0b00001000) == (BYTE)0b00001000)  status = (BYTE)0x24;
            else  status = (BYTE)0x04;
            command = datum;
            return TRUE;
        case 0x10:  // seek
            track = datumReg & 0x7F;  // ignore MSB i.e. 2nd side
            // sector = 1;
            if ((datum & (BYTE)0b00001000) == (BYTE)0b00001000) {
                if (track == 0) status = (BYTE)0x24;
                else status = (BYTE)0x20;
            }
            else {
                if (track == 0) status = (BYTE)0x04;
                else status = (BYTE)0x00;
            }
            command = datum;
            return TRUE;
        case 0xD0:  // force interrupt
            // drive = 0;
            // track = 0;
            // ++sector;  // https://deramp.com/downloads/swtpc/software/FDOS/Disk%20Images/Patches/CORESPAT.LST
            positionInSector = 0;
            status = (BYTE)0x20;  // head engaged
            command = datum;
            return TRUE;
        case 0x80:  // read
        case 0x90:  // read multiple
            if ((command & (BYTE)0xE0) == 0xA0)  // if previous command is write?
            {   // verify write command
                status = (BYTE)0x00;
            }
            else
            {   // read
                status = (BYTE)0x03;
            }
            command = datum;
            return TRUE;
        case 0xA0:  // write
        case 0xB0:  // write multiple
            status = (BYTE)0x03;
            command = datum;
            return TRUE;
        case 0xF0:  // write track
            positionInTrack = 0;
            positionStartSector = 256;
            status = (BYTE)0x03;
            command = datum;
            return TRUE;
        default:
            return TRUE;
        }
    case 5:  // TRKREG
        track = datum;
        return TRUE;
    case 6:  // SECREG
        sector = datum;
        // if (sector == 0)  sector = initialSectorNo;
        positionInSector = 0;
        return TRUE;
    case 7:  // DATREG
        if ((command & 0xF0) == (BYTE)0xF0 && status == (BYTE)0x03)  // command is write track
        {
            switch (dosType)
            {
            case 0:
                // FDOS
                sectorLength = 298;  // sector length including gap, attoributes, etc.
                positionForSectorNo = 67;  // position to write sector#
                positionFrom = 88;  // position where real data bytes starts
				break;
            case 1:
                // FLEX
                sectorLength = 0x12C;  // sector length including gap, attoributes, etc.
                positionForSectorNo = 0x0B; // position to write sector#
				positionFrom = 0x20;  // position where real data bytes starts
                break;
            default:
                break;
            }

			// write into disk
            drives[drive].WriteDataReg1
            (
                &address,
                &datum,

                &track,
                &sector,
                &command,
                &status,
                &datumReg,
                &statusCount,
                &positionInTrack,

                &positionInSector,    // logical byte count in sector
                // &initialSectorNo,      // initial sector No, 1 for FLEX, 0 for FDOS
				GetInitialSectorNo(),      // initial sector No, 1 for FLEX, 0 for FDOS

                &sectorLength,         // how many figical bytes in sector
                &positionForSectorNo,  // position to write sector No
                &positionFrom,         // position where logical sector bytes starts
                &positionStartSector   // position where real data bytes starts
            );
        }
        else if (((command & (BYTE)0b11100000) == (BYTE)0b10100000) && status == (BYTE)0x03)  // command is write and status is datum enable and busy
        {   // write into disk
            drives[drive].WriteDataReg2
            (
                &address,
                &datum,

                &track,
                &sector,
                &command,
                &status,
                &datumReg,
                &statusCount,
                &positionInTrack,

                &positionInSector,    // logical byte count in sector
                // &initialSectorNo,      // initial sector No, 1 for FLEX, 0 for FDOS
                GetInitialSectorNo(),

                &sectorLength,         // how many figical bytes in sector
                &positionForSectorNo,  // position to write sector No
                &positionFrom,  // position where logical sector bytes starts
                &positionStartSector   // position where real data bytes starts
            );
        }
        else
        {   // write track# for seek command
            datumReg = datum;
        }
        return TRUE;
    default:
        return TRUE;
    }
}


int CDiskUnit::GetInitialSectorNo()
{
    switch (dosType) {
        case 0:  // FDOS
            return 0;
        case 1:  // FLEX
            if (sector == 0) return 0;  // track==0: sectors = {0,2,3,4,..}  // except track==0, sector!=0
            return 1;                   // track!=0: sectors = {1,2,3,4,..}
        default:
            return 0;
    }
}


void CDiskUnit::SaveDisk0File()
{
    drives[0].SaveDiskFile();
}


void CDiskUnit::SaveDisk1File()
{
    drives[1].SaveDiskFile();
}


void CDiskUnit::SaveDisk2File()
{
    drives[2].SaveDiskFile();
}


void CDiskUnit::LoadDisk0File(CString path)
{
    drives[0].LoadDiskFile(path);
}


void CDiskUnit::LoadDisk1File(CString path)
{
    drives[1].LoadDiskFile(path);
}


void CDiskUnit::LoadDisk2File(CString path)
{
    drives[2].LoadDiskFile(path);
}

