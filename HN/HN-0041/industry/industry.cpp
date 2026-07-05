#include <bits/stdc++.h>

using namespace std;

const int MAXN = 1e5 + 10, MAXX = 21;

int c, n, m, ind[MAXN], son[MAXN], cen;
int fa[MAXN][MAXX], dep[MAXN];

struct E{
  int u, v;
};
vector<int> g[MAXN];

void dfs(int x, int f){
  dep[x] = dep[f] + 1, fa[x][0] = f;
  for(int  i= 1; i < MAXX; i++){
    fa[x][i] = fa[fa[x][i - 1]][i - 1];
  }
  for(int xx: g[x]){
    if(xx == f) continue;
    dfs(xx, x);
  }
}

int Lca(int a, int b){
  if(dep[a] > dep[b]) swap(a, b);
  int d = dep[b] - dep[a];
  for(int i = 0; i < MAXX; i++){
    if(d >> i & 1) b = fa[b][i];
  } 
  if(a == b) return b;
  for(int i = MAXX - 1; i >= 0; i--){
    if(fa[a][i] != fa[b][i]){
      a = fa[a][i], b = fa[b][i];
    }
  }
  return fa[a][0];
}

int Dis(int a, int b){
  int lca = Lca(a, b);
  return dep[a] + dep[b] - 2 * dep[lca];
}

int main(){
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  cin >> c >> n;
  for(int i = 1, u, v; i < n; i++){
    cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u), ind[u]++, ind[v]++;
    if(c == 1) son[u] = v, son[v] = u;
  }
  for(int i = 1; i <= n; i++){
    if(ind[i] == n - 1) cen = i;
  }
  cin >> m;
  while(m--){
    int s, t, ox, oy, r;
    cin >> s >> t >> ox >> oy >> r;
    if(s == t){
        // cout << "case0: \n";
      cout << 1 << '\n';
      continue;
    }

    if(c <= 1){
      if(s == cen){
        // cout << "case1: \n";
        if(ox == 0 && oy == 0){
          if(r == 1) cout << (s == t) << '\n';
          else cout << 1 << '\n';
        } else if(ox == 0 && oy == 1){
          if(r == 1) cout << 1 << '\n';
          else cout << 2 << '\n';
        } else if(ox == 1 && oy == 0){
          if(r == 1) cout << 1 << '\n';
          else cout << 2 << '\n';
        } else if(ox == 1 && oy == 1){
          if(r == 1) cout << 2 << '\n';
          else cout << 4 << '\n';
        }
      } else if(t == cen){
        // cout << "case2: \n";
        if(ox == 0 && oy == 0){
          if(r == 1) cout << (s == t) << '\n';
          else cout << 1 << '\n';
        } else if(ox == 0 && oy == 1){
          if(r == 1) cout << 1 << '\n';
          else cout << 2 << '\n';
        } else if(ox == 1 && oy == 0){
          if(r == 1) cout << 1 << '\n';
          else cout << 2 << '\n';
        } else if(ox == 1 && oy == 1){
          if(r == 1) cout << 2 << '\n';
          else cout << 4 << '\n';
        }
      } else {
        // cout << "case3: \n";
        if(ox == 0 && oy == 0){
          cout << (r >= 3) << '\n';
        } else if(ox == 0 && oy == 1){
          cout << 1 + (r >= 2) + (r >= 3) << '\n';
        } else if(ox == 1 && oy == 0){
          cout << 1 + (r >= 2) + (r >= 3) << '\n';
        } else {
          if(r == 1) cout << 3 << '\n';
          else if(r == 2) cout << 7 << '\n';
          else cout << 9 << '\n';
        }
      }
      continue;
    }


    if(r == 1){
      if(ox == 0 && oy == 0){
        cout << (s == t) << '\n';
      } else if(ox == 1 && oy == 0){
        cout << 1 << '\n';
      } else if(ox == 0 && oy == 1){
        cout << 1 << '\n';
      } else {
        cout << Dis(s, t) << '\n';
      }
      continue;
    }
    cout << 0 << '\n';
  }
  return 0;
}