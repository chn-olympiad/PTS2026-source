#include<bits/stdc++.h>
using namespace std;
int a[255],b[255],d[255];
int cz[255];
int n,m;
int dfs(int p)
{
	if (p==n-m+1)
	{
		for (int i=1;i<=n;i++)
		{
			d[i+n]=a[i];
		}
		int l=1+n,r=n+n;
		for (int i=1;i<p;i++)
		{
			if (cz[i]==1)
			{
				d[r+1]=d[l]^d[l+1];
				r=r+1;
				l=l+2;
			}
			else
			{
				d[l-1]=d[r]^d[r-1];
				r=r-2;
				l=l-1;
			}
		}
		int k=1;
		for (int i=l;i<=r;i++)
		{
			if (d[i]!=b[k])
			{
				return 0;
			}
			k=k+1; 
		}
		return 1;
	}
	cz[p]=1;
	if (dfs(p+1)>0)
	{
		return 1;
	}
	cz[p]=2;
	if (dfs(p+1)>0)
	{
		return 1;
	}
	return 0;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	if (c<=2)
	{
		for (int i=1;i<=t;i++)
		{
			cin>>n>>m;
			for (int j=1;j<=n;j++)
			{
				cin>>a[j];
			}
			for (int k=1;k<=m;k++)
			{
				cin>>b[k];
			}
			if (dfs(1)>0)
			{
				cout<<"Yes"<<endl;
				for (int j=1;j<=n-m;j++)
				{
					cout<<cz[j]<<" ";
				}
				cout<<endl;
			}
			else
			{
				cout<<"No"<<endl;
			}
		}
	}
	else
	{
		for (int i=1;i<=t;i++)
		{
			cin>>n>>m; 
			int sum=0;
			for (int j=1;j<=n;j++)
			{
				cin>>a[j];
				sum=sum^a[j];
			}
			for (int j=1;j<=m;j++)
			{
				cin>>b[j];
			}
			if (sum==b[1])
			{
				cout<<"Yes"<<endl;
				for (int j=1;j<=n-m;j++)
				{
					cout<<"1"<<" ";
				}
				cout<<endl;
			} 
			else
			{
				cout<<"No"<<endl;
			}
		}
	}
}
