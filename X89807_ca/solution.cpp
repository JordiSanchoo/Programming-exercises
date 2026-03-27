 #include <vector>
 using namespace std;
 typedef unsigned int nat;
 
 class graf {
   // Graf dirigit i no etiquetat.
   // Les arestes es guarden en llistes d’adjacència (vector amb els successors).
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
     vector<vector<nat> > a; // Vectors amb els successors de cada vèrtex
 
     bool hi_ha_cami(nat ini, nat fi, vector<bool>& visitat) const;
 };
 
 bool graf::hi_ha_cami(nat act, nat fi, vector<bool>& visitat) const{
 	if (act == fi) return true;
 	visitat[act] = true;
 	
 	for (size_t j = 0; j < a[act].size(); ++j) {
        nat vei = a[act][j]; // Obtenim el successor de la posició j
        if (!visitat[vei]) {    // Només explorem si no ha estat visitat
            if (hi_ha_cami(vei, fi, visitat)) {
                return true; // Camí trobat a través del successor
            }
        }
    }
 	return false;
 }
 bool graf::hi_ha_cami(nat ini, nat fi) const{
 	vector<bool> visitat(n, false);
 	return hi_ha_cami(ini, fi, visitat);
 }
