OPCIONS= -std=c++20 -ansi -g -O0 -Wall

OBJS = word_toolkit.o iter_subset.o diccionari.o obte_paraules.o anagrames.o driver_joc_par.o

all: driver_joc_par.exe

word_toolkit.o:	word_toolkit.cpp word_toolkit.hpp
	g++ -c word_toolkit.cpp $(OPCIONS)
	
iter_subset.o:	iter_subset.cpp iter_subset.hpp iter_subset.rep
	g++ -c iter_subset.cpp $(OPCIONS)
	
diccionari.o:	diccionari.cpp diccionari.hpp diccionari.rep
	g++ -c diccionari.cpp $(OPCIONS)

obte_paraules.o: obte_paraules.cpp obte_paraules.hpp
	g++ -c obte_paraules.cpp $(OPCIONS)
	
anagrames.o: anagrames.cpp anagrames.hpp anagrames.rep
	g++ -c anagrames.cpp $(OPCIONS)
		
driver_joc_par.o:	word_toolkit.hpp iter_subset.hpp diccionari.hpp obte_paraules.hpp anagrames.hpp
	g++ -c driver_joc_par.cpp $(OPCIONS)


driver_joc_par.exe: $(OBJS)
	g++ -o driver_joc_par.exe $(OBJS) -lesin

.PHONY: clean
clean:
	rm -vf $(OBJS) driver_joc_par.exe
