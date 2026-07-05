#include <bits/stdc++.h>
#define int long long
#define N 500231
#define M 2231
using namespace std;
const int INF = 4e18;
const int mod = 998244353;

int C, T = 1;

int n, k;
string s;

int v[M], w[M];
int dp[M];
array <int, 2> pre[M];

void solve(){
	cin >> n >> k;
	cin >> s;
	
	if(1 <= C && C <= 3){
		for(int len = 1; len <= 15; len++){
			for(int S = 0; S < (1 << len); S++){
				string t = "";
				for(int i = 0; i < len; i++)
					t += ((S >> i & 1) ? '1' : '0');
				bool flg = 0;
				for(int i = 0; i < len; i++)
					flg |= (t.substr(i, s.size()) == s);
				if(flg == 0) continue;
					
				int cnt = 0;
				for(int l = 0; l < len; l++)
					for(int r = l; r < len; r++)
						cnt += (t.substr(l, r - l + 1) < s);
				if(cnt == k){
					cout << t << '\n';
					return ;
				}			
			}
		}
		cout << "Impossible\n";
	}
	if(4 <= C && C <= 6){
		for(int i = 1; i <= 2000; i++){
			v[i] = i + 1, w[i] = (i >= n
				? n * (n - 1) / 2 + (i - n) * (n - 1)
				: i * (i - 1) / 2);
		}
		
		// for(int i = 1; i <= 10; i++) cout << w[i] << '\n';
		
		if(w[n] > k) return cout << "Impossible\n", void(0);
		if(w[n] == k) return cout << s << '\n', void(0);
		
		string t = "";
		
		memset(dp, 63, sizeof dp);
		dp[0] = 0;
		for(int i = 1; i <= 2000; i++)
			for(int j = w[i]; j <= 2000; j++){
				int val = dp[j - w[i]] + v[i];
				if(dp[j] > val)
					dp[j] = val, pre[j] = {j - w[i], v[i]};
			}
		
		int now = k;
		while(now != 0){
			array <int, 2> pr = pre[now];
			int dis = pr[1];
			for(int i = 1; i < dis; i++)
				t += '0';
			t += '1';
			now = pr[0]; 
		}
		t.pop_back();
		
		cout << t;
	}
}

signed main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin >> C >> T;
	while(T--)
		solve();
	return 0;
}
