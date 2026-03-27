#include "llista.hpp"

void Llista::fusiona_suma(Llista &l2, nat n){
    int suma_total = 0;

    node *pnou = new node;		//Creem un nou node
    pnou->info = suma_total;

    // Inicializamos punteros a las 2 listas
    node *p1 = _prim->seg;
    _prim->seg = pnou;
    if (p1 == _prim){
        pnou->seg = pnou;
    }
    else{
        pnou->seg = p1;	
    }
			//Pnou = primer elemento de p.i
    
    node *p2 = l2._prim->seg;		//Primer elemento de l2
    node *pant = pnou;
    ++_long;
    
    while (p1 != _prim || p2 != l2._prim){     
        //Recorremos los n primeros elementos de el p.i     
        for (int i = 0; i < n && p1 != _prim; i++){
            suma_total += p1->info;  
            pant->seg = p1;
            pant = p1;
            p1 = p1->seg;
        }
        for (int i = 0; i < n && p2 != l2._prim; i++){
        suma_total += p2->info;
        pant->seg = p2;
        pant = p2;
        p2 = p2->seg;
        ++_long;
        --l2._long;
        }
    }
    pant->seg = _prim;
    pnou->info=suma_total;
    l2._prim->seg = l2._prim;
}