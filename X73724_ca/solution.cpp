#include <iostream>
 using namespace std;
 typedef unsigned int nat;
 
 template <typename Clau>
 class dicc {
 
   public:
     // Constructora per defecte. Crea un diccionari buit.
     dicc();
 
     // Destructora
     ~dicc();
 
     // Insereix la clau k en el diccionari. Si ja hi era, no fa res.
     void insereix(const Clau &k);
 
     // Retorna quants elements (claus) té el diccionari.
     nat quants() const;
 
     // Pre: La clau k existeix al diccionari i té successor.
     // Post: Retorna la clau successora de la clau k.
     Clau successor(const Clau &k) const;
 
   private:
     struct node {
       Clau _k;      // Clau
       node* _esq;   // fill esquerre
       node* _dret;  // fill dret
       nat _n;       // Nombre de nodes del subarbre
       node(const Clau &k, node* esq = NULL, node* dret = NULL);
     };
     node *_arrel;
 
     static void esborra_nodes(node* m);
     static node* insereix_bst(node *n, const Clau &k, bool &ins);
 
     Clau successor(node* p, const Clau &k) const;
 };
 
 template <typename Clau>
 Clau dicc<Clau>::successor(node* p, const Clau &k) const{
 	node* pare = nullptr;
 	node* avi = nullptr;
 	
 	//Encontramos k
 	while (p->_k != k){
 		avi = pare; 
 		if (k > p->_k){
 			p = p->_dret;
 		} 
 		else if (k < p->_k){
 			pare = p;
 			p = p->_esq;
 		} 
 	}
 	
 	if (p->_dret == nullptr){
 		if (pare > avi) return pare->_k;
 		else return avi->_k;
 	}
 	else {
 		p = p->_dret;
 		while (p->_esq != nullptr){
			p = p->_esq;
		}
		return p->_k;
 	}
 }
 
 template <typename Clau>
 Clau dicc<Clau>::successor(const Clau &k) const{
 	return successor(_arrel, k);
 }
