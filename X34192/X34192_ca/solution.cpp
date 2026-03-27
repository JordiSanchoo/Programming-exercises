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
 
     // Retorna el nombre de nodes amb els dos subarbres buits
     nat nodes_subarbres_buits() const;
 
   private:
     struct node {
       node* f_esq;
       node* f_dret;
       T info;
     };
     node* _arrel;
     static node* copia_nodes(node* m);
     static void esborra_nodes(node* m);
 
     nat nodes_subarbres_buits(node* p) const;
 };
 
 template <typename T>
 nat Abin<T>::nodes_subarbres_buits(node* p) const{
 	
 	if (p == nullptr) return 0;
 	nat res = 0;
 	res += nodes_subarbres_buits(p->f_esq);
 	res += nodes_subarbres_buits(p->f_dret);
 	
 	if (p->f_esq == nullptr && p->f_dret == nullptr) res += 1;
 	return res;
 }
 
 
 template <typename T>
 nat Abin<T>::nodes_subarbres_buits() const{
 	return nodes_subarbres_buits(_arrel);
 }
