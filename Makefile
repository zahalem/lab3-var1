.PHONY: all
all: main.exe
main.exe:main.o operations.o parse.o sort.o timing.o
	gcc main.o operations.o parse.o sort.o timing.o -o main.exe
main.o:main.c
	gcc -c main.c -o main.o 
operations.o:operations.c
	gcc -c operations.c -o operations.o 
parse.o:parse.c
	gcc -c parse.c -o parse.o
sort.o:sort.c
	gcc -c sort.c -o sort.o
timing.o:timing.c
	gcc -c timing.c -o timing.o
