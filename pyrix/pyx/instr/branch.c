/*
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Copyright (C) 2026 sulfurLabs
 *
 * PROJECT: pyrix64 - pyx
 * FILE: branch.c
 * DESC.: conditional branch instrs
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

#include "pyrix/isa.h"
#include "formats.h"
#include "instr.h"

bool PyxInstrBeq(
    const char *File,
    int Number,
    const char *Operands,
    PyxImage *Image
){
    return PyxFormatBranch(
        File,
        Number,
        "BEQ",
        Operands,
        Pyrix64opBeq,
        Image
    );
}

bool PyxInstrBne(
    const char *File,
    int Number,
    const char *Operands,
    PyxImage *Image
){
    return PyxFormatBranch(
        File,
        Number,
        "BNE",
        Operands,
        Pyrix64opBne,
        Image
    );
}

bool PyxInstrBlt(
    const char *File,
    int Number,
    const char *Operands,
    PyxImage *Image
){
    return PyxFormatBranch(
        File,
        Number,
        "BLT",
        Operands,
        Pyrix64opBlt,
        Image
    );
}

bool PyxInstrBge(
    const char *File,
    int Number,
    const char *Operands,
    PyxImage *Image
){
    return PyxFormatBranch(
        File,
        Number,
        "BGE",
        Operands,
        Pyrix64opBge,
        Image
    );
}

bool PyxInstrBltu(
    const char *File,
    int Number,
    const char *Operands,
    PyxImage *Image
){
    return PyxFormatBranch(
        File,
        Number,
        "BLTU",
        Operands,
        Pyrix64opBltu,
        Image
    );
}

bool PyxInstrBgeu(
    const char *File,
    int Number,
    const char *Operands,
    PyxImage *Image
){
    return PyxFormatBranch(
        File,
        Number,
        "BGEU",
        Operands,
        Pyrix64opBgeu,
        Image
    );
}
