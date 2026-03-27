#include <cstddef>
using namespace std;
typedef unsigned int nat;

class Llista {
  // Llista simplement encadenada, sense fantasma i circular.

  public:
    Llista();
    // Pre: True
    // Post: El p.i. és una llista buida.

    Llista(nat n);
    // Pre: n > 0
    // Post: El p.i. és una llista de n elements que contenen els naturals de 1 a n ordenadament.

    ~Llista();
    // Post: Destrueix els elements del p.i.

    nat longitud() const;
    // Pre: True
    // Post: Retorna el nombre d’elements del p.i.

    void mostra() const;
    // Pre: True
    // Post: Mostra el p.i. pel canal estàndard de sortida.

    void josephus(nat k);
    // Pre: k > 0, p.i. conté un o més elements
    // Post: Al p.i. s’han eliminat un de cada k elements fins que només en queda un.

  private:
    struct node {
      int info;  // Informació del node
      node *seg; // Punter al següent element
    };
    node *_prim; // Punter al primer element
    nat _long;   // Nombre d’elements

    // Aquí va l’especificació dels mètodes privats addicionals
};

	Llista::Llista(nat n){
		node *pant = nullptr;
		node *pact = nullptr;
		
		for (nat i = 1; i <= n; ++i){
		
			node *pnou = new node;
			if (pant == nullptr){
				pnou->info = i;
				pnou->seg = nullptr;
				_prim = pnou;
				pact = pnou;
			}
			else{
				pnou->info = i;
				pnou->seg = nullptr;
				pact = pnou;
				pant->seg = pnou;
			}
			pant = pact;
			pact = pact->seg;
		}
		pant->seg = _prim;
		_long = n;
	}
	
	void Llista::josephus(nat k){
		
		node *pelim = _prim;
		node *pant = nullptr;
		
		while (_long > 1){
			if (k != 1){
				for (nat i = 1; i < k; i++){
					pant = pelim;
					pelim = pelim->seg;
				}
		
				pant->seg = pelim->seg;
				delete pelim;
				pelim = pant->seg;
			}
			else{
				pant = pelim;
				pelim = pelim->seg;
				delete pant;
			}
			--_long;		
		}
		
		_prim = pelim;
		_prim->seg = _prim;
	}
	
	
	
	
	
	
	
	
	
	
