/*
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Copyright (C) 2026 sulfurLabs
 *
 * PROJECT: pyrix64 - pyx
 * FILE: dq.c
 * DESC.: data directive
 *
 * This file is part of pyrix64.
 *
 * pyrix64 is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * pyrix64 is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 *
 * See the LICENSE file for the full license text.
 * You can also find the GPL-3.0 license at:
 * https://www.gnu.org/licenses/gpl-3.0.html
 */

#include <stdio.h>
#include <stdlib.h>

#include "internal.h"
#include "instr/instr.h"

//64bit little endian
bool PyxInstrDq(
    const char *File,
    int LineNumber,
    const char *Operands,
    PyxImage *Image
){
    char Token[PYX_TOKEN_LEN];
    const char *Cursor = Operands;
    char *End;
    unsigned long long Value;

    if (!PyxNextToken(&Cursor, Token))
    {
        PyxError(File, LineNumber, "Expected a DQ value", NULL);

        return false;
    }

    Value = strtoull(Token, &End, 0);

    if (End == Token || *End != '\0')
    {
        PyxError(File, LineNumber, "Invalid DQ value", Token);

        return false;
    }
    if (PyxNextToken(&Cursor, Token))
    {
        PyxError(File, LineNumber, "Expected exactly one DQ value", Token);

        return false;
    }

    //low word first
    if (!PyxImageAppendWord(Image, (uint32_t)Value))
    {
        return false;
    }
    if (!PyxImageAppendWord(Image, (uint32_t)(Value >> 32)))
    {
        return false;
    }

    #if COMPILINGSTAT == 1
        printf(
            "::  info: Parsed DQ: 0x%llX\n",
            Value
        );
    #endif

    return true;
}
