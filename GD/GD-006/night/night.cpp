#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 1005;bool ans;
int tid, t, n, m, _c, a[N], b[N], _p[N], op[N];
void dfs(int l, int r){
	if (ans) return;
	if (r - l < m){
		for (int i = 1;i <= m;i ++) if (a[l + i - 1] != b[i]) return;
		for (int i = 1;i <= n - m;i ++) op[i] = _p[i];
		ans = 1;return;
	}int la = a[l] ^ a[l + 1], ra = a[r - 1] ^ a[r];
	_p[++ _c] = 1, swap(la, a[r + 1]), dfs(l + 2, r + 1), swap(la, a[r + 1]), _c --;
	_p[++ _c] = 2, swap(ra, a[l - 1]), dfs(l - 1, r - 2), swap(ra, a[l - 1]), _c --;
}
int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	cin >> tid >> t;
	while (t --){cin >> n >> m, ans = 0;
		for (int i = 1;i <= n;i ++) cin >> a[i];
		for (int i = 1;i <= m;i ++) cin >> b[i];
		if (n - m <= 16){
			for (int i = 1;i <= n;i ++) swap(a[i], a[i + n]);
			dfs(n + 1, n + n), cout << (ans ? "Yes\n" : "No\n");
			if (ans) for (int i = 1;i <= n - m;i ++) cout << op[i] << " \n"[i == n - m];
			if (ans && n == m) cout << '\n';continue;
		}
		if (m == 1){int xr = 0;
			for (int i = 1;i <= n;i ++) xr ^= a[i];
			if (xr != b[1]) cout << "No\n";
			else {cout << "Yes\n";
				for (int i = 1;i < n;i ++) cout << 1 << " \n"[i == n - 1];
				if (n == 1) cout << '\n';
			}continue;
		}
	}
}