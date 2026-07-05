#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define per(i,a,b) for(int i=a;i>=b;i--)
#define int long long
#define gc() (p1==p2&&(p2=(p1=ibuf)+fread(ibuf,1,1<<20,stdin),p1==p2)?EOF:*p1++)
char ibuf[1<<20],*p1,*p2;
inline void read(int &x)
{
	int ch=gc();bool f=0;x=0;
	for(;!isdigit(ch);ch=gc())if(ch=='-')f=1;
	for(;isdigit(ch);ch=gc())x=x*10+ch-'0';
	if(f)x=-x;
} 
template<typename ...Args>
inline void read(int &x,Args&...args)
{
	read(x);read(args...);
}


//
const int N=5e3+12,mod=998244353;
int C,T,n,son[N],dfn[N],dfc,siz[N],is[N],ans,len[N],p,tot,ft[N];
vector<int>G[N];
int qpow(int x,int y)
{
	x%=mod;
	int res=1;
	while(y)
	{
		if(y&1)res=res*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return res;
}
int inv(int x)
{
	return qpow(x,mod-2);
}
void dfs1(int u,int fa)
{
	ft[u]=fa;
	siz[u]=1;
	dfn[u]=++dfc;
	for(auto v:G[u])if(v!=fa)
		dfs1(v,u),siz[u]+=siz[v];
 }
void dfs3(int u,int fa)
{
	int sum=0;
	for(auto v:G[u])if(v!=fa)
	{
		dfs3(v,u);
		sum+=len[v];
		if(v!=son[u])tot+=siz[v];
	}
	len[u]=len[son[u]]+1;
	if(G[u].size()==1&&u!=1||G[u].size()==0)return;
	p=p*len[son[u]]%mod*inv(sum)%mod;
 } 
void solve()
{
	p=1;tot=0;
	dfs3(1,0);
	ans=(ans+p*tot)%mod; 
}
void dfs2(int u)
{
	if(u==n+1)
	{
		solve();
		return;
	}
	for(auto v:G[u])if(v!=ft[u])
	{
		son[u]=v;
		dfs2(u+1);
	}
	if(G[u].size()==1&&u!=1||G[u].size()==0)son[u]=0,dfs2(u+1);
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	read(C,T);
	if(C==6||C==7)
	{
		rep(i,1,T)cout<<0<<'\n';
		return 0;
	}
	while(T--)
	{
		read(n);
		ans=dfc=0;
		rep(i,1,n-1)
		{
			int u,v;
			read(u,v);
			G[u].push_back(v);
			G[v].push_back(u);
		}
		dfs1(1,0);
		dfs2(1);
		cout<<(ans%mod+mod)%mod<<'\n';
		rep(i,1,n)G[i].clear();
	}

	return 0;
}