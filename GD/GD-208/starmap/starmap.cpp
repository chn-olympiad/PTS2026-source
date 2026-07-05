#include "starmap.h"
#include<bits/stdc++.h>
#define ll long long
#define pb emplace_back
using namespace std;

const int N = 500 + 5, M = 3e5 + 10;
const ll mod = 998244353;

void chkmax(ll& x, ll y){if(x < y) x = y;}
void chkmin(ll& x, ll y){if(x > y) x = y;}
void chkmax(int& x, int y){if(x < y) x = y;}
void chkmin(int& x, int y){if(x > y) x = y;}
void ADD(ll& x, ll y){x += y; (x >= mod) ? (x -= mod) : 0ll;}
void chkmod(ll& x){x = (x + mod) % mod;}

int Wh;
int deg[N];
map<int, int> con[N]; 
queue<pair<int, int> > Q;

void del(int x, int y){
  if(con[x].find(y) == con[x].end()) return;
  con[x].erase(con[x].find(y));
  con[y].erase(con[y].find(x));
  deg[x]--; deg[y]--;
}

void add(int x, int y){
  if(con[x].find(y) != con[x].end()) return;
  Q.push(make_pair(x, y));
  con[x][y] = con[y][x] = 1;
  deg[x]++; deg[y]++;
}

void ch(int x, int y){
  if(con[x].find(y) != con[x].end()) del(x, y);
  else add(x, y); 
}

void init(int c, int t){
  Wh = c;
}
void report(int c);
void invert(std::vector<int> s);

void minvert(std::vector<int> s){
  for(auto u : s) for(auto v : s) if(u < v) ch(u, v);
  invert(s);
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v){
  for(int i = 1; i <= n; i++) for(int j = i + 1; j <= n; j++) add(i, j);
  for(int i = 0; i < m; i++) del(u[i], v[i]);
  int ans = 0; m = n * (n - 1) / 2 - m;
  int cnt = 0;
  for(int i = 1; i <= n; i++) cnt += (deg[i] & 1);
  if(k & 1) ans = cnt / 2;
  else{
    cnt %= k; if(cnt * 2 < k) cnt = k - cnt;
    if(cnt % 2) ans++;
    int ct = min(n - cnt, (cnt + k) / 2); 
    ans += min(cnt, cnt - 2 * ct + k) / 2;
  } report(n * (n - 1) / 2 - ans);
  while(!Q.empty()){
    int u = Q.front().first, v = Q.front().second; Q.pop();
    if(deg[u] == 1 && deg[v] == 1) continue;
    if(con[u].find(v) == con[u].end()) continue;
    if(deg[u] < deg[v]) swap(u, v);
    auto it = con[u].begin(); if((*it).first == v) it++;
    int k = (*it).first;
    vector<int> vec; vec.pb(k); vec.pb(u); vec.pb(v);
    minvert(vec);
  }
}
