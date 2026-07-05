#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn = 2000 + 5;

int n, m, k, q, t, c;
string s, s1;

bool check() {
	bool hass = 0;
	int cnt = 0;
	for (int l = 0; l < s1.length(); ++l) {
		for (int r = l; r < s1.length(); ++r) {
			string s2 = s1.substr(l, r - l + 1);
			if (s2 < s) ++cnt;
			else if (s2 == s) hass = 1;
		}
	}
	return hass && cnt == k;
}

void solve1() {
	for (int len = n; len <= 15; ++len) {
		for (int k = 0; k < (1 << len); ++k) {
			s1.clear();
			for (int i = 0; i < len; ++i) {
				s1 += ((k >> i) & 1) ? "1" : "0";
			}
			if (check()) {
				cout << s1 << '\n';
				return;
			}
		}
	}
	cout << "Impossible\n";
}

int calc(int x) {
	return x * (x + 1) / 2;
}

int w[maxn];
int f[maxn][maxn];
pair<int, int> pre[maxn][maxn];

void update(int i, int j, int i1, int j1, int plus) {
	if (f[i][j] > f[i1][j1] + plus) {
		f[i][j] = f[i1][j1] + plus;
		pre[i][j] = {i1, j1};
	}
}

void solve2() {
	int len = s.length();
	for (int i = 1; i < len; ++i) w[i] = i * (i + 1) / 2;
	for (int i = len; i <= 2000; ++i) w[i] = w[i - 1] + len - 1;
	if (k < w[len]) {
		cout << "Impossible\n";
		return;
	}
	memset(f, 0x3f, sizeof(f));
	f[0][0] = 0;
	for (int i = 1; i <= 2000; ++i) {
		for (int j = 0; j <= k; ++j)
			update(i, j, i - 1, j, 0);
		for (int j = w[i]; j <= k; ++j)
			update(i, j, i, j - w[i], i + 1);
	}
	int len1 = len;
	for (int i = len1 + 1; i <= 2000; ++i) {
		if (w[i] > k) break;
		if (i + f[2000][k - w[i]] < len1 + f[50][k - w[len1]]) len1 = i;
	}
	for (int i = 0; i < len1; ++i) cout << '0';
	for (pair<int, int> p = {2000, k - w[len1]}; p.first;) {
		pair<int, int> prev = pre[p.first][p.second];
		if (p.first == prev.first) {
			cout << '1';
			for (int i = 0; i < p.first; ++i) cout << '0';
		}
		p = prev;
	}
	cout << '\n';
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr); cout.tie(nullptr);
	
	cin >> c >> t;
	while (t--) {
		cin >> n >> k >> s;
		if (c <= 3) {
			solve1();
		} else if (c <= 6) {
			solve2();
		} else {
			cout << "Impossible\n";
		}
	}
	
	cout.flush();
	fclose(stdin); fclose(stdout);
	return 0;
}
// 12:55 end
