#include "dicc.hpp"

	// Constructora per defecte. Crea un diccionari buit.
	template <typename Clau>
	dicc::dicc(){
		_quants = 0;
		_arrel = nullptr;
	}

	// Les tres grans: Constructora per còpia, destructora, operador d’assignació
	template <typename Clau>
	dicc::dicc(const dicc &d){
		_arrel = copia_nodes(d._arrel);
		_quants = d._quants;
	}
	
	template <typename Clau>
    ~dicc(){
    	esborra_nodes(_arrel);
    	_arrel = nullptr;
		_quants = 0;
    }
    
    template <typename Clau>
    dicc& operator=(const dicc &d){
    	if (this != &d){
    		esborra_nodes(_arrel);
    		_arrel = copia_nodes(d._arrel);
    		_quants = d._quants;
    	}
    	return *this;
    }
    
    template <typename Clau>
    node* dicc::copia_nodes(const node* p){
    	if (p == nullptr) return nullptr;
    	
    	node* pnou = new node;
    	pnou->_k = p._k;
    	pnou->_altura = p._altura;
    	pnou->_esq = copia_nodes(p->_esq);
    	pnou->_dret = copia_nodes(p->_dret);
    	
    	return pnou;
    }
    
    void dicc::esborra_nodes(node* p){
    	if (p == nullptr) return;
		esborra_nodes(p->_esq);
		esborra_nodes(p->_dret);
			
		delete p;
    }
    
    template <typename Clau>
	int altura(typename dicc<Clau>::node* n) {
    	return n ? n->_altura : 0;
	}
    
    template <typename Clau>
    typename dicc<Clau>::node* dicc<Clau>::insereix(const Clau &k, node* p) {
		// 1️⃣ Inserción normal BST
		if (p == nullptr){
			node* pnou = new node{k, nullptr, nullptr, 1};
			return pnou;
		}

		if (k < p->_k) p->_esq = insereix(k, p->_esq);   
		else if (k > p->_k) p->_dret = insereix(k, p->_dret);        
		else return p; // no duplicados
		    

		// 2️⃣ Actualizar altura del nodo padre
		p->_altura = 1 + max(altura(p->_esq), altura(p->_dret));

		// 3️⃣ Calcular factor de balance
		int balance = altura(p->_esq) - altura(p->_dret);

		// 4️⃣ Rotaciones según desbalance
		// LL
		if (balance > 1 && k < p->_esq->_k)
		    return rotacioD(p);

		// RR
		if (balance < -1 && k > p->_dret->_k)
		    return rotacioE(p);

		// LR
		if (balance > 1 && k > p->_esq->_k) {
		    p->_esq = rotacioE(p->_esq);
		    return rotacioD(p);
		}

		// RL
		if (balance < -1 && k < p->_dret->_k) {
		    p->_dret = rotacioD(p->_dret);
		    return rotacioE(p);
		}

		// 5️⃣ Retornar nodo actualizado
		return p;
	}
    
    template <typename Clau>
    node* dicc<Clau>::rotacioE(node* x){
    	node* y = x->_dret;
		node* T2 = y->_esq;

		y->_esq = x;
		x->_dret = T2;

    	x->_altura = max(y->_dret->_altura, y->_esq->_altura) + 1;
		y->_altura = max(x->_dret->_altura, x->_esq->_altura) + 1;

		return y;
    }
    template <typename Clau>
    node* dicc::rotacioD(node* y){
    	node* x = y->_esq;
    	node* T2 = x->_dret;
    	
    	x->_dret = y;
    	y->_esq = T2;
    	
    	y->_altura = max(y->_esq->_altura, y->_dret->_altura) + 1;
		x->_altura = max(x->_esq->_altura, x->_dret->_altura) + 1;
    	
    	return x;
    }

    // Insereix la clau k en el diccionari. Si ja hi era, no fa res.
    template <typename Clau>
    void dicc<Clau>::insereix(const Clau &k){
    	insereix (const Clau &k, _arrel);
    }
    template <typename Clau>
    void dicc<Clau>::elimina(const Clau &k){
    	if 
    }
    
    
    
    
    
    
    
    
    
