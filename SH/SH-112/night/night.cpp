#include <bits/stdc++.h>
int C,T,n,m,a,b,c,d;
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&C,&T);
	while(T--)
	{
		scanf("%d%d",&n,&m);
		c=0,d=0;
		for(int i=1;i<=n;i++)
		{
			scanf("%d",&a);
			c^=a;
		}
		for(int i=1;i<=m;i++)
		{
			scanf("%d",&b);
			d^=b;
		}
		if(c==d)
		{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++)
				printf("1 ");
			printf("\n");
		}
		else
			printf("No\n");
	}
	return 0;
}

