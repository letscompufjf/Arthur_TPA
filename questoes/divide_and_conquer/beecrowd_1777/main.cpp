#include <bits/stdc++.h>

using namespace std;

struct Intervalo {
  int inicio, fim;

  bool operator<(const Intervalo &outro) const {
    if (inicio == outro.inicio)
      return fim < outro.fim;
    return inicio < outro.inicio;
  }
};

void solve(int caso_teste) {
  int n, c;
  cin >> n >> c;

  vector<Intervalo> cameras(c);

  for (int i = 0; i < c; i++)
    cin >> cameras[i].inicio >> cameras[i].fim;

  sort(cameras.begin(), cameras.end());
  vector<Intervalo> merged;

  merged.push_back(cameras[0]);
  for (int i = 1; i < c; i++) {
    Intervalo &ultimo = merged.back();
    if (cameras[i].inicio <= ultimo.fim)
      ultimo.fim = max(ultimo.fim, cameras[i].fim);
    else
      merged.push_back(cameras[i]);
  }

  int n_estrelas;
  cin >> n_estrelas;

  int estrela;
  int res = 0;
  for (int i = 0; i < n_estrelas; i++) {
    cin >> estrela;

    auto it = upper_bound(merged.begin(), merged.end(), estrela,
                          [](int val, const Intervalo &inter) -> bool {
                            return val < inter.inicio;
                          });
    int idx = distance(merged.begin(), it) - 1;

    if (idx >= 0 && idx <= merged[idx].fim)
      res += 1;
  }

  cout << "Caso #" << caso_teste << ": " << res << '\n';
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n;
  cin >> n;

  for (int i = 1; i <= n; i++) {
    solve(i);
  }
}