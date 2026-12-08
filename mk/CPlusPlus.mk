# CPlusPlus.mk: Defines useful macros for use in other Makefiles
#
# Copyright (C) 2026  Jacob Rains
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU Affero General Public License as published
# by the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU Affero General Public License for more details.
#
# You should have received a copy of the GNU Affero General Public License
# along with this program.  If not, see <https://www.gnu.org/licenses/>.
# C++ Compiler + flags
CXX := g++
ifeq ($(DEBUG),1)
	CXXFLAGS = -Wall -Wextra -ggdb
else
	CXXFLAGS = -Wall -Wextra -O3
endif

# Archiver + flags
AR := ar
ARFLAGS := -rcs

# Extension names
SRC_EXT := .cpp
HEADER_EXT := .hpp
OBJ_EXT := .o
SLIB_EXT := .a
DLIB_EXT := .so

# Python executable
PYTHON := $(shell which python)

# Escape characters
COMMA := ,
