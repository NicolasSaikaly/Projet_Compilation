CXX = g++
CXXFLAGS = -Wall -Wextra -Iinclude -MMD -MP
SRC = $(wildcard src/*.cpp)
OBJ = $(SRC:src/%.cpp=build/%.o)

compilateur: $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ)

build/%.o: src/%.cpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf build compilateur out.txt

# La machine virtuelle est recompilee sur la machine locale si necessaire.
.PHONY: clean test msm-build
msm-build:
	$(MAKE) -C msm

test: compilateur msm-build
	./test.sh
	R=tests/perso ./test.sh
	./test_erreurs.sh

-include $(OBJ:.o=.d)
