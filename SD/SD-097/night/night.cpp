/*
	author: WilliamFranklin
	AFOed on 2026/3/8
*/
#include <bits/stdc++.h>
using namespace std;
#define x first
#define y second
#define mp(Tx, Ty) make_pair(Tx, Ty)
#define For(Ti, Ta, Tb) for(auto Ti = (Ta); Ti <= (Tb); Ti++)
#define Dec(Ti, Ta, Tb) for(auto Ti = (Ta); Ti >= (Tb); Ti--)
#define debug(...) fprintf(stderr, __VA_ARGS__)
#define range(Tx) begin(Tx),end(Tx)
const int N = 505;
int n, m;
int a[N * 2], b[N];
int op[N];
bool dfs(int x, int l, int r) {
	if (!x) {
		bool f = 1;
		For(i, l, r) if (a[i] != b[i - l + 1]) {
			f = 0;
			break;
		}
		if (f) {
			cout << "Yes\n";
			Dec(i, n - m, 1) cout << op[i] << ' ';
			cout << '\n';
			return 1;
		}
		return 0;
	}
	int last = a[r + 1];
	a[r + 1] = (a[l] ^ a[l + 1]);
	op[x] = 1;
	if (dfs(x - 1, l + 2, r + 1)) return 1;
	a[r + 1] = last;
	last = a[l - 1];
	a[l - 1] = (a[r] ^ a[r - 1]);
	op[x] = 2;
	if (dfs(x - 1, l - 1, r - 2)) return 1;
	a[l - 1] = last;
	return 0;
}
namespace Sub1 {
	int a[N], b[N];
	void work() {
		For(i, 1, n) cin >> a[i];
		For(i, 1, m) cin >> b[i];
		assert(m == 1);
		int sum = 0;
		For(i, 1, n) sum ^= a[i];
		if (b[1] == sum) {
			cout << "Yes\n";
			For(i, 1, n - 1) cout << 1 << ' ';
			cout << '\n';
		} else {
			cout << "No\n";
		}
	}
}
int main() {
	assert(freopen("night.in", "r", stdin));
	assert(freopen("night.out", "w", stdout));
	cin.tie(nullptr)->sync_with_stdio(false);
	int c, T;
	cin >> c >> T;
	while (T--) {
		cin >> n >> m;
		if (c == 3) {
			Sub1::work();
			continue;
		}
		if (c <= 2) {
			For(i, 1, n) cin >> a[i + n];
			For(i, 1, m) cin >> b[i];
			if (!dfs(n - m, 1 + n, n + n)) cout << "No\n";
		} else {
			int sum = 0, sum1 = 0;
			For(i, 1, n) sum ^= a[i];
			For(i, 1, m) sum1 ^= b[i];
			if (sum == sum1) {
				cout << "Yes\n";
				For(i, 1, n - m) cout << 1 << ' ';
				cout << '\n';
			} else cout << "No\n";
		}
	}
	return 0;
}
