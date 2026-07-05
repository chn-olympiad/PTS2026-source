#include<bits/stdc++.h>
using namespace std;
#define int long long
#define double long double
#define uint unsigned long long
#define Air
inline int read(){
	int x; cin >> x; return x;
}
int n, m;
const int N = 210;
string s;
namespace Sub1{
	int sum[N];
	void solve(){
		for(int i = 1; i <= n; i++){	
			sum[i] = sum[i - 1] * 2 + s[i] - '0';
		}
		for(int len = 1; len <= 15; len++){
			for(int i = 0; i < (1ll << len); i++){
				int cnt = 0;
				bool flag = 0;
				for(int j = 0; j < len; j++){
					int now = 1;
					bool miao = 0;
					for(int k = j; k < len; k++){
						int op = ((i >> (len - k - 1)) & 1);
						int rlen = k - j + 1;
						if(rlen <= n){
							int op2 = s[now] - '0';
							if(op > op2 && !miao) break;
							if(op < op2 || miao){
								miao = 1;
								cnt++;
							}
							else {
								if(rlen != n)
								cnt++;
							}
							if(rlen == n && !miao){
								flag = 1;
								break;
							}
						}
						else{
							cnt++;
						}
						now ++;
					}
				}
				if(cnt == m && flag){
					for(int k = 0; k < len; k++){
						cout << ((i >> (len - k )) & 1);
					}
					cout << '\n';
					return ;
				}
			}
		}
		cout << "Impossible\n";
	}
}
namespace Sub2{
	int dp[3010];
	int fr[3010];
	int to[3010];
	void solve(){
		if(n == 1){
			cout << "Impossible\n";
			return ;
		}
		int val = (n + 1) * (n) / 2 - 1;
		if(m < val){
			cout << "Impossible\n";
			return ;
		}
		for(int i = 1; i <= m; i++){
			dp[i] = 1e18;
			for(int j = 1; j < n; j++){
				int tl = j * (j + 1) / 2;
				if(i < tl){
					break;
				}
				int nv = dp[i - tl] + j + 1;
				if(nv < dp[i]){
					dp[i] = nv;
					fr[i] = j;
					to[i] = i - tl;
				}
			}
		}
		m -= val;
		int mm = m;
		int ans = 1e18;
		int ovl = m / (n - 1);
		for(int i = 0; i <= ovl; i++){
			ans = min(ans, i + dp[mm]);
			mm -= n - 1;
		}
		for(int i = 0; i <= ovl; i++){
			if(i + dp[m] == ans){
				for(int j = 1; j <= n + i; j++){
					cout << 0;
				}
				int now = m;
				while(now){
					cout << 1;
					for(int k = 1; k <= fr[now]; k++){
						cout << 0;
					}
					now = to[now];
				}
				cout << '\n';
				return ;
			}
			m -= n - 1;
		}
		for(int i = 1; i <= n + ovl; i++){
			cout << 0;
		}
		int lst = m % val;
		bool fir = 1;

		for(int i = n - 1; i >= 1; i--){
			int val2 = (i + 1) * (i) / 2;
			int ovl2 = lst / val2;
			for(int k = 1; k <= ovl2; k++){
				if(fir){
					cout << 1;
				}
				fir = 1;
				for(int j = 1; j <= i; j++){
					cout << 0;
				}
			} 
			lst = lst % val2;
		}
		cout << '\n';
	}
}
void work(){
	n = read();
	m = read();
	cin >> s;
	s = ' ' + s;
	bool Flag2 = 1;
	for(int i = 1; i <= n; i++){
		Flag2 &= (s[i] == '0');
	}
	if(Flag2){
		Sub2::solve();
		return ;
	}
	if(n <= 15){
		Sub1::solve();
		return ;
	}
	
}
signed main(){
#ifdef Air
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
#endif
	// freopen(".in", "r", stdin);
	// freopen(".out", "w", stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	read();
	int TCS = read();
	while(TCS --){
		work();
	}
	return 0;
}