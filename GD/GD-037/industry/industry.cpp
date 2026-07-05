#include <bits/stdc++.h>
using namespace std;
const int _N = 1e5 + 5;
#define pp pop_back
#define pb push_back
#define eb emplace_back
#define sz(x) (int)x.size()
#define bk(x) x.back()
#define all(x) x.begin(), x.end()

char buf[1 << 20], *p1, *p2;
#define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 20, stdin), p1 == p2) ? EOF : *p1++)
void read(int &x) {
	x = 0;
	char ch = gc();
	while (ch < '0' || ch > '9') ch = gc();
	while (ch >= '0' && ch <= '9') x = x * 10 + ch - '0', ch = gc();
} 

int n, m;
int _cid;
vector<int> e[_N];
struct Qry {
	int s, t, ox, oy, r;
	Qry (int _s = 0, int _t = 0, int _ox = 0, int _oy = 0, int _r = 0) :
		s(_s), t(_t), ox(_ox), oy(_oy), r(_r) {}
	void rd() {
		read(s), read(t), read(ox), read(oy), read(r);
	}
} q[_N];


namespace SLV1 {
	const int N = 2005;
	typedef unsigned long long ull;
	const ull base = 987654323;
	
	int f[N][N] = {{0}};
	
	ull hsh(vector<int> &v) {
		ull res = 0;
		for (auto i: v) res = res * base + i;
		return res;
	}
	
	int tot = 0;
	unordered_map<ull, int> mp;
	vector<int> vec[N];
	
	int getid(vector<int> &v) {
		ull h = hsh(v);
		if (mp.count(h)) return mp[h];
		vec[++tot] = v;
		return mp[h] = tot;
	}
	
	int id[N] = {0};	
	
	void add(int x, int pr, vector<int> &v)	{
		v.pb(id[x]);
		for (auto i: e[x])
			if (i != pr)
				add(i, x, v);
	}
	
	void dfs(int x, int pr) {
		vector<int> v;
		for (auto i: e[x])
			if (i != pr) {
				dfs(i, x);
				add(i, x, v);
			}
		sort(all(v));
		id[x] = getid(v);
	}
	
	int rec[N][N] = {{0}};	
	
	bool cmp(int x, int y) {//x > y  
		if (x == y) return false;
		if (~rec[x][y]) return rec[x][y] == 1;
		sort(all(vec[x]), cmp);
		sort(all(vec[y]), cmp); 
		for (int i = 0; i < min(sz(vec[x]), sz(vec[y])); i++)
			if (vec[x][i] != vec[y][i]) {
				bool flg = cmp(vec[x][i], vec[y][i]);
				rec[x][y] = flg ? 1 : 0;
				return flg; 
			}
		if (sz(vec[x]) > sz(vec[y])) return true;
		return false;
	}
		
	void init(int rt) {
		tot = 0;
		mp.clear();	
		for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) rec[i][j] = -1;
		dfs(rt, 0);
	//	int cnt = 0;
		for (int i = 1; i <= n; i++) {
			f[rt][i] = 1;
			for (int j = 1; j <= n; j++) f[rt][i] += cmp(id[j], id[i]);
		//	cerr << f[rt][i] << ",";
		//	if (f[rt][i]== 2)++cnt;
		}
	//	cerr << endl;
	//	cerr << cnt << endl;
//		assert(cnt == 1);
	}

	void slv() {
		for (int i = 1; i <= n; i++) init(i);
		for (int i = 1; i <= m; i++) {
			int x = q[i].s;
			int y = q[i].t;
			int r = q[i].r;
			if (f[x][y] <= r) printf("1\n");
			else printf("0\n");
		}
	}
}

namespace SLV2 {
	const int N = 1e5 + 5;
	
	int rt;
	
	int cal(int x, int y) {
		if (x == rt) {
			if (y == rt) return 1;
			return 2;
		}
		if (y == x) return 1;
		if (y == rt) return 2;
		return 3;
	} 
	vector<int> pth(int x, int y) {
		vector<int> v;
		if (x == y) {
			v.pb(x);
			return v;
		}
		if (x == rt || y == rt) {
			v.pb(x), v.pb(y);
			return v;
		}
		v.pb(x), v.pb(y), v.pb(rt);
		return v;
	}
	
	void slv() {
		rt = 0;
		for (int i = 1; i < n; i++) if (sz(e[i]) > sz(e[rt])) rt = i;
		for (int i = 1; i <= m; i++) {
			int x = q[i].s, y = q[i].t, r = q[i].r;
			vector<int> X, Y;
			X = Y = pth(x, y);
			if (!q[i].ox) X = vector<int>(1, x);
			if (!q[i].oy) Y = vector<int>(1, y);
			int ans = 0;
			for (auto u: X)
				for (auto v: Y)
					ans += (cal(u, v) <= r);
			printf("%d\n", ans);
		}
	}
}

namespace SLV3 {
	const int N = 1e5 + 5;
	
	int p[N][20] = {{0}};
	int lvl[N] = {0};
	
	void dfs(int x, int pr, int lv) {
		lvl[x] = lv, p[x][0] = pr;
		for (int j = 1; j <= 19; j++) p[x][j] = p[p[x][j - 1]][j - 1];
		for (auto i: e[x])
			if (i != pr)
				dfs(i, x, lv + 1);
	}	
	int qryanc(int x, int num) {
		for (int i = 19; i >= 0; i--)
			if (num >> i & 1)
				x = p[x][i];
		return x; 
	}
	int qrylca(int x, int y) {
		if (lvl[x] < lvl[y]) swap(x, y);
		x = qryanc(x, lvl[x] - lvl[y]);
		if (x == y) return x;
		for (int i = 19; i >= 0; i--)
			if (p[x][i] != p[y][i])
				x = p[x][i], y = p[y][i];
		return p[x][0];
	}
	
	void slv() {
		dfs(1, 0, 0);
		for (int i = 1; i <= m; i++) {
			int x = q[i].s, y = q[i].t;
			int ox = q[i].ox, oy = q[i].oy;
			if (!ox && !oy)
				printf("%d\n", (x == y ? 1 : 0));
			else if (ox && oy)
				printf("%d\n", lvl[x] + lvl[y] - 2 * lvl[qrylca(x, y)] + 1);
			else
				printf("1\n");
		}
	}
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	read(_cid);
	read(n);
	for (int i = 1, u, v; i < n; i++) {
		read(u), read(v);
		e[u].pb(v);
		e[v].pb(u); 
	} 
	read(m);
	for (int i = 1; i <= m; i++) q[i].rd();
	if (5 <= _cid && _cid <= 6) 
		SLV1::slv();
	else if (_cid == 1)
		SLV2::slv(); 
	else if (_cid == 2)
		SLV3::slv();
	return 0;
} 
