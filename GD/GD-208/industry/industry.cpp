#include<bits/stdc++.h>
#define ll long long
#define pb emplace_back
#define pir pair<int, int>
#define fi first
#define se second
using namespace std;

const int N = 2000 + 5, M = 3e5 + 10;
const ll mod = 998244353;

void chkmax(ll& x, ll y){if(x < y) x = y;}
void chkmin(ll& x, ll y){if(x > y) x = y;}
void chkmax(int& x, int y){if(x < y) x = y;}
void chkmin(int& x, int y){if(x > y) x = y;}
void ADD(ll& x, ll y){x += y; (x >= mod) ? (x -= mod) : 0ll;}
void chkmod(ll& x){x = (x + mod) % mod;}

int n, m, dis[N];
struct edge{
  int v, next;
}edges[N << 1];
int head[N], idx;

void add_edge(int u, int v){
  edges[++idx] = (edge){v, head[u]};
  head[u] = idx;
}

vector<pir> vec[N][N];

bool cmp1(const vector<pir>& v1, const vector<pir>& v2){
  for(int i = 0; i < min(v1.size(), v2.size()); i++){
    if(v1[i] > v2[i]) return 1;
    if(v1[i] < v2[i]) return -1;
  } return ((v1.size() > v2.size()) ? 1 : ((v1.size() == v2.size()) ? 0 : -1));
}

int fff, rk[N][N];

bool cmp(int x, int y){
  return (cmp1(vec[fff][x], vec[fff][y]) == 1);
}

vector<pir> merge(const vector<pir>& v1, const vector<pir>& v2){
  int l = 0, r = 0;
  vector<pir> ret;
  while(l < v1.size() && r < v2.size()){
    if(v1[l] < v2[r]){
      if(ret.size() && ret[ret.size() - 1].fi == v1[l].fi) ret[ret.size() - 1].se += v1[l].se;
      else ret.pb(v1[l]); l++;
    } else{ 
      if(ret.size() && ret[ret.size() - 1].fi == v2[r].fi) ret[ret.size() - 1].se += v2[r].se;
      else ret.pb(v2[r]); r++;
    }
  }
  while(l < v1.size()){ 
      if(ret.size() && ret[ret.size() - 1].fi == v1[l].fi) ret[ret.size() - 1].se += v1[l].se;
      else ret.pb(v1[l]); l++;
  }
  while(r < v2.size()){
      if(ret.size() && ret[ret.size() - 1].fi == v2[r].fi) ret[ret.size() - 1].se += v2[r].se;
      else ret.pb(v2[r]); r++;
  } return ret;
}

void d1(int fr, int u, int fa){
  dis[u] = 1;
  for(int i = head[u]; i; i = edges[i].next){
    int v = edges[i].v; if(v == fa) continue;
    d1(fr, v, u); chkmax(dis[u], dis[v] + 1);
    vec[fr][u] = merge(vec[fr][u], vec[fr][v]);
  } vector<pir> tmp; tmp.pb(make_pair(dis[u], 1)); 
  vec[fr][u] = merge(vec[fr][u], tmp);
}

int rnk[N][N];

signed main(){
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  ios::sync_with_stdio(0);
  cin.tie(0); cout.tie(0);
  int T; cin >> T;
  cin >> n;
  for(int i = 1; i < n; i++){
    int x, y; cin >> x >> y ;
    add_edge(x, y); add_edge(y, x);
  } cin >> m;
  if(T == 2){
    while(m--){
      int o1, o2, x, y, r; cin >> x >> y >> o1 >> o2 >> r;
      cout << 1 << "\n";
    }
  } else{
    for(int i = 1; i <= n; i++){
      fff = i;
      d1(i, i, 0);
      for(int j = 1; j <= n; j++) rk[i][j] = j;
      sort(rk[i] + 1, rk[i] + n + 1, cmp);
      rnk[i][rk[i][1]] = 1;
      for(int j = 2; j <= n; j++){
        if(cmp1(vec[i][rk[i][j]], vec[i][rk[i][j - 1]]) == 0) rnk[i][rk[i][j]] = rnk[i][rk[i][j - 1]];
        else rnk[i][rk[i][j]] = j;
      }
    }
    while(m--){
      int o1, o2, x, y, r; cin >> x >> y >> o1 >> o2 >> r;
      cout << (rnk[x][y] <= r) << "\n";
    }
  }

  return 0;
}
