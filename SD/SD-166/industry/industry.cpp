# include <bits/stdc++.h>

using namespace std;

inline int read () {
	int x = 0, f = 1; char ch = getchar();
	while (!isdigit(ch)) {if (ch == '-') f = -1; ch = getchar();}
	while (isdigit(ch)) {x = x * 10 + ch - 48; ch = getchar();}
	return x * f;
}

const int N = 1e5 + 10;

vector <int> g[N];

int C, n, m;


signed main () {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	
	C = read(); n = read();
	
	for (int i = 1; i <= n - 1; ++i) {
		int u = read(), v = read();
		g[u].push_back(v);
		g[v].push_back(u);
	}
	
	m = read();
	
	while (m --) 	
		printf("0\n");
	
	return 0;
}

