#include<bits/stdc++.h>
#define int long long
using namespace std;
constexpr int MAXN = 259;
int c, t;
int n, m, a[MAXN], b[MAXN], ax, bx;

void solve() {
	ax = bx = 0;
	scanf("%lld %lld", &n, &m);
	for(int i = 1; i <= n; i++) {
		scanf("%lld", a + i);
		ax ^= a[i];
	}
	for(int i = 1; i <= m; i++) {
		scanf("%lld", b + i);
		bx ^= b[i];
	}
	if(n == m) {
		for(int i = 1; i <= n; i++) {
			if(a[i] != b[i]) {
				printf("No\n");
				return;
			}
		}
		printf("Yes\n");
		return;
	}
//	if(ax == bx) printf("Yes\n");
//	else printf("No\n");
	for(int i = 0; i < (1 << (n - m)); i++) {
		deque<int> q;
		for(int i = 1; i <= n; i++) q.push_back(a[i]);
		for(int j = 0; j < n - m; j++) {
			if((i >> j) & 1) {
				int tmp = q.front(); q.pop_front();
				q.push_back(tmp ^ q.front()); q.pop_front();
			}
			else {
				int tmp = q.back(); q.pop_back();
				q.push_front(tmp ^ q.back()); q.pop_back();
			}
		}
		bool flag = 1;
		for(int i = 1; i <= m; i++) {
			if(b[i] != q.front()) flag = 0;
			q.pop_front();
		}
		if(flag) {
			printf("Yes\n");
			for(int j = 0; j < n - m; j++) {
				if((i >> j) & 1) printf("1 ");
				else printf("2 ");
			}
			printf("\n");
			return;
		}
	}
	printf("No\n");
}
signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	scanf("%lld %lld", &c, &t);
	while(t--) solve();
	return 0;
}
