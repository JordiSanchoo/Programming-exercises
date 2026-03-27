#include <iostream>
using namespace std;

// Inserta un nodo en el árbol binario de búsqueda
template <typename T>
typename Abin<T>::node* Abin<T>::insereix(node* p, const T& num) {
    if (p == nullptr) {
        node* pnou = new node;
        pnou->info = num;
        pnou->f_esq = nullptr;
        pnou->f_dret = nullptr;
        return pnou;
    } else {
        if (num < p->info) p->f_esq = insereix(p->f_esq, num);
        else if (num > p->info) p->f_dret = insereix(p->f_dret, num);
        return p;
    }
}

// Llama al método insereix desde la raíz del árbol
template <typename T>
void Abin<T>::inserta(const T& num) {
    _arrel = insereix(_arrel, num);
}

// Comprueba si un número existe en el árbol binario de búsqueda
template <typename T>
bool Abin<T>::existeix(node* p, const T& num) const {
    if (p == nullptr) return false;
    if (p->info == num) return true;
    if (num < p->info) return existeix(p->f_esq, num);
    return existeix(p->f_dret, num);
}

// Llama al método existeix desde la raíz del árbol
template <typename T>
bool Abin<T>::existeix(const T& num) const {
    return existeix(_arrel, num);
}

// Construye el árbol desde el formato de entrada especificado
template <typename T>
typename Abin<T>::node* Abin<T>::llegeix_arbre() {
    T x;
    cin >> x;
    if (x == -1) return nullptr; // Nodo vacío
    node* nou = new node;
    nou->info = x;
    nou->f_esq = llegeix_arbre(); // Leer subárbol izquierdo
    nou->f_dret = llegeix_arbre(); // Leer subárbol derecho
    return nou;
}

// Llama al método llegeix_arbre para construir el árbol
template <typename T>
void Abin<T>::llegeix() {
    _arrel = llegeix_arbre();
}

int main() {
    Abin<int> a;

    // Ignorar el número de nodos internos
    int num_nodes;
    cin >> num_nodes;

    // Leer el árbol binario de búsqueda
    a.llegeix();

    // Procesar la secuencia de consultas
    int x;
    while (cin >> x) {
        cout << x << " " << (a.existeix(x) ? 1 : 0) << endl;
    }

    return 0;
}

