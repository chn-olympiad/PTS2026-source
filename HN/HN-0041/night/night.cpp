#include <bits/stdc++.h>

using namespace std;

const int MAXN = 500;

int n, m, T, c, a[MAXN], b[MAXN], h, t, ch[MAXN];
bool f;
vector<int> ans;

bool Check(){
  if(t - h + 1 != m) return 0;
  for(int i = 1, j = h; i <= m && j <= t; i++, j++){
    if(b[i] != ch[j]) return 0;
  }
  return 1;
}

void dfs(int x){
  if(!f) return ;
  if(x == n - m + 1){
    if(Check()){
      f = 0;
      cout << "Yes\n";
      for(int x: ans) cout << x << ' ';
      cout << '\n';
    }
    return ;
  }
  int xx = ch[h], yy = ch[h + 1];
  ch[++t] = (ch[h] ^ ch[h + 1]);
  h += 2;
  ans.push_back(1);
  dfs(x + 1);
  ans.pop_back();
  t--, h -= 2, ch[h] = xx, ch[h + 1] = yy;

  xx = ch[t - 1], yy = ch[t];
  ch[--h] = (ch[t] ^ ch[t - 1]);
  t -= 2;
  ans.push_back(2);
  dfs(x + 1);
  ans.pop_back();
  h++, t += 2, ch[t] = yy, ch[t - 1] = xx;
}

void Solve(){
  ans.clear();
  cin >> n >> m;
  for(int i = 1; i <= n; i++){
    cin >> a[i];
    ch[i] = a[i];
  }
  h = 1, t = n;
  for(int i = 1; i <= m; i++){
    cin >> b[i];
  }
  f = 1;
  dfs(1);
  if(f == 1) cout << "No\n";
}

int main(){
  ios::sync_with_stdio(0), cin.tie(0);
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  cin >> c >> T;
  while(T--){
    Solve();
  }
  return 0;
}