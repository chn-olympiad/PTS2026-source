#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
vector<int>g[N];
int cid,n,m;
namespace Sub1
{
int d[N];
void solve()
{
	int rt;
	for(int i=1;i<=n;i++)if(g[i].size()==n-1)
	{
		rt=i;
		break;
	}
	for(int i=1;i<=m;i++)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		vector<int>v;
		if(s==t)v.push_back(s);
		else if(s==rt||t==rt)
		{
			v.push_back(s);
			v.push_back(t);
		}
		else
		{
			v.push_back(s);
			v.push_back(t);
			v.push_back(rt);
		}
		vector<int>vx,vy;
		if(ox)vx=v;
		else vx.push_back(s);
		if(oy)vy=v;
		else vy.push_back(t);
		int ans=0;
		for(int x:vx)for(int y:vy)
		{
			if(x==rt)
			{
				if(y==rt)ans++;
				else ans+=r>1;
			}
			else
			{
				if(x==y)ans++;
				else if(y==rt)ans+=r>1;
				else ans+=r>2;
			}
		}
		printf("%d\n",ans);
	}
}
}
namespace Sub2
{
int d[N],anc[N][17];
void dfs(int u,int fa)
{
	d[u]=d[fa]+1;
	for(int v:g[u])if(v!=fa)
	{
		anc[v][0]=u;
		for(int i=1;i<=16;i++)anc[v][i]=anc[anc[v][i-1]][i-1];
		dfs(v,u);
	}
}
int lca(int u,int v)
{
	if(d[u]<d[v])swap(u,v);
	for(int i=16;~i;i--)if(d[u]-(1<<i)>=d[v])u=anc[u][i];
	if(u==v)return u;
	for(int i=16;~i;i--)if(anc[u][i]!=anc[v][i])u=anc[u][i],v=anc[v][i];
	return anc[u][0];
}
void solve()
{
	dfs(1,0);
	for(int i=1;i<=m;i++)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		int ans;
		if(s==t)ans=1;
		else if(!ox&&!oy)ans=0;
		else if(!ox||!oy)ans=1;
		else ans=d[s]+d[t]-d[lca(s,t)]*2+1;
		printf("%d\n",ans);
	}
}
}
namespace SubB
{
const int B=10;
typedef pair<int,int>pi;
struct T
{
set<pi>s;
void ins(int x,int k)
{
	s.insert({-x,-k});
}
}st[N][2];
struct P{int u,tp;};
T operator+(T a,T b)
{
	map<int,int>mp;
	for(auto[x,y]:a.s)mp[x]+=y;
	for(auto[x,y]:b.s)mp[x]+=y;
	int cnt=0;
	T c;
	for(auto[x,y]:mp)
	{
		c.s.insert({x,y});
		cnt++;
		if(cnt>=B)break;
	}
	return c;
}
bool operator<(T a,T b)
{
	auto i1=a.s.begin(),i2=b.s.begin();
	while(1)
	{
		if(i2==b.s.end())return 0;
		if(i1==a.s.end())return 1;
		if(*i1<*i2)return 0;
		if(*i1>*i2)return 1;
		i1++,i2++;
	}
}
bool operator==(T a,T b)
{
	if(a.s.size()!=b.s.size())return 0;
	auto i1=a.s.begin(),i2=b.s.begin();
	while(i1!=a.s.end())
	{
		if(*i1!=*i2)return 0;
		i1++,i2++;
	}
	return 1;
}
bool operator<(P a,P b)
{
	return !(st[a.u][a.tp]<st[b.u][b.tp]);
}
int rk=1,f[N],d[N],d1[N],id[N][2],dfn[N],ans[N],cnt,ed[N],anc[N][17],dep[N],suf[N<<1],tr[2][N<<1],rr[N];
vector<pi>vec[N];
pi stk[N<<1];
void dfs(int u,int fa)
{
	dep[u]=dep[fa]+1;
	dfn[u]=++cnt;
	f[u]=fa;
	for(int v:g[u])if(v!=fa)
	{
		anc[v][0]=u;
		for(int i=1;i<=16;i++)anc[v][i]=anc[anc[v][i-1]][i-1];
		dfs(v,u);
	}
	ed[u]=cnt;
}
int kth(int u,int k)
{
	for(int i=16;~i;i--)if(k&(1<<i))u=anc[u][i];
	return u;
}
/*
void fk(int u)
{
	if(vis1[u])return;
	vis1[u]=1;
	T pre,suf;
	for(int v:g[u])if(v!=f[u])
	{
		st[v][2]=st[v][0];
		st[v][2].ins(id[v][0],1);
		st[v][1]=pre;
		pre=pre+st[v][2];
	}
	for(int i=g[u].size()-1;~i;i--)
	{
		int v=g[u][i];
		if(v!=f[u])
		{
			st[v][1]=st[v][1]+suf;
			suf=suf+st[v][2];
		}
	}
	st[u][0]=pre;
}
*/
void mdf(int id,int k,int x){while(k)tr[id][k]+=x,k-=k&-k;}
int qry(int id,int k)
{
	int a=0;
	while(k<=rk)a+=tr[id][k],k+=k&-k;
	return a;
}
void dfs2(int u,int fa)
{
	mdf(0,id[u][0],1);
	if(u>1)mdf(1,id[u][1],1);
	for(auto[id,x]:vec[u])ans[id]+=qry(1,x+1)-qry(0,x+1);
	for(int v:g[u])if(v!=fa)dfs2(v,u);
	if(u>1)mdf(1,id[u][1],-1);
	mdf(0,id[u][0],-1);
}
void solve()
{
	dfs(1,0);
	priority_queue<P>q;
	for(int i=1;i<=n;i++)
	{
		if(i==1)d[i]=g[i].size();
		else d[i]=g[i].size()-1;
		if(!d[i])q.push({i,0});
		if(i>1)
		{
			d1[i]=g[f[i]].size()-1;
			if(!d1[i])q.push({i,1});
		}
	}
	T lst;
	while(q.size())
	{
		P _=q.top();
		int u=_.u,tp=_.tp;
		q.pop();
		if(!tp)
		{
			if(!(st[u][0]==lst))id[u][0]=++rk,lst=st[u][0];
			else id[u][0]=rk;
			T x=st[u][0];
			x.ins(id[u][0],1);
			st[f[u]][0]=st[f[u]][0]+x;
			d[f[u]]--;
			if(!d[f[u]])q.push({f[u],0});
			for(int v:g[f[u]])if(v!=f[f[u]]&&v!=u)
			{
				st[v][1]=st[v][1]+x;
				d1[v]--;
				if(!d1[v])q.push({v,1});
			}
		}
		else
		{
			if(!(st[u][1]==lst))id[u][1]=++rk,lst=st[u][1];
			else id[u][1]=rk;
			T x=st[u][1];
			x.ins(id[u][1],1);
			for(int v:g[u])if(v!=f[u])
			{
				st[v][1]=st[v][1]+x;
				d1[v]--;
				if(!d1[v])q.push({v,1});
			}
		}
	}
	for(int i=1;i<=n;i++)suf[id[i][0]]++;
	for(int i=rk;i;i--)suf[i]+=suf[i+1];
	for(int i=1;i<=m;i++)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		rr[i]=r;
		if(s==t){ans[i]=0;continue;}
		int x=id[t][0];
		if(dfn[s]>=dfn[t]&&dfn[s]<=ed[t])x=id[kth(s,dep[s]-dep[t]-1)][1];
		ans[i]=suf[x+1]+1;
		vec[s].push_back({i,x});
	}
	dfs2(1,0);
	for(int i=1;i<=m;i++)
	{
		if(ans[i]<rr[i])puts("1");
		else puts("0");
	}
}
}
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	cin>>cid>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	cin>>m;
	if(cid==1)Sub1::solve();
	else if(cid==2)Sub2::solve();
	else SubB::solve();
}
