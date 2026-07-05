#include<bits/stdc++.h>
using namespace std;
#define fi first
#define se second
#define mk make_pair
#define eb emplace_back
#define rep(i,l,r) for(int i=(l); i<=(r); ++i)
#define rep_(i,l,r) for(int i=(l); i>=(r); --i)
typedef long long lr;
typedef unsigned long long ull;
typedef pair<int,int> pii;
typedef vector<int> vi;
constexpr int N=5050,mod=998244353;
inline void Reduce(int &_) { _>=mod&&(_-=mod); }
int Poww(int x,int y)
{
	int mul=1;
	for( ; y; y>>=1,x=(ull)x*x%mod)
		if(y&1) mul=(ull)mul*x%mod;
	return mul;
}
int n,ans,sz[N],f[N][N],g[N],gg[N],iv[N]; vi v[N];
void dfs(int u,int fa)
{
	sz[u]=1;
	for(int to:v[u])
		if(to!=fa) dfs(to,u),sz[u]+=sz[to];
	if(sz[u]==1) { f[u][1]=1; return; }
	rep(i,1,sz[u]) f[u][i]=0;
	rep(i,0,sz[u]-1) g[i]=0;
	int cur=0; g[0]=1;
	for(int to:v[u])
		if(to!=fa)
		{
			Reduce(ans+=sz[to]);
			rep(i,0,cur+sz[to]) gg[i]=0;
			rep(i,0,cur)
				rep(j,1,sz[to])
					gg[i+j]=(gg[i+j]+(ull)g[i]*f[to][j])%mod;
			cur+=sz[to];
			rep(i,0,cur) g[i]=gg[i];
		}
	for(int to:v[u])
		if(to!=fa)
		{
			int mn=1; while(!f[to][mn]) ++mn;
			int inv=Poww(f[to][mn],mod-2);
			rep(i,0,cur-sz[to])
			{
				int s=g[i+mn]; rep(j,mn+1,min(sz[to],i+mn)) s=(s+(ull)(mod-f[to][j])*gg[i+mn-j])%mod;
				gg[i]=(ull)s*inv%mod;
			}
			rep(i,0,cur-sz[to])
				rep(j,1,sz[to])
				{
					int prob=(ull)gg[i]*f[to][j]%mod*j%mod*iv[i+j]%mod;
					ans=(ans+(ull)(mod-sz[to])*prob)%mod;
					Reduce(f[u][j+1]+=prob);
				}
		}
}
void Solve()
{
	cin>>n;
	rep(i,1,n) v[i].clear();
	rep(i,1,n-1)
	{
		int x,y; cin>>x>>y;
		v[x].eb(y),v[y].eb(x);
	}
	iv[1]=1; rep(i,2,n) iv[i]=(ull)(mod-mod/i)*iv[mod%i]%mod;
	ans=0,dfs(1,0);
	cout<<ans<<'\n';
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int T; cin>>T>>T;
	while(T--) Solve();
	return 0;
}