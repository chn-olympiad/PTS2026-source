#include <bits/stdc++.h>
#define int long long
using namespace std;

const int M = 20;
int c, T, n, k, f[M];
string s;

void S(){
  cin >> n >> k >> s;
  if(c <= 3){
    for(int i = n; i <= 15; i++){
      for(int j = 0; j < (1 << i); j++){
        for(int k = 0; k < i; k++){
          f[k + 1] = j >> k & 1;
        }
        bool fflag = 0;
        for(int k = 1; k + n - 1 <= i; k++){
          bool flag = 1;
          for(int kk = k; kk <= k + n - 1; kk++){
            flag &= f[kk] == s[kk - k] - '0';
          }
          fflag |= flag;
        }
        if(!fflag) continue;
        int sum = 0;
        for(int k = 1; k <= i; k++){
          string t;
          for(int kk = k; kk <= i; kk++){
            t += f[kk] + '0', sum += t < s;
          }
        }
        if(sum == k){
          for(int k = 1; k <= i; k++) cout << f[k];
          cout << '\n'; return;
        }
      }
    }
    cout << "Impossible\n";
	}else if(4 <= c && c <= 6){
		int sum = n * (n + 1) / 2 - 1, cnt = n - 1;
		if(sum > k || n == 1) {cout << "Impossible\n"; return;}
		cout << s;
		if((k - sum) % cnt == 0){
			for(int i = 0; i < (k - sum) / cnt; i++) cout << '0';
			cout << '\n'; return;
		}
		int mn = 1e18, mni = -1;
		for(int i = 0; i <= (k - sum) / cnt; i++){
			int ans = n + i + 1, Sum = sum + i * cnt, Cnt = 1;
			while(Sum < k){
				++ans;
				if(Sum + Cnt <= k) Sum += Cnt;
				else Cnt = 0;
				if(Cnt < n - 1) ++Cnt;
			}
			if(ans < mn) mn = ans, mni = i;
		}
		while(mni--) {cout << '0'; sum += cnt;}
		cout << '1'; cnt = 1;
		while(sum < k){
			if(sum + cnt <= k){
				cout << '0'; sum += cnt;
			}else{
				cout << '1'; cnt = 0;
			}
			if(cnt < n - 1) ++cnt;
		}
		cout << '\n';
	}
}

signed main(){
  ios::sync_with_stdio(0), cin.tie(0);
  freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
  cin >> c >> T;
  while(T--) S();
  return 0;
}
