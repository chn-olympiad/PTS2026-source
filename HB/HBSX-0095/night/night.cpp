#include<bits/stdc++.h>
using namespace std;
int ans[260],b[260],n,m;
void dfs(int d,int s,int a[],int st,int ed)
{
	if(d>n-m)
	{
		for(int i=1;i<=m;i++)
		{
			if(a[st+i-1]!=b[i]) return;
		}
		ans[n-m]=s;
		return;
	}
	if(s==1)
	{
		a[++ed]=a[st]^a[st+1];
		st+=2;
	}
	else
	{
		a[--st]=a[ed]^a[ed-1];
		ed-=2;
	}
	dfs(d+1,1,a,st,ed);
	if(ans[d+1])
	{
		ans[d]=s;
		return;
	}
	dfs(d+1,2,a,st,ed);
	if(ans[d+1])
	{
		ans[d]=s;
		return;
	}
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		int mk=1;
		cin>>n>>m;
		int a[660];
		for(int i=1;i<=n;i++)
		{
			cin>>a[i+n];
		}
		for(int i=1;i<=m;i++)
		{
			cin>>b[i];
			if(m==n&&mk)
				if(b[i]!=a[i+n])
				{
					mk=0;
				}
		}
		if(!mk)
		{
			cout<<"No"<<'\n';
			continue;
		}
		else if(m==n)
		{
			cout<<"Yes"<<'\n'<<'\n';
			continue;
		}
		dfs(1,1,a,n+1,n+n);
		dfs(1,2,a,n+1,n+n);
		if(!ans[n-m]) cout<<"No"<<'\n';
		else 
		{
			cout<<"Yes"<<'\n';
			for(int i=1;i<=n-m;i++) cout<<ans[i]<<' ';
			cout<<'\n';
		}
	}
	return 0;
}
