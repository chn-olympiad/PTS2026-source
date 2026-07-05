#include <bits/stdc++.h>
#define il inline

using namespace std;
const int N = 2e5 + 5;
const int Inf = 2e9;
template <typename T> il void chkmin(int &x, int y) {x = min(x, y);}
template <typename T> il void chkmax(int &x, int y) {x = max(x, y);}
bool Beg;
namespace My_Space {
struct IO {
	static const int Size = (1 << 21);
	char buf[Size], *p1, *p2; int st[105], Top;
	~IO() {clear();}
	il void clear() {fwrite(buf, 1, Top, stdout); Top = 0;}
	il char gc() {return p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, Size, stdin), p1 == p2) ? EOF : *p1++;}
	il void pc(const char c) {(Top == Size) && (clear(), 0); buf[Top++] = c;}
	il IO &operator >> (char &c) {while(c = gc(), isspace(c)); return *this;}
	template <typename T> il IO &operator >> (T &x) {
		x = 0; bool f = 0; char c = gc();
		while(!isdigit(c)) {if(c == '-') f = 1; c = gc();}
		while(isdigit(c)) x = (x << 1) + (x << 3) + (c ^ 48), c = gc();
		f ? x = -x : 0;
		return *this;
	}
	il IO &operator << (const char c) {pc(c); return *this;}
	template <typename T> il IO &operator << (T x) {
		if(x < 0) pc('-'), x = -x;
		do st[++st[0]] = x % 10, x /= 10; while(x);
		while(st[0]) pc('0' + st[st[0]--]);
		return *this;
	}
	il IO &operator << (const char *s) {for(int i = 0; s[i]; i++) pc(s[i]); return *this;}
}fin, fout;

int C;
int n, m;
int head[N], edgenum;
struct node {
	int nxt, to;
}edge[N << 1];
il void add(int u, int v) {
	edge[++edgenum] = {head[u], v}; head[u] = edgenum;
	edge[++edgenum] = {head[v], u}; head[v] = edgenum;
}

int deg[N];

namespace S1 {
	int rt = 0;
	vector <int> A, B;
	il void main() {
		fin >> m;
		for(int i = 1; i <= n; i++) {
			if(deg[i] == n - 1) rt = i;
		}
		while(m--) {
			int s, t, ox, oy, r;
			fin >> s >> t >> ox >> oy >> r;
			A.clear(), B.clear();
			if(ox == 0 || s == t) A.push_back(s);
			else {
				A.push_back(s), A.push_back(t);
				if(s != rt && t != rt) A.push_back(rt);
			}
			if(oy == 0 || s == t) B.push_back(t);
			else {
				B.push_back(s), B.push_back(t);
				if(s != rt && t != rt) B.push_back(rt);
			}
			int ans = 0;
			for(auto x : A) {
				for(auto y : B) {
					int ret = 0;
					if(x == rt) {
						if(y == rt) ret = 1;
						else ret = 2;
					}
					else {
						if(y == x) ret = 1;
						else if(y == rt) ret = 2;
						else ret = 3;
					}
					ans += (ret <= r);
				}
			}
			fout << ans << '\n';
		}
	}
}

namespace S2 {
	int mx[19][N], dep[N], dfn[N], idx;
	il int get(int x, int y) {return dfn[x] < dfn[y] ? x : y;}
	il void dfs(int x, int fth) {
		dep[x] = dep[fth] + 1;
		mx[0][dfn[x] = ++idx] = fth;
		for(int i = head[x]; i; i = edge[i].nxt) {
			int to = edge[i].to;
			if(to == fth) continue;
			dfs(to, x);
		}
	}
	il int lca(int u, int v) {
		if(u == v) return u;
		if((u = dfn[u]) > (v = dfn[v])) swap(u, v);
		u++; int k = __lg(v - u + 1);
		return get(mx[k][u], mx[k][v - (1 << k) + 1]); 
	}
	il int dis(int x, int y) {return dep[x] + dep[y] - 2 * dep[lca(x, y)];}
	il void main() {
		dfs(1, 0);
		for(int i = 1; i <= 18; i++) {
			for(int j = 1; j + (1 << i) - 1 <= n; j++) {
				mx[i][j] = get(mx[i - 1][j], mx[i - 1][j + (1 << i - 1)]);
			}
		}
		fin >> m;
		while(m--) {
			int s, t, ox, oy, r;
			fin >> s >> t >> ox >> oy >> r;
			if(ox == 0 && oy == 0) fout << (s == t ? 1 : 0) << '\n';
			else if(ox == 1 && oy == 0) fout << 1 << '\n';
			else if(ox == 0 && oy == 1) fout << 1 << '\n';
			else fout << dis(s, t) + 1 << '\n';
		}	
	}
}

namespace S3 {
	#define vi vector<int>
	vi son[N];
	il int comp(int x, int y) {
		int p = son[x].size(), q = son[y].size();
		for(int i = 0; i < min(p, q); i++) {
			int c = comp(son[x][i], son[y][i]);
			if(c == 0) continue;
			return c;
		}
		if(p > q) return 1;
		else if(p < q) return -1;
		else return 0;
	}
	il int cmp(int x, int y) {return comp(x, y) >= 0;}
	il void getson(int x, int fth, int rt) {
		son[rt].push_back(x);
		for(int i = head[x]; i; i = edge[i].nxt) {
			int to = edge[i].to;
			if(to == fth) continue;
			getson(to, x, rt);
		}
	}
	il void dfs(int x, int fth) {
		for(int i = head[x]; i; i = edge[i].nxt) {
			int to = edge[i].to;
			if(to == fth) continue;
			dfs(to, x);
		}
		son[x].clear();
		for(int i = head[x]; i; i = edge[i].nxt) {
			int to = edge[i].to;
			if(to == fth) continue;
			getson(to, x, x);
		}
		sort(son[x].begin(), son[x].end(), cmp);
	}
	il void main() {
		fin >> m;
		while(m--) {
			int s, t, ox, oy, r;
			fin >> s >> t >> ox >> oy >> r;
			dfs(s, 0);
			int res = 1;
			for(int i = 1; i <= n; i++) if(comp(i, t) == 1) res++;
			if(res <= r) fout << "1\n";
			else fout << "0\n";
		}
	}
}

il void main() {
	fin >> C >> n;
	for(int i = 1; i < n; i++) {
		int u, v; fin >> u >> v;
		add(u, v);
		deg[u]++, deg[v]++;
	}
	if(C == 1) S1::main();
	if(C == 2) S2::main();
	if(5 <= C && C <= 6) S3::main();
}
}
il void File() {freopen("industry.in", "r", stdin); freopen("industry.out", "w", stdout);}
bool End;
il void Usd() {cerr << (&Beg - &End) / 1024.0 / 1024.0 << "MB " << (double)clock() * 1000.0 / CLOCKS_PER_SEC << "ms\n";}
int main() {
	File();
	My_Space::main();
	Usd();
	return 0;
}
