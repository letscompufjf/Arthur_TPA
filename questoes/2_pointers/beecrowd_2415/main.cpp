#include <bits/stdc++.h>
#include <climits>

using namespace std;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n;
  cin >> n;

  vector<int> v(n);
  for (int &num : v)
    cin >> num;

  int l = 0, r = 1;
  int res = INT_MIN;
  while (r <= n - 1) {
    if (v[l] == v[r]) {
      res = max(res, r - l + 1);
      r++;
    } else {
      l = r;
      r = l + 1;
    }
  }

  cout << res << '\n';

  return 0;
}