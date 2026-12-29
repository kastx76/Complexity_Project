CXX      := g++
CXXFLAGS := -std=c++17 -O3 -Wall -Wextra -Isrc

LIB_SRCS := $(wildcard src/core/*.cpp src/module_*/*.cpp)
VPATH    := src tests benchmarks

%: %.cpp $(LIB_SRCS)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $^ -o bin/$@
	@echo "Built -> ./bin/$@"

single:
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(FILE) -o bin/$(basename $(notdir $(FILE)))
	@echo "Built -> ./bin/$(basename $(notdir $(FILE)))"

clean:
	rm -rf bin
