#include <bits/stdc++.h>
#include <unordered_map>
#include <vector>
#include <string>
//#include "max_heap.h"

using namespace std;

class arbolFrec{
	public:
		using NodoFreq=pair<long long, long long>;//frecuencia, id
		vector<NodoFreq> heap;
		arbolFrec(){

		}

		void crear_arbol(NodoFreq data, vector<NodoFreq> &heap){
			this->heap=heap;
    		heap.push_back(data); 
    		int i = heap.size()-1; 
    		NodoFreq aux;

    		while(i>0){

        		int posicion_padre = (i-1)/2; 
        		if(heap[i].first<heap[posicion_padre].first){

            		aux=heap[posicion_padre];
            		heap[posicion_padre]=heap[i];
            		heap[i]=aux;     

            		i=posicion_padre; 
        	}
        	else{break;}

    }

	}	

		NodoFreq leer_maximo(const vector<NodoFreq>& heap) { //leo el maximo sin eliminarlo del heap
    		return heap[0];
		}

		NodoFreq pop_maximo(vector<NodoFreq>& heap) { //leo el maximo y lo elimino del heap
    		NodoFreq maximo = heap[0];
    		heap[0] = heap[heap.size()-1];
    		heap.pop_back();

    		int i = 0;
    		while (2*i+1 < (int)heap.size()) {
        		int hijo = 2*i+1;
        		if (hijo+1 < (int)heap.size() && heap[hijo+1].first < heap[hijo].first) {
            		hijo = hijo+1;
        		}

        		if (heap[i].first > heap[hijo].first) {
            		swap(heap[i], heap[hijo]);
            		i = hijo;
        		}
        		else {
            		break;
        		}
    		}

    		return maximo;
}

};

int main() {
	string num_str;
	long long id;
	unordered_map<long long, long long> num_map;

	while(cin >> id) {
		num_map[id]++;
	}
	arbolFrec arbol;

	
	for (auto& [id, freq]:num_map){
		arbol.crear_arbol({freq, id}, arbol.heap);
	}

	long long n1=arbol.pop_maximo(arbol.heap).second;
	long long n2=arbol.pop_maximo(arbol.heap).second;
	long long n3=arbol.pop_maximo(arbol.heap).second;

	cout << n1*n2*n3 << endl;

	return 0;
}
