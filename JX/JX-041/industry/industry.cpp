#include<bits/stdc++.h>
#define int long long
#define double long double
#define endl '\n'
#define pb push_back
#define gc getchar
using namespace std;
const int inf=LLONG_MAX>>1;
int C,n,m,p[100005],up[100005][20],d[100005];
vector<int> e[100005];
int maaa,pppp,ans;
inline void dfs(const int u,const int from)
{
	p[u]=(e[u].size()==1);
	for(auto v:e[u])
		if(v!=from)dfs(v,u),p[u]+=p[v];
}
inline void dfs1(const int u,const int from)
{
	d[u]=d[from]+1,up[u][0]=from;
	for(int i=1;i<20;i++)
		up[u][i]=up[up[u][i-1]][i-1];
	for(auto v:e[u])
		if(v!=from)dfs1(v,u);
}
inline int lca(int u,int v)
{
	if(d[u]<d[v])swap(u,v);
	for(int i=19;~i;i--)
		if(d[u]-(1ll<<i)>=d[v])u=up[u][i];
	if(u==v)return u;
	for(int i=19;~i;i--)
		if(up[u][i]!=up[v][i])u=up[u][i],v=up[v][i];
	return up[u][0];
}
inline int get(const int u,const int v){return d[u]+d[v]-d[lca(u,v)]*2ll;}
signed main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>C>>n;
	for(int i=1,u,v;i<n;i++)
		cin>>u>>v,e[u].pb(v),e[v].pb(u);
	for(int i=1;i<=n;i++)
		if(e[i].size()>maaa)maaa=e[i].size(),pppp=i;
	dfs1(1,0);
	cin>>m;
	while(m--)
	{
		int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r,ans=0;
		if(C==1)
		{
			vector<int> xx,yy;
			if(s==t)xx.pb(s),yy.pb(s);
			else{
				if(ox==1)
				{
					xx.pb(s),xx.pb(t);
					if(s==pppp||t==pppp);
					else xx.pb(pppp);
				}
				else xx.pb(s);
				if(oy==1)
				{
					yy.pb(s),yy.pb(t);
					if(s==pppp||t==pppp);
					else yy.pb(pppp);
				}
				else yy.pb(t);
			}
			for(auto x:xx)
				for(auto y:yy)
					if(x==y)ans++;
					else if(x==pppp)ans+=(r!=1);
					else if(y==pppp)ans+=(r!=1);
					else ans+=(r>2);
			cout<<ans<<endl;
			continue;
		}
		if(C==2)
		{
			if(s==t){cout<<"1\n";continue;}
			if(ox==0&&oy==0)cout<<"0\n";
			else if(ox^oy)cout<<"1\n";
			else cout<<get(s,t)+1<<endl;
			continue;
		}
		if(5<=C&&C<=8)
		{
			memset(p,0,sizeof(p));
			dfs(s,0);
			int ss=0;
			for(int i=1;i<=n;i++)
				ss+=(p[i]>p[t]);
			cout<<(ss+1<=r)<<endl;
			continue;
		}
		cout<<"0\n";
	}
	return 0;
}
//gygygygygygygygy
//200pts please!
//rp+=inf!
