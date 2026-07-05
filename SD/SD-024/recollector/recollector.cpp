#include<bits/stdc++.h>
using namespace std;
const int N = 5010;
const int Mod = 998244353;
long long qpow(long long a,long long b,long long m)
{
	long long res=1;
	while(b)
	{
		if(b&1) res*=a,res%=m;
		b/=2;a*=a;a%=m;
	}
	return res;
}
int n;
struct node
{
	int v,id;
};
vector<node> e[N];
long long fa[N],len[N],zt[N];
long long dp[N][N],g[N][N];
void dfs1_1(int x,int f,int k)
{
	fa[x]=f;zt[x]=1;
	bool flag=0;
	long long cnt=0,p=0,sum=0;
	for(auto i:e[x])
	{
		int v=i.v;
		if(v==f) continue;
		flag=1;
		dfs1_1(v,x,k);
		if(zt[v]==-1)
		{
			zt[x]=-1;
			return;
		}
		sum+=len[v];
		if(k&(1<<(i.id-1))) 
		{
			cnt++,p=i.v;
		}
		zt[x]*=zt[v];
		zt[x]%=Mod;
	}
	if(!flag)
	{
		zt[x]=1;
		len[x]=1;
		return;
	}
	if(cnt>1||(cnt==0&&flag)) 
	{
		zt[x]=-1;
		return;
	}
	else
	{
		zt[x]*=len[p];
		zt[x]%=Mod;
		zt[x]*=qpow(sum,Mod-2,Mod);
		zt[x]%=Mod;
		len[x]=len[p]+1;
	}
}
void dfs1_2(int x,int f,int k)
{
	for(auto i:e[x])
	{
		int v=i.v;
		if(v==f) continue;
		if(k&(1<<(i.id-1))) zt[v]=zt[x];
		else zt[v]=zt[x]+1;
		dfs1_2(v,x,k);
	}
}
long long clac1(int i)
{
	dfs1_1(1,0,i);
	long long tmp=zt[1];
	if(tmp==-1)
	{
		return 0;
	}
//	cout<<i<<'\n';
//	for(int j=1;j<=n;j++) cout<<zt[j]<<' ';
//	cout<<'\n';
	for(int j=1;j<=n;j++) zt[j]=0;
	dfs1_2(1,0,i);
	long long sum=0;

	for(int j=1;j<=n;j++) sum+=zt[j],sum%=Mod;
	return sum*tmp%Mod;
}
void sub1()
{
	long long sum=0;
	for(int i=0;i<(1<<(n-1));i++)
	{
		sum+=clac1(i);sum%=Mod;
	}
	cout<<sum<<'\n';
}
void sub2()
{
	cout<<0<<'\n';
}
void solve()
{
	cin>>n;
	for(int i=1;i<=n;i++) fa[i]=len[i]=zt[i]=0,e[i].clear();
	bool is_sub2=1;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		if(u!=i||v!=i+1) is_sub2=0;
		e[u].push_back(node{v,i});
		e[v].push_back(node{u,i});
	}
	if(n<=20) sub1();
	else if(is_sub2) sub2();
}
int _;
int _c;
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>_c>>_;
	while(_--) solve();
//	cout<<qpow(51,Mod-2,Mod)*196%Mod<<'\n';
	return 0;
}
/*
1 1

8
1 2
1 3
2 4
3 5
2 6
5 7
6 8
*/
