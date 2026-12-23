//ÁRBOL DE DEPENDENCIAS
#include <bits/stdc++.h>
#include <string>
#include <unordered_map>
#include <queue>
#include <sstream>

using namespace std;

typedef unsigned long long ull;
typedef long long ll;

class Node{
	private:
	int op;
    bool computed;
    int x, y;
    Node *n1, *n2;
    string n1key, n2key;

	public:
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
	int getOp() const{
		return op;
	}
	bool isComputed(){
		return computed;
	}

	void setComputed(bool val){
		computed=val;
	}
	int getX(){
		return x;
	}
	int getY(){
		return y;
	}
	void setCoords(int x, int y){
		this->x=x;
		this->y=y;

	}
	void addCoords(int dx, int dy){
		x+=dx;
		y+=dy;
	}
	bool conN1() const{
		return n1!=nullptr;
	}
	bool conN2() const{
		return n2!=nullptr;
	}
	bool isN1Computed() const{
		return n1!=nullptr && n1->computed;
	}
	bool isN2Computed() const{
		return n1!=nullptr && n2!=nullptr && n2->computed;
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


    while(getline(cin, line))  {
		auto posBetween=line.find(" is between ");
		if (posBetween!=string::npos){
			string nom1=line.substr(0,posBetween);
			string resto = line.substr(posBetween+12); //Después de "is between"
			auto posAnd = resto.find(" and ");
			string nom2= resto.substr(0, posAnd);
			string nom3=resto.substr(posAnd+5);

			Node* n=new Node(1, -1, -1, nom2, nom3);
			node_map[nom1]=n;
			q.push(n);
			continue;
		}

		auto posIs=line.find(" is ");
		auto posFrom=line.find(" from ");
		if (posIs!=string::npos && posFrom!=string::npos){
			string nom1=line.substr(0,posIs);
			string coord=line.substr(posIs+4, posFrom-(posIs+4));
			string nom2=line.substr(posFrom+6);
			for (char& c:coord){
				if (c==','){
					c=' ';
				}
			}
			stringstream cs(coord);
			int x=0, y=0;
			cs >> x >> y;
			Node* n = new Node(2,x,y,nom2, "None");
			node_map[nom1]=n;
			q.push(n);
		}

		auto posAt = line.find(" is at ");
		if (posAt != string::npos) {
    		string nom1= line.substr(0, posAt);
    		string coord= line.substr(posAt + 7); //Después de " is at "
    		for (char& c : coord) {
        		if (c==',') {
					c = ' ';
				}
    		}
    		stringstream cs(coord);
    		int x = 0, y = 0;
    		cs >> x >> y;

    		Node* n = new Node(0, x, y, "None", "None");
    		n->setComputed(true);
    		node_map[nom1] = n;
    		continue;
}

	
    }

    while(!q.empty()) {
	Node* n = q.front();
	q.pop();

	cout << q.size() << endl;

	if(node_map["SHOVEL"]->isComputed()) {
	    break;
	}
	n->update(node_map);

	if(n->getOp() == 1) {
	    if(!n->conN1()|| !n->conN2()) {
		q.push(n);
		continue;
	    } 

	    if(!n->isN1Computed() || !n->isN2Computed()) {
		q.push(n);
		continue;
	    }

	    auto [x1, y1] = n->getCoordsFromN1();
	    auto [x2, y2] = n->getCoordsFromN2();

		int cordX=n->getX();
		int cordY=n->getY();
	    cordX = (x1 + x2) / 2;
	    cordY = (y1 + y2) / 2;
		n->setCoords(cordX, cordY);

	    n->setComputed(true);
	} else {
	    /*if(n->isN1Computed()) {
		q.push(n);
		continue;
	    }*/
	    if(!n->isN1Computed()) {
		q.push(n);
		continue;
	    }
		int cordX=n->getX();
		int cordY=n->getY();
	    auto [x, y] = n->getCoordsFromN1();
	    cordX += x;
	    cordY += y;
		n->setCoords(cordX, cordY);
	    
	    n->setComputed(true);
	}
    }

    cout << "SHOVEL: " << node_map["SHOVEL"]->getX() << "," << node_map["SHOVEL"]->getY() << endl;

    return 0;
}

/*stringstream ss(line);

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
	}*/

	/*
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
*/