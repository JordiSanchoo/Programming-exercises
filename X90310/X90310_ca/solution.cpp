#include <iostream>
 using namespace std;
 typedef unsigned int nat;
 
 template <typename Clau>
 class dicc {
   // Diccionari implementat en un BST on les claus poden estar repetides.
 
   public:
     // Constructora per defecte. Crea un diccionari buit.
     dicc();
 
     // Destructora
     ~dicc();
 
     // Imprimeix el contingut del diccionari: Nombre d’elements i
     // totes les claus de més petita a més gran separades per un espai
     void print() const;
 
     void insereix(const Clau &k);
     // Pre: Cert
     // Post: Insereix la clau k en el diccionari.
 
     nat quantes(const Clau &k) const;
     // Pre: Cert
     // Post: Retorna el nombre de claus iguals a k
 
   private:
     struct node {
       Clau _k;      // Clau
       nat _v;		 // Numero vegades
       node* _esq;   // fill esquerre
       node* _dret;  // fill dret
     };
     node *_arrel;
     nat _n;       // Nombre d’elements del diccionari
 
     // Elimina els nodes del subarbre apuntat per p
     static void esborra_nodes(node* p);
     // Imprimeix ordenades les claus del subarbre apuntat per p
     static void print(node* p);
 
     node* insereix(const Clau &k, node* p);
     nat quantes(const Clau &k, node* p) const;
 };
 
 
 template <typename Clau>
 typename dicc<Clau>::node* dicc<Clau>::insereix(const Clau &k, node *p){
 	
 	if (p == nullptr){
 		node *pnou = new node;
 		pnou->_k = k;
 		pnou->_v = 1;
 		pnou->_esq = nullptr;
 		pnou->_dret = nullptr;
 		_n++;
 		return pnou;
 	}
 	
 	if (k < p->_k) {
        p->_esq = insereix(k, p->_esq);
    } else{
        p->_dret = insereix(k, p->_dret);
    }
       
 	return p;
 }
 
 template <typename Clau>
 void dicc<Clau>::insereix(const Clau &k){
 	_arrel = insereix(k, _arrel);
 }
 
 template <typename Clau>
 nat dicc<Clau>::quantes(const Clau &k, node* p) const{
 	if (p == nullptr) return 0;
 	if (p->_k == k) return 1 + quantes(k, p->_dret);
    if (k < p->_k) return quantes(k, p->_esq);
    return quantes(k, p->_dret);
 	
 }
 
 template <typename Clau>
 nat dicc<Clau>::quantes(const Clau &k) const{
 	return quantes(k, _arrel);
 }
