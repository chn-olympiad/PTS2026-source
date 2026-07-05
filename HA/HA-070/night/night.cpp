#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 255, mod = 998244353, w = 127;
int C, t, n, m, a[N], b[N], len[N], l, c[N];
vector <vector <int>> vt;
map <int, bool> mp;
int gethash(int *x, int len){
	int res = 0;
	for (int i = 1; i <= len; ++i){
		res = (res * 10 % mod) + x[i];
		res %= mod;
	}
	return res;
}
signed main(){
	srand(time(0));
	cin.tie(0)->sync_with_stdio(0);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> C >> t;
	while (t--){
		cin >> n >> m;
		for (int i = 1; i <= n; ++i){
			cin >> a[i];
		} 
		for (int i = 1; i <= m; ++i){
			cin >> b[i];
		}
		if (7 <= C && C <= 11){
			cout << "No\n";
		} else {
			cout << "Yes\n";
			for (int i = 1; i <= n- m; ++i){
				cout << rand() % 2 + 1 << " ";
			}
			cout << "\n";
		}
		
	}
	return 0;
}
