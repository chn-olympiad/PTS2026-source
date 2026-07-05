#include<algorithm>
#include<cstring>
#include<cstdio>
#include<iostream>
#include<vector>
#define pb push_back
const int maxn=100005;
using namespace std;
int n,m;
vector<int>v[maxn];
void solve1()
{
	int rt=0;
	for (int i=1;i<=n;i++) if (v[i].size()>v[rt].size()) rt=i;
	cin>>m;
	vector<int>S,T;
	for (int i=1;i<=m;i++)
	{
		S.clear();T.clear();
		int s,t,f,g,r;cin>>s>>t>>f>>g>>r;
		if (s==t) S.pb(s),T.pb(t);
		else
		{
			if (!f) S.pb(s);
			else
			{
				S.pb(s),S.pb(t);
				if (s!=rt&&t!=rt) S.pb(rt);
			}
			if (!g) T.pb(t);
			else
			{
				T.pb(s);T.pb(t);
				if (s!=rt&&t!=rt) T.pb(rt);
			}
		}
		int ans=0;
		for (int x:S) for (int y:T)
		{
			int p=1;
			if (x!=rt) p++;
			if (y!=rt) p++;
			if (x==y) p=1;
			ans+=(p<=r);
		}
		cout<<ans<<'\n';
	}
}
int dep[maxn],fa[maxn][25],lg[maxn];
void dfs1(int x)
{
	for (int i=1;i<lg[dep[x]];i++) fa[x][i]=fa[fa[x][i-1]][i-1];
	for (int y:v[x]) if (y!=fa[x][0])
	{
		dep[y]=dep[x]+1;
		fa[y][0]=x;dfs1(y);
	}
}
int lca(int u,int v)
{
	if (dep[u]<dep[v]) swap(u,v);
	int del=dep[u]-dep[v];
	for (int i=0;i<lg[del];i++)
		if ((del>>i)&1) u=fa[u][i];
	if (u==v) return u;
	for (int i=lg[dep[u]]-1;~i;i--)
		if (fa[u][i]!=fa[v][i]) u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}
void solve2()
{
	for (int i=1;i<=n;i++) lg[i]=lg[i>>1]+1;
	dfs1(1);
	cin>>m;
	for (int i=1;i<=m;i++)
	{
		int s,t,f,g,r;cin>>s>>t>>f>>g>>r;
		if (!f&&!g) cout<<(s==t)<<'\n';
		else if (!f||!g) cout<<1<<'\n';
		else cout<<dep[s]+dep[t]-dep[lca(s,t)]*2+1<<'\n';
	}
}
int d[maxn],F[maxn],P[maxn];
vector<int>S[maxn];
int ans[maxn],wz[maxn];
int Com(int x,int y)
{
	if (d[x]<d[y]) return 2;
	if (d[x]>d[y]) return 0;
	int sx=S[x].size(),sy=S[y].size();
	for (int i=2;i<=min(sx,sy);i++)
	{
		int v=Com(S[x][sx-i],S[y][sy-i]);
		if (v!=1) return v;
	}
	return sx==sy?1:(1+(sx<sy));
}
void dfs2(int x)
{
//	cout<<x<<endl;
	for (int y:v[x]) if (y!=F[x])
	{
		d[x]=max(d[x],d[y]+1);
		F[y]=x;dfs2(y);
	}
	vector<int>now;
	for (int y:v[x]) if (y!=F[x])
	{
		now.clear();
		int sx=0,sy=0,ex=S[x].size(),ey=S[y].size();
		while (sx<ex&&sy<ey)
		{
			int a=S[x][sx],b=S[y][sy];
			if (Com(a,b)) now.pb(a),sx++;
			else now.pb(b),sy++;
		}
		while (sx<ex) now.pb(S[x][sx++]);
		while (sy<ey) now.pb(S[y][sy++]);
		swap(S[x],now);
	}
	S[x].pb(x);
//	cout<<x<<endl;
}
struct hkt{int x,v,num;};
vector<hkt>ask[maxn];
void solve3()
{
	cin>>m;
	for (int i=1;i<=m;i++)
	{
		int s,t,f,g,r;cin>>s>>t>>f>>g>>r;
		ask[s].pb({t,r,i});
	}
	for (int i=1;i<=n;i++)
	{
		if (!ask[i].size()) continue;
//		cout<<"IN:"<<i<<endl;
		for (int j=1;j<=n;j++) S[j].clear(),F[j]=0,d[j]=0;
		dfs2(i);
//		for (int x=1;x<=n;x++)
//		{
//			cout<<x<<":";      
//			for (int y:S[x]) cout<<y<<" ";cout<<endl;
//		}
		int cnt=0,lst=0;
		for (int j=S[i].size()-1;~j;j--)
		{
			int x=S[i][j];cnt++;
			if (lst&&Com(lst,x)==1) wz[x]=wz[lst];
			else wz[x]=cnt;
			lst=x;
//			cout<<x<<endl;
		}
		for (hkt a:ask[i]) ans[a.num]=(wz[a.x]<=a.v);
	}
	for (int i=1;i<=m;i++) cout<<ans[i]<<'\n';
}
int main()
{
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int C;cin>>C>>n;
	for (int i=1;i<n;i++)
	{
		int x,y;cin>>x>>y;
		v[x].pb(y);v[y].pb(x);
	}
	if (C==1) solve1();
	if (C==2) solve2();
	if (C>2) solve3();
	return 0;
}
/*
*/
