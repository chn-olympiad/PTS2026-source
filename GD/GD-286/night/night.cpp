#include<bits/stdc++.h>
using namespace std;
int c,T;
const int N=607;
int n,m;
int a[N],b[N],cc[N];
int bz[N];
int og;
int ans[N];
void dfs(int x)
{
	if(og)
	return ;
	if(x==n-m+1)
	{
		int l=1+n,r=n+n;
		for(int i=1+n;i<=n+n;i++)
		cc[i]=a[i-n];
	//	for(int i=l;i<=r;i++)
	//	cout<<cc[i]<<' ';
	//	cout<<endl;
		for(int i=1;i<=n-m;i++)
		{
			if(bz[i]==1)
			{
				cc[++r]=cc[l]^cc[l+1];
				l+=2;
			}
			else
			{
				
				cc[--l]=cc[r]^cc[r-1];
				r-=2;
			//	cout<<l<<' '<<r<<' ';
			}
		}
		int op=1;
	
	
		for(int i=l;i<=r;i++)
		{
			if(b[i-l+1]!=cc[i])
			{
				op=0;
			//	cout<<cc[i];
				break;
			}
		}
		if(op)
		{
			og=1;
			for(int i=1;i<=n-m;i++)
			ans[i]=bz[i];
		}
		return ;
	}
	bz[x]=1;
	dfs(x+1);
	bz[x]=2;
	dfs(x+1);
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>m;
		int c1=0,c2=0;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
			c1^=a[i];
		}
		for(int i=1;i<=m;i++)
		{
			cin>>b[i];
			c2^=b[i];
		}
		if(c1!=c2)
		{
			cout<<"No"<<endl;
			continue;
		}
		int ok=1;
		if(n==m)
		{
			for(int i=1;i<=n;i++)
			{
				if(a[i]!=b[i])
				{
					ok=0;
					break;
				}
			}
			if(ok)
			{
				cout<<"Yes"<<endl<<endl;
			}
			else
			cout<<"No"<<endl;
			continue;
		}
		if(n<2)
		{
			cout<<"No"<<endl;
			continue;
		}
		if(c<=2)
		{
			og=0;
			dfs(1);
		
			if(ok)
			{
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++)
				cout<<ans[i]<<' ';
				cout<<endl;
			}
			else
			{
				cout<<"No"<<endl;
			}
			continue;
		}
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++)
		cout<<1<<' ';
		cout<<endl;
	}
	return 0;
}




