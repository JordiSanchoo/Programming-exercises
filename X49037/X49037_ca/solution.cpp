 #include <iostream>
 #include <cstdlib>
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
 
     // Escriu una línia amb els elements del nivell i-èssim, d’esquerra 
     // a dreta. Cada element ha de sortir precedit d’un espai.
     void nivell(nat i) const;
 
   private:
     struct node {
       node* f_esq;
       node* f_dret;
       T info;
     };
     node* _arrel;
     static node* copia_nodes(node* m);
     static void esborra_nodes(node* m);
     static void nivell (node *p);
     
     static void nivell(node *p, nat i, nat niv);
 };

template <typename T>
void Abin<T>::nivell(node *p, nat i, nat niv){
    if (p == nullptr) return;
    
    if (niv < i) nivell(p->f_esq, i, niv+1);
    if (niv < i) nivell(p->f_dret, i, niv+1);
    if (niv == i) cout<<" "<<p->info;
    
}

// Escriu una línia amb els elements del nivell i-èssim, d’esquerra 
// a dreta. Cada element ha de sortir precedit d’un espai.
template <typename T>
void Abin<T>::nivell(nat i) const{
	nat niv = 0;
    return nivell(_arrel, i, niv);
}
