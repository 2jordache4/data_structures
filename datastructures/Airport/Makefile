#############################################################################
# File name:  Makefile
# Author:     jordan cousineau
# Date:       november 10, 2022
# Class:      CS300
# Assignment: Airport
# Purpose:    Makefile for Airport
#############################################################################
#NOT DONE

CFLAGS=-g -Wall
VALGRIND_FLAGS=-v --leak-check=yes --track-origins=yes --leak-check=full --show-leak-kinds=all
ENSRIPT_FLAGS=-C -T 2 -p - -M Letter --color -fCourier8
TARGETS=  bin/airportdriver bin/airporttestdriver

all: bin ${TARGETS}

.PHONY: ../ListADT/bin/list.o ../PriorityQueueADT/bin/pqueue.o ../QueueADT/bin/queue.o

../ListADT/bin/list.o:
	cd ../ListADT; make bin/list.o

../PriorityQueueADT/bin/pqueue.o:
	cd ../PriorityQueueADT; make bin/pqueue.o

../QueueADT/bin/queue.o:
	cd ../QueueADT; make bin/queue.o

bin:
	mkdir -p bin

bin/plane.o: src/plane.c include/plane.h
	gcc ${CFLAGS} -c src/plane.c -o bin/plane.o 

bin/runway.o: src/runway.c include/runway.h include/plane.h
	gcc ${CFLAGS} -c src/runway.c -o bin/runway.o 

bin/stats.o: src/stats.c include/stats.h include/runway.h include/plane.h ../QueueADT/include/queue.h ../PriorityQueueADT/include/pqueue.h ../ListADT/include/list.h
	gcc ${CFLAGS} -c src/stats.c -o bin/stats.o 

bin/airport.o: src/airport.c include/airport.h include/runway.h include/stats.h include/plane.h ../QueueADT/include/queue.h ../PriorityQueueADT/include/pqueue.h ../ListADT/include/list.h
	gcc ${CFLAGS} -c src/airport.c -o bin/airport.o 

bin/airporttestdriver: bin bin/airporttestdriver.o bin/airporttestdriver.o bin/plane.o bin/runway.o bin/airport.o bin/stats.o ../QueueADT/bin/queue.o ../PriorityQueueADT/bin/pqueue.o ../ListADT/bin/list.o
	gcc -o bin/airporttestdriver ${CFLAGS} bin/airporttestdriver.o bin/plane.o bin/runway.o bin/airport.o bin/stats.o ../QueueADT/bin/queue.o ../PriorityQueueADT/bin/pqueue.o ../ListADT/bin/list.o

bin/airporttestdriver.o: src/airporttestdriver.c include/airport.h include/runway.h include/stats.h include/plane.h ../QueueADT/include/queue.h ../PriorityQueueADT/include/pqueue.h ../ListADT/include/list.h
	gcc -c -o bin/airporttestdriver.o ${CFLAGS}  src/airporttestdriver.c

bin/airportdriver: bin bin/airportdriver.o bin/airportdriver.o bin/airport.o bin/runway.o bin/plane.o bin/stats.o ../QueueADT/bin/queue.o ../PriorityQueueADT/bin/pqueue.o ../ListADT/bin/list.o
	gcc -o bin/airportdriver ${CFLAGS} bin/airportdriver.o bin/airport.o bin/runway.o bin/plane.o bin/stats.o ../QueueADT/bin/queue.o ../PriorityQueueADT/bin/pqueue.o ../ListADT/bin/list.o

bin/airportdriver.o: src/airportdriver.c include/airport.h include/runway.h include/stats.h include/plane.h ../QueueADT/include/queue.h ../PriorityQueueADT/include/pqueue.h ../ListADT/include/list.h
	gcc -c -o bin/airportdriver.o ${CFLAGS}  src/airportdriver.c

valgrindAirportDriver: bin/airportdriver
	valgrind ${VALGRIND_FLAGS} bin/airportdriver data/airport.txt

printAll:
	enscript ${ENSRIPT_FLAGS} -Ec src/airportdriver.c | ps2pdf - bin/airportdriver.pdf
	enscript ${ENSRIPT_FLAGS} -Ec include/airport.h  | ps2pdf - bin/airport_h.pdf
	enscript ${ENSRIPT_FLAGS} -Ec include/stats.h  | ps2pdf - bin/stats_h.pdf
	enscript ${ENSRIPT_FLAGS} -Ec include/runway.h  | ps2pdf - bin/runway_h.pdf
	enscript ${ENSRIPT_FLAGS} -Ec include/plane.h  | ps2pdf - bin/plane_h.pdf
	enscript ${ENSRIPT_FLAGS} -Ec src/airport.c  | ps2pdf - bin/airport_c.pdf
	enscript ${ENSRIPT_FLAGS} -Ec src/stats.c  | ps2pdf - bin/stats_c.pdf
	enscript ${ENSRIPT_FLAGS} -Ec src/runway.c  | ps2pdf - bin/runway_c.pdf
	enscript ${ENSRIPT_FLAGS} -Ec src/plane.c  | ps2pdf - bin/plane_c.pdf
	enscript ${ENSRIPT_FLAGS} -Ec ../QueueADT/src/queue.c  | ps2pdf - bin/queue.pdf
	enscript ${ENSRIPT_FLAGS} -Ec ../QueueADT/src/qdriver.c  | ps2pdf - bin/qdriver.pdf
	enscript ${ENSRIPT_FLAGS} -Emakefile  Makefile  | ps2pdf - bin/AirportMakefile.pdf
	enscript ${ENSRIPT_FLAGS} -Emakefile  ../QueueADT/Makefile  | ps2pdf - bin/QueueMakefile.pdf
	pdfunite bin/airportdriver.pdf bin/airport_h.pdf bin/stats_h.pdf  bin/runway_h.pdf bin/plane_h.pdf bin/airport_c.pdf bin/stats_c.pdf bin/runway_c.pdf bin/plane_c.pdf bin/queue.pdf \
	bin/qdriver.pdf bin/AirportMakefile.pdf bin/QueueMakefile.pdf bin/${USER}_airport_simulation.pdf
	@echo
	@echo File produced: bin/${USER}_airport_simulation.pdf
	@echo
	@ls -l bin/${USER}_airport_simulation.pdf
	@echo


clean:
	rm -f ${TARGETS} bin/*.o bin/*.pdf
