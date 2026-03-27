#include "arbreBin.hpp"


int main() {
  arbreBin<int> a;

  std::cout << "Introdueix l'arbre en postordre (mida, valor, nombre de fills):" << std::endl;
  std::cin >> a;

  std::cout << "\nArbre llegit:\n" << a << std::endl;

  if (a.es_cerca()) {
    std::cout << "\nÉs un arbre de cerca." << std::endl;
  } else {
    std::cout << "\nNo és un arbre de cerca." << std::endl;
  }

  return 0;
}


template <typename T>
bool arbreBin<T>::es_cerca() const{
	return es_cerca(_arrel);
}

template <typename T>
bool arbreBin<T>::es_cerca(node* p, T max, T min) const{
	if (p == nullptr) return true;
	
	bool res = true;
	
	if (p->f_esq != nullptr){
		if (p->f_esq->info >= p->info) res = false;
		if (p->f_esq > min
		
	}
	if (p->f_dret != nullptr && p->f_dret->info <= p->info){
		res = false;
	}
	
	res = res && es_cerca(p->f_esq) && es_cerca(p->f_dret);
	
	return res;
}
/*if ((p->f_esq == nullptr && p->f_esq != nullptr) or (p->f_esq != nullptr && p->f_esq == nullptr)) res = false;*/
