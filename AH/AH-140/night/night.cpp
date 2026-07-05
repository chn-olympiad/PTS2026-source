#include<bits/stdc++.h>
using namespace std;
#define int long long
int a[251],b[251],n,m,p[251],g[1001],ok,op[251];
inline void dfs(int dep)
{
	if(ok==1)
		return;
	if(dep>n-m)
	{
		if(ok==1)
			return;
		int l=n+1,r=2*n;
		for(int i=n+1;i<=2*n;i++)
			g[i]=a[i-n];
		for(int i=1;i<=n-m;i++)
		{
			if(op[i]==1)
				g[r+1]=g[l]^g[l+1],l+=2,r++;
			else
				g[l-1]=g[r]^g[r-1],r-=2,l--;
		}
		for(int i=l;i<=r;i++)
		{
			if(g[i]!=b[i-l+1])
				return;
		}
		ok=1,cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)
			cout<<op[i]<<' ';
		cout<<"\n";
		return;
	}
	op[dep]=1,dfs(dep+1),op[dep]=2,dfs(dep+1);
}
signed main()
{
	ios::sync_with_stdio(false);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int id,t;
	cin>>id>>t;
	while(t--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++)
			cin>>a[i];
		for(int j=1;j<=m;j++)
			cin>>b[j];
		if(m==1)
		{
			int ss=0;
			for(int i=1;i<=n;i++)
				ss=ss^a[i];
			if(ss==b[1])
			{
				cout<<"Yes\n";
				for(int i=1;i<n;i++)
					cout<<"1 ";
				cout<<"\n";
			}
			else
				cout<<"No\n";
			continue;
		}
		ok=0,dfs(1);
		if(ok==0)
			cout<<"No\n";
	}
	return 0;
}
