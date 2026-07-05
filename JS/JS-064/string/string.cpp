#include <bits/stdc++.h>
using namespace std;

#define ll long long

const ll N = 3005;
ll cid, tc, n, k;
string s, t, ans, tmp;

void input() {
	cin >> n >> k >> s;
}

void chk() {
	ll m = (ll)t.size() - 1, ff = 0, cnt = 0;
	for (ll i = 0; i <= m; i++) {
		for (ll j = 1; j <= m - i + 1; j++) {
			string r = t.substr(i, j);
			if (r == s) {
				ff = 1;
			}
			if (r < s) {
				cnt++;
			}
		}
	}
	if (ff && cnt == k) {
		ans = min(ans, t);
	}
}

void dfs(ll u) {
	if (u > 15) {
		return;
	}
	chk();
	t += '0';
	dfs(u + 1);
	t.pop_back();
	t += '1';
	dfs(u + 1);
	t.pop_back();
}

void solve1() {
	t = "";
	ans = "zzzzzzzzzzzzzzzzzzxq!GoodMorning!PleaseGiveMeAC!";
	tmp = ans;
	dfs(1ll);
	if (tmp == ans) {
		cout << "Impossible\n";
	} else {
		cout << ans << "\n";
	}
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> cid >> tc;
	while (tc--) {
		input();
		if (n <= 15) {
			solve1();
		}
	}
	return 0;
}