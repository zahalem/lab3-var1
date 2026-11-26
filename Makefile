main.exe:main.o operations.o sort.o
	gcc main.o operations.o sort.o -o main.exe
main.o:main.c operations.h sort.h
	gcc -c main.c -o main.o 
operations.o:operations.c operations.h
	gcc -c operations.c -o operations.o 
sort.o:sort.c operations.h sort.h
	gcc -c sort.c -o sort.o
.PHONY: lab3
lab3: main.exe