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
 
     Abin(nat n);
     // Pre: cert
     // Post: Crea un arbre binari complert amb n nivells, on la informació
     // de cada node de l’arbre és el nivell a on està situat
 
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
 
     static Abin construir_arbre(nat nivell_actual, nat n);
 };

 template <typename T>
 Abin<T> Abin<T>::construir_arbre(nat nivell_actual, nat n){
    if (nivell_actual > n){
        return Abin<T>();
    }

    Abin<T> subarbre_esq = construir_arbre(nivell_actual + 1, n);
    Abin<T> subarbre_dret = construir_arbre(nivell_actual + 1, n);

    return Abin(subarbre_esq, nivell_actual, subarbre_dret);
 }

 template <typename T>
 Abin<T>::Abin(nat n){
    *this = construir_arbre(1, n);
 }
 