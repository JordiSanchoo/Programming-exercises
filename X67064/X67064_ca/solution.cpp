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
 
     // Retorna la segona clau.
     // Pre: El diccionari té com a mínim 2 claus.
     Clau segona() const;
 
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
 
     Clau segona(node *p) const;
 };

	template <typename Clau>
	Clau dicc<Clau>::segona(node *p) const{
		nat nodes_esq = 0;
		
		if (p->_esq != nullptr){
			nodes_esq = p->_esq->_n;
		}
		else nodes_esq = 0;
		
		if (nodes_esq >= 2) return segona(p->_esq);
		else if (nodes_esq == 1) return p->_k;
		else{
			node* aux = p;
			while (aux->_esq != nullptr){
				aux = aux->_esq;
			}
			return aux->_esq->_k;
		}
	}
	template <typename Clau>
	Clau dicc<Clau>::segona() const{
		return segona(_arrel, _arrel->_k);
	}
