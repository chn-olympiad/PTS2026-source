#include<bits/stdc++.h>
using namespace std;
long long C,T,n,m,a[200100],b[200100],c[200100],s=0,mo=998244353;
bool ch(int l,int r)
{
	for(int i=l;i<=r;i++)
	{
		if(c[i]!=b[i-l+1])
		{
			return 0;
		}
	}
	return 1;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	//cout<<(1<<16)*250*50;
	std::ios::sync_with_stdio(0);
	std::cin.tie(0);
	cin>>C>>T;
	for(;T--;)
	{
		cin>>n>>m;
		a[0]=b[0]=0;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
			a[0]^=a[i];
		}
		for(int i=1;i<=m;i++)
		{
			cin>>b[i];
			b[0]^=b[i];
		}
		if(a[0]!=b[0])
		{
			cout<<"No\n";
		}
		else if(m==1)
		{
			cout<<"Yes\n";
			for(int j=0;j<n-m;j++)
			{
				cout<<1<<' ';
			}
			cout<<"\n";
		} 
		else if(C<=2||(n-m<=16))
		{
			int ok=1;
			for(int i=0;i<(1<<(n-m));i++)
			{
				int l=n+1,r=2*n;
				for(int i=1;i<=n;i++)
				{
					c[i+n]=a[i];
				}
				for(int j=0;j<n-m;j++)
				{
					if(i&(1<<j))
					{
						c[--l]=c[r]^c[r-1];
						r-=2;
					}
					else
					{
						c[++r]=c[l]^c[l+1];
						l+=2;
					}
				}
				if(ch(l,r))
				{
					cout<<"Yes\n";
					for(int j=0;j<n-m;j++)
					{
						cout<<((i>>j)&1)+1<<' ';
					}
					cout<<"\n";
					ok=0;
					break;
				}
			}
			if(ok)
				cout<<"No\n";
		}
		else
		{
			cout<<"Yes\n";
			for(int j=0;j<n-m;j++)
			{
				cout<<1<<' ';
			}
			cout<<"\n";
		} 
	}
}
