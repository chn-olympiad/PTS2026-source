#include<bits/stdc++.h>
#define int long long
using namespace std;
namespace Fast{
	inline int fr(){
		int x = 0,f = 1;
		char c = getchar();
		while (c < '0' || c > '9'){
			if (c == '-') f = -1;
			c = getchar();
		}
		while (c >= '0' && c <= '9'){
			x = (x << 1) + (x << 3) + (c ^ 48);
			c = getchar();
		}
		return x * f;
	}
	inline void DEBUG(){
		puts("GDOI2026 rp++");
	}
}

using namespace Fast;
int rp = 114514;
#define GDOI rp+=
const int MAXN = 1e5 + 5;
vector <int> vec[MAXN];
int C;
int st[MAXN][25],dep[MAXN],siz[MAXN],son[MAXN],qwq[MAXN];
void dfs(int u,int fa){
	dep[u] = dep[fa] + 1;
	st[u][0] = fa;
	for (int i = 1;i <= 22;i++) st[u][i] = st[st[u][i - 1]][i - 1];
	int sz = vec[u].size();
	siz[u] = 1;
	son[u] = qwq[u] = 0;
	for (int i = 0;i < sz;i++){
		int v = vec[u][i];
		if (v == fa) continue;
		dfs(v,u);
		siz[u] += siz[v];
		if (siz[v] > siz[son[u]]){
			son[u] = v;
		}
		qwq[u] = max(qwq[u],qwq[v] + 1);
	}
}

int lca(int u,int v){
	if (dep[u] < dep[v]) swap(u,v);
	for (int i = 22;i >= 0;i--){
		if (dep[st[u][i]] >= dep[v]) u = st[u][i];
	}
	if (u == v) return u;
	for (int i = 22;i >= 0;i--){
		if (st[u][i] != st[v][i]) u = st[u][i],v = st[v][i];
	}
	return st[u][0];
}

signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	GDOI 2026;
	rp++;
	C = fr();
	int n = fr();
	for (int i = 1;i < n;i++){
		int u = fr(),v = fr();
		vec[u].push_back(v);
		vec[v].push_back(u);
	}
	int m = fr();
	if (C == 1){
		int rt = 1;
		for (int i = 1;i <= n;i++){
			if (vec[i].size() > 1){
				rt = i;
				break;
			}
		}
		for (int i = 1;i <= m;i++){
			int s = fr(),t = fr(),optx = fr(),opty = fr(),r = fr();
			int ans = 0;
			if (s == t){
				ans = 1; //f(s,s)
			}
			else if (s == rt || t == rt){
				if (optx == 0){
					if (opty == 0) ans = (r >= 2); //f(rt,son)
					else ans = 1 + (r >= 2); //f(rt,rt) + f(rt,son)
				}
				else{
					if (opty == 0) ans = (r >= 2) + 1; //f(rt,son) + f(son,son)
					else ans = 1 + (r >= 2) + (r >= 2) + 1; //f(rt,rt) + f(rt,son) + f(son,rt) + f(son,son)
				}
			}
			else{
				if (optx == 0){
					if (opty == 0) ans = (r >= 3); //f(son1,son2)
					else ans = 1 + (r >= 2) + (r >= 3); //f(son1,son1) + f(son1,rt) + f(son1,son2)
				}
				else{
					if (opty == 0) ans = (r >= 3) + (r >= 2) + 1; //f(son1,son2) + f(rt,son2) + f(son2,son2)
					else ans = 1 + (r >= 2) + (r >= 3) + (r >= 2) + 1 + (r >= 2) + (r >= 3) + (r >= 2) + 1; //f(s1,s1)+f(s1,rt)+f(s1,s2) + f(rt,s1)+f(rt,rt)+f(rt,s2) + f(s2,s1)+f(s2,rt)+f(s2,s2)
				}
			}
			cout<<ans<<'\n';
		}
		return 0;
	}
	else if (C == 2){
		dfs(1,0);
		for (int i = 1;i <= m;i++){
			int s = fr(),t = fr(),optx = fr(),opty = fr(),r = fr();
			int ans = 0;
			if (optx == 0){
				if (opty == 0) ans = (s == t);
				else ans = 1;
			}
			else{
				if (opty == 0) ans = 1;
				else{
					int l = lca(s,t);
					ans = dep[s] + dep[t] - dep[l] - dep[st[l][0]];
				}
			}
			cout<<ans<<'\n';
		}
		return 0;
	}
	else if (C <= 4){
		dfs(1,0);
		for (int i = 1;i <= m;i++){
			int s = fr(),t = fr(),optx = fr(),opty = fr(),r = fr();
			cout<<(abs(siz[s] - siz[t]) == 1)<<'\n';
		}
	}
	return 0;
}
