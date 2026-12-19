#include<iostream>
#include<vector>
#include <string>
#include <utility>
using namespace std;

using NodoFreq=pair<long long, string>;//frecuencia, id

void crear_arbol(NodoFreq data, vector<NodoFreq> &heap){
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

/*
int main(){

    vector<int> heap;
    heap.reserve(100); 
    crear_arbol(5,heap);
    crear_arbol(3,heap);
    crear_arbol(8,heap);
    crear_arbol(1,heap);
    crear_arbol(6,heap);


    cout <<"El maximo es: "<< pop_maximo(heap) << endl;

    return 0;
}
*/
