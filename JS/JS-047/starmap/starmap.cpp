#include "starmap.h"
void init(int c, int t){return;}
void starmap(int n, int m, int k, int p, std::vector<int> u,
std::vector<int> v)
{
	int a[505][505];
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			a[i][j]=0;
	for(int i=0;i<m;i++)
	{
		int x=u[i],y=v[i];
		a[x][y]=a[y][x]=1;
	}
	int maxn=0,cnt=0;
	while(1)
	{
		int flag=0;
		for(int i=1;i<=n;i++)
		{
			int s1=0,s2=0;
			for(int j=1;j<=n;j++)
				if(a[i][j]==0&&i!=j)
				{
					if(!s1) s1=j;
					else
					{
						s2=j;
						a[s1][s2]^=1;
						a[s2][s1]^=1;
						a[i][s1]^=1;
						a[s1][i]^=1;
						a[i][s2]^=1;
						a[s2][i]^=1;
						s1=s2=0;flag=1;
					}
				}
		}
		if(flag==0) break;
	}
	int ans=0;
	for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++)
			ans+=a[i][j];
	if(k==2) report(n*(n-1)/2);
	else report(ans);
}
