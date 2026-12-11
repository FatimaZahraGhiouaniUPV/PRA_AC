#include <bits/stdc++.h>
#include <climits>
#include <sstream>

using namespace std;

typedef unsigned long long ull;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<vector<int>> adj(2026);
    vector<int> g(2026);
    vector<bool> exist(2026);

    string line;
    while(getline(cin, line)) {
	for(char &c : line) {
	    if(c == ',' || c == '-') {
		c = ' ';
	    }
	}
	stringstream ss(line);
	int u, v; 
	
	ss >> u;
	u--;
	while(ss >> v) {
	    v--;
	    adj[u].push_back(v);
	    adj[v].push_back(u);
	    exist[u] = true, exist[v] = true;
	    g[u]++, g[v]++;
	}
    }

    queue<int> q;
	
    for(int u = 0; u < 2026; u++) {
	if(g[u] <= 2 && exist[u]) {
	    q.push(u);
	}
    }

    vector<bool> visited(2026);
    vector<int> dist(2026);

    while(!q.empty()) {
	int u = q.front();
	q.pop();

	if(visited[u]) continue;

	visited[u] = true;

	for(int v : adj[u]) {
	    if(!visited[v])dist[v]++;
	    if(dist[v] == 4) {
		cout << v + 1 << endl;
		
	    }
	    q.push(v);
	}
    }

    return 0;
}
