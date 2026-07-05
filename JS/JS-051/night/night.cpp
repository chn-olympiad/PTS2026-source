#include <bits/stdc++.h>
using namespace std;
const int siz=2e5+10;
int a[siz],b[siz],c[siz];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int cf,t;
	cin>>cf>>t;
	while(t--)
	{
		int n,m,xr=0;
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(cf==3)
		{
			for(int i=1;i<=n;i++)xr^=a[i];
			if(xr==b[1])
			{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)
					cout<<"1 ";
				cout<<'\n';
			}
			else cout<<"No\n";
		}
		else if(cf<=2)
		{
			int shu=0;
			for(int i=0;i<(1ll<<n-m);i++)
			{
				int l=n+1,r=2*n;
				for(int j=1;j<=n;j++)c[n+j]=a[j];
				for(int j=1;j<=n-m;j++)
				{
					if((i>>(j-1))&1)
						r-=2,c[--l]=c[r+2]^c[r+1];
					else l+=2,c[++r]=c[l-2]^c[l-1];
				}
				int ok=1;
				for(int j=1;j<=m;j++)ok&=(c[l+j-1]==b[j]);
				if(ok)
				{
					shu=1;
					cout<<"Yes\n";
					for(int j=1;j<=n-m;j++)
					{
						if((i>>(j-1))&1)cout<<"2 ";
						else cout<<"1 ";
					}
					cout<<"\n";
					break;
				}
			}
			if(!shu)cout<<"No\n";
		}
		else cout<<"341799\n";
	}
	return 0;
}