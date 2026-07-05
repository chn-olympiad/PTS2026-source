#include<bits/stdc++.h>
#define ll long long
#define vc vector
#define vci vc<int>
#define psb push_back
#define pii pair<int, int>
#define F first
#define S second
using namespace std;
const ll md = 998244353;
int rnd(int l, int r){
	return rand() % (r - l + 1) + l;
}
int c, t, n, q;
int f[200005][25], d[200005], p[200005];
vci g[200005];
struct X{
	ll hs;
	vci to;
} x[200005], ccf;
bool cmp(int a, int b){
	for(int i = 0; i < min(x[a].to.size(), x[b].to.size()); i++){
		int A = x[a].to[i], B = x[b].to[i];
		if(x[A].hs != x[B].hs){
			if(!x[A].to.size()) return 0;
			if(!x[A].to.size()) return 1;
			return cmp(A, B);
		}
	}
	if(x[a].to.size() > x[b].to.size()) return 1;
	return 0;
}
void dfs(int u, int ft, int dt){
	d[u] = dt;
	f[u][0] = ft;
	for(int i = 1; i <= 20; i++) f[u][i] = f[f[u][i - 1]][i - 1];
	for(int v : g[u])
		if(v != ft) dfs(v, u, dt + 1);
}
int lca(int a, int b){
	if(d[a] < d[b]) swap(a, b);
	for(int i = 20; i >= 0; i--)
		if(d[f[a][i]] >= d[b]) a = f[a][i];
	if(a == b) return a;
	for(int i = 20; i >= 0; i--)
		if(f[a][i] != f[b][i]) a = f[a][i], b = f[b][i];
	return f[a][0];
}
void get(int u, int f){
	x[u].to.clear();
	ll cnt = 114514, sum = 1919810;
	for(int v : g[u]){
		if(v == f) continue;
		get(v, u);
		cnt += x[v].hs;
		sum = sum * x[v].hs % md;
		x[u].to.psb(v);
	}
	cnt %= md;
	if(!x[u].to.size()){
		x[u] = ccf;
		return ;
	}
	x[u].hs = (cnt + sum + cnt * sum) % md;
	sort(x[u].to.begin(), x[u].to.end(), cmp);
}
void slv(){
	for(int i = 1; i <= n; i++) g[i].clear();
	cin >> n;
	for(int i = 1, a, b; i < n; i++){
		scanf("%d%d", &a, &b);
		g[a].psb(b);
		g[b].psb(a);
	}
	if(c <= 1){
		int rt;
		for(int i = 1; i <= n; i++)
			if(g[i].size() == n - 1){
				rt = i;
				break;
			}
		cin >> q;
		while(q--){
			int a, b, o1, o2, r;
			scanf("%d%d%d%d%d", &a, &b, &o1, &o2, &r);
			int cnt = 1 + (a != b) + (a != rt && b != rt);
			if(o1 && o2){
				if(r == 1) cout << cnt << endl;
				else if(r == 2){
					if(cnt < 3) cout << cnt * cnt << endl;
					else cout << 7 << endl;
				}
				else cout << cnt * cnt << endl;
			}
			else if(o1 || o2){
				if(r == 1) cout << 1 << endl;
				else if(r == 2){
					if(cnt < 3) cout << cnt << endl;
					else cout << 2 << endl;
				}
				else cout << cnt << endl;
			}
			else{
				if(r == 1) cout << (a == b) << endl;
				else if(r == 2) cout << (a == b || a == rt || b == rt) << endl;
				else cout << 1 << endl;
			}
		}
		return ;
	}
	dfs(1, 0, 1);
	if(c <= 2){
		cin >> q;
		while(q--){
			int a, b, o1, o2, r;
			scanf("%d%d%d%d%d", &a, &b, &o1, &o2, &r);
			int c = lca(a, b);
			ll cnt = (ll)(d[a] + d[b] - d[c] * 2 + 1);
//			cout << cnt << '!!!' << endl;
			if(o1 && o2) cout << cnt << endl;
			else if(o1 || o2) cout << 1 << endl;
			else cout << (a == b) << endl;
		}
		return ;
	}
	if(c <= 8){
		cin >> q;
		ccf.hs = rnd(1, md - 1);
		for(int i = 1; i <= n; i++) p[i] = i;
		while(q--){
//			cout << "!!!" << endl;
			int a, b, o1, o2, r;
			scanf("%d%d%d%d%d", &a, &b, &o1, &o2, &r);
			get(a, 0);
			sort(p + 1, p + n + 1, cmp);
//			for(int i = 1; i <= n; i++) cout << p[i] << ' ';
//			cout << endl;
			int cnt = 0;
			for(int i = 1; i <= n;){
				int j = i;
				while(x[j].hs == x[i].hs) j++;
				for(int k = i; k < j; k++){
					if(p[k] == b){
						if(r > cnt){
							cout << 1 << endl;
						}
						else cout << 0 << endl;
					}
				}
				cnt += j - i;
//				cout << i << '~' << j - 1 << endl;
				i = j;
			}
//			cout << endl;
		}
		return ;
	}
}
int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	srand(time(0));
	cin >> c;
	t = 1;
	while(t--) slv();
	return 0;
}
