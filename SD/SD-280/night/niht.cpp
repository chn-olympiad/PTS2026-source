#include<bits/stdc++.h>
using namespace std;
int C,t;
int n,m;
int a[100005],b[100005];
int q[100005];
int c[100005];
int ans;
void dfs(int x)
{
	if(ans)
		return ;
	if(x>n-m)
	{
//		cout<<"c:";
//		for(int i=1;i<=n-m;i++)
//			cout<<c[i]<<" ";
//		cout<<"\n";
		int l=301,r=n+300;
		for(int i=l;i<=r;i++)
			q[i]=a[i-300];
		for(int i=1;i<=n-m;i++)
		{
			if(c[i]==1)
			{
				q[++r]=q[l]^q[l+1];
				l+=2;
			}
			else
			{
				q[--l]=q[r]^q[r-1];
				r-=2;
			}
		}
//		for(int i=l;i<=r;i++)
//			cout<<q[i]<<" ";
//		cout<<"\n";
		bool flag=1;
		for(int i=l;i<=r;i++)
			if(q[i]!=b[i-l+1])
			{
				flag=0;
				break;
			}
		if(flag)
			ans=1;
		return ;
	}
	c[x]=1;
	dfs(x+1);
	if(ans)
		return ;
	c[x]=2;
	dfs(x+1);
	if(ans)
		return ;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&C,&t);
	{
		while(t--)
		{
			ans=0;
			scanf("%d%d",&n,&m);
			for(int i=1;i<=n;i++)
				scanf("%d",&a[i]);
			for(int i=1;i<=m;i++)
				scanf("%d",&b[i]);
			if(n<m)
			{
				cout<<"No\n";
				continue;
			}
			if(n==m)
			{
				int flag=1;
				for(int i=1;i<=n;i++)
					if(a[i]!=b[i])
					{
						flag=0;
						break;
					}
				if(flag)
					cout<<"Yes\n\n";
				else
					cout<<"NO\n";
				continue;
			}
			dfs(1);
			if(ans)
			{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)
					cout<<c[i]<<" ";
				cout<<"\n";
			}
			else
				cout<<"No\n";
		}
	}//ÀÏÌì±£ÓÓ
	return 0; 
}
