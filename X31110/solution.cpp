 #include <iostream>
 #include <vector>
 using namespace std;
 typedef unsigned int nat;
 
 template <typename T>
 class cua { // Cua no circular en memòria dinàmica
   public:
     cua();
     // Construeix una cua buida.
 
     ~cua();
     // Destrueix el p.i.
 
     cua(const vector<int> &v);
     // Crea cua amb els elements de v amb el mateix ordre.
 
     nat longitud() const;
     // Retorna el nombre d’elements del p.i.
 
     void mostra() const;
     // Mostra el p.i. pel canal estàndard de sortida.
 
     void fusiona(const cua<T> &c2);
     // Pre: Les cues del p.i. i c2 estan ordenades de menor a major
     // Post: Al p.i. se li han afegit els elements de c2 ordenadament. c2 no es modifica
 
   private:
     struct node {
       T info;
       node* seg;
     };
     node* _pri; // Apunta al primer element de la cua
     node* _ult; // Apunta al darrer element de la cua
     nat _mida;
 
     // Aquí va l’especificació dels mètodes privats addicionals
 };

// Pre: Les cues del p.i. i c2 estan ordenades de menor a major
// Post: Al p.i. se li han afegit els elements de c2 ordenadament. c2 no es modifica
template <typename T>
void cua<T>::fusiona(const cua<T> &c2) {

	node* p2 = c2._pri;
	node* p1 = _pri;
	node* pant = nullptr;
	while (p2 != nullptr){
	
		while (p1 != nullptr && p1->info < p2->info){	//Busco lugar para insertar
			pant = p1;
			p1 = p1->seg;
		}
		
		node* pnou = new node;
		pnou->info = p2->info;
		pnou->seg = p1;
		

		if (pant == nullptr){
			_pri = pnou;
			if (p1 == nullptr) _ult = pnou;
		}
		else{
			pant->seg = pnou;
			if (pant == _ult) _ult = pnou;
		}
		p2 = p2->seg;
		pant = pnou;
		++_mida;
	}
}



