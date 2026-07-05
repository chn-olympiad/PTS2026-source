#include<bits/stdc++.h>
using namespace std; 
#define fer(i, a, b, args...) for(int i = (a), ##args; i <= (b); i++)
#define fel(i, a, b, args...) for(int i = (a), ##args; i >= (b); i--)
#define fcr(i, a, b, args...) for(int i = (a), ##args; i < (b); i++)
#define fcl(i, a, b, args...) for(int i = int(a) - 1, ##args; i >= (b); i--)
template <typename T> void chmax(T &x, T y) { if(y > x) x = y; }
template <typename T> void chmin(T &x, T y) { if(y < x) x = y; }
using LL = long long;
constexpr int N = 200 + 10; 
#define fi first
#define se second
#define epbk push_back
int n, k; 
char a[N]; 
namespace SUBTASK1 {
	char b[N]; 
	bool check0(int m) {
		fer(i, 1, m - n + 1) {
			bool flag = 1; 
			fer(j, 1, n) {
				if(b[i + j - 1] != a[j]) {
					flag = 0; 
					break; 
				}
			}
			if(flag) return 1; 
		}
		return 0; 
	}
	int getcnt(int m) {
		int cnt = 0; 
		fer(i, 1, m) {
			fer(j, 1, min(n, m - i + 1)) {
				if(b[i + j - 1] != a[j]) {
					if(b[i + j - 1] < a[j]) {
						cnt += m - (i + j - 1) + 1; 
					}
					break; 
				}
				if(j != n) ++cnt; 
			}
		}
		return cnt; 
	}
	void work() {
		fer(m, n, 15) {
			fcr(x, 0, 1 << m) {
				fer(i, 1, m) {
					b[i] = ((x >> (i - 1)) & 1) + '0'; 
				}
				if(check0(m) && getcnt(m) == k) {
					fer(i, 1, m) cout << b[i]; 
					cout << endl; 
					return; 
				}
			}
		}
		cout << "Impossible" << endl; 
	}
}
namespace SUBTASK2 {
	int f[50][2001]; 
	int g[50][2001]; 
	void putans(int i, int j) {
		assert(g[i][j] != -1); 
		if(i == 0) {
			fer(d, 1, n + j / (n - 1)) cout << 0; 
			return; 
		}
		putans(i - 1, j - i * (i + 1) / 2 * g[i][j]); 
		fer(d, 1, g[i][j]) {
			cout << 1; 
			fer(t, 1, i) cout << 0;
		}
	}
	void work() {
		k -= (n - 1) * n / 2 + n - 1; 
		if(k < 0 || n == 1) {
			cout << "Impossible" << endl; 
			return; 
		}
		const int r = min(49, n - 1); 
		fer(i, 0, r) fer(j, 0, k) f[i][j] = 0x3f3f3f3f, g[i][j] = -1; 
		f[0][0] = 0; 
		fer(i, 1, k / (n - 1)) f[0][i * (n - 1)] = i, g[0][i * (n - 1)] = i; 
		fer(i, 1, r) {
			fer(j, 0, k) {
				fer(cnt, 0, 1000000) {
					// f[i - 1][j] + cnt * (i + 1) -> i * (i + 1) / 2 * cnt + j
					int v = f[i - 1][j] + cnt * (i + 1), t = i * (i + 1) / 2 * cnt + j; 
					if(t > k) break; 
					if(v < f[i][t]) {
						f[i][t] = v; 
						g[i][t] = cnt; 
					}
				}
			}
		}
		putans(r, k); 
		cout << endl; 
	}
}

namespace SUBTASK3 {
	void work() {
		k -= (n - 1) * n / 2 + n - 1; 
		if(k < 0) {
			cout << "Impossible" << endl; 
			return; 
		}
		int cntl = 0, cntr = 0; 
		int mn = INT_MAX; 
		for(LL a = 0; a <= k; a++) {
			for(LL c = 0; c <= k; c++) {
				if(a * (2 * c + 2 * n + a + 1) / 2 + c * (c + 1) / 2 + c * (n - 1) == k) {
					if(a + c < mn) {
						mn = a + c; 
						cntl = a; 
						cntr = c; 
					}
				}
			}
		}
		if(mn != INT_MAX) {
			fer(i, 1, cntl) cout << 0; 
			fer(i, 1, n) cout << 1; 
			fer(i, 1, cntr) cout << 0; 
			cout << endl; 
		} else cout << "Impossible" << endl; 
	}
}

namespace SUBTASK4 {
	void work() {
		
	}
}

signed main() {
	// freopen("string3.in", "r", stdin); 
	freopen("string.in", "r", stdin); 
	freopen("string.out", "w", stdout); 
	ios::sync_with_stdio(0); 
	cin.tie(0); cout.tie(0); 
	int taskid, T; 
	cin >> taskid >> T; 
	while(T--) {
		cin >> n >> k; 
		fer(i, 1, n) cin >> a[i]; 
		if(taskid <= 3) SUBTASK1::work(); 
		else if(taskid <= 6) SUBTASK2::work(); 
		else if(taskid <= 9) SUBTASK3::work(); 
		// cerr << n << ' ' << k << endl; 
		// fer(i, 1, n) cerr << a[i]; cerr << endl; 
	}
	return 0; 
}