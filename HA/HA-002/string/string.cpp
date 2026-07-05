// string

#include <bits/stdc++.h>

using namespace std;

const int N = 210;

int n, k;
char S[N];
string s, t, ans;

bool dfs(int x) {
	if (ans.size() && x - 1 >= ans.size()) return false;
	bool ok = false;
	for (int i = 0; i + n - 1 < x && !ok; i++) 
		ok |= t.substr(i, n) == s;
	if (ok) {
		int cnt = 0;
		for (int i = 0; i < x; i++)
			for (int j = i; j < x; j++)
				cnt += t.substr(i, j - i + 1) < s;
		if (cnt == k) {
			if (ans.empty() ||  - 1 < ans.size()) ans = t;
			return true;
		}
	}
	if (x == 15)
		return false;
	bool res; 
	t.push_back('0');
	res |= dfs(x + 1);
	t.pop_back(); 
	t.push_back('1');
	res |= dfs(x + 1);
	t.pop_back();
	return res;
}

void solve() {
	scanf("%d%d%s", &n, &k, S);
	s = S; ans.clear();
	if (n <= 15) {
		if (!dfs(0))
			printf("Impossible\n");
		else
			printf("%s\n", ans.c_str());
		return;
	}
	for (int i = 0; i < n; i++)
		for (int j = 0; j < n; j++)
			k -= s.substr(i, j - i + 1) < s;
	if (k < 0 || (k && n == 1 && s[0] == '0')) {
		printf("Impossible\n");
		return;
	} 
	if (k == 0) {
		printf("%s\n", S);
		return;
	}
	bool pianfen = true;
	for (int i = 0; i < n; i++) if (s[i] == '1') pianfen = false;
	if (pianfen) {
		printf("%s", S);
		for (int i = 1; i <= k; i++) printf("10");
		printf("\n");
		return;
	}
	printf("Impossible\n");
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int exam, test;
	scanf("%d%d", &exam, &test);
	for (; test--; )
		solve();
	return 0;
}
