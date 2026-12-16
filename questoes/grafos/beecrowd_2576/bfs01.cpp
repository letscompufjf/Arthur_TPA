#include <bits/stdc++.h>

using namespace std;
using pii = pair<int, int>;
const int INF = 1e9;

int dijkstra(int n, vector<vector<pii>> &grafo, int inicio, int fim) {
  vector<int> custos(n + 1, INF);
  custos[inicio] = 0;

  priority_queue<pii, vector<pii>, greater<pii>> pq;
  pq.push({0, inicio});

  while (!pq.empty()) {
    int custo_atual = pq.top().first;
    int circulo_atual = pq.top().second;
    pq.pop();

    if (circulo_atual == fim)
      return custo_atual;

    if (custo_atual > custos[circulo_atual])
      continue;

    for (const pii &aresta : grafo[circulo_atual]) {
      int u = aresta.first;
      int u_custo = aresta.second;
      int novo_custo = custo_atual + u_custo;

      if (novo_custo < custos[u]) {
        custos[u] = novo_custo;
        pq.push({novo_custo, u});
      }
    }
  }

  return INF;
}

int bfs01(int n, vector<vector<pii>> &grafo, int inicio, int fim) {
  vector<int> custos(n + 1, INF);
  custos[inicio] = 0;

  deque<int> dq;
  dq.push_back(inicio);

  while (!dq.empty()) {
    int circulo_atual = dq.front();
    dq.pop_front();

    if (circulo_atual == fim)
      return custos[fim];

    for (const pii &aresta : grafo[circulo_atual]) {
      int u = aresta.first;
      int u_custo = aresta.second;
      int novo_custo = custos[circulo_atual] + u_custo;

      if (novo_custo < custos[u]) {
        custos[u] = novo_custo;

        if (u_custo == 0)
          dq.push_front(u);
        else
          dq.push_back(u);
      }
    }
  }

  return INF;
}

void solve(int c, int s, int inicio, int fim) {
  vector<vector<pii>> grafo(c + 1);

  int from, to;
  for (int i = 0; i < s; i++) {
    cin >> from >> to;
    grafo[from].push_back({to, 0});
    grafo[to].push_back({from, 1});
  }

  int bibi = bfs01(c, grafo, inicio, fim);
  int bibika = bfs01(c, grafo, fim, inicio);

  if (bibi == bibika)
    cout << "Bibibibika\n";
  else if (bibi < bibika)
    cout << "Bibi: " << bibi << '\n';
  else
    cout << "Bibika: " << bibika << '\n';
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int c, s, inicio, fim;
  while (cin >> c >> s >> inicio >> fim) {
    solve(c, s, inicio, fim);
  }

  return 0;
}