all : compile_debug run_debug

compile_debug : 
	cmake -D CMAKE_CXX_COMPILER=clang++ -D CMAKE_LINKER_TYPE=LLD -G Ninja -B out/ -S . & cd out & Ninja

run_debug : 
	./out/main.exe