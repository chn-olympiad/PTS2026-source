#include<bits/stdc++.h>
using namespace std;
#define mp make_pair
#define pb emplace_back
#define sz(v) (int)((v).size())
#define ALL(v) (v).begin(),(v).end()
#define rALL(v) (v).rbegin(),(v).rend()
#define rev(v) reverse(ALL(v))
#define srt(v) sort(ALL(v))
#define rsrt(v) sort(rALL(v))
#define uni(v) (v).resize(unique(ALL(v))-(v).begin())
#define lb(v,x) (int)(lower_bound(ALL(v),(x))-(v).begin())
#define ub(v,x) (int)(upper_bound(ALL(v),(x))-(v).begin())
#define inf 0x3f3f3f3f
using ll=long long;
using ull=unsigned long long;
using pii=pair<int,int>;
using pll=pair<ll,ll>;
using ld=long double;
using db=double;
using i128=__int128_t;
const int mod=998244353;
int ksm(int a,int b)
{
	int ans=1;
	while(b)
	{
		if(b&1) ans=1ll*ans*a%mod;
		b>>=1;
		a=1ll*a*a%mod;
	}
	return ans;
}
int n;
int ans;
vector<int> G[5005];
int f[5005][5005],s[5005];
int tmp[5005];
int tmp2[5005],iv[5005],g[5005];
void dfs(int u,int fa)
{
	s[u]=1;
	for(auto v:G[u])
		if(v!=fa)
		{
			dfs(v,u);
			s[u]+=s[v];
		}
	if(s[u]==1)
	{
		f[u][1]=1;
		return ;
	}
	memset(tmp,0,sizeof(tmp));
	tmp[0]=1;
	int cs=0;
	for(auto v:G[u])
		if(v!=fa)
		{
			for(int a=cs;a>=0;a--) if(tmp[a])
			{
				for(int b=0;b<=s[v];b++)
					tmp[a+b]=(tmp[a+b]+1ll*tmp[a]*f[v][b])%mod;
				tmp[a]=0;
			}
			cs+=s[v];
		}
	for(int a=0;a<=s[u]+2;a++) f[u][a]=0;
	for(auto v:G[u])
		if(v!=fa)
		{
			int prob=0;
			int ts=cs-s[v];
			int tz=0;
			while(!f[v][tz]) tz++;
			for(int a=0;a<=ts;a++)
				tmp2[a]=tmp[a+tz];
			int inv=ksm(f[v][tz],mod-2);
			for(int a=0;a<=ts;a++)
				tmp2[a]=1ll*tmp2[a]*inv%mod;
			for(int b=tz;b<=s[v];b++)
				g[b]=1ll*f[v][b]*inv%mod;
			for(int a=0;a<=ts;a++) if(tmp2[a])
				for(int b=tz+1;b<=s[v];b++)
					tmp2[a+b-tz]=(tmp2[a+b-tz]+1ll*tmp2[a]*(mod-g[b]))%mod;
			for(int a=0;a<=ts;a++) if(tmp2[a])
				for(int b=0;b<=s[v];b++)
				{
					int coef=1ll*b*iv[a+b]%mod;
					int ways=1ll*coef*f[v][b]%mod*tmp2[a]%mod;
					prob=(prob+ways)%mod;
					f[u][b+1]=(f[u][b+1]+ways)%mod;
				}
			ans=(ans+1ll*(1+mod-prob)*s[v])%mod;
		}
}
void solve()
{
	cin>>n;
	iv[1]=1;
	for(int i=2;i<=n;i++)
		iv[i]=1ll*(mod-mod/i)*iv[mod%i]%mod;
	for(int i=1;i<=n;i++)
		G[i].clear();
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		G[u].pb(v);
		G[v].pb(u);
	}
	ans=0;
	dfs(1,0);
	cout<<ans<<'\n';
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--)
		solve();
	return 0;
}