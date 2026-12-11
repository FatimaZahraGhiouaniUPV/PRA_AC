#include <bits/stdc++.h>
#include <string>
#include <unordered_map>

using namespace std;

typedef unsigned long long ull;
typedef long long ll;

struct Node {
    int op;
    bool computed;
    int x, y;
    Node *n1, *n2;

    string n1key, n2key;

    Node(int op, int x, int y, string n1key, string n2key) {
	this->op = op;

	this->x = x;
	this->y = y;

	this->n1key = n1key;
	this->n2key = n2key;

	n1 = nullptr;
	n2 = nullptr;
    
	computed = false;
    }

    pair<int, int> getCoordsFromN1() {
	return {n1->x, n1->y};
    }

    pair<int, int> getCoordsFromN2() {
	return {n2->x, n2->y};
    }

    void update(unordered_map<string, Node*> &node_map) {
	n1 = node_map[n1key];
	n2 = node_map[n2key];
    }
};


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
	
    unordered_map<string, Node*> node_map;
    node_map["None"] = nullptr;

    string line;

    queue<Node*> q;

    while(getline(cin, line)) {
	stringstream ss(line);

	string name1, name2, name3;
	int op; ss >> op;
	if(op == 0) {
	    int x, y;
	    ss >> name1 >> x >> y;
	    Node* n = new Node(0, x, y, "None", "None");
	    n->computed = true;
	    node_map[name1] = n;
	} else if(op == 1) {
	    ss >> name1 >> name2 >> name3;
	    Node* n = new Node(1, -1, -1, name2, name3);
	    node_map[name1] = n;
	    n->n1 = node_map[name2];
	    n->n2 = node_map[name3];
	    q.push(n);
	} else {
	    int x, y;
	    ss >> name1 >> x >> y >> name2;
	    Node* n = new Node(2, x, y, name2, "None");
	    node_map[name1] = n;
	    n->n1 = node_map[name2];
	    q.push(n);
	}
    }

    while(!q.empty()) {
	Node* n = q.front();
	q.pop();

	cout << q.size() << endl;

	if(node_map["SHOVEL"]->computed) {
	    break;
	}
	n->update(node_map);

	if(n->op == 1) {
	    if(n->n1 == nullptr || n->n2 == nullptr) {
		q.push(n);
		continue;
	    } 

	    if(!n->n1->computed || !n->n2->computed) {
		q.push(n);
		continue;
	    }

	    auto [x1, y1] = n->getCoordsFromN1();
	    auto [x2, y2] = n->getCoordsFromN2();

	    n->x = (x1 + x2) / 2;
	    n->y = (y1 + y2) / 2;

	    n->computed = true;
	} else {
	    if(n->n1 == nullptr) {
		q.push(n);
		continue;
	    }
	    if(!n->n1->computed) {
		q.push(n);
		continue;
	    }
    
	    auto [x, y] = n->getCoordsFromN1();
	    n->x += x;
	    n->y += y;
	    
	    n->computed = true;
	}
    }

    cout << "SHOVEL: " << node_map["SHOVEL"]->x << "," << node_map["SHOVEL"]->y<<endl;

    return 0;
}
