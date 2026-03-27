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
 
     // Modifica el contingut de l’arbre per tal de guardar a cada node el màxim dels nodes
     // del seu subarbre.
     void arbre_maxims();
 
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
 
     int arbre_maxims(node *p);
 };
 
 template <typename T>
 int Abin<T>::arbre_maxims(node *p){
 	
 	if (p == nullptr) return 0;
 	if (p->f_esq == nullptr && p->f_dret == nullptr) return p->info;
 	
 	int max_esq = arbre_maxims(p->f_esq);
 	int max_dret = arbre_maxims(p->f_dret);
 	
 	p->info = max(p->info, max(max_esq, max_dret));
 	
 	return p->info;
 }
 
 template <typename T>
 void Abin<T>::arbre_maxims(){
 	arbre_maxims(_arrel);
 }
