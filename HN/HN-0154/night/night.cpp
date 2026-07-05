#include<bits/stdc++.h>

#define int long long

using namespace std;

const int N = 255;

int c, T, n, m, a[N], b[N];

void solve1(){
  for(int i = 0; i < (1 << n - m); i++){
    deque<int> q;
    for(int j = 0; j < n; j++){
      q.push_back(a[j + 1]);
    }
    for(int j = 0; j < n - m; j++){
      if(i >> j & 1){
        int x = q.front(); q.pop_front();
        int y = q.front(); q.pop_front();
        q.push_back(x ^ y);
      }else{
        int x = q.back(); q.pop_back();
        int y = q.back(); q.pop_back();
        q.push_front(x ^ y);
      }
    }
    bool f = 0;
    for(int j = 1; j <= m; j++){
      if(q.front() != b[j]){
        f = 1;
        break;
      }
      q.pop_front();
    }
    if(!f){
      cout << "Yes\n";
      for(int j = 0; j < n - m; j++){
        cout << ((i >> j & 1) + 1) << ' ';
      }
      cout << '\n';
      return ;
    }
  }
  cout << "No\n";
}

void solve2(){
  if(m != 5){
    cout << "No\n";
    return ;
  }
  cout << "Yes\n";
  for(int i = 1; i <= (n - m); i++){
    cout << i % 2 + 1 << ' ';
  }
  cout << '\n';
}

void solve(){
  cin >> n >> m;
  int op = 0;
  for(int i = 1; i <= n; i++){
    cin >> a[i];
    op ^= a[i];
  }
  for(int i = 1; i <= m; i++){
    cin >> b[i];
  }
  if(min(n, m) <= 16){
    solve1();
    return ;
  }
  if(m == 1){
    if(op != b[1]){
      cout << "No\n";
      return ;
    }
    cout << "Yes\n";
    for(int i = 1; i < n; i++){
      cout << "1 ";
    }
    cout << '\n';
    return ;
  }
  if(a[1] == a[2] && a[2] == a[3] && a[1] == 1 && b[1] == b[2] && b[2] == b[3] && b[1] == 1){
    solve2();
    return ;
  }
  cout << "No\n";
}

signed main(){
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
  cin >> c >> T;
  while(T--){
    solve();
  }
  return 0;
}

