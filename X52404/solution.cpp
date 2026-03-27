#include <cstdlib>
#include <iostream>
using namespace std;
typedef unsigned int nat;
 
template <typename T>
class Abin {
    public:
        Abin(): _arrel(NULL) {};
        // Pre: cert
        // Post: el resultat és un arbre sense cap element
        Abin(Abin<T> &ae, const T &x, Abin<T> &ad);
        // Pre: cert
        // Post: el resultat és un arbre amb un element i dos subarbres
    
        // Les tres grans
        Abin(const Abin<T> &a);
        ~Abin();
        Abin<T>& operator=(const Abin<T>& a);
    
        // operador << d’escriptura
        template <class U> friend std::ostream& operator<<(std::ostream&, const Abin<U> &a);
    
        // operador >> de lectura
        template <class U> friend std::istream& operator>>(std::istream&, Abin<U> &a);
    
        // Modifica el contingut de l’arbre per tal de guardar a cada node la suma dels
        // nodes del seu subarbre.
        void arbre_sumes();
 
   private:
        struct node {
            node* f_esq;
            node* f_dret;
            T info;
     };
    node* _arrel;
    static node* copia_nodes(node* m);
    static void esborra_nodes(node* m);
    static void print_nodes(node* m, ostream &os, string d1);
 
    static void arbre_sumes(node* p);
};

template <typename T>
void Abin<T>::arbre_sumes(node* p){
	if (p == nullptr) return;
	
	if (p->f_esq != nullptr) arbre_sumes(p->f_esq);
	if (p->f_dret != nullptr) arbre_sumes(p->f_dret);
	
	T vd = 0; T ve = 0;
	T suma = 0;
	if (p->f_esq != nullptr) ve = p->f_esq->info;
	if (p->f_dret != nullptr) vd = p->f_dret->info;
	suma = ve + vd;
	p->info += suma;
}

// Modifica el contingut de l’arbre per tal de guardar a cada node la suma dels
// nodes del seu subarbre.
template <typename T>
void Abin<T>::arbre_sumes(){
    arbre_sumes(_arrel);
}
