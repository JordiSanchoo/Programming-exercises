#include "llista.hpp"

void Llista::inverteix(){
	node *pant = _prim;
	node *pact = _prim->seg;
	while (pact != _prim){
		node *pseg = pact->seg;
		if (pant == _prim){
			pact->seg = pant;
			pact->ant = pseg;
			_prim->ant = pact;
		}
		else{
			pact->seg = pant;
			pact->ant = pseg;
		}
		pant = pact;
		pact = pseg;
	}
	_prim->seg = pant;
}