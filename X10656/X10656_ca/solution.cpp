#include <cstdlib>
 using namespace std;
 typedef unsigned int nat;
 
 template <typename T>
 class Arbre {
 
 public:
   // Construeix un Arbre format per un únic node que conté a x.
   Arbre(const T &x);
 
   // Tres grans.
   Arbre(const Arbre<T> &a);
   Arbre& operator=(const Arbre<T> &a);
   ~Arbre() throw();
 
   // Col·loca l’Arbre donat com a primer fill de l’arrel de l’arbre sobre el que s’aplica el mètode i l’arbre a queda invalidat; després de fer b.afegir_fill(a), a no és un arbre vàlid.
   void afegir_fill(Arbre<T> &a);
 
   static const int ArbreInvalid = 400;
 
   // Indica quants nodes de grau n té.
   nat quants_grau(nat n) const;
 
 private:
   Arbre(): _arrel(NULL) {};
   struct node {
     T info;
     node* primf;
     node* seggerm;
   };
   node* _arrel;
   static node* copia_arbre(node* p);
   static void destrueix_arbre(node* p) throw();
 
   nat quants_grau(node *p, nat n) const;
 };
 template<typename T>
 nat Arbre<T>::quants_grau(node *p, nat n) const{
 	if (p == nullptr) return 0;
 	node* ptr = p->primf;
 	nat grau = 0;
 	while (ptr != nullptr){
 		++grau;
 		ptr = ptr->seggerm;
 	}
 	
 	nat compt = 0;
 	if (grau == n) compt = 1;
 	
 	 ptr = p->primf;
 	 while (ptr != nullptr){
 	 	compt += quants_grau(ptr, n);
 	 	ptr = ptr->seggerm;
 	 }

 	return compt;
 }
template<typename T>
 nat Arbre<T>::quants_grau(nat n) const{
     return quants_grau(_arrel, n);
 } 
 
