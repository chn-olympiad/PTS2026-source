#include <bits/stdc++.h>
#define SZ(x) (int)(x).size()
#define ALL(x) (x).begin(), (x).end()
using namespace std;
using ll = long long;
using ull = unsigned long long;
using db = double;

int c, T;
int n, k;
string s, t;
string ans;

bool check(const string& t) {
	if (t.find(s) == string::npos) return false;
	int cnt = 0;
	for (int l = 0; l < SZ(t); l++) {
		for (int r = l; r < SZ(t); r++) {
			bool flg = false;
			for (int i = l, j = 0; i <= r && j < SZ(s); i++, j++) {
				if (t[i] < s[j]) {
					cnt++;
					flg = true;
					break;
				}
				if (t[i] > s[j]) {
					flg = true;
					break;
				}
			}
			if (!flg)
				cnt += r - l + 1 < SZ(s);
		}
	}
	return cnt == k;
}

void dfs() {
	if (SZ(t) > 15) return;
	if (check(t)) {
		if (SZ(t) < SZ(ans)) ans = t;
		return;
	}
	t += "0";
	dfs();
	t.pop_back();
	t += "1";
	dfs();
	t.pop_back();
}

void solve() {
	cin >> n >> k >> s;
	if (c <= 3) {
		ans = "11111111111111111111";
		dfs();
		cout << (SZ(ans) <= 15 ? ans : "Impossible") << "\n";
	}
	else {
		cout << "Impossible\n";
	}	
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false), cin.tie(nullptr);
	cin >> c >> T;
	while (T--) solve();
}
