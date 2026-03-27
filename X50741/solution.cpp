#include "llista.hpp"
#include <iostream>

void Llista::duplica_parells_elimina_senars() {
    node *p = _prim;

    while (p != nullptr) {
        if (p->info % 2 == 0) { // Si el nodo es par, lo duplicamos
            node *pnou = new node;
            pnou->info = p->info;
            pnou->seg = p->seg;
            pnou->ant = p;

            if (p->seg == nullptr) { // Actualizamos el siguiente nodo si no es el último
                _ult = pnou;
            } else {
                p->seg->ant = pnou; // Actualizamos el último nodo si es necesario
            }
            p->seg = pnou;
            _long++; // Aumentamos la longitud por la duplicación
            p = pnou->seg;
        } 
        else { // Si el nodo es impar, lo eliminamos
            node *pseg = p->seg;
            if (p->ant == nullptr) {
                _prim = pseg;
            } else {
               p->ant->seg = pseg;  // Actualizamos el primer nodo si eliminamos el inicial
            }
            if (pseg != nullptr) {
                pseg->ant = p->ant;
            } else {
                _ult = p->ant; // Actualizamos el último nodo si eliminamos el final
            }
            delete p;
            _long--; // Disminuimos la longitud por la eliminación
            p = pseg;
        }
    }
}


