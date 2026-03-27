#include <iostream>
#include <sstream>
#include <vector>
#include <cstddef>
using namespace std;
typedef unsigned int nat;

class Llista {
  // Llista simplement encadenada, sense fantasma i circular.

  public:
    Llista();
    // Pre: True
    // Post: El p.i. és una llista buida.

    Llista(const vector<int> &v);
    // Pre: True
    // Post: El p.i. conté els elements de v amb el mateix ordre.

    ~Llista();
    // Post: Destrueix els elements del p.i.

    nat longitud() const;
    // Pre: True
    // Post: Retorna el nombre d’elements del p.i.

    void mostra() const;
    // Pre: True
    // Post: Mostra el p.i. pel canal estàndard de sortida.

    void duplica_capicua();
    // Pre: True
    // Post: Es dupliquen tots els elements del p.i. obtenint una llista capicua
    // Exemple: [2 5 3 8 4] => [2 5 3 8 4 4 8 3 5 2]

  private:
    struct node {
      int info;  // Informació del node
      node *seg; // Punter al següent element
    };
    node *_prim; // Punter al primer element
    nat _long;   // Nombre d’elements

    // Aquí va l’especificació dels mètodes privats addicionals

};

void Llista::duplica_capicua(){

	node* paux = nullptr;
	node* pant = _prim;
	node* ptr = _prim->seg;
	
	while (ptr != _prim){
			
		node* pnou = new node;
		pnou->info = pant->info;
		
		if (pant == _prim){
			pnou->seg = _prim;
		}
		
		else{
			pnou->seg = paux;
		}
		paux = pnou;
		pant = ptr;
		ptr = ptr->seg;
	}
	node* pnou = new node;
	pnou->info = pant->info;
	pnou->seg = paux;
	pant->seg = pnou;
	
	_long*=2;
}

Llista::Llista() : _prim(NULL), _long(0) {}
   
Llista::Llista(const vector<int> &v) : _prim(NULL), _long(v.size()) {
  node *p = NULL, *pant = NULL;
  for (int i=0; i<v.size(); i++) {
    p = new node;
    p->info = v[i];
    p->seg = NULL;
    if (pant == NULL)
      _prim = p;
    else
      pant->seg = p;
    pant = p;
  }
  if (p != NULL)
    p->seg = _prim;
}

Llista::~Llista() {
  node *p, *pelim;
  if (_prim != NULL) {
    p = _prim->seg;
    while (p != _prim) {
      pelim = p;
      p = p->seg;
      delete pelim;
    }
    delete _prim;
  }
}

nat Llista::longitud() const {
  return _long;
}

void Llista::mostra() const {
  node *p = _prim;
  cout << "[";
  if (p != NULL) {
    cout << p->info;
    p = p->seg;
    while (p != _prim) {
      cout << " " << p->info;
      p = p->seg;
    }
  }
  cout << "]" << endl;
}


int main() {
  string linea;

  while (getline(cin, linea)) {
    istringstream ss(linea);
    vector<int> v;
    int n;
    while (ss >> n) {
      v.push_back(n);
    }
    Llista l(v);
    l.duplica_capicua();
    cout << l.longitud() << " ";
    l.mostra();
  }
  return 0;
}
