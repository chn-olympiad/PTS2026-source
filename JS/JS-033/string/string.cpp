#include<bits/stdc++.h>

using i64 = long long;

template<typename T> void chmin(T& a, T b){ a = std::min(a, b); }
template<typename T> void chmax(T& a, T b){ a = std::max(a, b); }
template<typename T> int sz(T a){ return (int)a.size(); }

void OF(std::string name){
	freopen((name + ".in").c_str(), "r", stdin);
	freopen((name + ".out").c_str(), "w", stdout);
}

int n, k;
std::string s;
void input(){
  std::cin >> n >> k >> s;
}

bool possible;
std::string ans;
namespace small {
  void solve(){
    possible = false;
    for(int len = n; len <= 15; len++){
      for(int mask = 0; mask < 1 << len; mask++){
        std::string t;
        for(int i = 0; i < len; i++) t.push_back(((mask >> i) & 1) + '0');
        int cnt = 0; bool valid = false;
        for(int i = 0; i < len; i++){
          for(int j = i + 1; j <= len; j++){
            cnt += t.substr(i, j - i) < s;
            valid |= t.substr(i, j - i) == s;
          }
        }
        if(cnt == k and valid){
          possible = true, ans = t;
          return;
        }
      }
    }
  }
}

namespace zero{
  void solve(){
    std::vector<int> ways(k + 1);
    for(int i = 1; i <= k; i++){
      for(int len = 1; len <= std::min(i, n - 1); len++) ways[i] += i - len + 1;
    }
    std::vector<int> dp(k + 1, INT_MAX), from(k + 1);
    for(int st = n; st <= k; st++) if(ways[st] <= k) {
      dp[ways[st]] = st; 
      from[ways[st]] = st;
    }
    for(int i = 0; i <= k; i++) if(dp[i] != INT_MAX) {
      for(int add = 1; add <= k; add++) if(i + ways[add] <= k){
        if(dp[i] + add + 1 < dp[i + ways[add]]){
          dp[i + ways[add]] = dp[i] + add + 1; from[i + ways[add]] = add;
        }
      }
    }
    if(n == 0){
      if(k == 0){
        possible = true; ans = "0";
      } else {
        possible = false;
        return;
      }
    }
    if(dp[k] == INT_MAX){
      possible = false;
      return;
    }
    possible = true;
    ans.clear();
    int x = k;
    while(x){
      ans += std::string(from[x], '0');
      x -= ways[from[x]];
      if(x) ans.push_back('1');
    }
  }
}

void output(){
  if(possible){
    std::cout << ans << "\n";
  } else {
    std::cout << "Impossible" << "\n";
  }
}

int main(){
  OF("string");

	std::ios::sync_with_stdio(0);
	std::cin.tie(0);

  int c, T;
  std::cin >> c >> T;
  for(int t = 0; t < T; t++){
    input();
    if(std::count(s.begin(), s.end(), '0') == n){
      zero::solve();
    } else if(n <= 15){
      small::solve();
    }
    output();
  }
	return 0;
}