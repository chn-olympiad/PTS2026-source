#include <iostream>
#include <cstdio>
#include <vector>
#include "starmap.h"
using namespace std;
int read()
{
	char c=getchar();
	int f=1,x=0;
	while(c<'0'||c>'9')
	{
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')
	{
		x=(x<<1)+(x<<3)+(c^'0');
		c=getchar();
	}
	return x*f;
}
void print(int x)
{
	if(x<0)
	{
		putchar('-');
		x=-x;
	}
	if(x>9) print(x/10);
	putchar(x%10+'0');
}
void init(int c, int t) 
{
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) 
{
    vector<vector<int>> a;
	a.resize(n+1);
	for(int i=0;i<=n;i++) a[i].resize(n+1);
	for(int i=0;i<m;i++) a[u[i]][v[i]]=1;
	int ans=0;
	for(int i=1;i<=n;i++)
	{
		for(int j=1;j<i;j++)
		{
			if(a[j][i])
			{
				ans++;
				continue;
			}
			for(int k=i+1;k<=n;k++)
			{
				if(!a[j][k]&&!a[i][k])
				{
					ans++;
					a[j][i]=a[j][k]=a[i][k]=1;
					break;
				}
			}
		}
	}
	report(ans);
}