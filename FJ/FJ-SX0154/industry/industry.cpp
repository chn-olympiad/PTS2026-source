#include <bits/stdc++.h>
#define ll long long
#define inf 2147483647 //9223372036854775807
using namespace std;

inline int rd() {
	int x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') { if(ch == '-') f = -1; ch = getchar(); }
	while(ch >= '0' && ch <= '9') x = x * 10 + ch - 48, ch = getchar();
	return x * f;
}

int c[2003][2003];
vector <int> e[2003];

void dfs(int x, int fa) {

}
signed main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int c = rd(), n = rd();
	for(int i = 1; i <= n; i++) {
		int u = rd(), v = rd();
		e[u].push_back(v), e[v].push_back(u);
	}
	for(int i = 1; i <= n; i++) dfs(i, 0);
	return 0;
}
/*

g++ industry.cpp -o t -std=gnu++14 -O2 -static -Wall

*/