/*
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Copyright (C) 2026 sulfurLabs
 *
 * PROJECT: pyrix64 - pyx
 * FILE: cfg.h
 * DESC.: pyx assembler config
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

#ifndef pyx64CfgH
#define pyx64CfgH 1

// supermajor release
// major release
// release
//              sm.m.r
#define PYXVER "v0.0.2"
#define COMPILINGSTAT 1 // status of what is compiled (info)

#define PYX_LINE_LEN 1024
#define PYX_TOKEN_LEN 32
#define PYX_OPERAND_COUNT 3

#define COMMENTS '#'

//labels
#define PYX_MAX_LABELS 512 //should be enough?

//TODO:
// if we get 64bit instrs later
// change address calculations
#define PYX_INSTR_SIZE 4

#endif /*pyx64CfgH*/
