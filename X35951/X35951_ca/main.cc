#include <vector>
#include <iostream>
using namespace std;

// Función para reorganizar el subárbol con raíz en el índice `i` para que cumpla con las propiedades del heap
void heapify(vector<int>& v, int n, int i) {
    int largest = i;          // Inicialmente, se asume que la raíz es el nodo más grande
    int left = 2 * i + 1;     // Índice del hijo izquierdo
    int right = 2 * i + 2;    // Índice del hijo derecho

    // Verifica si el hijo izquierdo es mayor que la raíz
    if (left < n && v[left] > v[largest]) {
        largest = left;
    }

    // Verifica si el hijo derecho es mayor que el nodo más grande encontrado hasta ahora
    if (right < n && v[right] > v[largest]) {
        largest = right;
    }

    // Si el nodo más grande no es la raíz, intercambia y realiza heapify en el subárbol afectado
    if (largest != i) {
        swap(v[i], v[largest]);
        heapify(v, n, largest); // Llama recursivamente para ajustar el subárbol
    }
}

// Función principal de Heapsort
void heapsort(vector<int>& v) {
    int n = v.size();

    // Construye el heap max
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(v, n, i);
    }

    // Extrae elementos uno por uno del heap
    for (int i = n - 1; i > 0; i--) {
        // Mueve la raíz actual al final
        swap(v[0], v[i]);

        // Llama a heapify en el subárbol reducido
        heapify(v, i, 0);
    }
}

// Función para mostrar el vector
void mostra(const vector<int>& v) {
    for (int num : v) {
        cout << num << " ";
    }
    cout << endl;
}

// Programa principal para probar el Heapsort
int main() {
    int n;
    while (cin >> n) {
        vector<int> v(n);
        for (int i = 0; i < n; ++i) {
            cin >> v[i];
        }

        heapsort(v);

        mostra(v);
    }
    return 0;
}

