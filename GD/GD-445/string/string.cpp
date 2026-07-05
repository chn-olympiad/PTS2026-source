#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 205, M = 2005;
int n, k, a[N], b[N]; vector <int> v[N];
bool check(int l, int r) {
	int m = r - l + 1;
	for (int i = 1; i <= min(n, m); i++) {
		if (a[i] > b[l + i - 1]) return true;
		if (a[i] < b[l + i - 1]) return false;
	} return n > m;
}
void solve1() {
	for (int len = n; len <= 15; len++) {
		for (int s = 0; s < (1 << len); s++) {
			int cnt = 0; bool flag = false;
			for (int i = 1; i <= len; i++) b[i] = s >> (i - 1) & 1;
			for (int i = 1; i + n - 1 <= len; i++) {
				bool now = true;
				for (int o = 1; o <= n; o++) now &= a[o] == b[i + o - 1];
				flag |= now;
			} if (!flag) continue;
			for (int l = 1; l <= len; l++) for (int r = l; r <= len; r++) cnt += check(l, r);
			if (cnt == k) {
				for (int i = 1; i <= len; i++) cout << b[i];
				cout << '\n'; return;
			}
		}
	} cout << "Impossible\n";
}
namespace Sol2{
int w[M], v[M], f[M][M][2]; pair <int, int> pre[M][M][2];
void solve2() {
	int tt = 0;
	for (int i = 1; i < M; i++) {
		v[i] = i + 1; w[i] = 0;
		for (int j = 1; j <= min(i, n - 1); j++) w[i] += i - j + 1;
		if (w[i] > k) { tt = i - 1; break; }
	}
	memset(f, 0x3f, sizeof f); f[0][0][0] = 0;
	for (int i = 1; i <= tt; i++) for (int j = 0; j <= k; j++) {
		f[i][j][1] = f[i - 1][j][1]; pre[i][j][1] = {j, 1};
		f[i][j][0] = f[i - 1][j][0]; pre[i][j][0] = {j, 0};
		if (i >= n) { // 1->1, 0->1
			if (j >= w[i] && f[i][j - w[i]][0] + v[i] < f[i][j][1]) pre[i][j][1] = {j - w[i], 0}, f[i][j][1] = f[i][j - w[i]][0] + v[i];
			if (j >= w[i] && f[i][j - w[i]][1] + v[i] < f[i][j][1]) pre[i][j][1] = {j - w[i], 1}, f[i][j][1] = f[i][j - w[i]][1] + v[i];
		} else { // 1->1, 0->0
			if (j >= w[i] && f[i][j - w[i]][1] + v[i] < f[i][j][1]) pre[i][j][1] = {j - w[i], 1}, f[i][j][1] = f[i][j - w[i]][1] + v[i];
			if (j >= w[i] && f[i][j - w[i]][0] + v[i] < f[i][j][0]) pre[i][j][0] = {j - w[i], 0}, f[i][j][0] = f[i][j - w[i]][0] + v[i];
		}
	} if (f[tt][k][1] >= INT_MAX) return cout << "Impossible\n", void();
	string ans = "";
	for (int i = tt, j = k, o = 1; i >= 1; i--) {
		while (pre[i][j][o].first != j) {
			auto [x, y] = pre[i][j][o];
			j = x, o = y;
			for (int z = 1; z <= i; z++) ans += "0";
			ans += "1";
		}
	} ans.pop_back(); cout << ans << '\n';
}
}

signed main() {
	freopen("string.in", "r", stdin); freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false); cin.tie(nullptr);
	int _, T; for (cin >> _ >> T; T--; ) {
		cin >> n >> k; char c;
		for (int i = 1; i <= n; i++) cin >> c, a[i] = c - '0';
		if (_ <= 3) solve1();
		else if (_ <= 6) Sol2::solve2();
	}
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

4 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000

4 1
7 2000
0000000
*/
