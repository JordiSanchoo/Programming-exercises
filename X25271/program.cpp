#include "arbreBin.hpp"
#include <iostream>
using namespace std;

bool suma_fills(arbreBin<int> ar){
	if (ar.es_buit()) return true;
	if (ar.fe().es_buit() && ar.fd().es_buit()) return true;
	
	int esq = 0;
	if (not ar.fe().es_buit()) esq = ar.fe().arrel();
	int dret = 0;
	if (not ar.fd().es_buit()) dret = ar.fd().arrel();
	
	bool cumple = ((dret + esq) == ar.arrel());
	
	return cumple && suma_fills(ar.fe()) && suma_fills(ar.fd());
}

int main(){

    arbreBin<int> ar;
    cin>>ar;
    bool es_suma = suma_fills(ar);
    cout<<ar<<endl;
    if (es_suma) cout<<"L'arbre compleix la propietat 'Suma dels fills'."<<endl;
    else cout<<"L'arbre no compleix la propietat 'Suma dels fills'."<<endl;
    return 0;
}
