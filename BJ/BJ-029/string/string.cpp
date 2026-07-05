#include <bits/stdc++.h>
#define pii pair<int, int>
using namespace std;

const int N = 305;
const int M = 2005;
const int C = 250800000 * 2 + 5;

int subid, T, n, m, B, S, bd[N], c[N], nx[N][3], ct[N][3], fr[C];
bool ans;
string str;
queue<int> q;

int ati(int i, int j, int k, int fl) {
	int res = i * B + j * n + k;
	return res << 1 ^ fl;
}

struct A {
	int i, j, k, fl;
};

A ita(int x) {
	A r;
	r.fl = x & 1;
	x >>= 1;
	r.i = x / B;
	int y = x % B;
	r.j = y / n;
	r.k = y % n;
	return r;
}

void get(int u) {
	if (!u) {
		return;
	}
	get(fr[u] >> 1);
	cout << (fr[u] & 1);
}

void work(int cid) {
	cin >> n >> m >> str;
	B = 3 * n + n * n * 2 + m;
	S = (3 * n * m + n * n * m * 2 + m * m) * 2;
	c[1] = 1;
	for (int i = 2, j = 0; i <= n; i++) {
		while (j && str[j] != str[i - 1]) {
			j = bd[j];
		}
		if (str[j] == str[i - 1]) {
			j++;
		}
		bd[i] = j;
		c[i] = c[bd[i]] + 1;
	}
	for (int i = 0; i < n; i++) {
		ct[i][0] = ct[i][1] = 0;
		int j = i;
		while (j) {
			ct[i][0] += str[j] != '0';
			j = bd[j];
		}
		j = i;
		while (j && str[j] != '0') {
			j = bd[j];
		}
		if (str[j] != '0') {
			nx[i][0] = 0;
		} else {
			nx[i][0] = j + 1;
		}
		j = i;
		while (j && str[j] != '1') {
			j = bd[j];
		}
		if (str[j] != '1') {
			nx[i][1] = 0;
		} else {
			nx[i][1] = j + 1;
		}
	}
	for (int i = 0; i <= S; i++) {
		fr[i] = -1;
	}
	fr[0] = 0;
	ans = 0;
	q.push(0);
	while (!q.empty() && !ans) {
		int u = q.front();
		q.pop();
		A r = ita(u);
		int oi = r.i, oj = r.j, ok = r.k, ofl = r.fl;
		for (int ch = 0; ch < 2; ch++) {
			int nk = nx[ok][ch];
			int nj = oj + ct[ok][ch] + (ch < str[0] - '0');
			int nfl = ofl;
			if (nk == n) {
				nk = bd[n];
				nfl = 1;
			}
			int ni = oi + nj + c[nk];
			if (ni > m) {
				continue;
			}
			if (ni == m && nfl) {
				get(u);
				cout << ch;
				ans = 1;
				break;
			}
			int v = ati(ni, nj, nk, nfl);
			if (fr[v] == -1) {
				fr[v] = u << 1 ^ ch;
				q.push(v);
			}
		}
	}
	while (!q.empty()) {
		q.pop();
	}
	if (!ans) {
		cout << "Impossible";
	}
	cout << '\n';
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> subid >> T;
	for (int cid = 1; cid <= T; cid++) {
		work(cid);
	}

	return 0;
}