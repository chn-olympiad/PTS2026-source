#include<bits/stdc++.h>
using namespace std;

const int MAXN = 2005;
int n, K, id, a[MAXN], b[MAXN];

namespace sol1{
	bool check(int x){
		for(int i = 1; i <= x - n + 1; ++i){
			bool flag = true;
			for(int j = i; j <= i + n - 1; ++j){
				if(b[j] != a[j - i + 1]){
					flag = false; break;
				}
			}
			if(flag) return true;
		}
		return false;
	}
	int calc(int len){
		int res = 0;
		for(int i = 1; i <= len; ++i){
			bool flag = false;
			for(int j = i; j <= len; ++j){
				if(!flag && b[j] > a[j - i + 1]) break;
				if(b[j] < a[j - i + 1]) flag = true;
				if(j == i + n - 1){
					if(flag) res += len - j + 1;
					break;
				}
				res++;
			}
		}
		return res;
	}
	void solve(){
		for(int len = n; len <= 15; ++len){
			for(int i = 0; i < (1 << len); ++i){
				for(int j = 1; j <= len; ++j) b[j] = (i >> (j - 1) & 1);
				if(!check(len)) continue;
				if(calc(len) == K){
					for(int j = 1; j <= len; ++j) cout << (i >> (j - 1) & 1);
					cout << '\n'; return;
				}
			}
		}
		cout << "Impossible\n";
	}
}
namespace sol2{
	int val[MAXN * 2], dp[MAXN][2];
	pair<int, int> pre[MAXN][2];
	void solve(){
		for(int i = 1; i <= K * 2; ++i){
			val[i] = 0;
			for(int j = 1; j < n; ++j){
				val[i] += max(0, i - j + 1);
			}
		}
		for(int i = 0; i <= K; ++i) dp[i][0] = dp[i][1] = 1e9;
		dp[0][0] = 0;
		for(int i = 1; i <= K * 2; ++i){
			for(int j = val[i]; j <= K; ++j) for(int o : {0, 1}){
				if(dp[j][o | (i >= n)] > dp[j - val[i]][o] + (i + 1)){
					dp[j][o | (i >= n)] = dp[j - val[i]][o] + (i + 1);
					pre[j][o | (i >= n)] = {i, o};
				}
			}
		}
		if(dp[K][1] == 1e9) cout << "Impossible\n";
		else{
			int o = 1;
			while(K){
				for(int i = 1; i <= pre[K][o].first; ++i) cout << 0;
				pair<int, int> x = pre[K][o];
				K -= val[x.first], o = x.second;
				if(K) cout << 1;
			}
			cout << '\n';
		}
	}
}
namespace sol3{
	bool f[MAXN * 2][MAXN][2];
	array<int, 6> pre[MAXN * 2][MAXN][2];
	void solve(){
		for(int i = 0; i <= K * 2; ++i) for(int j = 0; j <= K; ++j) f[i][j][0] = f[i][j][1] = false;
		f[0][0][0] = 1;
		for(int i = 0; i <= K * 2; ++i){
			if(f[i][K][1]){
				int X = i, o = 1;
				vector<int> vec;
				while(K){
					array<int, 6> x = pre[X][K][o];
					if(x[3] == 0){
						vec.push_back(0);
					}else{
						int y = x[4];
						for(int i = 1; i <= y - (n - 1); ++i) vec.push_back(0);
						for(int i = 1; i <= n - 1; ++i) vec.push_back(1);
						y = x[5];
						for(int i = 1; i <= y; ++i) vec.push_back(1);
					}
					X = x[0], K = x[1], o = x[2];
				}
				reverse(vec.begin(), vec.end());
				for(int i : vec) cout << i;
				cout << '\n';
				return;
			}
			for(int j = 0; j <= K; ++j) for(int o : {0, 1}) if(f[i][j][o]){
				if(j + (i + 1) <= K){
					f[i + 1][j + (i + 1)][o] = true;
					pre[i + 1][j + (i + 1)][o] = {i, j, o, 0};
				}
				for(int k = n, now = 1ll * (k + 1 + k + n) * n / 2; j + now <= K; ++k, now = 1ll * (k + 1 + k + n) * n / 2){
					for(int p = 1; j + now + 1ll * (n - 1) * p <= K && i + k + p <= K * 2; ++p){
						f[i + k + p][j + now + 1ll * (n - 1) * p][1] = true;
						pre[i + k + p][j + now + 1ll * (n - 1) * p][1] = {i, j, o, 1, k, p};
					}
				}
			}
		}
		cout << "Impossible\n";
	}
}

void solve(){
	cin >> n >> K;
	for(int i = 1; i <= n; ++i){ char c; cin >> c; a[i] = c - '0'; }
//	if(!id) sol3::solve(); else
	if(1 <= id && id <= 3) sol1::solve();
	else if(4 <= id && id <= 6) sol2::solve();
	else if(7 <= id && id <= 9) sol3::solve();
}

signed main(){
	freopen("string.in", "r", stdin), freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	int id, T; cin >> id >> T; while(T--) solve();
	
	return 0;
}
/*
0 1
3 9
101
*/
