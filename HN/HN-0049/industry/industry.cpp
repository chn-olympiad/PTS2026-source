#include <bits/stdc++.h>
using namespace std;
#define ALL(x) (x).begin(),(x).end()
#define rALL(x) (x).rbegin(),(x).rend()
#define srt(x) sort(ALL(x))
#define rsrt(x) sort(rALL(x))
#define rev(x) reverse(ALL(x))
#define szsz(x) (int)(x.size())
#define lb(v,x) (int)(lower_bound(ALL(v),x)-v.begin())
#define ub(v,x) (int)(upper_bound(ALL(v),x)-v.begin())
#define uni(v) v.resize(unique(ALL(v))-v.begin())
using LL = long long;
using DD = double; // long double
using ULL = unsigned long long;
using UI = unsigned int;
using PII = pair<int, int>;
using i128 = __int128_t;

namespace Sub1{
const int MAXN = 1e5 + 3;
int n, Q, deg[MAXN], rt;
void work(){
  cin >> n;
  for(int i = 1, U, V; i < n; i++) cin >> U >> V, deg[U]++, deg[V]++;
  for(int i = 1; i <= n; i++){
    if(deg[i] == n - 1) rt = i;
  }
  cin >> Q;
  while(Q--){
    int x, y, ox, oy, r;
    cin >> x >> y >> ox >> oy >> r;
    // cout << x << " " << y << " " << ox << " " << oy << "\n";
    if(ox == 0 && oy == 0){
      if(y == x){
        cout << 1 << "\n";
      }else if(x == rt){
        cout << (r >= 2) << "\n";
      }else{
        if(y == rt) cout << (r >= 2) << "\n";
        else cout << (r >= 3) << "\n";
      }
    }else if(ox == 0 && oy == 1){
      if(x == y){
        cout << 1 << "\n";
      }else if(x == rt){
        cout << 1 + (r >= 2) << "\n";
      }else{
        if(y == rt) cout << 1 + (r >= 2) << "\n";
        else cout << 1 + (r >= 2) + (r >= 3) << "\n";
      }
    }else if(ox == 1 && oy == 0){
      if(x == y){
        cout << 1 << "\n";
      }else if(x == rt){
        cout << (r >= 2) + 1 << "\n";
      }else{
        if(y == rt) cout << 1 + (r >= 2) << "\n";
        else cout << 1 + (r >= 2) + (r >= 3) << "\n";
      }
    }else{
      vector<int> vt;
      int ans = 0;
      if(x == y){
        ans++;
      }else if(x == rt || y == rt){
        if(y == rt) swap(x, y);
        ans += 2 + (r >= 2) + (r >= 2);
      }else{
        ans += 3 + 4 * (r >= 2) + 2 * (r >= 3);
      }
      // if(ans == 5) cout << rt << " " << _x << " " << y << "\n";
      cout << ans << "\n";
    }
  }
}
}

namespace Sub2{
const int MAXN = 1e5 + 3, MAXL = 20;
int n, Q;
vector<int> eg[MAXN];
int anc[MAXN][MAXL], dep[MAXN];

void dfs(int x, int dad){
  anc[x][0] = dad, dep[x] = dep[dad] + 1;
  for(int nxt : eg[x]) if(nxt != dad){
    dfs(nxt, x);
  }
}
int LCA(int x, int y){
  if(dep[x] > dep[y]) swap(x, y);
  for(int l = 0, k = dep[y] - dep[x]; l < MAXL; l++) if((k >> l) & 1){
    y = anc[y][l];
  }
  if(x == y) return x;
  for(int l = MAXL - 1; l >= 0; l--){
    if(anc[x][l] != anc[y][l]) x = anc[x][l], y = anc[y][l];
  }
  return anc[x][0];
}
void work(){
  cin >> n;
  for(int i = 1, U, V; i < n; i++) cin >> U >> V, eg[U].push_back(V), eg[V].push_back(U);
  dfs(1, 0);
  for(int l = 1; l < MAXL; l++){
    for(int i = 1; i <= n; i++) anc[i][l] = anc[anc[i][l-1]][l-1];
  }
  cin >> Q;
  while(Q--){
    int x, y, ox, oy, r;
    cin >> x >> y >> ox >> oy >> r;
    if(ox == 0 || oy == 0){
      cout << (ox == 0 && oy == 0 && x != y ? 0 : 1) << "\n";
      continue;
    }
    int lca = LCA(x, y);
    LL len = dep[x] + dep[y] - dep[lca] - dep[lca] + 1;
    cout << len << "\n";
  }
}
}

