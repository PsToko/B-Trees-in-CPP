LEDALIB = '/usr/local/LEDA'
LEDAINCL = '/usr/local/LEDA/incl'
INCL = '../incl'

BTREE:  b_trees.o dict.o sortseq.o
	g++ -O3 -o BTREE b_trees.o dict.o sortseq.o -lleda -L$(LEDALIB)

b_trees.o: ../src/b_trees.cpp
	g++ -O3 -c ../src/b_trees.cpp -I $(INCL) -I $(LEDAINCL)
dict.o: ../src/dict.cpp
	g++ -O3 -c ../src/dict.cpp -I $(INCL) -I $(LEDAINCL)
sortseq.o: ../src/sortseq.cpp
	g++ -O3 -c ../src/sortseq.cpp -I $(INCL) -I $(LEDAINCL)


run:
	./BTREE
	
clean: 
	rm -f BTREE *.o