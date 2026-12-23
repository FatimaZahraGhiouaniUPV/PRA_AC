#include <algorithm>
#include <iostream>
#include <vector>
#include <set>

using namespace std;

template<typename T>
class Node {
    public:
	T data;
	Node* next;
	    
	Node(T data) {
	    this->data = data;
	    next = nullptr;
	}
};

template<typename T>
class LinkedList {
    private:
	size_t size;
	Node<T>* first;

    public:
	LinkedList() {
	    first = nullptr;
	    size = 0;
	}

	~LinkedList() {
	    Node<T>* curr = first;

	    while(curr != nullptr) {
		Node<T>* aux = curr->next;
		delete curr;
		curr = aux;
	    }
	}

	void push_back(T data) {
	    Node<T>* n = new Node(data);
	    if(first == nullptr) {
		first = n;
		return;
	    }

	    Node<T>* curr = first; 
	    while(curr->next != nullptr) {
		curr = curr->next;
	    }
	    curr->next = n;
	}

	size_t getSize() { return size; }
	Node<T>* getFirst() { return first; }
};

template<typename T>
class HashTable {
    private:
	size_t maxSize = 20;
	vector<LinkedList<pair<int, T>>> storage;
	T porSiAcaso;

	int hash(int key) { return key % maxSize; }

    public:
	HashTable(T porSiAcaso) {
	    storage.resize(maxSize);
	    this->porSiAcaso = porSiAcaso;
	}

	bool find(int key) {
	    bool aux = false;

	    int pos = hash(key);

	    Node<pair<int, T>>* curr = storage[pos].getFirst();
	    while(curr != nullptr) {
		if(curr != nullptr && curr->data.first == key) {
		    aux = true;
		    break;
		}
		curr = curr->next;
	    }

	    return aux;
	}

	void insert(int key, T data) {
	    if(find(key)) {
		int pos = hash(key);
		Node<pair<int, T>>* curr = storage[pos].getFirst();
		while(curr != nullptr && curr->data.first != key) {
		    curr = curr->next;
		}
		curr->data = {key, data};
		return;
	    }	

	    int pos = hash(key);
	    pair<int, T> d = {key, data};
	    storage[pos].push_back({key, data});
	}

	T get(int key) {
	    int pos = hash(key);

	    Node<pair<int, T>>* curr = storage[pos].getFirst();
	    while(curr != nullptr && curr->data.first != key) {
		curr = curr->next;
	    }
	    if(curr == nullptr) return porSiAcaso;

	    return curr->data.second;
	}
};

int converter(const string key) {
    int ans = 0;
    for(char c : key) ans += (c - '0');

    return ans;
}

int particion(vector<pair<int, int>> &arr, int l, int r) {
    int j = l;
    int p = arr[r].first;
    for(int i = l; i < r; i++) {
	if(arr[i].first <= p) {
	    swap(arr[i], arr[j]);
	    j++;
	}
    }
    swap(arr[j], arr[r]);

    return j;
}

void quicksort(vector<pair<int, int>> &arr, int l, int r) {
    if(l >= r) return;

    int ip = particion(arr, l, r);
    
    quicksort(arr, l, ip - 1);
    quicksort(arr, ip + 1, r);
}

int main() {
    HashTable<int> th(0);
    set<string> names;
    
    string line;

    set<int> nums;
    int a;
    while(cin >> a) {
	nums.insert(a);
	th.insert(a, th.get(a) + 1);
    }

    vector<pair<int, int>> arr;
    for(int a : nums) {
	arr.push_back({th.get(a), a});
    }

    quicksort(arr, 0, arr.size() - 1);

    reverse(arr.begin(), arr.end());

    long long ans = 1;
    for(int i = 0; i < 3; i++) ans *= arr[i].second;

    cout << ans << '\n';

    return 0;
}
