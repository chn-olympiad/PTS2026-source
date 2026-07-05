#include<bits/stdc++.h>
using namespace std;
const int maxn=5005;
long long T,n,p=998244353,d[maxn][maxn],dd[maxn],sz[maxn],deep[maxn],ans,pp[maxn*2];
long long ksm(long long x,long long y)
{
	long long z=1;
	while(y)
	{
		if(y&1)z=z*x%p;
		x=x*x%p;
		y>>=1;
	}
	return z;
}
vector<int> a[maxn];
void dfs(int u,int fa)
{
	sz[u]=1;
	deep[u]=1;
	dd[0]=1;
	if(a[u].size()==1&&fa)
	{
		d[u][1]=1;
		return;
	}
	for(int v:a[u])
	if(v!=fa)
	{
		dfs(v,u);
		sz[u]+=sz[v];
		deep[u]=max(deep[u],deep[v]+1);
	}
//	cout<<u<<"\n";
//	cout<<u<<"    "<<sz[u]<<" "<<ds[u]<<" "<<deep[u]<<"\n";
	for(int i=1;i<=deep[u];i++)d[u][i]=0;
	for(int v:a[u])
	if(v!=fa)
	{
		long long z=0;
		dd[0]=1;
		long long ds=0;
		for(int k:a[u])
		if(k!=fa&&k!=v)
		{
			ds+=deep[k];
			for(long long i=ds;i>=0;i--)
			{
				dd[i]=0;
				for(int j=1;j<=min(i,deep[k]);j++)
				if(d[k][j])
				{
					dd[i]+=dd[i-j]*d[k][j]%p;
					dd[i]%=p;
				}
			}
		}
		for(int i=1;i<=deep[v];i++)
		if(d[v][i])
		{
			for(int j=0;j<=ds;j++)
			{
				d[u][i+1]+=d[v][i]*dd[j]%p*i%p*pp[i+j]%p;
				d[u][i+1]%=p;
				z+=d[v][i]*dd[j]%p*i%p*pp[i+j]%p;
				z%=p;
			}
		}
//		cout<<deep[v]<<" "<<ds[u]<<"\n";
		ans+=sz[v]*(1+p-z)%p;
		ans%=p;
		for(long long i=ds;i>=0;i--)dd[i]=0;
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
	for(int i=1;i<maxn*2;i++)pp[i]=ksm(i,p-2);
	cin>>T;cin>>T;
	while(T--)
	{
		ans=0;
		cin>>n;
		for(int i=1;i<=n;i++)
		{
			a[i].clear();
		}
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			a[u].push_back(v);
			a[v].push_back(u);
		}
		dfs(1,0);
		cout<<ans<<"\n";
	}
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
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
