#include<bits/stdc++.h>
#define inf 0x3f3f3f3f3f3f3f3f
#define N 100005
#define ull unsigned long long
using namespace std;
int read()
{
	int x=0,fl=1;char c=getchar();
	while(c!='-'&&(c<'0'||c>'9'))c=getchar();
	if(c=='-'){fl=-1;c=getchar();}
	while(c>='0'&&c<='9'){x=x*10+c-'0';c=getchar();}
	return x*fl;
}
int n;
vector<int>vec[N];
struct Solvea{
	int rt;
	vector<int>vecx,vecy;
	int check(int x,int y,int k)
	{
		if(x==y)return 1;
		if(x==rt)
		{
			if(k==1)return 0;
			return 1;
		}
		else
		{
			if(y==rt)
			{
				if(k==1)return 0;
				return 1;
			}
			if(k<=2)return 0;
			return 1;
		}
		return -inf;
	}
	void solve()
	{
		rt=0;
		for(int i=1;i<=n;i++)
			if((int)(vec[i].size())==n-1)
				rt=i;
		int m=read();
		for(int i=1;i<=m;i++)
		{
			int x=read(),y=read(),flx=read(),fly=read(),k=read();
			vecx.clear();vecy.clear();
			if(flx==0)vecx.push_back(x);
			else 
			{
				vecx.push_back(x);
				if(x!=y)vecx.push_back(y);
				if(x!=rt&&y!=rt)vecx.push_back(rt);
			}
			if(fly==0)vecy.push_back(y);
			else 
			{
				vecy.push_back(x);
				if(x!=y)vecy.push_back(y);
				if(x!=rt&&y!=rt)vecy.push_back(rt);
			}
			int ans=0;
			for(auto x:vecx)
				for(auto y:vecy)
					ans+=check(x,y,k);
			cout<<ans<<'\n';
		}
	}
}A;
int dep[N],fa[N],sz[N],son[N],top[N],dfn[N],dfi;
void dfs(int x)
{
	sz[x]=1;
	for(auto y:vec[x])
	{
		if(y==fa[x])continue;
		fa[y]=x;
		dep[y]=dep[x]+1;
		dfs(y);
		sz[x]+=sz[y];
		if(sz[y]>sz[son[x]])
			son[x]=y;
	}
	return ;
}
void dfsb(int x,int topp)
{
	top[x]=topp;
	dfn[x]=++dfi;
	if(son[x])dfsb(son[x],topp);
	for(auto y:vec[x])
		if(y!=fa[x]&&y!=son[x])
			dfsb(y,y);
}
int LCA(int x,int y)
{
	while(top[x]!=top[y])
	{
		if(dep[top[x]]>dep[top[y]])swap(x,y);
		y=fa[top[y]];
	}
	if(dep[x]>dep[y])swap(x,y);
	return x;
}
int deg[2005],p[2005],len[2005],rk[2005][2005],Vec[2005][2005];
bool cmp(int x,int y)
{
	return x>y;
}
struct Solveb{
	struct po{
		int x;
		bool operator<(po const&a)const
		{
			int A=x,B=a.x;
			int L=min(len[A],len[B]);
			for(int i=1;i<=L;i++)
				if(Vec[A][i]!=Vec[B][i])
					return Vec[A][i]<Vec[B][i];
			return len[A]<len[B];
		}
		bool operator>(po const&a)const
		{
			return a<po{x};
		}
	};
	priority_queue<po,vector<po>,greater<po> >pq;
	void init(int x)
	{
//		cout<<x<<' ';
		dep[x]=0;fa[x]=0;
		for(int i=1;i<=n;i++)son[i]=len[i]=0;
		dfs(x);
		for(int i=1;i<=n;i++)deg[fa[i]]++;
		p[0]=1;
		int lst=0;
		for(int i=1;i<=n;i++)
			if(deg[i]==0)
				pq.push(po{i});
		while(!pq.empty())
		{
			int x=pq.top().x;
			pq.pop();
			if(po{lst}<po{x})
				p[x]=p[lst]+1;
			else
				p[x]=p[lst];
			lst=x;
			if(fa[x])
			{
				Vec[fa[x]][++len[fa[x]]]=p[x];
				for(int i=1;i<=len[x];i++)
					Vec[fa[x]][++len[fa[x]]]=Vec[x][i];
				deg[fa[x]]--;
				if(deg[fa[x]]==0)
				{
					sort(Vec[fa[x]]+1,Vec[fa[x]]+1+len[fa[x]],cmp);
					pq.push(po{fa[x]});
				}
			}
		}
		for(int i=1;i<=n;i++)
		{
			for(int j=1;j<=n;j++)
				rk[x][i]+=p[j]>p[i];
			rk[x][i]++;
		}
		return ;
	}
	void solve()
	{
		for(int i=1;i<=n;i++)
			init(i);
		int m=read();
		for(int i=1;i<=m;i++)
		{
			int x=read(),y=read(),flx=read(),fly=read(),k=read();
			if(rk[x][y]<=k)cout<<1<<'\n';
			else cout<<0<<'\n';
		}
		return ;
	}
}B;
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c=read();
	n=read();
	for(int i=1;i<n;i++)
	{
		int x=read(),y=read();
		vec[x].push_back(y);
		vec[y].push_back(x);
	}
	if(c==1)
	{
		A.solve();
		return 0;
	}
	if(c==2)
	{
		dfs(1);dfsb(1,1);
		int m=read();
		for(int i=1;i<=m;i++)
		{
			int x=read(),y=read(),flx=read(),fly=read(),k=read();
			if(flx==1&&fly==1)cout<<dep[x]+dep[y]-2*dep[LCA(x,y)]+1<<'\n';
			if(flx==1&&fly==0)cout<<1<<'\n';
			if(flx==0&&fly==1)cout<<1<<'\n';
			if(flx==0&&fly==0)cout<<(x==y)<<'\n';
		}
		return 0;
	}
	if(c==5||c==6||c==7||c==8)
	{
		B.solve();
		return 0;
	}
	return 0;
}
/*
这我咋做啊（ 
只会r=1，菊花图和k=10（ 
严肃思考r=2但是毫无思路，感觉完蛋了（ 
只有16分。（ 
这暴力还不如追忆吧（ 
何意味（ 
严肃追忆追忆（ 
我去还有延时环节（ 
这更是何意味（ 
继续思考r=2 （ 
感觉做法都没有道理（ 
随机有用吗（思索
随即保证所有相邻点深度不同？
我感觉我再说梦话
那这个随机有什么用呢 
算了，还有不到10分钟了，不想了，累了 
深度只有log？
这个东西用处也不大啊
哦，可以用来写n=2000
但是我的log好像有点太多了（ 
完了，zh怎么还在写（压力
抑郁了（在地面上爬行.jpg 
突然发现两天6道题4道构造哎/jk（ 
*/ 
