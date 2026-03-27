#include "cua.hpp"
using namespace std;

int main() {
    Cua c1;
    cin  >> c1;
    cout << "Cua 1: " << c1;
	Cua c2;
	cin >> c2;
	cout << "Cua 2: " << c2;
    c1.diferencia(c2);
    cout << "Estat final cua 1: " << c1;
}
