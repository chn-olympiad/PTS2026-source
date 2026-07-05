#include<bits/stdc++.h>

using i64 = long long;

template<typename T> void chmin(T& a, T b){ a = std::min(a, b); }
template<typename T> void chmax(T& a, T b){ a = std::max(a, b); }
template<typename T> int sz(T a){ return (int)a.size(); }

void OF(std::string name){
	freopen((name + ".in").c_str(), "r", stdin);
	freopen((name + ".out").c_str(), "w", stdout);
}

int n, m;
std::vector<int> a, b;
void input(){
  std::cin >> n >> m;
  a.resize(n), b.resize(m);
  for(int i = 0; i < n; i++) std::cin >> a[i];
  for(int i = 0; i < m; i++) std::cin >> b[i];
}

bool possible;
std::vector<int> ans;

namespace Small{
  void solve(){
    possible = false;
    int len = n - m;
    ans.clear();
    for(int mask = 0; mask < 1 << len; mask++){
      std::deque<int> Q;
      for(int i = 0; i < n; i++) Q.push_back(a[i]);
      for(int i = 0; i < len; i++){
        if(((mask >> i) & 1) == 0){
          int x = Q.front(); Q.pop_front();
          int y = Q.front(); Q.pop_front();
          Q.push_back(x ^ y);
        } else {
          int x = Q.back(); Q.pop_back();
          int y = Q.back(); Q.pop_back();
          Q.push_front(x ^ y);
        }
      }
      bool same = true;
      for(int i = m - 1; i >= 0; i--){
        same &= b[i] == Q.back(); Q.pop_back();
      }
      if(same){
        possible = true;
        for(int i = 0; i < len; i++){
          ans.push_back((mask >> i) & 1);
        }
        return;
      }
    }
  }
}

namespace one
{
  void solve(){
    int x = 0; ans.clear();
    for(int y : a) x ^= y;
    if(x == b[0]){
      possible = true; ans = std::vector<int>(n - 1, 0);
    } else {
      possible = false;
    }
  } 
}

namespace two
{
  void solve(){
    possible = false; ans.clear();
    std::vector<int> pre(n + 1);
    for(int i = 0; i < n; i++) pre[i + 1] = pre[i] ^ a[i];
    if(a[n] != (b[0] ^ b[1])) return;
    for(int l = 0; l < n; l++){
      for(int r = l + 1; r <= n; r++){
        if(((n - r) - l + 333333) % 3 == 0){
          continue;
        } else if((n - r - l + 3333333) % 3 == 1){
          if((pre[l] ^ pre[r] ^ pre[n]) == b[1]){
          possible = true;
            int x = l, y = n - r;
            while(x + y > 1){
              if(x >= 2){
                ans.push_back(0);
                --x;
              } else {
                ans.push_back(1);
                --y;
              }
            }
            x = r - l, y = 0;
            while(x + y > 1){
              if(x >= 2){
                ans.push_back(0);
                --x;
              } else {
                ans.push_back(1);
                --y;
              }
            }
          return;
          }
        } else if((n - r - l + 33333333) % 3 == 2){
          if((pre[l] ^ pre[r] ^ pre[n]) == b[0]){
            possible = true;
            int x = l, y = n - r;
            while(x + y > 1){
              if(x >= 2){
                ans.push_back(0);
                --x;
              } else {
                ans.push_back(1);
                --y;
              }
            }
            x = 0, y = r - l;
            while(x + y > 1){
              if(x >= 2){
                ans.push_back(0);
                --x;
              } else {
                ans.push_back(1);
                --y;
              }
            }
            return;
          }
        }
      }
    }
  } 
}


void output(){
  if(possible){
    std::cout << "Yes\n";
    for(int x : ans) std::cout << x + 1 << " ";
    std::cout << "\n";
  } else {
    std::cout << "No\n";
  }
}

int main(){
  OF("night");

	std::ios::sync_with_stdio(0);
	std::cin.tie(0);

	int c, T;
  std::cin >> c >> T;
	for(int t = 0; t < T; t++){
		input();
    if(n <= 16){
      Small::solve();
    } else if(m == 1){
      one::solve();
    } else if(m == 2){
      two::solve();
    }
		output();
	}
	
	return 0;
}