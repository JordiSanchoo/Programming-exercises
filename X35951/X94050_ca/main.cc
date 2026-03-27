#include <iostream>
#include <vector>
using namespace std;
typedef unsigned int nat;
void ordena(vector<nat>& v){
	if (v.empty()) return;

    const nat num_bits = sizeof(nat) * 8; // Total de bits en un natural

    for (nat r = 0; r < num_bits; ++r) {
        vector<nat> zero_bucket;
        vector<nat> one_bucket;

        // Clasificar los números según el bit r
        for (nat num : v) {
            if ((num & (1 << r)) >> r) {
                one_bucket.push_back(num);
            } else {
                zero_bucket.push_back(num);
            }
        }

        // Combinar los resultados
        v.clear();
        v.insert(v.end(), zero_bucket.begin(), zero_bucket.end());
        v.insert(v.end(), one_bucket.begin(), one_bucket.end());
    }
}

void mostra(vector<nat> v) {
  for (nat i=0; i < v.size(); ++i) {
    cout << v[i] << ' ';
  }
  cout << endl;
}

int main() {
  nat n;
  while (cin >> n) {
    vector<nat> v(n);
    for (nat i=0; i < n; ++i) {
      cin >> v[i];
    }

    ordena(v);

    mostra(v);
  }
  return 0;
}
