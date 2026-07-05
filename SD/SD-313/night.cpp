#include <bits/stdc++.h>
using namespace std;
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
const int N = 255;
int c, t, b[N], n, m, ans[N], a[N][N];
bool tag;
void dfs(int now) {
	if(tag) return ;
	if(now > n - m) {
		bool flag = 1;
		for(int i = 1; i <= m; ++i) {
			if(a[now - 1][i] != b[i])
				flag = 0;
		}
		if(flag) {
			tag = 1;
			cout << "Yes\n";
			for(int i = 1; i <= n - m; ++i)
				cout << ans[i] << ' ';
			cout << '\n';
		}
		return ;
	}
	ans[now] = 1;
	for(int i = 3; i <= n - now + 1; ++i) 
		a[now][i - 2] = a[now - 1][i];
	a[now][n - now] = (a[now - 1][1] ^ a[now - 1][2]);
	dfs(now + 1);
	ans[now] = 2;
	for(int i = 1; i <= n - now - 1; ++i)
		a[now][i + 1] = a[now - 1][i];
	a[now][1] = (a[now - 1][n - now] ^ a[now - 1][n - now + 1]);
	dfs(now + 1);
}
void solve() {
	int sum = 0;
	tag = 0;
	n = read(), m = read();
	for(int i = 1; i <= n; ++i) {
		int x = read();
		sum ^= x;
		a[0][i] = x;
	}
	for(int i = 1; i <= m; ++i)
		b[i] = read();
	if(c >= 1 && c <= 2) {
		dfs(1);
		if(!tag)
			puts("No");		
	}
	if(c == 3) {
		if(sum == b[1]) {
			puts("Yes");
			for(int i = 1; i <= n - m; ++i)
				cout << 1 << ' ';
			cout << '\n';
		}
		else
			puts("No");
	}
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	c = read(), t = read();
	while(t--)
		solve();
	return 0;
}
