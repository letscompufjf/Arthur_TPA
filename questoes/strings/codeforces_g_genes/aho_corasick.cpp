#include <bits/stdc++.h>
 
#define K 4
 
using namespace std;
 
unordered_map<char, int> conversao = {{'A', 0}, {'C', 1}, {'G', 2}, {'T', 3}};
 
/************************AHO CORASICK************************/
 
struct No {
  int prox[K] = {};
  int link = 0;
  int saida = 0;
  vector<int> ids; // identificadores dos genes que terminam naquela posição
};
 
vector<No> trie(1);
 
void add_string(const string &s, int id) {
  int i = 0;
 
  for (char c : s) {
    int pos = conversao[c];
 
    if (trie[i].prox[pos] == 0) {
      trie[i].prox[pos] = trie.size();
      trie.push_back({});
    }
 
    i = trie[i].prox[pos];
  }
  trie[i].ids.push_back(id);
}
 
void constroi_automato() {
  queue<int> q;
 
  for (int i = 0; i < K; i++) {
    if (trie[0].prox[i] != 0)
      q.push(trie[0].prox[i]);
  }
 
  while (!q.empty()) {
    int u = q.front();
    q.pop();
 
    for (int i = 0; i < K; i++) {
      int no_atual = trie[u].prox[i];
 
      if (no_atual != 0) {
 
        trie[no_atual].link = trie[trie[u].link].prox[i];
 
        int link = trie[no_atual].link;
        if (!trie[link].ids.empty())
          trie[no_atual].saida = link;
        else
          trie[no_atual].saida = trie[link].saida;
 
        q.push(no_atual);
      } else
        trie[u].prox[i] = trie[trie[u].link].prox[i];
    }
  }
}
 
/**********************************************************/
 
/*********************SQRT DECOMPOSITION********************/
 
int tamanho_blocos;
vector<int> ultimo_inicio;
vector<int> max_bloco;
 
void update_gene(int id, int inicio) {
  if (inicio > ultimo_inicio[id]) {
    ultimo_inicio[id] = inicio;
    int b = id / tamanho_blocos;
    max_bloco[b] = max(max_bloco[b], inicio);
  }
}
 
int query(int l, int num_genes) {
  int num_blocks = (num_genes + tamanho_blocos - 1) / tamanho_blocos;
 
  for (int b = 0; b < num_blocks; b++) {
    if (max_bloco[b] >= l) {
      int start_j = b * tamanho_blocos;
      int end_j = min(num_genes, (b + 1) * tamanho_blocos);
 
      for (int j = start_j; j < end_j; j++) {
        if (ultimo_inicio[j] >= l) {
          return j + 1;
        }
      }
    }
  }
  return -1;
}
 
/************************************************************/
 
int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
 
  // Entradas
  string codigo_genetico, gene;
  int num_genes, num_queries;
  int l, r;
 
  cin >> codigo_genetico;
  cin >> num_genes;
 
  vector<int> gene_lengths(num_genes);
  for (int i = 0; i < num_genes; i++) {
    cin >> gene;
    add_string(gene, i);
    gene_lengths[i] = gene.size();
  }
 
  constroi_automato();
 
  cin >> num_queries;
 
  int G = codigo_genetico.size();
  vector<vector<pair<int, int>>> queries(G);
  for (int i = 0; i < num_queries; i++) {
    cin >> l >> r;
    queries[r - 1].push_back({l - 1, i});
  }
 
  vector<int> respostas(num_queries);
  int estado_atual = 0;
 
  tamanho_blocos = max(1, (int)sqrt(num_genes));
  int num_blocos = (num_genes + tamanho_blocos - 1) / tamanho_blocos;
  ultimo_inicio.assign(num_genes, -1);
  max_bloco.assign(num_blocos, -1);
 
  for (int e = 0; e < G; e++) {
    int pos = conversao[codigo_genetico[e]];
    estado_atual = trie[estado_atual].prox[pos];
 
    int temp = estado_atual;
    while (temp > 0) {
      for (int gene_id : trie[temp].ids) {
        int s = e - gene_lengths[gene_id] + 1;
        update_gene(gene_id, s);
      }
      temp = trie[temp].saida;
    }
 
    for (const auto &q : queries[e]) {
      int l_q = q.first;
      int query_id = q.second;
      respostas[query_id] = query(l_q, num_genes);
    }
  }
 
  for (const int &r : respostas) {
    cout << r << '\n';
  }
 
  return 0;
}