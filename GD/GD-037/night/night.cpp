#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define pp pop_back
#define eb emplace_back
#define bk(x) x.back()
#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()
 
namespace SLV1 {
	const int N = 255;

	int n, m, a[N] = {0}, b[N] = {0};
	deque<int> q;
	int op[N] = {0};
	
	bool dfs(int k) {
	//	cout << k << endl;
		if (k == m) {
			bool flg = true;
			for (int i = 1; i <= m; i++) flg = flg && q[i - 1] == b[i];
			if (flg) {
				printf("Yes\n");
				for (int i = n; i > m; i--) printf("%d ", op[i]);
				printf("\n"); 		
				return true;
			}
			return false;
		}
		
		op[k] = 1;
		int x = q[0], y = q[1];
		q.pop_front(), q.pop_front();
		q.push_back(x ^ y);
		
	//	cout << x << " and " << y << endl;
		
		if (dfs(k - 1)) return true;
		q.pop_back();
		q.push_front(y), q.push_front(x);
		
		op[k] = 2;
		x = q[k - 2], y = q[k - 1];
		
	//	cout << x << " " << y << endl; 
		
		q.pop_back(), q.pop_back();
		q.push_front(x ^ y);
		if (dfs(k - 1)) return true;
		q.pop_front();
		q.push_back(x), q.push_back(y);
		
		return false;
	}

	void slv() {
		scanf("%d%d", &n, &m);
		int s1 = 0, s2 = 0;
		for (int i = 1; i <= n; i++) scanf("%d", &a[i]), s1 ^= a[i];
		for (int i = 1; i <= m; i++) scanf("%d", &b[i]), s2 ^= b[i];
		if (s1 != s2) {
			printf("No\n");
			return;
		}
		if (m == 1) {
			printf("Yes\n");
			for (int i = 1; i <= n - m; i++) printf("2 ");
			printf("\n");
			return;
		}
		
	//	if (n == 2) return; 
		
		while (!q.empty()) q.pop_front();
		for (int i = 1; i <= n; i++) q.push_back(a[i]);
		if (!dfs(n)) {
			printf("No\n");
		//	exit(0); 
			return;
		}
	}
}

namespace SLV2 {
	const int N = 255;
	const int inf = 0x3f3f3f3f;
	
	int n, m, a[N] = {0}, b[N] = {0};
	int s[N] = {0};
	
	vector<tuple<int, int, int> > e[N][N];
	int f[2][N][N] = {{{0}}};
	tuple<int, int, int> p[2][N][N];

	
	void add(int u, int v, int x, int y, int w) {
		e[x][y].eb(u, v, w);
	}
	
	void bfs(int o) {
		queue<pair<int, int> > q;
		for (int l = 0; l <= n; l++)
			for (int r = 0; r <= n; r++)
				if (f[o][l][r] == 0) 
					q.emplace(l, r);
		while (!q.empty()) {
			int l = q.front().first, r = q.front().second;
			q.pop();
			for (auto it: e[l][r]) {
				int x, y, w;
				tie(x, y, w) = it;
				if (f[o][x][y] > f[o][l][r] + 1) {
					f[o][x][y] = f[o][l][r] + 1;
					p[o][x][y] = make_tuple(l, r, w);
					q.emplace(x, y);
				}
			}
		}
	}	
	
	void init() {
		n = 250;
		for (int l = 0; l <= n; l++) {
			for (int r = 0; r <= n; r++) {
				f[0][l][r] = f[1][l][r] = inf;
				if (l == 0 && r == 1) 
					f[0][l][r] = 0;
				if (r == 0 && l == 1)
					f[1][l][r] = 0;
				if (l >= 2) add(l, r, l - 2, r + 1, 1);
				if (r >= 2) add(l, r, l + 1, r - 2, 2);
			}
		}
		bfs(0);
		bfs(1);
	}
	
	string fnd(int o, int l, int r) {
		if (f[o][l][r] == 0) return "";
		int nl, nr, op;
		tie(nl, nr, op) = p[o][l][r];
		string ans = fnd(o, nl, nr);
		ans = char('0' + op) + ans;
		return ans;
	}
	
	bool chk(int o1, int l1, int r1, int o2, int l2, int r2) {
		if (f[o1][l1][r1] == inf) return false;
		if (f[o2][l2][r2] == inf) return false;
		string ans = "";
		ans += fnd(o1, l1, r1);
		ans += fnd(o2, l2, r2);
		printf("Yes\n");
		for (auto i: ans) printf("%c ", i);
		printf("\n");
		return true;
	}
	
	void slv() {
		scanf("%d%d", &n, &m);
		int s1 = 0, s2 = 0;
		for (int i = 1; i <= n; i++) scanf("%d", &a[i]), s1 ^= a[i], s[i] = s[i - 1] ^ a[i];
		for (int i = 1; i <= m; i++) scanf("%d", &b[i]), s2 ^= b[i];
		if (s1 != s2) {
			printf("No\n");
			return;
		}
		for (int l = 1; l <= n; l++) {
			for (int r = l; r <= n; r++) {
				if ((s[r] ^ s[l - 1]) == b[1]) {
					if (chk(0, l - 1, n - r, 1, r - l + 1, 0)) return;
					if (chk(1, l - 1, n - r, 1, 0, r - l + 1)) return;
				}
				if ((s[r] ^ s[l - 1]) == b[2]) {
					if (chk(0, l - 1, n - r, 0, r - l + 1, 0)) return;
					if (chk(1, l - 1, n - r, 0, 0, r - l + 1)) return;
				}
			}
		}
		printf("No\n");
	}
} 

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int _cid, T;
	scanf("%d%d", &_cid, &T);
	if (4 <= _cid && _cid <= 6) 
		SLV2::init();
	while (T--) {
		if (_cid <= 3) 
			SLV1::slv();
		else if (_cid <= 6) 
			SLV2::slv();
	}
	return 0;
} 
