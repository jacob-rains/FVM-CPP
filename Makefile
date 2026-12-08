# Makefile: Defines build targets to compile the library and tests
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
DEBUG = 0

include mk/CPlusPlus.mk

# Directory names
INC_DIR := include
SRC_DIR := src
BIN_DIR := bin
OBJ_DIR := obj
LIB_DIR := lib
TEST_DIR := test

# Target names
LIB_NAME := fvm
EXE_NAME := main

LIB_EXT := $(SLIB_EXT)

EXE := $(BIN_DIR)/$(EXE_NAME)
# Converts "foo" to "$(BIN_DIR)/libfoo.a"
LIB := $(LIB_DIR)/lib$(LIB_NAME)$(LIB_EXT)

SRCS := $(wildcard $(SRC_DIR)/*$(SRC_EXT))
HEADERS := $(wildcard $(INC_DIR)/*$(HEADER_EXT)) \
		   $(wildcard $(SRC_DIR)/*$(HEADER_EXT))

OBJS := $(SRCS:$(SRC_DIR)/%$(SRC_EXT)=$(OBJ_DIR)/%$(OBJ_EXT))

CLEAN_TARGETS := $(LIB) $(OBJS) $(EXE) compile_commands.json

build: $(OBJS) $(LIB) $(EXE)
.PHONY: build

all: build test
.PHONY: all

# Build main executable
$(EXE): $(EXE_NAME)$(SRC_EXT) $(LIB)
	$(CXX) $< $(addprefix -I,$(INC_DIR)) $(addprefix -I,$(TEST_DIR)) -l$(LIB_NAME) -L$(LIB_DIR) -o $@

# Build object files
$(OBJS): $(OBJ_DIR)/%$(OBJ_EXT): $(SRC_DIR)/%$(SRC_EXT) $(HEADERS)
	$(CXX) $(CXXFLAGS) -static -c $< -o $@ -I$(INC_DIR) $(addprefix -I,$(EXT_DIR))

# Build library
$(LIB): $(OBJS)
	$(AR) $(ARFLAGS) $@ $(OBJS)

compile_commands.json:
	make allclean
	bear -- make

clean:
	rm -f $(CLEAN_TARGETS)
.PHONY: clean

clean-objs:
	rm -f $(OBJS)
.PHONY: clean-objs

clean-all allclean:
	make -C test clean
	make clean
.PHONY: clean-all allclean

clean-test test-clean cleantest testclean:
	make -C test clean
.PHONY: clean-test test-clean cleantest testclean

dmsg:
	$(info $(CXXFLAGS))
.PHONY: dmsg

re:	clean build
.PHONY: re

re-all:	clean-all all
.PHONY: re-all

re-test retest: build
	make -C test clean
	make -C test all
.PHONY: re-test retest

run:
	@$(EXE) test/inputs/regextest.txt
.PHONY: run

testpy pytest:
	make -C test testpy
.PHONY: testpy pytest

test tests: build
	make -C test all
.PHONY: test tests

sparse:
	make -C sparse
.PHONY: sparse
