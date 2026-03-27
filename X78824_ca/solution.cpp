#include <vector>
 using namespace std;
 typedef unsigned int nat;
 
 class graf {
   // Graf dirigit i no etiquetat.
   // Les arestes es guarden en una matriu d’adjacència.
   public:
     // Constructora per defecte. Crea un graf buit.
     graf();
 
     // Destructora
     ~graf();
 
     // Llegeix les dades del graf del canal d’entrada
     void llegeix();
 
     bool hi_ha_cami(nat ini, nat fi) const;
     // Pre: ini i fi són vèrtexs del graf (són menors que n)
     // Post: Retorna un booleà indicant si hi ha camí per anar d’ini a fi
 
   private:
     nat n; // Nombre de vèrtexs
     nat m; // Nombre d’arestes
     vector<vector<bool> > a; // Matriu d’adjacència
 
     bool dfs(nat ini, nat fi, vector<bool>& visitat) const;
 };
 
 
 
 bool graf::dfs(nat ini, nat fi, vector<bool>& visitat) const{
 	if (ini == fi) return true;
 	visitat[ini] = true;
 	
 	for (nat i = 0; i < n; ++i){
 		if (a[ini][i] && !visitat[i]) { // Si hi ha una aresta i no està visitat
            if (dfs(i, fi, visitat)) return true; // Camí trobat
        }
 	}
 	return false;
 	
 }
 bool graf::hi_ha_cami(nat ini, nat fi) const{
 	vector<bool> visitat(n, false);
    return dfs(ini, fi, visitat); 
 }
