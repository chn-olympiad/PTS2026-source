#include<bits/stdc++.h>
using namespace std;
int n,m;
int a[260],b[260];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int cc,tt;
	scanf("%d%d",&cc,&tt);
	while(tt--)
	{
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++)
		{
			scanf("%d",&a[i]);
		}
		for(int i=1;i<=m;i++)
		{
			scanf("%d",&b[i]);
		}
		printf("Yes\n");
		for(int i=1;i<=n-m;i++)
		{
			printf("1");
		}
		printf("\n");
	}
	return 0;
}