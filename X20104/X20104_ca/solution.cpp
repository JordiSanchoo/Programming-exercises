#include <iostream>
 #include <vector>
 using namespace std;
 typedef unsigned int nat;
 
 class dicc {
   public:
     // Constructora per defecte. Crea un diccionari buit.
     dicc();
 
     // Destructora
     ~dicc();
 
     // Insereix la clau k en el diccionari. Si ja hi era, no fa res.
     void insereix(const string &k);
 
     vector<nat> freq_longituds() const;
     // Pre: True
     // Post: Retorna un vector amb les freqüències de les longituds de les claus.
     // La mida del vector és igual a la longitud de la clau més llarga més un. 
 
   private:
     struct node {
       char _c;   // Símbol posició i-èssima de la clau
       node* _pf; // Primer fill, apunta a símbols de la següent posició
       node* _sg; // Següent germà, apunta a símbols de la mateixa posició
       node(const char &c, node* pf = NULL, node* sg = NULL);
     };
     node* _arrel;
 
     static void esborra_nodes(node* t);
     static node* insereix(node *t, nat i, const string &k);
     void freq_long(node* p, nat longitud, vector<nat>& v) const;
 };
 
 vector<nat> dicc::freq_longituds() const{
 	vector<nat> v;
 	freq_long(_arrel, 0, v);
 	return v;
 }
 void dicc::freq_long(node* p, nat longitud, vector<nat>& v) const{
 	if (p == nullptr) return;
 	if (p->_c == '#') {
 		if (v.size() <= longitud){
 			v.resize(longitud+1, 0);
 		}
 		++v[longitud];
 	}
 	freq_long(p->_pf, longitud+1, v);
 	freq_long(p->_sg, longitud, v);
 }
 
 

