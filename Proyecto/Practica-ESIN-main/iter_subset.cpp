#include "iter_subset.hpp"

// Constructor principal
iter_subset::iter_subset(nat n, nat k) throw(error) {
	_n = n;
	_k = k;
	_last = false;
	_subcj_act = subset(k);
	if (k <= n){	
		for (nat i = 0; i < k; i++){
			_subcj_act[i] = i+1;
		}
	}
	else _last = true;
}

// Constructor per còpia
iter_subset::iter_subset(const iter_subset &its) throw(error) {
	_n = its._n;
	_k = its._k;
	_subcj_act = its._subcj_act;
	_last = its._last;	
}

// Operador d'assignació
iter_subset& iter_subset::operator=(const iter_subset &its) throw(error) {
		_n = its._n;
		_k = its._k;
		_subcj_act = its._subcj_act;
		_last = its._last;

	return *this;
}

// Destructor
iter_subset::~iter_subset() throw() {}

// Mètode end()
bool iter_subset::end() const throw() {
    return _last;
}

  /* Operador de desreferència.
     Pre:  Cert 
     Post: Retorna el subconjunt apuntat per l'iterador;
     llança un error si l'iterador apunta al sentinella. */
subset iter_subset::operator*() const throw(error) {
    if (_last == true) throw error(31);
    else return _subcj_act;
}

// Operador de preincrement
iter_subset& iter_subset::operator++() throw() {	// ++i
 	if (_last == true) return *this;
	
	bool incrementat = false;
	int pos = _k-1;	//posició de l'iterador
	nat maximo=_n;
		
	while (not incrementat and pos >= 0){
		if (_subcj_act[pos] < maximo){ //entra normalmente
			_subcj_act[pos]++;
			for (nat i = pos + 1; i < _k; i++){
				_subcj_act[i]=_subcj_act[i-1]+1;
			}
			incrementat = true;
		}
		else{	//solo entra cuando la posicion actual es el maximo
			pos--;
			maximo--;
		}
	}
	if (not incrementat) _last = true;
	
	return *this;
}

// Operador de postincrement
iter_subset iter_subset::operator++(int) throw() {	// i++
	++(*this);
	return *this;
}

// Operador ==
bool iter_subset::operator==(const iter_subset &its) const throw() {
	bool iguals = true;
	if (_last != its.end()) iguals = false;
	if (iguals == true and  (_n != its._n or _k != its._k)){
  		if (_k != 0 and its._k != 0) iguals = false;
  	}
  	nat i = 0;
 	while (iguals == true and i < _k){
	   	if (_subcj_act[i] == its._subcj_act[i]) i++;  	
		else iguals = false;
  	}
  	return iguals;
}

// Operador !=
bool iter_subset::operator!=(const iter_subset &its) const throw() {
    return !(*this==its);
}



