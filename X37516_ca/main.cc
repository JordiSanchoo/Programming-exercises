#include <iostream>
#include <list>
#include <string>
using namespace std;
typedef unsigned int nat;

class dicc {
public:
    dicc();  // Constructora per defecte. Crea un diccionari buit.
    ~dicc(); // Destructora

    void insereix(const string &k);
    // Pre: True
    // Post: Insereix la clau k en el diccionari. Si ja hi era, no fa res.

    list<string> llista_ordenada_dec() const;
    // Pre: True
    // Post: Retorna una llista amb totes les claus ordenades decreixentment.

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

    // Mètode auxiliar per obtenir les claus en ordre decreixent
    void recorregut_decreixent(node* t, string clau_parcial, list<string>& resultat) const;
};

// Implementació del mètode auxiliar per recórrer l'arbre en ordre decreixent
void dicc::recorregut_decreixent(node* t, string clau_parcial, list<string>& resultat) const {
    if (t == NULL) return;

    // Primer recórrer el subarbre dret (simbols més grans)
    recorregut_decreixent(t->_dre, clau_parcial, resultat);

    // Afegir el caràcter actual a la clau parcial
    clau_parcial += t->_c;

    // Si és el final de la clau (caràcter especial '#'), afegir a la llista
    if (t->_c == '#') {
        resultat.push_back(clau_parcial);
    }

    // Després recórrer el subarbre central (següent símbol de la clau)
    recorregut_decreixent(t->_cen, clau_parcial, resultat);

    // Finalment recórrer el subarbre esquerre (simbols més petits)
    recorregut_decreixent(t->_esq, clau_parcial, resultat);
}

// Mètode públic per obtenir les claus ordenades de forma decreixent
list<string> dicc::llista_ordenada_dec() const {
    list<string> resultat;
    recorregut_decreixent(_arrel, "", resultat);
    return resultat;
}
dicc::dicc() : _arrel(NULL) {}

dicc::~dicc() {
  esborra_nodes(_arrel);
}

void dicc::esborra_nodes(node* t) {
  if (t != NULL) {
    esborra_nodes(t->_esq);
    esborra_nodes(t->_cen);
    esborra_nodes(t->_dre);
    delete t;
  }
}

dicc::node::node(const char &c, node* esq, node* cen, node* dre) :
	_c(c), _esq(esq), _cen(cen), _dre(dre) {
}

typename dicc::node* dicc::insereix(node *t, nat i, const string &k) {
  if (t == NULL) {
    t = new node(k[i]);
    try {
      if (i < k.length()-1) {
        t->_cen = insereix(t->_cen, i+1, k);
      }
    }
    catch (...) {
      delete t;
      throw;
    }
  } else {
    if (t->_c > k[i]) {
      t->_esq = insereix(t->_esq, i, k);
    }
    else if (t->_c < k[i]) {
      t->_dre = insereix(t->_dre, i, k);
    }
    else { // (t->_c == k[i])
      if (i < k.length()-1)
        t->_cen = insereix(t->_cen, i+1, k);
    }
  }
  return t;
}

void dicc::insereix (const string &k) {
  _arrel = insereix(_arrel, 0, k + '#'); // Símbol # és la marca de fi de clau
}

int main() {
  string input;
  dicc d;
  while (getline(cin, input)) {
    d.insereix(input);
  }

  list<string> l = d.llista_ordenada_dec();
  for (list<string>::iterator it = l.begin();
       it != l.end(); it++) {
    cout << *it << endl;
  }
  return 0;
}
