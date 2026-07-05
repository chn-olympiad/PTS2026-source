#include <iostream>
#include <cstdio>
#define lowbit(x) (x & (-x))
#define fi first
#define se second
using namespace std;
const int N = 3005;
typedef long long ll;
typedef unsigned long long ull;
const int inf = 0x3f3f3f3f;
bool Begin;
int c, t;
int n, len;
int f[N], dp[N], fr[N];
char s[N], x[N];
void solve(){
	cin >> n >> len;
	for(int i = 0; i < n; i++){
		cin >> s[i];
	}
	if(c <= 3 && c){
		for(int i = n; i <= 15; i++){
			for(int j = 0; j < (1 << i); j++){
				bool flag = false; int cnt = 0;
				for(int k = 0; k < i; k++){
					if(j & (1 << k)) x[k] = '1';
					else x[k] = '0';
					//cout << x[k] << " ";
				}
				//cout << "\n";
				for(int k = 0; k < i; k++){
					for(int l = 0; k + l < i; l++){
						if(l == n - 1 && x[k + l] == s[l]){ flag = true; break; }
						else if(x[k + l] < s[l]){ cnt += i - k - l; break; }
						else if(x[k + l] > s[l]){ break; }
						else cnt++;
					}
				}
				//cout << j << " " << cnt << "\n";
				if(flag && cnt == len){
					for(int j = 0; j < i; j++) cout << x[j];
					cout << "\n";
					return ;
				}
			}
		}
		cout << "Impossible\n";
	}else if(c <= 6){
		if(n == 1){ cout << "Impossible\n"; return ; }
		int m = 0;
		for(int i = 1; ; i++){
			f[i] = f[i - 1] + min(i, n - 1);
			if(f[i] > len) break;
			m++;
			//cout << f[i] << " ";
		}
		//cout << f[m + 1] << " ";
		if(n > m || m == 0){ cout << "Impossible\n"; return ; }
		if(n == 2){
			while(len) cout << "0", len--;
			cout << "\n";
			return ;
		}
		int mn = 0x3f3f3f3f, s = 0;
		for(int i = n; i <= m; i++){
			int p = len - f[i];
			for(int j = 1; j <= p; j++) dp[j] = 0x3f3f3f3f;
			for(int j = 1; j <= m; j++) 
				for(int k = 1; k <= p; k++){
					if(k < f[j]) continue;
					if(dp[k] > dp[k - f[j]] + j + 1){
						dp[k] = dp[k - f[j]] + j + 1;
						fr[k] = j;
					}
				}
			if(dp[p] + i < mn) mn = dp[p] + i, s = i;
		}
		//cout << mn << " ";
		if(mn >= 0x3f3f3f3f){ cout << "Impossible\n"; return ; }
		int p = len - f[s];
		for(int i = 1; i <= len; i++) dp[i] = 0x3f3f3f3f;
		for(int j = 1; j <= m; j++) 
			for(int k = 1; k <= p; k++){
				if(k < f[j]) continue;
				if(dp[k] > dp[k - f[j]] + j + 1){
					dp[k] = dp[k - f[j]] + j + 1;
					fr[k] = j;
				}
			}
		for(int i = 1; i <= s; i++) cout << '0';
		int rt = p;
		while(rt){
			cout << '1';
			for(int i = 1; i <= fr[rt]; i++) cout << '0';
			rt -= f[fr[rt]];
		}
		cout << "\n";
	}
}
bool End;
int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> c >> t;
	while(t--){
		solve();
	}
	//cerr << abs(&Begin - &End) / 1024 / 1024 * 4 << " ";
	return 0;
}
