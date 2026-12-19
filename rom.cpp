// ROM

#pragma once;
#include "pch.h"
#include "swtpc6800.h"


CROM::CROM()
{
    cell = new BYTE[ROMSIZE];
}


CROM::~CROM()
{
    delete cell;
}


BOOL CROM::Read(WORD address, BYTE* p_datum)
{
    int adjusted;

    if (size == 0)
    {
        adjusted = address;
    }
    else 
    {
        adjusted = address % size;
    }

    if (adjusted < ROMSIZE)
    {
        *p_datum = cell[adjusted];
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}


BOOL CROM::Program(WORD address, BYTE datum)
{
    if (address < ROMSIZE)
    {
        cell[address] = datum;
        return TRUE;
    }
    else {
        return FALSE;
    }
}
