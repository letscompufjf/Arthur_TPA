#include <bits/stdc++.h>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n; cin >> n;
    
    set<int> s;
    int aux;
    while(n--) {
        cin >> aux;
        s.insert(aux);
    }

    cout << s.size();
}