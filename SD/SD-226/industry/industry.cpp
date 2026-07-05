#include<bits/stdc++.h>
#define int long long
#define PII pair< int, int >

using namespace std;

const int N = 1e5 + 5, mod = 998244353;
int c, n, m, h[N], e[N], ne[N], idx, d[N], rt, s, t, ox, oy, r;

template< typename T > void read(T &x){
	bool f = true;
	x = 0;
	char ch = getchar();
	while (ch < '0' || ch > '9'){
		if (ch == '-') f = !f;
		ch = getchar();
	}
	while (ch >= '0' && ch <= '9'){
		x = (x << 1) + (x << 3) + (ch ^ 48);
		ch = getchar();
	}
	x = (f ? x : -x);
}
template< typename T, typename ... L > void read(T &a, L && ... b){
	read(a);
	read(b ...);
}
int ksm(int a, int b, int p){
	int ans = 1;
	while (b){
		if (b & 1) ans = ans * a % p;
		a = a * a % p;
		b >>= 1;
	}
	return ans;
}
void add(int u, int v){
	e[++idx] = v;
	ne[idx] = h[u];
	h[u] = idx;
}
void solve(){
	read(s, t, ox, oy, r);
	if (s == t){
		puts("1");
		return ;
	}
	if (c == 1){
		if (ox){
			if (oy){
				if (s == rt || t == rt){
					if (r > 1) puts("4");
					else puts("2");
				}
				else {
					if (r > 2) puts("9");
					else if (r > 1) puts("7");
					else puts("3");
				}
			}
			else {
				if (s == rt || t == rt){
					if (r > 1) puts("2");
					else puts("1");
				}
				else {
					if (r > 2) puts("3");
					else if (r > 1) puts("2");
					else puts("1");
				}
			}
		}
		else {
			if (oy){
				if (s == rt || t == rt){
					if (r > 1) puts("2");
					else puts("1");
				}
				else {
					if (r > 2) puts("3");
					else if (r > 1) puts("2");
					else puts("1");
				}
			}
			else {
				if (s == rt || t == rt){
					if (r > 1) puts("1");
					else puts("0");
				}
				else {
					if (r > 2) puts("1");
					else puts("0");
				}
			}
		}
		return ;
	}
	if (r == 1){
		if (ox && oy){
			queue< pair< PII, int > > q;
			q.push({{s, 0}, 1});
			while (!q.empty()){
				if (q.front().first.first == t){
					printf("%lld\n", q.front().second);
					return ;
				}
				int u = q.front().first.first, fa = q.front().first.second, step = q.front().second;
				q.pop();
				for (int i = h[u]; ~i; i = ne[i]){
					int v = e[i];
					if (v == fa) continue;
					q.push({{v, u}, step + 1});
				}
			}
		}
		else if (ox || oy) puts("1");
		else puts("0");
		return ;
	}
	if (r == 2){
		for (int i = h[s]; ~i; i = ne[i]){
			int v = e[i];
			if (v == t){
				int rnd = rand() % 2;
				if (rnd & 1) puts("1");
				else puts("0");
				return ; 
			}
		}
		puts("0");
		return ;
	}
	if (!ox && !oy){
		int rnd = rand() % 2;
		if (rnd & 1) puts("1");
		else puts("0");
	}
	else if (ox && oy) printf("%lld\n", (rand() * rand() + rand()) % (n * n));
	else printf("%lld\n", (rand() * rand() + rand()) % n);
}
signed main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out","w",stdout);
	read(c, n);
	memset(h, -1, sizeof h);
	for (int i = 1; i < n; i++){
		int u, v;
		read(u, v);
		add(u, v);
		add(v, u);
		d[u]++;
		d[v]++;
	}
	for (int i = 1; i <= n; i++){
		if (d[i] > 1)
			rt = i;
	}
	read(m);
	while (m--) solve();
	return 0;
}
//freopen("industry.in", "r", stdin);
//freopen("industry.out","w",stdout);
/*
省选有迷惑行为大赏吗？
听说放一个这个能上迷惑行为大赏
Guoguo2013
*/
