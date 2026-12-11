#include <bits/stdc++.h>
#include <string>

using namespace std;

typedef unsigned long long ull;
typedef long long ll;

int computeCommand(const string &cmd, int num) {
    stringstream ss(cmd);

    int op; ss >> op;

    int prevNum = num;

    if(op == 0) {
	int a; ss >> a;
	if(num == 0)
	    num = a;
	else
	    num = (num * 10) + a;
    } else if(op == 1) {
	int a; ss >> a;
	num *= a;
    } else if(op == 2) {
	int a; ss >> a;
	num /= a;
    } else if(op == 3) {
	char a, b; ss >> a >> b;

	string num_str = to_string(num);

	for(char &c : num_str)
	    if(c == a) c = b;

	num = stoi(num_str);
    } else if(op == 4) {
	string result;
    
	if(num == 0) result.push_back('0');

	while(num > 0) {
	    result.push_back((num % 8) + '0');
	    num /= 8;
	}

	reverse(result.begin(), result.end());
	
	num = stoi(result);
    } else {
	num /= 10;
    }

    if(num > 9999) num = prevNum;

    return num;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> commands;
    string line;

    while(getline(cin, line)) {
	commands.push_back(line);
    }

    vector<bool> visited(10000);

    queue<int> q;
    q.push(0);

    while(!q.empty()) {
	int v = q.front();
	q.pop();

	for(const string &cmd : commands) {
	    int ans = computeCommand(cmd, v);
	    if(!visited[ans]) {
		visited[ans] = true;
		q.push(ans);
	    }
	}
    }

    int ans = 0;
    for(int i = 0; i < 10000; i++) {
	if(visited[i]) ans += i;
    } 

    cout << ans << endl;

    return 0;
}
