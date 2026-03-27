#include "pila.hpp"

  /* Pre: cert */
 /* Post: Duplica els elements del p.i., cada element
    duplicat es situa al costat de l'original. */
 void Pila::duplica(){
 	node_pila* ptr = primer_node;
 	while (ptr != nullptr){
 		node_pila* pnou = new node_pila;
 		pnou->info = ptr->info;
 		
 		pnou->seguent = ptr->seguent;
 		ptr->seguent = pnou;
 		ptr = pnou->seguent;
 	}
 	altura *=2;
 }

