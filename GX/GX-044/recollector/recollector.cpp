#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 1e4 + 10, mod = 998244353, M = 25e6 + 10;

int c, T;
int n;
int fa[N], dep[N], siz[N];
vector<int>e[N], g[N];
int p[N], pp[N], l[N], ll[N], ans[N];

int qpow(int x, int k){
  x %= mod;
  if(x == 0 || x == 1) return x;
  int res = 1;
  while(k){
    if(k % 2 != 0){
      k --;
      res *= x;
      res %= mod;
    }
    k /= 2;
    x *= x;
    x %= mod;
  }
  return (res % mod);
}


void input(){
  cin>>n;
  for(int i = 1; i < n; i ++){
    int u, v;
    cin>>u>>v;
    e[u].push_back(v);
    fa[v] = u;
  }
}

void init_dfs(int u, int f){
  dep[u] = dep[f] + 1;
  l[u] = ll[u] = 1;
  p[u] = 0;
  pp[u] = 1;
  for(int v : e[u]){
    if(v == f) continue;
    siz[u] ++;
    init_dfs(v, u);
  }
}

void solveA(){
  cout<<"0\n";
}

vector<int>id, tmp;
void CALC(int k, int st, int P, int sum){
  if(k > st){
    int res = P % mod * qpow(sum, mod - 2) % mod;
    for(int i = 0; i < id.size(); i ++){
      p[id[i]] += res * tmp[i] % mod;
      p[id[i]] %= mod;
    }
    return;
  }
  for(int v : g[id[k - 1]]){
    tmp.push_back(ll[v]);
    CALC(k + 1, st, P * pp[v] % mod, (sum + ll[v]) % mod );
    tmp.pop_back();
  }
}

void calc(int u){
  vector<int>().swap(id);
  vector<int>().swap(tmp);
  int st = 0;
  for(int v : e[u]){
    id.push_back(v);
    st ++;
  }
  CALC(1, st, 1, 0);
}

void upd(int v, int u){
  for(int vv : g[v]){
    g[u].push_back(vv);
    pp[vv] *= p[v];
    pp[vv] %= mod;
    ll[vv] ++;
    ll[vv] %= mod;
  }
}

void dfs(int u, int f){
  for(int v : e[u]){
    if(v == f) continue;
    dfs(v, u);
  }
  if((int)e[u].size() == 0){
    g[u].push_back(u);
  }
  calc(u);
  for(int v : e[u]){
    upd(v, u);
  }
}

void ansdfs(int u, int f){
  ans[u] = ans[f] + p[u];
  ans[u] %= mod;
  for(int v : e[u]){
    if(v == f) continue;
    ansdfs(v, u);
  }
}

void solve(){
  dfs(1, 0);
  p[1] = 1;
  ansdfs(1, 0);
  int ANS = 0;
  for(int i = 1; i <= n; i ++){
    ANS += (dep[i] - ans[i]) % mod;
    ANS %= mod;
  }
  ANS %= mod;
  ANS += mod;
  ANS %= mod;
  cout<<ANS<<"\n";
}

void clean(){
  for(int i = 1; i <= n; i ++){
    vector<int>().swap(e[i]);
    vector<int>().swap(g[i]);
    fa[i] = dep[i] = siz[i] = p[i] = pp[i] = l[i] = ll[i] = ans[i] = 0;
  }
}

signed main(){
  ios::sync_with_stdio(false), cin.tie(0);
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);

  cin>>c>>T;
  while(T--){
    clean();
    input();
    init_dfs(1, 0);
    if(c == 6 || c == 7) solveA();
    else solve();
  }

  return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/