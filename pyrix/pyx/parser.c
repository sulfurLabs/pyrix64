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

static bool PyxParseLine(const char *File, char *Line, int Number, PyxImage *Image)
{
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

        Colon = strchr(Token, ':');

        if (Colon == NULL)
        {
            // rest of the line is still operand text
            return PyxProcessInstruction(File, Number, Token, Cursor, Image);
        }
    }
}

//reads each line and saves labels and byte address
static bool PyxCollectLine(const char *File, char *Line, int Number, size_t *Address)
{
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

        Colon = strchr(Token, ':');

        if (Colon == NULL)
        {
            // no colon == instruction
            // adds its byte size
            if (!PyxInstructionSize(Token, &InstrSize))
            {
                PyxError(File, Number, "Unknown instruction", Token);

                return false;
            }

            *Address += InstrSize;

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

        if (!PyxLabelAdd(File, Number, Token, *Address))
        {
            return false;
        }
    }
}

//gets labels and byte addresses
static bool PyxCollectLabels(
    const char *Path,
    size_t *Address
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

    //comments
    while (fgets(Line, sizeof(Line), Input) != NULL)
    {
        Number++;
        Comment = strchr(Line, COMMENTS);

        if (Comment != NULL)
        {
            *Comment = '\0';
        }
        if (!PyxCollectLine(Path, Line, Number, Address))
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
    int Number = 0;
    size_t Address = 0;

    PyxLabelsReset();

    if (!PyxCollectLabels(Path, &Address))
    {
        return false;
    }

    Input = fopen(Path, "r");

    if (Input == NULL)
    {
        fprintf(stderr, "::  error: cannot open '%s'\n", Path);

        return false;
    }

    while (fgets(Line, sizeof(Line), Input) != NULL)
    {
        Number++;
        Comment = strchr(Line, COMMENTS); //lol thats why comments didnt work anymore :sob:

        if (Comment != NULL)
        {
            *Comment = '\0';
        }
        if (!PyxParseLine(Path, Line, Number, Image))
        {
            fclose(Input);

            return false;
        }
    }

    fclose(Input);

    return true;
}
