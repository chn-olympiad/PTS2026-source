#include <bits/stdc++.h>
#define FOR(i, l, r) for (int i = (l); i <= (r); ++i)
#define ROF(i, r, l) for (int i = (r); i >= (l); --i)
#define PII pair<int, int>
#define SZ(v) int((v).size())
#define allc(v) (v).begin(), (v).end()
#define popc(x) __builtin_popcount(x)
#define MP make_pair
#define PB push_back
#define FI first
#define SE second
using namespace std;
using ll = long long;
using ld = long double;
using ull = unsigned long long;
bool Mbe;
int cid, cnt;
namespace lyl {
	const int N = 255;
	int n, m, a[N], b[N];
	void solveBF() {
		FOR (i, 0, (1 << n - m) - 1) {
			deque<int> q;
			FOR (i, 1, n) q.push_back(a[i]);
			FOR (j, 0, n - m - 1) {
				if ((i >> j) & 1) {
					int x = q.back(); q.pop_back();
					int y = q.back(); q.pop_back();
					q.push_front(x ^ y);
				} else {
					int x = q.front(); q.pop_front();
					int y = q.front(); q.pop_front();
					q.push_back(x ^ y);
				}
			}
			bool flag = 1;
			FOR (j, 0, m - 1) {
				if (b[j + 1] != q[j]) {
					flag = 0;
					break;
				}
			}
			if (flag) {
				cout << "Yes\n";
				FOR (j, 0, n - m - 1) {
					if ((i >> j) & 1) cout << 2 << ' ';
					else cout << 1 << ' ';
				}
				cout << '\n';
				return;
			}
		}
		cout << "No\n";
	}
	int pre[N];
	void solve() {
		cin >> n >> m;
		FOR (i, 1, n) cin >> a[i], pre[i] = pre[i - 1] ^ a[i];
		FOR (i, 1, m) cin >> b[i];
		int sum = 0;
		FOR (i, 1, n) sum ^= a[i];
		FOR (i, 1, m) sum ^= b[i];
		if (sum != 0) {
			cout << "No\n";
			return;
		}
		if (m == 1) {
			cout << "Yes\n";
			FOR (i, 1, n - 1) cout << 1 << ' ';
			cout << '\n';
			return;
		}
		if (n <= 16) return solveBF();
		cout << "Yes\n";
		FOR (i, 1, n - m) cout << 1 << ' ';
		cout << '\n';
	}
}
bool Meb;
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T; cin >> cid >> T;
	while (T--) lyl::solve();
	// cerr << "Space: " << abs(&Meb - &Mbe) / 1024.0 /1024.0 << "MB\n";
	// cerr << "Time: " << clock() * 1000.0 / CLOCKS_PER_SEC << "ms\n";
	return 0;
}
