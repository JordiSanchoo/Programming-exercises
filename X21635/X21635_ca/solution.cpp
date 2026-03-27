 #include <cstdlib>
 #include <iostream>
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
 
     // operador << d’escriptura
     template <class U> friend std::ostream& operator<<(std::ostream&, const Abin<U> &a);
 
     // operador >> de lectura
     template <class U> friend std::istream& operator>>(std::istream&, Abin<U> &a);
 
     bool compleix_suma_fills() const;
     // Pre: true
     // Post: retorna si compleix la propietat ’Suma dels fills’:
     // Per tot node el seu valor és igual a la suma dels valors
     // dels nodes (arrels) del fill esquerre i del fill dret.
 
   private:
     struct node {
       node* f_esq;
       node* f_dret;
       T info;
     };
     node* _arrel;
     static node* copia_nodes(node* m);
     static void esborra_nodes(node* m);
     static void print_nodes(node* m, ostream &os, string d1);
     
     bool compleix_suma_fills(node* p) const;
 
 };
 
 	// Pre: true
	// Post: retorna si compleix la propietat ’Suma dels fills’:
	// Per tot node el seu valor és igual a la suma dels valors
	// dels nodes (arrels) del fill esquerre i del fill dret.
	template <typename T>
	bool Abin<T>::compleix_suma_fills() const{
		return compleix_suma_fills(_arrel);
	}
	
	template <typename T>
	bool Abin<T>::compleix_suma_fills(node* p) const{
		if (p == nullptr) return true;
		if (p->f_esq == nullptr && p->f_dret == nullptr) return true;
		
		int ve = 0;
		if (p->f_esq != nullptr) ve = p->f_esq->info;
		int vd = 0;
		if (p->f_dret != nullptr) vd = p->f_dret->info;
		bool compleix = (p->info == ve + vd);
		if (not compleix) return false;
		
		return compleix_suma_fills(p->f_esq) && compleix_suma_fills(p->f_dret);
	}
		 




