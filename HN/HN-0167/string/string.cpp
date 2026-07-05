#include<bits/stdc++.h>

using namespace std;

int n, k, type; 
string s, t;

namespace sub1{

string t;

bool Check(){
  int m = t.size();
  if(m < n) return 0;
  bool flag = 0;
  for(int i = 0; i + n - 1 < m; i++){
  	flag |= t.substr(i, n) == s;
  }
  if(!flag) return 0;
  int cnt = 0;
  for(int i = 0; i < m; i++){
  	int j = 0;
  	for(j = 0; j < n && i + j < m && s[j] == t[i + j]; j++);
    cnt += min(j, n - 1);
    if(j < n && i + j < m && s[j] > t[i + j]) cnt += m - (i + j);
  }
  return cnt == k;
}

void Solve(){
  for(int len = 1; len <= 15; len++){
  	for(int i = 0; i < 1 << len; i++){
  	  t.clear();
  	  for(int j = 0; j < len; j++) t += (i >> j & 1) ? '1' : '0';
  	  if(Check()){
  	  	cout << t << '\n';
  	  	return;
  	  }
  	}
  }
  cout << "Impossible\n";
}

}

namespace sub2{

int Calc(int m){
  int res = 0;
  for(int i = 0; i < m; i++) res += min(n - 1, m - i);
  return res;
}

int f[2005], pre[2005], val[2005];
string ans;

void Print(int x){
  if(x > val[pre[x]]) Print(x - val[pre[x]]), ans += "1";
  for(int i = 1; i <= pre[x]; i++) ans += "0";
}

void Solve(){
  for(int i = 1; i <= k; i++) f[i] = 1e9;
  ans.clear();
  for(int i = 1; i <= 2000; i++) val[i] = Calc(i);
  for(int i = n; i <= 2000; i++){
  	if(val[i] <= k) f[val[i]] = i, pre[val[i]] = i;
  }
  for(int i = 1; i <= k; i++){
  	for(int j = 1; j <= 2000; j++){
  	  int ni = i + val[j];
  	  if(ni <= k && f[i] + 1 + j < f[ni]) f[ni] = f[i] + 1 + j, pre[ni] = j;
  	}
  }
  if(f[k] == 1e9) return cout << "Impossible\n", void();
  Print(k);
  cout << ans << '\n';
}

}

void Solve(){
  cin >> n >> k >> s;
  if(type <= 3){
  	sub1::Solve();
  }else if(type <= 6){
  	sub2::Solve();
  }else{
  	cout << "Impossible\n";
  }
}

int main(){
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  //freopen("recall.in", "r", stdin);
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  int T; for(cin >> type >> T; T; Solve(), T--);
  return 0;
}
/*
Can I believe CCF's data?
I often recall the past.
*/