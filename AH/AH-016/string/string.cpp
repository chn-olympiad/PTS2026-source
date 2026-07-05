#include <bits/stdc++.h>
using namespace std;
const int N = 3e3, inf = 1e5;
int cas, T;

namespace sub1 {
	int n, m;
	string str;
	void init() {
		cin >> n >> m >> str;
		for(int len = 1; len <= 15; len++) {
			for(int S = 0; S < (1 << len); S++) {
				bool hav = 0;
				for(int i = 0; i < len; i++) {
					bool flag = 1;
					for(int j = 0; j < n; j++) {
						if(i + j >= len) {
							flag = 0;
							break;
						}
						if(str[j] - '0' != ((S >> (i + j)) & 1)) {
							flag = 0;
							break;
						}
					}
					if(flag) {
						hav = 1;
						break;
					}
				}
				if(hav) {
					int cnt = 0;
					for(int i = 0; i < len; i++) {
						bool equal = 1, ov = 0;
						for(int j = i, k = 0; j < len; j++, k++) {
							if(j - i + 1 > n) {
								if(ov) {
									cnt++;
									continue;
								}
								else break;
							}

							int w = str[k] - '0', v = ((S >> j) & 1);
							if(w > v) cnt++, ov = 1, equal = 0;
							else if(v > w) {
								if(equal) break;
								else if(ov) cnt++;
							}
							else {
								if(ov) cnt++, equal = 0;
								else if(equal && j - i + 1 < n) cnt++;
								else if(equal && j - i + 1 == n) break;
							}
						}
					}
					if(cnt == m) {
						for(int i = 0; i < len; i++)
							cout << ((S >> i) & 1);
						cout << '\n';
						return ;
					}
				}
			}
		}
		cout << "Impossible\n";
	}
	void solve() {
		while(T--) init();
	}
}
namespace sub2 {
	int n, m; string str;
	int val[N + 10], f[N + 3], pre[N + 10];
	void print(int m, int fir = 1) {
		if(!m) return ;
		print(m - val[pre[m]], 0);
		for(int i = 1; i <= pre[m]; i++)
			cout << '0';
		if(!fir) cout << '1';
	}
	void init() {
		cin >> n >> m >> str;
		for(int i = 1; i <= N; i++) {
			int r = i, l = max(1, i - (n - 1) + 1);
			val[i] = 1ll * (r - l + 1) * (l + r) / 2;
		}

		str = "#" + str;
		for(int i = 0; i <= N; i++) f[i] = inf;
		for(int i = n; i <= N; i++) 
			if(val[i] <= m) {
				f[val[i]] = i;
				pre[val[i]] = i;
			}
		for(int i = 1; i <= N; i++)
			for(int k = val[i]; k <= N; k++) {
				if(f[k - val[i]] + i + 1 < f[k]) {
					f[k] = f[k - val[i]] + i + 1;
					pre[k] = i;	
				}
			}
		if(f[m] >= inf) cout << "Impossible\n";
		else print(m), cout << '\n';
	}
	void solve() {
		while(T--) init();
	}
}
namespace sub3 {
	int n, m; string str;
	const int M = 300;
	bool f[M + 3][N + 3][2];
	int val[N + 10], pre[M + 3][N + 3][2], wo[M + 3][N + 3][2];
	void print(int i, int m, int o) {
		// cout << i << ' ' << m << '\n';
		if(!i) return ;
		if(!pre[i][m][o]) {
			cout << '0';
			print(i - 1, m - i, o);	
		}
		else {
			int tmp = (n - 1) * (i - pre[i][m][o]);
			for(int j = 1; j <= pre[i][m][o]; j++)
				cout << '1';
			print(i - pre[i][m][o], m - val[pre[i][m][o]] - tmp, wo[i][m][o]);
		}
	}
	void init() {
		cin >> n >> m >> str;
		for(int i = n; i <= N; i++) {
			int l = i - (n - 1) + 1, r = i;
			val[i] = 1ll * (r - l + 1) * (l + r) / 2;
		}

		for(int i = 0; i <= M; i++)
			for(int j = 0; j <= m; j++)
				f[i][j][0] = f[i][j][1] = 
				pre[i][j][0] = pre[i][j][1] = 
				wo[i][j][0] = wo[i][j][1] = 0;
		f[0][0][0] = 1;
		for(int i = 0; i <= M; i++) {
			for(int j = 0; j <= m; j++) {
				for(int o = 0; o <= 1; o++) {
					if(!f[i][j][o]) continue;
					if(j + i + 1 <= m) 
						f[i + 1][j + i + 1][o] |= f[i][j][o],
						pre[i + 1][j + i + 1][o] = 0;
					int tmp = (n - 1) * i;
					for(int x = n; j + val[x] + tmp <= m && i + x <= M; x++) {
						if(i + x <= M) {
							f[i + x][j + val[x] + tmp][1] |= f[i][j][o],
							pre[i + x][j + val[x] + tmp][1] = x,
							wo[i + x][j + val[x] + tmp][1] = o;
						}
					}
				}
			}
			if(f[i][m][1]) {
				print(i, m, 1);
				cout << '\n';
				return ;
			}
		}
		cout << "Impossible\n";
	}
	void solve() {
		while(T--) init();
	}
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> cas >> T;
	if(cas <= 3) sub1::solve();
	else if(cas >= 4 && cas <= 6) sub2::solve();
	else if(cas >= 7 && cas <= 9) sub3::solve();
}