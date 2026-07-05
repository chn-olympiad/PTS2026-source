#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define ep emplace
#define eb emplace_back
#define fr(a,b,c) for(int a = (b);a <= (c);a ++)
using namespace std;
const int N = 6000;
const ull MOD = 998244353;
int C,T;
int n,u,v,h[N],s[N];
ull f[N][N],F[N][N],G[N][N],g[N],E[N],ans,nb[N];
vector<int> e[N];
ull qp(ull a,ull b){
  ull c = 1;
  while(b){
    if(b & 1) c = c * a % MOD;
    b >>= 1,a = a * a % MOD;
  }
  return c;
}
ull inv(ull x){return qp(x,MOD - 2);}
void sch(int u,int fa){
  int sh = 0;
  h[u] = s[u] = 1;
  vector<int> sons;
  sons.eb(0);
  for(auto v : e[u]) if(v != fa) sch(v,u),sons.eb(v),h[u] = max(h[u],h[v] + 1),s[u] += s[v],sh += h[v];
  if(h[u] == 1){
    f[u][1] = 1;return;}
  fr(i,0,n + 1) fr(j,0,sh) F[i][j] = G[i][j] = 0;
  F[0][0] = G[sons.size()][0] = 1;
  sh = 0;
  fr(i,1,sons.size() - 1){
    int v = sons[i];
    fr(j,0,sh) fr(k,1,h[v]) F[i][j + k] = (F[i][j + k] + F[i - 1][j] * f[v][k]) % MOD;
    sh += h[v];
  }
  sh = 0;
  for(int i = sons.size() - 1;i;i --){
    int v = sons[i];
    fr(j,0,sh) fr(k,1,h[v]) G[i][j + k] = (G[i][j + k] + G[i + 1][j] * f[v][k]) % MOD;
    sh += h[v];
  }
  fr(i,1,sons.size() - 1){
    int v = sons[i];
    fr(i,0,sh) nb[i] = 0;
    fr(j,0,sh) fr(k,0,sh - j) nb[j + k] = (nb[j + k] + F[i - 1][j] * G[i + 1][k]) % MOD;
    fr(i,1,h[v]){
      ull tmp = 0;
      fr(j,0,sh) tmp += i * inv(i + j) % MOD * f[v][i] % MOD * nb[j] % MOD;
      E[v] = (E[v] + tmp) % MOD,f[u][i + 1] = (f[u][i + 1] + tmp) % MOD;
    }
    E[v] = (1 - E[v] + MOD) % MOD;
    ans = (ans + E[v] * s[v]) % MOD;
  }
}
int main(){
  cin.tie(0)->sync_with_stdio(0);
  freopen("recollector.in","r",stdin);
  freopen("recollector.out","w",stdout);
  cin >> C >> T;
  while(T --){
    cin >> n;
    fr(i,1,n) fr(j,1,n) f[i][j] = 0;
    fr(i,1,n) e[i].clear(),g[i] = E[i] = 0;
    ans = 0;
    fr(i,1,n - 1){
      cin >> u >> v;
      e[u].eb(v),e[v].eb(u);
    }
    sch(1,0);
    printf("%llu\n",ans);
  }
  return 0;
}






