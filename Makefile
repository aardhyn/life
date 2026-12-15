#!make

.PHONY: build install run valgrind clean

ifeq ($(OS),Windows_NT)
	# force CLI build instead of Visual Studio solution.
    CMAKE_ARGS = -DCMAKE_EXPORT_COMPILE_COMMANDS=1 -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ -G "Ninja"
else
	CMAKE_ARGS =
endif

build: src
	cmake -DCMAKE_EXPORT_COMPILE_COMMANDS=1 -S . -B build $(CMAKE_ARGS) \
	&& cmake --build build

install: vendor
	git submodule update --init --recursive;

run: src
	make \
	&& clear \
	&& ./build/life;

valgrind: src
	valgrind --leak-check=yes ./build/life;

clean: src
	rm -rf build/*;
