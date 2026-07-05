#include<bits/stdc++.h>
#define int long long
using namespace std;
bool Mst;
const int N=1e5+10;
int tid,n,q;
int du[N];
vector<int> e[N];

namespace sub1{
	int rt=0;
	int getrk(int x,int y)
	{
		if(x==rt)
		{
			return y==rt?1:2;
		}
		if(x==y) return 1;
		if(y==rt) return 2;
		return 3;
	}
	void solve()
	{
		for(int i=1;i<=n;i++)
		{
			if(du[i]==n-1) rt=i;
		}
//		cerr<<rt<<"\n";
		cin>>q;
		for(int i=1;i<=q;i++)
		{
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			vector<int> p,p1;
			if(!ox) p.push_back(s);
			else
			{
				p.push_back(s);
				if(s!=t)
				{
					p.push_back(t);
					if(s!=rt && t!=rt) p.push_back(rt);
				}
			}
			if(!oy) p1.push_back(t);
			else
			{
				p1.push_back(s);
				if(s!=t)
				{
					p1.push_back(t);
					if(s!=rt && t!=rt) p1.push_back(rt);
				}
			}
			int cnt=0;
			for(int i:p)
			{
				for(int j:p1)
				{
					cnt+=getrk(i,j)<=r;
				}
			}
			cout<<cnt<<"\n";
		}
	}
}

namespace sub2{
	int fa[N][21];
	int dep[N];
	void dfs(int x)
	{
		for(int i:e[x])
		{
			if(i==fa[x][0]) continue;
			fa[i][0]=x;
			dep[i]=dep[x]+1;
			dfs(i);
		}
	}
	int lca(int x,int y)
	{
		if(dep[x]<dep[y]) swap(x,y);
		for(int i=20;i>=0;i--)
		{
			if(dep[x]-(1<<i)>=dep[y]) x=fa[x][i];
		}
		for(int i=20;i>=0;i--)
		{
			if(fa[x][i]!=fa[y][i]) x=fa[x][i],y=fa[y][i];
		}
		if(x!=y) x=fa[x][0],y=fa[y][0];
		return x;
	}
	void solve()
	{
		dfs(1);
		for(int j=1;j<=20;j++)
		{
			for(int i=1;i<=n;i++) fa[i][j]=fa[fa[i][j-1]][j-1];
		}
		cin>>q;
		for(int i=1;i<=n;i++)
		{
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(!ox && !oy)
			{
				cout<<(s==t)<<"\n";
			}
			else
			if(!ox || !oy)
			{
				cout<<"1\n";
			}
			else
			{
				int z=lca(s,t);
				cout<<(dep[s]+dep[t]-2*dep[z]+1)<<"\n";
			}
		}
	}
}

namespace sub3{
	int mxd[N*2];
	int ord[N*2];
	int fa[N];
	vector<int> ins[N];
	vector<int> son[N*2];
	void dfs(int x)
	{
		for(int i:e[x])
		{
			if(i==fa[x]) continue;
			son[x].push_back(i); 
			fa[i]=x;
			dfs(i);
			mxd[x]=max(mxd[x],mxd[i]+1);
		}
		ins[mxd[x]].push_back(x);
	}
	void dfs1(int x)
	{
		for(int i:e[x])
		{
			if(i==fa[x]) continue;
			if(x!=1)
			{
				son[i+n].push_back(x+n);
				mxd[i+n]=max(mxd[i+n],mxd[x+n]+1);
			}
			for(int j:e[x])
			{
				if(j!=fa[x] && j!=i)
				{
					son[i+n].push_back(j);
					mxd[i+n]=max(mxd[i+n],mxd[j]+1);
				}
			}
			ins[mxd[i+n]].push_back(i+n);
		}
		for(int i:e[x])
		{
			if(i==fa[x]) continue;
			dfs1(i);
		}
	}
	bool cmp(int x,int y)
	{
		return ord[x]>ord[y];
	}
	bool cmp1(int x,int y)
	{
		int p=son[x].size();
		int q=son[y].size();
		for(int i=0;i<min(p,q);i++)
		{
			int xx=son[x][i],yy=son[y][i];
			if(ord[xx]!=ord[yy])
			{
				return ord[xx]<ord[yy];
			}
		}
		return p<q;
	}
	bool eq(int x,int y)
	{
		int p=son[x].size();
		int q=son[y].size();
		for(int i=0;i<min(p,q);i++)
		{
			int xx=son[x][i],yy=son[y][i];
			if(ord[xx]!=ord[yy])
			{
				return 0;
			}
		}
		return (p==q);
	}
	void solve()
	{
		dfs(1);
		dfs1(1);
		//dfs
		int tot=0;
		for(int i=0;i<=n;i++)
		{
			for(int j:ins[i])
			{
				sort(son[j].begin(),son[j].end(),cmp); 
			}
			sort(ins[i].begin(),ins[i].end(),cmp1);
			int pr=0,len=ins[i].size();
			for(int p=0;p<len;p++)
			{
				int j=ins[i][p];
				if(!p || !eq(j,pr))
				{
					tot++;
				}
				ord[j]=tot;
				pr=j;
			}
		}
		//sort
		cin>>q;
		for(int i=1;i<=q;i++)
		{
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r; 
			if(s==t)
			{
				cout<<"1\n";
				continue;
			}
			int v=ord[t];
			for(int j=s;j>1;j=fa[j])
			{
				if(fa[j]==t) v=ord[j+n];
			}
			int rk=0;
			for(int j=1;j<=n;j++)
			{
				rk+=ord[j]>v || (j==s);
			}
			for(int j=s;j>1;j=fa[j])
			{
				rk-=ord[fa[j]]>v;
				rk+=ord[j+n]>v;
			}
			cout<<(rk+1<=r)<<"\n";
			continue;
		}
		//query
	}
}

