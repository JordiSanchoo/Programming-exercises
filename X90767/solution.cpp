#include <iostream>
#include "llista.hpp"

// Pre: True
// Post: El p.i. conté els elements de v amb el mateix ordre.
Llista::Llista(const vector<int> &v) : _prim(nullptr), _long(v.size()){
	
	node* pant = nullptr;
	for (int i = 0; i < v.size(); i++){
		node* pnou = new node;
		pnou->info = v[i];
		pnou->seg = nullptr;
		if (i == 0) {
			_prim = pnou;
		}
		else{
			pant->seg = pnou;
		}
		pant = pnou;
	}
}
