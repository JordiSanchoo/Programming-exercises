 #include "cua.hpp"
 /* Pre: El p.i. conte una cua C */
 /* Post: El p.i. passa a ser el resultat d'afegir elem a C
 al davant del primer element igual que ell, si n'hi ha
 algun; altrament, s'afegeix al darrere de tot. */
 void Cua::encuar_preferencia(const int &elem){
 	node_cua* ptr = primer_node;
 	node_cua* pant = nullptr;
 	bool trobat = false;
 	while (ptr != nullptr and not trobat){
 		if (ptr->info == elem) trobat = true;
 		pant = ptr;
 		ptr = ptr->seguent;
 	}
 	node_cua* pnou = new node_cua;
 	pnou->info = elem;
 	if (pant == nullptr){				// Insertamos al principio
 		pnou->seguent = primer_node;
 		primer_node = pnou;
 	}
 	else{								// Insertamos en cualquier sitio
 		pant->seguent = pnou;
 		if (ptr == nullptr) ultim_node = pnou;	// No existe el elemento
 		pnou->seguent = ptr;
 		
 	}
 	++longitud;
 }
 
