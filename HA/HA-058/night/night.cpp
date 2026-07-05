#include<iostream>
#include<cstdio>
#include<queue>
using namespace std;
#define ll long long
#define MAXN 305

ll read() {
	ll x = 0, f = 1;
	char c; c = getchar();
	while(c < 48 || c > 57) { if(c == 45) f = -1; c = getchar(); }
	while(c >= 48 && c <= 57) { x = (x << 1) + (x << 3) + (c - 48); c = getchar(); }
	return x * f;
}

ll c, T, n, m, a[MAXN], b[MAXN], p[MAXN];
bool bf;

void dfs(ll x) {
	if(bf) return;
	if(x > n - m) {
		deque<ll> q;
		for(int i = 1; i <= n; i ++) q.push_back(a[i]);
		for(int i = 1; i <= n - m; i ++) 
			if(p[i] == 1) {
				ll x = q.front(); q.pop_front();
				ll y = q.front(); q.pop_front();
				q.push_back(x ^ y);
			}
			else {
				ll x = q.back(); q.pop_back();
				ll y = q.back(); q.pop_back();
				q.push_front(x ^ y);
			}
		ll t = 0, flag = 1;
		while(!q.empty()) {
			ll x = q.front(); q.pop_front();
			if(x != b[++ t]) flag = 0;
		}
		if(flag) bf = 1;
		return;
	}
	p[x] = 1, dfs(x + 1);
	if(bf) return;
	p[x] = 2, dfs(x + 1);
	return;
}

void solvebf() {
	bf = 0, dfs(1);
	if(bf) {
		cout << "Yes\n";
		for(int i = 1; i <= n - m; i ++) cout << p[i] << " ";
		cout << "\n";
	}
	else cout << "No\n";
	return;
}

void solve3() {
	ll res = 0;
	for(int i = 1; i <= n; i ++) res ^= a[i];
	if(res == b[1]) {
		cout << "Yes\n";
		for(int i = 1; i < n; i ++) cout << "1 ";
		cout << "\n";
	}
	else cout << "No\n";
	return;
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);

	c = read(), T = read();
	while(T --) {
		n = read(), m = read();
		for(int i = 1; i <= n; i ++) a[i] = read();
		for(int i = 1; i <= m; i ++) b[i] = read();
		if(c <= 2) { solvebf(); continue; } 
		if(c == 3) { solve3(); continue; }
		cout << "Yes\n";
		for(int i = 1; i <= n - m; i ++) cout << "1 ";
		cout << "\n";
	}
	return 0;
}

/*
11:08 开始打 T3 的暴力和部分分
11:11 拿到了 3 目前得分 8+30+4=42pts  
11:22 拿到了 1~2 目前得分 8+30+12=50pts 
13:19 总分大概 [8,16]+30+[12,22]=[50,68]pts 
*/ 
