#include "arbreBin.hpp"

template <typename T>
arbreBin<T> arbreBin<T>::arbre_sumes(node* p) const{
	if (p == nullptr) return arbreBin<T>();
	
	arbreBin<T> fe = arbre_sumes(p->f_esq);
	arbreBin<T> fd = arbre_sumes(p->f_dret);
	
	T suma = p->info;
	if (p->f_esq != nullptr) suma += fe.arrel();
	if (p->f_dret != nullptr) suma += fd.arrel();
	

	return arbreBin<T>(suma, fe, fd);
}


template <typename T>
arbreBin<T> arbreBin<T>::arbre_sumes() const{
	return arbre_sumes(_arrel);
}

int main(){
	arbreBin<int> a;
    std::cin >> a;                // llegim l'arbre en postordre
    arbreBin<int> b = a.arbre_sumes();    // construim l'arbre de sumes
    std::cout << b;              // mostrem el resultat
    return 0;
}
