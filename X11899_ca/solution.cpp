 #include <iostream>
 #include <vector>
 using namespace std;
 typedef unsigned int nat;
 
 class graf {
   // Graf dirigit i no etiquetat.
   // Les arestes es guarden en multillistes d’adjacència en memòria dinàmica.
   public:
     // Constructora per defecte. Crea un graf buit de n vèrtexs.
     graf(nat n);
 
     // Destructora
     ~graf();
 
     void insereix(nat orig, nat dest);
     // Pre: orig i dest són més petits que el número de vèrtexs
     // Post: Insereix una aresta que connecta des del vèrtex orig cap al vèrtex dest.
     // Si l’aresta ja existia no fa res.
 
     vector<nat> successors(nat v) const;
     // Pre: v és més petit que el número de vèrtexs
     // Post: Retorna un vector amb els successors del vèrtex v
 
     vector<nat> predecessors(nat v) const;
     // Pre: v és més petit que el número de vèrtexs
     // Post: Retorna un vector amb els predecessors del vèrtex v
 
     void elimina(nat orig, nat dest);
     // Pre: orig i dest són més petits que el número de vèrtexs
     // Post: Elimina una aresta que connecta des del vèrtex orig cap al vèrtex dest.
     // Si l’aresta no existia no fa res.
 
   private:
     nat nv; // Nombre de vèrtexs
     struct node {
       nat orig; // Vèrtex origen 
       nat dest; // Vèrtex destí 
       node *seg_succ; // Punter al següent successor
       node *seg_pred; // Punter al següent predecessor
     };
     vector<node *> prim_succ; // Punters al primer successor de cada vèrtex.
                               // La llista de successors està ordenada.
     vector<node *> prim_pred; // Punters al primer predecessor de cada vèrtex.
                               // La llista de predecessors està ordenada.
 
     // Aquí va l’especificació dels mètodes privats addicionals
 };
 
 void graf::elimina(nat origen, nat desti){
 
 	// Succesors
 	node* pant = nullptr;
 	node* p = prim_succ[origen];
 	
 	while (p != nullptr && p->dest != desti){
 		pant = p;
 		p = p->seg_succ;
 	}
 	
 	if (p == nullptr) return;
 	
 	if (pant == nullptr){
 		prim_succ[origen] = p->seg_succ;
 	}
 	else{
 		pant->seg_succ = p->seg_succ;
 	}
 	

 	//Predecesors
 	pant = nullptr;
 	node* q = prim_pred[desti];
 	while (q != p){
 		pant = q;
 		q = q->seg_pred;
 	}
 	
 	if (pant == nullptr){
 		prim_pred[desti] = q->seg_pred;
 	}
 	else{
 		pant->seg_pred = q->seg_pred;
 	}
 	
 	
 	delete p;
 }
 
 
 
 
