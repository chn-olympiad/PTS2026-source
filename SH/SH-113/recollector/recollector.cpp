#include<bits/stdc++.h>
#define ll long long
using namespace std;

const int N=5003,Mod=998244353;
struct Node
{
	ll a,b;
}len[N][N],ans;
vector<int> tree[N];
int sz[N],fa[N];
int Min[N],Max[N],a[N];
ll zdgys(ll x,ll y)
{
	if(x==0)return y;
	return zdgys(y%x,x);
}
Node add(Node x,Node y)
{
	Node z;
	z.a=(x.a*y.b+x.b*y.a)%Mod;
	z.b=x.b*y.b%Mod;
//	cout<<z.a<<' '<<z.b<<endl;
	ll c=zdgys(z.a,z.b);
	z.a/=c;
	z.b/=c;
	return z;
}
void solve(int now,int son,int cnt,Node c)
{
//	cout<<now<<' '<<son<<' '<<cnt<<' '<<c.a<<' '<<c.b<<endl;
	if(son==-1)
	{
		son=tree[now].size();
		for(int i=0;i<son;i++)
		{
			int v=tree[now][i];
			if(v==fa[now])continue;
//			cout<<v<<' '<<a[i]<<endl;
			ans=add(ans,(Node){c.a*(cnt-a[i])*sz[v]%Mod,c.b*cnt%Mod});
			len[now][a[i]+1]=add(len[now][a[i]+1],(Node){c.a*a[i]%Mod,c.b*cnt%Mod});
		}
//		cout<<ans.a<<' '<<ans.b<<' '<<len[now][2].a<<' '<<len[now][2].b<<endl;
//		cout<<"WELL\n";
		return ;
	}
	int v=tree[now][son];
	if(v==fa[now])
	{
		solve(now,son-1,cnt,c);
		return ;
	}
	for(int i=Min[v];i<=Max[v];i++)
	{
		a[son]=i;
		if(len[v][i].a==0)continue;
//		cout<<'\t'<<v<<' '<<len[v][i].a<<' '<<len[v][i].b<<endl;
		c.a*=len[v][i].a;
		c.b*=len[v][i].b;
		solve(now,son-1,cnt+i,c);
//		cout<<"back"<<endl;
//		cout<<'\t'<<v<<' '<<len[v][i].a<<' '<<len[v][i].b<<endl;
		c.a/=len[v][i].a;
		c.b/=len[v][i].b;
	}
}
void maketree(int now)
{
	sz[now]=1;
	int son=tree[now].size();
	if(son==1&&now!=1)
	{
		Min[now]=Max[now]=1;
		len[now][1].a=len[now][1].b=1;
		return ;
	}
	Min[now]=2147483647;Max[now]=1;
	for(int i=0;i<son;i++)
	{
		int v=tree[now][i];
		if(v==fa[now]) continue;
		fa[v]=now;
		maketree(v);
		sz[now]+=sz[v];
		Min[now]=min(Min[now],Min[v]+1);
		Max[now]=max(Max[now],Max[v]+1);
	}
	for(int i=Min[now];i<=Max[now];i++)
		len[now][i].a=0,len[now][i].b=1;
	solve(now,son-1,0,(Node){1,1});
}
/*
a<b
ax+by=1;			f(a,b)
a(x+ky)+(b-ka)y=1;	f(b-ka,a)
*/
Node f(int a,int b)
{
//	cout<<a<<' '<<b<<endl;
	if(a==0&&b==1)
	{
		Node ans;
		ans.a=0;ans.b=1;
		return ans;
	}
	int k=b/a;
	Node ans=f(b-k*a,a);
	Node anss;
	anss.b=ans.a;
	anss.a=ans.b-k*ans.a;
	return anss;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	int c,t,n,u,v;
	cin>>c>>t;
	while(t--)
	{
		cin>>n;
		for(int i=1;i<=n;i++) tree[i].clear();
		for(int i=1;i<n;i++)
		{
			cin>>u>>v;
			tree[u].push_back(v);
			tree[v].push_back(u);
		}
		ans.a=0;ans.b=1;
		maketree(1);
//		cout<<ans.a<<' '<<ans.b<<endl;
		Node anss=f(ans.b,Mod);
		cout<<(anss.a*ans.a%Mod+Mod)%Mod<<endl;
//		cout<<"\n\n";
	}
	return 0;
}
/*
I always recall the past.
WHERE shall I stay? I asked myself.
*/
