#include "llista.hpp"
/* Pre: cert */
/* Post: S'ha invertit l'ordre dels elements del p.i.
El punt d'interès apunta al mateix element.
Exemple: [4 5 2 1] = > [1 2 5 4] */

void Llista::inverteix(){
	node_llista* ptr = primer_node;
	node_llista* pant = nullptr;
	
	
	while (ptr != nullptr){
		pant = ptr->ant;
		ptr->ant = ptr->seg;
		ptr->seg = pant;
		ptr = ptr->ant;
	}
	pant = primer_node;
	primer_node = ultim_node;
	ultim_node = pant;
}
    
