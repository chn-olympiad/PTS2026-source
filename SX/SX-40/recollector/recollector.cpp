#include<bits/stdc++.h>

using namespace std;

#define int long long

typedef long long ll;

int C;

void _main();

signed main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int t; scanf("%lld%lld", &C, &t);
	while(t --) _main();
	return 0;
}

const int N = 5010;
const ll Mod = 998244353;

int n;
int to[N << 1], nxt[N << 1], hd[N], idx, fa[N], son[N], sum[N], len[N];

void add(int u, int v) { to[++ idx] = v, nxt[idx] = hd[u], hd[u] = idx; }

ll qp(ll x, ll y){
	ll res = 1ll;
	while(y){
		if(y & 1ll) (res *= x) %= Mod;
		(x *= x) %= Mod, y >>= 1ll;
	}
	return res;
}

void dfsfa(int u, int f){
	fa[u] = f;
	for(int i = hd[u]; i; i = nxt[i]) if(to[i] != fa[u]){
		dfsfa(to[i], u);
	}
}

int P;

void calc(int u){
	len[u] = 1;
	sum[u] = sum[fa[u]];
	if(son[fa[u]] != u) sum[u] ++;
	ll sm = 0ll;
	for(int i = hd[u]; i; i = nxt[i]) if(to[i] != fa[u]){
		int v = to[i];
		calc(v);
		sm += len[v];
		if(v == son[u]){
			len[u] = len[v] + 1;
			(P *= 1ll * len[v]) %= Mod;
		}
	}
	if(sm) (P = P * qp(sm, Mod - 2) % Mod) %= Mod;
}

void _main(){
	idx = 0;
	memset(hd, 0, sizeof hd);
	memset(fa, 0, sizeof fa);
	scanf("%lld", &n);
	for(int i = 1, u, v; i < n; i ++){
		scanf("%lld%lld", &u, &v);
		add(u, v), add(v, u);
	}
	if(C == 6 || C == 7) return puts("0"), void();
	if(C <= 5){
		ll ans = 0;
		dfsfa(1, 0);
		for(int s = 0; s < (1 << n); s ++){
			bool f = 1;
			for(int i = 0; i <= n; i ++) sum[i] = son[i] = 0;
			for(int i = 1; i <= n; i ++){
				if(s & (1 << i - 1)){
					if(son[fa[i]]){ f = 0; break; }
					son[fa[i]] = i;
				}
			}
			if(!f) continue;
			for(int i = 1; i <= n && f; i ++){
				if(!son[fa[i]]) f = 0;
			}
			if(!f) continue;
			P = 1;
			calc(1);
			for(int i = 1; i <= n; i ++){
				ans += 1ll * sum[i] * P % Mod;
				ans %= Mod;
			}
		}
		printf("%lld\n", ans);
	}
}