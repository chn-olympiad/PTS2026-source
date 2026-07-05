#include <bits/stdc++.h>
using namespace std;
#define pp pop_back
#define pb push_back
#define eb emplace_back
#define bk(x) x.back()
#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()
#define debug(x) cout << #x << "=" << x << endl

void _NO() {
	printf("Impossible\n");
}

namespace SLV1 {
	const int N = 25;
	
	int n, k;
	string s;
	set<string> rec;
	
	bool chk(string t) {
		int ans = 0;
		for (int l = 0; l < sz(t); l++) 
			for (int r = l; r < sz(t); r++)	{
				if (t.substr(l, r - l + 1) < s)
					ans++;
				else
					break;
			}
		return ans == k;
	} 
	
	void slv() {
		cin >> n >> k;
		cin >> s;
		rec.clear();
		for (int len = sz(s); len <= 15; len++) {
			for (int l = 0; l <= len - sz(s); l++) {
				int r = len - sz(s) - l;
				for (int S = 0; S < (1 << l); S++)
					for (int T = 0; T < (1 << r); T++) {
						string str = "";
						for (int i = 0; i < l; i++) str += char((S >> i & 1) + '0');
						str += s;
						for (int i = 0; i < r; i++) str += char((T >> i & 1) + '0');
						if (rec.find(str) != rec.end())	continue;
						if (chk(str)) {
							printf("%s\n", str.c_str());
							return;
						}
					}
			}
		}
		_NO();
	}
}

namespace SLV2 {
	const int N = 52;
	const int M = 2003;
	const int inf = 0x3f3f3f3f;
	
	int n, m;
	string s;
	
	
	int eval(string t) {
		int ans = 0;
		for (int l = 0; l < sz(t); l++) 
			for (int r = l; r < sz(t); r++)	{
				if (t.substr(l, r - l + 1) < s)
					ans++;
				else
					break;
			}
		return ans;
	} 
	
	int f[N][N][M] = {{{0}}};
	tuple<int, int, int, int> p[N][N][M];
	queue<tuple<int, int, int> > q;
	
	void upd(int l, int r, int c, int nl, int nr, int nc, int op, int d) {
		if (c > m) return;
		if (f[l][r][c] <= d) return;
		f[l][r][c] = d;
		p[l][r][c] = make_tuple(nl, nr, nc, op);
		q.emplace(l, r, c);
	}
	
	void bfs() {
		if (n == 1) {
			if (m == 0) {
				printf("0\n");
			}
			else {
				_NO();
			}
			return;
		}
		
		
		for (int i = 0; i < n - 1; i++)
			for (int j = 0; j < n - 1; j++)
				for (int k = 0; k <= m; k++)	
					f[i][j][k] = inf;
		while (!q.empty()) q.pop();
		int res = eval(s);
		
	//	debug(res);
		
		if (res > m) 
			return _NO();
		q.emplace(n - 2, n - 2, res);
		f[n - 2][n - 2][res] = 0;
		while (!q.empty()) {
			int l, r, c;
			tie(l, r, c) = q.front();
			q.pop();
			
		//	printf("[%d, %d, %d] = %d\n", l, r, c, f[l][r][c]);
			
			if (c == m) {
				string sl = "", sr = "";
				while (l != n - 1 && r != n - 1 && c != res) {
					int nl, nr, nc, op;
					tie(nl, nr, nc, op) = p[l][r][c];
					if (op <= 1) sl += char(op + '0');
					else sr += char(op - 2 + '0');
					l = nl, r = nr, c = nc;
				}
				reverse(all(sr));
				string ans = sl + s + sr;
				printf("%s\n", ans.c_str());
				return;
			}
			int nl, nr, nc;
			
			nl = min(l + 1, n - 2), nr = r, nc = c + l + 1;
			upd(nl, nr, nc, l, r, c, 0, f[l][r][c] + 1);
			
			nl = 0, nr = r, nc = c;
			upd(nl, nr, nc, l, r, c, 1, f[l][r][c] + 1);
			
			nl = l, nr = min(r + 1, n - 2), nc = c + r + 1;
			upd(nl, nr, nc, l, r, c, 2, f[l][r][c] + 1);
			
			nl = l, nr = 0, nc = c;
			upd(nl, nr, nc, l, r, c, 3, f[l][r][c] + 1);
		}
		return _NO(); 
	}
		
	void slv() {
		cin >> n >> m;
		cin >> s;
		bfs();
	//	exit(0); 
	}
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int _cid, T;
	scanf("%d%d", &_cid, &T);
	while (T--) {
		if (_cid <= 3) 
			SLV1::slv();
		else if (_cid <= 6)
			SLV2::slv();
	}
	return 0;
} 
