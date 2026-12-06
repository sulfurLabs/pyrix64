/*
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Copyright (C) 2026 sulfurLabs
 *
 * PROJECT: pyrix64 - pyx
 * FILE: formats.c
 * DESC.: instruction format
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

#include "instr/formats.h"

// this file is a library for the register
// fromats, and instructions use them then

//  31-24 | 23-19 | 18-14 | 13-9
// opcode |  rd   |  rs1  |  rs2
static uint32_t PyxEncodeRegisterFormat(uint32_t Opcode, int Rd, int Rs1, int Rs2)
{
    return (
        (Opcode << 24) |
        ((uint32_t)Rd << 19) |
        ((uint32_t)Rs1 << 14) |
        ((uint32_t)Rs2 << 9)
    );
}

// 31-24  | 23-19 | 18-0
// opcode |  rd   | signed immediate
static uint32_t PyxEncodeImmediateFormat(uint32_t Opcode, int Rd, long Imm)
{
    return (
        (Opcode << 24) |
        ((uint32_t)Rd << 19) |
        ((uint32_t)Imm & ((1 << PYX_IMM_BITS) - 1))
    );
}

// 31-24  |
// opcode |
static uint32_t PyxEncodeNoneFormat(uint32_t Opcode)
{
    return (Opcode << 24);
}

// 31-24  |       | 13-0
// opcode |       | absolute address
static uint32_t PyxEncodeAddressFormat(uint32_t Opcode, size_t Address)
{
    return (
        (Opcode << 24) |
        ((uint32_t)Address & PYX_ADDR_MAX)
    );
}

// 31-24  | 23-19 | 13-0
// opcode |  reg  | absolute address
static uint32_t PyxEncodeRegisterAddressFormat(
    uint32_t Opcode,
    int Register,
    size_t Address
){
    return (
        (Opcode << 24) |
        ((uint32_t)Register << 19) |
        ((uint32_t)Address & PYX_ADDR_MAX)
    );
}

static bool PyxParseRegisterOperands(
    const char *File,
    int Number,
    const char **Cursor,
    int *Registers,
    int Count,
    const char *Expected
){
    char Token[PYX_TOKEN_LEN];
    int Index;

    for (Index = 0; Index < Count; Index++)
    {
        if (!PyxNextToken(Cursor, Token))
        {
            PyxError(File, Number, Expected, NULL);

            return false;
        }

        Registers[Index] = PyxParseRegister(Token);

        if (Registers[Index] < 0)
        {
            PyxError(File, Number, "Invalid register", Token);

            return false;
        }
    }

    return true;
}

//formats

// just opcode
bool PyxFormatNone(
    const char *File,
    int Number,
    const char *Mnemonic,
    const char *Operands,
    uint32_t Opcode,
    PyxImage *Image
){
    char Token[PYX_TOKEN_LEN];
    const char *Cursor = Operands;

    // no operand allowed
    if (PyxNextToken(&Cursor, Token))
    {
        PyxError(File, Number, "Expected no operands ", Token);

        return false;
    }

    if (
        !PyxImageAppendWord
        (
            Image,
            PyxEncodeNoneFormat(Opcode)
        )
    ) return false;

    #if COMPILINGSTAT == 1
        printf(
            "::  info: Parsed %s\n",
            Mnemonic
        );
    #endif

    return true;
}

bool PyxFormatRegisters3(
    const char *File,
    int Number,
    const char *Mnemonic,
    const char *Operands,
    uint32_t Opcode,
    PyxImage *Image
){
    int Registers[3];
    char Token[PYX_TOKEN_LEN];
    const char *Cursor = Operands;

    if (!PyxParseRegisterOperands(File, Number, &Cursor, Registers, 3, "Expected exactly three register operands"))
    {
        return false;
    }

    if (PyxNextToken(&Cursor, Token))
    {
        PyxError(File, Number, "Expected exactly three register operands", NULL);

        return false;
    }

    if (!PyxImageAppendWord(
            Image,
            PyxEncodeRegisterFormat(
                Opcode,
                Registers[0],
                Registers[1],
                Registers[2]
            )
        )
    ) return false;

    #if COMPILINGSTAT == 1
        printf(
            "::  info: Parsed %s: rd=r%d, rs1=r%d, rs2=r%d\n",
            Mnemonic,
            Registers[0],
            Registers[1],
            Registers[2]
        );
    #endif

    return true;
}

bool PyxFormatRegisters2(
    const char *File,
    int Number,
    const char *Mnemonic,
    const char *Operands,
    uint32_t Opcode,
    PyxImage *Image
){
    int Registers[2];
    char Token[PYX_TOKEN_LEN];
    const char *Cursor = Operands;

    if (!PyxParseRegisterOperands(File, Number, &Cursor, Registers, 2, "Expected a register and source operand"))
    {
        return false;
    }

    if (PyxNextToken(&Cursor, Token))
    {
        PyxError(File, Number, "Expected exactly two register operands", NULL);

        return false;
    }

    if (!PyxImageAppendWord(
            Image,
            PyxEncodeRegisterFormat(
                Opcode,
                Registers[0],
                Registers[1],
                0
            )
        )
    ) return false;

    #if COMPILINGSTAT == 1
        printf(
            "::  info: Parsed %s: rd=r%d, rs=r%d\n",
            Mnemonic,
            Registers[0],
            Registers[1]
        );
    #endif

    return true;
}

bool PyxFormatImmediate(
    const char *File,
    int Number,
    const char *Mnemonic,
    const char *Operands,
    uint32_t Opcode,
    PyxImage *Image
){
    char Token[PYX_TOKEN_LEN];
    char *End;
    const char *Cursor = Operands;
    int Rd;
    long Value;

    //destination register
    if (!PyxNextToken(&Cursor, Token))
    {
        PyxError(File, Number, "Expected a register operand", NULL);

        return false;
    }

    Rd = PyxParseRegister(Token);

    if (Rd < 0)
    {
        PyxError(File, Number, "Invalid register", Token);

        return false;
    }

    //immediate value
    if (!PyxNextToken(&Cursor, Token))
    {
        PyxError(File, Number, "Expected an immediate operand", NULL);

        return false;
    }

    Value = strtol(Token, &End, 10);

    if (
        End == Token        ||
        *End != '\0'        ||
        Value < PYX_IMM_MIN ||
        Value > PYX_IMM_MAX
    ){
        PyxError(File, Number, "Invalid immediate", Token);

        return false;
    }

    if (PyxNextToken(&Cursor, Token))
    {
        PyxError(File, Number, "Expected exactly register and immediate operands", NULL);

        return false;
    }

    if (
        !PyxImageAppendWord
        (
            Image,
            PyxEncodeImmediateFormat(Opcode, Rd, Value)
        )
    ) return false;

    #if COMPILINGSTAT == 1
        printf(
            "::  info: Parsed %s: rd=r%d, imm=%ld\n",
            Mnemonic,
            Rd,
            Value
        );
    #endif

    return true;
}

// reads the label and replaces it with its address
bool PyxFormatLabel(
    const char *File,
    int Number,
    const char *Mnemonic,
    const char *Operands,
    uint32_t Opcode,
    PyxImage *Image
){
    char Token[PYX_TOKEN_LEN];
    const char *Cursor = Operands;
    size_t Address;

    //the label
    if (!PyxNextToken(&Cursor, Token))
    {
        PyxError(File, Number, "Expected a label operand", NULL);

        return false;
    }

    if (!PyxLabelFind(Token, &Address))
    {
        PyxError(File, Number, "Unknown label", Token);

        return false;
    }

    if (Address > PYX_ADDR_MAX)
    {
        PyxError(File, Number, "Label address out of range", Token);

        return false;
    }

    //no other operands
    if (PyxNextToken(&Cursor, Token))
    {
        PyxError(File, Number, "Expected exactly one label operand", Token);

        return false;
    }

    if (
        !PyxImageAppendWord
        (
            Image,
            PyxEncodeAddressFormat(Opcode, Address)
        )
    ) return false;

    #if COMPILINGSTAT == 1
        printf(
            "::  info: Parsed %s: label=0x%zX\n",
            Mnemonic,
            Address
        );
    #endif

    return true;
}

//readr register from memory label
bool PyxFormatRegisterLabel(
    const char *File,
    int Number,
    const char *Mnemonic,
    const char *Operands,
    uint32_t Opcode,
    PyxImage *Image
){
    char Token[PYX_TOKEN_LEN];
    const char *Cursor = Operands;
    int Register;
    size_t Address;

    //register
    if (!PyxNextToken(&Cursor, Token))
    {
        PyxError(File, Number, "Expected a register operand", NULL);

        return false;
    }

    Register = PyxParseRegister(Token);

    if (Register < 0)
    {
        PyxError(File, Number, "Invalid register", Token);

        return false;
    }

    //memory label
    if (!PyxNextToken(&Cursor, Token))
    {
        PyxError(File, Number, "Expected a label operand", NULL);

        return false;
    }

    if (!PyxLabelFind(Token, &Address))
    {
        PyxError(File, Number, "Unknown label", Token);

        return false;
    }
    if (Address > PYX_ADDR_MAX)
    {
        PyxError(File, Number, "Label address out of range", Token);

        return false;
    }

    //no other operands
    if (PyxNextToken(&Cursor, Token))
    {
        PyxError(File, Number, "Expected exactly two operands", Token);

        return false;
    }

    if (
        !PyxImageAppendWord
        (
            Image,
            PyxEncodeRegisterAddressFormat(Opcode, Register, Address)
        )
    ) return false;

    #if COMPILINGSTAT == 1
        printf(
            "::  info: Parsed %s: r%d label=0x%zX\n",
            Mnemonic,
            Register,
            Address
        );
    #endif

    return true;
}

//reads two registers and a branch target label
bool PyxFormatBranch(
    const char *File,
    int Number,
    const char *Mnemonic,
    const char *Operands,
    uint32_t Opcode,
    PyxImage *Image
){
    char Token[PYX_TOKEN_LEN];
    const char *Cursor = Operands;
    int Rs1;
    int Rs2;
    size_t Address;
    uint32_t Word;

    //first register
    if (!PyxNextToken(&Cursor, Token))
    {
        PyxError(File, Number, "Expected first register operand", NULL);

        return false;
    }

    Rs1 = PyxParseRegister(Token);

    if (Rs1 < 0)
    {
        PyxError(File, Number, "Invalid register operand", Token);

        return false;
    }

    //second register
    if (!PyxNextToken(&Cursor, Token))
    {
        PyxError(File, Number, "Expected second register operand", NULL);

        return false;
    }

    Rs2 = PyxParseRegister(Token);

    if (Rs2 < 0)
    {
        PyxError(File, Number, "Invalid register operand", Token);

        return false;
    }

    //targeted label
    if (!PyxNextToken(&Cursor, Token))
    {
        PyxError(File, Number, "Expected a label operand", NULL);

        return false;
    }

    if (!PyxLabelFind(Token, &Address))
    {
        PyxError(File, Number, "Unknown label", Token);

        return false;
    }

    if (Address > UINT32_MAX)
    {
        PyxError(File, Number, "Label address out of range", Token);

        return false;
    }

    //no other operands
    if (PyxNextToken(&Cursor, Token))
    {
        PyxError(File, Number, "Expected exactly three operands", Token);

        return false;
    }

    // rd is unused 0 for conditional branches
    Word =
        ((Opcode & 0xFFu) << 24)         |
        (((uint32_t)Rs1 & 0x1Fu) << 14)  |
        (((uint32_t)Rs2 & 0x1Fu) << 9
    );

    if (!PyxImageAppendWord(Image, Word))
    {
        return false;
    }
    if (!PyxImageAppendWord(Image, (uint32_t)Address))
    {
        return false;
    }

    #if COMPILINGSTAT == 1
        printf(
            "::  info: Parsed %s: rs1=r%d rs2=r%d label=0x%zX\n",
            Mnemonic,
            Rs1,
            Rs2,
            Address
        );
    #endif

    return true;
}
