#include "anagrames.hpp"
#include "word_toolkit.hpp"

nat anagrames::hash(const string& palabra) const{
	return util::hash(palabra) % _M;
}
void anagrames::redispersio(){
  	nat nou_M = _M * 2 + 1;
  	nat m = _M;
  	_M = nou_M;
 	node_hash **nova_taula = new node_hash*[nou_M];

 	// Inicializar los punteros de la nueva tabla a nullptr
 	for (nat i = 0; i < nou_M; i++){
 		nova_taula[i] = NULL;
 	}
 	
 	for (nat i=0; i < m; i++){    //recorre la tabla original
 		if (_taula[i] != NULL){   //hay algo
	 		node_hash* ptr = _taula[i];
	 		string ordenada = word_toolkit::anagrama_canonic(ptr->_p);
	 		nat index = anagrames::hash(ordenada);
	 		
		 	while (nova_taula[index] != NULL){
		 		index = (index + 1)%nou_M;
		 	}
		 	node_hash *pant = NULL;
		 	while (ptr != NULL){  //recorre la fila de la tabla original	 		
		 		node_hash *pnou = new node_hash; 
		 		pnou->_p = ptr->_p;
		 		pnou->_seg = NULL;
		 	
		 		if (pant == NULL){  //no habían elementos
		 			nova_taula[index] = pnou;
		 		} 
		 		else { //había algun elemento
		 			pant->_seg = pnou; 
		 		}

		 		pant = pnou;
		 		node_hash *aux = ptr;
		 		ptr = ptr->_seg;
		 		delete aux;
		 	}
	 	}
 	}

 	delete[] _taula;
 	_taula = nova_taula;

}

  /* Pre:  Cert
     Post: Construeix un anagrama buit. */
  anagrames::anagrames() throw(error){
  	_quants = 0;
  	_files_ocupades = 0;
  	_M = 1011;
  	_taula = new node_hash*[_M];
  	for (nat i = 0; i < _M; ++i) {
    	_taula[i] = NULL;
  	}
  }
  
  void anagrames::copia_nodes(const anagrames& A){
  	for (nat i = 0; i < _M; i++){
  		node_hash* ptrA = A._taula[i];
  		node_hash* pant = NULL;
  		while (ptrA != NULL) {
            node_hash* ptrImpl = new node_hash;
            ptrImpl->_p = ptrA->_p;
            ptrImpl->_seg = NULL;

            if (pant == NULL) { // Es el primero
                _taula[i] = ptrImpl;
            } 
            else {			// Siguientes
                pant->_seg = ptrImpl;
            }
            pant = ptrImpl;
            ptrA = ptrA->_seg;
  		}
  	}
  }

  /* Tres grans. Constructor per còpia, operador d'assignació i destructor. */
  anagrames::anagrames(const anagrames& A) throw(error) : diccionari(A){
  	_quants = A._quants;
  	_M = A._M;
  	_files_ocupades = A._files_ocupades;
  	esborra_nodes();
  	for (nat i=0; i<_M; ++i){
  		_taula[i] = NULL;
  	} 
  	copia_nodes(A);
  }
  anagrames& anagrames::operator=(const anagrames& A) throw(error){
  	if (this != &A){
  		esborra_nodes();
  		_quants = A._quants;
	  	_M = A._M;
	  	_files_ocupades = A._files_ocupades;
	  	for (nat i=0; i<_M; ++i){
	  		_taula[i] = NULL;
	  	} 
	  	copia_nodes(A);
  	}
  	diccionari::operator=(A);
  	return *this;
  }
  anagrames::~anagrames() throw(){
  	esborra_nodes();
  	//cout<<"HOLAdestructor";
  }
  
  void anagrames::esborra_nodes(){
 	if (_files_ocupades > 0){
	  	for (nat i = 0; i < _M; i++){
	  		node_hash* pact = _taula[i];
	  		if (pact!=NULL){
	  			_files_ocupades--;
	  			//cout<<_files_ocupades<<" ";	
	  		} 
	  		
	  		while (pact != NULL) {
	  			node_hash* pseg = pact->_seg;
				delete pact;
				pact = pseg;
		  	}
		  	_taula[i] = NULL;
	  	}
	}
	//cout<<"Final = "<<_files_ocupades;
	delete[] _taula;
	
  }
  
  
  //Pre: p apunta a una llista encadenada no buida (ordenada alfabeticament)
  //Post: inserta p segons el seu ordre alfabetic
  void anagrames::inserta_a_llista(node_hash* p, const string& paraula, nat i){
  	node_hash* pant = NULL;
  	bool inserit = false;
  	while (p != NULL and not inserit){
  		if (paraula > p->_p){
  			pant = p;
  			p = p->_seg;
  		}
  		else if (paraula < p->_p) { // Insertamos antes de p
            node_hash* pnou = new node_hash;
            pnou->_p = paraula;
            pnou->_seg = p; 

            if (pant == NULL) { // Inserción al principio
                _taula[i] = pnou;
            } else { // Inserción en medio
                pant->_seg = pnou;
            }
            inserit = true;
        } 
        else { // La palabra ya está en la lista
            return;
        }
  	}
  	if (not inserit){
  		node_hash* pnou = new node_hash;
		pnou->_p = paraula;
		pnou->_seg = NULL;
		pant->_seg = pnou;
  	}
  }

  /* Pre:  Cert
     Post: Afegeix la paraula p a l'anagrama; si la paraula p ja
     formava part de l'anagrama, l'operació no té cap efecte. */
