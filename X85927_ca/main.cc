#include <iostream>
using namespace std;
typedef unsigned int nat;

class dicc {
  public:
    dicc();  // Constructora per defecte. Crea un diccionari buit.
    ~dicc(); // Destructora

    void insereix(const string &k);
    nat quantes_comencen(string prefix) const;
    // Pre: cert
    // Post: Retorna el número de claus que comencen amb el prefix donat.

  private:
    struct node {
      char _c;    // Símbol posició i-èssima de la clau
      node* _esq; // Fill esquerra, apunta a símbols mateixa posició formant un BST
      node* _cen; // Fill central, apunta a símbols següent posició
      node* _dre; // Fill dret, apunta a símbols mateixa posició formant un BST
      node(const char &c, node* esq = nullptr, node* cen = nullptr, node* dre = nullptr);
    };
    node* _arrel;
    static void esborra_nodes(node* t);
    static node* insereix(node *t, nat i, const string &k);

    // Funció auxiliar per comptar les claus a partir d'un node
    void compta_claus(node* t, nat& contador) const;
};

// Implementació de la funció compta_claus
void dicc::compta_claus(node* t, nat& contador) const {
  if (t == nullptr) return;

  // Si arribem a la marca de fi de la clau ('#'), comptem una clau
  if (t->_c == '#') {
    contador++;
  }

  // Recórrer el fill central (segueix la clau)
  compta_claus(t->_cen, contador);

  // Recórrer els fills esquerra i dreta (per veure altres possibles claus amb la mateixa prefix)
  compta_claus(t->_esq, contador);
  compta_claus(t->_dre, contador);
}

// Implementació de la funció quantes_comencen
nat dicc::quantes_comencen(string prefix) const {
  node* current = _arrel;
  nat i = 0;

  // Recórrer l'arbre seguint el prefix
  while (current != nullptr && i < prefix.length()) {
    if (current->_c > prefix[i]) {
      current = current->_esq;
    }
    else if (current->_c < prefix[i]) {
      current = current->_dre;
    }
    else {  // current->_c == prefix[i]
      current = current->_cen;
      i++;
    }
  }

  // Si hem trobat el prefix complet, comptem les claus
  nat contador = 0;
  if (current != nullptr) {
    compta_claus(current, contador);
  }

  return contador;
}

dicc::dicc() : _arrel(nullptr) {}

dicc::~dicc() {
  esborra_nodes(_arrel);
}

void dicc::esborra_nodes(node* t) {
  if (t != nullptr) {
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
  if (t == nullptr) {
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

  while (cin >> input) {
    if (input == "----------") break;
    d.insereix(input);
  }

  getline(cin, input); // Llegeix darrer canvi de línea (\n)

  while (getline(cin, input)) {
    cout << d.quantes_comencen(input) << " comencen per " << input << endl;
  }

  return 0;
}

