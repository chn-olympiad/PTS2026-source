#include<bits/stdc++.h>
using namespace std;
const int N = 2005,M = 1e5 + 5;
int c,n,m,bt[N][N],f[N],rak[N][N],id[N];
int st[M][20],d[M];
vector<int> e[M],son[N];
mt19937 rnd1,rnd2;
void dfs1(int x,int fa){
  f[x] = fa;
  for (int y = f[x];y;y = f[y]){
    son[y].push_back(x);
  }
  for (auto i : e[x]){
    if (i ^ fa){
      dfs1(i,x);
    }
  }
}
int cmp1(int x,int y){
  if (bt[x][y]){
    return bt[x][y];
  }  
  int ans = 0,sa = son[x].size(),sb = son[y].size();
  for (int i = 0;i < min(sa,sb);i++){
    int op = cmp1(son[x][i],son[y][i]);
    if (op == 1){
      ans = 1;
      break;
    }
    if (op == 3){
      ans = 3;
      break;
    }
  }
  if (!ans){
    (sa > sb) && (ans = 1);
    (sa == sb) && (ans = 2);
    (sa < sb) && (ans = 3);
  }
  return bt[x][y] = ans;
}
bool cmp(int x,int y){
  return cmp1(x,y) == 1;
}
void dfs2(int x,int fa){
  for (auto i : e[x]){
    if (i ^ fa){
      dfs2(i,x);
    }
  }
  sort(son[x].begin(),son[x].end(),cmp);
}
void dfs3(int x,int fa){
  st[x][0] = fa;
  for (int i = 1;i < 20;i++){
    st[x][i] = st[st[x][i - 1]][i - 1];
  }
  for (auto i : e[x]){
    (i ^ fa) && (d[i] = d[x] + 1,dfs3(i,x),1);
  }
}
int lca(int x,int y){
  (d[x] > d[y]) && (swap(x,y),1);
  for (int i = 19;i >= 0;i--){
    ((d[y] - d[x]) & (1 << i)) && (y = st[y][i]);
  }
  if (x == y){
    return y;
  }
  for (int i = 19;i >= 0;i--){
    (st[x][i] ^ st[y][i]) && (x = st[x][i],y = st[y][i]);
  }
  return st[x][0];
}
signed main(){
  freopen("industry.in","r",stdin);
  freopen("industry.out","w",stdout);
  cin >> c >> n;
  for (int i = 1,u,v;i < n;i++){
    cin >> u >> v;
    e[u].push_back(v);
    e[v].push_back(u);
  }
  if (c == 1){
    int rt = 0;
    for (int i = 1;i <= n;i++){
      (e[i].size() == n - 1) && (rt = i);
    }
    
    cin >> m;
    auto sp = [&](int s,int t,int o){
      if ((o == 0) || (s == t)){
        return vector<int>{s};
      }
      if ((s == rt) || (t == rt)){
        return vector<int>{s,t};
      }
      return vector<int>{s,rt,t};
    };
    for (int i = 1,s,t,ox,oy,r;i <= m;i++){
      cin >> s >> t >> ox >> oy >> r;
      vector<int> vs = sp(s,t,ox),vy = sp(t,s,oy);
      int cnt = 0;
      for (auto a : vs){
        for (auto b : vy){
          int rak = 0;
          (a == b) && (rak = 1);
          ((a ^ b) && (a == rt)) && (rak = 2);
          ((a ^ b) && (b == rt)) && (rak = 2);
          ((a ^ b) && (a ^ rt) && (b ^ rt)) && (rak = 3);
          cnt += (rak <= r);
        }
      }
      cout << cnt << "\n";
    }
    return 0;
  }
  if (c == 2){
    dfs3(1,0);

    cin >> m;
    for (int i = 1,s,t,ox,oy,r;i <= m;i++){
      cin >> s >> t >> ox >> oy >> r;
      cout << ((ox && oy)?d[s] + d[t] - 2 * d[lca(s,t)] + 1:((ox || oy)?1:(s == t))) << "\n";
    }
    return 0;
  }
  iota(id + 1,id + n + 1,1);
  for (int i = 1;i <= n;i++){
    for (int j = 1;j <= n;j++){
      fill(bt[j],bt[j] + n + 1,0);
      son[j].clear();
    }
    dfs1(i,0),dfs2(i,0);
    for (int j = 1;j <= n;j++){
      rak[i][j] = 1;
      /*j>k 1 j=k 2 j<k 3 bzd 0*/
      for (int k = 1;k <= n;k++){
        rak[i][j] = rak[i][j] + (cmp1(j,k) == 3); 
      }
    }
  }
  cin >> m;
  for (int i = 1,s,t,ox,oy,r;i <= m;i++){
    cin >> s >> t >> ox >> oy >> r;
    cout << (rak[s][t] <= r) << "\n";
  }
}
/*
self kill 
jump building 
how to speak 'all in' in chinese?

*/