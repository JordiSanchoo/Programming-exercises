#include <iostream>
 using namespace std;
 
 template <typename Clau>
 class dicc {
 
 public:
     // Constructora per defecte. Crea un diccionari buit.
     dicc();
 
     // Les tres grans: Constructora per còpia, destructora, operador d’assignació
     dicc(const dicc &d);
     ~dicc();
     dicc& operator=(const dicc &d);
 
     // Insereix la clau k en el diccionari. Si ja hi era, no fa res.
     void insereix(const Clau &k);
 
     // Elimina la clau k del diccionari. Si no hi era, no fa res.
     void elimina(const Clau &k);
 
     // Consulta si la clau k està en el diccionari.
     bool consulta(const Clau &k) const;
 
     // Retorna quants elements (claus) té el diccionari.
     nat quants() const;
 
     // Impressió per cout de claus del diccionari en ordre ascendent, separades per
     // un espai, començant per ’[’ i acabant per ’]’, en dues versions:
     // Imprimeix totes les claus
     void print() const;
     // Imprimeix les claus entre k1 i k2 ambdós incloses. Pre: k1 <= k2
     void print_interval(const Clau &k1, const Clau &k2) const;
 
     // Retorna la clau més petita i la més gran respectivament.
     // Pre: El diccionari no està buit
     Clau min() const;
     Clau max() const;
 
     // Retorna la clau de la posició i-èssima (comptant-les en ordre ascendent).
     // Pre: El diccionari no està buit. 1 <= i <= quants()
     Clau iessim(nat i) const;
 
 private:
 	
 	struct node{
 		Clau _k;
 		node* _esq;
 		node* _dret;
 		nat _altura;
 	}
   	int _quants;
   	node* _arrel;
   	
   	node* copia_nodes(const node* p);
   	void esborra_nodes(node* p);
   	void insereix(const Clau &k, node* p);
   	
   	node* rotacioE(node* p);
   	node* rotacioD(node* p);

 };
 
 
 
