#include<bits/stdc++.h>
using namespace std;
const int N=5010;
const int mod=998244353;
long long ksm(long long a,long long b){
	long long ans=1;
	while(b){
		if(b&1){
			ans=ans*a%mod;
		}
		a=a*a%mod;
		b>>=1;
	}
	return ans;
}
int n;
long long fac[N],finv[N],inv[N];
vector<int> e[N];
int sz[N],son[N],fa[N],top[N],len[N],dep[N];
long long f[N][N];
void dfs(int u,int ff){
	fa[u]=ff;
	dep[u]=dep[ff]+1;
	sz[u]=1;
	son[u]=-1;
	for(auto v:e[u])if(v!=ff){
		dfs(v,u);
		sz[u]+=sz[v];
		if(son[u]==-1||sz[v]>sz[son[u]]){
			son[u]=v;
		}
	}
}
void dfs1(int u,int tp){
	top[u]=tp;
	len[tp]++;
	for(auto v:e[u])if(v!=fa[u]){
		dfs1(v,son[u]==v?tp:v);
	}
}
void dfs2(int u){
	int sum=0;
	for(auto v:e[u])if(v!=fa[u]){
		sum+=len[top[v]]-dep[v]+dep[top[v]];
	}
	for(auto v:e[u])if(v!=fa[u]){
		for(int i=0;i<=n;i++){
			if(i>0){
				f[v][i]=(f[v][i]+1ll*(sum-len[top[v]]+dep[v]-dep[top[v]])*inv[sum]%mod*f[u][i-1]%mod)%mod;
			}
			f[v][i]=(f[v][i]+1ll*(len[top[v]]-dep[v]+dep[top[v]])*inv[sum]%mod*f[u][i]%mod)%mod;
		}
		dfs2(v);
	}
}
void solve(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++){
		e[i].clear();
		len[i]=top[i]=0;
		for(int j=0;j<=n+1;j++){
			f[i][j]=0;
		}
	}
	int x,y;
	for(int i=1;i<n;i++){
		scanf("%d%d",&x,&y);
		e[x].push_back(y);
		e[y].push_back(x);
	}
	dfs(1,0);
	dfs1(1,1);
	f[1][0]=1;
	dfs2(1);
	long long ans=0;
	for(int i=1;i<=n;i++){
		for(int j=0;j<=n;j++){
			ans=(ans+f[i][j]*j%mod)%mod;
		}
	}
	printf("%lld\n",ans);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	fac[0]=1;
	for(int i=1;i<=5001;i++){
		fac[i]=fac[i-1]*i%mod;
	}
	finv[5001]=ksm(fac[5001],mod-2);
	for(int i=5000;i>=0;i--){
		finv[i]=finv[i+1]*(i+1)%mod;
	}
	inv[0]=finv[0];
	for(int i=1;i<=5001;i++){
		inv[i]=finv[i]*fac[i-1]%mod;
	}
	for(int i=0;i<=10;i++){
		printf("%lld ",inv[i]);
	}
	int c,t;
	scanf("%d%d",&c,&t);
	while(t--){
		solve();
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

*/
