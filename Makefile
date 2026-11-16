CXX = c++
CC = cc
CPPFLAGS += -Iinclude
CXXFLAGS ?= -std=c++11 -Wall -Wextra
CFLAGS ?= -Wall -Wextra

SOURCES := $(wildcard src/*.cpp)
OBJECTS := $(patsubst src/%.cpp,build/%.o,$(SOURCES))
DEPS := $(OBJECTS:.o=.d)

.PHONY: all clean

all: build/compilateur build/msm

build/compilateur: $(OBJECTS)
	$(CXX) $(LDFLAGS) -o $@ $(OBJECTS) $(LDLIBS)

build/%.o: src/%.cpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

build/msm: msm/msm.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ $< $(LDLIBS)

build:
	mkdir -p $@

clean:
	$(RM) -r build

-include $(DEPS)
