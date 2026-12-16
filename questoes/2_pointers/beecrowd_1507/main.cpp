#include <bits/stdc++.h>

using namespace std;

bool query(string &original, string &subs) {
  int i = 0, j = 0;

  while (i < original.size() && j < subs.size()) {
    if (original[i] == subs[j])
      j++;
    i++;
  }

  return j == subs.size();
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n_testes;
  cin >> n_testes;
  while (n_testes--) {
    string original;
    cin >> original;
    int n_queries;
    cin >> n_queries;
    while (n_queries--) {
      string subs;
      cin >> subs;
      query(original, subs) ? cout << "Yes\n" : cout << "No\n";
    }
  }
}