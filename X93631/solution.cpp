#include "llista.hpp"
#include <iostream>

// Pre: n > 0
// Post: Al p.i. s'han fusionat els elements del p.i. i de l2 agafant n elements del p.i.
// i n elements de l2 alternativament (o els que quedin si n'hi ha menys de n).
// Al principi del p.i. s'afegeix un nou element que conté la suma de tots els elements del p.i i l2
// La llista l2 queda buida.
// Exemple amb n=2:
// p.i. [2 5 3 8 4] => [38 2 5 1 6 3 8 9 4]
// l2   [1 6 9]     => []
void Llista::fusiona_suma(Llista &l2, nat n){
	
	node* pant = _prim;
	node* p1 = _prim->seg;
	node* p2 = l2._prim->seg;

	int suma = 0;

	while (p1 != nullptr || p2 != nullptr) {
		int i = 0;
		while (p1 != nullptr && i < n) {
			suma += p1->info;
			pant = p1;
			p1 = p1->seg;
			++i;
		}
		if (p2 != nullptr) pant->seg = p2;

		i = 0;
		while (p2 != nullptr && i < n) {
			suma += p2->info;
			pant = p2;
			p2 = p2->seg;
			++i;
		}
		if (p1 != nullptr) pant->seg = p1;
	}

	node* primer = _prim->seg;
	node* pnou = new node;
	pnou->info = suma;
	_prim->seg = pnou;
	pnou->seg = primer;

	_long += l2._long + 1;
	l2._prim->seg = nullptr;
	l2._long = 0;
}
