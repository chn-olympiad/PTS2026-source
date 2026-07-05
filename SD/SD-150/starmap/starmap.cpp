#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N = 505;

int cnt[N], mp[N][N];
pair<int, int> tmp[N];
int pth[200002][3];

void init(int c, int t) {
    return;
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	memset(mp, 0, sizeof mp);
	for (int i = 1; i <= n; ++i) {
		cnt[i] = n - 1;
	}
	for (int i = 0; i < m; ++i) {
		int x = u[i], y = v[i];
		mp[x][y] = mp[y][x] = 1;
		--cnt[x]; --cnt[y];
	}
	if (k == 2) {
		int t = min(m + p, n * (n - 1) / 2);
		report(t);
		t -= m;
		for (int i = 1; i <= n; ++i) {
			for (int j = 1; j <= n; ++j) {
				if (i == j) continue;
				if (mp[i][j] == 0) {
					vector<int> s(2);
					s[0] = i; s[1] = j;
					mp[j][i] = 1;
					invert(s);
					--t;
					if (t == 0) return;
				}
			}
		}
		return;
	}
	int ans = 0;
	while (1) {
		for (int i = 1; i <= n; ++i) {
			tmp[i].first = cnt[i];
			tmp[i].second = i;
		}
		sort(tmp + 1, tmp + n + 1, greater<pair<int, int> >());
		if (tmp[1].first < 2) break;
		int a = tmp[1].second, b = -1, c = -1;
		for (int i = 1; i <= n; ++i) {
			if (i == a) continue;
			if (mp[a][i] == 0) {
				if (b == -1) b = i;
				else {
					if (cnt[i] > cnt[b])
						b = i;
				}
			}
		}
		for (int i = 1; i <= n; ++i) {
			if (i == a || i == b) continue;
			if (mp[a][i] == 0) {
				if (c == -1) c = i;
				else {
					if (cnt[i] > cnt[c])
						c = i;
				}
			}
		}
		mp[a][b] = mp[b][a] = 1;
		--cnt[a]; --cnt[b];
		mp[a][c] = mp[c][a] = 1;
		--cnt[a]; --cnt[c];
		if (mp[b][c]) {
			mp[b][c] = mp[c][b] = 0;
			++cnt[b]; ++cnt[c];
		} else {
			mp[b][c] = mp[c][b] = 1;
			--cnt[b]; --cnt[c];
		}
		pth[ans][0] = a;
		pth[ans][1] = b;
		pth[ans][2] = c;
		++ans;
	}
	int res = n * (n - 1);
	for (int i = 1; i <= n; ++i) {
		res -= cnt[i];
	}
	report(res / 2);
	for (int i = 0; i < ans; ++i) {
		vector<int> s(3);
		s[0] = pth[i][0];
		s[1] = pth[i][1];
		s[2] = pth[i][2];
		invert(s);
	}
}
