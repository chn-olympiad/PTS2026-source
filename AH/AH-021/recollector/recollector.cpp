#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
struct Node{
	long long s,m;
}ans,tmp;
vector<int> a[5010],b[5010];
set<int> fa;
int p[5010],t,hs[5010],len[5010],cnt[5010],sum2;
int n;
bool vis[5010];
long long inv(long long a)
{
	long long b=998244351,res=1;
	while(b)
	{
		if(b&1)res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
long long gcd(long long a,long long b)
{
	if(!b)return a;
	return gcd(b,a%b);
}
Node add(Node a,Node b)
{
	long long g=gcd(a.s*b.m+b.s*a.m,a.m*b.m);
	return {(a.s*b.m+b.s*a.m)/g,(a.m*b.m)/g};
}
Node mlt(Node a,Node b)
{
	long long g=gcd(a.s*b.s,a.m*b.m);
	return {(a.s*b.s)/g,(a.m*b.m)/g};
}
void dfs3(int d)
{
	vis[d]=true;
	for(auto v:b[d])
		if(!vis[v])
		{
			a[d].push_back(v);
			fa.insert(d);
			dfs3(v);
		}
}
void dfs2(int d)
{
	sum2+=cnt[d];
	if(a[d].empty())
	{
		len[d]=1;
		return;
	}
	int sum=0;
	for(auto v:a[d])
	{
		cnt[v]=cnt[d]+(hs[d]!=v);
		dfs2(v);
		sum+=len[v];
	}
	tmp=mlt(tmp,{len[hs[d]],sum});
	len[d]=len[hs[d]]+1;
}
void dfs(int d)
{
	if(d==t)
	{
		sum2=0;
		tmp={1,1};
		dfs2(1);
		ans=add(ans,mlt(tmp,{sum2,1}));
		return;
	}
	for(auto v:a[p[d]])
	{
		hs[p[d]]=v;
		dfs(d+1);
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T,u,v;
	scanf("%d%d",&c,&T);
	while(T--)
	{
		memset(vis,false,sizeof vis);
		memset(hs,0,sizeof hs);
		t=0;
		ans={0,1};
		fa.clear();
		scanf("%d",&n);
		for(int i=1;i<n;i++)
		{
			scanf("%d%d",&u,&v);
			b[u].push_back(v);
			b[v].push_back(u);
		}
		dfs3(1);
		for(auto x:fa)p[t++]=x;
		dfs(0);
		printf("%lld\n",ans.s%mod*inv(ans.m%mod)%mod);
		for(int i=1;i<=n;i++)
		{
			a[i].clear();
			b[i].clear();
		}
	}
	return 0;
}
