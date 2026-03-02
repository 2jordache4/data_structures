#############################################################################
# File name:  Makefile
# Author:     chadd williams
# Date:       Sept 1, 2021
# Class:      CS360
# Assignment: 
# Purpose:    
#############################################################################

CFLAGS=-g -Wall
VALGRIND_FLAGS=-v --leak-check=yes --track-origins=yes --leak-check=full --show-leak-kinds=all
ENSRIPT_FLAGS=-C -T 2 -p - -M Letter --color -fCourier8
TARGETS=bin/listdriverpublic bin/tinyDB

all: bin $(TARGETS)


bin:
	mkdir -p bin

bin/listdriverpublic: bin bin/listdriverpublic.o bin/list.o
	gcc -o bin/listdriverpublic ${CFLAGS} bin/listdriverpublic.o bin/list.o

bin/listdriverpublic.o: src/listdriverpublic.c include/list.h
	gcc -c -o bin/listdriverpublic.o ${CFLAGS} src/listdriverpublic.c

bin/list.o: src/list.c include/list.h
	gcc -c -o bin/list.o ${CFLAGS} src/list.c

bin/tinyDB: bin bin/tinyDB.o bin/list.o
	gcc -o bin/tinyDB ${CFLAGS} bin/tinyDB.o bin/list.o

bin/tinyDB.o: src/tinyDB.c include/list.h
	gcc -c -o bin/tinyDB.o ${CFLAGS} src/tinyDB.c

valgrindTinyDB: bin/tinyDB
	valgrind ${VALGRIND_FLAGS} bin/tinyDB

valgrindDriver: bin/listdriverpublic
	valgrind ${VALGRIND_FLAGS} bin/listdriverpublic

printAll:
	enscript ${ENSRIPT_FLAGS} -Emakefile Makefile | ps2pdf - bin/Makefile.pdf
	enscript ${ENSRIPT_FLAGS} -Ec src/list.c | ps2pdf - bin/list.pdf
	enscript ${ENSRIPT_FLAGS} -Ec src/listdriverpublic.c | ps2pdf - bin/listdriverpublic.pdf
	enscript ${ENSRIPT_FLAGS} -Ec src/tinyDB.c | ps2pdf - bin/tinyDB.pdf
	pdfunite bin/list.pdf bin/listdriverpublic.pdf bin/tinyDB.pdf bin/Makefile.pdf bin/${USER}_list.pdf
	@echo
	@echo File produced: bin/${USER}_list.pdf
	@echo
	@ls -l bin/${USER}_list.pdf
	@echo

clean:
	rm -f bin/main bin/*.o
