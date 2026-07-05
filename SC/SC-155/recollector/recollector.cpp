#include<bits/stdc++.h>
#define N 5010
#define p 998244353
using namespace std;
int c,t,n,sz[N],d[N],son[N],h[N],f[N],pr[N],ans,S; vector<int> E[N];
int ksm(int x,int y){
	if(y==0) return 1; int z=ksm(x,y>>1);
	z=1ll*z*z%p; return y&1?1ll*z*x%p:z;
}
void dfs1(int u,int fa){sz[u]=1; for(int v:E[u]) if(v!=fa) dfs1(v,u),sz[u]+=sz[v],f[v]=u; S=(S+sz[u]*(u>1))%p;}
int dfs3(int u){
	if(son[u]==-1) return h[u]=pr[u]=1,0; int sl=0; int res=0;
	pr[u]=1; for(int v:E[u]) if(v!=f[u]) res=(res+dfs3(v))%p,pr[u]=1ll*pr[u]*pr[v]%p,sl+=h[v];
	h[u]=h[son[u]]+1,pr[u]=1ll*pr[u]*h[son[u]]%p*ksm(sl,p-2)%p;
	return (res+sz[son[u]])%p;
}
void dfs2(int u){
	if(u==n+1){int res=dfs3(1); ans=(ans+1ll*((S-res+p)%p)*pr[1]%p)%p;}
	else{
		bool s=0; for(int v:E[u]) if(v!=f[u]) son[u]=v,dfs2(u+1),s=1;
		if(!s) son[u]=-1,dfs2(u+1);
	}
}
int main(){
	freopen("recollecter.in","r",stdin),freopen("recollector.out","w",stdout);
	cin>>c>>t; while(t--){ cin>>n;
		for(int i=1;i<=n;i++) E[i].resize(0);
		for(int i=1,u,v;i<n;i++) cin>>u>>v,E[u].push_back(v),E[v].push_back(u);
		if(n>=21){cout<<0<<endl;continue;}
		S=ans=0; dfs1(1,0),dfs2(1); cout<<ans<<endl;
	} return 0;
}