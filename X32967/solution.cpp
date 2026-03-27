#include "llista.hpp"

Llista::Llista(const vector<int> &v) : _long(v.size()){
	node* nodefant = new node;
	_prim = nodefant;
	node* pant = nodefant;
	for(int i = 0; i < v.size(); i++){
		//Creem nou node
		node* pnou = new node;
		pnou->info = v[i];
		pnou->seg = nullptr;
		pnou->ant = pant;

		pant->seg = pnou;
		pant = pnou;
		nodefant->ant = pnou;
	}	
	pant->seg = nodefant;
	nodefant->ant = pant;
}

