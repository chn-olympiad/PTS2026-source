#include<bits/stdc++.h>

using i64 = long long;

template<typename T> void chmin(T& a, T b){ a = std::min(a, b); }
template<typename T> void chmax(T& a, T b){ a = std::max(a, b); }
template<typename T> int sz(T a){ return (int)a.size(); }

#include<bits/stdc++.h>

template<const int mod>
struct modint{
  int x;
  int normal(int _x){
    return _x + (_x < 0) * mod + (_x >= mod) * -mod;
  }
  modint(i64 _x = 0, bool good = false){
    if(good){
      x = (int)_x;
    } else {
      x = normal((int)(_x % mod));
    }
  }
  modint operator - (){ return modint(normal(-x), true); }
  modint power(modint base, i64 p){
    modint res = 1;
    while(p){
      if(p & 1) res *= base;
      base *= base, p >>= 1;
    }
    return res;
  }
  modint inv (){ return power(*this, mod - 2); }
  modint& operator += (modint v){
    x = normal(x + v.x);
    return *this;
  }
  modint& operator -= (modint v){
    return *this += -v;
  }
  modint& operator *= (modint v){
    x = (int)(i64(x) * v.x % mod);
    return *this;
  }
  modint& operator /= (modint v){
    return *this *= v.inv();
  }
  friend modint operator + (modint u, modint v){
    return u += v;
  }
  friend modint operator - (modint u, modint v){
    return u -= v;
  }
  friend modint operator * (modint u, modint v){
    return u *= v;
  }
  friend modint operator / (modint u, modint v){
    return u /= v;
  }
  friend std::ostream& operator << (std::ostream& os, modint u){
    return os << u.x;
  }
};

using Z = modint<998244353>;

void OF(std::string name){
	freopen((name + ".in").c_str(), "r", stdin);
	freopen((name + ".out").c_str(), "w", stdout);
}

int n;
std::vector<std::vector<int> > adj;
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
}

std::vector<Z> inv;
void init(){
  inv.resize((int)1e4);
  for(int i = 1; i < 1e4; i++) inv[i] = Z(i).inv();
}

Z ans;

std::vector<int> height, size;
std::vector<std::vector<Z> > bags;
void dfs(int u, int f = -1){
  height[u] = 1, size[u] = 1;
  for(int v : adj[u]) if(v != f){
    dfs(v, u);
    chmax(height[u], height[v] + 1);
    size[u] += size[v];
  }
  bags[u].assign(height[u] + 1, 0);

  if(sz(adj[u]) - (f != -1) == 0){
    bags[u][1] = 1;
  }

  int X = 0;
  std::vector<std::vector<Z> > pre{{1}}, suf{{1}};
  for(int i = 0; i < sz(adj[u]); i++) if(adj[u][i] != f) {
    int v = adj[u][i];
    pre.push_back(std::vector<Z>(X + height[v] + 1));
    auto& cur = pre.back(), lst = pre[sz(pre) - 2];

    for(int x = 0; x <= sz(lst) - 1; x++){
      for(int y = 0; y <= height[v]; y++){
        cur[x + y] += lst[x] * bags[v][y];
      }
    }
    X += height[v];
  }

  X = 0;
  for(int i = sz(adj[u]) - 1; i >= 0; i--) if(adj[u][i] != f) {
    int v = adj[u][i];
    suf.push_back(std::vector<Z>(X + height[v] + 1));
    auto& cur = suf.back(), lst = suf[sz(suf) - 2];

    for(int x = 0; x <= sz(lst) - 1; x++){
      for(int y = 0; y <= height[v]; y++){
        cur[x + y] += lst[x] * bags[v][y];
      }
    }
    X += height[v];
  }

  bool fft = f != -1;
  bool fst = false;
  for(int i = 0; i < sz(adj[u]); i++){
    int v = adj[u][i];
    if(v == f){
      fst = true;
      continue;
    }
    auto& p = pre[i - fst], s = suf[sz(adj[u]) - 1 - i - (fft - fst)];
    std::vector<Z> cur(sz(p) + sz(s) - 1);
    for(int x = 0; x < sz(p); x++){
      for(int y = 0; y < sz(s); y++){
        cur[x + y] += p[x] * s[y];
      }
    }

    for(int x = 0; x <= height[v]; x++){
      for(int y = 0; y < sz(cur); y++){
        bags[u][x + 1] += bags[v][x] * cur[y] * x * inv[x + y];
        ans += bags[v][x] * cur[y] * y * inv[x + y] * size[v];
      }
    }
  }
}

void solve(){
  ans = 0;
  height.resize(n), size.resize(n);
  bags.resize(n);
  dfs(0);
}

void output(){
  std::cout << ans << "\n";
}

int main(){
  OF("recollector");

	std::ios::sync_with_stdio(0);
	std::cin.tie(0);

  init();
  int c, T;
  std::cin >> c >> T;
  for(int t = 0; t < T; t++){
    input();
    solve();
    output();
  }
	return 0;
}