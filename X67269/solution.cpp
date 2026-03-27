#include "llista.hpp"
#include <iostream>

    // Pre: n > 0
    // Post: Al p.i. s'han fusionat els elements del p.i. i de l2 agafant n elements del p.i.
    //       i n elements de l2 alternativament (o els que quedin si n'hi ha menys de n).
    //       Al principi del p.i. s'afegeix un nou element que conté la suma de tots els elements del p.i i l2
    //       La llista l2 queda buida.
    // Exemple amb n=2:
    // p.i. [2 5 3 8 4] => [38 2 5 1 6 3 8 9 4]
    // l2   [1 6 9]     => []
void Llista::fusiona_suma(Llista &l2, nat n) {
	
	int suma = 0;
	node* p1 = _prim;
	node* pant = nullptr;
	node* p2ant = nullptr;
	node* p2 = l2._prim;
	while (p1 != nullptr and p2 != nullptr){
		int i = 0;
		while (p1 != nullptr && i < n){			// Colocamos punteros arriba y sumamos
			suma += p1->info;
			pant = p1;
			p1 = p1->seg;
			++i;
		}
		if (p2 != nullptr) pant->seg = p2;		// Enlazamos arriba con abajo
		
		i = 0;					
		
		while (p2 != nullptr && i < n){		// Recologamos puntero y enlazamos abajo con arriba
			suma += p2->info;
			p2ant = p2;
			p2 = p2->seg;
			++i;
		}
		if (p1 != nullptr) p2ant->seg = p1;	// Enlazamos abajo con arriba
	}
	
	
	while (p1 != nullptr){
		suma += p1->info;
		p1 = p1->seg;
	}
	if (_long == 0) _prim = l2._prim;// Si la primera está vacía, pasamos el primero a la segunda
	while (p2 != nullptr){			// Si queda algun elemento en p2
			suma += p2->info;
			p2 = p2->seg;
		}
	
	node* pnou = new node;
	pnou->info = suma;
	pnou->seg = _prim;
	_prim = pnou;
	_long += l2._long;
	++_long;
	l2._prim = nullptr;
	l2._long = 0;
}

