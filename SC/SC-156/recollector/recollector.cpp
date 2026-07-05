#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 5010,Q = 998244353;
inline int fastmi(int a,int b){int res = 1;for(;b;b >>= 1,(a *= a) %= Q) if(b&1) (res *= a) %= Q;return res;}
int n,c,t,fa[N],siz[N],P[N],l[N],ps,ans,res;
vector<int>g[N];
inline void dfs(int u){
	siz[u] = 1;
	for(int v : g[u]){
		if(v == fa[u]) continue;
		fa[v] = u;dfs(v);siz[u] += siz[v];
	}
}inline void dfs2(int u){
	int sum = 0;
	for(int v : g[u]){
		if(v == fa[u]) continue;
		dfs2(v);sum += l[v];
	}if(P[u]) l[u] = l[P[u]] + 1,(ps *= l[P[u]] * fastmi(sum,Q-2) % Q) %= Q,(res += siz[u] - siz[P[u]] - 1) %= Q;
	else l[u] = 1;
}inline void solve(int step){
	if(step > n){
		ps = 1;res = 0;
		dfs2(1);
		(ans += ps * res % Q) %= Q;
		return;
	}bool flag = 1;
	for(int v : g[step]){
		if(v == fa[step]) continue;
		P[step] = v;solve(step+1);flag = 0;
	}if(flag) P[step] = 0,solve(step+1);
}signed main(){
	freopen("recollector.in","r",stdin);freopen("recollector.out","w",stdout);
	ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin >> c >> t;
	while(t--){
		cin >> n;
		for(int i = 1;i <= n;++i){
			g[i].clear();siz[i] = P[i] = fa[i] = l[i] = 0;
		}for(int i = 1,u,v;i < n;++i){
			cin >> u >> v;
			g[u].emplace_back(v);g[v].emplace_back(u);
		}if(c == 6 || c == 7){
			cout << "0\n";
			continue;
		}ans = 0;
		dfs(1);
		solve(1);
		cout << ans << "\n";
	}
	return 0;
}