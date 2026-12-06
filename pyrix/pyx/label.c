/*
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Copyright (C) 2026 sulfurLabs
 *
 * PROJECT: pyrix64 - pyx
 * FILE: label.c
 * DESC.: labels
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

#include <ctype.h>
#include <stdio.h>

#include "internal.h"

typedef struct
{
    char Name[PYX_TOKEN_LEN];
    size_t Address; //offset inside section
    PyxSection Section;
} PyxLabel;

//2 passes
// first we collect
// second we read
// we only need a fixed table
static PyxLabel PyxLabelTable[PYX_MAX_LABELS];
static size_t PyxLabelCount = 0;

//well actually table reset
void PyxLabelsReset(void)
{
    PyxLabelCount = 0;
}

//cant start with a digit
// makes assembling easier and most languages do that
// just use a _ if you want to have a digit at the most start
bool PyxLabelNameOk(const char *Name)
{
    size_t Index = 0;

    if (Name[0] == '\0')
    {
        return false;
    }

    //if a name starts with _
    if (
        !isalpha((unsigned char)Name[0]) &&
        Name[0] != '_'
    ){
        return false;
    }

    //rest of the name
    for (Index = 1; Name[Index] != '\0'; Index++)
    {
        if (
            !isalnum((unsigned char)Name[Index]) &&
            Name[Index] != '_'
        ){
            return false;
        }
    }

    return true;
}

//adds a label with its address
bool PyxLabelAdd(
    const char *File,
    int Number,
    const char *Name,
    PyxSection Section,
    size_t Address
){
    size_t Index;

    //duplicate check
    for (Index = 0; Index < PyxLabelCount; Index++)
    {
        if (PyxStrCaseEq(Name, PyxLabelTable[Index].Name))
        {
            PyxError(File, Number, "Duplicated label", Name);

            return false;
        }
    }

    //max label count
    //TODO:
    // dynamic memory management
    if (PyxLabelCount >= PYX_MAX_LABELS)
    {
        PyxError(File, Number, "Too many labels", Name);

        return false;
    }

    for (Index = 0; Index < PYX_TOKEN_LEN - 1 && Name[Index] != '\0'; Index++)
    {
        PyxLabelTable[PyxLabelCount].Name[Index] = Name[Index];
    }

    PyxLabelTable[PyxLabelCount].Name[Index] = '\0';
    PyxLabelTable[PyxLabelCount].Address = Address;
    PyxLabelTable[PyxLabelCount].Section = Section;
    PyxLabelCount++;

    /*#if COMPILINGSTAT == 1
        printf(
            "::  info: Label %s = %zu\n",
            Name,
            Address
        );
    #endif*/

    return true;
}

//looks a label up with name
bool PyxLabelFind(
    const char *Name,
    size_t *Address
){
    size_t Index;

    for (Index = 0; Index < PyxLabelCount; Index++)
    {
        if (PyxStrCaseEq(Name, PyxLabelTable[Index].Name))
        {
            *Address = PyxLabelTable[Index].Address;

            //name exists
            return true;
        }
    }

    //name doesnt exist
    return false;
}

//adds final section base
void PyxLabelsApplyBases(const size_t *Bases)
{
    size_t Index;

    for (Index = 0; Index < PyxLabelCount; Index++)
    {
        PyxLabelTable[Index].Address += Bases[PyxLabelTable[Index].Section];

        #if COMPILINGSTAT == 1
            printf(
                "::  info: Label %s = %zu\n",
                PyxLabelTable[Index].Name,
                PyxLabelTable[Index].Address
            );
        #endif
    }
}
