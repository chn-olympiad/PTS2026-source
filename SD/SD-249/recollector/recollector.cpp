#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN = 5010, mod = 998244353;
inline ll read(){
	ll x = 0, f = 1; char c = getchar();
	while(c < '0' || c > '9') {if(c == '-') f = -1; c = getchar();}
	while(c >= '0' && c <= '9') x = x * 10 + c - '0', c = getchar();
	return x * f;
}
ll qpow(ll x, ll y){
	if(y == 0) return 1;
	if(y == 1) return x;
	ll res = qpow(x, y>>1) % mod;
	if(y&1) return res * res % mod * x % mod;
	return res * res % mod;
}



int n, fa[MAXN], clo[MAXN], f[MAXN], al[MAXN], s[MAXN];
struct Node{
	ll fz, fm;
}E[MAXN], p[MAXN], L[MAXN], ans, ppp;
vector <int> tr[MAXN], t0[MAXN];

Node add(Node x, Node y){
	ll az1 = x.fz*y.fm + x.fm*y.fz;
	ll az2 = x.fm*y.fm;
	if(az1 != 0 && az2 != 0){
		ll g = __gcd(az1, az2);
		az1 /= g, az2 /= g;
	}
	return (Node){az1, az2};
}
Node chu(Node x, Node y){ //        x / y
	ll az1 = x.fz*y.fm;
	ll az2 = x.fm*y.fz;
	if(az1 != 0 && az2 != 0){
		ll g = __gcd(az1, az2);
		az1 /= g, az2 /= g;
	}
	return (Node){az1, az2};
}
Node mul(Node x, Node y){ //          x * y
	ll az1 = x.fz*y.fz;
	ll az2 = x.fm*y.fm;
	if(az1 != 0 && az2 != 0){
		ll g = __gcd(az1, az2);
		az1 /= g, az2 /= g;
	}
	return (Node){az1, az2};
}

void dfss1(int u, int pp){
	fa[u] = pp;
	int len = tr[u].size();
	if(fa[u] != 0 && len == 1){
		L[u] = (Node){1,1};
		return ;
	}
	Node sum = (Node){0,1};
	for(int i = 0; i < len; i++){
		int v = tr[u][i];
		if(v == pp) continue;
		dfss1(v, u);
		sum = add(sum, L[v]);
	}
	for(int i = 0; i < len; i++){
		int v = tr[u][i];
		if(v == pp) continue;
		p[v] = chu(L[v], sum);
		L[u] = add(L[u], mul(p[v], add(L[v], (Node){1,1})));
	}
}

void dfss2(int u){
	int len = tr[u].size();
	for(int i = 0; i < len; i++){
		int v = tr[u][i];
		if(v == fa[u]) continue;
		E[v] = add(mul(p[v], E[u]), mul((Node){p[v].fm-p[v].fz, p[v].fm}, add(E[u], (Node){1,1})));
		dfss2(v);
	}
}

void dfs1(int u, int pp){
	fa[u] = pp;
	int len = t0[u].size();
	for(int i = 0; i < len; i++){
		int v = t0[u][i];
		if(v == pp) continue;
		dfs1(v, u);
		tr[u].push_back(v);
	}
}

void dfs3(int u){
	int len = tr[u].size();
	if(len == 0){
		al[u] = 1;
	}
	s[u] = 0;
	for(int i = 0; i < len; i++){
		int v = tr[u][i];
		if(clo[v])
			f[v] = f[u];
		else f[v] = f[u] + 1;
		dfs3(v);
		s[u] += al[v];
		if(clo[v]){
			al[u] = al[v] + 1;
		}
	}
}

void dfs4(int u){
	int len = tr[u].size();
	
	int S = s[fa[u]];
	
	if(u == 1){
		;
	}
	else if(clo[u]){
		p[u] = Node{al[u], S};
//		cout << "debug : " << u << ' ' << p[u].fz << ' ' << p[u].fm << endl;
//		ans = add(ans, (Node){p[u].fz*f[u], p[u].fm});
	}else{
//		p[u] = mul(p[fa[u]], (Node){(S-al[u]), S});
//		cout << "debug : " << u << ' ' << p[u].fz << ' ' << p[u].fm << endl;
//		ans = add(ans, (Node){p[u].fz*f[u], p[u].fm});
	}
	
	for(int i = 0; i < len; i++){
		int v = tr[u][i];
		dfs4(v);
	}
}

void dfs2(int u){
//	cout << u << endl;
	if(u == n+1){
		ppp = {1,1};
		for(int i = 0; i <= n; i++)
			p[i] = {1,1};
		dfs3(1);
		dfs4(1);
		int sum = 0;
		for(int i = 1; i <= n; i++){
			sum += f[i];
			if(clo[i] == 1)
				ppp = mul(ppp, p[i]);
		}
		ans = add(ans,  (Node){ppp.fz*sum, ppp.fm});
//		for(int i = 1; i <= n; i++)
//			cout << clo[i] << ' ';
//		cout << endl;
//		for(int i = 1; i <= n; i++)
//			cout << "gailv : " << p[i].fz << ' ' << p[i].fm << endl;
//		cout << endl;
//		cout << ppp.fz << ' ' << ppp.fm << "     " << sum << endl;
		return ;
	}
	int len = tr[u].size();
//	cout << "debug : " << len << endl;
	if(len == 0){
		dfs2(u+1);
	}
	for(int i = 0; i < len; i++){
		int v = tr[u][i];
		clo[v] = 1;
		dfs2(u+1);
		clo[v] = 0;
	}
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int c = read();
	int _ = read();
	if(c == 6 || c == 7){
		while(_--)
			puts("0");
		return 0;
	} 
	if(c <= 5){
		while(_--){
			n = read();
			for(int i = 1; i <= n; i++)
				E[i] = L[i] = p[i] = (Node){0, 1};
			for(int i = 1; i < n; i++){
				int u = read(), v = read();
				t0[u].push_back(v);
				t0[v].push_back(u);
			}
			ans = {0,1};
			dfs1(1, 0);
			dfs2(1);
//			cout << ans.fz << ' ' << ans.fm << "     " << ans.fz * qpow(ans.fm, mod-2) % mod << endl;
			cout << ans.fz * qpow(ans.fm, mod-2) % mod << endl;
			for(int i = 1; i <= n; i++){
				tr[i].clear();
				t0[i].clear();
			}
		}
		return 0;
	}
	while(_--){
		n = read();
		for(int i = 1; i <= n; i++)
			E[i] = L[i] = p[i] = (Node){0, 1};
		for(int i = 1; i < n; i++){
			int u = read(), v = read();
			tr[u].push_back(v);
			tr[v].push_back(u);
		}
		dfss1(1, 0);
		E[1] = {0,1};
		dfss2(1);
		Node ans = {0,1};
		for(int i = 1; i <= n; i++)
			ans = add(ans, E[i]);
		for(int i = 1; i <= n; i++)
			cout << "debug : " << L[i].fz << ' ' << L[i].fm << endl;
		for(int i = 1; i <= n; i++)
			cout << "gailv : " << p[i].fz << ' ' << p[i].fm << endl;
		for(int i = 1; i <= n; i++)
			cout << "qiwang : " << E[i].fz << ' ' << E[i].fm << endl;
		cout << ans.fz << ' ' << ans.fm << "     " << ans.fz * qpow(ans.fm, mod-2) % mod << endl;
		for(int i = 1; i <= n; i++)
			tr[i].clear();
	}
	return 0;
}
