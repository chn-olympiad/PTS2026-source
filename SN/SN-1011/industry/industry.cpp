#include<bits/stdc++.h>
#define ll long long 
#define maxn 100005 
using namespace std;
ll c,n,m,deg[maxn],f[2005][2005],dep[maxn],id[maxn],fa[maxn],nxt[maxn][20];
multiset<ll,greater<ll>> s[maxn];
vector<ll> edge[maxn],q[maxn];
void dfs(ll now)
{
	dep[now]=1;
	for(auto to:edge[now]) if(to^fa[now])
	{
		fa[to]=now; dfs(to); dep[now]=max(dep[now],dep[to]+1);
	}
	q[dep[now]].push_back(now);
}
bool cmp(ll x,ll y) {return s[x]<s[y];}
void dfs2(ll now,ll fa)
{
	nxt[now][0]=fa; dep[now]=dep[fa]+1;
	for(auto to:edge[now]) if(to^fa) dfs2(to,now);
}
ll LCA(ll x,ll y)
{
	if(dep[x]<dep[y]) swap(x,y);
	ll cha=dep[x]-dep[y];
	for(int i=0;i<20;i++) if((1<<i)&cha) x=nxt[x][i];
	if(x==y) return x;
	for(int i=19;i>=0;i--) if(nxt[x][i]^nxt[y][i]) x=nxt[x][i],y=nxt[y][i];
	return nxt[x][0];
}
void init()
{
	for(int i=1;i<=n;i++)
	{
		for(int j=1;j<=n;j++) q[j].clear(),s[j].clear();
		fa[i]=i; dfs(i); ll num=q[1].size();
		for(auto j:q[1]) f[i][j]=q[1].size();
		for(int j=2;j<=n;j++)
		{
			for(auto k:q[j]) for(auto to:edge[k]) if(fa[k]^to) s[k].insert(f[i][to]);
			sort(q[j].begin(),q[j].end(),cmp);
			ll last=0;
			for(int k=0;k<q[j].size();k++)
			{
				num++;
				if(k&&s[q[j][k-1]]<s[q[j][k]])
				{
					while(last<k) f[i][q[j][last]]=num-1,last++;
				}
			}
			while(last<q[j].size()) f[i][q[j][last]]=num,last++;
		}
	}
}
ll cal(ll x,ll y,ll rt)
{
	if(x==y) return 1;
	if(x==rt) return 2;
	if(y==rt) return 2;
	return 3;
}
int main()
{
	ios::sync_with_stdio(false); cin.tie(0);
	freopen("industry.in","r",stdin); freopen("industry.out","w",stdout);
	cin>>c>>n; for(int i=1;i<n;i++) {ll u,v; cin>>u>>v; edge[u].push_back(v); edge[v].push_back(u); deg[u]++; deg[v]++;}
	if(c<=1)
	{
		for(int i=1;i<=n;i++) if(deg[i]==n-1)
		{
			cin>>m;
			for(int j=1;j<=m;j++)
			{
				vector<ll> q,p;
				ll s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
				if(ox)
				{
					if(s==i||t==i)
					{
						if(s^i) q.push_back(s);
						else if(t^i) q.push_back(t);
						q.push_back(i);
					}
					else q.push_back(s),q.push_back(t),q.push_back(i);
				}
				else q.push_back(s);
				if(oy)
				{
					if(s==i||t==i)
					{
						if(t^i) p.push_back(t);
						else if(s^i) p.push_back(s);
						p.push_back(i);
					}
					else p.push_back(s),p.push_back(t),p.push_back(i);
				}
				else p.push_back(t);
				ll ans=0;
				for(auto k:q) for(auto l:p)
				{
					if(cal(k,l,i)<=r)
					{
						ans++;
					}
				}
				cout<<ans<<"\n";
			}
			break;
		}
		return 0;
	}
	else if(c<=2)
	{
		cin>>m; dfs2(1,1);
		for(int j=1;j<=19;j++) for(int i=1;i<=n;i++) nxt[i][j]=nxt[nxt[i][j-1]][j-1];
		for(int i=1;i<=m;i++)
		{
			ll s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
			if(s==t) cout<<"1\n";
			else if(ox^oy) cout<<"1\n";
			else if(!ox) cout<<"0\n";
			else
			{
				cout<<dep[s]+dep[t]-dep[LCA(s,t)]*2+1<<"\n";
			}
		}
	}
	else if(c<=8)
	{
		init();
		cin>>m;
		for(int i=1;i<=m;i++)
		{
			ll s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
			cout<<(n-f[s][t]+1<=r)<<"\n";
		}
		return 0;
	}
	return 0;
}
