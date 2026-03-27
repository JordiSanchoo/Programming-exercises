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
 
     void fusiona(const pila<T> &p2);
     // Pre: Les piles del p.i. i p2 estan ordenades de menor a major
     // Post: Al p.i. se li han afegit els elements de p2 ordenadament. p2 no es modifica
 
   private:
     struct node {
       T info;
       node* seg;
     };
     node* _cim; // Apunta al cim de la pila
     nat _mida;  // Nombre d’elements de la pila
 
     // Aquí va l’especificació dels mètodes privats addicionals
 };
 
 // Aquí va la implementació del mètode públic fusiona i privats addicionals
 
 // Pre: Les piles del p.i. i p2 estan ordenades de menor a major
 // Post: Al p.i. se li han afegit els elements de p2 ordenadament. p2 no es modifica
 template <typename T>
 void pila<T>::fusiona(const pila<T> &p2){

 	node* ptr2 = p2._cim;
 	
 	while (ptr2 != nullptr){
 	 	node* p1 = _cim;
 		node* p1ant = nullptr;
 		while (p1 != nullptr && p1->info < ptr2->info){	// Buscamos dónde insertar
 			p1ant = p1;
 			p1 = p1->seg;
 		}
 		
 		node* pnou = new node;
 		pnou->seg = p1;
 		pnou->info = ptr2->info;
 		
 		if (p1ant == nullptr){	// Cas p2._cim > _cim
 			_cim = pnou;
 		}
 		else{
 			p1ant->seg = pnou;
 		}

 		ptr2 = ptr2->seg;
 	}
 	_mida += p2._mida;
 }
 
 
 
 
   
