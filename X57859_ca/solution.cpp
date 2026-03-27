 #include <iostream>
 #include <vector>
 using namespace std;
 typedef unsigned int nat;
 
 template <typename T>
 class cua{ // Cua no circular en memòria dinàmica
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
 
     void elimina_majors_suma_anteriors();
     // Pre: c = C
     // Post: El resultat és C on s’han eliminat els elements que són majors
     // que la suma dels inserits abans que ells en la cua original C.
 
   private:
     struct node {
       T info;
       node* seg;
     };
     node* _pri; // Apunta al primer element de la cua
     node* _ult; // Apunta al darrer element de la cua
     nat _mida;
 
 };
 
 template <typename T>
 void cua<T>::elimina_majors_suma_anteriors(){
 	T suma = 0;
 	node *p = _pri;
 	node *pant = nullptr;
 	while (p != nullptr){
 		node *pseg = p->seg;
 		
 		if (p->info > suma){
 			suma += p->info;
 			if (p == _pri) _pri = pseg;
 			if (p == _ult) _ult = pant;
 			if (pant != nullptr) pant->seg = pseg;
 			delete p;
 			--_mida;

 		}
 		else{
 			suma += p->info;
 			pant = p;
 		}
 	
 		p = pseg;
 	}
 }

