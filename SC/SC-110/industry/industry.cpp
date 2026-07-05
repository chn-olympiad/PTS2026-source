#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M = 114514;
int c,n;
int dep[M], f[M];
vector<int>vec[M];
void dfs1(int u, int fa){
	dep[u] = dep[fa] + 1;
	f[u] = fa;
	for(auto v:vec[u]){
		if(v!=fa) dfs1(v, u);
	}
}
int dfs2(int u,int fa){
	int ans = 0;
	for(auto v:vec[u]){
		if(v!=fa) ans += dfs2(v, u);
	}
	return ans + (10000 - 2 * dep[u] * dep[u]);
}
int a(int u,int v){
	dfs1(u, 0);
	return dfs2(v, f[v]);
}
int fk(int u,int v){
	int ret = 1;
	for(int i = 1;i <= n; i++){
		ret += (a(u, i) > a(u, v));
	}
	return ret;
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%lld%lld",&c,&n);
	for(int i=1;i<n;i++){
		int u,v;
		scanf("%lld%lld",&u,&v);
		vec[u].push_back(v);
		vec[v].push_back(u);
	}
	int m; scanf("%lld",&m);
	while(m--){
		int s,t,x,y,r;
		scanf("%lld%lld%lld%lld%lld",&s,&t,&x,&y,&r);
		printf("%d\n",(fk(s,t)<=r));
	}
}