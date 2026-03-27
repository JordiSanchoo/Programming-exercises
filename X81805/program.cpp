#include "arbreBin.hpp"
#include <iostream>
using namespace std;

//Pre: a = A
//Post EL valor de cada node del resultat es la suma dels descendents del seu
// node corresponent d'A, incloent-lo a ell mateix
arbreBin<int> generar_arbre(const arbreBin<int>& a){

	if (a.es_buit()) return arbreBin<int>();
	arbreBin<int> ae = generar_arbre(a.fe());
	arbreBin<int> ad = generar_arbre(a.fd());
	
	int suma_esq = 0;
	if (not a.fe().es_buit()) suma_esq = ae.arrel();
	int suma_dret = 0;
	if (not a.fd().es_buit()) suma_dret = ad.arrel();
	
	int value = a.arrel() + suma_esq + suma_dret;
	
	arbreBin<int> res(value, ae, ad);
	return res;
}

int main(){
    
    arbreBin<int> ar;
    cin>>ar;
    cout<<generar_arbre(ar)<<endl;
}
