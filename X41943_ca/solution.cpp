#include "llista.hpp" 
// Pre: True
// Post: S’han duplicat els elements positius i
// s’han eliminat els elements negatius del p.i.
// Exemple: [0 3 -6 8 0 4 -2 0] => [0 3 3 8 8 0 4 4 0]
void Llista::duplica_positius_elimina_negatius(){
	node* pant = nullptr;
	node* ptr = _prim;
	
	while (ptr != nullptr){
	
		if (ptr->info > 0){
		
			node* pnou = new node;
			pnou->info = ptr->info;
			pnou->seg = ptr;
			
			if (pant == nullptr){
				_prim = pnou;
			}
			else{
				pant->seg = pnou;
			}
			++_long;
			pant = ptr;
			ptr = ptr->seg;
		}
		
		else if (ptr->info < 0){
			
			if (pant == nullptr){
				_prim = ptr->seg;
				delete ptr;
				ptr = _prim;
			}	
			else{
				pant->seg = ptr->seg;
				delete ptr;
				ptr = pant->seg;
			}
			--_long;
		}
		else{
			pant = ptr;
			ptr = ptr->seg;
		}
	}
}
