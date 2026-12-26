CXX ?= c++
CXXFLAGS ?= -O3
OPTIONS := -std=c++17 -Wall -Wextra -Iinclude
HEADERS := $(wildcard include/*.h)
EMBREE_LIBS ?= -lembree4

.PHONY: all demo test embree clean
all: build/orrery
build:
	mkdir -p build
build/orrery: examples/orrery.cpp $(HEADERS) | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(OPTIONS) $< -o $@
demo: build/orrery
	./build/orrery 1280 14 > build/demo.ppm
test: build/orrery
	python3 tests/test.py ./build/orrery
embree: build/orrery-embree
build/orrery-embree: examples/orrery.cpp $(HEADERS) | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(OPTIONS) -DUSE_EMBREE $< -o $@ $(EMBREE_LIBS)
clean:
	rm -f build/orrery build/orrery-embree build/demo.ppm
