// PIA - Parallel Interface Adapter MC6820

#pragma once;
#include "pch.h"
#include "swtpc6800.h"

void CMPL::Reset()
{

}


BOOL CMPL::Transmit()
{
    // 100回に1回、送受信チェックする <- 早すぎるとコンソール側の処理が落ちる
    if (delayCount++ < 100)
    {
        return TRUE;
    }
    else
    {
        delayCount = 0;
    }


    if (cra.control.irqx1 == 1)  // data is not accepted
    {
        return FALSE;
    }

    if (p_swtpc6800->p_pio->Transmit(pra))
    {
        pra = 0;

        cra.control.irqx1 = 1;
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

BOOL CMPL::Recieve(BYTE datum)
{
    return TRUE;
}

BOOL CMPL::Read(WORD address, BYTE* p_datum)
{
    switch (address & 0x0003)
    {
    case 0:
        if (cra.control.ddrxaccess == 0)  *p_datum = ddra;
        else                              *p_datum = pra;
        break;
    case 1:
        *p_datum = cra.byte;
        break;
    case 2:
        if (crb.control.ddrxaccess == 0)  *p_datum = ddrb;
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

BOOL CMPL::Write(WORD address, BYTE datum)
{
    switch (address & 0x0003)
    {
    case 0:
        if (cra.control.ddrxaccess == 0)  ddra = datum;
        else  pra = datum;
        break;
    case 1:
        cra.byte = datum;
        if ((cra.control.cx2control & 0x01) == 0)
        {
            // data accepted -> transmit is needed
            cra.control.irqx1 = 0;
            // Transmit();  // Transmit would be exected in swtpc6800.cpp
        }
        break;
    case 2:
        if (crb.control.ddrxaccess == 0)  ddrb = datum;
        else  prb = datum;
        break;
    case 3:
        crb.byte = datum;
        break;
    default:
        break;
    }

    return TRUE;
}
