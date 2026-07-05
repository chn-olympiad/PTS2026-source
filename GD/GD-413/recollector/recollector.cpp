#include<cstdio>
#include<vector>
#include<iostream>
using namespace std;
const int maxn=5e3+5;
const long long mod=998244353;
int n,x,y,c,t;
long long qpow(long long x,long long y)
{
	long long res=1;
	while(y)
	{
		if(y&1)res=res*x%mod;
		x=x*x%mod;y>>=1;
	}
	return res;
}
vector<int> v[maxn];
int siz[maxn],f[maxn];
void dfs1(int x,int fa)
{
	f[x]=fa;
	for(auto i:v[x])
		if(i!=fa)dfs1(i,x),siz[x]+=siz[i];
	siz[x]++;
}
long long h[maxn],ans,res;
long long l[maxn],g;
void calc(int x)
{
	siz[x]=l[x]=1;
	if(!h[x])return;
	int sum=0;
	for(auto i:v[x])
		if(i!=f[x])calc(i),sum+=l[i],siz[x]+=siz[i];
	l[x]+=l[h[x]];
	g=g*l[h[x]]%mod*qpow(sum,mod-2)%mod;
	res=(res+siz[x]-siz[h[x]]-1+mod)%mod;
}
int last,flag;
inline void dfs2(int x)
{
	if(x==n+1)
	{
		res=0;g=1;
		calc(1);
		ans=(ans+g*res%mod)%mod;
		return;
	}
	if(v[x].size()==1)dfs2(x+1);
	for(auto i:v[x])
		if(i!=f[x])
		{
			h[x]=i;
			dfs2(x+1);
		}
}
void solve()
{
	ans=0;
	scanf("%d",&n);
	for(int i=1;i<=n;i++)siz[i]=l[i]=h[i]=0,v[i].clear();
	for(int i=1;i<n;i++)
	{
		scanf("%d%d",&x,&y);
		v[x].push_back(y);
		v[y].push_back(x);
	}
	dfs1(1,0);dfs2(1);
	printf("%lld\n",ans);
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--)solve();
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/

