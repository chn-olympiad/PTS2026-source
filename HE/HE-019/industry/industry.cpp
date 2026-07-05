#include<bits/stdc++.h>
#define pi pair<string,int>
#define fi first
#define se second
#define mk make_pair
using namespace std;
const int N=1e5+5;
int n,q,deg[N],son[N],fa[N],dep[N],tp[N],siz[N],head[N],num;
struct edge{
	int to,next;
}g[N*2];
void addd(int u,int v)
{
	num++;
	g[num].to=v;
	g[num].next=head[u];
	head[u]=num;
}
void dfs(int u)
{
	siz[u]=1;
	for(int i=head[u];i;i=g[i].next)
	{
		int v=g[i].to;
		if(v==fa[u]) continue;
		fa[v]=u;
		dep[v]=dep[u]+1;
		dfs(v);
		siz[u]+=siz[v];
		if(siz[v]>siz[son[u]]) son[u]=v;
	}
}
void dfs1(int u)
{
	if(son[fa[u]]==u) tp[u]=tp[fa[u]];
	else tp[u]=u;
	for(int i=head[u];i;i=g[i].next)
	{
		int v=g[i].to;
		if(v==fa[u]) continue;
		dfs1(v);
	}
}
int lca(int u,int v)
{
	while(tp[u]!=tp[v])
	{
		if(dep[tp[u]]>dep[tp[v]]) swap(u,v);
		v=fa[tp[v]];
	}
	if(dep[u]>dep[v]) swap(u,v);
	return u;
}
string a[2005][2005];
int rk[15][15];
void dfs2(int u,int fa,int bl)
{
	a[bl][u]+="(";
	vector<string> s;
	for(int i=head[u];i;i=g[i].next)
	{
		int v=g[i].to;
		if(v==fa) continue;
		dfs2(v,u,bl);
		s.push_back(a[bl][v]);
	}
	sort(s.begin(),s.end());
	for(string v:s)
		a[bl][u]+=v;
	a[bl][u]+=")";
}
string in[2005],out[2005];
pi b[4005];
int L[2005],tim,R[2005],nw[2005][2];
void dfs3(int u,int fa)
{
	L[u]=++tim;
	in[u]+="(";
	vector<string> s;
	for(int i=head[u];i;i=g[i].next)
	{
		int v=g[i].to;
		if(v==fa) continue;
		dep[v]=dep[u]+1;
		dfs3(v,u);
		s.push_back(in[v]);
	}
	sort(s.begin(),s.end());
	for(string v:s)
		in[u]+=v;
	in[u]+=")";
	R[u]=tim;
}
void dfs4(int u,int fa)
{
	if(fa==0) out[u]=in[u];
	else
	{
		out[u]+="(";
		int z=fa;
		vector<string> s;
		for(int i=head[z];i;i=g[i].next)
		{
			int v=g[i].to;
			if(v==u) continue;
			s.push_back((dep[v]<dep[z]?out[z]:in[v]));
		}
		sort(s.begin(),s.end());
		for(string v:s)
			out[u]+=v;
		out[u]+=")";
	}
	for(int i=head[u];i;i=g[i].next)
	{
		int v=g[i].to;
		if(v==fa) continue;
		dfs4(v,u);
	}
}
bool check(int u,int v)
{
	return L[u]<=L[v]&&R[u]>=L[v];
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int mx=0;
	int c;
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		deg[u]++,deg[v]++;
		addd(u,v),addd(v,u);
	}
//	for(int i=1;i<=n;i++)	
//		mx=max(mx,deg[i]);
//	cerr<<mx<<endl;
//	dfs(1);
//	mx=0;
//	for(int i=1;i<=n;i++)
//		mx=max(mx,dep[i]);
//	cerr<<mx<<endl;
	cin>>q;
	//cerr<<":OK"<<c<<endl;
