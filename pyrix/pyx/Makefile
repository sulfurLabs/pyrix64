#
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Copyright (C) 2026 sulfurLabs
#
# PROJECT: pyrix64
# FILE: Makefile
# DESC.: Makefile
#
# This file is part of pyrix64.
#
# pyrix64 is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# pyrix64 is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
#
# See the LICENSE file for the full license text.
# You can also find the GPL-3.0 license at:
# https://www.gnu.org/licenses/gpl-3.0.html
#

include ../../common.mk

TARGET := $(BUILD_DIR)/pyx/pyx
SOURCES := \
	main.c \
	parser.c \
	instr.c \
	operand.c \
	label.c \
	error.c \
	instr/formats.c \
	instr/add.c \
	instr/sub.c \
	instr/mov.c \
	instr/nop.c \
	instr/halt.c \
	instr/movi.c \
	instr/dq.c \
	instr/memory.c \
	instr/and.c \
	instr/or.c \
	instr/jump.c \
	instr/branch.c \
	format/bin.c

CPPFLAGS += -I$(ROOT_DIR)/pyrix/pyx

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)
