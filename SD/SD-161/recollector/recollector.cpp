#include<bits/stdc++.h>
using namespace std;
const int p=998244353;
long long c,t,n,ans,siz[1000009],f[2509][2509],g[1000009],maxn[1000009],h[1000009];
vector<long long> e[1000009];
long long power(long long x,long long y)
{
	if(y==0)
	{
		return 1;
	}
	long long mid=power(x,y>>1);
	mid=mid*mid%p;
	if(y&1)
	{
		mid=mid*x%p;
	}
	return mid; 
}
void dfssiz(long long x,long long fa)
{
	siz[x]=1;
	for(long long i:e[x])
	{
		if(i==fa)
		{
			continue;
		}
		dfssiz(i,x);
		siz[x]+=siz[i];
	}
	return ;
}
void dfs(long long x,long long fa)
{
	if(e[x].size()==1&&e[x][0]==fa)
	{
		f[x][1]=1;
		maxn[x]=1;
		return ;
	}
	for(long long i:e[x])
	{
		if(i==fa)
		{
			continue;
		}
		dfs(i,x);
	}
	for(long long i:e[x])
	{
		if(i==fa)
		{
			continue;
		}
	//	cout<<x<<' '<<i<<endl;
		for(long long j=0;j<=maxn[0];j++)
		{
			g[j]=0;
		}
		g[0]=1;
		maxn[0]=0;
		for(long long j:e[x])
		{
			if(j==fa||j==i)
			{
				continue;
			}
	//		cout<<i<<' '<<j<<endl;
			for(long long k=0;k<=maxn[0];k++)
			{
				h[k]=0;
			}
			for(long long k=1;k<=maxn[j];k++)
			{
				for(long long d=0;d<=maxn[0];d++)
				{
					h[k+d]=(h[k+d]+g[d]*f[j][k]%p)%p;
				}
			}
			maxn[0]+=maxn[j];
			for(long long k=0;k<=maxn[0];k++)
			{
				g[k]=h[k];
				h[k]=0;
			}
		}
	//	if(i==5)
	//	{
	//		for(int k=0;k<=maxn[0];k++)
	//		{
	//			cout<<g[k]<<' ';
	//		}
	//		cout<<f[4][0]<<' '<<f[4][1]<<endl;
	//	}
		for(long long j=1;j<=maxn[i];j++)
		{
			for(long long d=0;d<=maxn[0];d++)
			{
				f[x][j+1]=(f[x][j+1]+f[i][j]*g[d]%p*j%p*power(j+d,p-2)%p)%p;
			//	cout<<i<<' '<<j<<' '<<g[d]<<endl;
				maxn[x]=max(maxn[x],j+1);
				ans=(ans-f[i][j]*g[d]%p*j%p*power(j+d,p-2)%p*siz[i]%p+p)%p;
			}
		}
	}
	return ;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c;
	cin>>t;
	while(t--)
	{
		cin>>n;
		long long x=0,y=0;
		for(long long i=2;i<=n;i++)
		{
			cin>>x>>y;
			e[x].push_back(y);
			e[y].push_back(x);
		}
		dfssiz(1,0);
		for(long long i=2;i<=n;i++)
		{
			ans+=siz[i];
		}
	//	cout<<ans%p<<'\n';
		dfs(1,0);
		cout<<ans%p<<'\n';
	/*	for(int i=1;i<=n;i++)
		{
			for(int j=1;j<=maxn[i];j++)
			{
				cout<<f[i][j]<<' ';
			}
			cout<<endl;
		}*/
		for(long long i=0;i<=n+1;i++)
		{
			e[i].clear();
			siz[i]=0;
			maxn[i]=0;
			for(long long j=0;j<=n+1;j++)
			{
				f[i][j]=0;
			}
		}
		ans=0;
	}
	return 0;
}
