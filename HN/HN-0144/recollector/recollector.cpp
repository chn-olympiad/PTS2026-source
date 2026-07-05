#include<bits/stdc++.h>
using namespace std;
const int N = 5005,mod = 998244353;
int sz[N],n,inv[N],mn[N],mx[N];
vector<int> e[N],ne[N];
struct node{
  int f,g;
}ltmp[N][N],rtmp[N][N],f[N][N];
struct cnode{
  __int128 f,g;
}tmp[N];
node operator * (const node& a,const node &b){
  static node c;
  c.f = 1ll * a.f * b.f % mod;
  c.g = (1ll * a.g * b.f + 1ll * a.f * b.g) % mod;
  return c;
}
node operator + (const node&a ,const node &b){
  static node c;
  c.f = a.f + b.f,c.g = a.g + b.g;
  (c.f >= mod) && (c.f -= mod),(c.g >= mod) && (c.g -= mod);
  return c;
}
void Mul(node &a,const node &b,const node& c){
  a.f = (a.f + 1ll * b.f * c.f) % mod;
  a.g = (a.g + 1ll * b.g * c.f + 1ll * b.f * c.g) % mod;
}
void cmul(cnode &a,node &b,node &c){
  a.f += 1ll * b.f * c.f;
  a.g += 1ll * b.g * c.f + 1ll * b.f * c.g;
}
node operator * (cnode &a,node &b){
  static node c;
  c.f = 1ll * (int)a.f * b.f % mod;
  c.g = (1ll * (int)a.g * b.f + 1ll * a.f * (int)b.g) % mod;
  return c;
}
#define cz(x) mx[x] - mn[x]
void dfs(int x,int fa){
  sz[x] = 0,ltmp[0][0] = node{1,0},ne[x].clear();
  mn[x] = 1e9,mx[x] = 0;
  int smn = 0;
  for (auto i : e[x]){
    if (i ^ fa){
      dfs(i,x);
      mx[x] = max(mx[x],mx[i] + 1);
      mn[x] = min(mn[x],mn[i] + 1); 
      smn += mn[i];
      ne[x].push_back(i);
      sz[x] += sz[i];
    }
  }
  if (sz[x] == 0){
    sz[x] = 1,f[x][0] = node{0,0},f[x][1] = node{1,0};
    mn[x] = mx[x] = 1;
    return;
  }
  int sum = 0;
  for (int id = 0;id < ne[x].size();id++){
    int i = ne[x][id];
    if (i ^ fa){
      for (int j = 0;j <= sum + cz(i);j++){
        ltmp[id + 1][j] = node{0,0};
      }
      for (int j = 0;j <= sum;j++){
        for (int k = 0;k <= cz(i);k++){
          Mul(ltmp[id + 1][j + k],ltmp[id][j],f[i][k + mn[i]]);
        }
      }
      sum += cz(i);
    }
  }
  rtmp[ne[x].size() + 1][0] = node{1,0},sum = 0;
  for (int id = ne[x].size() - 1;id >= 0;id--){
    int i = ne[x][id];
    if (i ^ fa){
      for (int j = 0;j <= sum + cz(i);j++){
        rtmp[id + 1][j] = node{0,0};
      }
      for (int j = 0;j <= sum;j++){
        for (int k = 0;k <= cz(i);k++){
          Mul(rtmp[id + 1][j + k],rtmp[id + 2][j],f[i][k + mn[i]]);
        }
      }
      sum += cz(i);
    }
  }
  // tmp son heavy sum
  // g += sz[x]
  // x y 
  // >sz[y]
  // tmp o(sz) o(dep)
  
  int sls = 0,srs = sum;
  for (int j = 0;j <= sz[x] + 1;j++){
    f[x][j] = node{0,0};
  }
  for (int id = 0;id < ne[x].size();id++){
    int i = ne[x][id];
    srs -= cz(i);
    fill(tmp,tmp + sum + 1,cnode{0,0});
    for (int j = 0;j <= sls;j++){
      for (int k = 0;k <= srs;k++){
        cmul(tmp[j + k],ltmp[id][j],rtmp[id + 2][k]);
      }
    }
    for (int j = 0;j <= sls + srs;j++){
      tmp[j].f %= mod,tmp[j].g %= mod;
    }
    for (int j = smn - mn[i];j <= sls + srs + smn - mn[i];j++){
      for (int k = mn[i];k <= mx[i];k++){
        auto xt = tmp[j - smn + mn[i]] * f[i][k];
        int fn = 1ll * k * inv[j + k] % mod;
        xt.f = 1ll * xt.f * fn % mod,xt.g = 1ll * xt.g * fn % mod;
        xt.g = (xt.g + 1ll * (sz[x] - sz[i]) * xt.f) % mod;
        f[x][k + 1] = f[x][k + 1] + xt;
      }
    }
    sls += cz(i);
  }
  sz[x]++;
}
int ksm(int x,int y,int ans = 1){
  for (;y;(y & 1) && (ans = 1ll * ans * x % mod),x = 1ll * x * x % mod,y >>= 1){
  }
  return ans;
}
void solve(){
  cin >> n;
  for (int i = 1;i <= n;i++){
    e[i].clear();
    inv[i] = ksm(i,mod - 2);
  }
  for (int i = 1,u,v;i < n;i++){
    cin >> u >> v;
    e[u].push_back(v);
    e[v].push_back(u);
  }
  dfs(1,0);
  int ans = 0;
  for (int j = 1;j <= n;j++){
    ans += f[1][j].g;
    ans %= mod;
  }
  cout << ans << "\n";
}
signed main(){
  freopen("recollector.in","r",stdin);
  freopen("recollector.out","w",stdout);
  int c,t;
  for (cin >> c >> t;t--;){
    solve();
  }
  cerr << clock();
}