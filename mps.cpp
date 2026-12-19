// ACIA - Asynchronous Communications Interface Adapter MC6850

#pragma once;
#include "pch.h"
#include "swtpc6800.h"

void CMPS::Reset()
{
    status.status.recieveDataRegisterFull = 0;
    status.status.transmitDataRegisterEmpty = 1;
    status.status.interruptRequest = 1;
}


BOOL CMPS::Transmit()
{
    // 100回に1回、送信チェックする
    if (delayCount++ < 100)
    {
        return TRUE;
    }
    else
    {
        delayCount = 0;
    }


    if (status.status.transmitDataRegisterEmpty == 1)
    {
        return FALSE;
    }

    if (p_swtpc6800->p_sio->Transmit(transmit))
    {
        status.status.transmitDataRegisterEmpty = 1;
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

BOOL CMPS::Recieve(BYTE datum)
{
    recieve = datum;
    status.status.recieveDataRegisterFull = 1;
    if (control.control.recieveInterrupt)
    {
        status.status.interruptRequest = 0;
        p_swtpc6800->p_mpu->Interrupt();  // interrupt jumper on
        status.status.interruptRequest = 1;
    }
    // transmit = recieve;  Transmit();  // echo back (experimental)
    return TRUE;
}

BOOL CMPS::Read(WORD address, BYTE* p_datum)
{
    if (address & 0x0001)
    {
        // recieve register
        *p_datum = recieve;
        status.status.recieveDataRegisterFull = 0;
        return TRUE;
    }
    else
    {
        // status register
        *p_datum = status.byte;
        return TRUE;
    }
}

BOOL CMPS::Write(WORD address, BYTE datum)
{
    if (address & 0x0001)
    {
        // transmit register
        transmit = datum;
        status.status.transmitDataRegisterEmpty = 0;
        return TRUE;
    }
    else
    {
        // control register
        control.byte = datum;
        return TRUE;
    }
}
