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

    // Retorna la penúltima clau.
    // Pre: El diccionari té com a mínim 2 claus.
    Clau penultima() const;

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

    Clau penultima(node* p) const;
};

	template <typename Clau>
	Clau dicc<Clau>::penultima(node* p) const{
		
		node* pare = nullptr;
		while (p->_dret != nullptr){
			pare = p;
			p = p->_dret;
		}
		if (pare == nullptr){
			if (p->_esq->_n == 1){
				return p->_esq->_k;
			}
			else return p->_esq->_dret->_k;
		} 
		else if (p->_esq != nullptr) return p->_esq->_k;
		else return pare->_k;
	}
	
	template <typename Clau>
	Clau dicc<Clau>::penultima() const{
		return penultima(_arrel);
	}
