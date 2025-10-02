CONSERVATIVE_FLAGS = -std=c++11 -Wall -Wextra -pedantic
DEBUGGING_FLAGS = -g -O0
CFLAGS = $(CONSERVATIVE_FLAGS) $(DEBUGGING_FLAGS)


.PHONY: clean
clean:
	rm -f *.o TTreeTest?  *~
	rm -f *.o CTreeTest?  *~

tTreeTest:TTreeTest.o
	g++ -o tTreeTest TTreeTest.o

cTreeTest:CTreeTest.o cTree.o
	g++ -o cTreeTest CTreeTest.o CTree.o


CTreeTest.o: CTree.h CTreeTest.cpp
	g++ -c CTreeTest.cpp $(CFLAGS)

TTreeTest.o: TTreeTest.cpp  Tree.h
	g++ -c TTreeTest.cpp $(CFLAGS)


cTree.o: CTree.h CTree.cpp
	g++ -c CTree.cpp $(CFLAGS)

