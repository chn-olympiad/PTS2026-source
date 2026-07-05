#include <iostream>
#include <cstring>
#include <cstdio>
#include <vector>
#include <ctime>
#include <algorithm>

const int N = 60;
const int M = 2010;
int n, m, nxt[N], s[N], trans[N][2], dep[N], val[N][2];
int f[M][N][M][2];
char ch;
std::vector < int > a;

void F (int i, int cur, int cnt, int flag, int Ans) {
	if (Ans == 0) return ; 
	for (int x = 0; x <= n; x++) {
		for (int k = 0; k <= m; k++) {
			for (int op : {0, 1}) {
				for (int c : {0, 1}) {
					int _cur = trans[x][c], _cnt = k + val[x][c];
					int _extra = dep[cur] - (cur == n); 
					if (c < s[1]) _cnt++;
					if (cur == _cur && cnt == _cnt && (op | (_cur == n)) == flag && _cnt + _extra <= i) {
						int value = f[i - _cnt - _extra][x][k][op];
						if (value + 1 == Ans) {
							a.push_back(c); return F(i - _cnt - _extra, x, k, op, Ans - 1);
						}
					}
				} 
			}
		}
	}
}

void Main() {
	std::cin >> n >> m;
	for (int i = 1; i <= n; i++) 
		std::cin >> ch, s[i] = ch - '0';
	s[n + 1] = -1;
	for (int i = 2, j = 0; i <= n; i++) {
		while (j && s[j + 1] != s[i]) j = nxt[j];
		if (s[j + 1] == s[i]) j++;
		nxt[i] = j;
	}
	for (int i = 0; i <= n; i++) {
		int pos;
		for (int op : {0, 1}) {
			pos = i; val[i][op] = 0;
			while (pos) val[i][op] += (op < s[pos + 1]), pos = nxt[pos];
			pos = i;
			while (pos && s[pos + 1] != op) pos = nxt[pos];
			if (s[pos + 1] == op) pos++;
			trans[i][op] = pos;
		}
		pos = i;
		dep[i] = 0;
		while (pos) dep[i]++, pos = nxt[pos];
	}
	int ans = -1, ans1 = -1, ans2 = -1;
	memset(f, -1, sizeof(f));
	f[0][0][0][0] = 0;
	for (int i = 0; i <= m; i++) {
		for (int x = n; x >= 0; x--) {
			for (int k = 0; k <= m; k++) {
				for (int op : {0, 1}) {
					if (f[i][x][k][op] == -1) continue;
					int value = f[i][x][k][op];
					for (int c : {0, 1}) {
						int cur = x, cnt = k + val[x][c];
						cur = trans[x][c];
						int extra = dep[cur] - (cur == n); 
						if (c < s[1]) cnt++;
						if (i + cnt + extra == m && (op | (cur == n)) == 1) 
							if (ans == -1 || value + 1 < ans) ans = value + 1, ans1 = cur, ans2 = cnt;	
						if (i + cnt + extra > m || cnt > m) continue;
						int _val = f[i + cnt + extra][cur][cnt][op | (cur == n)];
						_val = (_val == -1 ? value + 1 : std::min(value + 1, _val));
						f[i + cnt + extra][cur][cnt][op | (cur == n)] = _val;
					}
				}
			}
		}
		for (int x = n; x >= 0; x--) {
			for (int k = 0; k <= m; k++) {
				for (int op : {0, 1}) {
					if (f[i][x][k][op] == -1) continue;
					int value = f[i][x][k][op];
					for (int c : {0, 1}) {
						int cur = x, cnt = k + val[x][c];
						cur = trans[x][c];
						int extra = dep[cur] - (cur == n); 
						if (c < s[1]) cnt++;
						if (i + cnt + extra == m && (op | (cur == n)) == 1) 
							if (ans == -1 || value + 1 < ans) ans = value + 1, ans1 = cur, ans2 = cnt;	
						if (i + cnt + extra > m || cnt > m) continue;
						int _val = f[i + cnt + extra][cur][cnt][op | (cur == n)];
						_val = (_val == -1 ? value + 1 : std::min(value + 1, _val));
						f[i + cnt + extra][cur][cnt][op | (cur == n)] = _val;
					}
				}
			}
		}
	}
	if (ans == -1) std::cout << "Impossible\n";
	else {
		a.clear();
		F(m, ans1, ans2, 1, ans);
		std::reverse(a.begin(), a.end());
		for (int x : a) std::cout << x;
		std::cout << '\n';
	}
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	int type, T = 1;
	std::cin >> type >> T;
	while (T--) Main();
	return 0;
}
