# Build:  make            (OpenMP on)
#         make OPENMP=0   (serial build)
# Tests:  make test [OPENMP=0]
OPENMP   ?= 1
CXXFLAGS ?= -O2 -g
CXXFLAGS += -std=c++17 -Wall -Wextra -Wpedantic -Iinclude
ifeq ($(OPENMP),1)
  CXXFLAGS += -fopenmp
  LDFLAGS  += -fopenmp
  BUILD    := build/omp
else
  BUILD    := build/serial
endif

LIB_SRC  := $(filter-out src/main.cpp,$(wildcard src/*.cpp))
LIB_OBJ  := $(LIB_SRC:%.cpp=$(BUILD)/%.o)
TEST_OBJ := $(patsubst %.cpp,$(BUILD)/%.o,$(wildcard tests/*.cpp))

all: $(BUILD)/hpnc

$(BUILD)/hpnc: $(BUILD)/src/main.o $(LIB_OBJ)
	$(CXX) $(LDFLAGS) -o $@ $^

$(BUILD)/run_tests: $(TEST_OBJ) $(LIB_OBJ)
	$(CXX) $(LDFLAGS) -o $@ $^

$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

test: $(BUILD)/run_tests
	./$(BUILD)/run_tests

clean:
	rm -rf build

-include $(wildcard $(BUILD)/*/*.d)
.PHONY: all test clean
