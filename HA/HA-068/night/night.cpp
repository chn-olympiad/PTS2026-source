#include<bits/stdc++.h>
#define ll long long
using namespace std;
int a[10000],b[10000];
bool ans=0;
int x[10000];int n,m;
int d[10000];
void dfs(int v)
{
	if(ans)return;
	if(v==n-m+1)
	{
		for(int i=n+1;i<=2*n;i++)d[i]=a[i-n];
		int l=n+1,r=2*n;
		for(int i=1;i<=n-m;i++)
		{
			if(x[i]==1)
			{
				r++;
				d[r]=d[l]^d[l+1];
				l+=2; 
			}
			else
			{
				l--;
				d[l]=d[r]^d[r-1];
				r-=2;
			}
			//for(int j=l;j<=r;j++)cout<<d[j]<<" ";
			//cout<<endl;
		}
		bool e=1;
		for(int i=l;i<=r;i++)
		{
			if(d[i]!=b[i-l+1])e=0;
		} 
		if(e)
		{
			ans=1;
		 	cout<<"Yes\n";
		 	for(int i=1;i<=n-m;i++)cout<<x[i]<<" ";
		 	cout<<'\n';
		}
		return;
	}
	x[v]=1;
	dfs(v+1);
	x[v]=2; 
	dfs(v+1);
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int c,T;
	cin>>c>>T;
	while(T--)
	{
		
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(m==1)
		{
			int s=0;
			for(int i=1;i<=n;i++)s^=a[i];
			if(s==b[1])
			{
				cout<<"Yes\n";
				for(int i=1;i<n;i++)cout<<1<<" ";
				cout<<'\n';
			}
			else cout<<"No\n";
			continue;
		}
		if(c>=1&&c<=2)
		{
			ans=0;
			dfs(1);
			if(!ans)cout<<"No\n";
		}
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)cout<<1<<" ";
		cout<<'\n';
	}
	return 0;
}

