#include <bits/stdc++.h>

using namespace std;

typedef long long LL;

#define pb push_back

const int N = 260;

int n, m, C, T;
int a[N], b[N], c[N];

int read() {
	int x = 0, f = 1;
	char c = getchar();
	while(c < '0' || c > '9') {
		if(c == '-') f = -1;
		c = getchar();
	}
	while(c >= '0' && c <= '9') {
		x = (x << 3) + (x << 1) + (c - 48);
		c = getchar();
	}
	return x * f;
}

bool check(int s) {
	deque<int> q;
	for(int i = 1; i <= n; ++ i) q.push_back(a[i]);
	for(int j = 0; j < n - m; ++ j) {
		if((s >> j) & 1) {
			int x = q.front(); q.pop_front();
			int y = q.front(); q.pop_front();
			q.push_back(x ^ y);
		} else {
			int x = q.back(); q.pop_back();
			int y = q.back(); q.pop_back();
			q.push_front(x ^ y);
		}
	}
	int y = 0;
	while(!q.empty()) {
		c[++ y] = q.front();
		q.pop_front();
	}
	for(int i = 1; i <= m; ++ i)
		if(b[i] != c[i]) return 0;
	return 1;
}

void solve() {
	n = read();
	m = read();
	for(int i = 1; i <= n; ++ i)
		a[i] = read();
	for(int i = 1; i <= m; ++ i)
		b[i] = read();
	if(C <= 2) {
		for(int i = 0; i < (1 << (n - m)); ++ i)
			if(check(i)) {
				printf("Yes\n");
				for(int j = 0; j < n - m; ++ j)
					if((i >> j) & 1) printf("1 ");
					else printf("2 ");
				printf("\n");
				return ;
			}
		printf("No\n");
		return ;
	}
	if(C == 3) {
		int s = 0;
		for(int i = 1; i <= n; ++ i)
			s ^= a[i];
		if(s == b[1]) {
			printf("Yes\n");
			for(int i = 1; i <= n - m; ++ i)
				printf("1 ");
			printf("\n");
		} else printf("No\n");
		return ;
	}
	if(C <= 6) {
		for(int i = 1; i <= n; ++ i)
			c[i] = c[i - 1] ^ a[i];
		for(int i = 1; i <= n; ++ i)
			for(int j = i; j <= n; ++ j)
				if((c[j] ^ c[i - 1]) == b[1]) {
					vector<int> ans;
					int l = i - 1, r = n - j;
					while(l + r > 1) {
						if(l == 1 && r == 1) break;
						while(l >= 2) { l -= 2; ++ r; ans.pb(1); }
						while(r >= 2) { r -= 2; ++ l; ans.pb(2); }
					}
					if(l && r) continue;
					int pos = (l ? 1 : 0);
					if(pos) r = j - i + 1, l = 0;
					else l = j - i + 1, r = 0;
					while(l + r > 1) {
						if(l == 1 && r == 1) break;
						while(l >= 2) { l -= 2; ++ r; ans.pb(1); }
						while(r >= 2) { r -= 2; ++ l; ans.pb(2); }
					}
					if(l && r) continue;
					if(l) {
						printf("Yes\n");
						for(int x : ans) printf("%d ", x);
						printf("\n");
						return ;
					}
				} else if((c[j] ^ c[i - 1]) == b[2]) {
					vector<int> ans;
					int l = i - 1, r = n - j;
					while(l + r > 1) {
						if(l == 1 && r == 1) break;
						while(l >= 2) { l -= 2; ++ r; ans.pb(1); }
						while(r >= 2) { r -= 2; ++ l; ans.pb(2); }
					}
					if(l && r) continue;
					int pos = (l ? 1 : 0);
					if(pos) r = j - i + 1, l = 0;
					else l = j - i + 1, r = 0;
					while(l + r > 1) {
						if(l == 1 && r == 1) break;
						while(l >= 2) { l -= 2; ++ r; ans.pb(1); }
						while(r >= 2) { r -= 2; ++ l; ans.pb(2); }
					}
					if(l && r) continue;
					if(r) {
						printf("Yes\n");
						for(int x : ans) printf("%d ", x);
						printf("\n");
						return ;
					}
				}
		printf("No\n");
		return ;
	}
	if(C <= 11) {
		for(int i = 4, j = 3; i <= m; ++ i) {
			int now = 0; c[i] = 0;
			while(j + 1 <= n && now != b[i]) {
				++ j; ++ c[i]; now ^= a[j];
			}
			if(now != b[i]) {
				printf("No\n");
				return ;
			}
		}
		vector<int> ans;
		int po = 0;
		for(int i = 1; i <= m; ++ i)
			if(c[i] != 1) { po = i; break; }
		for(int i = m; i > po; -- i) {
			if(c[i] % 2 == 0) {
				for(int j = 1; j <= c[i] / 2; ++ j) ans.pb(2);
				c[i] /= 2;
			} else {
				for(int j = 1; j <= c[i] / 2; ++ j) ans.pb(2);
				if(c[i] <= 3) {
					printf("No\n");
					return ;
				}
				ans.pb(1);
				ans.pb(2);
				c[i] = c[i] / 2 - 1;
			}
		}
		for(int i = po; i <= m; ++ i) {
			int l = 0, r = 0;
			if(i == po) r = c[i];
			else l = c[i];
			while(l + r > 1) {
				if(l == 1 && r == 1) break;
				while(l >= 2) { l -= 2; ++ r; ans.pb(1); }
				while(r >= 2) { r -= 2; ++ l; ans.pb(2); }
			}
			if((l && r) || l) {
				printf("No\n");
				return ;
			}
		}
		printf("Yes\n");
		for(int x : ans) printf("%d ", x);
		printf("\n");
		return ;
	}
	printf("No\n");
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	C = read();
	T = read();
	while(T --) solve();
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/
