#include <bits/stdc++.h>

using namespace std;

const int N = 210, M = 3e3 + 10;

int C, n, k, v[N], w[N];
string a;
char b[N];
struct node {
	int f, c[N];
} f[N][M];

void solve()
{
	cin >> n >> k >> a;
	if (C >= 0 && C <= 3) {
		bool ok = 0;
		for (int r = n; r <= 15; r++) {
			if (ok) break;
			
			for (int S = 0; S < (1 << r); S++) {
				for (int i = 0; i < r; i++) {
					if (S >> i & 1) b[i + 1] = '1';
					else b[i + 1] = '0';
				}
				int ans = 0; bool mark = 0;
				for (int i = 1; i <= r; i++) {
					string c = "";
					for (int j = i; j <= r; j++) {
						c += b[j];
						if (c < a) ans++;
						if (c == a) mark = 1;
					}
				}
				if (ans == k && mark) {
					ok = 1;
					for (int i = 1; i <= r; i++) cout << b[i];
					cout << "\n";
				}
			}
		}
		if (!ok) cout << "Impossible\n";
	}¡¡else if (C >= 4 && C <= 6)  {
		int cur = n * (n + 1) / 2 - 1;
		if (cur > k) cout << "Impossible\n";
		else {
			cout << a;
			k -= cur;
			
			for (int i = 1; i < n; i++) v[i] = i + 1, w[i] = i * (i + 1) / 2;
			v[n] = 1, w[n] = n - 1;
			for (int i = 0; i <= n; i++) for (int j = 0; j <= k; j++) f[i][j].f = 0x3f3f3f3f;
			f[0][0].f = 0;
			for (int i = 1; i <= n; i++) {
				for (int j = 0; j <= k; j++) {
					f[i][j].f = f[i - 1][j].f;
					for (int o = 1; o <= i; o++) f[i][j].c[o] = f[i - 1][j].c[o];
					if (j >= w[i] && f[i][j].f > f[i][j - w[i]].f + v[i]) {
						f[i][j].f = f[i][j - w[i]].f + v[i];
						for (int o = 1; o <= i; o++) f[i][j].c[o] = f[i][j - w[i]].c[o];
						f[i][j].c[i]++;
					}
				}
			}
			
			for (int i = n; i >= 1; i--) {
				if (i == n) {
					for (int j = 1; j <= f[n][k].c[i]; j++) cout << 0;
				} else {
					for (int j = 1; j <= f[n][k].c[i]; j++) {
						cout << 1;
						for (int o = 1; o <= i; o++) cout << 0;
					}
				}
			}
			cout << "\n";
		}
	} else {
		cout << "Impossible\n";
	}
}

int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin.tie(0)->ios::sync_with_stdio(false);
	int _; cin >> C >> _;
	while (_--) solve(); 
	return 0;
}

