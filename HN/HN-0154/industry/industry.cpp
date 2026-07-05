#include<bits/stdc++.h>

using namespace std;

const int N = 2e3 + 10, M = 1e5 + 10;

struct node{
  multiset<node> s;
};

bool operator < (const node &a, const node &b){
  return a.s > b.s;
}

int c, n, m, vis[N], id;
vector<int> v[M];
multiset<node> s[N][N], t[N][N];

void dfs(int x, int fa, int id){
  multiset<node> ss;
  for(int i : v[x]){
    if(i == fa){
      continue;
    }
    dfs(i, x, id);
    s[id][x].insert({s[id][i]});
    for(auto j : s[id][i]){
      ss.insert({j});
    }
  }
  t[id][x] = s[id][x];
  s[id][x].insert({ss});
}

void solve(){
  cin >> m;
  for(int x, y, ox, oy, r; m--; ){
    cin >> x >> y >> ox >> oy >> r;
    set<int> p, q;
    p.insert(x);
    if(ox){
      p.insert(y);
      p.insert(id);
    }
    q.insert(y);
    if(oy){
      q.insert(x);
      q.insert(id);
    }
    int ans = 0;
    for(int i : p){
      for(int j : q){
        if(i == id){
          ans += (j != id && r >= 2 || j == id);
        }else{
          ans += (i == j || (j == id && r >= 2) || (r > 2));
        }
      }
    }
    cout << ans << '\n';
  }
}

signed main(){
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  cin >> c >> n;
  for(int i = 1, x, y; i < n; i++){
    cin >> x >> y;
    v[x].push_back(y);
    v[y].push_back(x);
  }
  int fl = 0;
  for(int i = 1; i <= n; i++){
    fl |= (v[i].size() != n - 1 && v[i].size() != 1);
    if(v[i].size() == n - 1) id = i;
  }
  if(!fl){
    solve();
    return 0;
  }
  cin >> m;
  for(int x, y, ox, oy, r; m--; ){
    cin >> x >> y >> ox >> oy >> r;
    if(!vis[x]) dfs(x, 0, x);
    vis[x] = 1;
    int ans = 1;
    for(int i = 1; i <= n; i++){
      ans += t[x][i] > t[x][y];
    }
    cout<< (ans <= r) << '\n';
  }
  return 0;
}


