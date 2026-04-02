exo:fonction.c fonction.h main.c
	gcc -o exo fonction.c main.c -g -O0 -lm -lpthread -fopenmp 

run:
	./exo
run_valgrind:exo
	valgrind  --tool=memcheck --leak-check=yes --leak-resolution=low --show-reachable=yes  ./exo2
clean:
	rm  exo

profile:
	gcc -Wall -pg fonction.c main.c -lm -lpthread -o exo2
