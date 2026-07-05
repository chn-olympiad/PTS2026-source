#include <bits/stdc++.h>
int Tc, n, m, s[102400], v[102400], f[4096][4096], siz[102400][2], st[20][102400];
std::array<int, 2> uv[102400];
std::basic_string<int> g[102400];
int calcret(int xe, int xd, int ye, int yd) {
	return f[xe << 1 | xd][ye << 1 | yd];
}
int calc(int xe, int xd, int ye, int yd) {
	int &res = f[xe << 1 | xd][ye << 1 | yd], x = uv[xe][xd], y = uv[ye][yd];
	std::basic_string<int> xs = g[x], ys = g[y];
	xs.erase(std::find(xs.begin(), xs.end(), xe)),
	ys.erase(std::find(ys.begin(), ys.end(), ye)),
	std::sort(xs.begin(), xs.end(), [x](int a, int b) -> bool {
		return calcret(a, x != v[a], b, x != v[b]) > 0;
	}), std::sort(ys.begin(), ys.end(), [y](int a, int b) -> bool {
		return calcret(a, y != v[a], b, y != v[b]) > 0;
	});
	int zx = xs.size(), zy = ys.size(), nz = std::min(zx, zy);
	for(int i = 0; i < nz; i++) {
		int e = calcret(xs[i], x != v[xs[i]], ys[i], y != v[ys[i]]);
		if(e != 0)
			return res = e;
	}
	return res = zx < zy ? -1 : zx > zy;
}
void DFSz(int x, int Fe) {
	siz[Fe][x == v[Fe]] = 1;
	for(int ye : g[x])
		if(ye != Fe)
			DFSz(s[ye] - x, ye),
			siz[Fe][x == v[Fe]] += siz[ye][s[ye] - x == v[ye]];
	siz[Fe][x * 2 <= s[Fe]] = n - siz[Fe][x == v[Fe]];
}
std::vector<int> ede;
int rnk[2048][2048];
void DFSs(int x, int Fe) {
	for(int ye : g[x])
		if(ye != Fe)
			DFSs(s[ye] - x, ye), ede.push_back(ye << 1 | (s[ye] - x == v[ye]));
}
void solve(int x) {
	ede.clear(), DFSs(x, 0);
	std::sort(ede.begin(), ede.end(), [](int a, int b) -> bool {
		return f[a][b] > 0;
	});
	rnk[x][x] = 1;
	for(int i = 0, lst = -1, u; i < ede.size(); i++) {
		u = uv[ede[i] >> 1][ede[i] & 1];
		if(i != 0 && f[ede[i - 1]][ede[i]] == 0)
			rnk[x][u] = lst;
		else
			lst = rnk[x][u] = i + 2;
	}
}
std::vector<int> pth;
bool DFSp(int x, int Fe, int to) {
	if(x == to)
		return true;
	for(int ye : g[x])
		if(ye != Fe) {
			pth.push_back(s[ye] - x);
			if(DFSp(s[ye] - x, ye, to))
				return true;
			pth.pop_back();
		}
	return false;
}
std::vector<int> path(int x, int y) {
	return pth.clear(), pth.push_back(x), DFSp(x, 0, y), pth;
}
void DFSl(int x, int F) {
	s[x] = s[F] + 1, st[0][x] = F;
	for(int y : g[x])
		if(y != F)
			DFSl(y, x);
}
int LCA(int x, int y) {
	if(s[x] < s[y])
		std::swap(x, y);
	for(int i = 18; i >= 0; i--)
		if(s[st[i][x]] >= s[y])
			x = st[i][x];
	if(x == y)
		return x;
	for(int i = 18; i >= 0; i--)
		if(st[i][x] != st[i][y])
			x = st[i][x], y = st[i][y];
	return st[0][x];
}
int dis(int a, int b) {
	int u = LCA(a, b);
	return s[a] + s[b] - s[u] * 2;
}
int main() {
	freopen("industry.in", "rb", stdin);
	freopen("industry.out", "wb", stdout);
	scanf("%d%d", &Tc, &n);
	if(n <= 2000) {
		for(int i = 1, u, v; i < n; i++) {
			scanf("%d%d", &u, &v);
			if(u > v)
				std::swap(u, v);
			g[u] += i, g[v] += i, s[i] = u + v,
			uv[i] = std::array<int, 2> {u, v}, ::v[i] = v;
		}
		DFSz(1, 0);
		std::vector<int> w;
		for(int i = 1; i < n; i++)
			w.emplace_back(i << 1), w.emplace_back(i << 1 | 1);
		std::sort(w.begin(), w.end(), [](int a, int b) -> bool {
			return siz[a >> 1][a & 1] < siz[b >> 1][b & 1];
		});
		for(int i = 0; i <= 2 * n; i++)
			for(int j = 0; j <= 2 * n; j++)
				if(i != j)
					f[i][j] = -6;
		for(int i = 0; i < w.size(); i++)
			for(int j = 0; j <= i; j++)
				calc(w[i] >> 1, w[i] & 1, w[j] >> 1, w[j] & 1),
				calc(w[j] >> 1, w[j] & 1, w[i] >> 1, w[i] & 1);
		for(int i = 1; i <= n; i++)
			solve(i);
		scanf("%d", &m);
		for(int s, t, ox, oy, r; m--; ) {
			scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
			std::vector<int>	pl = ox ? path(s, t) : std::vector<int> {s},
								pr = oy ? path(s, t) : std::vector<int> {t};
			int ans = 0;
			for(int i : pl)
				for(int j : pr)
					ans += rnk[i][j] <= r;
			printf("%d\n", ans);
		}
	} else if(Tc == 1) {
		for(int i = 0, u; i < n * 2 - 2; i++)
			scanf("%d", &u), s[u]++;
		int rt = 0;
		for(int i = 1; i <= n; i++)
			if(s[i] == n - 1)
				rt = i, i = n;
		auto path2 = [rt](int x, int y) -> std::vector<int> {
			if(x == y)
				return std::vector<int> {x};
			if(x != rt && y != rt)
				return std::vector<int> {x, y, rt};
			return std::vector<int> {x, y};
		};
		auto rnk2 = [rt](int x, int y) -> int {
			if(x == rt)
				return y == rt ? 1 : 2;
			else
				return y == x ? 1 : y == rt ? 2 : 3;
		};
		scanf("%d", &m);
		for(int s, t, ox, oy, r; m--; ) {
			scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
			std::vector<int>	pl = ox ? path2(s, t) : std::vector<int> {s},
								pr = oy ? path2(s, t) : std::vector<int> {t};
			int ans = 0;
			for(int i : pl)
				for(int j : pr)
					ans += rnk2(i, j) <= r;
			printf("%d\n", ans);
		}
	} else if(Tc == 2) {
		for(int i = 1, u, v; i < n; i++)
			scanf("%d%d", &u, &v), g[u] += v, g[v] += u;
		DFSl(1, 0);
		for(int i = 1; i <= 18; i++)
			for(int j = 1; j <= n; j++)
				st[i][j] = st[i - 1][st[i - 1][j]];
		scanf("%d", &m);
		for(int s, t, ox, oy, r; m--; ) {
			scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
			if(ox && oy)
				printf("%d\n", dis(s, t) + 1);
			else if(!ox && !oy)
				printf("%d\n", s == t ? 1 : 0);
			else
				printf("%d\n", 1);
		}
	}
	return 0;
}
