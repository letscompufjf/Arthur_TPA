#include <bits/stdc++.h>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n; cin >> n;

    unordered_map<string, int> mp;
    string input;
    while(n--) {
        cin >> input;
        if(mp.find(input) == mp.end()) {
            mp[input]++;
            cout << "OK\n";
        }
        else {
            string new_name = input + to_string(mp[input]);
            mp[input]++;
            mp[new_name]++;
            cout << new_name << '\n';
        }
    }
}