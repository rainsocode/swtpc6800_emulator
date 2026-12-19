// MP-C - Parallel Interface Adapter MC6820
// one start bit, 8data bits (no parity) and two stop bits
// 
// transmitBitCount
// -3 ... (waiting) start bit
// 0-7 ... data bit(s)
// 8 ... stop bit 1
// 9 ... stop bit 2
// 10 ... transmitDatum accepted
//
// recievedBitCount
// -4 ... (waiting) start bit
// 0-7 ... data bit(s)
// 8 ... stop bit 1
// 9 ... stop bit 2
// 10 ... transmitDatum accepted

#pragma once;
#include "pch.h"
#include "swtpc6800.h"

void CMPC::Reset()
{
    pra = 0;
    prb = 0;
    timeStep = 100;  // 100:adhoc value
    transmitTimeCount = timeStep * 10;
    recieveTimeCount = timeStep * 10;
}

void CMPC::Proceed()
{
    if (timer > 0)
    {
        if ((prb & 0x04) == 0x04)  timer -= 1;  // full bit time
        else                       timer -= 2;  // half bit time
    }
    if (timer == 0)  prb |= 0x80;  // 
    else             prb &= ~0x80;

    if (transmitTimeCount < timeStep*10)
    {
        ++transmitTimeCount;
        if (transmitTimeCount == timeStep/2)  // start bit
        {
            if ((pra & 0x01) == 0x01)
            {
                transmitTimeCount = timeStep * 10;  // does not start yet
                recieveTimeCount = transmitTimeCount;  // synchronize time of transmit and recieve
            }
        }
        if (transmitTimeCount == timeStep + timeStep/2)  // bit 0
        {
            if ((pra & 0x01) == 0x01)  transmitDatum |= 0x01;
            else                       transmitDatum &= ~0x01;
        }
        if (transmitTimeCount == timeStep*2 + timeStep/2)  // bit 1
        {
            if ((pra & 0x01) == 0x01)  transmitDatum |= 0x02;
            else                       transmitDatum &= ~0x02;
        }
        if (transmitTimeCount == timeStep*3 + timeStep/2)  // bit 2
        {
            if ((pra & 0x01) == 0x01)  transmitDatum |= 0x04;
            else                       transmitDatum &= ~0x04;
        }
        if (transmitTimeCount == timeStep*4 + timeStep/2)  // bit 3
        {
            if ((pra & 0x01) == 0x01)  transmitDatum |= 0x08;
            else                       transmitDatum &= ~0x08;
        }
        if (transmitTimeCount == timeStep*5 + timeStep/2)  // bit 4
        {
            if ((pra & 0x01) == 0x01)  transmitDatum |= 0x10;
            else                       transmitDatum &= ~0x10;
        }
        if (transmitTimeCount == timeStep*6 + timeStep/2)  // bit 5
        {
            if ((pra & 0x01) == 0x01)  transmitDatum |= 0x20;
            else                       transmitDatum &= ~0x20;
        }
        if (transmitTimeCount == timeStep*7 + timeStep/2)  // bit 6
        {
            if ((pra & 0x01) == 0x01)  transmitDatum |= 0x40;
            else                       transmitDatum &= ~0x40;
        }
        if (transmitTimeCount == timeStep*8 + timeStep/2)  // bit 7
        {
            if ((pra & 0x01) == 0x01)  transmitDatum |= 0x80;
            else                       transmitDatum &= ~0x80;
        }
        if (transmitTimeCount == timeStep*9 + timeStep/2)  // stop bit
        {
            if ((pra & 0x01) == 0x01)
            {
                p_swtpc6800->p_sio->Transmit(transmitDatum);
                transmitDatum = 0;
            }
        }
    }

    if (recieveTimeCount < timeStep*10)
    {
        ++recieveTimeCount;
        if (recieveTimeCount == timeStep)  // bit 0
        {
            if ((recievedDatum & 0x01) == 0x01)  pra |= 0x81;  // "1" of 0x81 is for echo back (read at transmit)
            else                                 pra &= ~0x81; // (read in transmit part of this function)
        }
        if (recieveTimeCount == timeStep*2)  // bit 1
        {
            if ((recievedDatum & 0x02) == 0x02)  pra |= 0x81;
            else                                 pra &= ~0x81;
        }
        if (recieveTimeCount == timeStep*3)  // bit 2
        {
            if ((recievedDatum & 0x04) == 0x04)  pra |= 0x81;
            else                                 pra &= ~0x81;
        }
        if (recieveTimeCount == timeStep*4)  // bit 3
        {
            if ((recievedDatum & 0x08) == 0x08)  pra |= 0x81;
            else                                 pra &= ~0x81;
        }
        if (recieveTimeCount == timeStep*5)  // bit 4
        {
            if ((recievedDatum & 0x10) == 0x10)  pra |= 0x81;
            else                                 pra &= ~0x81;
        }
        if (recieveTimeCount == timeStep*6)  // bit 5
        {
            if ((recievedDatum & 0x20) == 0x20)  pra |= 0x81;
            else                                 pra &= ~0x81;
        }
        if (recieveTimeCount == timeStep*7)  // bit 6
        {
            if ((recievedDatum & 0x40) == 0x40)  pra |= 0x81;
            else                                 pra &= ~0x81;
        }
        if (recieveTimeCount == timeStep*8)  // bit 7
        {
            if ((recievedDatum & 0x80) == 0x80)  pra |= 0x81;
            else                                 pra &= ~0x81;
        }
        if (recieveTimeCount == timeStep*9)  // stop bit
        {
            pra |= 0x81;
        }
    }
}


BOOL CMPC::Recieve(BYTE datum)
{
    recievedDatum = datum;
    // p_swtpc6800->p_sio->Transmit(datum);  // echo
	recieveTimeCount = 0;
    transmitTimeCount = recieveTimeCount;  // synchronize time of transmit and recieve for echo
    pra &= ~0x81;  // set start bit
    return TRUE;
}


BOOL CMPC::Read(WORD address, BYTE* p_datum)
{
    switch (address & 0x0003)
    {
    case 0:
        if (cra.control.ddrxaccess == 0)  *p_datum = ddra;
        else
        {
            *p_datum = pra;
        }
        break;
    case 1:
        *p_datum = cra.byte;
        break;
    case 2:
        if (crb.control.ddrxaccess == 0)  *p_datum = ddrb;
        else
        {
            *p_datum = prb;
        }
        break;
    case 3:
        *p_datum = crb.byte;
        break;
    default:
        break;
    }

    return TRUE;
}

BOOL CMPC::Write(WORD address, BYTE datum)
{
    switch (address & 0x0003)
    {
    case 0:
        if (cra.control.ddrxaccess == 0)  ddra = datum;
        else
        {
            lastPra = pra;
            pra = datum;
            if (((lastPra & 0x01) == 0x01) && ((pra & 0x01) == 0x00) && (transmitTimeCount >= timeStep*10))  // start bit
            {
                transmitTimeCount = 0;
            }
        }
        break;
    case 1:
        cra.byte = datum;
        if ((cra.control.cx2control & 0x01) == 0)  cra.control.irqx1 = 0;
        break;
    case 2:
        if (crb.control.ddrxaccess == 0)  ddrb = datum;
        else
        {
            lastPrb = prb;
            prb = datum;
            if (((lastPrb & 0x01) == 0x00) && ((prb & 0x01) == 0x01))
            {
                timer = timeStep;  // set timer
            }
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
