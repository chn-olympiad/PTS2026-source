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
using ULL = unsigned long long;
using UI = unsigned int;
using PII = pair<int, int>;
using DD = double; // long double
using i128 = __int128_t;

template<int mod>
inline UI down(UI x){ return x >= mod ? x - mod : x; }
template<int mod>
struct Modint{
  UI x;
  Modint() = default;
  Modint(UI yyy) : x(yyy) {}
  friend istream& operator>>(istream& in, Modint& a){ return in >> a.x; }
  friend ostream& operator<<(ostream& out, Modint a){ return out << a.x; }
  friend Modint operator+(Modint a, Modint b){ return down<mod>(a.x + b.x); }
  friend Modint operator-(Modint a, Modint b){ return down<mod>(a.x + mod - b.x); }
  friend Modint operator*(Modint a, Modint b){ return 1ull * a.x * b.x % mod; }
  friend Modint operator/(Modint a, Modint b){ return a * ~b; }
  friend Modint operator^(Modint a, LL b){
    Modint ans = 1; for(; b; b >>= 1, a *= a) if(b & 1) ans *= a; return ans;
  }
  friend Modint operator~(Modint a){ return a ^ (mod - 2); }
  friend Modint operator-(Modint a){ return down<mod>(mod - a.x); }
  friend Modint& operator+=(Modint& a, Modint b){ return a = a + b; }
  friend Modint& operator-=(Modint& a, Modint b){ return a = a - b; }
  friend Modint& operator*=(Modint& a, Modint b){ return a = a * b; }
  friend Modint& operator/=(Modint& a, Modint b){ return a = a / b; }
  friend Modint& operator^=(Modint& a, LL b){ return a = a ^ b; }
  friend Modint& operator++(Modint& a){ return a = a + 1; }
  friend Modint& operator--(Modint& a){ return a = a - 1; }
  friend Modint operator++(Modint& a, int){ Modint x = a; a++; return x; }
  friend Modint operator--(Modint& a, int){ Modint x = a; a--; return x; }
  friend bool operator==(Modint a, Modint b){ return a.x == b.x; }
  friend bool operator!=(Modint a, Modint b){ return a.x != b.x; }
};
#define vtype Modint<998244353>

const LL mod = 998244353;

vtype iv[5003];
int n, sz[5003], len[5003];
vector<int> eg[5003], son[5003];
vtype g[5003], tmp[5003];
vtype p[5003][5003];

vtype ANS = 0;

void dfs1(int x, int dad){
  len[x] = 1, sz[x] = 1;
  for(int nxt : eg[x]) if(nxt != dad){
    dfs1(nxt, x), son[x].push_back(nxt);
    len[x] = max(len[x], len[nxt] + 1), sz[x] += sz[nxt];
  }
  for(int nxt : son[x]){
    g[0] = 1;
    int lim = 0;
    for(int nx : son[x]) if(nx != nxt){
      for(int i = 0; i <= lim; i++) tmp[i] = g[i];
      for(int i = 0; i <= lim + len[nx]; i++) g[i] = 0;
      for(int i = 0; i <= lim; i++){
        for(int j = 1; j <= len[nx]; j++){
          g[i + j] += tmp[i] * p[nx][j];
        }
      }
      lim += len[nx];
    }
    for(int i = 1; i <= len[nxt]; i++){
      for(int j = 0; j <= lim; j++){
        p[x][i + 1] += iv[i+j] * i * p[nxt][i] * g[j];
        ANS += iv[i+j] * i * p[nxt][i] * g[j] * (sz[x]-1-sz[nxt]);
      }
    }
  }
  if(son[x].empty()) p[x][1] = 1;
}

void work(){
  memset(p, 0, sizeof p);
  cin >> n;
  // n = 5000;
  for(int i = 1; i <= n; i++) eg[i].clear(), son[i].clear();
  for(int i = 1, U, V; i < n; i++){
    cin >> U >> V;
    // U = i, V = i + 1;
    eg[U].push_back(V), eg[V].push_back(U);
  }
  ANS = 0;
  dfs1(1, 0);
  cout << ANS << "\n";
}
/*
g++ run.cpp -o run -std=c++14 -O2 -g -Wall -Wextra -fsanitize=address,undefined && time ./run < recollector1.in

> cid 样例 cid=0, 1<=t<=5, 1<=n<=5000, 1.5s & 1GB

f(x,i) 表 x 子树内重链长 i

考虑合并。暴力枚举每个 son 的 i。

树上背包。枚举重儿子。退背包！

---

caole,zenmeshikaoqiwangxianxinxing

buzhidaoweishapaodefeikuai, xianguole, wuwuwuwuwuwuwuwuwu

10:20 finish
*/
int main(){
  ios::sync_with_stdio(0), cin.tie(0);
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  iv[0] = 1;
  for(int i = 1; i <= 5000; i++) iv[i] = ~vtype(i);
  int T = 1, cid;
  cin >> cid >> T;
  // T = 1;
  while(T--) work();
  return 0;
}