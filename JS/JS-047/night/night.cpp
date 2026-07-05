#include<bits/stdc++.h>
using namespace std;
int cc,t,n,m,a[255],b[255],c[255];
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>cc>>t;
	while(t--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(cc==3)
		{
			int x=0;
			for(int i=1;i<=n;i++) x^=a[i];
			if(x==b[1])
			{
				puts("Yes");
				for(int i=1;i<=n-m;i++) cout<<"2 ";
				puts("");
			}
			else puts("No");
			continue;
		}
		if(cc<=2)
		{
			int f=0;
			for(int i=0;i<(1<<n-m);i++)
			{
				int l=n+1,r=2*n,ff=0;
				for(int j=n+1;j<=n*2;j++) c[j]=a[j-n];
				for(int j=0;j<n-m;j++)
					if((i>>j)&1) r-=2,c[--l]=c[r+2]^c[r+1];
					else l+=2,c[++r]=c[l-1]^c[l-2];
				for(int j=l;j<=r;j++)
					if(c[j]!=b[j-l+1]) ff=1;
				if(ff==0)
				{
					puts("Yes");
					for(int j=0;j<n-m;j++)
						if((i>>j)&1) cout<<"2 ";
						else cout<<"1 ";
					puts("");
					f=1;
					break;
				}
			}
			if(f==0) puts("No");
			continue;
		}
		int xx=0,yy=0;
		for(int i=1;i<=n;i++) xx^=a[i];
		for(int i=1;i<=m;i++) yy^=b[i];
		if(xx==yy)
		{
			puts("Yes"); 
			for(int i=1;i<=n-m;i++) cout<<"2 ";
			puts("");
		}
		else puts("No");
	}
	return 0;
}
