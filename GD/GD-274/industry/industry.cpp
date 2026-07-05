#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cstring>
#include<vector>
#include<queue>
using namespace std;
#define fi first
#define se second
#define int long long
inline int read() {
	int a = 0, b = 1; char c = getchar();
	while(c < '0' || c > '9') b = ((c == '-') ? -b : b), c = getchar();
	while(c >= '0' && c <= '9') a = (a << 3) + (a << 1) + (c - '0'), c = getchar();
	return a * b;
}
int C, n, m, X;
vector<int> e[100010];
int cal(int u, int v, int r) {
	if(u && v) {
		return r >= 1;
	}
	else if((u && !v) || (!u && v)) {
		return r >= 2;
	}
	else {
		return r >= 3;
	}
	
}
signed main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	C = read(), n = read();
	for(int i = 1, u, v; i < n; i++) {
		u = read(), v = read();
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for(int i = 1; i <= n; i++) {
		if(e[i].size() > 1) X = i;
	}
	m = read();
	while(m--) {
		int s = read(), t = read(), ox = read(), oy = read(), r = read();
		if(s == t) {printf("%lld\n", cal(s == X, t == X, r)); continue;}
		if(ox) {
			if(oy) {
				if(s != X && t != X) {
					printf("%lld\n", cal(0, 0, r) * 2 + cal(1, 0, r) * 4 + 3); continue;
				}
				else {
					printf("%lld\n", cal(1, 0, r) * 2 + 2); continue;
				}
			}
			else {
				if(s != X && t != X) {
					printf("%lld\n", cal(0, 0, r) + cal(1, 0, r) + 1); continue;
				}
				else {
					printf("%lld\n", cal(1, 0, r) + 1); continue;
				}
			}
		}
		else {
			if(oy) {
				if(s != X && t != X) {
					printf("%lld\n", cal(0, 0, r) + cal(1, 0, r) + 1); continue;
				}
				else {
					printf("%lld\n", cal(1, 0, r) + 1); continue;
				}
			}
			else {
				if(s != X && t != X) {
					printf("%lld\n", cal(0, 0, r)); continue;
				}
				else {
					printf("%lld\n", cal(1, 0, r)); continue;
				}
			}
		}
	}
}
