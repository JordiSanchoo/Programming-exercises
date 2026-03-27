#include <iostream>
 using namespace std;
 typedef unsigned int nat;
 
 class dicc {
   // Taula de dispersió amb direccionament obert fent sondeig lineal.
   public:
     dicc(nat m);
     // Pre: m > 0
     // Post: Crea un diccionari buit en una taula de dispersió de mida m
 
     ~dicc();
     // Pre: Cert
     // Post: Destrueix el diccionari
 
     nat quants() const;
     // Pre: Cert
     // Post: Retorna quants elements (claus) té el diccionari.
 
     void print() const;
     // Pre: Cert
     // Post: Imprimeix per cout del contingut de la taula de dispersió
 
     void insereix(const int &k);
     // Pre: Cert
     // Post: Insereix la clau k en el diccionari. Si ja hi era, no fa res.
     // Redimensiona la taula de dispersió amb una mida el doble que 
     // l’anterior més un si el factor de càrrega és superior a 0.8
 
     float factor_de_carrega() const;
     // Pre: Cert
     // Post: Retorna el factor de càrrega de la taula de dispersió
 
     void redispersio();
     // Pre: Cert
     // Post: Redimensiona la taula de dispersió amb una mida el doble que 
     // l’anterior més un (_M passa a ser 2*_M+1)
 
   private:
     enum Estat {lliure, esborrat, ocupat};
     struct node_hash {
       int   _k;    // Clau
       Estat _est;
     };
     node_hash *_taula;  // Taula amb les claus del diccionari
     nat _M;             // Mida de la taula
     nat _quants;        // Nº d’elements guardats al diccionari
 
     static long const MULT = 31415926;
 
     static long h(int k);
     // Pre: Cert
     // Post: Retorna un valor de dispersió entre 0 i LONG_MAX a partir de k
 
     nat busca_node(const int &k) const;
     // Pre: Cert
     // Post: Retorna la posició on es troba l’element amb la clau k o,
     // en cas que no trobi la clau, la primera posició no ocupada.
     
 
 };
 
 	float dicc::factor_de_carrega() const{
 		return float(_quants) / float(_M);
 	}
 	void dicc::redispersio(){
 		nat nova_M = (2 * _M) + 1;
 		node_hash *nova_taula;
 		nova_taula = new node_hash[nova_M];
 		
 		// Creem nova taula
 		for (nat i=0; i < nova_M; ++i) {
		nova_taula[i]._est = lliure;
	  	}
	  	
	  	//Assignem valors a la nova taula
	  	for (nat i = 0; i < _M; i++){
	  		nat nou_idx = 0;
	  		if (_taula[i]._est == ocupat){
	  		 	nou_idx = h(_taula[i]._k) % nova_M;
	  		 	// Sondeig lineal
				while (nova_taula[nou_idx]._est == ocupat){
				  	nou_idx = (nou_idx+1) % nova_M;
				}
	  		 	nova_taula[nou_idx]._k = _taula[i]._k;
	  		 	nova_taula[nou_idx]._est = ocupat;
	  		}	
	 	}
	 	
	 	delete[] _taula;
	 	_taula = nova_taula;
	 	_M = nova_M;
 	}
 	
 	
