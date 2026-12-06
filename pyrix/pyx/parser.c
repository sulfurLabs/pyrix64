/*
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Copyright (C) 2026 sulfurLabs
 *
 * PROJECT: pyrix64 - pyx
 * FILE: parser.c
 * DESC.: pyx assembler parser file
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
#include <string.h>
#include <stdbool.h>

#include "internal.h"

//checks the section name used after $SECTION
static bool PyxFindSection(
    const char *Name,
    PyxSection *Section
){
    //idk what i should choose, text or code
    if (PyxStrCaseEq(Name, ":TEXT") || PyxStrCaseEq(Name, ":CODE"))
    {
        *Section = PyxSectionText;
        return true;
    }
    if (PyxStrCaseEq(Name, ":RODATA"))
    {
        *Section = PyxSectionRodata;
        return true;
    }
    if (PyxStrCaseEq(Name, ":IDATA"))
    {
        *Section = PyxSectionIdata;
        return true;
    }
    if (PyxStrCaseEq(Name, ":NDATA"))
    {
        *Section = PyxSectionNdata;
        return true;
    }

    //unknown section
    return false;
}

//$BITS accepts 64, nothing else so far
static bool PyxReadBits(
    const char *File,
    int Number,
    const char **Cursor
){
    char Token[PYX_TOKEN_LEN];

    if (!PyxNextToken(Cursor, Token))
    {
        PyxError(File, Number, "Expected a width after $BITS", NULL);

        return false;
    }
    if (!PyxStrCaseEq(Token, "64"))
    {
        PyxError(File, Number, "Unsupported $BITS value (expected 64)", Token);

        return false;
    }

    return true;
}

//reads section name
// change current section
static bool PyxReadSection(
    const char *File,
    int Number,
    const char **Cursor,
    PyxSection *Section
){
    char Token[PYX_TOKEN_LEN];

    if (!PyxNextToken(Cursor, Token))
    {
        PyxError(File, Number, "Expected a section name after $SECTION", NULL);

        return false;
    }
    if (!PyxFindSection(Token, Section))
    {
        PyxError(File, Number, "Unsupported section", Token);

        return false;
    }

    return true;
}

static bool PyxParseLine(
    const char *File,
    char *Line,
    int Number,
    PyxSection *Section,
    PyxImage *Sections
){
    const char *Cursor = Line;

    //const PyxInstruction *Instruction;
    char Token[PYX_TOKEN_LEN];
    char *Colon;

    while (true)
    {
        if (!PyxNextToken(&Cursor, Token))
        {
            return true; //empty line
        }

        //$BITS normaly changes the bits, but we just have 64
        // but i want to have it >:3
        if (PyxStrCaseEq(Token, "$BITS"))
        {
            if (!PyxReadBits(File, Number, &Cursor))
            {
                return false;
            }

            continue;
        }

        //$SECTION changes where the next line/s go
        if (PyxStrCaseEq(Token, "$SECTION"))
        {
            if (!PyxReadSection(File, Number, &Cursor, Section))
            {
                return false;
            }

            continue;
        }

        Colon = strchr(Token, ':');

        if (Colon == NULL)
        {
            // rest of the line is still operand text
            return PyxProcessInstruction(
                File,
                Number,
                Token,
                Cursor,
                &Sections[*Section]
            );
        }
    }
}

//reads each line and saves labels and offset inside the section
static bool PyxCollectLine(
    const char *File,
    char *Line,
    int Number,
    PyxSection *Section,
    size_t *Sizes
){
    const char *Cursor = Line;
    char Token[PYX_TOKEN_LEN];
    char *Colon;
    size_t InstrSize;

    while (true)
    {
        if (!PyxNextToken(&Cursor, Token))
        {
            return true; //empty line
        }

        //$BITS normaly changes the bits, but we just have 64
        // but i want to have it >:3
        if (PyxStrCaseEq(Token, "$BITS"))
        {
            if (!PyxReadBits(File, Number, &Cursor))
            {
                return false;
            }

            continue;
        }

        //$SECTION changes where the next line/s go
        if (PyxStrCaseEq(Token, "$SECTION"))
        {
            if (!PyxReadSection(File, Number, &Cursor, Section))
            {
                return false;
            }

            continue;
        }

        Colon = strchr(Token, ':');

        if (Colon == NULL)
        {
            // no colon == instruction
            // adds its byte size to current section
            if (!PyxInstructionSize(Token, &InstrSize))
            {
                PyxError(File, Number, "Unknown instruction", Token);

                return false;
            }

            Sizes[*Section] += InstrSize;

            return true;
        }

        if (Colon[1] != '\0')
        {
            //text between name and end of token
            PyxError(File, Number, "Malformed label definition", Token);

            return false;
        }

        //removes the colon
        *Colon = '\0';

        // then checks the name
        if (!PyxLabelNameOk(Token))
        {
            PyxError(File, Number, "Invalid label name", Token);

            return false;
        }

        if (!PyxLabelAdd(
                File,
                Number,
                Token,
                *Section,
                Sizes[*Section]
            )
        ){
            return false;
        }
    }
}

//gets labels and section sizes
static bool PyxCollectLabels(
    const char *Path,
    PyxSection *Section,
    size_t *Sizes
){
    FILE *Input;
    char Line[PYX_LINE_LEN];
    char *Comment;
    int Number = 0;

    Input = fopen(Path, "r");

    if (Input == NULL)
    {
        fprintf(stderr, "::  error: cannot open '%s'\n", Path);

        return false;
    }

    //no section means text/code
    *Section = PyxSectionText;

    //comments
    while (fgets(Line, sizeof(Line), Input) != NULL)
    {
        Number++;
        Comment = strchr(Line, COMMENTS);

        if (Comment != NULL)
        {
            *Comment = '\0';
        }
        if (!PyxCollectLine(Path, Line, Number, Section, Sizes))
        {
            fclose(Input);

            return false;
        }
    }

    fclose(Input);

    return true;
}

bool PyxParseFile(
    const char *Path,
    PyxImage *Image
){
    FILE *Input;
    char Line[PYX_LINE_LEN];
    char *Comment;
    int Number;
    PyxSection Section;
    size_t Sizes[PyxSectionCount];
    size_t Bases[PyxSectionCount];
    size_t Address;
    PyxImage Sections[PyxSectionCount];
    size_t Index;
    bool Ok = true;

    PyxLabelsReset();

    for (Index = 0; Index < PyxSectionCount; Index++)
    {
        PyxImageInit(&Sections[Index]);
        Sizes[Index] = 0;
    }

    if (!PyxCollectLabels(Path, &Section, Sizes))
    {
        Ok = false;
    }

    //calc address of every section
    if (Ok)
    {
        Address = 0;

        for (Index = 0; Index < PyxSectionCount; Index++)
        {
            Bases[Index] = Address;
            Address += Sizes[Index];
        }

        PyxLabelsApplyBases(Bases);
    }
    if (Ok)
    {
        Input = fopen(Path, "r");

        if (Input == NULL)
        {
            fprintf(stderr, "::  error: cannot open '%s'\n", Path);

            Ok = false;
        }
    }
    if (Ok)
    {
        Number = 0;
        Section = PyxSectionText;

        while (fgets(Line, sizeof(Line), Input) != NULL)
        {
            Number++;
            Comment = strchr(Line, COMMENTS); //lol thats why comments didnt work anymore :sob:

            if (Comment != NULL)
            {
                *Comment = '\0';
            }
            if (!PyxParseLine(Path, Line, Number, &Section, Sections))
            {
                Ok = false;
                break;
            }
        }

        fclose(Input);
    }

    //skips ndata
    if (Ok)
    {
        for (Index = 0; Index < PyxSectionCount; Index++)
        {
            if (Index == PyxSectionNdata)
            {
                continue;
            }

            if (!PyxImageAppendImage(Image, &Sections[Index]))
            {
                Ok = false;
                break;
            }
        }
    }

    for (Index = 0; Index < PyxSectionCount; Index++)
    {
        PyxImageFree(&Sections[Index]);
    }

    return Ok;
}
