#include<bits/stdc++.h>

using namespace std;

const int MAX = 1e5 + 5;

vector<int> mp[MAX];

int c;
int n, m;
int s, t, ox, oy, r;

namespace WK1{
  int root, ans = 0;
  vector<int> st, a, b;
  int f(int x, int y){
    int rt = 0;
    if(x == y){return 1;};
    if(x != root) ++rt;
    if(y != root) ++rt;
    return rt + 1;
  }
  void solve(){
    ans = 0;
    st.clear(), a.clear(), b.clear();
    cin >> s >> t >> ox >> oy >> r;
    st.push_back(s), st.push_back(t);
    if(s != root && t != root) st.push_back(root);
    if(ox) a = st;
    else a.push_back(s);
    if(oy) b = st;
    else b.push_back(t);
    for(int i : a){
      for(int j : b){
        ans += f(i, j) <= r;
      }
    }
    cout << ans << '\n';
  }
  void work(){
    root = 1;
    for(int i = 1; i <= n; i++){
      if(mp[i].size() > 1) root = i;
    }
    while(m--){
      solve();
    }
  }
}

namespace WK2{
  int dep[MAX], tp[MAX], mxs[MAX], sz[MAX], ft[MAX];
  void dfs1(int x){
    sz[x] = 1;
    for(int i : mp[x]){
      if(i != ft[x]){
        ft[i] = x, dep[i] = dep[x] + 1;
        dfs1(i);
        sz[x] += sz[i];
        if(sz[mxs[x]] < sz[i]) mxs[x] = i;
      }
    }
  }
  void dfs2(int x){
    if(mxs[x]) tp[mxs[x]] = tp[x], dfs2(mxs[x]);
    for(int i : mp[x]){
      if(i != ft[x] && i != mxs[x]){
        tp[i] = i;
        dfs2(i);
      }
    }
  }
  int LCA(int x, int y){
    while(tp[x] != tp[y]){
      if(dep[tp[x]] < dep[tp[y]]) swap(x, y);
      x = ft[tp[x]];
    }
    if(dep[x] < dep[y]) swap(x, y);
    return y;
  }
  void solve(){
    cin >> s >> t >> ox >> oy >> r;
    if(!ox && !oy){cout << (s == t) << '\n';}
    else if(!ox && oy){cout << 1 << '\n';}
    else if(ox && !oy){cout << 1 << '\n';}
    else if(ox && oy){
      int lca = LCA(s, t);
      cout << dep[s] + dep[t] - dep[lca] * 2 + 1 << '\n';
    }
  }
  void work(){
    dep[1] = 1, tp[1] = 1;
    dfs1(1), dfs2(1);
    while(m--){
      solve();
    }
  }
}

namespace WK3{
  int len[MAX], ft[MAX], cnt = 0, root;
  vector<int> p[MAX];
  vector<vector<int> > u;
  map<vector<int>, bool> ok;
  bool sam(int x, int y){
    if(x == y){return 1;};
    if(len[x] != len[y]){return 0;};
    if(p[x].size() != p[y].size()){return 0;};
    for(int i = 0; i < p[x].size(); i++){
      if(!sam(p[x][i], p[y][i])){return 0;};
    }
    return 1;
  }
  bool cmp(int x, int y){  // ? x > y
    if(len[x] > len[y]){return 1;};
    for(int i = 0; i < min(p[x].size(), p[y].size()); i++){
      if(sam(p[x][i], p[y][i])){continue;}
      return cmp(p[x][i], p[y][i]);
    }
    return p[x].size() > p[y].size();
  }
  void dfs(int x){
    len[x] = 1, p[x].clear();
    for(int i : mp[x]){
      if(i != ft[x]){
        ft[i] = x;
        dfs(i);
        len[x] = max(len[x], len[i] + 1);
        p[x].push_back(i);
      }
    }
    sort(p[x].begin(), p[x].end(), cmp);
  }
  void udfs(int x){
    int f = ft[x];
    for(int i : mp[x]){
      if(i != f){
        if(!ok[p[i]]){
          ok[p[i]] = 1;
          u.push_back(p[i]);
        }
      }
    }
  }
  void zy(int x){
    for(int i : mp[x]){
      if(i != ft[x]){
        len[x] = max(len[x], len[i] + 1);
        p[x].push_back(i);
      }
    }
    sort(p[x].begin(), p[x].end(), cmp);
  }
  void swp(int x, int y){  // x replace y
    ft[y] = x, ft[x] = 0;
    len[x] = len[y] = 1, p[x].clear(), p[y].clear();
    zy(y), zy(x);
    root = x;
  }
  stack<int> d;
  void solve(){
    cin >> s >> t >> ox >> oy >> r;
    if(s == t){cout << 1 << '\n';}
    else{
      int h = 0;
      if(3 <= c && c <= 4){
        while(s != root){
          d.push(s);
          s = ft[s];
        }
        while(d.size()){
          swp(d.top(), root);
          d.pop();
        }
        for(int i = 0; i < p[root].size(); i++){
          if(i == t){
            if(i){
              h += cmp(p[root][0], t);
            }
            break;
          }
        }
      }else{
        for(int i = 1; i <= n; i++) ft[i] = 0; 
        root = s;
        dfs(s);
        for(int i = 1; i <= n; i++){
          if(i != t) h += cmp(i, t);
        }
      }
      
      h += 1;
      cout << (h <= r) << '\n';
    }
  }
  void work(){
    dfs(1), root = 1;
    while(m--){
      solve();
    }
  }
}

int main(){
  ios::sync_with_stdio(false), cin.tie(0);
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  cin >> c;
  cin >> n;
  for(int i = 1, u, v; i < n; i++){
    cin >> u >> v;
    mp[u].push_back(v), mp[v].push_back(u);
  }
  cin >> m;
  if(c == 1) WK1::work();
  else if(c == 2) WK2::work();
  else if(3 <= c && c <= 11) WK3::work();
  
  return 0;
}