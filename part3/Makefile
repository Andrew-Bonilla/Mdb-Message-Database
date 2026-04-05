#
# Makefile for lab 3
#

CC  = g++
CXX = g++

CFLAGS   = -g -Wall
CXXFLAGS = -g -Wall -std=c++20

.PHONY: default
default: mdb-add mdb-cat mdb-grep mdb-add-multi

mdb-cat: mdb.o

mdb-add: mdb.o

mdb-grep: mdb.o

mdb-add-multi: mdb.o

# header dependency

mdb-add.o: mdb.h

mdb-cat.o: mdb.h

mdb.o: mdb.h

mdb-grep.o: mdb.h

mdb-add-multi.o: mdb.h

.PHONY: clean
clean:
	rm -f *.o *~ a.out core mdb-add mdb-cat mdb-grep mdb-add-multi

.PHONY: all
all: clean default

