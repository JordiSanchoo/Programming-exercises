#include "obte_paraules.hpp"
#include <algorithm> // Para sort
#include <vector>
#include <string>
#include <list>
#include <set>

using namespace std;

void generar_combinacions(const string& input, string combinacion_actual, int inicio, vector<string>& resultado) {
    if (!combinacion_actual.empty()) {
        resultado.push_back(combinacion_actual);
    }

    for (nat i = inicio; i < input.size(); ++i) {
        combinacion_actual.push_back(input[i]);
        generar_combinacions(input, combinacion_actual, i + 1, resultado);
        combinacion_actual = combinacion_actual.substr(0, combinacion_actual.size() - 1); // Reemplazo de pop_back
    }
}

vector<string> obtener_combinaciones(const string& input, nat k) {
    vector<string> resultado;
    string combinacion_actual;
    for (nat i = 0; i < input.size(); ++i) {
        combinacion_actual.push_back(input[i]);
        if (combinacion_actual.size() == k) {
            resultado.push_back(combinacion_actual);
            combinacion_actual = combinacion_actual.substr(0, combinacion_actual.size() - 1);
        }
        generar_combinacions(input, combinacion_actual, i + 1, resultado);
    }
    return resultado;
}

void obte_paraules::obte_paraules(nat k, const string& s, const anagrames& A, list<string>& paraules) throw(error) {
    if (k > s.length() or k < 3) {
        throw error(41);
    }

    vector<string> combinacions = obtener_combinaciones(s, k);

    for (nat i = 0; i < combinacions.size(); ++i) {
        const string& comb = combinacions[i];
        paraules.push_back(comb);
    }

    paraules.sort();
}

void obte_paraules::obte_paraules(const string& s, const anagrames& A, list<string>& paraules) throw(error) {
    if (s.length() < 3) {
        throw error(42);
    }

    set<string> paraules_unicas;
    for (nat k = 3; k <= s.length(); ++k) {
        vector<string> combinacions = obtener_combinaciones(s, k);

        for (nat i = 0; i < combinacions.size(); ++i) {
            const string& comb = combinacions[i];
                paraules_unicas.insert(comb);
        }
    }

    paraules.insert(paraules.end(), paraules_unicas.begin(), paraules_unicas.end());
}

