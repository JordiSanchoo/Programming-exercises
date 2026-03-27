#include "llista.hpp"
     // Pre: l2 és buida
     // Post: S’han separat els elements del p.i., quedant al p.i. els elements
     // de les posicions senars i a l2 els de les posicions parells.
     // Exemple: [2 5 3 8 1] quedaria [2 3 1] i l2 = [5 8]
void Llista::separa(Llista &l2){
	
	
	if (_long > 1){
		node* p1 = _prim->seg;
		node* pant = _prim;
		int compt = 2;
		while (p1 != nullptr){
			
			if (l2._prim == nullptr) l2._prim = p1;
			
			pant->seg = p1->seg;
			if (compt%2 == 0){
				--_long;
				++l2._long;
			}			
			
			pant = p1;
			p1 = p1->seg;
			
			++compt;			
		}	
	}
}
