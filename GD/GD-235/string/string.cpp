#include <bits/stdc++.h>
using namespace std;

long long read() {
	long long x = 0, k = 1; char c = getchar();
	while (c != '-' && (c < '0' || c > '9')) c = getchar();
	if (c == '-') k = -1, c = getchar();
	while (c >= '0' && c <= '9') x = (x << 1) + (x << 3) + (c ^ 48), c = getchar();
	return x * k;
}

const int N = 57;
const int M = 2007;
const int K = 257;
const int T = 250;

struct DP {
	int i, j, k, l, c;
};

int n, m;
string s;
int nxt[N];
int f[M][N][K][2];
DP pre[M][N][K][2];
int tx[N][2], w[N][2], qwq[N][2];

void init() {
	nxt[0] = -1, nxt[1] = 0;
	for (int i = 2; i <= n + 1; i ++) {
		int j = nxt[i - 1];
		while (j != -1 && s[j + 1] != s[i])
			j = nxt[j];
		nxt[i] = j + 1;
	}
	for (int i = 0; i <= n; i ++) {
		for (int c = 0; c < 2; c ++) {
			int j = i;
			while (j != -1 && s[j + 1] != c + '0')
				j = nxt[j];
			tx[i][c] = j;
		}
	}
	for (int i = 0; i <= n; i ++) {
		for (int c = 0; c < 2; c ++) {
			int j = i; w[i][c] = 0;
			while (j != -1)
				w[i][c] += (c + '0' < s[j + 1] || (c + '0' == s[j + 1] && j + 1 < n)), j = nxt[j]; 
			j = tx[i][c] + 1; qwq[i][c] = 0;
			while (j != -1)
				qwq[i][c] += (c + '0' < s[j] || (c + '0' == s[j] && j < n)), j = nxt[j];
		}
	}
//	cerr << "qwq\n";
	for (int i = 0; i <= m; i ++) {
		for (int j = 0; j <= n; j ++)
			for (int k = 0; k <= T; k ++)
				for (int flg = 0; flg < 2; flg ++)
					f[i][j][k][flg] = 2e9;
	}
//	cerr << "qwq\n";
}

vector<DP> q;
int ans;
DP ret;

void move(int ni, int nj, int nk, int nl, int i, int j, int k, int l, int c) {
	if (nk > T || ni > m) return ;
//	printf("(%d, %d, %d, %d) -> %d (%d, %d, %d, %d)\n", i, j, k, l, c, ni, nj, nk, nl);
	if (f[ni][nj][nk][nl] > f[i][j][k][l] + 1) {
		f[ni][nj][nk][nl] = f[i][j][k][l] + 1;
		pre[ni][nj][nk][nl] = {i, j, k, l, c};
		q.push_back({ni, nj, nk, nl});
		if (ni == m && nl == 1) {
			ans = f[ni][nj][nk][nl];
			ret = {ni, nj, nk, nl};
		}
	}
}

void output(int i, int j, int k, int l) {
	if (!i && !j && !k && !l) return ;
	auto ret = pre[i][j][k][l];
	output(ret.i, ret.j, ret.k, ret.l);
	if (ret.c >= 0) cout << (char) (ret.c + '0');
}

long long g(long long num) {
	if (num < n) return num * (num + 1) / 2;
	return (n - 1) * (2 * num - n + 2) / 2;
}

int typ;

void solve() {
	n = read(), m = read();
	cin >> s; s = " " + s;
	s += (char) ('0' - 1);
	if (typ == 4 || typ == 5 || typ == 6) {
		string res = "";
		for (int _ = 1; _ <= n; _ ++)
			res += '0';
		if (g(n) > m) {
			cout << "Impossible\n";
		} else {
			m -= g(n);
			int pos = 1000;
			while (m > 0) {
				while (pos > 0 && g(pos) > m)
					pos --;
				if (pos == 0) break;
				res += "1";
				for (int _ = 1; _ <= pos; _ ++)
					res += "0";
				m -= g(pos);
			}
			if (m > 0) {
				cout << "Impossible\n";
			} else {
				cout << res << '\n';
			}
		}
		return ;
	}
	init(); ans = -1;
	f[0][0][0][0] = 0;
	q.clear(); q.push_back({0, 0, 0, 0});
	for (int _ = 0; _ < (int) q.size() && ans == -1; _ ++) {
		int i = q[_].i, j = q[_].j, k = q[_].k, flg = q[_].l;
//		printf("(%d, %d, %d, %d)\n", i, j, k, flg);
		if (i >= m || k > T) continue;
		for (int c = 0; c < 2; c ++) {
			int wjc = tx[j][c]; int wgh = w[j][c] - qwq[j][c];
			move(i + k + w[j][c], wjc + 1, k + wgh, (flg | (wjc + 1 == n)), i, j, k, flg, c);
			if (ans != -1) break;
		}
	}
	if (ans == -1) {
		cout << "Impossible\n";
	} else {
		output(ret.i, ret.j, ret.k, ret.l); cout << '\n';
	}
//	cout << "1, 0, 1, 0 : "; output(1, 0, 1, 0); cout << '\n'; cout << f[1][0][1][0] << '\n';
//	cout << "6, 2, 1, 0 : "; output(6, 2, 1, 0); cout << '\n';
//	cout << "9, 3, 1, 1 : "; output(9, 3, 1, 1); cout << '\n';
}

signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int t = 1;
	typ = read(), t = read();	
	while (t --)
		solve();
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

0 1
3 9
101

0 5
7 1997
1111111
*/
