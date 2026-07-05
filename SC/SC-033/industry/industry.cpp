#include <bits/stdc++.h>
#define fup(i, l, r) for (int i = (l); i <= (r); i++)
#define fdw(i, l, r) for (int i = (l); i >= (r); i--)
using lld = long long;

const int N = 1e5 + 5;
int C, n, m;
int rk[2005][2005];
std::vector<int> to[N];

struct Array {
	int id;
	std::vector<Array> arr;
} vc[N];
int cmp(const Array& a, const Array& b) {
	int p = a.arr.size(), q = b.arr.size();
	fup(i, 0, std::min(p, q) - 1) {
		int c = cmp(vc[a.arr[i].id], vc[b.arr[i].id]);
		if (c != 0) return c;
	}
	return p > q ? 1 : (p == q ? 0 : -1);
}
int siz[N];
void DFS(int u, int f, int rt) {
	Array a;
	a.id = u;
	siz[u] = 1;
	for (int v : to[u]) if (v != f) {
		DFS(v, u, rt);
		siz[u] += siz[v];
		for (Array x : vc[v].arr) a.arr.push_back(x);
		a.arr.push_back(vc[v]);
	}
	vc[u] = a;
	// assert(a.arr.size() == siz[u] - 1);
	std::sort(vc[u].arr.begin(), vc[u].arr.end(), [&](const Array& a, const Array& b) {
		int c = cmp(a, b);
		return c == 1;
	});
	// printf("u = %d\n", u);
	// for (Array b : vc[u].arr) printf("%d ", b.id);
	// puts("");
}
bool find(int u, int f, int tar, std::vector<int>& pth) {
	if (u == tar) {
		pth.push_back(u);
		return true;
	}
	for (int v : to[u]) if (v != f) {
		if (find(v, u, tar, pth)) {
			pth.push_back(u);
			return true;
		}
	}
	return false;
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	scanf("%d%d", &C, &n);
	fup(i, 1, n - 1) {
		int u, v;
		scanf("%d%d", &u, &v);
		to[u].push_back(v);
		to[v].push_back(u);
	}
	fup(u, 1, n) {
		DFS(u, 0, u);
		std::vector<Array> fn;
		fup(i, 1, n) fn.push_back(vc[i]);
		std::sort(fn.begin(), fn.end(), [&](const Array& a, const Array& b) {
			int c = cmp(a, b);
			return c == 1;
		});
		int sz = fn.size();
		int cnt = 0;
		for (int i = 0; i < sz; ) {
			int j = i;
			while (j < sz && cmp(fn[i], fn[j]) == 0) rk[u][fn[j++].id] = cnt + 1;
			i = j;
			cnt++;
		}
		// fup(v, 1, n) printf("%d ", rk[u][v]);
		// puts("");
	}
	scanf("%d", &m);
	fup(i, 1, m) {
		int s, t, ox, oy, r;
		scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
		std::vector<int> X, Y;
		if (!ox && !oy) X = {s}, Y = {t};
		else {
			find(s, 0, t, X);
			if (oy) Y = X;
			else Y = {t};
			if (!ox) X = {s};
		}
		int ans = 0;
		for (int x : X) for (int y : Y) {
			// printf("qry %d %d\n", x, y);
			ans += (rk[x][y] <= r);
		}
		printf("%d\n", ans);
	}
	fclose(stdin), fclose(stdout);
	return 0;
}