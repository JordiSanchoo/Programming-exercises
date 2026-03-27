    #include "llista.hpp"
    
    // Pre: l2 és buida
    // Post: S'han separat els elements del p.i., quedant al p.i. els elements
    //       menors a x i a l2 els elements majors a x amb el mateix ordre.
	void Llista::separa(Llista &l2, int x){
	
		node* ptr = _prim->seg;
		node* ptr2 = l2._prim;
		
		while (ptr != _prim){
			
			// Si es mayor, apunta a la otra lista
			if (ptr->info > x){
				ptr->ant->seg = ptr->seg;
				ptr->seg->ant = ptr->ant;
				ptr2->seg = ptr;
				ptr->ant = ptr2;
				ptr2 = ptr;
				ptr = ptr->seg;
				++l2._long;
				--_long;
			}
			// Si es menor, igual
			else if (ptr->info == x){
				node* aux = ptr->seg;
				ptr->ant->seg = ptr->seg;
				ptr->seg->ant = ptr->ant;
				delete ptr;
				ptr = aux;
				--_long;
			}
			else{
				ptr = ptr->seg;
			}
			
		}
		ptr2->seg = l2._prim;
		l2._prim->ant = ptr2;
	}

