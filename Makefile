# Build:  make            (OpenMP on)
#         make OPENMP=0   (serial build)
# Tests:  make test [OPENMP=0]
#         make test SANITIZE=1   (AddressSanitizer + UBSan, separate build dir)
# Extra flags on the command line are kept: make CXXFLAGS="-O3 -Werror"
OPENMP   ?= 1
SANITIZE ?= 0
CXXFLAGS ?= -O2 -g
override CXXFLAGS += -std=c++17 -Wall -Wextra -Wpedantic -Iinclude
ifeq ($(OPENMP),1)
  override CXXFLAGS += -fopenmp
  override LDFLAGS  += -fopenmp
  BUILD    := build/omp
else
  override CXXFLAGS += -Wno-unknown-pragmas   # omp pragmas are ignored in the serial build
  BUILD    := build/serial
endif
ifeq ($(SANITIZE),1)
  # Any sanitizer report aborts the run, so `make test` fails on it.
  SAN := -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer
  override CXXFLAGS += $(SAN)
  override LDFLAGS  += $(SAN)
  BUILD    := $(BUILD)-san
endif

LIB_SRC  := $(filter-out src/main.cpp,$(wildcard src/*.cpp))
LIB_OBJ  := $(LIB_SRC:%.cpp=$(BUILD)/%.o)
TEST_OBJ := $(patsubst %.cpp,$(BUILD)/%.o,$(wildcard tests/*.cpp))

all: $(BUILD)/hpnc

$(BUILD)/hpnc: $(BUILD)/src/main.o $(LIB_OBJ)
	$(CXX) $(LDFLAGS) -o $@ $^

$(BUILD)/run_tests: $(TEST_OBJ) $(LIB_OBJ)
	$(CXX) $(LDFLAGS) -o $@ $^

# The commit is compiled into runinfo.o (reported by `hpnc info`); the stamp
# file changes only when the commit or dirty state does, so builds stay incremental.
GIT_REV := $(shell git describe --always --dirty 2>/dev/null || echo unknown)
$(BUILD)/git_rev: FORCE
	@mkdir -p $(dir $@)
	@echo '$(GIT_REV)' | cmp -s - $@ || echo '$(GIT_REV)' > $@
$(BUILD)/src/runinfo.o: $(BUILD)/git_rev
$(BUILD)/src/runinfo.o: override CXXFLAGS += -DHPNC_GIT_REV='"$(GIT_REV)"'

$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

test: $(BUILD)/run_tests
	./$(BUILD)/run_tests

clean:
	rm -rf build

-include $(wildcard $(BUILD)/*/*.d)
.PHONY: all test clean FORCE
