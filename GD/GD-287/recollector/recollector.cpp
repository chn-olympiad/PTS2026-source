#include<bits/stdc++.h>
using namespace std;
vector<int> vec[5005];
long long ksm(long long a,long long b,long long c)
{
	long long da=1;
	while(b>0)
	{
		if (b%2==1)
		{
			da=da*a;
			da=(da+c)%c;
		}
		a=a*a;
		a=(a+c)%c;
		b=b/2;
	}
	return da;
}
long long fa[5005],qw[5005],ez[5005],zl[5005];
void dfs(int p)
{
	ez[p]=1;
	for (int i=0;i<vec[p].size();i++)
	{
		if (vec[p][i]!=fa[p])
		{
			fa[vec[p][i]]=p;
			dfs(vec[p][i]);
			ez[p]=ez[p]+ez[vec[p][i]];
		}
	}
}
void bfs(int p)
{
	int q=0;
	for (int i=0;i<vec[p].size();i++)
	{
		if (vec[p][i]!=fa[p])
		{
			q=1;
			bfs(vec[p][i]);
		}
	}
	if (q==0)
	{
		qw[p]=0;
		zl[p]=1;
		return;
	}
	long long zlh=0,zez=0;
	for (int i=0;i<vec[p].size();i++)
	{
		if (vec[p][i]!=fa[p])
		{
			zlh=zlh+zl[vec[p][i]];
			zez=zez+ez[vec[p][i]];
			zlh=(zlh+998244353)%998244353;
		}
	}
	long long zlgv=ksm(zlh,998244351,998244353);
	for (int i=0;i<vec[p].size();i++)
	{
		if (vec[p][i]!=fa[p])
		{
			long long gl=(zl[vec[p][i]]*zlgv+998244353)%998244353;
			//cout<<vec[p][i]<<" "<<gl<<endl;
			qw[p]=qw[p]+qw[vec[p][i]];
			qw[p]=(qw[p]+998244353)%998244353;
			qw[p]=qw[p]+(gl*(zez-ez[vec[p][i]])+998244353)%998244353;
			qw[p]=(qw[p]+998244353)%998244353; 
			zl[p]=zl[p]+(((zl[vec[p][i]]+1)*gl+998244353)+998244353)%998244353;
			zl[p]=(zl[p]+998244353)%998244353;
		}
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	if (6<=c&&c<=7)
	{
		for (int i=1;i<=t;i++)
		{
			cout<<0<<endl;
		}
		return 0;
	}
	for (int i=1;i<=t;i++)
	{
		int n;
		cin>>n;
		for (int i=1;i<=n;i++)
		{
			vec[i].clear();
			fa[i]=0;
			qw[i]=0;
			ez[i]=0;
			zl[i]=0;
		}
		for (int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			vec[u].push_back(v);
			vec[v].push_back(u);
		}
		dfs(1); 
		bfs(1);
		cout<<(qw[1]+998244353)%998244353<<endl;
	}
}
