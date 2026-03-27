#include "cua.hpp"

cua::cua(const vector<int> &v) : _long(v.size()){
	node* pant = nullptr;
	node* _prim = nullptr;
	for (int i = 0; i < v.size(); i++){
		node* pnou = new node;
		pnou->seg = nullptr;
		pnou->info = v[i];
		
		if (pant != nullptr) pant->seg = pnou;
		else _prim = pnou;
		pant = pnou;
	}
	_ult = pant;
	if (_ult != nullptr) _ult->seg = _prim;
}
