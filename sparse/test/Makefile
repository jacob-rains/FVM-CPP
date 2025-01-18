DEBUG = 0

include ../../mk/CPlusPlus.mk

INC_DIR := ../include ../../include
BIN_DIR := ../bin
OUT_DIR := ./bin

LIB_EXT := $(SLIB_EXT)

# All libraries in BIN_DIR with .a extension
LIBS := $(wildcard $(BIN_DIR)/*$(LIB_EXT))
# Converts "libfoo.a" to "foo"
LIBNAMES := $(LIBS:$(BIN_DIR)/lib%$(LIB_EXT)=%)

HEADERS := $(wildcard $(addsuffix /*$(HEADER_EXT),$(INC_DIR)))
TEST_HEADERS := $(wildcard test*$(HEADER_EXT))
TEST_SRCS := $(wildcard test*$(SRC_EXT))
TESTS := $(TEST_SRCS:%$(SRC_EXT)=$(OUT_DIR)/%)

CLEAN_TARGETS := $(TESTS)

all: $(TESTS) run
.PHONY:

$(TESTS): $(OUT_DIR)/%: %.cpp makedirs $(LIBS) $(TEST_HEADERS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $< -o $@ \
	$(addprefix -I,$(INC_DIR)) -L$(BIN_DIR) $(addprefix -l,$(LIBNAMES))

clean:
	rm -f $(CLEAN_TARGETS)
.PHONY: clean

dmsg:
	$(info $(HEADERS))
.PHONY: dmsg

makedirs:
	@mkdir -p $(OUT_DIR)
.PHONY: makedirs

run:
	$(foreach test,$(TESTS),$(test);)
.PHONY: run