// SN-0018 高新一中 柏鹭鸣 BLM billtun ^_^ 
#include <bits/stdc++.h>
#define Maxn 755

using namespace std;

int subid, T, n, m, l, r, fl = 0;
int a[Maxn], e[Maxn], b[Maxn];
int t[Maxn], res[Maxn];

void Check() {
	for (int i = 1; i <= n; i ++) {
		b[n + i] = a[i];
	} l = n + 1, r = n + n;
	
//	t[1] = 1, t[2] = 1;
	
	for (int i = 1; i <= n - m; i ++) {
		if (t[i] == 1) {
			b[++ r] = (b[l] ^ b[l + 1]);
			l += 2;
		} else {
			b[-- l] = (b[r] ^ b[r - 1]);
			r -= 2;
		}
	}
	
	for (int i = 1; i <= m; i ++) {
		if (b[l + i - 1] != e[i]) {
			return ;
		}
	}
	
	for (int i = 1; i <= n - m; i ++) {
		res[i] = t[i];
	} fl = 1;
}

void dfs(int x) {
	if (x == (n - m) + 1) {
		Check();
		return ;
	}
	
	t[x] = 1, dfs(x + 1);
	if (fl) { return ; }
	t[x] = 2, dfs(x + 1);
}

void Main() {
	cin >> n >> m, fl = 0;
	for (int i = 1; i <= n; i ++) {
		cin >> a[i];
	} for (int i = 1; i <= m; i ++) {
		cin >> e[i];
	} dfs(1);
	if (!fl) {
		cout << "No\n";
	} else {
		cout << "Yes\n";
		for (int i = 1; i <= n - m; i ++) {
			cout << res[i] << " ";
		} cout << "\n";
	}
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	
	ios::sync_with_stdio(false);
	cin.tie(0); cin >> subid >> T;
	while (T --) { Main(); }
	return 0;
}
