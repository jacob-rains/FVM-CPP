DEBUG = 0

include ../mk/CPlusPlus.mk

INC_DIR := ../include
BIN_DIR := ../bin
OUT_DIR := ./bin

LIB_EXT := $(SLIB_EXT)

# All libraries in BIN_DIR with .a extension
LIBS := $(wildcard $(BIN_DIR)/*$(LIB_EXT))
# Converts "libfoo.a" to "foo"
LIBNAMES := $(LIBS:$(BIN_DIR)/lib%$(LIB_EXT)=%)

TEST_HEADERS := $(wildcard test*$(HEADER_EXT))
TEST_SRCS := $(wildcard test*$(SRC_EXT))
TESTS := $(TEST_SRCS:%$(SRC_EXT)=$(OUT_DIR)/%)

PYTHON_TESTS := tests.py

CLEAN_TARGETS := $(TESTS)

all: $(TESTS) run
.PHONY:

$(TESTS): $(OUT_DIR)/%: %.cpp $(LIBS) $(TEST_HEADERS)
	@make makedirs
	$(CXX) $(CXXFLAGS) $< -o $@ \
	-I$(INC_DIR) -L$(BIN_DIR) $(addprefix -l,$(LIBNAMES))

clean:
	rm -f $(CLEAN_TARGETS)
.PHONY: clean

dmsg:
	$(info $(TESTS))
.PHONY: dmsg

makedirs:
	@mkdir -p $(OUT_DIR)
.PHONY: makedirs

run:
	$(foreach test,$(TESTS),$(test);)
.PHONY: run

testpy pytest:
	$(PYTHON) $(PYTHON_TESTS)
.PHONY: testpy pytest