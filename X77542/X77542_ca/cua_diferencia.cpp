#include "cua.hpp"
	/* Pre : La cua p.i. esta ordenada de forma creixent, q esta ordenada de forma creixent */
	/* Post : El p.i. passa a tenir els elements que estaven al p.i original excepte els que
	   apareixen a q */
void Cua::diferencia(const Cua &q){
	node_cua* p1 = primer_node;
	node_cua* pant = nullptr;
	node_cua* p2 = q.primer_node;
	
	// Eliminamos hasta el penultimo
	while (p1 != nullptr && p2 != nullptr){
		while (p2 != nullptr && p2->info < p1->info){	// Coloquem el punter de q
			p2 = p2->seguent;
		} 
		
		if (p2 != nullptr && p1->info == p2->info){
			node_cua* paux = p1->seguent;
			if (pant == nullptr){			// Eliminar primer node
				primer_node = paux;
			}
			else{							// Eliminar node enmig
				pant->seguent = paux;
			}
			if (p1 == ultim_node){
				ultim_node = pant;
			}
			delete p1;
			p1 = paux;
		}
		else {
			pant = p1;
			p1 = p1->seguent;
		}
	}
	if (primer_node == nullptr) {
        ultim_node = nullptr;
    }
}
	
