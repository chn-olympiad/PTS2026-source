#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const LL N=5e3+10,P=998244353;
LL n,inv[N],siz[N],lim;
vector<LL> e[N];
void upd(LL &x,LL y) { x=(x+y)%P; }
LL ksm(LL a,LL b) { LL res=1; for(;b;b>>=1,a=a*a%P) if(b&1) res=res*a%P; return res; }
namespace SOL1
{
	void init(LL u,LL fa)
	{
		siz[u]=1;
		for(int i=0;i<(int)e[u].size();i++) if(e[u][i]==fa) { e[u].erase(e[u].begin()+i); break; }
		for(auto v:e[u]) init(v,u),siz[u]+=siz[v];
	}
	int p[100]; LL ans,len[100],sum,zxz;
	void dfs(LL u)
	{
		LL s=0;
		for(auto v:e[u]) dfs(v),s+=len[v],sum=(sum+siz[v]*(p[u]!=v));
		if(p[u]==-1) len[u]=1;
		else zxz=zxz*inv[s]%P*len[p[u]]%P,len[u]=len[p[u]]+1;
	}
	void sea(LL u)
	{
		if(u>n) return sum=0,zxz=1,dfs(1),upd(ans,sum*zxz);
		if(!e[u].size()) p[u]=-1,sea(u+1);
		for(auto v:e[u]) p[u]=v,sea(u+1);
	}
	void solve()
	{
		init(1,0); ans=0;
		sea(1);
		printf("%lld\n",ans);
	}
}
namespace SOL2
{
	const LL N=510;
	LL f[N][N],g[N];
	void dfs(LL u,LL fa)
	{
		siz[u]=1;
		for(auto v:e[u]) if(v!=fa) dfs(v,u),siz[u]+=siz[v];
		
	}
	void solve()
	{
		dfs(1,0);
	}
}
void solve()
{
	for(int i=1;i<=n;i++) e[i].clear();
	
	scanf("%lld",&n);
	for(int i=1,u,v;i<n;i++)
		scanf("%d%d",&u,&v),e[u].push_back(v),e[v].push_back(u);
	if(n<=20) return SOL1::solve();
	if(lim<=6) return printf("0\n"),void();
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<N;i++) inv[i]=ksm(i,P-2);
	LL t; scanf("%lld%lld",&lim,&t);
	while(t--) solve();
	return 0;
}
/*
P(T|(u,v) is w)*siz[v]? 
*/
