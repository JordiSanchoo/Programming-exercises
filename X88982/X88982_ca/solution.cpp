 #include <cstdlib>
 #include <string>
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
 
   // Comprova que el contingut de cada node coincideix amb la suma dels nodes
   // dels seus fills, exceptuant les fulles (els de grau 0).
   bool es_arbre_suma();
 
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
 
   bool es_arbre_suma(node *p) const;
 };
 
 
template <typename T>
bool Arbre<T>::es_arbre_suma(node *p) const {
    if (p == nullptr) return true;
    
    if (p->primf == nullptr) return true;

    T suma_fills = 0;
    node* fill = p->primf;		// Punter al primer node del nivell
    while (fill != nullptr) {	// Sumem tots els nodes del nivell
        suma_fills += fill->info;
        fill = fill->seggerm;
    }

    if (p->info != suma_fills) return false;	// Si suma_fills != arrel, no es arbre suma
	
	fill = p->primf;
    while (fill != nullptr) {
        if (!es_arbre_suma(fill)) return false;
        fill = fill->seggerm;
    }

    return true;
}


// Comprova que el contingut de cada node coincideix amb la suma dels nodes
// dels seus fills, exceptuant les fulles (els de grau 0).
template <typename T>
bool Arbre<T>::es_arbre_suma(){
    return es_arbre_suma(_arrel);
}


