#include <iostream>
using namespace std;

typedef unsigned int nat;

template <class T>
class Abin {
public:
    Abin() throw(); // Constructor
    Abin(const Abin<T> &a) throw(); // Constructor por copia
    Abin& operator=(const Abin<T> &a) throw(); // Operador de asignación
    ~Abin() throw(); // Destructor

    Abin(Abin<T> &fesq, const T &x, Abin<T> &fdret) throw(); // Constructor con subárboles
    bool es_buit() const throw(); // Verifica si el árbol está vacío

    // Iterador sobre arbres binaris.
    class iterador {
    public:
        iterador() throw();
        Abin<T> arbre() const throw(); // Retorna el subárbol en la posición del iterador
        const T& operator*() const throw(); // Retorna el elemento en la posición del iterador
        iterador fesq() const throw(); // Iterador al hijo izquierdo
        iterador fdret() const throw(); // Iterador al hijo derecho
        bool operator==(const iterador &it) const throw(); // Comparación de igualdad
        bool operator!=(const iterador &it) const throw(); // Comparación de desigualdad
        static const int IteradorInvalid = 410; // Código de error

        // Método para contar las hojas del árbol
        static nat fulles(const Abin<T> &a) {
            return fulles(a.arrel(), a.final());
        }
    private:
        // Función recursiva auxiliar para contar las hojas a partir de un nodo
        static nat fulles(iterador it, iterador end) {
            if (it == end) return 0; // Si es el final, no hay hojas
            if (it.fesq() == end && it.fdret() == end) return 1; // Nodo hoja
            // Suma recursiva de las hojas de los subárboles izquierdo y derecho
            return fulles(it.fesq(), end) + fulles(it.fdret(), end);
        }
    };

    // Métodos para obtener el iterador al nodo raíz y al final del árbol
    iterador arrel() const throw();
    iterador final() const throw();
};

int main() {
    // Código de prueba para la clase Abin (a completar según necesidades)
    Abin<int> arbre;
    // Construcción y pruebas adicionales
    cout << "Número de hojas: " << Abin<int>::iterador::fulles(arbre) << endl;
    return 0;
}