namespace sub4{
	struct SGT{
		int rt[N];
		int tot=1;
		int sum[N*50],ls[N*50],rs[N*50];
		void update(int l,int r,int bh,int bh1,int x,int z)
		{
			ls[bh1]=ls[bh],rs[bh1]=rs[bh];
			if(l==r)
			{
				sum[bh]+=z;
				return;
			}
			int mid=(l+r)>>1;
			if(x<=mid)
			{
				if(!ls[bh1]) ls[bh1]=++tot;
				update(l,mid,ls[bh],ls[bh1],x,z);
			}
			else
			{
				if(!rs[bh1]) rs[bh1]=++tot;
				update(mid+1,r,rs[bh],rs[bh1],x,z); 
			}
			sum[bh1]=sum[ls[bh1]]+sum[rs[bh1]];
		}
		int query(int l,int r,int bh,int x,int y)
		{
			if(x>r || y<l) return 0;
			if(!bh) return 0;
			if(l>=x && r<=y) return sum[bh];
			int mid=(l+r)>>1;
			return query(l,mid,ls[bh],x,y)+query(mid+1,r,rs[bh],x,y);
		}
	}f,g;
	int mxd[N*2],dep[N];
	int ord[N*2];
	int fa[N];
	vector<int> ins[N];
	vector<int> son[N*2];
	vector<int> son1[N];//son and g(fa)
	vector<int> hx[N],hx1[N];
	int id[N*2];
	bool vis[N];
	int F(int x)
	{
		x^=x<<13;
		x^=x>>1;
		x^=x<<24;
		x^=x>>13;
		return x;
	}
	int siz[N],mxson[N];
	void dfs(int x)
	{
		if(x!=1) son1[x].push_back(x+n);
		int mx=0;
		siz[x]=1;
		for(int i:e[x])
		{
			if(i==fa[x]) continue;
			dep[i]=dep[x]+1;
			son[x].push_back(i);
			son1[x].push_back(i);
			fa[i]=x;
			dfs(i);
			mxd[x]=max(mxd[x],mxd[i]+1);
			siz[x]=siz[x]+siz[i];
			if(siz[i]>mx) mx=siz[i],mxson[x]=i;
		}
		ins[mxd[x]].push_back(x);
	}
	void dfs1(int x)
	{
		for(int i:e[x])
		{
			if(i==fa[x]) continue;
			if(x!=1)
			{
				son[i+n].push_back(x+n);
				mxd[i+n]=max(mxd[i+n],mxd[x+n]+1);
			}
			for(int j:e[x])
			{
				if(j!=fa[x] && j!=i)
				{
					son[i+n].push_back(j);
					mxd[i+n]=max(mxd[i+n],mxd[j]+1);
				}
			}
			ins[mxd[i+n]].push_back(i+n);
		}
		for(int i:e[x])
		{
			if(i==fa[x]) continue;
			dfs1(i);
		}
	}
	int dfn[N],top[N],totdfn;
	int ddfn[N];
	void dfs2(int x,int tp)
	{
		top[x]=tp;
		dfn[x]=++totdfn;
		ddfn[totdfn]=x;
		if(mxson[x]) dfs2(mxson[x],tp);
		for(int i:e[x])
		{
			if(dfn[i]) return;
			dfs2(i,i);
		}
	}
	bool cmp(int x,int y)
	{
		return ord[x]>ord[y];
	}
	int get(int x,int k)
	{
		if(x<=n) return hx[x][k];
		int f=fa[x-n];
		int res=hx1[f][k];
		if(k>=id[x-n]) res=hx1[f][k+1]-F(ord[x-n]);
		return res;
	}
	bool cmp1(int x,int y)
	{
		int fx=0,fy=0;
		if(x>n) fx=fa[x-n];
		if(y>n) fy=fa[y-n];
		int p=x<=n?son[x].size():son[fx].size()-(fx==1);
		int q=y<=n?son[y].size():son[fy].size()-(fy==1);
		int l=0,r=min(p,q)-1;
		if(r<0 || get(x,r)==get(y,r)) return p<q;
		while(l<r)
		{
			int mid=(l+r)>>1;
			if(get(x,mid)==get(y,mid)) l=mid+1;
			else r=mid; 
		}
		int i=l;
		int xx=x<=n?son[x][i]:son1[fx][i+(i>=id[x-n])];
		int yy=y<=n?son[y][i]:son1[fy][i+(i>=id[y-n])];
		return ord[xx]<ord[yy];
	}
	bool eq(int x,int y)
	{
		int fx=0,fy=0;
		if(x>n) fx=fa[x-n];
		if(y>n) fy=fa[y-n];
		int p=x<=n?son[x].size():son[fx].size()-(fx==1);
		int q=y<=n?son[y].size():son[fy].size()-(fy==1);
		int r=min(p,q)-1;
		if(r<0 || get(x,r)==get(y,r)) return p==q;
		return 0;
	}
	int cnt1[N*2];
	void solve()
	{
		dfs(1);
		dfs1(1);
		dfs2(1,1);
		//dfs
		int tot=0;
		for(int i=0;i<=n;i++)
		{
			for(int j:ins[i])
			{
				if(j>n)
				{
					int f=fa[j-n];
					if(!vis[f])
					{
						vis[f]=1;
						sort(son1[f].begin(),son1[f].end(),cmp);
						int len=son1[f].size();
						hx1[f].resize(len);
						for(int p=0;p<len;p++)
						{
							id[son1[f][p]]=p;
							hx1[f][p]=F(ord[son1[f][p]]);
							if(p) hx1[f][p]+=hx1[f][p-1];
						}
					}
				}
				else
				{
					sort(son[j].begin(),son[j].end(),cmp);
					int len=son[j].size();
					hx[j].resize(len);
					for(int p=0;p<len;p++)
					{
						hx[j][p]=F(ord[son[j][p]]);
						if(p) hx[j][p]+=hx[j][p-1];
					}
				}
			}
			sort(ins[i].begin(),ins[i].end(),cmp1);
			int pr=0,len=ins[i].size();
			for(int p=0;p<len;p++)
			{
				int j=ins[i][p];
				if(!p || !eq(j,pr))
				{
					tot++;
				}
				ord[j]=tot;
				pr=j;
			}
		}
//		cerr<<"----\n";
		for(int i=1;i<=n;i++)
		{
			cnt1[ord[i]]++;
		}
		for(int i=2*n;i>=0;i--)
		{
			cnt1[i]+=cnt1[i+1];
		}
//		for(int i=1;i<=n;i++)
//		{
//			f.rt[i]=++f.tot;
//			f.update(1,2*n,f.rt[i-1],f.rt[i],ord[ddfn[i]],1);
//		}
//		for(int i=1;i<=n;i++)
//		{
//			g.rt[i]=++g.tot;
//			g.update(1,2*n,g.rt[i-1],g.rt[i],ord[ddfn[i]+n],1);
//		}
		//sort
		cin>>q;
		for(int i=1;i<=q;i++)
		{
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(s==t)
			{
				cout<<"1\n";
				continue;
			}
			int v=ord[t];
			for(int j=s;j>1;j=fa[j])
			{
				if(fa[j]==t) v=ord[j+n];
			}
			int rk=(ord[s]<=v)+cnt1[v+1];
//			rk+=f.query(1,2*n,f.rt[n],v+1,2*n);
//			for(int j=1;j<=n;j++)
//			{
//				rk+=ord[j]>v;
//			}
			for(int j=s;j>1;j=fa[j])
			{
				rk-=ord[fa[j]]>v;
				rk+=ord[j+n]>v;
			}
			cout<<(rk+1<=r)<<"\n";
			continue;
		}
		//query
	}
}

bool Med;
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>tid;
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int x,y;
		cin>>x>>y;
		e[x].push_back(y);
		e[y].push_back(x);
		du[x]++,du[y]++;
	}
	if(tid==1)
	{
		sub1::solve();
		return 0;
	}
	if(tid==2)
	{
		sub2::solve();
		return 0;
	}
	if(tid>=5 && tid<=8)
	{
		sub3::solve();
		return 0;
	}
	if(tid<=11)
	{
		sub4::solve();
		return 0;
	}
}
/*
g++ industry.cpp -o industry
./industry 
*/
