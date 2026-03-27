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
 
     // Modifica el contingut de l’arbre per tal de guardar a cada node la quantitat de
     // nodes del seu subarbre.
     void arbre_quantitats();
 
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
 
     void arbre_quantitats(node* p);
 };
 
 template <typename T>
 void Abin<T>::arbre_quantitats(node* p){
 	if (p == nullptr) return;
 	arbre_quantitats(p->f_esq);
 	arbre_quantitats(p->f_dret);
 	
 	if (p->f_esq == nullptr && p->f_dret == nullptr) p->info = 1;
 	else {
 		T suma = 0;
 		if (p->f_esq != nullptr) suma += p->f_esq->info;
 		if (p->f_dret != nullptr) suma += p->f_dret->info;
 		p->info = suma+1;
 	}
 	
 	
 }
 
 template <typename T>
 void Abin<T>::arbre_quantitats(){
 	arbre_quantitats(_arrel);
 }
