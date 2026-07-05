#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10;

int c, T;
int n, m;
vector<int>e[N];
int ct;

void input(){
  cin>>n;
  for(int i = 1; i < n; i ++){
    int u, v;
    cin>>u>>v;
    e[u].push_back(v);
    e[v].push_back(u);
  }
}

int workA(int s, int t, int ox, int oy, int r){
  vector<int>X, Y;
  if(ox == 0) X.push_back(s);
  else{
    X.push_back(s);
    if(s != t) X.push_back(t);
    if(s != ct && t != ct) X.push_back(ct);
  }
  if(oy == 0) Y.push_back(t);
  else{
    Y.push_back(s);
    if(s != t) Y.push_back(t);
    if(s != ct && t != ct) Y.push_back(ct);
  }

  int rk = 0, res = 0;
  for(int x : X){
    for(int y : Y){
      if(x == ct){
        if(y == ct) rk = 1;
        else rk = 2;
      }
      else{
        if(y == x) rk = 1;
        else if(y == ct) rk = 2;
        else rk = 3;
      }
      if(rk <= r) res ++;
    }
  }
  return res;
}

void solveA(){
  cin>>m;
  for(int i = 1; i <= n; i ++){
    if(e[i].size() == n - 1) ct = i;
  }
  for(int i = 1; i <= m; i ++){
    int s, t, ox, oy, r;
    cin>>s>>t>>ox>>oy>>r;
    cout<<workA(s, t, ox, oy, r)<<"\n";
  }
}

int main(){
  ios::sync_with_stdio(false);
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  cin>>c;
  input();
    if(c == 1) solveA();
    else solveA();

  return 0;
}