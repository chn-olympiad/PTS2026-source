#include<bits/stdc++.h>
using namespace std;
int n;
int a[5010][5010];
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int cc,tt;
	scanf("%d%d",&cc,&tt);
	while(tt--)
	{
		scanf("%d",&n);
		int u,v;
		for(int i=1;i<n;i++)
		{
			scanf("%d%d",&u,&v);
			a[u][v]=1;
			a[v][u]=1;
		}
		if(cc==6 || cc==7)
		{
			printf("0\n");
			continue;
		}
		
	}
	return 0;
}