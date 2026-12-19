// MPT - Timer board

#pragma once;
#include "pch.h"
#include "swtpc6800.h"

void CMPT::Reset()
{
}

void CMPT::Proceed()
{
    LARGE_INTEGER freq, now;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&now);

    if (initCount == 0) {
        return;
    }

    currentMicroSec = (double)(now.QuadPart) * 1e6 / freq.QuadPart;
    if (currentMicroSec - lastMicroSec < initCount)
    {
        return;
    }
    else
    {
        lastMicroSec = currentMicroSec;
        p_swtpc6800->p_mpu->Interrupt();
    }

    /*
    if (initCount != 0)
    {
        if (count-- == 0)
        {
            p_swtpc6800->p_mpu->Interrupt();
            count = initCount;
        }
    }
    */
}

BOOL CMPT::Read(WORD address, BYTE* p_datum)
{
    switch (address & 0x0003)
    {
    case 0:
        if (cra.control.ddrxaccess == 0)  *p_datum = ddra;  // data direction
        else                              *p_datum = pra;
        break;
    case 1:
        *p_datum = cra.byte;
        break;
    case 2:
        if (crb.control.ddrxaccess == 0)  *p_datum = ddrb;  // data direction
        else                              *p_datum = prb;
        break;
    case 3:
        *p_datum = crb.byte;
        break;
    default:
        break;
    }

    return TRUE;
}

BOOL CMPT::Write(WORD address, BYTE datum)
{
    switch (address & 0x0003)
    {
    case 0:
        if (cra.control.ddrxaccess == 0)  ddra = datum;
        else  pra = datum;
        break;
    case 1:
        cra.byte = datum;
        break;
    case 2:
        if (crb.control.ddrxaccess == 0)  ddrb = datum;
        else
        {
            prb = datum;
            switch (prb)
            {
            case 0x00:
                initCount = 1;  // 1usec
                break;
            case 0x01:
                initCount = 10;
                break;
            case 0x02:
                initCount = 100;
                break;
            case 0x03:
                initCount = 1000;  // 1msec
                break;
            case 0x04:
                initCount = 10000;
                break;
            case 0x05:
                initCount = 100000;
                break;
            case 0x06:
                initCount = 1000000;  // 1sec
                break;
            case 0x08:
                initCount = 100000000;  // 100sec
                break;
            case 0x09:
                initCount = 60000000;  // 1min
                break;
            case 0x0A:
                initCount = (unsigned)60 * 60000000L; // 1hour
                break;
            case 0x0B:
                initCount = 10 * 60000000; // 10min
                break;
            case 0x0E:
                initCount = 20000;  // 20msec
                break;
            default:
                initCount = 0;
            }
            LARGE_INTEGER freq, now;
            QueryPerformanceFrequency(&freq);
            QueryPerformanceCounter(&now);

            lastMicroSec = (double)(now.QuadPart) * 1e6 / freq.QuadPart;
            
            // count = initCount;
        }
        break;
    case 3:
        crb.byte = datum;
        break;
    default:
        break;
    }

    return TRUE;
}
