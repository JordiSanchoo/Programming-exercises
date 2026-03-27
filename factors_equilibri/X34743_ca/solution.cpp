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
 
     // Modifica el contingut de l’arbre per tal de guardar a cada node el factor
     // d’equilibri (diferència entre l’altura fill esquerra i l’altura fill dret).
     void arbre_factors_equilibri();
 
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
 
     int arbre_factors_equilibri(node *p);
 };
 
 template <typename T>
 int Abin<T>::arbre_factors_equilibri(node *p){
 	
 	if (p == nullptr) return 0;
 	
 	int alt_esq = arbre_factors_equilibri(p->f_esq);
 	int alt_dret = arbre_factors_equilibri(p->f_dret);
 	
 	p->info = alt_esq - alt_dret;
 	
 	return max(alt_esq, alt_dret)+1;
 }
 
 template <typename T>
 void Abin<T>::arbre_factors_equilibri(){
 	arbre_factors_equilibri(_arrel);
 }
