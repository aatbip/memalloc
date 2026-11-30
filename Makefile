CC = gcc
CC_FLAGS = -Wall -O2 -o

build/memalloc.o: memalloc.c memalloc.h
	${CC} -c $< ${CC_FLAGS} $@

build/test.o: tests/$(test_file).c
	${CC} -c $< ${CC_FLAGS} $@

CC_TSAN_FLAGS = -O1 -g -fsanitize=thread,undefined -pthread -o
build/memalloc_tsan: build/memalloc.o build/test.o
	${CC} $^ ${CC_TSAN_FLAGS} $@

run_tsan: build/memalloc_tsan
	@echo "======================" 
	./$^

CC_ASAN_FLAGS = -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -o
build/memalloc_asan: build/memalloc.o build/test.o
	${CC} $^ ${CC_ASAN_FLAGS} $@

run_asan: build/memalloc_asan
	@echo "======================" 
	./$^

CC_DEBUG_FLAGS = -g -O0 -o
build/memalloc_gdb: build/memalloc.o build/test.o
	${CC} $^ ${CC_DEBUG_FLAGS} $@

run_gdb: build/memalloc_gdb
	@echo "======================" 
	gdb ./$^

tests/out: build/memalloc.o build/test.o
	${CC} $^ ${CC_FLAGS} $@

run_test: tests/out
	@echo "======Running Test...=========" 
	./$^
