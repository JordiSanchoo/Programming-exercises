#include <cstdlib>
using namespace std;
typedef unsigned int nat;

template <typename T>
class heap {
  public:
    heap(): _arrel(NULL), _nelems(0) {};
    // Pre: Cert
    // Post: El resultat és un heap sense cap element

    heap(heap<T> &he, const T &x, heap<T> &hd);
    // Pre: Cert
    // Post: El resultat és un heap amb x com arrel, he com a fill
    // esquerre i hd com a fill dret. No fa còpia dels heaps he i hd

    heap(const heap<T> &h);
    // Pre: Cert
    // Post: Crea un heap que és una còpia de h

    ~heap();
    // Pre: Cert
    // Post: El heap ha estat destruït

    bool empty() const;
    // Pre: Cert
    // Post: Retorna un booleà indicant si el heap està buit

    T min() const;
    // Pre: El heap no és buit
    // Post: Retorna l’element mínim del heap

    void elim_min();
    // Pre: El heap no és buit
    // Post: S’ha eliminat l’element mínim del heap o qualsevol d’ells si està repetit

  private:
    struct node {
      node* fesq;  // Punter al fill esquerre
      node* fdret; // Punter al fill dret
      node* pare;  // Punter al pare
      T info;
    };
    node* _arrel; // Arrel de l’arbre binari del heap
    int _nelems;  // Nombre d’elements del heap

    static node* copia_nodes(node* m, node *n_pare);
    static void esborra_nodes(node* m);

    void ultim(node* &ult, node* &pare_ult) const;
    // Pre: Cert
    // Post: ult conté el punter de l’últim element del heap (NULL si està buit)
    // pare_ult conté el punter del pare de l’últim element del heap (NULL si no en té)

	void elim_min(node* p);
};
	
	template <typename T>
	void heap<T>::elim_min(node* p){
		if (_nelems == 1){
			delete p;
			_arrel = nullptr;
			_nelems = 0;
			return;
		}
		node* pUlt = nullptr;
		node* pareUlt = nullptr;
		ultim(pUlt, pareUlt);
		_arrel->info = pUlt->info;
		
		//Borramos el ultimo elemento
		if (pareUlt->fesq == pUlt) pareUlt->fesq = nullptr;
		else pareUlt->fdret = nullptr;
		delete pUlt;
		--_nelems;
		
		bool trobat = false;
		node* ptr = _arrel;
		while (!trobat){
			node* menor = ptr;
			
			if (ptr->fesq != nullptr && ptr->fesq->info < menor->info){
				menor = ptr->fesq;
			}
			if (ptr->fdret != nullptr && ptr->fdret->info < menor->info){
				menor = ptr->fdret;
			}
			if (menor == ptr) trobat = true;
			else{
				T aux = ptr->info;
				ptr->info = menor->info;
				menor->info = aux;

				ptr = menor;       
			}
		}
	}
	
	template <typename T>
	void heap<T>::elim_min(){
		elim_min(_arrel);
	}


