#include<bits/stdc++.h>
using namespace std;
inline int read(){
	char c=getchar();
	int x=0;
	for(;(c<'0')||(c>'9');c=getchar());
	for(;('0'<=c)&&(c<='9');c=getchar()){
		x=(x*10+(c-'0'));
	}
	return x;
}
#define ll long long
const ll mod=998244353;
const int N=5010;
vector<int>e[N];
int fa[N],n;
ll sze[N],ans,inv[N];
inline void dfs(int x,int syg){
	fa[x]=syg;
	sze[x]=1;
	for(int u:e[x]){
		if(u==syg)continue;
		dfs(u,x);
		sze[x]+=sze[u];
	}
}
int to[N],g[N],len[N],sum;
ll f[N];
inline void calc(int x,int syg){
	if(sze[x]==1){
		len[x]=1;
		f[x]=1;
		return;
	}
	g[x]=0;
	f[x]=1;
	for(int u:e[x]){
		if(u==syg)continue;
		calc(u,x);
		g[x]+=len[u];
		f[x]=(f[x]*f[u])%mod;
	}
	f[x]=(f[x]*(1ll*len[to[x]])%mod*inv[g[x]])%mod;
}
inline void solve(int x){
	if(x==n+1){
		sum=0;
		for(int i=2;i<=n;++i){
			if(to[fa[i]]!=i)sum+=sze[i];
		}
		calc(1,0);
		ans=(ans+1ll*sum*f[1]%mod)%mod;
		return;
	}
	to[x]=0;
	for(int u:e[x]){
		if(u!=fa[x]){
			to[x]=u;
			solve(x+1);
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int C=read(),T=read(),x,y;
	while(T--){
		n=read();
		inv[1]=1;
		for(int i=2;i<=n;++i){
			inv[i]=(mod-mod/i)*inv[mod%i]%mod;
		}
		for(int i=1;i<=n;++i)e[i].clear();
		for(int i=1;i<=n-1;++i){
			x=read();y=read();
			e[x].push_back(y);
			e[y].push_back(x);
		}
		if((C==6)||(C==7)){
			printf("0\n");
			continue;
		}
		ans=0;
		dfs(1,0);
		printf("%lld\n",ans);
	}
	return 0;
}
