OPCIONS = -D_JUDGE_ -D_GLIBCXX_DEBUG -O2 -Wall -Wextra -Werror -Wno-sign-compare -std=c++11

program.exe: program.o cua_diferencia.o cua.o
	g++ -o program.exe program.o cua_diferencia.o cua.o
	rm *.o

program.o: program.cpp cua.hpp
	g++ -c program.cpp $(OPCIONS)

cua_diferencia.o: cua_diferencia.cpp cua.hpp
	g++ -c cua_diferencia.cpp $(OPCIONS)
	
cua.o: cua.cpp cua.hpp
	g++ -c cua.cpp $(OPCIONS)

clean:
	rm *.o
	rm *.exe
	rm *.gch
