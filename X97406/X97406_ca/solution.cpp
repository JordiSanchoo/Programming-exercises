#include <iostream>
 using namespace std;
 typedef unsigned int nat;
 
 class dicc {
   public:
     dicc();  // Constructora per defecte. Crea un diccionari buit.
 
     ~dicc(); // Destructora
 
     // Insereix la clau k en el diccionari. Si ja hi era, no fa res.
     void insereix(const string &k);
 
     nat quantes_comencen(string inicials) const;
     // Pre: inicials no conté el char ’#’
     // Post: Retorna el nº de claus que comencen per algun dels caràcters que conté inicials
 
   private:
     struct node {
       char _c;    // Símbol posició i-èssima de la clau
       node* _esq; // Fill esquerra, apunta a símbols mateixa posició formant un BST
       node* _cen; // Fill central, apunta a símbols següent posició
       node* _dre; // Fill dret, apunta a símbols mateixa posició formant un BST
       node(const char &c, node* esq = NULL, node* cen = NULL, node* dre = NULL);
     };
     node* _arrel;
     static void esborra_nodes(node* t);
     static node* insereix(node *t, nat i, const string &k);
     node* busca_node(node* p, char lletra) const;
     nat comptador(node* p) const;
 };
 
	nat dicc::quantes_comencen(string inicials) const{
		nat quants = 0;
		for (int i = 0; i < inicials.size(); i++){
			node* ptr = busca_node(_arrel, inicials[i]);
			quants += comptador(ptr);
		}
		
		return quants;
	}
	
	typename dicc::node* dicc::busca_node(node* p, char lletra) const{
		if (p == nullptr) return nullptr;
		if (lletra > p->_c) return busca_node(p->_esq, lletra);
		else if (lletra < p->_c) return busca_node(p->_dre, lletra);
		else return p;
	}
	
	nat dicc::comptador(node* p) const{
		
		if (p == nullptr) return 0;
		nat compt = 0;
		if (p->_c == '#') compt++;
		
		compt += comptador(p->_esq);
    	compt += comptador(p->_cen);
    	compt += comptador(p->_dre);
		
		return compt;
	}
	
	