//	cerr<<c<<endl;
	if(c==1)
	{
		int p=1;
		for(int i=1;i<=n;i++)
			if(deg[i]>1) p=i;
		if(n==2)
		{
			while(q--)
			{
				int s,t,ox,oy,r;
				cin>>s>>t>>ox>>oy>>r;
				if(s==t) cout<<1<<'\n';
				else
				{
					if(ox+oy==2)
						cout<<4<<endl;
					else if(ox+oy==1)
						cout<<(r>=2?2:1)<<'\n';
					else
						cout<<(r>=2)<<'\n';
				}
			}
		}
		else
		{
			while(q--)
			{
				int s,t,ox,oy,r;
				cin>>s>>t>>ox>>oy>>r;
				vector<int> to;
				if(s==t)
				{
					cout<<1<<'\n';
				//	continue;
				}
				else
				{
					if(s!=p&&t!=p)
						to.push_back(0),to.push_back(1),to.push_back(0);
					else
					{
						if(s==p) to.push_back(1),to.push_back(0);
						else to.push_back(0),to.push_back(1);
					}
					int ans=0;
					for(int i=0;i<(ox?to.size():1);i++)
					{
						for(int j=(oy?0:to.size()-1);j<to.size();j++)
						{
							if(i==j) ans++;
							else if(to[i]+to[j]==0) ans+=(r>=3);
							else 
								ans+=(r>=2);
						}
					}
					cout<<ans<<'\n';
				}
			}
		}
	}
	else if(c==2)
	{
		dfs(1),dfs1(1);
		while(q--)
		{
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==1&&oy==1)
				cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<'\n';
			else if(ox+oy==1||(ox+oy==0&&s==t))
				cout<<1<<'\n';
			else 
				cout<<0<<'\n';
		}
	}
	else if(c==5||c==6)
	{
	//	cerr<<n<<' '<<q<<endl;
		for(int u=1;u<=n;u++)
		{
			dfs2(u,0,u);
		//	cerr<<u<<endl;
			for(int i=1;i<=n;i++)
			{
				rk[u][i]=1;
				for(int j=1;j<=n;j++)
					rk[u][i]+=(a[u][j]<a[u][i]);
			}
		}
		while(q--)
		{
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			cout<<(rk[s][t]<=r)<<'\n';
		}
		
	}
	else if(c==7||c==8)
	{
//		cerr<<"OK"<<endl;
//		for(int u=1;u<=n;u++)
//		{
//			dfs2(u,0,u);
////			for(int i=1;i<=n;i++)
////			{
////				rk[u][i]=1;
////				for(int j=1;j<=n;j++)
////					rk[u][i]+=(a[u][j]<a[u][i]);
////			}
//		}
		dfs3(1,0);
		dfs4(1,0);
		for(int i=1;i<=n;i++) b[i]=mk(in[i],i);
		for(int i=2;i<=n;i++) b[n+i-1]=mk(out[i],-i);
//		for(int u=1;u<=n;u++)
//		{
//			dfs2(u,0,u);
//			for(int i=1;i<=n;i++)
//			{
//				if(u==i) continue;
//				if(check(i,u))
//				{
//					int p=0;
//					for(int j=head[i];j;j=g[j].next)
//					{
//						int v=g[j].to;
//						if(dep[v]==dep[i]+1&&check(v,u))
//						{
//							p=v;
//							break;
//						}
//					}
//					assert(p);
//					assert(out[p]==a[u][i]);
//				}
//				else 
//					assert(in[i]==a[u][i]);
//			}
//		}
//		for(int i=1;i<=n;i++) cout<<in[i]<<endl;
//		cout<<":"<<endl;
//		for(int i=2;i<=n;i++) cout<<out[i]<<endl;
		sort(b+1,b+n*2);
		int lst=0;
		for(int i=1;i<n*2;i++)
		{
			if(b[i].fi!=b[i-1].fi) lst=i;
			nw[abs(b[i].se)][b[i].se<0]=lst;
		}
		//cerr<<"OK"<<endl;
		while(q--)
		{
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(s==t)
			{
				cout<<1<<'\n';
			}
			else
			{
				int p=0;
				for(int i=head[t];i;i=g[i].next)
				{
					int v=g[i].to;
					if(dep[v]>dep[t]&&check(v,s))
					{
						p=v;
						break;
					}
				}
				//assert((p==0&&!check(t,s))||(p&&check(t,s)));
				int cnt=1;
				if(p==0)
				{
					
					for(int i=2;i<=n;i++)
					{
						
						if(nw[i][check(i,s)]<nw[t][0]) cnt++;
					}
				}
				else
				{
					for(int i=2;i<=n;i++)
					{
						if(nw[i][check(i,s)]<nw[p][1]) cnt++;
					}
				}
				cout<<(cnt+1<=r)<<'\n';
				
			}
		}
	}
} 
