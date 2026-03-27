#include "diccionari.hpp"
/* Pre:  Cert 
Post: Construeix un diccionari que conté únicament una paraula:
la paraula buida. */
diccionari::diccionari() throw(error){
	node *p = new node;
	p->_esq = NULL;
	p->_cent = NULL;
	p->_dret = NULL;
	p->_c = '#';
	_arrel = p;
	_quants = 1;
}

/* Tres grans. Constructor per còpia, operador d'assignació i destructor. */
diccionari::diccionari(const diccionari& D) throw(error){
	_quants = D._quants;
	_arrel = copia_dicc(D._arrel);
}  

//Eliminem primer els nodes per no emmagatzemar nodes a memòria que no necessitem.
diccionari& diccionari::operator=(const diccionari& D) throw(error){
	
	if (this != &D){
		elimina_nodes(_arrel);
		_arrel = copia_dicc(D._arrel);
		_quants = D._quants;
	}

	return *this;
}
diccionari::~diccionari() throw(){
	elimina_nodes(_arrel);
}
	
// Pre: Cert
// Post: Copia els nodes
// Cost: Lineal O(n)
diccionari::node* diccionari::copia_dicc(node *p){
	if (p == NULL) return NULL;	
	node *pnou = new node;	// Creem el nou node
	pnou->_c = p->_c;
	pnou->_esq = copia_dicc(p->_esq);	// Crides recursives a subarbres
	pnou->_cent = copia_dicc(p->_cent);
	pnou->_dret = copia_dicc(p->_dret);	
return pnou;
}
	
// Pre: Cert
// Post: Elimina els nodes
// Cost: Lineal O(n)
void diccionari::elimina_nodes(node *p){
	if (p != NULL){
		elimina_nodes(p->_esq);
		elimina_nodes(p->_cent);
		elimina_nodes(p->_dret);
		delete p;	
	}
}
	
/* Pre:  Cert 
Post: Afegeix la paraula p al diccionari; si la paraula p ja
formava part del diccionari, l'operació no té cap efecte. */
void diccionari::insereix(const string& p) throw(error){
  	if (not p.empty() ) _arrel = rinsereix(_arrel, p, 0);
}

diccionari::node* diccionari::rinsereix(node *p, const string& s, nat i){ 
	if (p!= NULL and p->_c == '#' and i == s.size() ) return p;
	else if (p == NULL){

		p = new node;
		p->_esq = p->_cent = p->_dret = NULL;
		if (i < s.size() ){ //no he acabado de inserir
			p->_c = s[i];
			p->_cent = rinsereix(p->_cent, s, i+1);
		} 
		else{
			p->_c = '#'; //acabado
			_quants++;
		} 
	}
	else{
	  	if (p->_c > s[i]) p->_esq = rinsereix(p->_esq, s, i); //la letra es mas pequeña
		else if (p->_c < s[i]) p->_dret = rinsereix(p->_dret, s, i); //la letra es mas grande
		else if (p->_c != '#') p->_cent = rinsereix(p->_cent, s, i+1);
	}

  	
  	return p;
}
	
/* Pre:  Cert 
Post: Retorna el prefix més llarg de p que és una paraula que
pertany al diccionari, o dit d'una forma més precisa, retorna la
paraula més llarga del diccionari que és prefix de p. */
string diccionari::prefix(const string& p) const throw(error){
  	string prefijoAct="";
  	string prefijoValido = "";
  	nat i=0;
  	prefixaux(_arrel, i, p, prefijoAct, prefijoValido);
  	return prefijoValido;
}

void diccionari::prefixaux(node *ptr, nat i, const string &p, string &prefijoAct, string &prefijoValido) const{
	
	if (ptr != NULL and i <= p.size() ){
	
		if (ptr->_c == '#'){
			prefijoValido = prefijoAct;
			prefixaux(ptr->_dret, i, p, prefijoAct, prefijoValido);
		}
		else if (ptr->_c == p[i]){
			prefijoAct += p[i];
			node *buscafin = ptr->_cent;
			while (buscafin != NULL and buscafin->_c != '#'){
				buscafin = buscafin->_esq;
			}
			if (buscafin != NULL){ //llega a #
				prefijoValido = prefijoAct;
			}
			
			prefixaux(ptr->_cent, i+1, p, prefijoAct, prefijoValido);
		}
		
		else if (ptr->_c > p[i]){
			prefixaux(ptr->_esq, i, p, prefijoAct, prefijoValido);

		}
		else if (ptr->_c < p[i]){
			prefixaux(ptr->_dret, i, p, prefijoAct, prefijoValido);
		}
		
	}
	
}
  
  /* Pre:  Cert 
     Post: Retorna la llista de paraules del diccionari que satisfan
     el patró especificat en el vector d'strings q, en ordre
     alfabètic ascendent. */
void diccionari::satisfan_patro(const vector<string>& q, list<string>& L) const throw(error){
	string palabra="";
	satisfa(_arrel, 0, q, L, palabra);	
}

void diccionari::satisfa(node *p, nat i, const vector<string>& q, list<string>& L, string palabra) const {
	if (p != NULL){
		satisfa(p->_esq, i, q, L, palabra);
		if (p->_c == '#'){
			if (i == q.size() ) L.push_back(palabra);
		}
		else {	
			if (i < q.size() and conte(q[i], p->_c) ){ 
				satisfa(p->_cent, i+1, q, L, palabra + p->_c);
			}
		}
		satisfa(p->_dret, i, q, L, palabra);
	}
}

bool diccionari::conte(const string &s, char c) const{
	bool trobat = false;
	nat i = 0;
	while (not trobat and i < s.size()){
		if (s[i] == c ) trobat = true;
		i++;
	}
	if (trobat) cout<<c<<" ";
	return trobat;
}

  /* Pre:  Cert 
     Post: Retorna una llista amb totes les paraules del diccionari 
     de longitud major o igual a k en ordre alfabètic ascendent. */
void diccionari::llista_paraules(nat k, list<string>& L) const throw(error){
	string paraula="";
	llista_paraules_aux(_arrel, k, L, paraula);
}

void diccionari::llista_paraules_aux(node *p, nat k, list<string>& L, string palabra) const{
	if (p != NULL) {		
	   	llista_paraules_aux(p->_esq, k, L, palabra);        
        if (p->_c == '#') {
        	if (palabra.size() >= k) L.push_back(palabra);        
        }
        
        else {
        	string novaPar = palabra + p->_c;
        	llista_paraules_aux(p->_cent, k, L, novaPar);
        } 
        
        llista_paraules_aux(p->_dret, k, L, palabra);

    }
}

  /* Pre:  Cert 
     Post: Retorna el nombre de paraules en el diccionari. */
nat diccionari::num_pal() const throw(){
  	return _quants;
}
  
  
  
  