void anagrames::insereix(const string& p) throw(error){
	diccionari::insereix(p);
  	string ordenada = word_toolkit::anagrama_canonic(p);
  	nat i = anagrames::hash(ordenada);
	//cout<<"i ="<<i<<endl;
	//cout<<"Antes = "<<_files_ocupades;
  	float factor_de_carrega = static_cast<float>(_files_ocupades)/static_cast<float>(_M);
	//cout<<"Despues = "<<_files_ocupades;
  	if (factor_de_carrega > 0.8){
  		//cout<<" "<<_files_ocupades;
  		//cout<<"redispersion"<<endl;
  		redispersio();
  	} 
	
	bool inserit = false;
	while (_taula[i] != NULL and not inserit){	
		if (ordenada == word_toolkit::anagrama_canonic(_taula[i]->_p)){
			//cout<<"Files ="<<_files_ocupades<<"M ="<<_M<<endl<<" "<<i<<endl;
			inserta_a_llista(_taula[i], p, i);
			inserit = true;
		}
		else{
			i = (i + 1)%_M;
		}
	}
	
	if (not inserit and _taula[i] == NULL){		// No hi ha res a la fila
		//cout<<"Files ="<<_files_ocupades<<" ""M ="<<_M<<endl<<i<<endl;
		_taula[i] = new node_hash;
		_taula[i]->_p = p;
		_taula[i]->_seg = NULL;
		_files_ocupades++;
	}
}

  /* Pre:  Cert
     Post: Retorna la llista de paraules p tals que anagrama_canonic(p)=a.
     Llança un error si les lletres de a no estan en ordre ascendent. */
  void anagrames::mateix_anagrama_canonic(const string& a, list<string>& L) const throw(error) {
   	nat e = 1;
    while (e  < a.size() ) {		//Si no es ascendente
        if (a[e] < a[e - 1]) throw error(21);
         e++;
    }
		// Calculamos el índice hash
		nat i = util::hash(a)%_M;
		bool trobat = false;
		while (not trobat){
			if (_taula[i] == NULL) return;
		 	if (word_toolkit::anagrama_canonic(_taula[i]->_p) == a) trobat = true;
		 	else i = (i + 1)%_M;
		}
		// Recorremos la lista enlazada en esa posición
		node_hash *p = _taula[i];
		while (p != NULL and trobat) {
			// Comparamos el anagrama canónico de la palabra almacenada con 'a'
			L.push_back(p->_p);  // Añadimos a la lista si coinciden
			p = p->_seg;
		}
	
    

}


  /* Gestió d'errors. */
  static const int NoEsCanonic = 21;
