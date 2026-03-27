#include <iostream>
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

    nat quantes_interval(string inicial, string final) const;
    // Pre: Les claus inicial i final estan en el diccionari
    // Post: Retorna el nombre de claus que compleixen: inicial <= clau <= final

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

    nat quantes_interval(node* t, const string &inicial, const string &final, string clau_actual) const;
};

nat dicc::quantes_interval(string inicial, string final) const {
  return quantes_interval(_arrel, inicial, final, "");
}

nat dicc::quantes_interval(node* t, const string &inicial, const string &final, string clau_actual) const {
  if (t == NULL) return 0;

  nat count = 0;
  if (t->_c != '#') {
    clau_actual += t->_c;
  }

  if (clau_actual >= inicial && clau_actual <= final && t->_c == '#') {
    count++;
  }

  if (clau_actual < final) {
    count += quantes_interval(t->_esq, inicial, final, clau_actual);
    count += quantes_interval(t->_cen, inicial, final, clau_actual);
    count += quantes_interval(t->_dre, inicial, final, clau_actual);
  }

  return count;
}

#include <sstream>
using namespace std;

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
  string input, inicial, final;
  dicc d;
  cin >> input;
  while (input != "----------") {
    d.insereix(input);
    cin >> input;
  }

  while (cin >> inicial >> final) {
    cout << d.quantes_interval(inicial, final) << " claus entre " << inicial << " i " << final << endl;
  }
  return 0;
}
