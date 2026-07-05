#include <stdio.h>
#include <iostream>
#include <vector>

typedef std::vector<int> vi;
constexpr int N = 100010;
int head[N];
int to[N * 2];
int nxt[N * 2];
int fa[N];
int dep[N];

void add(const int i, const int u, const int v)
{
	to[i] = v;
	nxt[i] = head[u];
	head[u] = i;
}

void dfs1(const int i, const int d)
{
	dep[i] = d;
	for (int j = head[i]; j; j = nxt[j]) {
		const int u = to[j];
		if (u == fa[i])
			continue;
		fa[u] = i;
		dfs1(u, d + 1);
	}
}

int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	std::iostream::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	std::cerr.tie(0);
	int c;
	std::cin >> c;
	int n;
	std::cin >> n;
	for (int i = 1; i <= n - 1; ++i) {
		int u;
		std::cin >> u;
		int v;
		std::cin >> v;
		add(i * 2, u, v);
		add(i * 2 + 1, v, u);
	}
	int m;
	std::cin >> m;
	if (c == 1) {
		dfs1(1, 1);
		auto f = [=](){
			for (int i = 1; i <= n; ++i)
				if (nxt[head[i]])
					return i;
			return 1;
		};
		int center = f();
		while (m--) {
			int s;
			std::cin >> s;
			int t;
			std::cin >> t;
			int ox;
			std::cin >> ox;
			int oy;
			std::cin >> oy;
			int r;
			std::cin >> r;
			vi path;
//			vi vs;
//			vi vt;
			if (ox || oy) {
				int a = s;
				int b = t;
				while (a != b) {
					if (dep[a] > dep[b]) {
						path.push_back(a);
						a = fa[a];
					} else {
						path.push_back(b);
						b = fa[b];
					}
				}
				path.push_back(a);
			}
			int ans = 0;
			for (const int x:(ox == 0? vi(1, s): path)) {
				for (const int y:(oy == 0? vi(1, t): path)) {
					int rk;
					if (x == center) {
						rk = (y == center? 1: 2);
					} else {
						if (y == center)
							rk = 2;
						else
							rk = (y == x? 1: 3);
					}
					if (rk <= r)
						++ans;
				}
			}
			std::cout << ans << '\n';
		}
	}
	return 0;
}

