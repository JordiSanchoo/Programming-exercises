#include <cstdlib>
#include <vector>
using namespace std;
typedef unsigned int nat;

template <typename T>
class Arbre {

public:
  // Constructor
  Arbre(const T &x);

  // Tres grans.
  Arbre(const Arbre<T> &a);
  Arbre& operator=(const Arbre<T> &a);
  ~Arbre() throw();

  // Afegir darrer fill
  void afegir_darrer_fill(Arbre<T> &a);

  static const int ArbreInvalid = 400;

  vector<T> compta_elements_nivells() const;
  // PRE: Cert
  // POST: Retorna un vector amb el nombre d’elements de cada nivell de l’arbre.

private:
  Arbre(): _arrel(nullptr) {};
  struct node {
    T info;
    node* primf;
    node* seggerm;
  };
  node* _arrel;
  static node* copia_arbre(node* p);
  static void destrueix_arbre(node* p) throw();

  // Función estática para contar elementos por niveles
  static void compta_elements_nivells(node *p, int nivell_actual, vector<T>& v);
};

// Definición de la función recursiva
template <typename T>
void Arbre<T>::compta_elements_nivells(node *p, int nivell_actual, vector<T>& v) {
    if (p == nullptr) return;

    // Asegurar que el vector tiene suficiente espacio
    if (v.size() <= nivell_actual) v.resize(nivell_actual + 1, 0);

    // Contar el nodo actual en el nivel correspondiente
    v[nivell_actual]++;

    // Recorrer el hijo primario
    compta_elements_nivells(p->primf, nivell_actual + 1, v);

    // Recorrer el hermano
    compta_elements_nivells(p->seggerm, nivell_actual, v);
}

// Definición de la función principal que llama a la recursiva
template <typename T>
vector<T> Arbre<T>::compta_elements_nivells() const {
    vector<T> v;
    compta_elements_nivells(_arrel, 0, v);
    return v;
}

