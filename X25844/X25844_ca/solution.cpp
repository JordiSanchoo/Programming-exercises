#include <iostream>
 #include <vector>
 using namespace std;
 typedef unsigned int nat;
 
 template <typename T>
 class pila { // pila en memòria dinàmica
   public:
     pila();
     // Crea pila buida
 
     ~pila();
     // Destrueix el p.i.
 
     pila(const vector<int> &v);
     // Crea pila amb els elements de v amb el mateix ordre.
 
     nat longitud() const;
     // Retorna el nombre d’elements del p.i.
 
     void mostra() const;
     // Mostra el p.i. pel canal estàndard de sortida.
 
     void duplica_amb_sumes();
     // Pre: true
     // Post: S’han duplicat els elements de la pila, a sobre de cada element hi ha un
     // nou element que conté la suma dels elements restants de la pila original
 
   private:
     struct node {
       T info;
       node* seg;
     };
     node* _cim; // Apunta al cim de la pila
     nat _mida;  // Nombre d’elements de la pila
 
     // Aquí va l’especificació dels mètodes privats addicionals
 };
 
 // Pre: true
     // Post: S’han duplicat els elements de la pila, a sobre de cada element hi ha un
     // nou element que conté la suma dels elements restants de la pila original
 template <typename T>
 void pila<T>::duplica_amb_sumes(){
 	node* paux = _cim;
 	int suma = 0;
 	
 	while (paux != nullptr){	// Sumo todo y pongo el puntero en el ultimo
 		suma += paux->info;
 		paux = paux->seg;
 	}
 	
 	node* ptr = _cim;
 	node* pant = nullptr;
 	
 	while (ptr != nullptr){
 		node* pnou = new node;
 		pnou->info = suma;
 		if (pant == nullptr){
 			pant = pnou;
 			pant->seg = _cim;
 			_cim = pnou;	
 		}
 		else{
 			pant->seg = pnou;
 			pnou->seg = ptr;
 		}
 		pant = ptr;
 		ptr = ptr->seg;
 		suma -= pant->info;
 	}
 	_mida *= 2;
 }
 
 
 
 
 
 
