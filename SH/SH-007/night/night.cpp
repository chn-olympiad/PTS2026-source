#include<bits/stdc++.h>
using namespace std;
int a[505],b[505],c[505];
void solve()
{
	int n,m;
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	if(m==1)
	{
		int s=0;
		for(int i=1;i<=n;i++)s^=a[i];
		if(s==b[1])
		{
			puts("Yes");
			for(int j=1;j<n;j++)printf("1 ");
			puts("");
		}
		else puts("No");
		return;
	}
	if((n-m)<=16)
	{
		bool ff=0;
		for(int i=0;i<1<<(n-m);i++)
		{
			int l=100,r=100+n-1;
			for(int j=1;j<=n;j++)
			{
				c[j+l-1]=a[j];
			}
			for(int j=0;j<n-m;j++)
			{
				if(i&(1<<j))
				{
					c[++r]=c[l]^c[l+1];
					l+=2;
				}
				else
				{
					c[--l]=c[r]^c[r-1];
					r-=2;
				}
			}
			bool fl=1;
			for(int j=1;j<=m;j++)
			{
				fl&=b[j]==c[l+j-1];
			}
			if(fl)
			{
				puts("Yes");
				for(int j=0;j<n-m;j++)
				{
					if(i&(1<<j))printf("1 ");
					else printf("2 ");
				}
				puts("");
				ff=1;
				break;
			}
		}
		if(!ff)puts("No");
	}
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int cid,T;
	cin>>cid>>T;
	while(T--)solve();
}
