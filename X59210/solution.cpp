#include "llista.hpp"

Llista::Llista(const vector<int> &v) : _long(v.size()){
	node* nodefant = new node;
	_prim = nodefant;
	node* pant = nodefant;
	for (int i= 0; i < v.size(); i++){
		node* pnou = new node;
		if (i == 0) nodefant->seg = pnou;
		pnou->info = v[i];
		pnou->seg = nullptr;
		pant->seg = pnou;
		pant = pnou;
	}
}