namespace Sub3{
const int MAXN = 1e5 + 3, MAXL = 20;
const i128 mod = 1e18 + 3, B = 1e9 + 21;
int n, Q, rt;
vector<int> eg[MAXN], son[MAXN];
int len[MAXN], rk[2003][2003];
i128 hs[MAXN];
vector<int> s[MAXN];

void dfs(int x, int dad){
  len[x] = 1;
  vector<i128> vt;
  son[x].clear();
  for(int nxt : eg[x]) if(nxt != dad){
    dfs(nxt, x), son[x].push_back(nxt);
    len[x] = max(len[x], len[nxt] + 1);
    vt.push_back(hs[nxt]);
  }
  s[len[x]].push_back(x);
  srt(vt);
  hs[x] = 1;
  for(i128 w : vt) hs[x] = (hs[x] * B % mod + w) % mod;
}
map<i128, int> mp;
bool cmp(int x, int y){ // x < y
  if(hs[x] == hs[y]) return 0;
  mp.clear();
  for(int nxt : son[x]) mp[hs[nxt]]++;
  vector<int> vty;
  for(int nxt : son[y]){
    if(mp[hs[nxt]] == 0) vty.push_back(rk[rt][nxt]);
    else mp[hs[nxt]]--;
  }
  mp.clear();
  for(int nxt : son[y]) mp[hs[nxt]]++;
  vector<int> vtx;
  for(int nxt : son[x]){
    if(mp[hs[nxt]] == 0) vtx.push_back(rk[rt][nxt]);
    else mp[hs[nxt]]--;
  }
  return vtx < vty;
}

void work(){
  cin >> n;
  for(int i = 1, U, V; i < n; i++) cin >> U >> V, eg[U].push_back(V), eg[V].push_back(U);
  for(rt = 1; rt <= n; rt++){
    for(int i = 1; i <= n; i++) s[i].clear();
    dfs(rt, 0);
    int nw = n;
    for(int i = 1; i <= len[rt]; i++){
      sort(ALL(s[i]), cmp);// 从小到大
      int la = 0;
      for(int j = 0; j < szsz(s[i]); j++){
        rk[rt][s[i][j]] = nw, nw--;
      }
      for(int j = szsz(s[i])-2; j >= 0; j--){
        if(hs[s[i][j]] == hs[s[i][j+1]]){
          rk[rt][s[i][j]] = rk[rt][s[i][j+1]];
        }
      }
    }
  }
  cin >> Q;
  while(Q--){
    int x, y, ox, oy, r;
    cin >> x >> y >> ox >> oy >> r;
    cout << (rk[x][y] <= r) << "\n";
  }
}
}

void work(){
  int cid;
  cin >> cid;
  if(cid == 1){ // 8.in
    Sub1::work();
    return;
  }else if(cid == 2){ // 9.in
    Sub2::work();
    return;
  }
  Sub3::work(); // 11.in
}

/*
g++ industry.cpp -o industry -std=c++14 -O2 -g -Wall -Wextra -fsanitize=address,undefined && time ./industry < industry8.in > test.out
*/
int main(){
  ios::sync_with_stdio(0), cin.tie(0);
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  work();
  return 0;
}