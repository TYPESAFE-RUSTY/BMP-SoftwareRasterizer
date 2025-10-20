all : compile_debug run_debug

compile_debug : 
	cmake -D CMAKE_CXX_COMPILER=clang++ -G Ninja -B build/ -S . & cd build & Ninja

run_debug : 
	./build/main.exe