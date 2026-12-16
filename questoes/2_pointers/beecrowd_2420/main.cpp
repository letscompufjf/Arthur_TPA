#include <bits/stdc++.h>

using namespace std;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n;
  cin >> n;
  vector<int> v(n);
  for (int &num : v)
    cin >> num;

  int soma_esq = v[0], soma_dir = v[n - 1];
  int l = 0, r = n - 1;

  while (l < r) {
    if (soma_esq <= soma_dir) {
      l++;
      soma_esq += v[l];
    } else {
      r--;
      soma_dir += v[r];
    }
  }

  cout << l << '\n';
  return 0;
}
