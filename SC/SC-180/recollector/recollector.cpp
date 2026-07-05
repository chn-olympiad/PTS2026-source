# include <bits/stdc++.h>
# define int LL
# define fr front
# define fir first
# define sec second
# define vec vector
# define pb push_back
# define lb lower_bound
# define ub upper_bound
# define all(x) x.begin(), x.end()
# define mem(a, b) memset(a, b, sizeof(a))

# define lc t[p].l
# define rc t[p].r
# define ls(p) p << 1
# define rs(p) p << 1 | 1
# define lson ls(p), l, mid
# define rson rs(p), mid + 1, r

# define each1(x, a) for(auto x : a)
# define each2(x, a) for(auto &x : a)
# define rep(i, a, b) for(int i = (a); i <= (b); ++ i)
# define pre(i, a, b) for(int i = (a); i >= (b); -- i)
# define G(i, h, u, ne) for(int i = h[u]; i; i = ne[i])
using namespace std;

using DB = double;
using LL = long long;
using LDB = long double;
using PII = pair<int, int>;
using ULL = unsigned long long;

const int N = 5e3 + 10, mod = 998244353;
const int INF1 = 0x3f3f3f3f, INF2 = INT_MAX;
const LL INF3 = 1e18, INF4 = 0x3f3f3f3f3f3f3f3f, INF5 = LLONG_MAX;

int sub, T, n, cnt;
int f[N], sz[N], len[N], ord[N];
LL ans;

vec<int> e[N];

LL qpow(LL a, LL b, LL p){
	LL res = 1;
	while(b){
		if(b & 1) res = res * a % p;
		a = a * a % p;
		b >>= 1;
	}
	
	return res % p;
}

void topu(){
	bitset<N> vis;
	vis.reset();
	queue<int> q;
	q.push(1);
	vis[1] = true;
	
	while(!q.empty()){
		int u = q.fr();
		ord[++ cnt] = u;
		q.pop();
		
		each1(v, e[u]){
			if(vis[v]) continue;
			vis[v] = true;
			q.push(v);
		}
	}
}

void dfs1(int u, int fa){
	f[u] = fa;
	sz[u] = 1;
	each1(v, e[u]){
		if(v == fa) continue;
		dfs1(v, u);
		sz[u] += sz[v];
	}
}

void dfs2(int k, int tot, LL p){
	if(k == n + 1){
//		cout << "len: ";
//		rep(i, 1, n) cout << len[i] << " ";
//		cout << "\np:" << p << " tot:" << tot << "\n";
		ans = (ans + tot * p % mod) % mod;
		return;
	}
	
	int u = ord[k];
//	cout << "u: " << u << "\n";
	if(e[u].size() <= 1){
		len[u] = 1;
		if(e[u].size()) len[u] += len[e[u][0]];
		dfs2(k + 1, tot, p);
	}
	
	else{
		int sum = 0;
		each1(v, e[u]){
			sum += len[v];
		}
		
//		cout << "sum: " << sum << "\n";
		
		LL inv = qpow(sum, mod - 2, mod);
		each1(v, e[u]){
			if(v == f[u]) continue;
			len[u] = 1 + len[v];
//			cout << "tot:" << tot + sz[u] - sz[v] - 1 << "\n";
			dfs2(k + 1, tot + sz[u] - sz[v] - 1, p * len[v] % mod * inv % mod);
		}
	}
}

signed main(){
# ifndef LOCAL
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
# endif
//	freopen("recollector3.in", "r", stdin);
//	freopen("my.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	
	cin >> sub >> T;
	while(T --){
		bool fA = true;
		rep(i, 1, n) e[i].clear(), f[i] = 0, sz[i] = 0, len[i] = 0;
		cnt = ans = 0;
		
		cin >> n;
		rep(i, 2, n){
			int a, b;
			cin >> a >> b;
			if(a != i - 1 || b != i) fA = false;
			e[a].pb(b), e[b].pb(a);
		}
		
		if(fA){
			cout << "0\n";
			continue;
		}
		
		dfs1(1, 0);
		topu();
		reverse(ord + 1, ord + 1 + n);
//		cout << "ord:";
//		rep(i, 1, n) cout << ord[i] << " ";
//		cout << "\n";
		dfs2(1, 0, 1);
		cout << ans << "\n";
	}
	
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

665496238
549034400
*/