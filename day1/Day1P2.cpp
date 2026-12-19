#include <bits/stdc++.h>
#include <unordered_map>
#include <vector>
#include <string>
#include "max_heap.h"

using namespace std;

int main() {
	string num_str;
	unordered_map<string, long long> num_map;

	while(getline(cin, num_str)) {
		num_map[num_str]++;
	}

	vector<NodoFreq> heap;
	for (auto& [id, freq]:num_map){
		crear_arbol({freq, id}, heap);
	}

	string n1=pop_maximo(heap).second;
	string n2=pop_maximo(heap).second;
	string n3=pop_maximo(heap).second;

	cout << stoll(n1)*stoll(n2)*stoll(n3)<<endl;

	return 0;
}
