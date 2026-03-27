#include "llista.hpp"
	/* Pre: El p.i. és una llista L i està ordenada de forma creixent */
    /* Post: El p.i. s'ha modificat afegint x on li correspon per
       mantenir l'ordre creixent; si el punt d'interès de L
       referenciava a un element igual a x, passa a referenciar al
       primer element igual a x; altrament, el punt d'interès no canvia */
void Llista::inserir_en_ordre(const int &x) {
    node_llista* ptr = primer_node;
    node_llista* pant = nullptr;
    node_llista* pnou = new node_llista;
    pnou->info = x;
    pnou->ant = pnou->seg = nullptr;
    ++longitud;

    // Buscar posición de inserción
    while (ptr != nullptr && ptr->info < x) {
        pant = ptr;
        ptr = ptr->seg;
    }

    // Insertar en la posición encontrada
    if (pant == nullptr) { // insertar al principio
        pnou->seg = primer_node;
        if (primer_node != nullptr) primer_node->ant = pnou;
        primer_node = pnou;
        if (ultim_node == nullptr) ultim_node = pnou; // lista estaba vacía
    } else if (ptr == nullptr) { // insertar al final
        pant->seg = pnou;
        pnou->ant = pant;
        ultim_node = pnou;
    } else { // insertar en medio
        pant->seg = pnou;
        pnou->ant = pant;
        pnou->seg = ptr;
        ptr->ant = pnou;
    }

    // Ajustar el punto de interés si apuntaba a un valor igual a x
    if (act != nullptr && act->info == x) {
        // mover act al primer nodo con valor x
        node_llista* aux = primer_node;
        while (aux != nullptr && aux->info != x) aux = aux->seg;
        act = aux;
    }
}
    
