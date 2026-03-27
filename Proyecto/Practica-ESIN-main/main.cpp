#include <iostream>
#include <list>
#include <vector>
#include "iter_subset.hpp"

using namespace std;

int main(){
	iter_subset a(4,2);
	a++;
	vector<nat> v = *a;
	for (int i = 0; i < v.size(); i++){
		cout<<v[i]<<" ";
	}
}
