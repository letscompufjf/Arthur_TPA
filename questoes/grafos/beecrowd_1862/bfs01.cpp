#include <bits/stdc++.h>

using namespace std;

int bfs(vector<vector<int>> &grafo, vector<int> &vis, int inicio) {
    int res = 1;
    vis[inicio] = 1;   
    queue<int> q;
    q.push(inicio);

    while(!q.empty()) {
        int v = q.front();
        q.pop();

        for(int u : grafo[v]) {
            
            if(!vis[u]) {
                res += 1;
                vis[u] = 1;
                q.push(u);
            }
        }
    }
    
    return res;
}

void solve(int n) {
    string input;
    vector<vector<int>> grafo(n, vector<int>(n, -1));

    for(int i = 0; i < n; i++) {
        cin >> input;
        for(int j = 0; j < input.length(); j++) {
            char c = input[j];
            if(c == 'S') 
                grafo[i][j] = 1;
        }
    }

    vector<int> vis(n, 0);
    for(int i = 0; i < n; i++) {
        
    }
    
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    while(cin >> n) 
        solve(n);

    return 0;
}