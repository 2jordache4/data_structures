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
TARGETS=bin/qdriver

all: bin ${TARGETS}

.PHONY: ../ListADT/bin/list.o ../PriorityQueueADT/bin/pqueue.o

../ListADT/bin/list.o:
	cd ../ListADT; make bin/list.o

../PriorityQueueADT/bin/pqueue.o:
	cd ../PriorityQueueADT; make bin/pqueue.o

bin:
	mkdir -p bin

bin/queue.o: src/queue.c include/queue.h ../PriorityQueueADT/include/pqueue.h ../ListADT/include/list.h
	gcc ${CFLAGS} -c src/queue.c -o bin/queue.o

bin/qdriver: bin bin/qdriver.o bin/queue.o ../PriorityQueueADT/bin/pqueue.o ../ListADT/bin/list.o
	gcc -o bin/qdriver ${CFLAGS} bin/qdriver.o bin/queue.o ../PriorityQueueADT/bin/pqueue.o ../ListADT/bin/list.o

bin/qdriver.o: src/qdriver.c include/queue.h ../PriorityQueueADT/include/pqueue.h ../ListADT/include/list.h
	gcc -c -o bin/qdriver.o ${CFLAGS}  src/qdriver.c

valgrindQ: bin/qdriver
	valgrind ${VALGRIND_FLAGS} bin/qdriver

printAll:
	enscript ${ENSRIPT_FLAGS} -Emakefile  Makefile  | ps2pdf - bin/Makefile.pdf
	enscript ${ENSRIPT_FLAGS}	-Ec src/queue.c  | ps2pdf - bin/queue.pdf
	enscript ${ENSRIPT_FLAGS} -Ec src/qdriver.c  | ps2pdf - bin/qdriver.pdf
	pdfunite bin/queue.pdf bin/qdriver.pdf bin/Makefile.pdf bin/${USER}_qADT.pdf
	@echo
	@echo File produced: bin/${USER}_.pdf
	@echo
	@ls -l bin/${USER}_qADT.pdf
	@echo

clean:
	rm -f ${TARGETS} bin/*.o bin/*.pdf
