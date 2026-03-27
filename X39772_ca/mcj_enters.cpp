using namespace std;
#include "mcj_enters.hpp"

mcj_enters::mcj_enters(){
	_first = nullptr;
	_last = nullptr;
	_total = 0;
}

mcj_enters::mcj_enters(const mcj_enters &cj) {
    _first = nullptr;
    _last = nullptr;
    _total = 0;

    Node* ptr = cj._first;
    while (ptr != nullptr) {
        Node* pnou = new Node{ptr->value, nullptr};
        if (_first == nullptr) {
            _first = pnou;
        } else {
            _last->seg = pnou;
        }
        _last = pnou;
        ++_total;
        ptr = ptr->seg;
    }
}


mcj_enters::~mcj_enters(){
	Node* ptr = _first;
	
	while (ptr != nullptr){
		Node* aux = ptr->seg;
		delete ptr;
		ptr = aux;
	}
}

mcj_enters& mcj_enters::operator=(const mcj_enters& cj){
    if (this != &cj) {      // proteger autoasignación
        // liberar lista actual
        Node* p = _first;
        while (p != nullptr) {
            Node* next = p->seg;
            delete p;
            p = next;
        }

        // reinicializar
        _first = _last = nullptr;
        _total = 0;

        // copiar lista de cj
        Node* ptr = cj._first;
        Node* last = nullptr;
        while (ptr != nullptr) {
            Node* pnou = new Node{ptr->value, nullptr};
            if (_first == nullptr) _first = pnou;
            else last->seg = pnou;
            last = pnou;
            _last = pnou;
            ++_total;
            ptr = ptr->seg;
        }
    }
    return *this;
}

void mcj_enters::insereix(int e){
	
	Node* pnou = new Node;		//Nou node
	pnou->value = e;
	pnou->seg = nullptr;
	
	Node* pant = nullptr;		//Pant = nullptr
	Node* ptr = _first;			//ptr = _first
	
	if (_first == nullptr){		//Llista buida
		_first = pnou;
		_last = pnou;
	}
	else if (e <= _first->value){	//Insereix primer
		pnou->seg = ptr;
		_first = pnou;
	}
	else{												//Recorrer fins trobar posició
		while (ptr != nullptr and e > ptr->value){
			pant = ptr;
			ptr = ptr->seg;
		}
		
		pant->seg = pnou;
		pnou->seg = ptr;
		
		if (ptr == nullptr) _last = pnou;				//Cas ultim
	}
	++_total;
}

void mcj_enters::unir(const mcj_enters& B){
	Node* p1 = _first;
	Node* p2 = B._first;
	Node* pant = nullptr;
	
	while (p1 != nullptr and p2 != nullptr){
	
		if (p1->value < p2->value){		// Si p1 < p2, avanzamos p1
			pant = p1;
			p1 = p1->seg;
		}
		else if (p1->value == p2->value){	//Si p1 == p2
			pant = p1;	
			p1 = p1->seg;
			p2 = p2->seg;
		}
		else{						// Si p1 > p2, insertamos
			Node* pnou = new Node{p2->value, p1};
			if (pant == nullptr) _first = pnou;
			else pant->seg = pnou;
			pant = pnou;
			++_total;
			p2 = p2->seg;
		}
		
	}
	
	while (p2 != nullptr){		// Insertamos todos los nodos restantes de B
		Node* pnou = new Node{p2->value, nullptr};
      	if (pant == nullptr) _first = pnou;
        else pant->seg = pnou;
        pant = pnou;
        ++_total;
        p2 = p2->seg;
	}
	_last = pant;
}

