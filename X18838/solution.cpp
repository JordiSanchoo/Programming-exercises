#include "llista.hpp"
#include <iostream>
 
 void Llista::inverteix(){
 	
 	node *pant = nullptr;
 	node *pact = _prim->seg;
 	while (pact != nullptr){
 		node *pseg = pact->seg;
 		if (pant == nullptr){
 			pact->seg = nullptr;
 			pant = pact;
 			pact = pseg;
 		}
 		else{
	 		pact->seg = pant;
	 		pant = pact;
	 		pact = pseg;
 		}
 	}
 	_prim->seg = pant;
 }



