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
void Llista::fusiona_suma(Llista &l2, nat n){
	node* pant = _prim;
    node* p1 = _prim->seg;
    node* p2 = l2._prim->seg;

    int suma = 0;

    while (p1 != _prim || p2 != l2._prim) {
        int i = 0;
        while (p1 != _prim && i < n) {    // Colocamos punteros en p.i y sumamos
            suma += p1->info;
            pant = p1;
            p1 = p1->seg;
            ++i;
        }
        if (p2 != l2._prim) {     // Si hay elementos en l2, enlazamos con l2
            pant->seg = p2;
            p2->ant = pant;
        }
        
        i = 0;
        while (p2 != l2._prim && i < n) {    // Colocamos punteros en l2 y sumamos
            suma += p2->info;
            pant = p2;
            p2 = p2->seg;
            ++i;
        }
        if (p1 != _prim){      // Si hay elementos en l1, enlazamos con p.i
            pant->seg = p1;
            p1->ant = pant;
        }
    }
    pant->seg = _prim;
    _prim->ant = pant;
    node* primer = _prim->seg;
    node* pnou = new node;
    pnou->info = suma;

    _prim->seg = pnou;
    pnou->ant = _prim;
    pnou->seg = primer;
    primer->ant = pnou;

    _long += l2._long + 1;
    l2._prim->seg = l2._prim;
    l2._prim->ant = l2._prim;
    l2._long = 0;       
}
