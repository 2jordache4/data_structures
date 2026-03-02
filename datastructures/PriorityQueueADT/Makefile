#############################################################################
# File name:  Makefile
# Author:     jordan cousineau
# Date:       oct 19, 2022
# Class:      CS300
# Assignment: Priority Queue
# Purpose:    Makefile for priority queue
#############################################################################

CFLAGS=-g -Wall
VALGRIND_FLAGS=-v --leak-check=yes --track-origins=yes --leak-check=full --show-leak-kinds=all
ENSRIPT_FLAGS=-C -T 2 -p - -M Letter --color -fCourier8
TARGETS=bin/pqdriverpublic bin/scheduler

all: bin ${TARGETS}

.PHONY: ../ListADT/bin/list.o

../ListADT/bin/list.o:
	cd ../ListADT; make bin/list.o

bin:
	mkdir -p bin

bin/pqueue.o: src/pqueue.c include/pqueue.h ../ListADT/include/list.h
	gcc ${CFLAGS} -c src/pqueue.c -o bin/pqueue.o

bin/pqdriverpublic: bin bin/pqdriverpublic.o bin/pqueue.o ../ListADT/bin/list.o
	gcc -o bin/pqdriverpublic ${CFLAGS} bin/pqdriverpublic.o bin/pqueue.o ../ListADT/bin/list.o

bin/pqdriverpublic.o: src/pqdriverpublic.c include/pqueue.h ../ListADT/include/list.h
	gcc -c -o bin/pqdriverpublic.o ${CFLAGS}  src/pqdriverpublic.c

bin/scheduler: bin bin/scheduler.o bin/pqueue.o ../ListADT/bin/list.o
	gcc -o bin/scheduler ${CFLAGS}  bin/scheduler.o bin/pqueue.o ../ListADT/bin/list.o

bin/scheduler.o: src/scheduler.c include/pqueue.h ../ListADT/include/list.h
	gcc -c -o bin/scheduler.o ${CFLAGS}  src/scheduler.c

valgrindPQ: bin/pqdriverpublic
	valgrind ${VALGRIND_FLAGS} bin/pqdriverpublic

valgrindScheduler: bin/scheduler
	valgrind ${VALGRIND_FLAGS} bin/scheduler

printAll:
	enscript ${ENSRIPT_FLAGS} -Emakefile  Makefile  | ps2pdf - bin/Makefile.pdf
	enscript ${ENSRIPT_FLAGS}	-Ec src/pqueue.c  | ps2pdf - bin/pqueue.pdf
	enscript ${ENSRIPT_FLAGS} -Ec src/pqdriverpublic.c  | ps2pdf - bin/pqdriverpublic.pdf
	enscript ${ENSRIPT_FLAGS} -Ec src/scheduler.c  | ps2pdf - bin/scheduler.pdf
	pdfunite bin/pqueue.pdf bin/pqdriverpublic.pdf bin/scheduler.pdf bin/Makefile.pdf bin/${USER}_pqADT.pdf
	@echo
	@echo File produced: bin/${USER}_.pdf
	@echo
	@ls -l bin/${USER}_pqADT.pdf
	@echo

clean:
	rm -f ${TARGETS} bin/*.o bin/*.pdf
