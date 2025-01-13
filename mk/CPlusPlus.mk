# C++ Compiler + flags
CXX := g++
ifeq ($(DEBUG),1)
	CXXFLAGS = -Wall -Wextra -O3
else
	CXXFLAGS = -Wall -Wextra -ggdb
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