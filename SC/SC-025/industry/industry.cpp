#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
#define pb push_back
#define pii pair<int,int>
#define mp make_pair
using namespace std;
const int N=1e5+10;
int used,id;
mt19937_64 rd(chrono::system_clock::now().time_since_epoch().count());
int rand(int l,int r){return l>r?0:rd()%(r-l+1)+l;}
int n,m;
vector<int>edge[N];
string s[N];
int dep[N];
void check(int u,int fa,int que,int&cnt)
{
	if(dep[u]>dep[que])
	{
		cnt++;
		for(auto v:edge[u])
		if(v!=fa)check(v,u,que,cnt);
	}
	else
	{
		s[u]="";
		vector<string>vec;
		for(auto v:edge[u])
		if(v!=fa)
		{
			check(v,u,que,cnt);
			vec.pb(s[v]);
		}
		sort(vec.begin(),vec.end());
		reverse(vec.begin(),vec.end());
		s[u]+="1";
		for(auto c:vec)s[u]+=c;
		s[u]+="0";
	}
}
void init(int u,int fa)
{
	dep[u]=1;
	for(auto v:edge[u])
	if(v!=fa)
	{
		init(v,u);
		dep[u]=max(dep[u],dep[v]+1);
	}
}
int F[N][18];
int dept[N];
void dfs1(int u,int fa)
{
	dept[u]=dept[fa]+1;
	F[u][0]=fa;
	rep(i,1,17)
	F[u][i]=F[F[u][i-1]][i-1];
	for(auto v:edge[u])
	if(v!=fa)dfs1(v,u);
}
int lca(int x,int y)
{
	if(x==y)return x;
	if(dept[x]<dept[y])swap(x,y);
	per(i,17,0)
	if(dept[F[x][i]]>=dept[y])x=F[x][i];
	if(x==y)return x;
	per(i,17,0)
	if(F[x][i]!=F[y][i])
	{
		x=F[x][i];
		y=F[y][i];
	}
	return F[x][0];
}
int sol(int x,int y,int r,int rt)
{
	int cnt=0;
	if(x==rt)
	{
		if(y==x)cnt=1;
		else cnt=2;
	}
	else
	{
		if(y==x)cnt=1;
		else if(y==rt)cnt=2;
		else cnt=3;
	}
	return cnt<=r;
}
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>id;
	cin>>n;
	rep(i,2,n)
	{
		int u,v;
//		u=rand(1,i-1),v=i;
		cin>>u>>v;
		edge[u].pb(v);
		edge[v].pb(u);
	}
	dfs1(1,0);
	cin>>m;
	int rt=1;
	rep(i,1,n)if(edge[i].size()!=1)rt=i;
	while(m--)
	{
		int x,y,ox,oy,r;
		cin>>x>>y>>ox>>oy>>r;
		if(r==1)
		{
			if(ox==1&&oy==1)
			{
				cout<<dept[x]+dept[y]-2*dept[lca(x,y)]+1<<'\n';
			}
			else if(!ox&&!oy)
			{
				cout<<(x==y)<<'\n';
			}
			else cout<<"1\n";
		}
		else if(id==1)
		{
			int g=lca(x,y);
			int now=x;
			basic_string<int>vec;
			while(now!=g)	
			{
				vec.push_back(now);
				now=F[now][0];
			}
			now=y;
			while(now!=g)	
			{
				vec.push_back(now);
				now=F[now][0];
			}
			vec.pb(g);
			basic_string<int>optx,opty;
			if(ox)optx=vec;
			else optx.push_back(x);
			if(oy)opty=vec;
			else opty.push_back(y);
			int ans=0;
//			cerr<<optx.size()<<" "<<opty.size()<<'\n';
			for(auto u:optx)
			for(auto v:opty)
			ans+=sol(u,v,r,rt);
			cout<<ans<<'\n';
		}
//		else if(r==2)
//		{
//			if(x==y)
//			{
//				cout<<"1\n";
//			}
//			else
//			{
//				
//			}
//		}
		else if(!ox&&!oy)
		{
			init(x,0);
			int cnt=1;
			check(x,0,y,cnt);
			rep(u,1,n)
			if(dep[u]==dep[y])cnt+=(s[u]>s[y]);
			if(cnt<=r)cout<<"1\n";
			else cout<<"0\n";
		}
	}
//	rep(x,1,n)
//	{
//		cout<<"_________________\n";
//		dfs(x,0);
//		rep(i,1,n)
//		rep(j,1,n)
//		cout<<(s[i]>s[j]?1:(s[i]==s[j]?0:-1))<<(j==n?"\n":" ");
//		
//		rep(i,1,n)
//		rep(j,1,n)
//		cmp1[i][j]=-2;
//		dfs2(x,0);
//		rep(i,1,n)
//		rep(j,1,n)
//		if(cmp(i,j)!=(s[i]>s[j]?1:(s[i]==s[j]?0:-1)))
//		{
//			cout<<x<<" "<<i<<" "<<j<<'\n';
//			exit(0);
//		}
//	}
}
/*

递归定义了一个比较大小的过程。

首先，归纳证明一下，子树深度更大的一定排在前边。

显然，比较两个深度为 x,x-1 的时候，如果假设成立，则我们比较的是两个最大的元素，显然各自为 x-1,x-2

当比较 1,0 的时候显然成立。

猜测两个树相等当且仅当两个树同构，举不出反例。这个应该严格强于树同构来着？

归纳证明，比较两个树的时候，猜测只用比较直系儿子。

为什么？如果直系儿子都相等，则说明直系儿子都同构，那么后边的比较都是无意义的。

所以等价于树同构。猜一手比较括号序。

A性质中，分讨论一下即可。x在根上时，x最大，其他都一样小。否则，x最大，根其次，其他最小。

r=1的时候，x=y的时候满足 f(x,y)=1

n^2就是容易的了。

我们只需要比较深度相同的节点。其他都是 $O(1)$ 得出相对关系。

我们其实并不关注实际排序，我们先按照深度排序之后，对于

本质不同的子树只有 2n 个，如果我们能用ds表示出来其字符串内容，则排序之后，我们可以换根动态维护当前比 y 更大的子树。O(log) 询问y的排名。

可持久化平衡树？nlogn次比较字典序，一次log^2的复杂度。

*/