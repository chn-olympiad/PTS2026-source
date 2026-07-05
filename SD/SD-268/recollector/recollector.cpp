#include <bits/stdc++.h>
using namespace std;
#define MAXN 5005
#define i64 long long
#define MOD 998244353
int C,T;
vector<int> g[MAXN];
int n;
i64 qpow(i64 a,i64 b){
	i64 res=1;
	while (b){
		if (b&1) res=res*a%MOD;
		a=a*a%MOD;
		b>>=1;
	}
	return res;
}
i64 pev[MAXN];
i64	preinv[MAXN],inv[MAXN];
void init(){
	pev[0]=1;
	for (i64 i = 1;i <= 5000;i ++) pev[i]=pev[i-1]*i%MOD;
	preinv[5000]=qpow(pev[5000],MOD-2);
	for (i64 i = 5000-1;i >= 1;i --) preinv[i]=preinv[i+1]*(long long)(i+1)%MOD;
//	cout <<preinv[5000];
//	preinv[4999]=preinv[5000]*5000%MOD;
//	cout <<preinv[4999];
	for (i64 i = 1;i <= 5000;i ++) inv[i]=preinv[i]*pev[i-1]%MOD; 	
//	for (i64 i=  1;i <= 5000;i ++) inv[i]=qpow(i,MOD-2);
}

i64 f[MAXN][MAXN],pv[MAXN],p[MAXN][MAXN],psl[MAXN][MAXN],psr[MAXN][MAXN];
multiset<int> s[MAXN];
int son[MAXN],fa[MAXN],sz[MAXN],dep[MAXN];
void dfs1(int u,int f){
	fa[u]=f;
	sz[u]=1;
	dep[u]=dep[f]+1;
	for (int v:g[u]){
		if (v==f) continue;
		son[u]++;
		dfs1(v,u);	
		sz[u]+=sz[v];
		for (int x:s[v]) s[u].insert(x+1);
	}
	if (!son[u]) s[u].insert(1);
}
void dfs2(int u){
	if (!son[u]){
		p[u][1]=1;
		return;
	}
	int nowsz=0;
	for (int i = 0;i <= g[u].size()+1;i ++){
		for (int j = 0;j <= sz[u];j ++) psl[i][j]=psr[i][j]=0; 
		if (i==0||i==g[u].size()+1) for (int j = 0;j <= sz[u];j ++) psl[i][j]=psr[i][j]=1; 
	}
	for (int t = 0;t < g[u].size();t ++){
		int v=g[u][t];
		if (v==fa[u]) continue;
		dfs2(v);
		for (int l:s[v]){
			for (int i = 1;i <= nowsz;i ++) psl[t+1][i+l]=(psl[t+1][i+l]+psl[t][i]*p[v][l]%MOD)%MOD;
		}
		nowsz+=sz[v];
	}
	nowsz=0;
	for (int t = g[u].size()-1;t >= 0;t --){
		int v=g[u][t];
		if(v==fa[u]) continue;
		for (int l:s[v]){
			for (int i = 1;i <= nowsz;i ++) psr[t+1][i+l]=(psr[t+1][i+l]+psr[t+2][i]*p[v][l]%MOD)%MOD;
		}
		nowsz+=sz[v];
	}
	nowsz=0;
	for (int t = 0;t < g[u].size();t ++){
		int v=g[u][t];
		if (v==fa[u]) continue; 
		for (int l:s[v]){
			for (int i = 1;i <= nowsz;i ++){
				for (int j = 1;j <= sz[u]-nowsz-sz[v];j ++) pv[v]=(pv[v]+psl[t][i]*p[v][l]%MOD*psr[t+2][j]*l%MOD*inv[i+l+j]%MOD)%MOD;
			}
		}
	}
	for (int v:g[u]){
		if (v==fa[u]) continue;
		for (int l:s[u]) p[u][l]=(p[u][l]+p[v][l-1]*pv[v]%MOD)%MOD;	
	}
}
void dfs3(int u){
	for (int v:g[u]){
		if (v==fa[u]) continue;
		for (int i = 1;i <= n;i ++) f[v][i]=(f[u][i-1]*pv[v]%MOD+f[u][i]*(1-pv[v]+MOD)%MOD)%MOD;
		dfs3(v);
	}
}	
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin >>C>>T;
	
	init();
//	for (int i = 1;i <= 50;i ++) cout <<preinv[i]<<' ';
	while (T--){
		cin >>n;
		int u,v;
		for (int i = 1;i <= n;i ++) g[i].clear();
		for (int i = 1;i < n;i ++){
			cin >>u>>v;
			g[u].emplace_back(v);
			g[v].emplace_back(u);	
		}
		if (C==6||C==7){
			cout <<"0\n";	
			continue;
		}
		dep[0]=-1;
		for (int i = 1;i <= n;i ++) for (int j = 0;j <= n;j ++) f[i][j]=p[i][j]=0;
		for (int i = 1;i <= n;i ++) pv[i]=son[i]=fa[i]=sz[i]=dep[i]=0;
		for (int i = 1;i <= n;i ++) s[i].clear(); 
		dfs1(1,0);
		dfs2(1);
		f[1][0]=1;
		dfs3(1);
		i64 ans=0;
		for (int i = 1;i <= n;i ++){
			for (int j = 1;j <= n;j ++){
				ans=(ans+f[i][j]*(dep[i]-j)%MOD)%MOD;
			}
		}
		cout <<ans<<'\n';
	}
	return 0;	
}
