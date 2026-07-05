#include<bits/stdc++.h>
#define ll long long
#define pb push_back
#define fi first
#define se second
#define pii pair<int, int>
using namespace std;

const int maxn = 205;
int n, k, C;
string s, t;

namespace solve1{
	bool check(){
		return 1 <= C && C <= 3;
	}
	int get(int l, int r){
		for(int i = 1; i <= r - l + 1; i++){
			if(i > n) return 0;
			if(s[i] != t[i + l - 1]){
				return s[i] > t[i + l - 1];
			}
		}
		if(r - l + 1 == n) return -1;
		return 1;
	}
	void solve(){
		for(int len = 1; len <= 15; len++){
			for(int i = 0; i < 1 << len; i++){
				for(int k = 0; k < len; k++) t[k] = (i >> k & 1) + '0';
				bool f = 0; int s = 0;
				for(int l = 0; l < len; l++){
					for(int r = l; r < len; r++){
						int x = get(l, r);
						if(x == -1){
							f = 1;
						}else{
							s += x;
						}
					}
				}
				if(s == k && f){
					for(int k = 0; k < len; k++) cout << (i >> k & 1); cout << '\n';
					return ; 
				}
			}
		}
		cout << "Impossible\n"; 
	}
}

namespace solve2{
	bool check(){
		return 4 <= C && C <= 6;
	}
	const int maxn = 2005;
	int dp[maxn][2], f[maxn];
	pii pre[maxn][2]; 
	void solve(){
		for(int i = 1; i <= k; i++){
			f[i] = f[i - 1] + max(min(i - 1, n - 2), 0) + 1;
		}
		dp[0][1] = 1e9;
		for(int i = 1; i <= k; i++){
			dp[i][0] = dp[i][1] = 1e9;
			for(int j = 1; j <= k; j++){
				if(i >= f[j]){
					for(int p : {0, 1}){
						if(dp[i][p | (j >= n)] > dp[i - f[j]][p] + j + 1){
							dp[i][p | (j >= n)] = min(dp[i][p | (j >= n)], dp[i - f[j]][p] + j + 1);
							pre[i][p | (j >= n)] = {j, p};
						}
					}
				}
			}
		}
		if(dp[k][1] == 1e9){
			cout << "Impossible\n"; 
		}else{
			vector<int> ans;
			int x = k, p = 1;
			while(x){
				ans.pb(1);
				for(int o = 1; o <= pre[x][p].fi; o++) ans.pb(0);
				pii y = pre[x][p];
				x -= f[y.fi]; p = y.se;
			}
			reverse(ans.begin(), ans.end()); ans.pop_back();
			for(int i : ans) cout << i; cout << '\n';
		}
	}
}

namespace solve3{
	const int maxn = 2005;
	const int maxm = 105;
	int dp[maxm][maxn][2], f[maxn], pp[maxm][maxn][2];
	pii pre[maxm][maxn][2];
	bool check(){	
		return 7 <= C && C <= 9;
	}
	void solve(){
		for(int i = 1; i <= k; i++){
			f[i] = f[i - 1] + max(min(i - 1, n - 2), 0) + 1;
		}
		memset(dp, 0, sizeof(dp));
		dp[0][0][0] = 0;
		int lim = 100;
		for(int i = 1; i <= lim; i++){
			if(f[i] <= k) dp[i][f[i]][i >= n] = 1, pre[i][f[i]][i >= n] = {-1, 0};
			for(int j = 0; j <= k; j++){
				for(int x = 0; x < i; x++){
					int s = f[x] + (i - x) * (1 + max(0, min(x, n - 1)));
					for(int p : {0, 1}) if(j >= s && !dp[i][j][p | (x >= n)] && dp[i - x - 1][j - s][p]){
						dp[i][j][p | (x >= n)] = 1;
						pre[i][j][p | (x >= n)] = {x, p};
						pp[i][j][p | (x >= n)] = j - s;
					}
				}
			}
			if(dp[i][k][1]){
				vector<int> ans;
				int x = i, y = k, p = 1;
				while(x){
					pii z = pre[x][y][p];
					if(z.fi == -1){
						for(int i =1 ; i <=x; i++) ans.pb(1); 
						y -= f[x];
						x = 0;
					}else{
						ans.pb(0);
						for(int i= 1; i <= z.fi; i++) ans.pb(1);
						y = pp[x][y][p]; x = x - z.fi - 1; p = z.se;
					}
				}
				for(int i : ans) cout << i; cout << '\n'; return ; 
			}
		}
		cout << "Impossible\n";
	}
}

void solve(){
	cin >> n >> k >> s; s = " " + s;
	if(solve1::check()){
		solve1::solve();
		return ;
	}
	if(solve2::check()){
		solve2::solve();
		return ;
	}
	if(solve3::check()){
		solve3::solve();
		return ;
	}
}

signed main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	
	int t; cin >> C >> t; while(t--) solve();
	
	return 0;
}
