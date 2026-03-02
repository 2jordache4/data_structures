#############################################################################
# File name:  Makefile
# Author:     jordan cousineau
# Date:       november 10, 2022
# Class:      CS300
# Assignment: Airport / queue
# Purpose:    Makefile for queue
#############################################################################

CFLAGS=-g -Wall
VALGRIND_FLAGS=-v --leak-check=yes --track-origins=yes --leak-check=full --show-leak-kinds=all
ENSRIPT_FLAGS=-C -T 2 -p - -M Letter --color -fCourier8
TARGETS=bin/htdriver bin/invoice

all: bin ${TARGETS}

.PHONY: ../ListADT/bin/list.o ../PriorityQueueADT/bin/pqueue.o

../ListADT/bin/list.o:
	cd ../ListADT; make bin/list.o

../PriorityQueueADT/bin/pqueue.o:
	cd ../PriorityQueueADT; make bin/pqueue.o

bin:
	mkdir -p bin

bin/ht.o: src/ht.c include/ht.h ../ListADT/include/list.h
	gcc ${CFLAGS} -c src/ht.c -o bin/ht.o

bin/htdriver: bin bin/htdriver.o bin/ht.o ../ListADT/bin/list.o
	gcc -o bin/htdriver ${CFLAGS} bin/htdriver.o bin/ht.o ../ListADT/bin/list.o

bin/htdriver.o: src/htdriver.c include/ht.h ../ListADT/include/list.h
	gcc -c -o bin/htdriver.o ${CFLAGS}  src/htdriver.c

bin/invoice: bin bin/invoice.o bin/ht.o ../ListADT/bin/list.o
	gcc -o bin/invoice ${CFLAGS} bin/invoice.o bin/ht.o ../ListADT/bin/list.o

bin/invoice.o: src/invoice.c include/ht.h ../ListADT/include/list.h
	gcc -c -o bin/invoice.o ${CFLAGS}  src/invoice.c

valgrindHT: bin/htdriver
	valgrind ${VALGRIND_FLAGS} bin/htdriver

valgrindIV: bin/invoice
	valgrind ${VALGRIND_FLAGS} bin/invoice

printAll:
	enscript ${ENSRIPT_FLAGS} -Emakefile  Makefile  | ps2pdf - bin/Makefile.pdf
	enscript ${ENSRIPT_FLAGS}	-Ec src/ht.c  | ps2pdf - bin/ht.pdf
	enscript ${ENSRIPT_FLAGS} -Ec src/htdriver.c  | ps2pdf - bin/htdriver.pdf
	enscript ${ENSRIPT_FLAGS} -Ec src/invoice.c  | ps2pdf - bin/invoice.pdf
	pdfunite bin/invoice.pdf bin/ht.pdf bin/htdriver.pdf bin/Makefile.pdf bin/${USER}_htADT.pdf
	@echo
	@echo File produced: bin/${USER}_.pdf
	@echo
	@ls -l bin/${USER}_htADT.pdf
	@echo

clean:
	rm -f ${TARGETS} bin/*.o bin/*.pdf