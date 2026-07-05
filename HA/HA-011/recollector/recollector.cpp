#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define intt __int128
#define mod 998244353
using namespace std;
struct node{int nex,to,val;}edg[20010];
int h[10010],cnt=0;
ull anss=0,n;
long double toans[10010];
long double bitt=1.0;
ull ans[10010];
unordered_map<long double,ull> upp;
unordered_map<long double,ull> dow;
void add(int u,int v)
{
	cnt++;
	edg[cnt].nex=h[u];
	edg[cnt].to=v;
	h[u]=cnt;
}
ll qp(ll a,ll b)
{
	ll ans=1,base=a;
	for(;b;b>>=1)
	{
		if(b&1) ans=ans*base%mod;
		base=base*base%mod;
	}
	return ans;
}
void dfs1(int u,int fa)
{
	long double noww=0;toans[u]=1;
	vector<long double> ppppp,qqq,qq;
	for(int i=h[u];i;i=edg[i].nex)
	{
		int v=edg[i].to;
		if(v==fa) continue;
		dfs1(v,u);
		ppppp.push_back(toans[v]);
		noww+=toans[v];
	}
	long double nowww=0;
	int len=ppppp.size();
	qqq.push_back(0);
	for(int i=len-1;i>=0;i--)
	{
		nowww+=ppppp[i]/noww;
		qq.push_back(nowww);
	}
	qq.push_back(0);
	nowww=0;
	for(int i=0;i<len;i++)
	{
		nowww+=ppppp[i]/noww;
		qqq.push_back(nowww);
	}
	int num=0;
	for(int i=h[u];i;i=edg[i].nex)
	{
		int v=edg[i].to;
		if(v==fa) continue;
		num++;
		ull firs=upp[(long double)(qqq[num-1]+qq[len-num+1])];
		ull secon=dow[(long double)(qqq[num-1]+qq[len-num+1])];
		ans[v]=firs*qp(secon,mod-2);
		toans[u]+=(toans[v]/noww)*toans[v];
	}
}
void dfs2(int u,int fa,ull val)
{
	anss+=val;anss%=mod;
	for(int i=h[u];i;i=edg[i].nex)
	{
		int v=edg[i].to;
		if(v==fa) continue;
		dfs2(v,u,(val+ans[v])%mod);
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	for(int i=4000;i>=1;i--)
	{
		for(int j=4000;j>=1;j--)
		{
			long double kkk=(long double)i/(long double)j;
			upp[kkk]=i;dow[kkk]=j;
		}
	}
	for(int i=0;i<=10;i++)
	{
		for(int j=1;j<=1000000;j++)
		{
			if(__gcd(i,j)!=1) continue;
			long double kkk=(long double)i/(long double)j;
			upp[kkk]=i;dow[kkk]=j;
		}
	}
	int C,t;
	cin>>C>>t;
	while(t--)
	{
		anss=0;
		memset(edg,0,sizeof(edg));
		cin>>n;
		for(int i=1;i<n;i++)
		{
			int u,v;
			scanf("%d%d",&u,&v);
			add(u,v);add(v,u);
		}
		dfs1(1,-1);
		dfs2(1,-1,0);
		cout<<anss<<endl;
	}
	return 0;
}
//不！！！！！！！！！！！！！ 
//雪花飘飘~~~~~~，北风啸啸~~~~~~ 
//天地一片苍茫~~~~~~
//I ~love CCF so so so so much
//di yi ti dou zuo bu chu lai ,fei wu!!!!!
