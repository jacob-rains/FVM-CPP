DEBUG = 0

include ../mk/CPlusPlus.mk

INC_DIR := ../include
BIN_DIR := ../bin
OUT_DIR := ./bin

# All libraries in BIN_DIR with .so extension
LIBS := $(wildcard $(BIN_DIR)/*$(DLIB_EXT))
# Converts "libfoo.so" to "foo"
LIBNAMES := $(LIBS:$(BIN_DIR)/lib%$(DLIB_EXT)=%)

TEST_HEADERS := $(wildcard test*$(HEADER_EXT))
TEST_SRCS := $(wildcard test*$(SRC_EXT))
TESTS := $(TEST_SRCS:%$(SRC_EXT)=$(OUT_DIR)/%)

PYTHON_TESTS := tests.py

CLEAN_TARGETS := $(TESTS)

all: $(TESTS) run
.PHONY:

$(TESTS): $(OUT_DIR)/%: %.cpp $(LIBS) $(TEST_HEADERS)
	$(CXX) $(CXXFLAGS) $< -o $@ \
	-I$(INC_DIR) -L$(BIN_DIR) $(addprefix -l,$(LIBNAMES))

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