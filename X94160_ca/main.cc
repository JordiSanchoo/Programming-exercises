#include <iostream>
#include <stack>
using namespace std;

template <typename T>
void merge(stack<T>& p1, stack<T>& p2, stack<T>& p){
	stack<T> aux;
	
	while (!p1.empty() && !p2.empty()){
		if (p1.top() > p2.top()){
			aux.push(p2.top());
			p2.pop();
		}
		else{
			aux.push(p1.top());
			p1.pop();
		}
	}
	
	while (!p1.empty()){
		aux.push(p1.top());
		p1.pop();
	}
	
	while (!p2.empty()){
		aux.push(p2.top());
		p2.pop();
	}
	
	while (!aux.empty()){
		p.push(aux.top());
		aux.pop();
	}
}

template <typename T>
void ordena(stack<T>& p){
	if (p.size() <= 1) return;
	
	stack<T> p1, p2;
	int n = p.size();
	int meitat = n/2;
	
	for (int i = 0; i < meitat; i++){
		p1.push(p.top());
		p.pop();
	}
	
	while (not p.empty()){
		p2.push(p.top());
		p.pop();
	}
	
	ordena(p1);
	ordena(p2);
	
	merge(p1, p2, p);
}

template <typename T>
void mostra(stack<T> p) {
  while (not p.empty()) {
    cout << p.top() << ' ';
    p.pop();
  }
  cout << endl;
}

int main() {
  int n;
  while (cin >> n) {
    stack<double> p;
    for (int i=0; i<n; ++i) {
      double x;
      cin >> x;
      p.push(x);
    }

    ordena<double>(p);

    mostra<double>(p);
  }
  return 0;
}