void mcj_enters::intersectar(const mcj_enters& B){
	Node* p1 = _first;
	Node* p2 = B._first;
	Node* aux = nullptr;
	_total = 0;
	
	
	while (p1 != nullptr){					//Para primer conjunto
		while (p2 != nullptr and p2->value < p1->value){		//Para segundo conjunto
			p2 = p2->seg;
		}
		if (p2 != nullptr and p1->value == p2->value){	//Si son iguales pasamos al siguiente
			aux = p1;
			p1 = p1->seg;
			p2 = p2->seg;
			++_total;		
		}
		
		else{						// Si son diferentes eliminamos el nodo
			Node* temp = p1->seg;
			if (aux != nullptr){
				aux->seg = temp;
			}
			else{
				_first = temp;
			}
			delete p1;
			p1 = temp; 
		}
	}
	_last = aux;
	
}
  
void mcj_enters::restar(const mcj_enters& B) {
    Node* p1 = _first;
    Node* p2 = B._first;
    Node* aux = nullptr;

    while (p1 != nullptr && p2 != nullptr) {
        if (p2->value < p1->value) {
            // Avanza en B hasta alcanzar o superar p1->value
            p2 = p2->seg;
        } 
        else if (p1->value < p2->value) {
            // Elemento en this que no está en B, lo conservamos
            aux = p1;
            p1 = p1->seg;
        } 
        else { 
            // Caso p1->value == p2->value → hay que borrar
            Node* temp = p1->seg;
            if (aux != nullptr) aux->seg = temp;
            else _first = temp;
            delete p1;
            p1 = temp;
            p2 = p2->seg;
            --_total;  // decrementamos tamaño
        }
    }
}

  
  mcj_enters mcj_enters::operator+(const mcj_enters& B) const{
  	mcj_enters aux(*this);
  	aux.unir(B);
  	return aux;
  }
  mcj_enters mcj_enters::operator*(const mcj_enters& B) const{
  	mcj_enters aux(*this);
  	aux.intersectar(B);
  	return aux;
  }
  mcj_enters mcj_enters::operator-(const mcj_enters& B) const{
  	mcj_enters aux(*this);
  	aux.restar(B);
  	return aux;
  }

  // Retorna cert si i només si e pertany al multiconjunt.
  bool mcj_enters::conte(int e) const{
  	Node* ptr = _first;
  	bool trobat = false;
  	
  	while (ptr != nullptr and not trobat){
  		if (ptr->value == e) trobat = true;
  		else ptr = ptr->seg;
  	}
  	return trobat;
  }

  // Retornen els elements màxim i mínim del multiconjunt, respectivament.
  // El seu comportament no està definit si el multiconjunt és buit.
  int mcj_enters::max() const{ return _last->value; }
  int mcj_enters::min() const{ return _first->value; }

  // Retorna el nombre d’elements (la cardinalitat) del multiconjunt.
  int mcj_enters::card() const{return _total; }

  // Operadors relacionals. == retorna cert si i només si els
  // dos multiconjunts (el paràmetre implícit i B) contenen els
  // mateixos elements; != retorna cert si i només si els
  // multiconjunts són diferents.
  bool mcj_enters::operator==(const mcj_enters& B) const{
  	Node* p1 = _first;
  	Node* p2 = B._first;
  	while (p1 != nullptr and p2 != nullptr){
  		if (p1->value == p2->value){
  			p1 = p1->seg;
  			p2 = p2->seg;
  		}
  		else return false;
  		  		
  	}
  	return (p1 == nullptr && p2 == nullptr);
  }
  
  bool mcj_enters::operator!=(const mcj_enters& B) const{
  	return !(*this==B);
  }

  // Imprimeix el multiconjunt d’enters, ordenats en ordre ascendent, sobre
  // el canal de sortida os; el format és [e1 e2 ... en], és a dir, amb
  // espais entre els elements i tancant la seqüència amb corxets.
  void mcj_enters::print(ostream& os) const{
    os << "[";
    Node* ptr = _first;
    while (ptr != nullptr) {
        os << ptr->value;
        if (ptr->seg != nullptr) os << " ";
        ptr = ptr->seg;
    }
    os << "]";
  }
	





	





