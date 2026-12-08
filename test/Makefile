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
