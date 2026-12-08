# Makefile: Defines build targets to compile the tests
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

include ../mk/CPlusPlus.mk

INC_DIR := ../include
LIB_DIR := ../lib
BIN_DIR := ../bin
OUT_DIR := ./bin

LIB_EXT := $(SLIB_EXT)

# All libraries in BIN_DIR with .a extension
LIBS := $(wildcard $(LIB_DIR)/*$(LIB_EXT))
# Converts "libfoo.a" to "foo"
LIBNAMES := $(LIBS:$(LIB_DIR)/lib%$(LIB_EXT)=%)

TEST_HEADERS := $(wildcard test*$(HEADER_EXT))
TEST_SRCS := $(wildcard test*$(SRC_EXT))
TESTS := $(TEST_SRCS:%$(SRC_EXT)=$(OUT_DIR)/%)

PYTHON_TESTS := tests.py

CLEAN_TARGETS := $(TESTS)

all: $(TESTS) run
.PHONY:

$(TESTS): $(OUT_DIR)/%: %.cpp $(LIBS) $(TEST_HEADERS)
	$(CXX) $(CXXFLAGS) $< -o $@ \
	-I$(INC_DIR) -L$(LIB_DIR) $(addprefix -l,$(LIBNAMES))

clean:
	rm -f $(CLEAN_TARGETS)
.PHONY: clean

dmsg:
	$(info $(TESTS))
.PHONY: dmsg

run:
	$(foreach test,$(TESTS),$(test);)
.PHONY: run

testpy pytest:
	$(PYTHON) $(PYTHON_TESTS)
.PHONY: testpy pytest
