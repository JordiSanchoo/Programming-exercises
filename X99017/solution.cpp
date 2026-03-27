#include "llista.hpp"

void Llista::fusiona_suma(Llista &l2, nat n){
    int suma_total = 0;

    node *pnou = new node;		//Creem un nou node
    pnou->info = suma_total;
    pnou->ant = nullptr;

    if (_prim == nullptr){
        pnou->seg = nullptr;
        _ult = pnou;
    }
    else {
        pnou->seg = _prim;
        _prim->ant = pnou;
    }
    _prim = pnou;
    ++_long;

    node *pant = pnou;
    node *p1 = pant->seg;      //Primer elemento de p.i
    node *p2 = l2._prim;		//Primer elemento de l2
    
    while (p1 != nullptr || p2 != nullptr){     
        //Recorremos los n primeros elementos de el p.i     
        for (int i = 0; i < n && p1 != nullptr; i++){
            suma_total += p1->info;  
            pant->seg = p1;
            p1->ant = pant;
            pant = p1;
            p1 = p1->seg;
        }
        for (int i = 0; i < n && p2 != nullptr; i++){
            suma_total += p2->info;
            pant->seg = p2;
            p2->ant = pant;
            pant = p2;
            p2 = p2->seg;
            ++_long;
            --l2._long;
        }
    }
    pant->seg = nullptr;
    pnou->info=suma_total;
    l2._prim = nullptr;
    l2._ult = nullptr;
    _ult = pant;
}