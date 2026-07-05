#include<bits/stdc++.h>

using namespace std;

const int N = 252;

bool flag;
deque<int> q;
vector<int> ans, t;
int c, T, n, m, head, tail, a[N], b[N], tmp[N];

void dfs(int x){
  if(flag) return ;
  if(x == n - m + 1){
    bool fg = 1;
    for(int i = 1; i <= m; i++){
      tmp[i] = q.front();
      q.pop_front();
      if(b[i] != tmp[i]){
        fg = 0;
      }
    }
    for(int i = 1; i <= m; i++){
      q.push_back(tmp[i]);
    }
    if(fg) flag = 1;
    return ;
  }
  int t1 = q.front();
  q.pop_front();
  int t2 = q.front();
  q.pop_front();
  q.push_back(t1 ^ t2);
  ans.push_back(1);
  dfs(x + 1);
  if(flag) return ;
  ans.pop_back();
  q.pop_back();
  q.push_front(t2);
  q.push_front(t1);
  t1 = q.back();
  q.pop_back();
  t2 = q.back();
  q.pop_back();
  q.push_front(t1 ^ t2);
  ans.push_back(2);
  dfs(x + 1);
  if(flag) return ;
  ans.pop_back();
  q.pop_front();
  q.push_back(t2);
  q.push_back(t1);
}

void Solve(){
  cin >> n >> m;
  for(int i = 1; i <= n; i++){
    cin >> a[i];
  }
  for(int i = 1; i <= m; i++){
    cin >> b[i];
  }
  if(m == 1){
    int now = 0;
    for(int i = 1; i <= n; i++){
      now ^= a[i];
    }
    if(now != b[1]){
      cout << "No\n";
      return ;
    }
    cout << "Yes\n";
    for(int i = 1; i <= n - m; i++){
    cout << 1 << ' ';
    }
    cout << '\n';
    return ;
  }
  flag = 0;
  ans.clear();
  while(!q.empty()) q.pop_back();
  for(int i = 1; i <= n; i++){
    q.push_back(a[i]);
  }
  dfs(1);
  if(flag){
    cout << "Yes\n";
    for(int v : ans) cout << v << ' ';
  }
  else{
    cout << "No\n";
  }
  cout << '\n';
}

int main(){
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  for(cin >> c >> T; T--; Solve()){
  }
  return 0;
}
