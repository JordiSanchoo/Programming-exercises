#include <cstdlib>
 #include <vector>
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
 
   // Col·loca l’Arbre donat com a darrer fill de l’arrel de l’arbre sobre el que s’aplica el mètode i l’arbre a queda invalidat; després de fer b.afegir_fill(a), a no és un arbre vàlid.
   void afegir_darrer_fill(Arbre<T> &a);
 
   static const int ArbreInvalid = 400;
 
   // Retorna un vector amb les sumes de tots els elements de cada camí que va de l’arrel a una fulla.
   vector<T> sumes_camins() const;
 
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
 
   void sumes_camins(node* p, T suma, vector<T>& result) const;
 };
 
 // Retorna un vector amb les sumes de tots els elements de cada camí que va de l’arrel a una fulla.
 template <typename T>
 void Arbre<T>::sumes_camins(node* p, T suma, vector<T>& result) const{
 	if (p == nullptr) return;

 	suma += p->info;
 	
 	if (p->primf == nullptr) {		// Es fulla, guardem el valor
        result.push_back(suma);
    }
    
 	node* fill = p->primf;
 	while (fill != nullptr){
 		sumes_camins(fill, suma, result);
 		fill = fill->seggerm;
 	}
 }
 
 template <typename T>
 vector<T> Arbre<T>::sumes_camins() const{
 	vector<T> result;
 	sumes_camins(_arrel, 0, result);
 	return result;
 }
