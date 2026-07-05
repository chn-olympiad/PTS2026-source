#include <bits/stdc++.h>

#define fir first
#define sec second

#define L(i, j, k) for (int i = (j); i <= (k); ++i)
#define R(i, j, k) for (int i = (j); i >= (k); --i)

#define mkp make_pair
#define epb emplace_back
#define sz(a) (int)(a.size())
#define All(a) begin(a), end(a)
#define mem(a, x) memset(a, x, sizeof(a))

using namespace std;

using ui = unsigned int;
using ll = long long;
using ull = unsigned long long;
using lll = __int128;
using ulll = unsigned __int128;

template<typename T>
void chkmax(T &x, T y) {
	if (x < y) x = y;
}
template<typename T>
void chkmin(T &x, T y) {
	if (x > y) x = y;
}

const int kN = 255;

int C, T;

int n, m;

int a[kN], b[kN];

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);

	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	cin >> C >> T;
	while (T--) {
		cin >> n >> m;
		L(i, 1, n) {
			cin >> a[i];
		}
		L(i, 1, m) {
			cin >> b[i];
		}
		if (m == 1) {
			int sum = 0;
			L(i, 1, n) {
				sum ^= a[i];
			}
			if (sum != b[1]) {
				cout << "No\n";
			} else {
				cout << "Yes\n";
				L(i, 1, n - m) {
					cout << 1 << ' ';
				}
				cout << '\n';
			}
		} else {
			bool isYes = false;
			L(s, 0, 1 << n - m) {
				deque<int> d;
				L(i, 1, n) d.epb(a[i]);
				L(i, 0, n - m - 1) {
					if (!(s & (1 << i))) {
						int t = 0;
						t ^= d.front(), d.pop_front();
						t ^= d.front(), d.pop_front();
						d.emplace_back(t);
					} else {
						int t = 0;
						t ^= d.back(), d.pop_back();
						t ^= d.back(), d.pop_back();
						d.emplace_front(t);
					}
				}
				bool ok = true;
				L(i, 1, m) {
					if (d[i - 1] != b[i]) {
						ok = false;
					}
				}
				if (ok) {
					cout << "Yes\n";
					L(i, 0, n - m - 1) {
						if (!(s & (1 << i))) cout << 1 << ' ';
						else cout << 2 << ' ';
					}
					cout << '\n';
					isYes = true;
					break;
				}
			}
			if (!isYes) cout << "No\n";
		}
	}
	return 0;
}
