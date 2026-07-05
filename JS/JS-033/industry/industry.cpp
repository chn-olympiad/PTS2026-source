#include<bits/stdc++.h>

using i64 = long long;
template<typename T> void chmin(T& a, T b){ a = std::min(a, b); }
template<typename T> void chmax(T& a, T b){ a = std::max(a, b); }
template<typename T> int sz(T a){ return (int)a.size(); }

void OF(std::string file){
  freopen((file + ".in").c_str(), "r", stdin);
  freopen((file + ".out").c_str(), "w", stdout);
}

int type;

int n;
std::vector<std::vector<int> > adj;
struct Query{
  int u, v, type_x, type_y, rk;
};
int q;
std::vector<Query> query;
void input(){
  std::cin >> n;
  adj.assign(n, {});
  for(int i = 0; i < n - 1; i++){
    int u, v;
    std::cin >> u >> v;
    --u, --v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  std::cin >> q;
  query.resize(q);
  for(int i = 0; i < q; i++){
    int u, v, type_x, type_y, rk;
    std::cin >> u >> v >> type_x >> type_y >> rk;
    --u, --v, --rk;
    query[i] = {u, v, type_x, type_y, rk};
  }
}

std::vector<int> deep, fa;
namespace init{
  void dfs(int u = 0){
    deep[u] = fa[u] == -1 ? 0 : deep[fa[u]] + 1;
    for(int v : adj[u]) if(v != fa[u]) {
      fa[v] = u;
      dfs(v);
    }
  }
  void init(){
    deep.resize(n), fa.assign(n, -1);
    dfs();
  }
}

std::vector<i64> ans;
namespace flower{
  void solve(){
    int center;
    for(int u = 0; u < n; u++) if(sz(adj[u]) > 1) {
      center = u; break;
    }
    for(int t = 0; t < q; t++){
      std::vector<int> chain;
      {
        int u = query[t].u, v = query[t].v;
        if(u == v) chain = {u};
        else if(u == center or v == center) chain = {u, v};
        else chain = {u, center, v};
      }
      std::vector<int> x;
      {
        if(query[t].type_x == 0){
          x = {query[t].u};
        } else {
          x = chain;
        }
      }
      std::vector<int> y;
      {
        if(query[t].type_y == 0){
          y = {query[t].v};
        } else {
          y = chain;
        }
      }
      for(int u : x) for(int v : y) {
        int real;
        if(u == center){
          real = v == center ? 0 : 1;
        } else {
          real = v == u ? 0 : v == center ? 1 : 2;
        }
        ans[t] += real <= query[t].rk;
      }
    }
  }
}

namespace rk1{
  void solve(){
    for(int t = 0; t < q; t++){
      int u = query[t].u, v = query[t].v;
      if(query[t].type_x == 0 and query[t].type_y == 0){
        ans[t] = u == v;
      } else if(query[t].type_x == 0 or query[t].type_y == 0){
        ans[t] = 1;
      } else {
        while(u != v){
          if(deep[u] > deep[v]){
            u = fa[u];
          } else {
            v = fa[v];
          }
          ans[t]++;
        }
        ans[t]++;
      }
    }
  }
};

namespace nm2000op00{
  std::vector<int> topo;
  std::vector<std::vector<int> > son;
  void dfs(int u = 0, int f = -1){
    topo.push_back(u);
    for(int v : adj[u]) if(v != f){
      dfs(v, u);
      son[u].push_back(v);
    }
  }
  void solve(){
    for(int t = 0; t < q; t++){
      int u = query[t].u, v = query[t].v;
      topo.clear(), son.assign(n, {});
      dfs(u);
      std::vector<std::vector<bool> > g(n, std::vector<bool>(n));
      std::reverse(topo.begin(), topo.end());
      for(int index_i = 0; index_i < n; index_i++){
        int i = topo[index_i];
        std::sort(son[i].begin(), son[i].end(), [&](int x, int y) -> bool{
          return g[x][y];
        });
        for(int index_j = 0; index_j < index_i; index_j++){
          int j = topo[index_j];
          auto& vi = son[i], vj = son[j];
          bool determined = false;
          for(int p = 0; p < std::min(sz(vi), sz(vj)); p++){
            if(g[vi[p]][vj[p]]){
              determined = true;
              g[i][j] = true;
              break;
            } else if(g[vj[p]][vi[p]]){
              determined = true;
              g[j][i] = true;
              break;
            }
          }
          if(not determined){
            if(sz(vi) > sz(vj)) g[i][j] = 1;
            else if(sz(vj) > sz(vi)) g[j][i] = 1;
          }
        }
      }
      int real = 0;
      for(int i = 0; i < n; i++) real += g[i][v];
      ans[t] = real <= query[t].rk;
    }
  }
};

void output(){
  for(int t = 0; t < q; t++){
    std::cout << ans[t] << "\n";
  }
}

int main(){
  OF("industry");

  std::cin >> type;
	input();
  init::init();
  ans.assign(q, 0);
  if(type == 1){
  	flower::solve();
  } else if(type == 2) {
    rk1::solve();
  } else if(type == 5 or type == 6 or type == 7 or type == 8){
    nm2000op00::solve();
  }
	output();

	return 0;
}