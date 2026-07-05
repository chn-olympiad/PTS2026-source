#include<bits/stdc++.h>
using namespace std;
#define fi first
#define se second
#define pb push_back
#define eb emplace_back
#define lowbit(x) (x&(-x))
#define popcount(x) __builtin_popcount(x)
#define clr(a,n) memset(a,0,(n)<<2)
#define cpy(a,b,n) memcpy(a,b,(n)<<2)
typedef long long ll;
constexpr int N=100005,mod=998244853,C=41;
vector<int>e[N],rr[N*2];
ll pw[N*2];
int dfn[N],d[N],nxt[N],dep[N],p[20][N],fa[N],lg[N],rt[N],rt2[N][2],f[N],g[N],sz[N],son[N],top[N],n,t,q,R,V;
namespace SGT{
	struct node{
		int v,ls,rs;
		void pushup();
	}a[N*300];
	void node::pushup()
	{
		v=a[ls].v+a[rs].v;
	}
	int nd;
	void add(const int x,const int d,int &k,const int l=1,const int r=V)
	{
		++nd,a[nd]=a[k],k=nd;
		if(l==r)
		{
			a[k].v+=d;
			return;
		}
		if(x<=(l+r>>1))
			add(x,d,a[k].ls,l,l+r>>1);
		else
			add(x,d,a[k].rs,l+r+2>>1,r);
		a[k].v=(a[a[k].rs].v*pw[r-l+2>>1]+a[a[k].ls].v)%mod;
	}
	int cmp(const int x,const int y,const int l=1,const int r=V)
	{
		if(a[x].v==a[y].v)
			return 0;
		if(!x)
			return -1;
		if(!y)
			return 1;
		if(l==r)
			return a[x].v<a[y].v?-1:1;
		int u=cmp(a[x].rs,a[y].rs,l+r+2>>1,r);
		if(u)
			return u;
		return cmp(a[x].ls,a[y].ls,l,l+r>>1);
	}
	void add2(const int x,const int d,int &k,const int l=1,const int r=V)
	{
		++nd,a[nd]=a[k],k=nd;
		a[k].v+=d;
		if(l==r)
			return;
		if(x<=(l+r>>1))
			add2(x,d,a[k].ls,l,l+r>>1);
		else
			add2(x,d,a[k].rs,l+r+2>>1,r);
	}
	int find(const int x,const int k,const int l=1,const int r=V)
	{
		if(l==r)
			return l;
		//cerr<<a[k].v<<' '<<k<<' '<<a[k].ls<<' '<<a[k].rs<<' '<<l<<' '<<r<<"**\n";
		if(a[a[k].ls].v>=x)
			return find(x,a[k].ls,l,l+r>>1);
		else
			return find(x-a[a[k].ls].v,a[k].rs,l+r+2>>1,r);
	}
	int query(const int l,const int r,const int k,const int L=1,const int R=V)
	{
		if(!k||L>r||R<l)
			return 0;
		if(L>=l&&R<=r)
			return a[k].v;
		return query(l,r,a[k].ls,L,L+R>>1)+query(l,r,a[k].rs,L+R+2>>1,R);
	}
}
struct st{
	int x;
};
bool operator<(const st &x,const st &y)
{
	return SGT::cmp(x.x,y.x)>0;
}
priority_queue<pair<st,pair<int,int> > >Q;
void dfs(const int k)
{
	dep[k]=dep[fa[k]]+1,sz[k]=1;
	//cerr<<k<<' '<<fa[k]<<'\n';
	for(int i:e[k])
		if(i!=fa[k])
		{
			fa[i]=k,dfs(i),sz[k]+=sz[i];
			if(sz[i]>sz[son[k]])
				son[k]=i;
		}
}
void dfs2(const int k)
{
	dfn[k]=++t,p[0][t]=k;
	if(son[fa[k]]==k)
		top[k]=top[fa[k]];
	else
		top[k]=k;
	if(!son[k])
		return;
	dfs2(son[k]);
	for(int i:e[k])
		if(i!=fa[k]&&i!=son[k])
			dfs2(i);
}
int LCA(int u,int v)
{
	if(u==v)
		return u;
	u=dfn[u],v=dfn[v];
	if(u>v)
		swap(u,v);
	int w=lg[v-u++];
	return fa[dep[p[w][u]]<dep[p[w][v-(1<<w)+1]]?p[w][u]:p[w][v-(1<<w)+1]];
}
int LCA2(int u,int v)
{
	u=dfn[u],v=dfn[v];
	if(u>v)
		swap(u,v);
	int w=lg[v-u++];
	return dep[p[w][u]]<dep[p[w][v-(1<<w)+1]]?p[w][u]:p[w][v-(1<<w)+1];
}
namespace sub1{
	void solve()
	{
		int s,t,o1,o2,r;
		while(q--)
		{
			cin>>s>>t>>o1>>o2>>r;
			if(s==t)
				cout<<"1\n";
			else if(o1&&o2)
				cout<<dep[s]+dep[t]-2*dep[LCA(s,t)]+1<<'\n';
			else if(!o1&&!o2)
				cout<<"0\n";
			else
				cout<<"1\n";
		}
	}
}
int& h(const int x,const int y)
{
	return fa[x]==y?f[x]:g[y];
} 
void upd(const int u,const int k,const int x)
{
	//cerr<<u<<' '<<k<<'\n';
	--d[k],SGT::add(x,1,rt[k]),nxt[k]^=u;
	if(d[k]==1)
		Q.emplace(st{rt[k]},make_pair(k,nxt[k]));
	if(!d[k])
	{
		int v;
		for(int i:e[k])
			if(i!=u)
			{
				v=rt[k];
				SGT::add(i==fa[k]?g[k]:f[i],-1,v),Q.emplace(st{v},make_pair(k,i));
			}
	}
}
void dfs3(const int k)
{
	rt[k]=rt[fa[k]],rt2[k][0]=rt2[fa[k]][0],rt2[k][1]=rt2[fa[k]][1];
	//cerr<<"()"<<SGT::a[rt[k]].v<<'\n';
	if(k!=R)
		SGT::add2(f[k],-1,rt[k]),SGT::add2(g[k],1,rt[k]);
	SGT::add2(f[k],1,rt2[k][0]),SGT::add2(g[k],1,rt2[k][1]);
	//cerr<<"()"<<SGT::a[rt[k]].v<<'\n';
	for(int i:e[k])
		if(i!=fa[k])
			dfs3(i);
}
void init()
{
	V=2*n;
	pw[0]=1;
	for(int i=1;i<=V;++i)
		pw[i]=pw[i-1]*C%mod;
	for(int i=1;i<=n;++i)
		if(e[i].size()==1)
			f[i]=1,upd(i,fa[i],1);
	int pre=0,u,v,rk=1;
	while(!Q.empty())
	{
		u=Q.top().se.fi,v=Q.top().se.se;
		h(u,v)=SGT::cmp(pre,Q.top().fi.x)?++rk:rk;
		pre=Q.top().fi.x,Q.pop();
		upd(u,v,h(u,v));
	}
	SGT::nd=0;
	f[R]=++rk;
	//cerr<<"*\n";
	for(int i=1;i<=n;++i)
		f[i]=rk+1-f[i],g[i]=rk+1-g[i];//,cerr<<i<<':'<<rk+1-f[i]<<'\n';
	for(int i=1;i<=n;++i)
		SGT::add2(f[i],1,rt[0]);
	dfs3(R);
//	for(int i=1;i<=n;++i)
//	rt2[i][0]=rt2[i-1][0],rt2[i][1]=rt2[i-1][1],SGT::add2(f[p[0][i]],1,rt2[i][0]),SGT::add2(g[p[0][i]],1,rt2[i][0]);
}
int qu(const int s,const int t,const int lim)
{
	if(t==s)
		return 1;
	if(dfn[t]<=dfn[s]&&dfn[t]+sz[t]>dfn[s])
		return (g[LCA2(s,t)]<=lim);
	else
		return (f[t]<=lim);
}
int qu2(const int s,const int t,const int lim)
{
	int w=LCA(s,t);
	int ans=SGT::query(1,lim,rt2[s][1])-SGT::query(1,lim,rt2[w][1])+SGT::query(1,lim,rt2[t][0])-SGT::query(1,lim,rt2[w][0]);
	return ans+1;
}
namespace A{
	void answer()
	{
		int s,t,o1,o2,r,lim,x,w,ans;
		for(int T=1;T<=q;++T)
		{
			cin>>s>>t>>o1>>o2>>r;
			lim=SGT::find(r,rt[s]);
			if(t==s)
			{
				cout<<"1\n";
				continue;
			}
			//cerr<<"*"<<lim<<'\n';
			if(!o2)
				cout<<qu(s,t,lim)<<'\n';
			else
			{
				cout<<qu2(s,t,lim)<<'\n';
				//while(top[x]!=top[w])
				//	ans+=SGT::query(1,lim,rt[1][dfn[x]-1])SGT::query(1,lim,rt[1][dfn[top[x]]])-,x=fa[top[x]];
				//ans+=SGT::query(1,lim,rt[1][dfn[top[x]]])-SGT::query(1,lim,rt[1][dfn[x]-1])
			}
		}
	}
}
namespace B{
	void answer()
	{
		int s,t,o1,o2,r,lim,x,y,ans,m=q;
		vector<int>p{},q{};
		while(m--)
		{
			cin>>s>>t>>o1>>o2>>r,ans=0;
			p.clear(),q.clear();
			if(!o1)
				p.pb(s);
			else
			{
				x=s,y=t;
				if(dep[x]<dep[y])
					swap(x,y);
				while(dep[x]>dep[y])
					p.pb(x),x=fa[x];
				while(x!=y)
					p.pb(x),p.pb(y),x=fa[x],y=fa[y];
				p.pb(x);
			}
			swap(p,q);
			if(!o2)
				p.pb(t);
			else
			{
				x=s,y=t;
				if(dep[x]<dep[y])
					swap(x,y);
				while(dep[x]>dep[y])
					p.pb(x),x=fa[x];
				while(x!=y)
					p.pb(x),p.pb(y),x=fa[x],y=fa[y];
				p.pb(x);
			}
			for(int x:q)
			{
				lim=SGT::find(r,rt[x]);
				if(o2)
					ans+=qu2(x,s,lim)+qu2(x,t,lim)-1;
				else
					ans+=qu(x,p.back(),lim);
				//for(int y:p)
					//cerr<<x<<','<<y<<'\n',
				//	ans+=qu(x,y,lim);
			}
			cout<<ans<<'\n';
		}
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int c,u,v;
	cin>>c>>n;
	for(int i=1;i<n;++i)
		cin>>u>>v,e[u].push_back(v),e[v].push_back(u),++d[u],++d[v],lg[i+1]=lg[i+1>>1]+1,nxt[u]^=v,nxt[v]^=u;
	R=1;
	while(d[R]==1)
		++R;
	cin>>q;
	dfs(R),dfs2(R);
	for(int j=1;j<=lg[n];++j)
		for(int i=1;i+(1<<j)-1<=n;++i)
			p[j][i]=dep[p[j-1][i]]<dep[p[j-1][i+(1<<j-1)]]?p[j-1][i]:p[j-1][i+(1<<j-1)];
	if(c==2)
	{
		sub1::solve();
		return 0;
	}
	init();
	if(c==1||c==18||c==19)
		B::answer();
	else
		A::answer();
	return 0;
}
//-fsanitize=address,undefined 
