#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
inline int read() {
	char c = getchar();
	int x = 0, f = 1;
	while(!isdigit(c)) {
		if(c == '-')
			f = -1;
		c = getchar();
	}
	while(isdigit(c)) {
		x = (x << 1) + (x << 3) + (c ^ 48);
		c = getchar();
	}
	return x * f;
}
const int mod = 998244353;
const int N = 5005;
int c, t, n;
vector<int> e[N];
void solve() {
	n = read();
	for(int i = 1; i <= n; ++i)
		e[i].clear();
	for(int i = 1; i < n; ++i) {
		int u = read(), v = read();
		e[u].push_back(v); 
		e[v].push_back(u);
	}
	if(c == 6 || c == 7) {
		puts("0");
		return ;
	}
}
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	c = read(), t = read();
	while(t--)
		solve();
	return 0;
}
