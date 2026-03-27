#include <iostream>
 using namespace std;
 typedef unsigned int nat;
 
 class dicc {
   // Taula de dispersió sinònims encadenats indirectes
   // Les llistes de sinònims estan ordenades per clau
   public:
     // Constructora per defecte. Crea un diccionari buit
     // en una taula de dispersió de mida m > 0
     dicc(nat m);
 
     // Destructora
     ~dicc();
 
     // Retorna quants elements (claus) té el diccionari.
     nat quants() const;
 
     // Impressió per cout de totes les claus del diccionari segons l’ordre
     // en que estan a cadascuna de les llistes encadenades indirectes
     void print() const;
 
     // Pre: Cert
     // Post: Insereix la clau k en el diccionari. Si ja hi era, no fa res.
     // Redimensiona la taula de dispersió amb una mida el doble que 
     // l’anterior més un si el factor de càrrega és superior a 0.8
     void insereix(const int &k);
 
     // Pre: Cert
     // Post: Retorna el factor de càrrega de la taula de dispersió
     float factor_de_carrega() const;
 
     // Pre: Cert
     // Post: Redimensiona la taula de dispersió amb una mida el doble que 
     // l’anterior més un (_M => 2*_M+1)
     void redispersio();
 
   private:
     struct node_hash {
       int _k;           // Clau
       node_hash* _seg;
     };
     node_hash **_taula; // Taula amb punters a les llistes de sinònims
     nat _M;             // Mida de la taula
     nat _quants;        // Nº d’elements guardats al diccionari
 
     static long const MULT = 31415926;
 
     // Calcula un valor de dispersió entre 0 i LONG_MAX a partir de k
     static long h(int k);
 
     // Destrueix la llista de nodes apuntats per p
     static void esborra_nodes(node_hash *p);
 
     // Aquí va l’especificació dels mètodes privats addicionals
 
 };
 
 float dicc::factor_de_carrega() const{
 	return static_cast<float>(_quants) / static_cast<float>(_M);
 }
 
 void dicc::redispersio(){
 	nat nou_M = _M * 2 + 1;
 	node_hash **nova_taula = new node_hash*[nou_M];
 	
 	// Inicializar los punteros de la nueva tabla a nullptr
 	for (nat i = 0; i < nou_M; i++){
 		nova_taula[i] = nullptr;
 	}
 	
 	// Reasignamos los nodos de la tabla vieja a la nueva
 	for (nat i = 0; i < _M; i++){
 		node_hash *pact = _taula[i];
 			
 			while (pact != nullptr){
 				// Calculamos nuevo indice
 				nat index = h(pact->_k) % nou_M;
 			
	 			//Creamos nuevo nodo
	 			node_hash *pnou = new node_hash;
	 			pnou->_k = pact->_k;
	 			pnou->_seg = nullptr;
	 			
	 			// Insertar el nodo en la nueva lista, manteniendo el orden ascendente
		        if (nova_taula[index] == nullptr || nova_taula[index]->_k > pnou->_k) {
		            // Primer elemento
		            pnou->_seg = nova_taula[index];
		            nova_taula[index] = pnou;
		        } 
		        else {	
		        	// El resto de elementos
		            node_hash *current = nova_taula[index];
		            while (current->_seg != nullptr && current->_seg->_k < pnou->_k) {
		                current = current->_seg;
		            }
		            // Insertamos el nuevo nodo
		            pnou->_seg = current->_seg;
		            current->_seg = pnou;
		        }
		        
		        // Avanzamos en la lista de la tabla vieja
		        pact = pact->_seg;
 			
 		}
 	}
 	for (nat i = 0; i < _M; ++i) {
        esborra_nodes(_taula[i]);
    }
 	delete[] _taula;
 	_taula = nova_taula;
 	_M = nou_M;
 }
 
 
