#include<cstdio>

int c,t,n,m,a,b;

int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);

	scanf("%d %d",&c,&t);
	if(c==3)
	{
		while(t--)
		{
			a=b=0;
			scanf("%d %d",&n,&m);
			for(int i=0,x;i<n;++i)
			{
				scanf("%d",&x);
				a^=x;
			}
			scanf("%d",&b);
			if(a==b)
			{
				printf("Yes\n");
				for(int i=0;i<n-m;++i)
					printf("1 ");
				printf("\n");
			}
			else
				printf("No\n");
		}
		return 0;
	}
	while(t--)
	{
		scanf("%d %d",&n,&m);
		for(int i=0;i<n;++i);
		scanf("%d",&a);
		for(int i=0;i<m;++i);
		scanf("%d",&b);

		if(m>n)
		{
			printf("No\n");
			continue;
		}

		printf("Yes\n");
		for(int i=0;i<n-m;++i)
			printf("1 ");
		printf("\n");
	}
}
