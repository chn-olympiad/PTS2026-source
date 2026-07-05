#include <bits/stdc++.h>

#define fir first
#define sec second

#define L(i, j, k) for (int i = (j); i <= (k); ++i)
#define R(i, j, k) for (int i = (j); i >= (k); --i)

#define mkp make_pair
#define epb emplace_back
#define All(a) begin(a), end(a)
#define mem(a, x) memset(a, x, sizeof(a))
#define sz(a) (int)(a.size())

using namespace std;

using ui = unsigned int;
using ll = long long;
using ull = unsigned long long;
using lll = __int128;
using ulll = unsigned __int128;

template<typename T>
void chkmin(T &x, T y) {
	if (x > y) x = y;
}
template<typename T>
void chkmax(T &x, T y) {
	if (x < y) x = y;
}

mt19937 rnd(random_device{}());

int get(int l, int r) {
	return l + rnd() % (r - l + 1);
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	int C = 0, T = 10;
	cout << C << ' ' << T << '\n';
	while (T--) {
		int n = get(4, 18), p = 500, k = get(2, n - 2);
		vector<pair<int, int>> e;
		L(i, 1, n) {
			L(j, i + 1, n) {
				if (rnd() & 1) e.epb(i, j);
			}
		}
		cout << n << ' ' << sz(e) << ' ' << k << ' ' << p << '\n';
		for (auto [u, v] : e) {
			cout << u << ' ' << v << '\n';
		}
	}
	return 0;
}
