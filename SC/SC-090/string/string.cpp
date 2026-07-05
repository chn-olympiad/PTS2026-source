#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <cstring>
#include <cstdio>
using namespace std;
using i64 = long long;
using u64 = unsigned long long;
#define FILENAME "string"

const int N = 50 + 10;
const int P = 998244353;
const int mx = 7;

i64 ksm(i64 a, i64 x) {
	if(a == 0) return 0;
	if(a == 1 || x == 0) return 1;
	i64 res = ksm(a, x >> 1) % P;
	return x & 1 ? res * res % P * a % P : res * res % P;
}

int n, k; 
string s;
i64 vs;
i64 raw[N];
i64 val[N][N];

void solve() {
	cin >> n >> k >> s;
	vs = 0;
	for(auto i : s) vs = vs * 3 + (i == '0' ? 1 : 2);
	// cout << "vs: " << vs << '\n';
	for(int cnt = n; cnt <= 16; cnt++) {
		for(int S = 0; S < (1 << cnt); S++) {
			int flag = 0, ans = 0;
			for(int i = 0; i < cnt; i++) {
				raw[i + 1] = ((1 << i) & S) ? 1 : 0;
			}
			// for(int i = 1; i <= cnt; i++) cout << raw[i] << ' ';
			// cout << '\n';
			for(int i = 1; i <= cnt; i++) for(int j = 1; j <= cnt; j++) val[i][j] = 0;
			for(int l = 1; l <= cnt; l++) {
				bool eq = 1;
				for(int r = l; r <= cnt; r++) {
					val[l][r] = val[l][r - 1] * 3 + (raw[r] == 0 ? 1 : 2);
					if(val[l][r] == vs) flag = 1;
					if(!eq) ans++;
					else {
						if(raw[r] < s[r - l] - '0') eq = 0, ans++;
						else if(raw[r] == s[r - l] - '0' && val[l][r] != vs) ans++;
						else if(raw[r] > s[r - l] - '0') break;
					}
				}
			}
			if(!flag) continue;
			//ans--;
			if(ans == k && flag) {
				for(int i = 1; i <= cnt; i++) cout << raw[i];
				cout << '\n';
				// cout << "Find: " << flag << '\n';
				// cout << "Count: " << ans << '\n';
				return void();
			}
		}
	}
	cout << "Impossible\n";
	return void();
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
#ifdef FILENAME
	freopen(FILENAME ".in", "r", stdin);
	freopen(FILENAME ".out", "w", stdout);
#endif
	int c, T = 1; cin >> c >> T;
	while(T--) solve();
	return 0;
}
