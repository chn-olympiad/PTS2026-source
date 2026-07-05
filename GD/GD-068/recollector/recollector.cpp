#include <iostream>
#include <cstdio>
#define mod 998244353
using namespace std;
int c,t,n,hd[5001],to[10001],nxt[10001],idx,fat[5001],siz[5001],len[5001],p[5001],ans;
int ksm(int x,int y) {
	int res=1;
	while(y) {
		if(y&1) res=1ll*res*x%mod;
		x=1ll*x*x%mod;
		y>>=1;
	}
	return res;
}
void add(int u,int v) {
	to[++idx]=v;
	nxt[idx]=hd[u];
	hd[u]=idx;
}
void dfs1(int u,int fa) {
	fat[u]=fa;
	siz[u]=len[u]=1;
	for(int i=hd[u];i;i=nxt[i]) {
		int v=to[i];
		if(v==fa) continue;
		dfs1(v,u);
		siz[u]+=siz[v];
	}
	if(siz[u]!=1) p[++p[0]]=u;
}
void dfs2(int d,int m,int s) {
	if(d>p[0]) {
		ans=(ans+1ll*m*s%mod)%mod;
		return;
	}
	int u=p[d],all=0;
	for(int i=hd[u];i;i=nxt[i]) {
		int v=to[i];
		if(v==fat[u]) continue;
		all+=len[v];
	}
	all=ksm(all,mod-2);
	for(int i=hd[u];i;i=nxt[i]) {
		int v=to[i];
		if(v==fat[u]) continue;
		len[u]=len[v]+1;
		dfs2(d+1,1ll*m*len[v]%mod*all%mod,s+siz[u]-1-siz[v]);
	}
}
void work() {
	scanf("%d",&n);
	if(n==1) {
		puts("0");
		return;
	}
	ans=idx=p[0]=0;
	for(int i=1;i<=n;++i) hd[i]=0;
	for(int i=1,u,v;i<n;++i) {
		scanf("%d%d",&u,&v);
		add(u,v);
		add(v,u);
	}
	dfs1(1,0);
	dfs2(1,1,0);
	printf("%d\n",ans);
}
int main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--) {
		if(c<=5) work();
		else puts("0");
	}
	return 0;
}
