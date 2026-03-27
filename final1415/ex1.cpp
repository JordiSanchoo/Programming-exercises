template <typename Clau, typename Valor>
class dicc {
	private:
		enum Estat {LLIURE, OCUPAT, ESBORRAT};
		struct node_hash {
		Clau k;
		Valor v;
		Estat est;
		};
	node_hash* _taula; // taula
	nat _quants; // nº d'elements guardats al diccionari
	nat _M; // mida de la taula
	static void dicc<Clau,Valor>::resize(const Clau &k);
		
	public:
	
		dicc() throw(error){
			node_hash *p = new node_hash;
			p->est = LLIURE;
			_M = 1;
			_quants = 1;
			_taula =  p;
			
		}	
		void resize() throw(error);	
};

template <typename Clau, typename Valor>
void dicc<Clau,Valor>::resize() throw(error){
	Clau k;
	resize(k);
}	

template <typename Clau, typename Valor>
void dicc<Clau,Valor>::resize(const Clau &k){
	
}
