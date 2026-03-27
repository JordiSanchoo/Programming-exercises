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
       char _c;    // Símbol posició i-èssima de la clau
       node* _esq; // Fill esquerra, apunta a símbols mateixa posició formant un BST
       node* _cen; // Fill central, apunta a símbols següent posició
       node* _dre; // Fill dret, apunta a símbols mateixa posició formant un BST
       node(const char &c, node* esq = NULL, node* cen = NULL, node* dre = NULL);
     };
     node* _arrel;
 
     static void esborra_nodes(node* t);
     static node* insereix(node *t, nat i, const string &k);
     static void freq_longituds(const node *p, int long_act, vector<nat>& freq_longituds);
 };
 
 vector<nat> dicc::freq_longituds() const{
 	vector<nat> freq;
 	freq_longituds(_arrel, 0, freq);
 	return freq;
 }
 
 void dicc::freq_longituds(const node *p, int long_act, vector<nat>& v){
 	
 	if (p == nullptr) return;
 	if (p->_c == '#'){
 		if (v.size() <= long_act){
 			v.resize(long_act+1, 0);
 		}
 		v[long_act]++;
 	}
 	freq_longituds(p->_esq, long_act, v);
 	freq_longituds(p->_cen, long_act+1, v);
 	freq_longituds(p->_dre, long_act, v);
 }
