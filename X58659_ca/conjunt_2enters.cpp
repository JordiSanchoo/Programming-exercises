#include "conjunt_2enters.hpp"

// Constructora per defecte. Crea un conjunt buit.
cj_2enters::cj_2enters(){
	_first = nullptr;
	_last = nullptr;
	_size = 0;
}

// Les tres grans: Constructora per còpia, destructora, operador d'assignació
cj_2enters::cj_2enters(const cj_2enters &cj) : _size(cj._size) {
	node *pact(cj._first);
	node *pant(nullptr);
	while (pact != nullptr){
    	node *pnou = new node;		//Creem nou element
    	pnou->info = pact->info;
    	pnou->seg = nullptr;
    	
    	if (pant == nullptr){
    		_first = pnou;
    	}
    	else{
    		pant->seg = pnou;
    	}
    	pant = pnou;
    	pact = pact->seg;
    }
    _last = pant;
}

cj_2enters::~cj_2enters() {
	node *pact(_first);
	while (pact != nullptr){
		node *pseg = pact->seg;
		delete pact;
		pact = pseg;
	}
	_first = nullptr;
	_last = nullptr;
	_size = 0;
}

cj_2enters& cj_2enters::operator=(const cj_2enters &cj) {
	if (this != &cj){
		cj_2enters aux = cj;
		swap(*this,aux);
	}
    return *this;
}

// Insereix la parella d'enters pe en el conjunt. No fa res si pe ja pertanyia al conjunt.
void cj_2enters::insereix(pair<int, int> pe){
	node *pnou = new node;
	pnou->info = pe;
	pnou->seg = nullptr;
	
	if (_first == nullptr){			// La lista está vacía
		_first = pnou;
		_last = pnou;
	}
	else{							// Hay mas elementos en la lista
		node *pant = nullptr;
		node *pact = _first;
		while (pact != nullptr and pact->info < pe){//Avanzamos hasta que encontremos
			pant = pact;							//uno mas grande
			pact = pact->seg;
		}
		if (pact != nullptr && pact->info == pe){ //Comprovamos que no sean iguales
			delete pnou;						   //Si ya existe, eliminamos pnou;
			return;
		}
		
		if (pant == nullptr){
			pnou->seg = _first;
			_first = pnou;
		}
		else{
			pant->seg = pnou;
			pnou->seg = pact;
			
				if (pact == nullptr){
					_last = pnou;
				}
		}
	}
	++_size;
}

// Unió de conjunts
void cj_2enters::unir(const cj_2enters& B) {
	if (B._first == nullptr) return;
    node *pact(B._first);
    while (pact != nullptr){
    	insereix(pact->info);
    	pact = pact->seg;
    }
}

// Intersecció de conjunts
void cj_2enters::intersectar(const cj_2enters& B) {
	node *p1(_first);
	node *p1ant(nullptr);
	
    while (p1 != nullptr){
    	node *p2(B._first);
    	bool trobat = false;
    	while (p2 != nullptr){
    		if (p1->info == p2->info){
    			trobat = true;
    			break;
    		}
    		p2 = p2->seg;
    	}
    	if (not trobat){
    		node *pelim(p1);
    		
    		if (p1ant == nullptr){	//Si eliminem el primer
    			_first = p1->seg;
    		} else{
    			p1ant->seg = p1->seg;
    		}
    		
    		if (pelim == _last){	//Si eliminiem l'ultim
    			_last = p1ant;
    		}
    		p1 = p1->seg;
    		delete pelim;
    		--_size;
    	} else{
    		p1ant = p1;
    		p1 = p1->seg;
    	}
    }
}

// Resta de conjunts
void cj_2enters::restar(const cj_2enters& B) {
	node *p1(_first);
	node *pant(nullptr);
	while (p1 != nullptr){
	node *p2(B._first);
	bool trobat = false;
		while (p2 != nullptr and not trobat){
			if (p2->info == p1->info){
				trobat = true;
			}
			p2 = p2->seg;
		}
		if (trobat){
			node *pelim(p1);
			if (pant == nullptr){
				_first = p1->seg;
			}
			else{
				pant->seg = p1->seg;
			}
			if (p1 == _last){
				_last = pant;
			}
			
			p1 = p1->seg;
			delete pelim;
			--_size;
		}
		else{
			pant = p1;
			p1 = p1->seg;
		}
		
	}
}

// Operadors +, *, -
cj_2enters cj_2enters::operator+(const cj_2enters& B) const {
    cj_2enters res;
    res.unir(*this);  // Unir el conjunto actual
    res.unir(B);      // Unir el conjunto B
    return res;
}

cj_2enters cj_2enters::operator*(const cj_2enters& B) const {
    cj_2enters res;
    res.unir(*this);       // Unir el conjunto actual con el resultado temporal
    res.intersectar(B);    // Intersectar con B
    return res;
}

cj_2enters cj_2enters::operator-(const cj_2enters& B) const {
    cj_2enters res;
    res.unir(*this);    // Unir el conjunto actual con el resultado temporal
    res.restar(B);      // Restar el conjunto B
    return res;
}

// Retorna cert si i només si pe pertany al conjunt.
bool cj_2enters::conte(pair<int, int> pe) const{
	node *p1(_first);
	while (p1 != nullptr and pe >= p1->info){
		if (p1->info == pe) return true;
		p1 = p1->seg;
	}
	return false;
}

// Retornen els elements màxim i mínim del conjunt.
pair<int, int> cj_2enters::max() const {
	return _last->info;
}

pair<int, int> cj_2enters::min() const {
	return _first->info;
}

// Retorna el nombre d'elements (la cardinalitat) del conjunt.
int cj_2enters::card() const {
    return _size;
}

// Operadors relacionals == i !=
bool cj_2enters::operator==(const cj_2enters& B) const{
	if (_size != B._size) return false;
	node *p1(_first);
	node *p2(B._first);
	while (p1 != nullptr){
		if (p1->info != p2->info) return false;
		p1 = p1->seg;
		p2 = p2->seg;
	}
	return true;
}

bool cj_2enters::operator!=(const cj_2enters& B) const{
	return !(*this == B);
}

  // Imprimeix el conjunt de parelles d'enters, ordenats en ordre ascendent, sobre
  // el canal de sortida os; el format és [pe1 pe2 ... pen], és a dir, amb
  // espais entre els elements i tancant la seqüència amb claudàtors.
  // Els dos enters de la parella d'enters estan separats amb una coma.
  void cj_2enters::print(ostream& os) const {
    node *p1 = _first;
    os << "[";
        while (p1 != nullptr) {
            os << p1->info.first << "," << p1->info.second;
            p1 = p1->seg;
            if (p1 != nullptr) {
                os << " "; // Espacio solo si hay más elementos
            }
        }
    os << "]";
}


