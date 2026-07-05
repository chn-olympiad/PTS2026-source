#include <bits/stdc++.h>

using namespace std;

const int N = 20;
string s, ans;
char t[N];
int C, T, n, k, maxm;

string change(int m) {
	string res = "";
	for (int i = 1; i <= m; i++) res += t[i];
	return res;
}

bool check(int m) {
	string p = change(m);
	bool ok = false;
	for (int i = 0; i <= m - n + 1; i++) ok |= (p.substr(i, n) == s);
	if (!ok) return false;
	int cnt = 0;
	for (int i = 0; i <= m - 1; i++) for (int j = i; j <= m - 1; j++) cnt += (p.substr(i, j - i + 1) < s);
	if (cnt != k) return false;
	return true;
}

void dfs(int x) {
	string now = change(x - 1);
	if (x - 1 >= n && check(x - 1)) return ans = min(ans, now), void();
	if (x > maxm) return;
	t[x] = '0';
	dfs(x + 1);
	t[x] = '1';
	dfs(x + 1);
}

void solveA() {
	cin >> n >> k >> s;
	maxm = 15;
	ans = "2";
	dfs(1);
	cout << (ans == "2" ? "Impossible" : ans) << "\n";
}

void solveB() {
	cin >> n >> k >> s; 
	string t = s;
	int cnt = n * (n + 1) / 2 - 1;
	if (cnt == k) return cout << t << "\n", void();
	if (cnt > k) return cout << "Impossible" << "\n", void();
	int len = n, lft = k - cnt;
	while (lft) {
		int dlt = min(len, n - 2) + 1;
		if (dlt <= lft) {
			t += "0";
			lft -= dlt;
			len++;
		} else {
			t += "10";
			lft--;
			len = 1;
		}
	} 
	cout << t << "\n";
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	cin >> C >> T;
	while (T--) {
		if (C >= 1 && C <= 3) solveA();
		if (C >= 4 && C <= 6) solveB();
	}
	return 0;
}
