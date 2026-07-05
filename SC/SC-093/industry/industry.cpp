#include <bits/stdc++.h>
#define int long long
#define inf 1e18
#define mod 1000000007
using namespace std;
const int maxn = 1e4 + 100;
inline int read() {
	int x = 0 , f = 1;
	char ch = getchar();
	while(ch > '9' || ch < '0') {
		if(ch == '-') f = -1;
		ch = getchar();
	}
	while(ch >= '0' && ch <= '9') {
		x = x * 10 + ch - '0';
		ch = getchar();
	}
	return x * f;
}
inline void write(int x) {
	if(x < 0) putchar('-') , x = -x;
	if(x > 9) write(x / 10);
	putchar(x % 10 + '0');
}
inline void writeh(int x) {
	write(x);
	putchar('\n');
}
inline void writek(int x) {
	write(x);
	putchar(' ');
}
int c , n , m , s , T , ox , oy , r;
vector<int> t[maxn] , g[maxn];
inline void dfs(int x , int f) {;
	for(auto v:t[x]) {
		if(v == f) continue;
		dfs(v , x);
		for(auto to:g[v]) g[x].push_back(to);
		g[x].push_back(v);
	}
}
inline int cmp(vector<int> a , vector<int> b) {
	int len1 = a.size() , len2 = b.size();
	for(int i = 0; i < min(len1 , len2); ++i) {
		if(a[i] < b[i]) return 1;
		else if(a[i] > b[i]) return 0;
	}
	return len1 > len2;
}
signed main() {
	freopen("industry.in" , "r" , stdin);
	freopen("industry.out" , "w" , stdout);
	c = read();
	n = read();
	for(int i = 1; i < n; ++i) {
		int u = read() , v = read();
		t[u].push_back(v);
		t[v].push_back(u);
	}
	m = read();
	while(m--) {
		s = read();
		T = read();
		ox = read();
		oy = read();
		r = read();
		for(int i = 1; i <= n; ++i) g[i].clear();
		dfs(s , 0);
		for(int i = 1; i <= n; ++i) sort(g[i].begin() , g[i].end() , greater<int> ());
		int ans = 0;
		for(int i = 1; i <= n; ++i) {
			if(i != T) {
				ans += cmp(g[i] , g[T]);
			}
		}
		if(ans < r) writeh(1);
		else writeh(0);
	}
	return 0;
}